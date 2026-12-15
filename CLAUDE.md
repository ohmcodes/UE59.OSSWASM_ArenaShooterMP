# ArenaShooter MP

- Engine: `D:\UE5 Engines\UE_5.9` (editing). Server and web client: source engine `D:\UE5 Source\UE59_SRC`.
- Commands: `Tools\BuildEditor.ps1` (`-FromSource`), `Tools\PackageServer.ps1`, `Tools\PackageWeb.ps1`. Close the editor first.
- `Plugins/OnlineSubsystemWASM` is its own repository (gitignored): do not edit it here.
- Gameplay is Blueprint only. `Source/` holds just the default game module and three targets (needed to build the server and the .sln): keep them, and add no gameplay C++ without asking. The old C++ is in `Backup/Source-2026-12-14-full/`. Rules are in `BP_ShooterGameMode`, `BP_ShooterGameState`, `BP_FirstPersonPlayerController`, `BP_ShooterCharacter`, `Content/Menu/BP_ArenaGameInstance`, `BP_ArenaPlayerState`. See `docs/DEV_GUIDE.md`.
- Never enable `AllToolsets`: the Wasm cook fails.
- Git: author `ohmcodes <ohmcodes@gmail.com>`, trailer `Co-authored-by: Mark-Oasan <markoasan@gmail.com>`, no Claude co-author.
