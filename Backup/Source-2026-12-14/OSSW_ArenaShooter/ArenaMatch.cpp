#include "ArenaMatch.h"

#include "ArenaSession.h"
#include "Blueprint/UserWidget.h"
#include "Components/InputComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"
#include "WasmOssServerSubsystem.h"

// ---- Session --------------------------------------------------------------------------------------------------------

void AArenaGameSession::InitOptions(const FString& Options)
{
	Super::InitOptions(Options);
	// Managed servers get the creator's limit on the command line.
	FParse::Value(FCommandLine::Get(), TEXT("WasmOssMaxPlayers="), MaxPlayers);
	FString Value;
	if (FParse::Value(FCommandLine::Get(), TEXT("ArenaPassword="), Value))
	{
		Password = UArenaStatics::CleanPassword(Value);
	}
}

FString AArenaGameSession::ApproveLogin(const FString& Options)
{
	if (!Password.IsEmpty() && !UGameplayStatics::ParseOption(Options, TEXT("ArenaPass")).Equals(Password, ESearchCase::CaseSensitive))
	{
		return TEXT("Wrong password");
	}
	return Super::ApproveLogin(Options);
}

// ---- Replicated state -------------------------------------------------------------------------------------------------

void AArenaPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AArenaPlayerState, ArenaTeam);
}

void AArenaGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AArenaGameState, ScoreToWin);
	DOREPLIFETIME(AArenaGameState, WinningTeam);
	DOREPLIFETIME(AArenaGameState, Host);
	DOREPLIFETIME(AArenaGameState, bHasPassword);
}

void AArenaGameState::ReportTeamKills(int32 Team, int32 Kills)
{
	if (HasAuthority() && WinningTeam < 0 && Kills >= ScoreToWin)
	{
		WinningTeam = Team;
		OnRep_WinningTeam();
		if (AArenaGameMode* Mode = GetWorld()->GetAuthGameMode<AArenaGameMode>())
		{
			Mode->HandleMatchWon();
		}
	}
}

void AArenaGameState::OnRep_WinningTeam()
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (AArenaPlayerController* Player = Cast<AArenaPlayerController>(It->Get()); Player && Player->IsLocalController())
		{
			Player->ShowMatchResult(WinningTeam >= 0);
		}
	}
}

// ---- Player controller ----------------------------------------------------------------------------------------------

bool AArenaPlayerController::IsHost() const
{
	const AArenaGameState* State = GetWorld()->GetGameState<AArenaGameState>();
	return State && PlayerState && State->Host == PlayerState;
}

void AArenaPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}
	SetMenuInput(false); // the menu level left the mouse in UI mode
	if (UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(this); Session && Session->bHasHostSettings)
	{
		Session->bHasHostSettings = false;
		ServerApplyHostSettings(Session->HostPassword, Session->ScoreToWin, Session->MaxPlayers);
	}
}

void AArenaPlayerController::EndPlay(const EEndPlayReason::Type Reason)
{
	if (PauseMenu)
	{
		PauseMenu->RemoveFromParent();
	}
	ShowMatchResult(false);
	Super::EndPlay(Reason);
}

void AArenaPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	InputComponent->BindKey(EKeys::M, IE_Pressed, this, &AArenaPlayerController::TogglePauseMenu);
	InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AArenaPlayerController::TogglePauseMenu);
}

void AArenaPlayerController::SetMenuInput(bool bMenu)
{
	SetShowMouseCursor(bMenu);
	if (bMenu)
	{
		SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
	}
	else
	{
		SetInputMode(FInputModeGameOnly());
	}
}

void AArenaPlayerController::TogglePauseMenu()
{
	if (PauseMenu && PauseMenu->IsInViewport())
	{
		PauseMenu->RemoveFromParent();
		PauseMenu = nullptr;
		SetMenuInput(MatchResult != nullptr);
		return;
	}
	PauseMenu = PauseMenuClass ? CreateWidget<UUserWidget>(this, PauseMenuClass) : nullptr;
	if (PauseMenu)
	{
		PauseMenu->AddToViewport(20);
		SetMenuInput(true);
	}
}

void AArenaPlayerController::ShowMatchResult(bool bShow)
{
	if (MatchResult)
	{
		MatchResult->RemoveFromParent();
		MatchResult = nullptr;
		SetMenuInput(PauseMenu && PauseMenu->IsInViewport());
	}
	if (bShow && MatchResultClass)
	{
		MatchResult = CreateWidget<UUserWidget>(this, MatchResultClass);
		MatchResult->AddToViewport(10);
		SetMenuInput(true);
	}
}

