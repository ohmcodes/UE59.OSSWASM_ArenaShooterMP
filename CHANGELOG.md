# Changelog

## 2026-12-12

### Fixed
- Third-person aim was twisted about 30 degrees to the side for other players and AI. `ABP_TP_Pistol` and `ABP_TP_Rifle` now use mesh space rotation blend on the `Layered blend per bone` node.
- Third-person rifle and grenade launcher did not sit in the hands.
- Third-person rifle aim now points closer to where the shooter is looking.

### Added
- `ABP_TP_AssaultRifle`: rifle-only copy of `ABP_TP_Rifle` with a small upper-body aim correction.

### Changed
- The third-person weapon attach in `BP_ShooterCharacter` and `BP_ShooterNPC` keeps each weapon's own `TP_Weapon` transform as a grip offset.

### Also included
- Earlier uncommitted work on `BP_ShooterPickup`, `BP_ShooterWeaponBase`, the projectile Blueprints and `BP_WobbleTarget`. It is not described here.
