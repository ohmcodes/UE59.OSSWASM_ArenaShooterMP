#include "ArenaSession.h"

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "WasmOssSubsystem.h"

#if PLATFORM_WASM
#include <emscripten.h>
#endif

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

void UArenaStatics::SetHostSettings(const UObject* WorldContext, int32 Team, const FString& Password, int32 ScoreToWin, int32 MaxPlayers, int32 LobbyWaitSeconds)
{
	SetJoinOptions(WorldContext, Team, Password);
	if (UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(WorldContext))
	{
		Session->bHasHostSettings = true;
		Session->HostPassword = Session->Password;
		Session->ScoreToWin = FMath::Clamp(ScoreToWin, 1, 500);
		Session->MaxPlayers = FMath::Clamp(MaxPlayers, 2, 32);
		Session->LobbyWaitSeconds = FMath::Clamp(LobbyWaitSeconds, 10, 600);
	}
}

void UArenaStatics::CancelItchLogin(const UObject* WorldContext)
{
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	const UGameInstance* Instance = World ? World->GetGameInstance() : nullptr;
	if (UWasmOssSubsystem* Backend = Instance ? Instance->GetSubsystem<UWasmOssSubsystem>() : nullptr)
	{
		Backend->CancelProviderLogin();
	}
	HideLoginLink();
}

void UArenaStatics::HideLoginLink()
{
#if PLATFORM_WASM
	// The element belongs to the engine's web template (wasm-play.js); the DOM is only reachable from the main thread.
	MAIN_THREAD_EM_ASM({ var bar = document.getElementById('openurl'); if (bar) bar.hidden = true; });
#endif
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
