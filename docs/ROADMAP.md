# Roadmap: ideas for later

Suggestions only, nothing here is built. Size: **S** under a day, **M** a few days, **L** a week or more (rough).

## 1. Finish proving what exists

| Item | Why | Size |
|---|---|---|
| Run the Linux server and play through the backend (create, invite code, server list) | Never run yet | S |
| Play a full match in two real browsers | Only the menu pages were checked on the web | S |
| Test joining a match already in progress | Scores, pickups and weapons may look wrong to a late joiner | S |

## 2. Gaps in the current game

| Item | Why | Size |
|---|---|---|
| Touch button for the game menu | It opens with M / Tab only, so phone players cannot leave or kick | S |
| Replicate pickup state and respawn timers | A pickup can look available on one screen and taken on another | M |
| Friendly fire option in create game | It is always on | S |
| Fix rifle recoil never recovering | Aim drifts while firing | S |
| Show the menu name in LAN games | LAN players see the PC name | S |
| Replicate AI bullets and tint AI by team | Needed before adding bots | M |

## 3. Fairness and security (before public play)

| Item | Why | Size |
|---|---|---|
| Server decides the shot: bullet type, origin, fire rate, ammo | The client sends these today and ammo is counted on its machine, so a modified client can cheat | M |
| Make the room creator the host | In a public game someone else can join first. Needs a backend change to tell the server who created the room | M |
| Stronger bans | Kick bans end with the server run and do not cover LAN | S |
| Keep passwords out of server logs | They travel in the login address | S |

## 4. Show off more of OSS WASM

The plugin has these and the sample does not use them yet.

| Item | Why | Size |
|---|---|---|
| Leaderboard of kills and wins, submitted by the server | Clients cannot fake server scores | M |
| Achievements (first kill, first win, streaks) | The plugin's server achievement nodes fit the rules in `BP_ShooterGameMode` | M |
| Cloud save for name, team, sensitivity and volume | Settings follow the player | M |
| itch.io login | Named accounts instead of guests | S |
| Show server state and mode in the list ("in match 12/20") | Players can pick a game | S |

## 5. New features

| Item | Why | Size |
|---|---|---|
| Scoreboard with each player's kills and deaths, kill feed, names over teammates | Players cannot tell who is who | M |
| Settings screen: sensitivity, volume, graphics, key bindings | Expected in any shooter | M |
| Lobby with ready-up, team swap and a countdown | Matches start fairly | M |
| Hit marker, damage direction, sounds for kill and win | Better feedback | S |
| Match time limit with a draw result | Matches always end | S |
| Map choice and a second arena | Variety | M |
| Free-for-all and capture-the-flag modes | Shows the server list's mode field | L |
| Bots to fill empty slots | Playable alone | L |

## 6. Keeping it healthy

| Item | Why | Size |
|---|---|---|
| Automated test for password, win, rematch and kick | These were checked by hand-run scripts that are not in the repository | M |
| Shipping server build and smaller downloads | The server is packaged in Development | S |
| Release script: package, check, pack for itch.io, plus a Windows zip fallback | Repeatable releases | M |
| Set a game version per release | The server list only shows matching versions | S |
| Git LFS for binary assets | The repository grows with every asset change | S |

## Suggested order

1. Section 1, then the touch button.
2. Server-decided shooting.
3. Leaderboard and scoreboard: the most visible showcase for the effort.
