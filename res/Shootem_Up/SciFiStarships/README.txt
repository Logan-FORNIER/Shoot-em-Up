SCI-FI STARSHIPS – COMPLETE COLLECTION · FREE SAMPLE
====================================================

About 10% of the Complete Collection, free, to try the series in your project:
  - one ship of each faction with its own weapon: Kestrel (Solar Dominion), Jackal (Iron Marauders),
    Scout (Void Brood), Glaive (Astral Covenant)
  - bullets (small and medium orb, needle, star, in 8 colours), spark, small and medium explosion,
    bubble shield, 4 power-ups and collectibles, a medium asteroid
  - the deep space background and the 3 parallax star layers
  - HUD: health bar and fill, score panel, crosshair, 2 icons
CATALOG.txt lists the pieces of this sample.

The full Complete Collection has every piece of the series: 4 factions, 30+ ships with their own weapons,
6 bosses and flagships, hive and boss parts, effects, 16 bullet types, 8 explosions, 6 shields, 18 power-ups,
16 obstacles, 8 planets, 6 backgrounds, the whole HUD with 16 icons and 8 pilot portraits.
The Source Edition adds the Aseprite sources.

The folders, views, animations, JSON and Godot files work as in the full pack: see below.


SCI-FI STARSHIPS – PACK 7: COMPLETE COLLECTION
==============================================

The whole Sci-Fi Starships series in one pack: four factions of pixel-art starships with their own weapons,
bosses, effects, bullets, shields, power-ups, obstacles, backgrounds, a HUD and pilot portraits.
Everything you need to make a vertical or horizontal shoot 'em up. CATALOG.txt lists every piece.

FACTIONS
  Solar Dominion    the human faction: 8 fighters and the flagship Dawnbreaker with its weapon
  Iron Marauders    space pirates: 9 ships, the Leviathan boss (also as a bare hull with turret mounts),
                    7 boss turrets (16 aiming directions), 6 boss parts, drones, turrets, projectiles, effects
  Void Brood        living bio-alien ships: 8 ships, the Matriarch flagship, the Brood Matron and Spine Wyrm bosses,
                    10 hive support units, bio-weapons, effects and debris
  Astral Covenant   ancient crystal aliens: 3 ships, 2 drones, the Celestial Ark boss, 4 boss turrets,
                    crystal weapons, effects and debris
  Kit               16 bullet-hell bullets (8 colours), 8 explosions + 6 metal debris, 6 shields (6 colours),
                    18 power-ups and collectibles, 16 obstacles (asteroids, mines, satellite, beacon, wrecks),
                    8 planets and moons, 6 painted backgrounds + 3 parallax star layers, HUD (bars, boss bar,
                    panels, buttons, banners, digits) + 16 icons, 8 pilot portraits + 4 faction frames

FOLDERS
  starships/<faction>/<category>/<piece>/   sheets, JSON and Godot 4 SpriteFrames of every piece
  frames/<faction>/<category>/<piece>/      every animation frame as its own PNG
  aseprite/<faction>/<category>/<piece>/    (Source Edition) Aseprite sources, one tag per animation

SHIPS AND BOSSES
  <ship>_<view>.png             sprite sheet, rows = animations, columns = frames
  <ship>_<view>_<colour>.png    the same sheet in another colour scheme (where available)
  <ship>.json                   per view: cell size, rows, frame count, frame time (ms), loop, muzzles,
                                "hitbox" [x, y, w, h] = the hull, "core" [x, y, w, h] = a 4x4 box for bullet hells
  <ship>_<view>_frames.tres     Godot 4 SpriteFrames, one animation per row
  weapon/                       the ship's own weapon (see WEAPONS)
  Views: top (from above, nose up), top_down (enemies: nose down, flying at the player), side (nose right).
  Animations: idle (engines flicker), left_1/2 and right_1/2 (banking), boost, hit (white flash), destroy
  (breaks apart, fireball, smoke), warp (streak of light: use it when the ship enters the screen).
  Living Void Brood ships have no engines: their glands pulse and tendrils sway; "attack" = play it at every shot.
  Bosses and capital ships do not bank.

WEAPONS
  Every armed ship has its own weapon, top and side view, 48x48 cells, art centred:
    shot, charged (loops)   charge (8 frames: loop the last 2 while the button is held)
    muzzle, muzzle_big      flashes at the gun      impact, impact_big   hit bursts
  <ship>_weapon.json: rows, frames, frame time, loop; for projectiles "spawn" = offset from the muzzle to the
  sprite centre and a suggested "speed" in px per frame.
  BEAMS (Gunship, Leviathan, Matron, Spine Wyrm, Matriarch, Celestial Ark): <ship>_laser_<view>.png, 64x64 cells,
  rows charge (8), start, beam (tile it from the gun to the target, one cell every 64 px), end, fade.
  MUZZLES: <ship>.json has, for every animation frame, the gun positions in cell pixels ("shot": one per gun,
  "charge": where the charge builds). Spawn shots there and they leave the barrels, banks included.

PROPS, EFFECTS AND KIT PIECES
  <piece>.png + <piece>.json (cell, animations) + <piece>_frames.tres. Typical animations:
    idle / fly / spin / loop / tumble (loops), hit, destroy, impact, explode, burst, collect (once).
  Bullets: 8 colours (<bullet>_<colour>.png), "hit_radius" in the JSON, oriented bullets point up (rotate them).
  Shields: 64x64 cells, centre the cell on the ship; 6 colours.
  Power-ups: idle (bobbing, sheen) and collect (flash, ring, sparkles).
  Obstacles: asteroids break into dust of their own colour; mines, satellite, beacon and wrecks explode.
  Boss turrets with "_aim" sheets: 16 aiming directions, pivot and barrel tips in the JSON.

BACKGROUNDS
  bg_<scene>.png, 256x384: deep space, nebula, asteroid belt, ship graveyard and Void Brood space repeat
  vertically (scroll them slowly); the planet scene is a one-off backdrop.
  stars_far / stars_mid / stars_near: 512x512, seamless in both directions; far is the opaque base.
  Godot: ParallaxBackground + one ParallaxLayer per image, motion_mirroring = the image size.

HUD
  Bars (frame + separate fill: scale or crop the fill in x), boss bar, score panel, lives, bombs, radar,
  crosshair, 4 buttons (normal / pressed), WARNING (blinks), PAUSE, GAME OVER, dialogue box, digits 0-9
  (digits_font.png: monospaced strip, glyph n at x = n * cell width), 16 icons.

PILOTS
  pilot_<name>.png 64x64 portraits; frame_<faction>.png with a 64x64 window ("window" in its JSON) and an
  empty name band: write your own names.

GODOT 4
  Copy the "starships" folder to the root of your project (res://starships/...). Add an AnimatedSprite2D, set
  Sprite Frames to one of the _frames.tres files and play an animation. Keep pixel art sharp with
  Project Settings > Rendering > Textures > Default Texture Filter = Nearest.

OTHER ENGINES
  Unity, GameMaker, Defold, Construct, Phaser...: slice the sheets with the cell size in the JSON (one row per
  animation, frames left to right) or import the single frames.

License: see LICENSE.txt (commercial use allowed).   Made by MEKAI GAMES.
