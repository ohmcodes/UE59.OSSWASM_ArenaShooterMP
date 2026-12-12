# Step by step: aim, weapons and multiplayer replication

Every change made on 2026-12-12, in the order to redo it. All paths start at `Content/Variant_Shooter/`.
For what to tune and why, see [DEV_GUIDE.md](DEV_GUIDE.md).

## Files changed

| File | Steps |
|---|---|
| `Anims/ABP_TP_Pistol.uasset` | 1 |
| `Anims/ABP_TP_Rifle.uasset` | 1 |
| `Blueprints/BP_ShooterCharacter.uasset` | 2, 5 |
| `Blueprints/AI/BP_ShooterNPC.uasset` | 2 |
| `Blueprints/Pickups/Weapons/BP_ShooterWeapon_Rifle.uasset` | 3, 4 |
| `Blueprints/Pickups/Weapons/BP_ShooterWeapon_GrenadeLauncher.uasset` | 3 |
| `Anims/ABP_TP_AssaultRifle.uasset` (new) | 4 |
| `Blueprints/Pickups/BP_ShooterWeaponBase.uasset` | 6 |
| `Blueprints/Pickups/Projectiles/BP_ShooterProjectileBase.uasset`, `..._Bullet.uasset` | 6 |
| `Blueprints/BP_ShooterCharacter.uasset` | 6, 8 |
| `Blueprints/AI/BP_ShooterNPC.uasset` | 8 |
| `Blueprints/BP_ShooterGameState.uasset` (new), `BP_ShooterGameMode.uasset`, `UI/UI_Shooter.uasset` | 9 |

`BP_ShooterPickup`, `BP_ShooterProjectile_Grenade` and `BP_WobbleTarget` were also saved in the first commit, but no logic change shows in their graphs.

## 1. Upper body twisted to the side

Open `Anims/ABP_TP_Pistol`, then do the same in `Anims/ABP_TP_Rifle`.

1. Open **AnimGraph**.
2. Select the **Layered blend per bone** node.
3. In Details, tick **Mesh Space Rotation Blend**.
4. Compile and Save.

## 2. Let each weapon set its own grip

Open `Blueprints/BP_ShooterCharacter`, then `Blueprints/AI/BP_ShooterNPC`.

1. In the Event Graph, find the event **Attach Weapon Meshes**.
2. Find the **Attach Component To Component** node whose target is **Third Person Mesh** (socket `HandGrip_R`).
3. Set **Location Rule** = `Keep Relative`, **Rotation Rule** = `Keep Relative`, **Scale Rule** = `Keep Relative`.
4. Leave the First Person Mesh node on `Snap to Target`.
5. Compile and Save.

## 3. Grip offsets

Open the weapon Blueprint, select **TP_Weapon** in Components, set Details > Transform.

| Blueprint in `Blueprints/Pickups/Weapons/` | Location X, Y, Z | Rotation Pitch, Yaw, Roll |
|---|---|---|
| `BP_ShooterWeapon_Rifle` | 1.37, 0.21, -0.95 | 12.96, 3.33, 11.53 |
| `BP_ShooterWeapon_GrenadeLauncher` | 1.37, 0.21, -0.95 | 14.67, -6.24, 9.24 |

The Details panel lists rotation as X = Roll, Y = Pitch, Z = Yaw.

## 4. Rifle-only aim correction

1. In the Content Browser, right-click `Anims/ABP_TP_Rifle` > **Duplicate**, name it `ABP_TP_AssaultRifle`.
2. Open it, go to **AnimGraph**.
3. Break the wire from **Layered blend per bone** to **Output Pose**.
4. Add **Transform (Modify) Bone**. Wire Layered blend > Transform (Modify) Bone > Output Pose. The editor adds **Local To Component** and **Component To Local** by itself.
5. Set on the node:
   - Bone to Modify: `spine_03`
   - Translation Mode: `Ignore`, Scale Mode: `Ignore`
   - Rotation Mode: `Add to Existing`
   - Rotation Space: `Component Space`
   - Rotation: Pitch `0`, Yaw `-6`, Roll `-3`
6. Compile and Save.
7. Open `BP_ShooterWeapon_Rifle` > **Class Defaults** > set **Third Person Anim Instance** = `ABP_TP_AssaultRifle`.
8. Compile and Save.

Negative Yaw turns left. Negative Roll tilts up.

## 5. Weapon switching seen by other players

**The problem:** weapons are not replicated actors. Each machine spawns its own copies, and the swap input only runs on the switching player's machine.

**The fix:** the server keeps the class of the held weapon in a replicated variable, and other machines equip it when it changes. All of this is in `Blueprints/BP_ShooterCharacter`.

### 5.1 Variable

1. Add a variable **Equipped Weapon Class**.
2. Type: `BP_ShooterWeaponBase` > **Class Reference**.
3. Details > **Replication** = `RepNotify`. Unreal creates the function **OnRep_Equipped Weapon Class**.

