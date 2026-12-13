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
| Menu level and widgets (Blueprint) | `Content/Menu/` |
| Server rules (C++) | `Source/OSSW_ArenaShooter/ArenaMatch.*` |
| Menu choices and login options (C++) | `Source/OSSW_ArenaShooter/ArenaSession.*` |

The server list widgets are copies of the plugin's premade ones (their parent classes do the listing and joining).
Invite code and create game use the plugin's `Join By Invite Code` and `Create Game` nodes.

## Why it is built this way
- **UI is Blueprint, rules are C++.** A dedicated server target needs C++ anyway, and password rejection and kicking are not available to Blueprint.
- **Team and password travel in the login URL** (`ArenaLocalPlayer`), so a wrong password is refused before a player spawns.
- **Settings are sent after joining.** A server started by the backend cannot receive them on its command line, so the creator's game sends them once. The server accepts them from the host only.
- **Rematch resets in place.** Travelling would make every client reconnect with a join ticket that was already used.

## Server command line
`-ArenaPassword=abc -ArenaScore=20` on top of the plugin's options (`-WasmOssMaxPlayers=`, `-WasmOssServerKey=` ...).
Test clients: `127.0.0.1:7777 -game -ArenaTeam=1 -ArenaJoinPassword=abc`.

## Limits
- The first player to join is the host. In a public online game someone else could join before the creator.
- Kick bans last for that server run and only work for backend (ticket) joins. LAN players can rejoin.
- Passwords allow letters, digits, `-` and `_`, and are visible in server logs.
- LAN games show the PC name, not the menu name.
