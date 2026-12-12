# Changelog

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
