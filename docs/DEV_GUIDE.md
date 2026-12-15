# Developer guide: third-person aim and weapon grip

Paths are under `Content/Variant_Shooter/`.

## Which asset drives what

| Weapon | Third-person anim Blueprint | `TP_Weapon` location (X, Y, Z) | `TP_Weapon` rotation (Pitch, Yaw, Roll) |
|---|---|---|---|
| Pistol | `Anims/ABP_TP_Pistol` | 0, 0, 0 | 0, 0, 0 |
| Assault rifle | `Anims/ABP_TP_AssaultRifle` | 1.37, 0.21, -0.95 | 12.96, 3.33, 11.53 |
| Grenade launcher | `Anims/ABP_TP_Rifle` | 1.37, 0.21, -0.95 | 14.67, -6.24, 9.24 |

The weapon picks its anim Blueprint with `Third Person Anim Instance` in its class defaults.

## Where to adjust

- **Gun sits wrong in the hands:** `TP_Weapon` transform in `Blueprints/Pickups/Weapons/BP_ShooterWeapon_*`.
- **Rifle points the wrong way but the grip is right:** the `Transform (Modify) Bone` node on `spine_03` in `ABP_TP_AssaultRifle`. It is additive, in component space. Now Yaw -6 (negative turns left), Roll -3 (negative tilts up).
- **Wrong only when looking up or down:** `PitchN` in the anim Blueprint's EventGraph.

## Why it is built this way

- **Mesh space rotation blend** must stay on. The aim animations turn the hips and counter-rotate the spine. A local-space blend over the unarmed idle keeps only the counter-rotation and twists the upper body about 30 degrees.
- **Attach rule** for the third-person weapon is `Keep Relative` for location and rotation. With `Snap to Target`, the `TP_Weapon` transform is ignored.
- The character mesh `SKM_Manny_Simple` has no `weapon_r` bone, so weapons attach to the `HandGrip_R` socket and are corrected by the offset.
- **Rifle has its own anim Blueprint** so its correction does not move the grenade launcher.

## Limits

- The gun is held below the eyes, so no fixed rotation looks exactly aimed at every distance. The rifle correction is tuned for close range, about 2 to 3 m.
- `PitchN` is the sine of the look pitch, while the aim offset blends evenly from -1 to 1. The pose over-rotates at middle angles. `Normalize Axis(pitch) / 90` would be linear. Not changed yet.
- Judge angles in the running anim Blueprint, not the raw aim animation: they differ by several degrees.

# Developer guide: menus and match rules

## What lives where

| Part | Where |
|---|---|
| Menu level and widgets | `Content/Menu/` |
| Server rules (match, teams, password, kick, win) | `BP_ShooterGameMode`, `BP_ShooterGameState`, `BP_FirstPersonPlayerController` |
| Pawn spawn and kick handling | `BP_ShooterCharacter`, `BP_FirstPersonPlayerController` |
| Game instance and player state | `Content/Menu/BP_ArenaGameInstance`, `BP_ArenaPlayerState` |
| Match timer and countdown | `Content/Menu/WBP_MatchTimer`; the start time is `MatchStartTime` in `BP_ShooterGameState`, set by `BP_ShooterGameMode` |
| Lobby waiting time and early start | `BP_ShooterGameMode`; host setting from Create a game |
| Names above characters, team colour in HUD | `Content/Variant_Shooter/Blueprints/BP_ArenaHUD` |
| itch.io / guest buttons, link and unlink | events in `Content/Menu/WBP_MainMenu`; `BP_ArenaAccountSave` remembers which is in use |
| Leaderboard | kills are sent by the dedicated server from `BP_ShooterGameMode` to `LeaderboardBoard` (`g_G70P6AkvQTMU`); the menu button uses the plugin node Get Leaderboard Page Url |
| Web page template | `Build/Wasm/Template` (`index.html`, `arena-page.js`); hides the itch OAuth link box once the mouse is captured or the player returns to the tab |
| Original sound | `Content/Variant_Shooter/Audio/S_FoamBlaster` (synthesized, original) |

The server list widgets are copies of the plugin's premade ones (their parent classes do the listing and joining).
Invite code and create game use the plugin's `Join By Invite Code` and `Create Game` nodes.

## Why it is built this way
- **Blueprint gameplay, by choice.** The C++ version is in `Backup/Source-2026-12-14-full/`. Everything runs from Blueprint now.
- **Team and password travel in the login URL options**, so a wrong password is refused before a player spawns.
- **Password and kick are enforced by not spawning or destroying the pawn**, and by telling the client to leave. This is weaker than C++ rules: a modified client could stay connected without a pawn.
- **Settings are sent after joining.** A server started by the backend cannot receive them on its command line, so the creator's game sends them once. The server accepts them from the host only.
- **Rematch resets in place.** Travelling would make every client reconnect with a join ticket that was already used.

## Server command line
`-ArenaPassword=abc -ArenaScore=20` on top of the plugin's options (`-WasmOssMaxPlayers=`, `-WasmOssServerKey=` ...).
Test clients: `127.0.0.1:7777 -game -ArenaTeam=1 -ArenaJoinPassword=abc`.

## Limits
- The first player to join is the host. In a public online game someone else could join before the creator.
- Kick bans last for that server run and only ban players with a backend ticket. Others can rejoin.
- `Source/` holds only the default game module (`OSSW_ArenaShooter`, no gameplay code) and three `.Target.cs` files. Keep them: the server target turns on logging and console in Shipping, and targets pointing at the engine's `UnrealGame` module instead gave a Linux server that crashed on start (exit code 139).
- Passwords allow letters, digits, `-` and `_`, and are visible in server logs.
- Matches started straight from the editor show the PC name above characters.
