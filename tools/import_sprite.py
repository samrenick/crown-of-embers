#!/usr/bin/env python3
"""Import generated animation strips into a class's sprite atlas.

    python3 tools/import_sprite.py cleric hurt=new/cleric_hurt.png:3 dodge=new/cleric_dodge.png:3 ...
    python3 tools/import_sprite.py knight ref=new/knight_sheet.png:3@0,12,700,162 death=new/knight_sheet.png:4@0,740,1774,887

A spec is <anim>=<file>:<frames>[@x0,y0,x1,y1], the optional box cropping one row out of a bigger sheet.
`ref` is not written: it's a standing pose drawn at the same scale as the other strips, used only to size
them (needed when every imported frame is crouched, hurt or lying down).

Each strip is one animation laid out left to right (any size, white or fake-checkerboard background, JPG is
fine). The script keys out the background, splits the strip into the given number of frames, scales them so
the character matches the atlas's idle height, puts the feet on the atlas's baseline, and writes the atlas
back (adding the row, or replacing it if the animation already exists). The cell is widened if a new frame
needs more room (e.g. a body lying down); existing frames stay centered and anchorX is adjusted.

Needs Pillow, numpy and scipy. Paths are relative to assets/sprites.
"""
import os
import sys

import numpy as np
from PIL import Image
from scipy import ndimage

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets", "sprites")


def read_meta(path):
    lines = open(path).read().splitlines()
    meta = {"lines": lines, "rows": []}
    for line in lines:
        parts = line.split()
        if not parts or parts[0].startswith("#"):
            continue
        if parts[0] == "cell":
            meta["cell"] = list(map(int, parts[1:5]))
        elif parts[0] == "scale":
            continue
        else:
            meta["rows"].append(parts[0].lstrip("-"))
    return meta


def background_mask(rgb):
    """True where a pixel is background: border-connected light grey/white (covers plain white and the
    two-tone fake transparency checkerboard), plus enclosed holes of the same near-neutral greys."""
    r, g, b = (rgb[..., i].astype(int) for i in range(3))
    mx, mn = np.maximum(np.maximum(r, g), b), np.minimum(np.minimum(r, g), b)
    neutral = (mx - mn <= 16) & (mx >= 150)
    labels, n = ndimage.label(neutral)
    edge = set(np.unique(np.concatenate([labels[0], labels[-1], labels[:, 0], labels[:, -1]]))) - {0}
    bg = np.isin(labels, list(edge))
    # Enclosed holes (between a staff and an arm, say): only very neutral, fairly large regions, so
    # light robe shading surrounded by outline isn't punched out.
    for lab in range(1, n + 1):
        if lab in edge:
            continue
        region = labels == lab
        if region.sum() < 60:
            continue
        if (mx[region] - mn[region]).mean() < 7 and mx[region].mean() > 165:
            bg |= region
    # Grow by a pixel to eat the JPG halo hugging the outline.
    halo = ndimage.binary_dilation(bg) & (mx >= 200) & (mx - mn <= 24)
    return bg | halo


