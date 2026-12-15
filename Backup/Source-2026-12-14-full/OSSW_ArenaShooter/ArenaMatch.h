// Server rules: password, max players, teams, host, kick, score to win.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameSession.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "ArenaMatch.generated.h"

class UUserWidget;

UCLASS()
class OSSW_ARENASHOOTER_API AArenaGameSession : public AGameSession
{
	GENERATED_BODY()

public:
	virtual void InitOptions(const FString& Options) override;
	virtual FString ApproveLogin(const FString& Options) override;

	FString Password;
};

UCLASS()
class OSSW_ARENASHOOTER_API AArenaPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	/** 0 = red, 1 = blue. */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Arena")
	int32 ArenaTeam = -1;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class OSSW_ARENASHOOTER_API AArenaGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Arena")
	int32 ScoreToWin = 20;

	/** -1 while the match is running. */
	UPROPERTY(ReplicatedUsing = OnRep_WinningTeam, BlueprintReadOnly, Category = "Arena")
	int32 WinningTeam = -1;

	/** May kick players and set the match settings. */
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Arena")
	TObjectPtr<APlayerState> Host;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Arena")
	bool bHasPassword = false;

	/** Server: call whenever a team gains a kill. */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Arena")
	void ReportTeamKills(int32 Team, int32 Kills);

	/** Server: set the scores back to zero for the next round. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Arena")
	void ResetScores();

	UFUNCTION()
	void OnRep_WinningTeam();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};

UCLASS()
class OSSW_ARENASHOOTER_API AArenaPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Server: the team asked for in the menu (-1 = any). */
	int32 PreferredTeam = -1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Arena")
	TSubclassOf<UUserWidget> PauseMenuClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Arena")
	TSubclassOf<UUserWidget> MatchResultClass;

	UFUNCTION(BlueprintPure, Category = "Arena")
	bool IsHost() const;

	UFUNCTION(BlueprintCallable, Category = "Arena")
	void TogglePauseMenu();

	UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Arena")
	void ServerKick(APlayerState* Target);

	UFUNCTION(Server, Reliable)
	void ServerApplyHostSettings(const FString& Password, int32 ScoreToWin, int32 MaxPlayers, int32 LobbyWaitSeconds);

	/** Local player: show or remove the victory / defeat screen. */
	void ShowMatchResult(bool bShow);

	virtual void ClientWasKicked_Implementation(const FText& KickReason) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	virtual void SetupInputComponent() override;

private:
	void SetMenuInput(bool bMenu);

	UPROPERTY()
	TObjectPtr<UUserWidget> PauseMenu;

	UPROPERTY()
	TObjectPtr<UUserWidget> MatchResult;
};

UCLASS()
class OSSW_ARENASHOOTER_API AArenaGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AArenaGameMode();

	/** Server: the team for this player (their menu choice, else the smaller team). Stored on their Player State. */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Arena")
	int32 PickTeam(AController* Player);

	/** Server: set this mode's own scores back to zero for the next round. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Arena")
	void ResetMatch();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Arena")
	float RematchDelay = 12.f;

	/** Longest time the server waits for players before the first round starts. The host can change it. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Arena")
	float LobbyWait = 60.f;

	UFUNCTION(BlueprintPure, Category = "Arena")
	bool IsServerFull();

	/** Server: the host changed the settings, so work out the start time again. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Arena")
	void LobbySettingsChanged();

	void ApplyHostSettings(const FString& Password, int32 ScoreToWin, int32 MaxPlayers, int32 LobbyWaitSeconds);
	void Kick(APlayerController* Target);
	void HandleMatchWon();

	virtual FString InitNewPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, const FString& Options, const FString& Portal) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void Logout(AController* Exiting) override;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandlePlayerVerified(APlayerController* PlayerController, const FString& PlayerId, const FString& DisplayName);

	void Rematch();

	/** Backend ids of kicked players: they are kicked again if they come back. */
	TSet<FString> Banned;
};
