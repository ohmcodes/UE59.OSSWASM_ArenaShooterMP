# ArenaShooter MP

- Engine: `D:\UE5 Engines\UE_5.9` (editing). Server and web client: source engine `D:\UE5 Source\UE59_SRC`.
- Commands: `Tools\BuildEditor.ps1` (`-FromSource`), `Tools\PackageServer.ps1`, `Tools\PackageWeb.ps1`. Close the editor first.
- `Plugins/OnlineSubsystemWASM` is its own repository (gitignored): do not edit it here.
- UI in Blueprint (`Content/Menu/`); server rules in C++ (`Source/`). See `docs/DEV_GUIDE.md`.
- Never enable `AllToolsets`: the Wasm cook fails.
- Git: author `ohmcodes <ohmcodes@gmail.com>`, trailer `Co-authored-by: Mark-Oasan <markoasan@gmail.com>`, no Claude co-author.
