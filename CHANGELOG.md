# Changelog

## 2026-12-14

### Added
- Match types chosen at Create a game: Team Deathmatch, Elimination (rounds, one life), Timed Deathmatch (sudden death on a tie), One-Shot.
- Bots: **Fill the teams with bots** at Create a game; **Add Red bot** / **Add Blue bot** and **Remove** in the pause menu.
- **Tab** hides or shows the scoreboard.
- After linking to itch.io the name becomes the itch.io name, and the menu button switches between the guest and itch.io names (needs the backend to send `itchName`).
- Pause menu **Switch to Red / Blue team**.
- Scoreboard at the top right (name, kills, deaths, team colour) and your own kills and deaths under the team name.
- Spawn protection: no damage until you pick up a gun; the character blinks on all clients.
- A 2-second reload when a magazine empties, with a progress bar. Before, it refilled instantly.
- Match timer at the top of the screen, and a 10-second countdown with beeps before a match. Players cannot walk or be hurt until it ends.
- Player names above other characters, in team color (`BP_ArenaHUD`).
- Main menu buttons **Sign in with itch.io** and **Use guest name** (restores the original guest name). The login is kept after a match.
- **Link this guest to itch.io / Unlink itch.io** keeps guest progress. If that itch account already has progress, use Sign in instead (no merge). Needs the updated backend.
- Lobby: waiting time (default 60 s, host sets 10-600 s in Create a game) shown as "Waiting for players", then a 10-second countdown. The countdown also starts when max players is reached, or when the host presses Enter or **Start match now** in the pause menu.
- Pause menu (P, Esc or Pause) with **Quit game**.
- Team colour in the HUD.
- Password field in the server list for locked servers.
- Kills are submitted to the leaderboard through the OSS WASM plugin. Main menu **Leaderboard** opens the leaderboard page.
- Original synthesized foam-blaster firing sound.
- Rematch after a win with a 10-second countdown.
- Pause menu **Restart match** (host): scores and kills reset, everyone respawns after a 10-second countdown.
- Pause menu **Copy invite code** button, shown when there is a code.
- Create a game: **Lock the game once it starts**. Late joiners wait; the host sees "[Wants to join] name" in the pause menu, with Accept / Deny.
- Kicked players who come back wait as a join request the host can Accept. Without a backend ticket the match is by player name.

### Fixed
- Per-player kill counts were not replicated, so other machines did not see them.

### Changed
- Gameplay is Blueprint only. The C++ rules were removed; `Source/` keeps the default game module, the `ArenaClipboard` helper (copy invite code) and the targets. Rules now live in `BP_ShooterGameMode`, `BP_ShooterGameState`, `BP_FirstPersonPlayerController`, `BP_ShooterCharacter`, `BP_ArenaGameInstance` and `BP_ArenaPlayerState`. The C++ version is in `Backup/Source-2026-12-14-full/`.
- `Tools/BuildEditor.ps1` builds the editor target with the project (compiles the plugin).
- With only one player, the lobby waiting time restarts instead of starting the match. The host can still start it manually.
- Leaderboard is an overall kill total: the dedicated server reads the board (top 100), adds this match's kills and submits the total. The board keeps the highest value. Submitted on match win and on host restart; kills of players who leave mid-match are not counted.
- Kick is no longer a ban until the server restarts (see Added: join request).

### Removed
- **Host on this PC (LAN)**: the game is web-only.
- C++ module `OSSW_ArenaShooter` and the `Game`, `Editor` and `Server` build targets.

### Fixed
- A player who left or was kicked could leave behind a new character that nobody controlled.
- A dedicated server never creates local players of its own.
- Team choice (Red / Blue) in the menu was ignored. The team is now picked when joining (`BP_ShooterGameMode` event `SpawnOnTeam` -> `PickTeam`).

## 2026-12-13

### Added
- Main menu level `Content/Menu/Lvl_MainMenu` with Blueprint widgets: main menu, server list, join by invite code, create game.
- Team choice before joining, password-protected games, max players, score to win.
- In-game menu (M or Tab) with invite code, player list and host kick. Kicked players see why.
- Victory / Defeat screen; a new round starts after 12 seconds.
- C++ module `OSSW_ArenaShooter` with the server rules, and `Game`, `Editor` and `Server` build targets.
- `Tools/` scripts to build the editor and package the server and web client.

### Changed
- The game now starts in the main menu; dedicated servers start in `Lvl_ArenaShooterMP`.
- `BP_ShooterGameMode`, `BP_ShooterGameState` and `BP_FirstPersonPlayerController` now inherit from the Arena C++ classes.
- The web client cooks the mobile forward tier only.

## 2026-12-12

### Fixed
- Switching weapons is now seen by other players (`Equipped Weapon Class` in `BP_ShooterCharacter`).
- Fixed: the physics cubes in the multiplayer level moved differently on each machine.
- Added a team kill counter under the scoreboard.
- Fixed: clients could show a different weapon from the one a player really held, because each machine ran pickups on its own.
- Teams are balanced when players join, spawn on their own side (RED/BLUE starts) and are colored red or blue.
- Fixed: in automatic fire only the first rifle shot did damage, because later shots hit the spent bullets.
- Health, health bar, death, respawn and score are now replicated to clients, for players and AI health.
- New `BP_ShooterGameState` holds the team scores.
- Third-person aim was twisted about 30 degrees to the side for other players and AI. `ABP_TP_Pistol` and `ABP_TP_Rifle` now use mesh space rotation blend on the `Layered blend per bone` node.
- Third-person rifle and grenade launcher did not sit in the hands.
- Third-person rifle aim now points closer to where the shooter is looking.

### Added
- `ABP_TP_AssaultRifle`: rifle-only copy of `ABP_TP_Rifle` with a small upper-body aim correction.

### Changed
- The third-person weapon attach in `BP_ShooterCharacter` and `BP_ShooterNPC` keeps each weapon's own `TP_Weapon` transform as a grip offset.

### Also included
- Earlier uncommitted work on `BP_ShooterPickup`, `BP_ShooterWeaponBase`, the projectile Blueprints and `BP_WobbleTarget`. It is not described here.
