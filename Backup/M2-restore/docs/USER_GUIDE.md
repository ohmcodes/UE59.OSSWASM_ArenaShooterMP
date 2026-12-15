# Player guide

## Before you join
You start as a guest with a random name. Type over it to change it, or press **Sign in with itch.io** to use your itch.io name. **Use guest name** switches back to your original guest name.
Guest and itch.io are separate players, and after restarting the game you start as the guest again.
To keep your guest progress with an itch.io account, press **Link this guest to itch.io**. The name stays the guest name. If that itch.io account already has progress, use **Sign in with itch.io** instead. Progress is not merged. **Unlink itch.io** undoes the link.

Pick **Team: Auto**, **Red** or **Blue**.

## Join a game
- **Server list:** pick a server and press **Join**. Type the password in the **Password** field first if the game has one.
  You can also type an address (`192.168.1.20:7777`) and press **Connect** (PC only, no backend needed).
- **Join with invite code:** type the 6-character code and the password if there is one.

## Create a game
Set **score to win** (team kills), **max players**, **waiting time** (10 to 600 seconds, default 60) and an optional **password**. Tick **Lock the game once it starts** so that players who join after the start must be accepted by the host.
- **Create online game:** the backend starts a server for you. The invite code is copied to the clipboard and shown in the pause menu. Tick **Show in the server list** to make it public.

## In the game
- The match waits for players ("Waiting for players") for the waiting time. Then a 10-second countdown starts. If you are the only player, the waiting time restarts instead.
- In a locked game, players who join after the start wait. The host sees their name in the pause menu and presses **Accept** or **Deny**.
- If you were kicked, you can ask to rejoin; the host decides with **Accept**.
- The countdown also starts early when the game is full, or when the host presses Enter or **Start match now** in the pause menu.
- You can look around but not walk or take damage until the countdown ends.
- Your team colour shows in the HUD, and player names above characters use the team colour.
- The scoreboard at the top right lists every player with their kills and deaths, in team colour. Your own row starts with `>`. Your kills and deaths also show under your team name.
- **Spawn protection:** after every spawn or respawn you cannot be damaged, and your character blinks, until you pick up a gun.
- **Reload:** an empty magazine reloads by itself in 2 seconds. A bar shows the progress. Switching guns cancels the reload; it starts again when you switch back.
- **Switch team:** pause menu, **Switch to Red team** / **Switch to Blue team**. You respawn at the other team's side without a gun. Your kills and deaths stay; team kills already scored stay with the old team.
- **P**, **Tab**, **Esc** or **Pause**: pause menu with the invite code, players, **Start match now**, **Quit game** and, for the host, **Kick**, **Accept** / **Deny** and **Restart match**. **Copy invite code** copies the code.
- **Restart match** (host): scores and kills reset, and everyone respawns after a 10-second countdown.
- The first player in a game is the host. If the host leaves, the next player becomes host.
- The first team to reach the score wins. A rematch starts after a 10-second countdown.

## Leaderboard
Main menu **Leaderboard** opens the leaderboard page in your browser. Your kills in online games are added to your overall total there. The total is sent when a match is won or the host restarts it. Kills of players who leave mid-match are not counted.
