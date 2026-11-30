# Missing sprite animations

Target per class: **idle 4, walk 4, attack 4–5, hurt 2–3, dodge 2–3, death 4–5** frames.
Anything below that is listed here. Fixing a base class also fixes its recolors
(Mage → Sorcerer, Cavalier → Paladin, Pegasus Knight → Dark Flier).

## How to generate

- Attach the class's existing sheet (`<name>_anim.png`) as the reference image every time.
- Side view, **facing right**, transparent background, same character, same palette, same scale.
- One animation per image, frames in a single horizontal row, evenly spaced, feet on the same baseline.
- Don't worry about exact cell size. Cutting, aligning, cleaning stray bits and wiring it in is the import step.
- Save as `assets/sprites/new/<name>_<anim>.png` (e.g. `cleric_death.png`), or just drop them in `assets/sprites/`.

Import with `tools/import_sprite.py` (needs Pillow, numpy, scipy):

    python3 tools/import_sprite.py cleric hurt=new/cleric_hurt.jpg:3 dodge=new/cleric_dodge.jpg:3 death=new/cleric_death.jpg:4

It keys out white or fake-checkerboard backgrounds, scales to the idle height, aligns the feet, and adds or replaces the rows.

Base prompt (fill in the brackets):

> Pixel art sprite sheet of the exact same character as the attached reference, [ANIMATION], [N] frames in one horizontal row, side view facing right, identical palette, proportions and shading style, transparent background, evenly spaced frames, feet aligned on the same baseline, no text, no shadows.

## By priority

### ~~1. Cleric~~: done (hurt 3, dodge 3, death 4 imported)

### 2. Lord (`lord`, Rowan): idle done (4 frames). Still missing: **death, 4 frames** ("wounded, stumbling, falling to one knee, then collapsing"); **attack, 4 frames** (has 2): "rapier lunge: wind-up, step in, full thrust, recover"; **hurt, 2 frames** (has 1)


### 3. Soldier (`soldier`): idle done (4 frames). Still missing: **hurt, 2 frames** ("knocked back behind his shield"); **death, 4 frames** ("staggering, dropping his spear, falling"); **dodge, 3 frames** (has 1)


### ~~4. Knight~~: done (dodge 2, death 4 imported)


### 5. General (`general`, Vargus and the chapter 5 guards)
- **idle, 4 frames** (has 1): "heavily armored general standing with sword and shield, cape stirring"
- **walk, 4 frames** (none): "slow heavy armored walk cycle"
- **attack, 4 frames** (has 2): "overhead sword swing: raise, peak, strike down, recover"
- **hurt, 2 frames**, **dodge, 2 frames**, **death, 4 frames** (1 each): "recoiling", "bracing behind his shield", "collapsing to his knees, then falling"

### 6. Pegasus Knight (`pegasus`, Pell, Dark Fliers)
The existing dodge and hurt rows were broken and are switched off.
- **hurt, 2 frames**: "rider and pegasus jolted backward in the air, wings flaring"
- **dodge, 3 frames**: "pegasus banking up and away, wings beating"
- **idle, 4 frames** (only 2 usable): "hovering, slow wingbeat cycle"

### 7. Archer (`archer`, Tobin and enemy archers)
The existing dodge row was broken and is switched off.
- **dodge, 3 frames**: "hopping backward, bow held up"
- **hurt, 2 frames** (has 1): "flinching from a hit"
- **death, 4 frames** (none): "staggering, dropping the bow, falling"

### 8. Cavalier (`cavalier`, Mira, Kael, Ysolde)
- **idle, 4 frames** (has 1): "mounted knight at rest, horse shifting its weight and tossing its head"
- **hurt, 2 frames** (none): "horse rearing slightly as the rider takes a hit"

### 9. Thief (`thief`, Sable)
- **idle, 4 frames** (has 1): "crouched ready stance with twin daggers, bouncing on her toes"
- **walk, 4 frames** (has 2): "light quick run cycle"
- **attack, 4 frames** (3 unique): "twin dagger flurry: dash, slash, second slash, recover"

### 10. Brigand (`brigand`)
- **hurt, 2 frames**, **dodge, 2 frames** (1 each): "recoiling from a blow", "leaning back from a swing"
- **death, 4 frames** (has 1): "dropping his axe, staggering, collapsing"

### 11. Mercenary (`mercenary`, Hale, Corvin)
- **hurt, 2 frames** (has 1): "recoiling from a hit, sword raised to guard"

### 12. Mage (`mage`, Elsa, Malrec): nearly complete
- **dodge, 3 frames** (none): "stepping back and twisting away, robes flaring"
