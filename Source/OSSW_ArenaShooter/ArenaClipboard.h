#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "ArenaClipboard.generated.h"

/** The one C++ helper in the game module: Blueprint has no clipboard node. Not gameplay. */
UCLASS()
class UArenaClipboard : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Call from a button click: a browser only allows the copy after a click or key press. */
	UFUNCTION(BlueprintCallable, Category = "Arena")
	static void CopyTextToClipboard(const FString& Text);
};