### 5.2 Server event

1. In the Event Graph, add a **Custom Event** named **Server Set Equipped Weapon**.
2. Details: **Replicates** = `Run on Server`, tick **Reliable**.
3. Add an input **Weapon Class** (type: `BP_ShooterWeaponBase` Class Reference).
4. Wire it to **Set Equipped Weapon Class**.

### 5.3 RepNotify function

In **OnRep_Equipped Weapon Class**:

1. **Branch**, condition = `NOT Is Locally Controlled` **AND** `Is Valid Class (Equipped Weapon Class)`.
2. On True: call **Is Weapon Already Owned** (Object Class = Equipped Weapon Class).
3. **Branch** on **Owned**.
   - **False:** call **Add Weapon Class (Message)**, Target = `Self`, Weapon Class = Equipped Weapon Class.
   - **True:** **Branch** on `Found Weapon != Current Weapon`. On True:
     1. **Is Valid** macro on Current Weapon. From its **Is Valid** pin:
     2. **Deactivate Weapon** (Target = Current Weapon)
     3. **Set Current Weapon** = Found Weapon
     4. **Activate Weapon** (Target = Current Weapon, Owner Tag = Player Tag)

### 5.4 Tell the server after a swap

In the **IA_SwapWeapon** event, after the final **Activate Weapon** node:

1. **Current Weapon** > **Get Object Class**.
2. **Cast To BP_ShooterWeaponBase Class** (pure).
3. **Server Set Equipped Weapon** with that class.

**Touch Switch Weapon** already runs through the same nodes, so it needs no change.

### 5.5 Record picked-up weapons

In the **Add Weapon Class** event, after the final **Activate Weapon** node:

1. **Has Authority** > **Branch**.
2. On True: **Set Equipped Weapon Class** = the event's **Weapon Class**.

Compile and Save.

## 6. Firing and recoil animation (editor assistant session "Firing/recoil anim")

Reconstructed by comparing the Blueprints with the previous commit, not from the chat itself.

**`BP_ShooterWeaponBase`, function Fire Bullet**

1. Compute **Calculate Bullet Spawn Transform** once, before the Sequence.
2. **Cast** the owner to `BP_ShooterCharacter` (pure).
3. If it is a player character and **Is Locally Controlled**: call **Server Fire** (Bullet Class, transform, Noise Tag).
4. If it is not a player character (AI): **Spawn Actor** as before.
5. The first-person montage and recoil (**Play Firing Montage**, **Add Weapon Recoil**) stay local.

**`BP_ShooterCharacter`**

1. Custom event **Server Fire** (Run on Server): spawn the bullet, then call **Multicast Fire FX**.
2. Custom event **Multicast Fire FX** (Multicast):
   - No authority: spawn a cosmetic copy of the bullet.
   - Not locally controlled: **Montage Play** the current weapon's **Firing Montage** on the third-person Mesh.

**Projectiles**

- `BP_ShooterProjectile_Bullet`: **Replicates** and **Replicate Movement** turned off, because each machine spawns its own copy.
- `BP_ShooterProjectileBase`, **Process Hit**: damage and impulse only behind **Has Authority**.

## 7. Looking up and down (session "pitch look up/down replication")

In `ABP_TP_Pistol` and `ABP_TP_Rifle` (and so in `ABP_TP_AssaultRifle`), Event Graph:

1. **Get Base Aim Rotation** on the pawn owner. It works for other players' pawns, unlike Control Rotation.
2. `PitchN` = dot product of that rotation's forward vector and (0, 0, 1).
3. `PitchN` feeds the **Y** input of the aim offset in the AnimGraph.

This logic was already in the repo before the 2026-12-12 commits.

## 8. Health and death

**`BP_ShooterCharacter`**

1. Variable **Current HP**: Replication = `RepNotify`.
2. **Event BeginPlay**: set Current HP = Max HP only behind **Has Authority**.
3. **Event AnyDamage**: only subtract the damage from Current HP. Remove the UI update and death from here.
4. **OnRep_Current HP** (Sequence):
   - If **Is Locally Controlled**: **Update Health UI** (Current HP / Max HP) on Player Controller.
   - If Current HP <= 0: **Deactivate Weapon** (if valid), then call **Die**.

**`AI/BP_ShooterNPC`**

1. Variable **Current HP**: Replication = `RepNotify`.
2. **Event AnyDamage**: only subtract the damage.
3. **OnRep_Current HP**: if Current HP <= 0, call **Die**.

## 9. Score

The score lived in the Game Mode, which clients do not have.

1. New Blueprint `Blueprints/BP_ShooterGameState`, parent **GameStateBase**.
2. Add integers **Team0 Score** and **Team1 Score**, both `Replicated`.
3. `BP_ShooterGameMode` > Class Defaults > **Game State Class** = `BP_ShooterGameState`.
4. `BP_ShooterGameMode`, **IncrementTeamScore**: after updating TeamScores, copy both values to the Game State.
5. `UI/UI_Shooter`: **Construct** starts a looping timer (0.25 s) calling **Refresh Score**, which reads the Game State and sets both texts. The old **Get Updated Score** event is removed.

