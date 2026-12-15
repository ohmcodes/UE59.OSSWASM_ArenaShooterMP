#include "ArenaClipboard.h"

#if PLATFORM_WASM
#include <emscripten/em_asm.h>
#include <emscripten/threading.h>
#else
#include "HAL/PlatformApplicationMisc.h"
#endif

void UArenaClipboard::CopyTextToClipboard(const FString& Text)
{
#if PLATFORM_WASM
	// The engine has no web clipboard. A refused write is retried on the next click or key press.
	MAIN_THREAD_EM_ASM({
		var Text = UTF8ToString($0);
		if (!navigator.clipboard) { return; }
		navigator.clipboard.writeText(Text).catch(function() {
			var Retry = function() {
				removeEventListener('keydown', Retry, true);
				removeEventListener('pointerdown', Retry, true);
				navigator.clipboard.writeText(Text).catch(function() {});
			};
			addEventListener('keydown', Retry, true);
			addEventListener('pointerdown', Retry, true);
		});
	}, TCHAR_TO_UTF8(*Text));
#elif !UE_SERVER
	FPlatformApplicationMisc::ClipboardCopy(*Text);
#endif
}
