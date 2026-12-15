#include "ArenaSession.h"

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "WasmOssSubsystem.h"

namespace
{
	const TCHAR* AccountSlot = TEXT("ArenaAccount");

	bool IsItchSaved()
	{
		const UArenaAccountSave* Save = Cast<UArenaAccountSave>(UGameplayStatics::LoadGameFromSlot(AccountSlot, 0));
		return Save && Save->bItch;
	}

	void SaveItch(bool bItch)
	{
		UArenaAccountSave* Save = NewObject<UArenaAccountSave>();
		Save->bItch = bItch;
		UGameplayStatics::SaveGameToSlot(Save, AccountSlot, 0);
	}
}

UArenaLoginAction* UArenaLoginAction::ArenaLogin(UObject* WorldContext, EArenaLogin Mode, const FString& Name)
{
	UArenaLoginAction* Action = NewObject<UArenaLoginAction>();
	Action->Context = WorldContext;
	Action->Mode = Mode;
	Action->Name = Name.TrimStartAndEnd();
	Action->RegisterWithGameInstance(WorldContext);
	return Action;
}

void UArenaLoginAction::Activate()
{
	UWasmOssSubsystem* Oss = UWasmOssSubsystem::Get(Context);
	if (!Oss)
	{
		Finish(false, false, TEXT("Online services are not available"));
		return;
	}
	TWeakObjectPtr<UArenaLoginAction> WeakThis(this);
	switch (Mode)
	{
	case EArenaLogin::Auto:
		if (Oss->IsLoggedIn())
		{
			Finish(true, IsItchSaved(), FString());
			return;
		}
		Oss->ResumeSession([WeakThis](bool bOk, const FWasmOssPlayer&, const FString&)
		{
			if (UArenaLoginAction* Self = WeakThis.Get())
			{
				if (bOk)
				{
					Self->Finish(true, IsItchSaved(), FString());
				}
				else
				{
					Self->LoginAsGuest(FString());
				}
			}
		});
		return;
	case EArenaLogin::Itch:
		Oss->LoginWithProvider(TEXT("itch"), [WeakThis](bool bOk, const FWasmOssPlayer&, const FString& Error)
		{
			if (UArenaLoginAction* Self = WeakThis.Get())
			{
				if (bOk)
				{
					SaveItch(true);
				}
				Self->Finish(bOk, bOk, Error);
			}
		});
		return;
	default:
		Oss->CancelProviderLogin(); // an itch.io page still being waited for would replace this login later
		LoginAsGuest(Mode == EArenaLogin::Rename ? Name : FString());
	}
}

void UArenaLoginAction::LoginAsGuest(const FString& NewName)
{
	UWasmOssSubsystem* Oss = UWasmOssSubsystem::Get(Context);
	if (!Oss)
	{
		Finish(false, false, TEXT("Online services are not available"));
		return;
	}
	TWeakObjectPtr<UArenaLoginAction> WeakThis(this);
	Oss->LoginAsGuest(NewName, [WeakThis](bool bOk, const FWasmOssPlayer&, const FString& Error)
	{
		if (UArenaLoginAction* Self = WeakThis.Get())
		{
			if (bOk)
			{
				SaveItch(false);
			}
			Self->Finish(bOk, false, Error);
		}
	});
}

void UArenaLoginAction::Finish(bool bSuccess, bool bItch, const FString& Error)
{
	const UWasmOssSubsystem* Oss = UWasmOssSubsystem::Get(Context);
	const FString DisplayName = Oss ? Oss->GetPlayer().DisplayName : FString();
	(bSuccess ? OnSuccess : OnFailure).Broadcast(DisplayName, bItch, Error);
	SetReadyToDestroy();
}

FString UArenaLocalPlayer::GetNickname() const
{
	const UGameInstance* Instance = GetGameInstance();
	const UWasmOssSubsystem* Oss = Instance ? Instance->GetSubsystem<UWasmOssSubsystem>() : nullptr;
	if (Oss && Oss->IsLoggedIn())
	{
		// The name travels in the login URL, where these two separate options.
		return Oss->GetPlayer().DisplayName.Replace(TEXT("?"), TEXT("")).Replace(TEXT("="), TEXT("")).Left(32);
	}
	return Super::GetNickname();
}

UArenaSessionSubsystem* UArenaSessionSubsystem::Get(const UObject* WorldContext)
{
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	const UGameInstance* Instance = World ? World->GetGameInstance() : nullptr;
	return Instance ? Instance->GetSubsystem<UArenaSessionSubsystem>() : nullptr;
}

void UArenaSessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// Test clients started without the menu: -ArenaTeam=0|1 -ArenaJoinPassword=...
	FParse::Value(FCommandLine::Get(), TEXT("ArenaTeam="), Team);
	if (FParse::Value(FCommandLine::Get(), TEXT("ArenaJoinPassword="), Password))
	{
		Password = UArenaStatics::CleanPassword(Password);
	}
	FailureHandle = GEngine->OnNetworkFailure().AddUObject(this, &UArenaSessionSubsystem::OnNetworkFailure);
}

void UArenaSessionSubsystem::Deinitialize()
{
	if (GEngine)
	{
		GEngine->OnNetworkFailure().Remove(FailureHandle);
	}
	Super::Deinitialize();
}

void UArenaSessionSubsystem::OnNetworkFailure(UWorld* World, UNetDriver*, ENetworkFailure::Type, const FString& Error)
{
	// A kick reason arrives first and says more than the disconnect that follows it.
	if (LastError.IsEmpty() && (!World || World->GetGameInstance() == GetGameInstance()))
	{
		LastError = Error;
	}
}

FString UArenaLocalPlayer::GetGameLoginOptions() const
{
	const UGameInstance* Instance = GetGameInstance();
	const UArenaSessionSubsystem* Session = Instance ? Instance->GetSubsystem<UArenaSessionSubsystem>() : nullptr;
	if (!Session)
	{
		return FString();
	}
	FString Options = FString::Printf(TEXT("ArenaTeam=%d"), Session->Team);
	if (!Session->Password.IsEmpty())
	{
		Options += TEXT("?ArenaPass=") + Session->Password;
	}
	return Options;
}

FString UArenaStatics::CleanPassword(const FString& Password)
{
	FString Out;
	for (const TCHAR Char : Password)
	{
		if (FChar::IsAlnum(Char) || Char == TEXT('-') || Char == TEXT('_'))
		{
			Out.AppendChar(Char);
		}
	}
	return Out.Left(32);
}

void UArenaStatics::SetJoinOptions(const UObject* WorldContext, int32 Team, const FString& Password)
{
	if (UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(WorldContext))
	{
		Session->Team = Team;
		Session->Password = CleanPassword(Password);
		Session->bHasHostSettings = false;
		Session->LastError.Reset();
	}
}

void UArenaStatics::SetHostSettings(const UObject* WorldContext, int32 Team, const FString& Password, int32 ScoreToWin, int32 MaxPlayers)
{
	SetJoinOptions(WorldContext, Team, Password);
	if (UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(WorldContext))
	{
		Session->bHasHostSettings = true;
		Session->HostPassword = Session->Password;
		Session->ScoreToWin = FMath::Clamp(ScoreToWin, 1, 500);
		Session->MaxPlayers = FMath::Clamp(MaxPlayers, 2, 32);
	}
}

FString UArenaStatics::ConsumeLastError(const UObject* WorldContext)
{
	UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(WorldContext);
	FString Out;
	if (Session)
	{
		Swap(Out, Session->LastError);
	}
	return Out;
}
