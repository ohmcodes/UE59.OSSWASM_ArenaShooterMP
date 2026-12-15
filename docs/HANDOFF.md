# Handoff (2026-12-14)

UE 5.9 Blueprint-only team shooter showing off the OSS WASM plugin. Menu: `Content/Menu/Lvl_MainMenu`. Arena: `Content/Variant_Shooter/Lvl_ArenaShooterMP`.
Design and limits: `docs/DEV_GUIDE.md`. Player guide: `docs/USER_GUIDE.md`.

## Request being worked through (milestones)

**M1 done** (committed): restart match, copy invite code, solo player extends the lobby timer, lock-on-start with join requests (Accept / Deny), kicked players can be re-admitted, team choice fix, overall leaderboard totals.

**M2 done**: pause-menu team change, scoreboard and deaths on the HUD, spawn protection until a gun is picked up (blinks), 2 s reload with bar. Also fixed: `Kills` was not replicated. Passed in two-client PIE by script (not yet played by hand with mouse and keyboard; web build not repackaged).

The web leaderboard is an overall total across matches, not this match; that can explain "red team won but a different player on the leaderboard".

**M3 done, one part blocked**: guest / itch.io name toggle in `WBP_MainMenu`. After linking, the itch.io name only arrives if the backend returns `itchName` from `GET /v1/me`, which `ohmcodes/Node.OSSWASMBackend` does not do yet (needs a backend change; see DEV_GUIDE Limits). itch.io friends list: not possible (no API).

**M4 done**: four match types, bots (auto-fill, Add Red / Blue bot, Remove), Tab hides the scoreboard. Passed in two-client PIE by script: bot combat and scoring, uneven hand-picked teams, non-host ignored, restart with bots, auto-fill on team switch, Elimination round, Timed win and sudden death, One-Shot.
**Not tested:** by hand with mouse and keyboard, the match-type combo to server path through the real menu, an Elimination match played to the final round, the itch name toggle, web / Linux builds (repackage).

## Testing

- Editor with MCP: start `UnrealEditor.exe <uproject> -EnablePlugins=ModelContextProtocol,AllToolsets -ModelContextProtocolStartServer -ModelContextProtocolPort=8000` (command line only; never add AllToolsets to the .uproject).
- PIE: `LevelEditorPlaySettings` PIE_CLIENT with 2 clients. Drive rules with editor Python (`call_method` on the server's game mode). Temporarily set variables instance-editable to set them from Python, then revert.
- The first client is the host. `UnrealEditor` screenshots do not show UMG: export widget previews instead.
- M1 passed in PIE: team choice, lock/accept, restart, solo timer extension.
- **Not tested:** clipboard (needs a real invite code; web too), the lock checkbox from the menu, a kicked player reconnecting, leaderboard totals against the live backend.

## Graph editing notes

- Login calls `ChoosePlayerStart` before the menu choice arrives, and restarts reuse that start spot: spawn with `SpawnOnTeam`.
- Respawn is in `BP_ShooterPlayerController.OnDestroyed_Event` (not `RestartPlayer`).
- Widget labels set from graphs need `bIsVariable`. Server subsystem is null in PIE: guard before use.
- `shot showui` writes nothing while the editor window is minimised. To see the HUD and UMG, capture the PIE window with `PrintWindow` (flag 2); client 2 has its own window.
- New function graphs need `AddFunctionGraph` (`graphName`) before the DSL can write them.
- A pure node is re-run at each use: after changing a variable, do not reuse a bind computed from it.
- DSL writes upsert by event; new RPC events need `SetEventReplication` afterwards. Stop PIE before writing graphs.

## Older items not verified

Password rejection, firing sound, itch link/unlink against the live backend, the web and Linux builds (older than these changes; repackage). Enable the leaderboard page in the backend portal.

## Commands

`Tools\BuildEditor.ps1` (`-FromSource`), `Tools\PackageServer.ps1`, `Tools\PackageWeb.ps1`. Close the editor first. Server and web client must come from the source engine; after packaging, rebuild the editor target.

## Git

Branch `fix/tp-aim-alignment`. M1 is commit `e524d52`, M2 is `bd87fcb`, M3 and M4 are the commit after it. `Backup/` is left untracked.
Author `ohmcodes <ohmcodes@gmail.com>`, trailer `Co-authored-by: Mark-Oasan <markoasan@gmail.com>`, no Claude co-author.
