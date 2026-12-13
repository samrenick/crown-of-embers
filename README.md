# Crown of Embers

A small grid-based tactics game in C++17 with [raylib](https://www.raylib.com/).

## Build and run

```sh
brew install raylib
make run
```

(There's also a `CMakeLists.txt` if you prefer CMake 3.16+.)

To get a double-clickable macOS app instead:

```sh
make app       # builds "build/Crown of Embers.app" (raylib built in, so it runs without Homebrew)
make install   # copies it into /Applications
```

Debug flags:

- `./build/fe --autoplay --speed 20` — AI plays both sides; prints the result and exits
- `./build/fe --screenshot out.png --frames 120` — saves a PNG after N frames
- `./build/fe --scale 1.5` — opens the window at a given scale
- `./build/fe --chapter 2` — starts at a given chapter with the starting army
- `./build/fe --touch` — the phone layout (what the web build uses): a slim info strip instead of the side panel and bottom bar
- `./build/fe --autoplay --screenshot out.png --battle-shot 1.2` — saves a PNG 1.2s into the first battle scene

## Controls

| Key | Gamepad | Action |
| --- | --- | --- |
| Arrows / WASD / mouse | D-pad / left stick | Move cursor |
| Z / Enter / Space / left click | A (right face button) | Select, confirm |
| X / Backspace / Esc / right click | B (bottom face button) | Cancel, undo move |
| R | X (top face button) | Toggle enemy danger zone |
| Shift + arrows | | Move cursor 4 tiles |
| 1 - 9 | | Pick that menu item directly |
| Q / E | L / R shoulder | Previous / next unit that hasn't acted |
| L / Home | | Jump the cursor to Rowan |
| P | | End turn (opens the menu if units can still act, so P P ends it) |
| H / F1 / ? | | Show / hide the controls overlay |
| F / F11 | Select | Toggle fullscreen |
| T | Y (left face button) | Toggle battle scenes |
| M | | Mute / unmute sound |
| Tab | | Hide / show the side panel (the forecast still pops up while targeting) |
| Hold Z | Hold A | Fast-forward a battle scene |

The window opens as large as your screen allows and can be resized; the game scales to fit.

**On a phone** (the WebAssembly build), the map fills the screen height with a slim info strip beside it, and the Info button switches to the full panel. Tap a unit, then tap a blue tile to move or an enemy twice (preview, then attack). Tapping anywhere outside the range, a menu, or the targets backs out a step.

While moving a unit, pick an enemy in range to walk to the best tile and attack it in one go. Select an enemy to preview its movement and attack range. Select an empty tile to open the map menu (End Turn).

## Chapters

1. **The Border Fields**: open country with a walled keep. Defeat Vargus on the throne.
2. **The Ashen City**: an abandoned city cut by a canal. Streets are fast, rubble slows you down but gives cover, and Corvin holds the throne of a ruined cathedral.
3. **Ember Peak**: roads wind around a mountain whose snowy peaks only fliers can cross. Knights guard the gates of the hill keep where the brigand chief Skarde waits, and enemy pegasus knights swoop straight over the summit.
4. **The Drowned Ford**: a river with two bridges and a wooded ford in the middle. Enemy cavaliers ride across to meet you, and the knight-captain Ysolde (a Paladin) holds a palisaded camp on the far bank. Rowan's Rapier is effective against her.
5. **The Burning Granary**: Malrec's men pour into the farm town of Millbrook from the north and east while its people flee south. **Survive 8 turns** at the crossroads fort, or break through to the General Brannoc at the north gate to end it early. Reinforcements arrive every turn (marked with a red "!"), and raiders go for the three villages.
6. **Hollowmere**: a drowned fen of reed islands and plank roads, where fliers rule. The witch Morwen holds a fort in the northeast with Shamans whose Flux tomes ignore armor. Her apprentice Orin can be talked over.
7. **The Outer Walls**: a moat with three bridges, three gates held by bronze Wardens, and Snipers (Longbow, range 2-3) on the towers. **Rout the enemy**: every last soldier must fall, including the garrison that sallies out mid-battle.
8. **The Ember Throne**: the usurper's castle. Three gates lead from the courtyard into a pillared hall, and a single door opens onto the throne room, where the sorcerer-king Malrec waits behind two Generals. Dark Fliers strike from the side rooms.

The Swordmaster, Huntress, Sage, Hero, Myrmidon, Pyromancer, Necromancer, Ronin and Sellsword use free CC0 sprite packs by LuizMelo (see CREDITS.md), turned into atlases by `tools/import_strips.py`.

New enemy classes (Berserker, Warden, Sniper, Shaman) are palette swaps built in code from existing sprite art (see `loadSprites` in `src/game.cpp`), so they share the base classes' animations.

Each chapter opens with a short scene, and bosses have something to say the first time you cross blades with them (Z advances, X skips).

**Villages** (red-roofed houses) give a gift to the first unit that ends its move on one and picks **Visit**: a permanent stat boost or a reforged weapon (+Mt; a reforged staff heals more). Raiders (brigands and thieves) head straight for villages and burn them, and the gift is lost, so get there first or block the gate.

**Recruiting:** enemies with a speech bubble over them can be won over. Move Rowan next to them and choose **Talk**. Hale (chapter 2), Kael (chapter 4), Orin (chapter 6) and Sera (chapter 8) can join this way, and they stay with the army. Four more wanderers can be recruited the same way: Rin the Swordmaster (chapter 1), Wren the Huntress (chapter 3, a spear that reaches 1-2 tiles), Ozric the Sage (chapter 5) and Dain the Hero (chapter 7). Bram the Warrior (chapter 4) can be talked over too, and Lyra the Troubadour (a mounted healer, chapter 2), Quill the Ranger (Longbow, chapter 3) and Ash the Falcon Knight (chapter 6) simply join when their chapter begins. Those four are palette swaps of existing art.

**Saving:** progress saves automatically, every time control comes back to you during your turn. Quit whenever you like and the next launch picks up on the same turn, right where you left off. Between chapters, only the army is kept. Losing a chapter means you restart it, even after quitting. To start over, open the map menu (Z on an empty tile, or P) and choose **New Game**, then **Start Over**. The save lives in `~/Library/Application Support/Crown of Embers/save.txt` on macOS (`%APPDATA%\Crown of Embers\save.txt` on Windows, `~/.local/share/crown-of-embers/save.txt` on Linux). Runs with `--chapter`, `--autoplay` or `--screenshot` never read or write it.

Your whole army carries over between chapters with their levels and EXP, and anyone who fell in battle returns for the next one. Losing restarts the current chapter.

## Mechanics

- **Movement:** Dijkstra over per-terrain costs that vary by movement type (infantry, armored, cavalry, flier). Units can pass through allies but not enemies.
- **Combat:** GBA-style formulas, including the weapon triangle (+15 hit, +1 damage), doubling when attack speed is 4+ higher, crits at 3x damage, and terrain defense and avoid. Hit rolls average two random numbers (the "true hit" system).
- **Filling in sprite animations:** atlases that lack a row get procedural motion on an existing frame: one-frame idles breathe, missing hurt rows recoil with a red flash, missing dodges lean and hop back, and missing deaths topple over and grey out.
- **Feel:** screen shake on crits and kills; hold Z during the enemy phase to speed it up 3x.
- **Anime flair:** critical hits, and killing blows dealt to or by a boss, open with a cut-in: a slanted band in the striker's team colours, a close-up of them with speed lines, and their battle cry. The blow then lands on an impact frame (a split second of white with black silhouettes and manga focus lines). Melee dashes leave speed lines, phase banners slash across the map, level ups get a turning sunburst with stat gains that pop in one by one, and story scenes have drifting cherry petals, name ribbons, and portraits that hop on a shout or sweat when uneasy.
- **Battle backdrops:** the battle scene draws a layered pixel-art backdrop that drifts slowly: forest when the defender stands in a forest (and in chapters 1, 5 and 6), mountains on mountains or peaks (and in chapters 3 and 4). The city, wall and castle chapters keep the plain sky for now. Drop numbered layers into `assets/backgrounds/<name>/` (1.png at the back) to add one. Third-party art is listed in `CREDITS.md`.
- **Sprite variants:** some classes (Sorcerer, Paladin, Dark Flier) reuse another class's animation atlas with a palette swap built at load time (`recolorImage` in `src/game.cpp`).
- **Effective weapons:** bows deal triple might against fliers; the Rapier deals triple might against armored and cavalry units.
- **Rescue:** after moving, choose **Rescue** from the action menu to pick up an adjacent ally. The carrier fights at half Skill and Speed, and the carried unit can't be targeted. Use **Drop** from the action menu to set them down on an adjacent tile. If the carrier falls, the carried unit is dropped where it stood.
- **Healing:** staff healing (healers can target themselves), plus forts and the throne restore HP at the start of each phase.
- **Progression:** EXP and level ups with per-stat growth rates. Death is permanent; the game is lost if Rowan dies.
- **Enemy AI:** Charge, InRange, or Hold behavior. Attacks are scored by expected damage, kill chance, and counter risk.

## Music and sound

The map theme, "Embers of War", comes in two arrangements of the same score that play in sync: a calm one (harp, strings, solo winds) while you move around the map, and a battle one (driving strings, brass, war drums) that swells in whenever combat starts and settles back afterwards. There's also a victory fanfare, a defeat lament, phase stingers, and effects for hits, arrows, fire, misses, crits, deaths, heals, level ups and the cut-in "shing".

Everything in `assets/audio/` is generated by `tools/compose.py`: the orchestral pieces are written there as MIDI and rendered with FluidSynth, and the short effects are synthesized directly. To change them, install FluidSynth (`brew install fluid-synth`), get a General MIDI soundfont such as [MuseScore_General.sf3](https://ftp.osuosl.org/pub/musescore/soundfont/MuseScore_General/), and run `make audio SOUNDFONT=path/to/MuseScore_General.sf3`.

## Layout

- `src/types.h`: units, weapons, stats
- `src/map.*`: terrain table, movement costs
- `src/combat.*`: forecast and combat resolution
- `src/save.*`: the save file format (units, map and campaign progress as plain text)
- `src/level.*`: chapter maps, enemy placements, and the starting army
- `src/game.*`: state machine, AI, rendering
- `src/audio.*`: music crossfading and sound effects
- `tools/compose.py`: composes and renders the music and sound effects
- `src/main.cpp`: window, main loop, debug flags
