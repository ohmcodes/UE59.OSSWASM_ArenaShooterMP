# UE59.OSSWASM_ArenaShooterMP
Showcase to OSS WASM using Unreal Engine Template Arena Shooter.

Team shooter for browser and PC: four match types, bots, server list, invite codes, passwords, teams and host kick.

Gameplay is Blueprint only; `Source/` holds just the default game module and targets. The earlier C++ version is kept in `Backup/Source-2026-12-14-full/`.

## Requirements
- Unreal Engine 5.9 (installed build for editing).
- A 5.9 **source** engine to package the dedicated server and web client (both must come from the same engine).
- The [OSS WASM plugin](https://github.com/ohmcodes/UE59.Plugin.OSS.WASM) in `Plugins/OnlineSubsystemWASM` (not part of this repository) and a backend for it (`Project Settings > Plugins > OSS WASM`).
- Linux server: Epic's cross-compile toolchain (`LINUX_MULTIARCH_ROOT`). Web: emsdk 6.0.10 (`WASM_EMSDK_ROOT`).

## Build
```powershell
.\Tools\BuildEditor.ps1            # compiles the editor target with the project (and the plugin); -FromSource uses the source engine
.\Tools\PackageServer.ps1          # Packaged\Development\LinuxServer.tar.gz (add -Configuration Shipping for release)
.\Tools\PackageWeb.ps1             # Packaged\Web
```
Engine paths are in `Tools/Env.ps1` (override with `UE_EDITOR_ENGINE`, `UE_SOURCE_ENGINE`).

## Docs
- [User guide](docs/USER_GUIDE.md)
- [Features](FEATURES.md)
- [Changelog](CHANGELOG.md)
- [Developer guide](docs/DEV_GUIDE.md)
- [Step by step: aim, weapons and replication](docs/STEP_BY_STEP.md)