def split_frames(alpha, count):
    """Column ranges of `count` frames, cut at the widest empty gaps."""
    cols = alpha.any(axis=0)
    gaps, x = [], 0
    while x < len(cols):
        if not cols[x]:
            start = x
            while x < len(cols) and not cols[x]:
                x += 1
            if start > 0 and x < len(cols):
                gaps.append((x - start, start, x))
        else:
            x += 1
    cuts = sorted(sorted(gaps, reverse=True)[: count - 1], key=lambda g: g[1])
    edges = [0] + [(g[1] + g[2]) // 2 for g in cuts] + [len(cols)]
    return list(zip(edges[:-1], edges[1:]))


def load_strip(path, count, box=None):
    img = Image.open(os.path.join(ROOT, path))
    if box:
        img = img.crop(box)
    rgba = np.array(img.convert("RGBA"))
    rgb = rgba[..., :3]
    if (rgba[..., 3] < 10).mean() > 0.2:
        # Real transparency: trust it, dropping the faint haze and glows some generators leave behind.
        alpha = rgba[..., 3] >= 230
    else:
        alpha = ~background_mask(rgb)
    alpha = ndimage.binary_opening(alpha, iterations=1)  # specks of JPG noise
    frames = []
    for x0, x1 in split_frames(alpha, count):
        a = alpha[:, x0:x1]
        labels, n = ndimage.label(a)
        if n > 1:  # keep the figure and anything sizeable (a dropped staff), drop stray flecks
            sizes = ndimage.sum(a, labels, range(1, n + 1))
            a = np.isin(labels, [i + 1 for i, s in enumerate(sizes) if s >= 0.01 * sizes.max()])
        ys, xs = np.nonzero(a)
        frames.append({"x0": x0, "rgb": rgb[:, x0:x1], "a": a, "bbox": (xs.min(), ys.min(), xs.max(), ys.max())})
    return frames


def main():
    name, specs = sys.argv[1], sys.argv[2:]
    png, txt = os.path.join(ROOT, f"{name}_anim.png"), os.path.join(ROOT, f"{name}_anim.txt")
    meta = read_meta(txt)
    cw, ch, ax, feet = meta["cell"]
    atlas = np.array(Image.open(png).convert("RGBA"))
    rows = [atlas[r * ch:(r + 1) * ch] for r in range(atlas.shape[0] // ch)]
    old_frames = [[row[:, c * cw:(c + 1) * cw] for c in range(atlas.shape[1] // cw)] for row in rows]

    # Target height: the idle pose's first frame.
    idle = rows[meta["rows"].index("idle")][:, :cw, 3] > 20
    ys = np.nonzero(idle)[0]
    target_h = ys.max() - ys.min() + 1

    strips = []
    for spec in specs:
        anim, rest = spec.split("=", 1)
        box = None
        if "@" in rest:
            rest, b = rest.split("@")
            box = tuple(map(int, b.split(",")))
        path, count = rest.rsplit(":", 1)
        strips.append((anim, load_strip(path, int(count), box), box is not None))
    # One scale for the whole import: the tallest frame (of `ref` if given) is taken to be standing upright.
    sizing = [fr for anim, fr, _ in strips if anim == "ref"] or [fr for _, fr, _ in strips]
    tallest = max(f["bbox"][3] - f["bbox"][1] + 1 for fr in sizing for f in fr)
    scale = target_h / tallest
    strips = [s for s in strips if s[0] != "ref"]

    new_rows = {}
    for anim, frames, cropped in strips:
        # Horizontal reference. A whole generated strip lays frames out on an even grid, so carry the first
        # frame's center across that grid and keep the motion the art draws (stepping back, falling forward).
        # A crop out of a bigger sheet has no reliable grid; anchor each frame on its feet instead.
        slot = sum(f["rgb"].shape[1] for f in frames) / len(frames)
        b0 = frames[0]["bbox"]
        ref0 = frames[0]["x0"] + (b0[0] + b0[2]) / 2
        cells = []
        for k, f in enumerate(frames):
            x0, y0, x1, y1 = f["bbox"]
            rgba = np.dstack([f["rgb"][y0:y1 + 1, x0:x1 + 1], f["a"][y0:y1 + 1, x0:x1 + 1].astype(np.uint8) * 255])
            w, h = max(1, round(rgba.shape[1] * scale)), max(1, round(rgba.shape[0] * scale))
            # Premultiply before the box downscale so the keyed-out background can't bleed into the edges.
            pm = rgba.astype(float)
            pm[..., :3] *= pm[..., 3:4] / 255
            small = np.array(Image.fromarray(pm.clip(0, 255).astype(np.uint8)).resize((w, h), Image.BOX)).astype(float)
            a = small[..., 3:4]
            small[..., :3] = np.where(a > 0, small[..., :3] * 255 / np.maximum(a, 1), 0)
            small[..., 3] = np.where(small[..., 3] >= 110, 255, 0)  # crisp pixel-art edge
            if cropped:
                a = f["a"][y0:y1 + 1, x0:x1 + 1]
                feet_rows = a[-max(3, (y1 - y0) // 8):]
                anchor_src = np.nonzero(feet_rows)[1].mean()
            else:
                anchor_src = ref0 + k * slot - (f["x0"] + x0)  # body x within this crop, source pixels
            cells.append({"img": small.astype(np.uint8), "ax": anchor_src * scale})
        new_rows[anim] = cells

    # Widen the cell if any new frame needs more room either side of the anchor.
    left = max([ax] + [c["ax"] for cells in new_rows.values() for c in cells])
    right = max([cw - ax] + [c["img"].shape[1] - c["ax"] for cells in new_rows.values() for c in cells])
    pad_l = int(np.ceil(left - ax))
    new_cw = pad_l + ax + int(np.ceil(max(right, cw - ax)))
    new_ax = ax + pad_l

    names = list(meta["rows"])
    for anim in new_rows:
        if anim not in names:
            names.append(anim)
    ncols = max([len(old_frames[0])] + [len(c) for c in new_rows.values()])
    out = np.zeros((ch * len(names), new_cw * ncols, 4), np.uint8)
    for r, anim in enumerate(names):
        if anim in new_rows:
            for c, cell in enumerate(new_rows[anim]):
                img = cell["img"]
                x = int(round(new_ax - cell["ax"]))
                y = feet - img.shape[0]
                h, w = img.shape[:2]
                sx0, sy0 = max(0, -x), max(0, -y)
                dst = out[r * ch + y + sy0:r * ch + y + h, c * new_cw + x + sx0:c * new_cw + x + w]
                dst[:] = img[sy0:sy0 + dst.shape[0], sx0:sx0 + dst.shape[1]]
        else:
            for c, cell in enumerate(old_frames[r]):
                out[r * ch:(r + 1) * ch, c * new_cw + pad_l:c * new_cw + pad_l + cw] = cell
    Image.fromarray(out).save(png)

    # Rewrite the layout file: new cell line, replaced/added rows, everything else kept.
    lines, seen = [], set()
    for line in meta["lines"]:
        parts = line.split()
        if parts and parts[0] == "cell":
            lines.append(f"cell {new_cw} {ch} {new_ax} {feet}")
        elif parts and not parts[0].startswith("#") and parts[0] != "scale" and parts[0].lstrip("-") in new_rows:
            anim = parts[0].lstrip("-")
            lines.append(f"{anim} {len(new_rows[anim])}")
            seen.add(anim)
        else:
            lines.append(line)
    lines += [f"{a} {len(c)}" for a, c in new_rows.items() if a not in seen]
    open(txt, "w").write("\n".join(lines) + "\n")
    print(f"{name}: scale {scale:.3f}, cell {new_cw}x{ch}, anchor {new_ax}; rows: {', '.join(names)}")


if __name__ == "__main__":
    main()
