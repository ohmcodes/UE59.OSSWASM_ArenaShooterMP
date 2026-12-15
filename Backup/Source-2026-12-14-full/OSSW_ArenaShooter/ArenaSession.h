// Client side: what the player picked in the menu, and how it reaches the server.
#pragma once

#include "CoreMinimal.h"
#include "Engine/LocalPlayer.h"
#include "Engine/EngineBaseTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ArenaSession.generated.h"

/** Menu choices, kept across map travel. */
UCLASS()
class OSSW_ARENASHOOTER_API UArenaSessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	static UArenaSessionSubsystem* Get(const UObject* WorldContext);

	/** 0 = red, 1 = blue, -1 = let the server balance. */
	int32 Team = -1;
	FString Password;

	/** Settings of a game this player is creating. Sent to the server once, after joining it. */
	bool bHasHostSettings = false;
	int32 ScoreToWin = 20;
	int32 MaxPlayers = 8;
	int32 LobbyWaitSeconds = 60;
	FString HostPassword;

	/** Why the player was last sent back to the menu. */
	FString LastError;

private:
	void OnNetworkFailure(UWorld* World, class UNetDriver* Driver, ENetworkFailure::Type Type, const FString& Error);
	FDelegateHandle FailureHandle;
};

/** Adds the chosen team and password to the login URL of every join. */
UCLASS()
class OSSW_ARENASHOOTER_API UArenaLocalPlayer : public ULocalPlayer
{
	GENERATED_BODY()

public:
	virtual FString GetGameLoginOptions() const override;
};

UCLASS()
class OSSW_ARENASHOOTER_API UArenaStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Call before joining a game. Also forgets any pending host settings. */
	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (WorldContext = "WorldContext"))
	static void SetJoinOptions(const UObject* WorldContext, int32 Team, const FString& Password);

	/** Call before creating a game. An empty password means an open game. */
	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (WorldContext = "WorldContext"))
	static void SetHostSettings(const UObject* WorldContext, int32 Team, const FString& Password, int32 ScoreToWin, int32 MaxPlayers, int32 LobbyWaitSeconds = 60);

	/** Returns the last kick / join error and clears it. */
	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (WorldContext = "WorldContext"))
	static FString ConsumeLastError(const UObject* WorldContext);

	/** Stops a pending itch.io login and removes the web page's "Open the link" box. */
	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (WorldContext = "WorldContext"))
	static void CancelItchLogin(const UObject* WorldContext);

	/** Web only: removes the "Open the link" box the page shows when the browser blocks the login tab. */
	UFUNCTION(BlueprintCallable, Category = "Arena")
	static void HideLoginLink();

	/** Letters, digits, - and _ only: passwords travel in the login URL. */
	UFUNCTION(BlueprintPure, Category = "Arena")
	static FString CleanPassword(const FString& Password);
};
