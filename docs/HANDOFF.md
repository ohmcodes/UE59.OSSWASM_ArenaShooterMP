# Handoff (2026-12-13)

UE 5.9 multiplayer arena shooter showing off the OSS WASM plugin. Menu: `Content/Menu/Lvl_MainMenu`. Arena: `Content/Variant_Shooter/Lvl_ArenaShooterMP`.
Design and limits: `docs/DEV_GUIDE.md`. Weapon and replication details: `docs/STEP_BY_STEP.md`.

## Done

- Menu, team choice, server list, invite-code join, create game (score, max players, password), LAN host.
- In-game menu (M / Tab), host kick, win / lose screen, rematch after 12 s.
- C++ module `Source/OSSW_ArenaShooter` + Server target. Linux server packaged: `Packaged/LinuxServer.tar.gz`.
- Tested in PIE (listen server, 3 players) and with a headless editor server: password, teams, host settings, win, rematch, kick.

## Not tested

- Linux server running (no WSL or Linux host on this PC).
- Online flow through the backend: upload the Linux build in the portal (Hosting), turn managed servers on, then Create Game / invite code / server list.
- Web build: only the menu and guest login were checked in a browser, not a match.

## Commands

`Tools\BuildEditor.ps1`, `Tools\PackageServer.ps1`, `Tools\PackageWeb.ps1` (close the editor first).
The source-engine packaging overwrites the editor binaries: run `Tools\BuildEditor.ps1` again before opening the installed editor.

## Gotchas

- Server and web client must both come from the source engine (`D:\UE5 Source\UE59_SRC`).
- Editor MCP server: `http://127.0.0.1:8000/mcp` while the editor is open.
- `GameId` / `BuildKey` for the backend are in `Config/DefaultGame.ini` (public values).

## Git rules

- Author `ohmcodes <ohmcodes@gmail.com>`, trailer `Co-authored-by: Mark-Oasan <markoasan@gmail.com>`, no Claude co-author.
- Set `GCM_INTERACTIVE=never` before push or fetch.
