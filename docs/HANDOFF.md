# Handoff (2026-12-14)

UE 5.9 Blueprint-only team deathmatch showing off the OSS WASM plugin. Menu: `Content/Menu/Lvl_MainMenu`. Arena: `Content/Variant_Shooter/Lvl_ArenaShooterMP`.
Design and limits: `docs/DEV_GUIDE.md`. Weapon and replication: `docs/STEP_BY_STEP.md`. Player guide: `docs/USER_GUIDE.md`.

## Done

- Gameplay is Blueprint only. `Source/` holds the default game module and three targets (server: logging and console in Shipping).
- Lobby: waiting time (default 60 s, host sets 10-600 s), then a 10 s countdown. Early start when full, on Enter, or pause-menu "Start match now". Rematch after a win with a 10 s countdown.
- Pause menu (P, Tab, Esc, Pause) with Quit game. Host kick.
- Team colour in HUD, names above characters, match timer.
- Server list password field.
- itch.io: Sign in, Use guest name, Link / Unlink (needs the updated backend, account linking).
- Leaderboard: the dedicated server submits kills to board `g_G70P6AkvQTMU` (`BP_ShooterGameMode.LeaderboardBoard`). Main menu button opens the page via Get Leaderboard Page Url.
- Foam-blaster sound is original (`Content/Variant_Shooter/Audio/S_FoamBlaster`). No `CREDITS.md` exists, so none was added.
- Web template `Build/Wasm/Template` hides the itch OAuth link box once the mouse is captured or the player returns to the tab.

## Verified in Play-In-Editor (2 clients)

- Join, spawn, teams. All countdown triggers. Win and rematch. Pause open and close. Host kick (non-host kick ignored). Menu guest login.

## Not verified

- Password rejection. Firing sound audible.
- Link / Unlink flow and itch login against the live backend.
- Score submission. Leaderboard page (live backend may not serve it yet).
- Playing the new web build in a browser (packaged 2026-12-14, Shipping, not run). `Packaged/Web/Wasm.zip` is older than this build.
- Running the new Linux server (packaged 2026-12-14, Shipping: `Packaged/Shipping/LinuxServer.tar.gz`, not run).
- Backend flow: upload the Linux build in the portal (Hosting), turn managed servers on, then Create Game, invite code, server list.

## Known limits (Blueprint only)

- Password and kick work by not spawning or destroying the pawn and telling the client to leave. A modified client could stay connected without a pawn.
- Kick bans only players with a backend ticket.

## To do

- On a hosted backend, enable the leaderboard page in the portal (game > Overview).

## Commands

`Tools\BuildEditor.ps1` (compiles the editor target with the project; `-FromSource` for the source engine), `Tools\PackageServer.ps1`, `Tools\PackageWeb.ps1`. Close the editor first.
Source-engine packaging overwrites the editor binaries: run `Tools\BuildEditor.ps1` again before opening the installed editor.

## Gotchas

- Editor MCP: `http://127.0.0.1:8000/mcp` while the editor is open.
- Writing Blueprint graphs with the graph DSL while Play-In-Editor runs (or right after reparenting) crashed the editor. Stop PIE first, and save after each write.
- Server and web client must both come from the source engine (`D:\UE5 Source\UE59_SRC`).
- Never enable `AllToolsets` (the Wasm cook fails).
- `GameId` / `BuildKey` for the backend are in `Config/DefaultGame.ini` (public values).

## Git rules

- Branch `fix/tp-aim-alignment`. Nothing committed yet.
- Author `ohmcodes <ohmcodes@gmail.com>`, trailer `Co-authored-by: Mark-Oasan <markoasan@gmail.com>`, no Claude co-author.
- Set `GCM_INTERACTIVE=never` before push or fetch.
