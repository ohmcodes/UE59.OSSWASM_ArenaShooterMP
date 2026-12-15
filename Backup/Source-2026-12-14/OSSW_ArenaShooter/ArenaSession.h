// Client side: what the player picked in the menu, and how it reaches the server.
#pragma once

#include "CoreMinimal.h"
#include "Engine/LocalPlayer.h"
#include "Engine/EngineBaseTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GameFramework/SaveGame.h"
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
	FString HostPassword;

	/** Why the player was last sent back to the menu. */
	FString LastError;

private:
	void OnNetworkFailure(UWorld* World, class UNetDriver* Driver, ENetworkFailure::Type Type, const FString& Error);
	FDelegateHandle FailureHandle;
};

UENUM(BlueprintType)
enum class EArenaLogin : uint8
{
	/** Keep the current login, else resume the last one, else log in as a guest. */
	Auto,
	/** Opens itch.io in the browser. Call straight from a button click. */
	Itch,
	/** The guest player of this device, with the random name the backend gave it (or the one typed since). */
	Guest,
	/** Guest, renamed to Name. */
	Rename
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FArenaLoginResult, const FString&, DisplayName, bool, bItch, const FString&, Error);

/** The main menu's logins. */
UCLASS()
class OSSW_ARENASHOOTER_API UArenaLoginAction : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FArenaLoginResult OnSuccess;

	UPROPERTY(BlueprintAssignable)
	FArenaLoginResult OnFailure;

	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (BlueprintInternalUseOnly = "true", WorldContext = "WorldContext"))
	static UArenaLoginAction* ArenaLogin(UObject* WorldContext, EArenaLogin Mode, const FString& Name);

	virtual void Activate() override;

private:
	void Finish(bool bSuccess, bool bItch, const FString& Error);
	void LoginAsGuest(const FString& NewName);

	UPROPERTY()
	TObjectPtr<UObject> Context;

	EArenaLogin Mode = EArenaLogin::Auto;
	FString Name;
};

/** Remembers that the saved login is an itch.io one, to label it after a restart. */
UCLASS()
class OSSW_ARENASHOOTER_API UArenaAccountSave : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY()
	bool bItch = false;
};

/** Adds the chosen team and password to the login URL of every join, and names LAN players after their login. */
UCLASS()
class OSSW_ARENASHOOTER_API UArenaLocalPlayer : public ULocalPlayer
{
	GENERATED_BODY()

public:
	virtual FString GetGameLoginOptions() const override;
	virtual FString GetNickname() const override;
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
	static void SetHostSettings(const UObject* WorldContext, int32 Team, const FString& Password, int32 ScoreToWin, int32 MaxPlayers);

	/** Returns the last kick / join error and clears it. */
	UFUNCTION(BlueprintCallable, Category = "Arena", meta = (WorldContext = "WorldContext"))
	static FString ConsumeLastError(const UObject* WorldContext);

	/** Letters, digits, - and _ only: passwords travel in the login URL. */
	UFUNCTION(BlueprintPure, Category = "Arena")
	static FString CleanPassword(const FString& Password);
};
