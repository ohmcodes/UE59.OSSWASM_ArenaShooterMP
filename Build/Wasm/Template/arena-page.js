// Project page script (added to the engine's page by index.html in this folder).
// The engine shows an "Open the link" box (#openurl) when the browser blocks the itch.io login tab, and only removes it
// when that box itself is clicked. A Blueprint-only game cannot reach the page, so the page removes it on its own.
(() => {
  const hide = () => { const bar = document.getElementById('openurl'); if (bar) bar.hidden = true; };

  // Playing: the game has captured the mouse.
  document.addEventListener('pointerlockchange', () => { if (document.pointerLockElement) hide(); });

  // Back from the login tab. The 5 s minimum keeps a quick tab switch from removing a link the player still needs.
  let leftAt = 0;
  document.addEventListener('visibilitychange', () => {
    if (document.visibilityState === 'hidden') leftAt = Date.now();
    else if (leftAt && Date.now() - leftAt > 5000) hide();
  });
})();
