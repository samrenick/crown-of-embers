#!/usr/bin/env python3
"""Builds a sprite atlas (<name>_anim.png + <name>_anim.txt) from per-animation strip PNGs, the layout
most free side-view packs use (one PNG per animation, frames in a single row, same canvas size).

    python3 tools/import_strips.py <name> <pack dir> [--frame W] [--height H] \\
        idle=Idle.png walk=Run.png attack=Attack1.png hurt="Take Hit.png" death=Death.png

Frames are cropped to the box that holds every frame (so feet stay aligned), scaled up by a whole
number with nearest-neighbour so the character stands about --height px tall (default 112, like the
game's own sprites), and stacked one animation per row. The attack's hit frame is guessed as the
frame reaching furthest forward; give it as attack=File.png:N to override. Needs Pillow and numpy.
"""
import argparse
import os
import numpy as np
from PIL import Image

ap = argparse.ArgumentParser()
ap.add_argument("name")
ap.add_argument("pack")
ap.add_argument("anims", nargs="+")
ap.add_argument("--frame", type=int, default=0, help="frame width (default: strip height)")
ap.add_argument("--height", type=int, default=112)
ap.add_argument("--scale", type=float, default=0, help="battle scale line for the .txt")
ap.add_argument("--max", type=int, default=8, help="most frames kept per animation (evenly sampled)")
args = ap.parse_args()

rows = []  # (anim, frames[list of RGBA arrays], hit)
for spec in args.anims:
    anim, rest = spec.split("=", 1)
    hit = None
    if ":" in rest:
        rest, h = rest.rsplit(":", 1)
        hit = int(h)
    img = np.array(Image.open(os.path.join(args.pack, rest)).convert("RGBA"))
    fh = img.shape[0]
    fw = args.frame or fh
    n = img.shape[1] // fw
    frames = [img[:, i * fw:(i + 1) * fw] for i in range(n)]
    # Drop empty frames, then thin long animations so the game's frame timing still reads well.
    frames = [f for f in frames if f[:, :, 3].max() > 0]
    if len(frames) > args.max:
        keep = np.linspace(0, len(frames) - 1, args.max).round().astype(int)
        if anim == "attack" and hit is None:
            pass  # hit is guessed after sampling
        frames = [frames[i] for i in keep]
    rows.append([anim, frames, hit])

# The box holding every frame of every animation.
def bbox(f):
    ys, xs = np.nonzero(f[:, :, 3] > 16)
    return (xs.min(), ys.min(), xs.max() + 1, ys.max() + 1) if len(xs) else None

boxes = [b for _, fs, _ in rows for b in map(bbox, fs) if b]
x0 = min(b[0] for b in boxes); y0 = min(b[1] for b in boxes)
x1 = max(b[2] for b in boxes); y1 = max(b[3] for b in boxes)
idle = [b for b in map(bbox, rows[0][1]) if b]
feet = max(b[3] for b in idle)
top = min(b[1] for b in idle)
cx = (min(b[0] for b in idle) + max(b[2] for b in idle)) / 2
k = max(1, round(args.height / (feet - top)))

cw, ch = (x1 - x0) * k, (y1 - y0) * k
cols = max(len(fs) for _, fs, _ in rows)
atlas = Image.new("RGBA", (cw * cols, ch * len(rows)), (0, 0, 0, 0))
lines = ["# built by tools/import_strips.py from " + os.path.basename(os.path.normpath(args.pack)),
         f"cell {cw} {ch} {round((cx - x0) * k)} {(feet - y0) * k}"]
if args.scale:
    lines.append(f"scale {args.scale}")
for r, (anim, fs, hit) in enumerate(rows):
    for c, f in enumerate(fs):
        crop = Image.fromarray(f[y0:y1, x0:x1])
        atlas.paste(crop.resize((cw, ch), Image.NEAREST), (c * cw, r * ch))
    line = f"{anim} {len(fs)}"
    if anim == "attack":
        if hit is None:  # the frame that reaches furthest forward (characters face right)
            reach = [bbox(f)[2] if bbox(f) else 0 for f in fs]
            hit = int(np.argmax(reach))
        line += f" {max(1, min(hit, len(fs) - 1))}"
    lines.append(line)

out = os.path.join(os.path.dirname(__file__), "..", "assets", "sprites", args.name + "_anim")
atlas.save(out + ".png", optimize=True)
open(out + ".txt", "w").write("\n".join(lines) + "\n")
print(f"{args.name}: x{k}, cell {cw}x{ch}, " + ", ".join(f"{a} {len(f)}" for a, f, _ in rows))