## Fix: only the first rifle shot did damage

A bullet that hits something turns its visible mesh (**Sphere**) into a physics object that falls to the floor. That debris still blocked bullets, so the next shots of a burst hit it in front of the player.

In `Blueprints/Pickups/Projectiles/BP_ShooterProjectile_Bullet`, **On Projectile Hit**, after **Set Collision Response to Channel** (Pawn, Ignore), add two more on **Sphere**:

1. Channel **Projectile**, response **Ignore**.
2. Channel **Visibility**, response **Ignore** (so the aim trace passes through it too).

Tested with a host and a client shooting: 10 of 10 shots in a burst hit.

## Teams and team colors

Team 0 is red, team 1 is blue. The server picks the team when a player joins (the smaller team, a tie goes to team 0) and it stays for respawns.

1. `BP_ShooterPlayerController`: new bool **Has Team**.
2. `BP_ShooterGameMode`, **ChoosePlayerStart**: if the player has no team yet, count the players on each team, call **Set Team**, set **Has Team**. Then return a random Player Start with the actor tag `RED` (team 0) or `BLUE` (team 1). The game calls this before the first spawn, so the first spawn is already on the right side.
3. `BP_ShooterGameMode`, **BeginPlay**: the old Set Team for extra local players is removed (step 2 covers them; split screen was not tested).
4. `BP_ShooterCharacter`: **Team Byte** is `RepNotify`; **OnRep_Team Byte** and **BeginPlay** call the new function **Apply Team Color**; **Get Team** returns Team Byte (it returned 0 before).
5. **Apply Team Color**: for every skeletal mesh and material slot, **Create Dynamic Material Instance** and set the vector parameter **Paint Tint**.

To change the colors, edit **Team 0 Color** and **Team 1 Color** in `BP_ShooterCharacter` Class Defaults.

## Fix: clients showed the wrong weapon

Pickups are not replicated, so every machine ran its own copy and could give a weapon to another player's character just because its own view of that character touched the pickup. Now only the server hands out weapons.

1. `Blueprints/Pickups/BP_ShooterPickup`, overlap event: call **Add Weapon Class** only if the other actor **Has Authority**. Hiding the pickup still happens on every machine.
2. `BP_ShooterCharacter`: new custom event **Client Add Weapon** (Run on owning client, Reliable) that calls **Add Weapon Class** on self.
3. `BP_ShooterCharacter`, **Add Weapon Class**: after setting **Equipped Weapon Class** on the server, if not locally controlled, call **Client Add Weapon**.

## Team kills and their UI

1. `BP_ShooterGameState`: replicated integers **Team0 Kills** and **Team1 Kills**.
2. `BP_ShooterCharacter`, **Event AnyDamage**: when a hit takes health to 0 and the attacker is a player on the other team, add 1 to that team's kills. Team kills of your own side do not count.
3. New widget `UI/UI_ShooterKills` (red count, KILLS, blue count), refreshed every 0.25 s from the Game State.
4. `BP_ShooterPlayerController`, **BeginPlay**: create the widget and add it to the viewport after the scoreboard.

The top scoreboard is unchanged and still counts deaths per team. To move the kill counter, change the top padding of **KillsRow** in `UI_ShooterKills`.

## Physics cubes

The 13 cubes in `Lvl_ArenaShooterMP` (static mesh actors with **Simulate Physics**) were simulated separately on each machine. Select them all in the level and tick:

1. **Replication > Replicates**
2. **Replication > Replicate Movement**
3. **Static Mesh Replicate Movement**

Then save the level. Do the same for any physics object you place later.

Tested with a host and two clients: thrown, walked into and shot by a client, the cubes stayed within 4 cm of the host's position.

These settings are saved in `Content/__ExternalActors__`, so commit that folder along with the level.

## Still not replicated or not handled

- **Friendly fire:** players can still damage their own team.
- **AI shots:** bullets no longer replicate, and AI spawns them on the server only, so clients will not see them. The current level has no NPC spawners, so this is untested.
- **Pickups:** only the server gives weapons, but each machine still shows and respawns its own copy, so a pickup can look available on one screen and taken on another.
- **Wobble targets:** each machine still simulates its own.
- **Ammo:** counted only on the owning player's machine.

## 10. How to test

1. Play with 2 or more players (Net Mode: **Play As Listen Server**).
2. Pick up two different weapons with one player.
3. Swap weapons and watch that player from the other window.
4. Repeat with the other player.
5. Shoot each other: check the health bar, ragdoll, respawn and score in every window.

## Undo

Each change is in git. `git log --oneline` lists the commits, and `git checkout <commit> -- <file>` restores one file. Close the editor first.