void AArenaPlayerController::ClientWasKicked_Implementation(const FText& KickReason)
{
	if (UArenaSessionSubsystem* Session = UArenaSessionSubsystem::Get(this))
	{
		Session->LastError = KickReason.ToString();
	}
}

void AArenaPlayerController::PawnLeavingGame()
{
	// The Blueprint respawns a destroyed pawn (deaths, rematch). Unbind first, or the new one is left behind with no player.
	if (APawn* Leaving = GetPawn())
	{
		Leaving->OnDestroyed.RemoveAll(this);
	}
	Super::PawnLeavingGame();
}

void AArenaPlayerController::ServerKick_Implementation(APlayerState* Target)
{
	AArenaGameMode* Mode = GetWorld()->GetAuthGameMode<AArenaGameMode>();
	APlayerController* Victim = Target ? Target->GetPlayerController() : nullptr;
	if (Mode && IsHost() && Victim && Victim != this)
	{
		Mode->Kick(Victim);
	}
}

void AArenaPlayerController::ServerApplyHostSettings_Implementation(const FString& Password, int32 ScoreToWin, int32 MaxPlayers)
{
	AArenaGameMode* Mode = GetWorld()->GetAuthGameMode<AArenaGameMode>();
	if (Mode && IsHost())
	{
		Mode->ApplyHostSettings(Password, ScoreToWin, MaxPlayers);
	}
}

// ---- HUD ------------------------------------------------------------------------------------------------------------

void AArenaHUD::DrawHUD()
{
	Super::DrawHUD();
	const APlayerController* Viewer = GetOwningPlayerController();
	if (!Viewer || !bShowHUD)
	{
		return;
	}
	UFont* Font = GEngine->GetMediumFont();
	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		const APawn* Pawn = *It;
		const APlayerState* State = Pawn->GetPlayerState();
		// Not your own, and not through walls.
		if (!State || Pawn == Viewer->GetPawn() || Pawn->IsHidden() || !Viewer->LineOfSightTo(Pawn))
		{
			continue;
		}
		FVector2D Screen;
		const FVector Above = Pawn->GetActorLocation() + FVector(0.0, 0.0, Pawn->GetSimpleCollisionHalfHeight() + 30.0);
		if (!Viewer->ProjectWorldLocationToScreen(Above, Screen))
		{
			continue;
		}
		const AArenaPlayerState* Arena = Cast<AArenaPlayerState>(State);
		const FLinearColor Color = !Arena || Arena->ArenaTeam < 0 ? FLinearColor::White
			: Arena->ArenaTeam == 0 ? FLinearColor(1.f, 0.25f, 0.2f) : FLinearColor(0.3f, 0.6f, 1.f);
		const FString Name = State->GetPlayerName();
		float Width = 0.f;
		float Height = 0.f;
		GetTextSize(Name, Width, Height, Font);
		const float X = Screen.X - Width * 0.5f;
		const float Y = Screen.Y - Height;
		DrawText(Name, FLinearColor::Black, X + 1.f, Y + 1.f, Font);
		DrawText(Name, Color, X, Y, Font);
	}
}

// ---- Game mode ------------------------------------------------------------------------------------------------------

AArenaGameMode::AArenaGameMode()
{
	GameSessionClass = AArenaGameSession::StaticClass();
	PlayerStateClass = AArenaPlayerState::StaticClass();
	GameStateClass = AArenaGameState::StaticClass();
	PlayerControllerClass = AArenaPlayerController::StaticClass();
	HUDClass = AArenaHUD::StaticClass();
}

void AArenaGameMode::BeginPlay()
{
	Super::BeginPlay();
	if (AArenaGameState* State = GetGameState<AArenaGameState>())
	{
		FParse::Value(FCommandLine::Get(), TEXT("ArenaScore="), State->ScoreToWin);
		const AArenaGameSession* Session = Cast<AArenaGameSession>(GameSession);
		State->bHasPassword = Session && !Session->Password.IsEmpty();
	}
	if (UWasmOssServerSubsystem* Server = UWasmOssServerSubsystem::Get(this))
	{
		Server->OnPlayerVerified.AddUniqueDynamic(this, &AArenaGameMode::HandlePlayerVerified);
		Server->SetListedGameMode(TEXT("Team Deathmatch"));
	}
}

FString AArenaGameMode::InitNewPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal)
{
	if (AArenaPlayerController* Player = Cast<AArenaPlayerController>(NewPlayer))
	{
		Player->PreferredTeam = FMath::Clamp(UGameplayStatics::GetIntOption(Options, TEXT("ArenaTeam"), -1), -1, 1);
	}
	return Super::InitNewPlayer(NewPlayer, UniqueId, Options, Portal);
}

void AArenaGameMode::PostLogin(APlayerController* NewPlayer)
{
	// The first player is the host. Set before Super, which may already run that player's BeginPlay.
	if (AArenaGameState* State = GetGameState<AArenaGameState>(); State && !State->Host)
	{
		State->Host = NewPlayer->PlayerState;
	}
	Super::PostLogin(NewPlayer);
}

void AArenaGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	AArenaGameState* State = GetGameState<AArenaGameState>();
	if (!State || !Exiting || State->Host != Exiting->PlayerState)
	{
		return;
	}
	State->Host = nullptr;
	for (APlayerState* Other : State->PlayerArray)
	{
		if (Other && Other != Exiting->PlayerState && Other->GetPlayerController())
		{
			State->Host = Other;
			break;
		}
	}
}

int32 AArenaGameMode::PickTeam(AController* Player)
{
	AArenaPlayerState* Mine = Player ? Player->GetPlayerState<AArenaPlayerState>() : nullptr;
	const AArenaPlayerController* Arena = Cast<AArenaPlayerController>(Player);
	int32 Team = Arena ? Arena->PreferredTeam : -1;
	if (Team < 0)
	{
		int32 Count[2] = { 0, 0 };
		for (const APlayerState* Other : GameState->PlayerArray)
		{
			const AArenaPlayerState* State = Cast<AArenaPlayerState>(Other);
			if (State && State != Mine && State->ArenaTeam >= 0 && State->ArenaTeam < 2)
			{
				++Count[State->ArenaTeam];
			}
		}
		Team = Count[1] < Count[0] ? 1 : 0;
	}
	if (Mine)
	{
		Mine->ArenaTeam = Team;
	}
	return Team;
}

void AArenaGameMode::ApplyHostSettings(const FString& Password, int32 ScoreToWin, int32 MaxPlayers)
{
	AArenaGameState* State = GetGameState<AArenaGameState>();
	AArenaGameSession* Session = Cast<AArenaGameSession>(GameSession);
	if (!State || !Session)
	{
		return;
	}
	Session->Password = UArenaStatics::CleanPassword(Password);
	Session->MaxPlayers = FMath::Clamp(MaxPlayers, 2, 32);
	State->ScoreToWin = FMath::Clamp(ScoreToWin, 1, 500);
	State->bHasPassword = !Session->Password.IsEmpty();
}

void AArenaGameMode::Kick(APlayerController* Target)
{
	if (const UWasmOssServerSubsystem* Server = UWasmOssServerSubsystem::Get(this))
	{
		const FString Id = Server->GetBackendPlayerId(Target);
		if (!Id.IsEmpty())
		{
			Banned.Add(Id);
		}
	}
	GameSession->KickPlayer(Target, FText::FromString(TEXT("You were kicked by the host")));
}

void AArenaGameMode::HandlePlayerVerified(APlayerController* PlayerController, const FString& PlayerId, const FString& DisplayName)
{
	if (Banned.Contains(PlayerId))
	{
		GameSession->KickPlayer(PlayerController, FText::FromString(TEXT("You were kicked from this game")));
	}
}

void AArenaGameMode::HandleMatchWon()
{
	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		It->SetCanBeDamaged(false);
	}
	FTimerHandle Timer;
	GetWorldTimerManager().SetTimer(Timer, this, &AArenaGameMode::Rematch, RematchDelay);
}

void AArenaGameMode::Rematch()
{
	// Reset in place: travelling would make every client reconnect with a join ticket it already used.
	AArenaGameState* State = GetGameState<AArenaGameState>();
	if (!State)
	{
		return;
	}
	ResetMatch();
	State->ResetScores();
	State->WinningTeam = -1;
	State->OnRep_WinningTeam();
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* Player = It->Get();
		if (APawn* Pawn = Player ? Player->GetPawn() : nullptr)
		{
			Pawn->Destroy(); // the Blueprint respawns a destroyed pawn
		}
	}
}
