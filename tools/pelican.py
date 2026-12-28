#!/usr/bin/env python3
"""Pelican: draws pixel-art sprites from SVG puppets.

    python3 tools/pelican.py new wraith              # start art/wraith.svg + art/wraith.pose
    python3 tools/pelican.py preview wraith          # build/pelican/wraith.png (and .gif with ImageMagick)
    python3 tools/pelican.py build wraith [...]      # assets/sprites/wraith_anim.png + .txt, ready for the game
    python3 tools/pelican.py build --all
    python3 tools/pelican.py cutout soldier hurt 0   # one frame of an existing atlas, big and with a grid, for cutting up

Needs only Python 3 and rsvg-convert (brew install librsvg); ImageMagick, if present, makes it faster.

THE SVG (art/<name>.svg) is one character facing right, drawn once at pixel size: 1 unit = 1 art pixel.
Every top-level <g id="..."> is a part. Document order is drawing order. On the <svg>:
    data-feet="56,88"     ground point the game stands the sprite on
    data-scale="2"        whole-number enlargement (default 2; people are ~56 units, so 112px)
    data-outline="#14101a" silhouette outline, or "none"
    data-detail="2"       draw this many times finer (use a scale that divides by it), and light parts as rounded forms
    data-round="1.2"      with detail, how far corners of straight-edged shapes are softened (0 = off; sharp points stay)
    data-size="0.8"       how big to draw the whole character (it is drawn at that size, so pixels stay square and whole)
    data-battle="1.36"    optional "scale" line for the game's .txt (riders)
    data-grade="0"        keep the SVG's own bright colours instead of the muted, grainy finish the older sprites have
    data-patch="soldier"  add or replace rows in that existing atlas instead of building a new one
    data-raw="1"          no automatic outline, seams or shade: for puppets cut from finished art
    data-drop="staff"     parts to leave out
    data-base="mira" data-swap="#3d6fb8:#c9983a ..."   a whole other puppet, recoloured (needs no parts of its own)
An <image href="cell:lord/idle/1"/> is frame 1 of the lord atlas's idle row; clip-paths cut it into parts.
On a part:
    data-face="#f2c5a2"   skin (and blush) colours to leave unshaded, on heads
    data-pivot="x,y"      joint it turns about            data-parent="torso"  part that carries it
    data-size="0.85"      grows or shrinks the part, and all it carries, about its joint
    data-shade="1"        depth of automatic shadow on the side away from the light (0 = off)
    data-join="1"         no dark seam where it overlaps its parent (elbows, knees)
    data-level="1"        ignores its parents' rotation (feet stay flat)
    data-foot="1"         this part stands on the ground
    data-hidden="1"       only drawn in frames that say +part
    data-fx="1"           glow or slash: keeps transparency, no outline, seam or shade

THE POSES (art/<name>.pose), one frame per line:
    use humanoid                     # start from art/poses/humanoid.pose
    stance torso:4 head:-2           # added to every frame below and in the used file
    attack hit=2                     # an animation; hit = frame where the blow lands
      torso:-8 arm_f:-120 fore_f:-40
      torso:14,3,0 arm_f:-70 +slash  # part:degrees[,dx,dy]; +part / -part show and hide
Degrees are clockwise, so limbs hanging down swing forward with negative numbers. "root" moves everything.
Each frame is dropped or raised so its feet touch the ground; "fall" rests the whole body on it
instead, and "air" leaves it alone. "trail" leaves afterimages behind a fast strike.
"""
import argparse, base64, colorsys, copy, math, os, re, shutil, struct, subprocess, sys, zlib
from concurrent.futures import ProcessPoolExecutor
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ART, SPRITES = os.path.join(ROOT, "art"), os.path.join(ROOT, "assets", "sprites")
OUT = os.path.join(ROOT, "build", "pelican")
SVG = "{http://www.w3.org/2000/svg}"
ET.register_namespace("", SVG[1:-1])
ET.register_namespace("xlink", "http://www.w3.org/1999/xlink")
CLEAR = (0, 0, 0, 0)


def die(msg):
    sys.exit("pelican: " + msg)


# --------------------------------------------------------------------------- PNG (8-bit, not interlaced)

class Image:
    def __init__(self, w, h, px=None):
        self.w, self.h, self.px = w, h, px or [CLEAR] * (w * h)

    def paste(self, src, x0, y0, box=None):
        bx, by, bw, bh = box or (0, 0, src.w, src.h)
        for y in range(bh):
            s, d = (by + y) * src.w + bx, (y0 + y) * self.w + x0
            self.px[d:d + bw] = src.px[s:s + bw]

    def grown(self, k):
        out = []
        for y in range(self.h):
            row = [p for p in self.px[y * self.w:(y + 1) * self.w] for _ in range(k)]
            out += row * k
        return Image(self.w * k, self.h * k, out)

    def save(self, path):
        with open(path, "wb") as f: f.write(self.encode())

    def encode(self):
        raw = bytearray()
        for y in range(self.h):
            raw.append(0)
            for p in self.px[y * self.w:(y + 1) * self.w]:
                raw += bytes(p)
        def chunk(t, d):
            return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
        return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", self.w, self.h, 8, 6, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


def load_png(data):
    if isinstance(data, str):
        data = open(data, "rb").read()
    w, h = struct.unpack(">II", data[16:24])
    it = iter(load_raw(data))
    return Image(w, h, list(zip(it, it, it, it)))


def load_raw(data):
    """The pixels as RGBA bytes."""
    magick = shutil.which("magick")
    if magick:  # much quicker than the pure Python below, which gives the same pixels
        w, h = struct.unpack(">II", data[16:24])
        res = subprocess.run([magick, "-limit", "thread", "1", "png:-", "-depth", "8", "rgba:-"], input=data, capture_output=True)
        if not res.returncode and len(res.stdout) == w * h * 4: return res.stdout
    return bytes(v for p in load_png_slow(data).px for v in p)


def load_png_slow(data):
    pos, idat, plte, trns = 8, b"", b"", b""
    while pos < len(data):
        n, t = struct.unpack(">I4s", data[pos:pos + 8])
        d = data[pos + 8:pos + 8 + n]
        pos += n + 12
        if t == b"IHDR":
            w, h, bits, kind, _, _, lace = struct.unpack(">IIBBBBB", d)
        elif t == b"PLTE": plte = d
        elif t == b"tRNS": trns = d
        elif t == b"IDAT": idat += d
    if lace or (bits != 8 and kind != 3):
        die("only 8-bit, non-interlaced PNGs are supported")
    ch = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[kind]
    raw, stride, bpp = zlib.decompress(idat), (w * ch * bits + 7) // 8, max(1, ch * bits // 8)
    prev, px = bytearray(stride), []
    for y in range(h):
        f = raw[y * (stride + 1)]
        cur = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if f == 2 and not any(cur):
            cur = prev
        elif f and (f != 1 and any(prev) or any(cur)):
            for i in range(stride):
                a = cur[i - bpp] if i >= bpp else 0
                b = prev[i]
                if f == 1: add = a
                elif f == 2: add = b
                elif f == 3: add = (a + b) // 2
                else:
                    c = prev[i - bpp] if i >= bpp else 0
                    p = a + b - c
                    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                    add = a if pa <= pb and pa <= pc else b if pb <= pc else c
                cur[i] = (cur[i] + add) & 255
        if kind == 6:
            it = iter(cur)
            px += zip(it, it, it, it)
        elif kind == 2:
            it = iter(cur)
            px += [(r, g, b, 255) for r, g, b in zip(it, it, it)]
        elif kind == 3:
            for x in range(w):
                i = cur[x * bits // 8] >> (8 - bits - x * bits % 8) & ((1 << bits) - 1)
                px.append((*plte[i * 3:i * 3 + 3], trns[i] if i < len(trns) else 255))
        elif kind == 4:
            px += [(cur[x], cur[x], cur[x], cur[x + 1]) for x in range(0, stride, 2)]
        else:
            px += [(v, v, v, 255) for v in cur]
        prev = cur
    return Image(w, h, px)


# --------------------------------------------------------------------------- poses

FLAGS = ("fall", "air", "trail")


def read_pose(path, shared=False):
    """-> (stance, {anim: {"hit": n, "frames": [{"parts": {}, "show": set, "hide": set, "flags": set}]}})"""
    stance, anims, cur = {}, {}, None

    def moves(tokens, where):
        fr = {"parts": {}, "show": set(), "hide": set(), "flags": set(), "shared": shared}
        for t in tokens:
            if t in FLAGS: fr["flags"].add(t)
            elif t[0] == "+": fr["show"].add(t[1:])
            elif t[0] == "-": fr["hide"].add(t[1:])
            else:
                try:
                    part, v = t.split(":")
                    v = [float(x) for x in v.split(",")] + [0, 0]
                    fr["parts"][part] = v[:3]
                except ValueError:
                    die(f"{where}: can't read '{t}' (want part:degrees[,dx,dy], +part, -part, fall or air)")
        return fr

    for no, line in enumerate(open(path), 1):
        body, where = line.split("#")[0].rstrip(), f"{os.path.relpath(path, ROOT)}:{no}"
        if not body.strip(): continue
        tok = body.split()
        if body[0].isspace():
            if cur is None: die(f"{where}: a frame before any animation")
            cur["frames"].append(moves(tok, where))
        elif tok[0] == "use":
            s, a = read_pose(os.path.join(ART, "poses", tok[1] + ".pose"), True)
            stance.update(s)
            anims.update(a)
        elif tok[0] == "drop":  # leave out animations of the used file
            for t in tok[1:]: anims.pop(t, None)
        elif tok[0] == "stance":
            stance.update(moves(tok[1:], where)["parts"])
        else:
            cur = anims[tok[0]] = {"hit": None, "frames": []}
            for t in tok[1:]:
                if not t.startswith("hit="): die(f"{where}: frames go on their own indented lines")
                cur["hit"] = int(t[4:])
    for name, a in anims.items():
        if not a["frames"]: die(f"{path}: '{name}' has no frames")
        if a["hit"] is not None and a["hit"] >= len(a["frames"]): die(f"{path}: '{name}' hit={a['hit']} is past its last frame")
    return stance, anims


# --------------------------------------------------------------------------- the puppet

def mul(m, n):
    a, b, c, d, e, f = m
    g, h, i, j, k, l = n
    return (a * g + c * h, b * g + d * h, a * i + c * j, b * i + d * j, a * k + c * l + e, b * k + d * l + f)


def turn(deg, x, y):
    s, c = math.sin(math.radians(deg)), math.cos(math.radians(deg))
    return (c, s, -s, c, x - c * x + s * y, y - s * x - c * y)


def pair(s):
    return tuple(float(v) for v in s.replace(",", " ").split())


def parse(path, swap={}):
    text = open(path).read()
    for a, b in swap.items():
        if a not in text: die(f"{os.path.basename(path)} has no colour {a} to swap")
    if swap: text = re.sub("|".join(swap), lambda m: swap[m[0]], text)
    try:
        return ET.fromstring(text)
    except ET.ParseError as e:
        die(f"{path}: {e}")


def soften(d, r):
    """Rounds the corners of the straight-edged outlines in a path. Curved outlines, small details and sharp
    points (blades, spikes) are left as drawn."""
    tok = re.findall(r"[A-Za-z]|-?(?:\d+\.?\d*|\.\d+)", d)
    subs, i, x, y, cmd = [], 0, 0.0, 0.0, ""
    while i < len(tok):
        if tok[i].isalpha(): cmd = tok[i]; i += 1
        if cmd in "Zz":
            x, y = subs[-1][0]
            continue
        rel, c = cmd.islower(), cmd.upper()
        if c not in "MLHV": return d  # curves: already drawn the way they should look
        if c in "ML": nx, ny, i = float(tok[i]), float(tok[i + 1]), i + 2
        elif c == "H": nx, ny, i = float(tok[i]), 0.0 if rel else y, i + 1
        else: nx, ny, i = 0.0 if rel else x, float(tok[i]), i + 1
        x, y = (x + nx, y + ny) if rel else (nx, ny)
        if c == "M": subs.append([(x, y)]); cmd = "l" if rel else "L"
        else: subs[-1].append((x, y))
    out = ""
    for pts in subs:
        pts = [p for k, p in enumerate(pts) if math.dist(p, pts[k - 1]) > 1e-6] or pts
        w, h = (max(p[k] for p in pts) - min(p[k] for p in pts) for k in (0, 1))
        if len(pts) < 3 or min(w, h) < 3.5:
            out += "M" + "L".join("%g %g " % p for p in pts) + "z"
            continue
        for k, p in enumerate(pts):
            a, b = pts[k - 1], pts[(k + 1) % len(pts)]
            la, lb = math.dist(p, a), math.dist(p, b)
            cos = ((a[0] - p[0]) * (b[0] - p[0]) + (a[1] - p[1]) * (b[1] - p[1])) / (la * lb)
            if cos > 0.5: out += "%s%g %g " % ("L" if k else "M", *p)
            else:
                ta, tb = min(r * 1.6, la * 0.5) / la, min(r * 1.6, lb * 0.5) / lb
                out += "%s%.3f %.3fQ%g %g %.3f %.3f" % ("L" if k else "M", p[0] + (a[0] - p[0]) * ta, p[1] + (a[1] - p[1]) * ta, *p,
                                                       p[0] + (b[0] - p[0]) * tb, p[1] + (b[1] - p[1]) * tb)
        out += "z"
    return out


class Puppet:
    def __init__(self, name):
        self.name, path = name, os.path.join(ART, name + ".svg")
        if not os.path.exists(path): die(f"no {os.path.relpath(path, ROOT)} (try: pelican.py new {name})")
        root, pose = parse(path), os.path.join(ART, name + ".pose")
        own = {k[5:]: v for k, v in root.attrib.items() if k.startswith("data-")}
        if "base" in own:  # another puppet in new colours
            base = os.path.join(ART, own["base"] + ".svg")
            root = parse(base, dict(c.split(":") for c in own.get("swap", "").split()))
            for k, v in own.items(): root.set("data-" + k, v)
            if not os.path.exists(pose): pose = base[:-4] + ".pose"
        self.opt = {k[5:]: v for k, v in root.attrib.items() if k.startswith("data-")}
        self.ox, self.oy, w, h = pair(root.get("viewBox"))
        self.w, self.h = int(w), int(h)
        self.feet = pair(self.opt.get("feet", f"{w / 2},{h - 4}"))
        self.at = (self.feet[0] - self.ox, self.feet[1] - self.oy)  # the same point in canvas pixels
        for im in root.iter(SVG + "image"): self.embed(im)
        self.scale = int(self.opt.get("scale", 2))
        self.fine = int(self.opt.get("detail", 1))
        if self.scale % self.fine: die(f"{name}: data-scale must be a multiple of data-detail")
        self.scale //= self.fine
        if self.fine > 1: self.fine *= float(self.opt.get("size", 1))
        self.muted = self.fine != 1 and "raw" not in self.opt and self.opt.get("grade") != "0"
        bend = float(self.opt.get("round", 1.2 if self.fine > 1 else 0))
        if bend:
            for e in root.iter(SVG + "path"):
                if e.get("fill") != "none" and not e.get("stroke"): e.set("d", soften(e.get("d"), bend))
        self.uw, self.uh = self.w, self.h  # in SVG units; everything after rendering is in pixels
        self.w, self.h, self.at = round(self.w * self.fine), round(self.h * self.fine), (self.at[0] * self.fine, self.at[1] * self.fine)
        self.defs = [e for e in root if e.tag in (SVG + "defs", SVG + "style")]
        self.parts = [e for e in root if e.tag == SVG + "g" and e.get("id") and e.get("id") not in self.opt.get("drop", "").split()]
        self.by_id = {p.get("id"): p for p in self.parts}
        for p in self.parts:
            seen, q = set(), p
            while q is not None:
                if q.get("id") in seen: die(f"{name}: '{p.get('id')}' is its own ancestor")
                seen.add(q.get("id"))
                up = q.get("data-parent")
                if up and up not in self.by_id: die(f"{name}: parent '{up}' of '{q.get('id')}' doesn't exist")
                q = self.by_id.get(up)
        self.stance, self.anims = read_pose(pose)
        for a in self.anims.values():
            for f in a["frames"]:
                for p in set(f["parts"]) | f["show"] | f["hide"]:
                    if p != "root" and p not in self.by_id and not f["shared"] and "base" not in own and p not in self.opt.get("drop", "").split(): die(f"{name}.pose: no part '{p}'")

    def embed(self, im):
        """Puts the picture inside the SVG, since rsvg won't open files elsewhere. "cell:lord/idle/1" is a frame
        of an existing atlas, placed so its ground point is on this puppet's data-feet."""
        href = im.get("href", "")
        if href.startswith("cell:"):
            name, anim, col = href[5:].split("/")
            cell, (w, h, ax, fy) = atlas_frame(name, anim, int(col))
            data = cell.encode()
            for k, v in zip(("x", "y", "width", "height"), (self.feet[0] - ax, self.feet[1] - fy, w, h)): im.set(k, f"{v:g}")
        else:
            data = open(os.path.join(ART, href), "rb").read()
        im.set("href", "data:image/png;base64," + base64.b64encode(data).decode())

    def matrices(self, frame):
        done = {}

        def of(pid):
            if pid in done: return done[pid]
            part = self.by_id.get(pid)
            piv = self.feet if part is None else pair(part.get("data-pivot", "%f,%f" % self.feet))
            r, dx, dy = [a + b for a, b in zip(frame["parts"].get(pid, (0, 0, 0)), self.stance.get(pid, (0, 0, 0)))]
            own = mul((1, 0, 0, 1, dx, dy), turn(r, *piv))
            if part is not None and part.get("data-size"):
                k = float(part.get("data-size"))
                own = mul(own, (k, 0, 0, k, piv[0] * (1 - k), piv[1] * (1 - k)))
            if part is None:
                m, total = own, r
            else:
                pm, ptotal = of(part.get("data-parent") or "root")
                if part.get("data-level"):  # follow the parent's position but not its turn
                    x = pm[0] * piv[0] + pm[2] * piv[1] + pm[4]
                    y = pm[1] * piv[0] + pm[3] * piv[1] + pm[5]
                    # lying down, "level" would leave feet sticking out sideways, so follow big root turns
                    lie = frame["parts"].get("root", (0,))[0]
                    k = math.hypot(pm[0], pm[1])  # but keep its parents' size
                    grow = (k, 0, 0, k, piv[0] * (1 - k), piv[1] * (1 - k))
                    m, total = mul((1, 0, 0, 1, x - piv[0], y - piv[1]), mul(turn(lie, *piv), mul(grow, own))), r + lie
                else:
                    m, total = mul(pm, own), ptotal + r
            done[pid] = (m, total)
            return done[pid]

        return {p.get("id"): of(p.get("id"))[0] for p in self.parts}

    def visible(self, part, frame):
        pid = part.get("id")
        return pid not in frame["hide"] and (pid in frame["show"] or not part.get("data-hidden"))

    def render(self):
        """-> {anim: [Image, ...]} at art-pixel size, before enlarging. One process per animation."""
        with ProcessPoolExecutor(min(len(self.anims), max(1, (os.cpu_count() or 2) - 2))) as pool:
            return dict(zip(self.anims, pool.map(render_anim, [self.name] * len(self.anims), self.anims)))

    def render_anim(self, only):
        frames = [(only, f) for f in self.anims[only]["frames"]]
        n = len(self.parts)
        # One tile per part per frame: parts are kept apart so each can be shaded and seamed on its own.
        W, H = self.w * n, self.h * len(frames)
        if max(W, H) > 32000: die("too many parts or frames for one render")
        sheet = ET.Element(SVG + "svg", {"width": str(W), "height": str(H), "viewBox": f"0 0 {W} {H}",
                                         "shape-rendering": "crispEdges", "image-rendering": "optimizeSpeed"})
        sheet.extend(self.defs)
        for r, (_, f) in enumerate(frames):
            ms = self.matrices(f)
            for c, p in enumerate(self.parts):
                if not self.visible(p, f): continue
                tile = ET.SubElement(sheet, SVG + "svg", {"x": str(c * self.w), "y": str(r * self.h), "width": str(self.w),
                                                          "height": str(self.h), "viewBox": f"{self.ox} {self.oy} {self.uw} {self.uh}"})
                g = copy.deepcopy(p)
                del g.attrib["id"]
                own = g.get("transform")
                g.set("transform", "matrix(%.5f %.5f %.5f %.5f %.5f %.5f)" % ms[p.get("id")] + (" " + own if own else ""))
                tile.append(g)
        os.makedirs(OUT, exist_ok=True)
        svg = os.path.join(OUT, f".{self.name}.{only}.sheet.svg")
        ET.ElementTree(sheet).write(svg)
        try:
            cmd = ["rsvg-convert", "--unlimited", svg]
            res = subprocess.run(cmd, capture_output=True)
        except FileNotFoundError:
            die("rsvg-convert is missing: brew install librsvg")
        finally:
            os.remove(svg)
        if res.returncode: die("rsvg-convert: " + res.stderr.decode())
        big = load_raw(res.stdout)
        out = {}
        for r, (a, f) in enumerate(frames):
            tiles, ms = [], self.matrices(f)
            for c, p in enumerate(self.parts):
                t = {}
                if self.visible(p, f):
                    for y in range(self.h):
                        s = ((r * self.h + y) * W + c * self.w) * 4
                        row = big[s:s + self.w * 4]
                        if not any(row[3::4]): continue
                        for x, alpha in enumerate(row[3::4]):
                            if alpha: t[x, y] = tuple(row[x * 4:x * 4 + 4])
                tiles.append((p, t))
            out.setdefault(a, []).append(self.compose(tiles, f, f"{a} {len(out.get(a, []))}", ms))
        return out[only]

    def weave(self, m):
        """Grain for a part: a number from -1 to 1 for each pixel, fixed to the part so it moves with it."""
        a, b, c, d, e, f = m
        det, s = (a * d - b * c) or 1, self.fine

        def at(x, y):
            u, v = x / s + self.ox - e, y / s + self.oy - f
            u, v = (d * u - c * v) / det * s, (a * v - b * u) / det * s
            return 0.6 * speck(u / 2.6, v / 3.4) + 0.4 * speck(u + 50, v + 50)
        return at

    def compose(self, tiles, frame, label, ms):
        canvas, raw = {}, "raw" in self.opt
        limb = {}  # parts joined to each other are lit as one form
        if self.fine > 1:
            top = {}
            for p, _ in tiles:
                q = p
                while q.get("data-join") and q.get("data-parent") in self.by_id: q = self.by_id[q.get("data-parent")]
                top[p.get("id")] = q.get("id")
            for p, t in tiles:
                if not p.get("data-fx"): limb.setdefault(top[p.get("id")], set()).update(xy for xy, q in t.items() if q[3] >= 128)
        for p, t in tiles:
            if p.get("data-fx"):
                for xy, q in t.items(): canvas[xy] = (over(q, canvas.get(xy, (CLEAR,))[0]), "fx" if xy not in canvas else canvas[xy][1])
                continue
            solid = {xy: q[:3] + (255,) for xy, q in t.items() if q[3] >= 128}
            depth = int(p.get("data-shade", 0 if raw else 1))
            pid, up = p.get("id"), p.get("data-parent")
            if depth and self.fine > 1:
                solid = light(solid, limb[top[p.get("id")]], (1.5 + depth * 1.6) * self.fine,
                              self.weave(ms[pid]) if self.muted and pid != "head" else None)
                if p.get("data-face"):  # a face is lit flat: shadow along a jaw reads as a beard
                    face = {tuple(int(c[i:i + 2], 16) for i in (1, 3, 5)) + (255,) for c in p.get("data-face").split()}
                    solid.update((xy, q) for xy, q in t.items() if q in face)
            elif depth:
                shaded = {}
                for (x, y), q in solid.items():
                    lit, dark = (x - 1, y - 1) not in solid, (x + depth, y + depth) not in solid
                    deep = depth > 1 and ((x + 1, y + 1) not in solid or (x, y + 1) not in solid)
                    shaded[x, y] = q if lit == dark else tone(q, 1) if lit else tone(q, -2 if deep else -1)
                solid = shaded
            if p.get("data-ink", "0" if raw else "1") != "0":
                for x, y in solid:
                    for nb in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                        if nb in solid or nb not in canvas: continue
                        q, owner = canvas[nb]
                        if owner == "fx" or (p.get("data-join") and owner == up): continue
                        canvas[nb] = (tone(q, -3), owner)
            for xy, q in solid.items(): canvas[xy] = (q, pid)

        line = self.opt.get("outline", "none" if raw else "#14101a")
        if line != "none":
            ink = tuple(int(line[i:i + 2], 16) for i in (1, 3, 5)) + (255,)
            # Outlines take a little of the colour they enclose, as 16-colour sprites did, so they don't look stamped on.
            for (x, y), (q, owner) in list(canvas.items()):
                if owner == "fx": continue
                edge = tuple((a + b * 2) // 3 for a, b in zip(ink[:3], tone(q, -4))) + (255,)
                for nb in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if nb not in canvas: canvas[nb] = (edge, "line")
                    elif canvas[nb][1] == "fx": canvas[nb] = (over(canvas[nb][0], ink), "line")

        if self.muted:
            canvas = {xy: (q if o == "fx" else mute(q), o) for xy, (q, o) in canvas.items()}

        if "trail" in frame["flags"]:
            body = [(xy, q) for xy, (q, o) in canvas.items() if o not in ("fx", "line")]
            for back, alpha in ((round(9 * self.fine), 130), (round(18 * self.fine), 70), (round(27 * self.fine), 34)):
                for (x, y), q in body:
                    if (x - back, y) not in canvas: canvas[x - back, y] = (tone(q, 1)[:3] + (alpha,), "fx")

        # Stand it on the ground.
        dy = 0
        if "air" not in frame["flags"]:
            feet = {p.get("id") for p, _ in tiles if p.get("data-foot")}
            rest = [y for (x, y), (q, o) in canvas.items() if (o in feet if feet and "fall" not in frame["flags"] else o not in ("fx", "line"))]
            if rest: dy = int(self.at[1]) - 1 - max(rest)
        img, cut = Image(self.w, self.h), False
        for (x, y), (q, _) in canvas.items():
            if 0 <= x < self.w and 0 <= y + dy < self.h: img.px[(y + dy) * self.w + x] = q
            else: cut = True
            cut |= x in (0, self.w - 1) or y in (0, self.h - 1)
        if cut: print(f"  warning: {self.name} {label} touches the edge of the canvas and may be cut off; enlarge the viewBox")
        return img


def speck(u, v):
    n = (math.floor(u) * 374761393 + math.floor(v) * 668265263) & 0xffffffff
    n = ((n ^ (n >> 13)) * 1274126177) & 0xffffffff
    return ((n ^ (n >> 16)) & 1023) / 511.5 - 1


_muted = {}


def mute(q):
    """Toward the older sprites' look: less candy in the colours, deeper darks."""
    if q not in _muted:
        h, s, v = colorsys.rgb_to_hsv(*(c / 255 for c in q[:3]))
        skin = 0.02 < h < 0.11 and s < 0.6 and v > 0.45
        if not skin: s, v = s * 0.8, v * (0.8 + 0.14 * v)
        _muted[q] = tuple(round(c * 255) for c in colorsys.hsv_to_rgb(h, s, v)) + (q[3],)
    return _muted[q]


def light(pixels, solid, reach, grain=None):
    """Shades the pixels of a part, within the whole limb `solid`, as if it were rounded: its height rises from the edge over `reach` pixels, and the slope is
    lit from the upper left in clean bands, cel style."""
    if not pixels: return pixels
    far = {}
    ring = [xy for xy in solid if any((xy[0] + i, xy[1] + j) not in solid for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
    queue = [(xy, xy) for xy in ring]
    for xy in ring: far[xy] = 0.0
    for (x, y), (ex, ey) in queue:  # spreads inward; each pixel remembers its nearest edge
        if far[x, y] >= reach: continue
        for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            nb = (x + i, y + j)
            d = math.hypot(nb[0] - ex, nb[1] - ey)
            if nb in solid and d < far.get(nb, 1e9) - 1e-6:
                far[nb] = d
                queue.append((nb, (ex, ey)))
    top = max(far.values()) or 1
    reach = min(reach, top + 0.5)  # thin parts are round all the way across
    up = {}
    for xy in solid:
        t = min(1, (far.get(xy, reach) + 0.5) / reach)
        up[xy] = math.sqrt(1 - (1 - t) ** 2) * reach
    out = {}
    for (x, y), q in pixels.items():
        gx = gy = 0  # a wide slope filter keeps the bands smooth
        for i in (-2, -1, 1, 2):
            for j in (-1, 0, 1):
                gx += up.get((x + i, y + j), 0) * i
                gy += up.get((x + j, y + i), 0) * i
        gx, gy = gx / 30, gy / 30
        lit = (gx * 0.55 + gy * 0.83) / math.sqrt(gx * gx + gy * gy + 0.35)
        if grain: lit += 0.42 * grain(x, y) - 0.06
        step = 2 if lit > 0.86 else 1 if lit > 0.5 else 0 if lit > -0.42 else -1 if lit > -0.8 else -2
        out[x, y] = tone(q, step) if step else q
    return out


def render_anim(name, anim):
    return Puppet(name).render_anim(anim)


def over(top, under):
    a, b = top[3] / 255, under[3] / 255
    o = a + b * (1 - a)
    if not o: return CLEAR
    return tuple(round((t * a + u * b * (1 - a)) / o) for t, u in zip(top[:3], under[:3])) + (round(o * 255),)


_tones = {}


def tone(q, step):
    """Steps along a colour ramp: shadows darken toward blue, lights warm up. -3 is seam ink, -4 the outline."""
    if (q, step) not in _tones:
        h, s, v = colorsys.rgb_to_hsv(*(c / 255 for c in q[:3]))
        if step > 0:
            v, s = (min(1, v * 1.16 + 0.03), s * 0.88) if step == 1 else (min(1, v * 1.34 + 0.07), s * 0.7)
        else:
            v *= {-1: 0.7, -2: 0.5, -3: 0.34, -4: 0.24}[step]
            s = min(1, s * 1.12 + 0.05)
            d = ((0.68 - h + 0.5) % 1) - 0.5  # shortest way round to blue
            h = (h + max(-0.035, min(0.035, d))) % 1
        _tones[q, step] = tuple(round(c * 255) for c in colorsys.hsv_to_rgb(h, s, v)) + (q[3],)
    return _tones[q, step]


# --------------------------------------------------------------------------- atlases

def trim(anims, feet):
    """The smallest cell that holds every frame, as (x0, y0, w, h); the feet line always fits."""
    xs, ys = [int(feet[0])], [int(feet[1]) - 1]
    for f in (f for fs in anims.values() for f in fs):
        for y in range(f.h):
            row = f.px[y * f.w:(y + 1) * f.w]
            hits = [x for x, p in enumerate(row) if p[3]]
            if hits: xs += (hits[0], hits[-1]); ys.append(y)
    # A clear pixel all round, so smoothing on the map doesn't bleed between cells.
    x0, y0 = max(0, min(xs) - 1), max(0, min(ys) - 1)
    return x0, y0, min(anims_w(anims), max(xs) + 2) - x0, min(anims_h(anims), max(ys) + 2) - y0


def anims_w(a): return next(iter(a.values()))[0].w
def anims_h(a): return next(iter(a.values()))[0].h


def row_line(name, count, hit):
    return f"{name} {count}" + (f" {hit}" if hit is not None else "")


def build(name):
    p = Puppet(name)
    if "patch" in p.opt:
        used = re.findall(r"cell:(\w+)/(\w+)/", open(os.path.join(ART, name + ".svg")).read())
        for a in p.anims:
            if (p.opt["patch"], a) in used: die(f"{name} would overwrite the '{a}' row it is cut from")
    anims = p.render()
    x0, y0, w, h = trim(anims, p.at)
    k = p.scale
    cells = {}
    for a, fs in anims.items():
        for f in fs:
            c = Image(w, h)
            c.paste(f, 0, 0, (x0, y0, w, h))
            cells.setdefault(a, []).append(c.grown(k))
    cw, ch, ax, fy = w * k, h * k, round((p.at[0] - x0) * k), round((p.at[1] - y0) * k)
    note = f"# built by tools/pelican.py from art/{name}.svg"
    if "patch" in p.opt:
        return patch(p, note, cells, cw, ch, ax, fy)
    atlas = Image(cw * max(map(len, cells.values())), ch * len(cells))
    lines = [note, f"cell {cw} {ch} {ax} {fy}"]
    if "size" in p.opt and p.fine == 1: lines.append("size " + p.opt["size"])
    if "battle" in p.opt: lines.append("scale " + p.opt["battle"])
    for r, (a, fs) in enumerate(cells.items()):
        for c, f in enumerate(fs): atlas.paste(f, c * cw, r * ch)
        lines.append(row_line(a, len(fs), p.anims[a]["hit"]))
    save(name, atlas, lines)


def save(name, atlas, lines):
    base = os.path.join(SPRITES, name + "_anim")
    atlas.save(base + ".png")
    open(base + ".txt", "w").write("\n".join(lines) + "\n")
    print(f"{name}: {atlas.w}x{atlas.h}, " + ", ".join(l for l in lines if l[0] != "#"))


def read_atlas(name):
    base = os.path.join(SPRITES, name + "_anim")
    if not os.path.exists(base + ".txt"): die(f"no atlas assets/sprites/{name}_anim.txt")
    lines, cell, row, rows = open(base + ".txt").read().splitlines(), None, 0, {}
    for i, l in enumerate(lines):
        t = l.split()
        if not t or t[0][0] == "#" or t[0] in ("scale", "size"): continue
        if t[0] == "cell": cell = [int(v) for v in t[1:5]]; cell_line = i
        else: rows[t[0].lstrip("-")] = (row, i); row += 1
    return load_png(base + ".png"), lines, cell, cell_line, rows, row


def atlas_frame(name, anim, col):
    atlas, _, (w, h, ax, fy), _, rows, _ = read_atlas(name)
    if anim not in rows: die(f"{name} has no '{anim}' row; it has " + ", ".join(rows))
    out = Image(w, h)
    out.paste(atlas, 0, 0, (col * w, rows[anim][0] * h, w, h))
    return out, (w, h, ax, fy)


def patch(p, note, cells, cw, ch, ax, fy):
    """Adds or replaces rows of an existing atlas, widening its cells if the new frames need the room."""
    target = p.opt["patch"]
    old, lines, (ow, oh, oax, ofy), cell_line, rows, count = read_atlas(target)
    left, top = max(ax, oax), max(fy, ofy)
    nw, nh = left + max(cw - ax, ow - oax), top + max(ch - fy, oh - ofy)
    cols = max(old.w // ow, max(map(len, cells.values())))
    new = sum(a not in rows for a in cells)
    atlas = Image(nw * cols, nh * (count + new))
    for r in range(count):
        for c in range(old.w // ow):
            atlas.paste(old, c * nw + left - oax, r * nh + top - ofy, (c * ow, r * oh, ow, oh))
    lines[cell_line] = f"cell {nw} {nh} {left} {top}"
    order = list(rows)
    for a, fs in cells.items():
        text = row_line(a, len(fs), p.anims[a]["hit"])
        if a in order: r = order.index(a); lines[rows[a][1]] = text
        else: r = len(order); order.append(a); lines.append(text)
        atlas.paste(Image(nw * cols, nh), 0, r * nh)
        for c, f in enumerate(fs): atlas.paste(f, c * nw + left - ax, r * nh + top - fy)
    src = f"from art/{p.name}.svg"
    lines = [l for l in lines if src not in l]
    lines.insert(0, f"# {', '.join(cells)}: built by tools/pelican.py {src}")
    save(target, atlas, lines)


# --------------------------------------------------------------------------- looking at things

FRAME_CS = {"idle": 18, "walk": 10, "attack": 10, "hurt": 12, "dodge": 12, "death": 16}


def preview(name, zoom):
    p = Puppet(name)
    anims = p.render()
    x0, y0, w, h = trim(anims, p.at)
    bg, alt, line = (92, 98, 112, 255), (84, 90, 104, 255), (150, 156, 172, 255)
    cols = max(map(len, anims.values()))
    sheet = Image(w * cols, h * len(anims), [bg] * (w * cols * h * len(anims)))
    flat = []
    for r, (a, fs) in enumerate(anims.items()):
        for c, f in enumerate(fs):
            cell = Image(w, h)
            for y in range(h):
                for x in range(w):
                    q = f.px[(y0 + y) * f.w + x0 + x]
                    base = line if y0 + y == int(p.at[1]) else alt if (c + r) % 2 else bg
                    cell.px[y * w + x] = over(q, base)
            sheet.paste(cell, c * w, r * h)
            flat.append((a, cell))
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, name + ".png")
    sheet.grown(zoom).save(path)
    print(path + "   rows: " + ", ".join(f"{a} {len(f)}" for a, f in anims.items()))
    magick = shutil.which("magick")
    if not magick: return
    cmd, tmp = [magick, "-loop", "0"], []
    for i, (a, cell) in enumerate(flat):
        t = os.path.join(OUT, f".{name}{i}.png")
        cell.grown(zoom).save(t)
        tmp.append(t)
        cmd += ["-delay", str(FRAME_CS.get(a, 12)), t]
    subprocess.run(cmd + [os.path.join(OUT, name + ".gif")], check=True)
    for t in tmp: os.remove(t)
    print(os.path.join(OUT, name + ".gif"))


def cutout(name, anim, col, zoom=8):
    out, (w, h, ax, fy) = atlas_frame(name, anim, col)
    big = out.grown(zoom)
    for y in range(big.h):
        for x in range(big.w):
            i = y * big.w + x
            q = over(big.px[i], (92, 98, 112, 255))
            ux, uy = x // zoom, y // zoom
            if (x % zoom == 0 and ux % 10 == 0) or (y % zoom == 0 and uy % 10 == 0):
                q = over((255, 230, 90, 190 if (x % zoom == 0 and ux % 50 == 0) or (y % zoom == 0 and uy % 50 == 0) else 70), q)
            big.px[i] = q
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, f"{name}_{anim}{col}.png")
    big.save(path)
    print(f"{path}\ngrid every 10px, bright every 50. For a puppet using those coordinates:\n"
          f'  <svg ... data-feet="{ax},{fy}" data-scale="1" data-raw="1" data-patch="{name}">\n'
          f'  <image href="cell:{name}/{anim}/{col}" clip-path="url(#head)"/>')


def new(name):
    svg, pose = os.path.join(ART, name + ".svg"), os.path.join(ART, name + ".pose")
    if os.path.exists(svg) or os.path.exists(pose): die(f"art/{name} already exists")
    text = open(os.path.join(ART, "poses", "mannequin.svg")).read()
    open(svg, "w").write(text)
    open(pose, "w").write("use humanoid\n")
    print(f"wrote art/{name}.svg and art/{name}.pose; edit, then: python3 tools/pelican.py preview {name}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build"); b.add_argument("names", nargs="*"); b.add_argument("--all", action="store_true")
    v = sub.add_parser("preview"); v.add_argument("names", nargs="+"); v.add_argument("--zoom", type=int, default=3)
    c = sub.add_parser("cutout"); c.add_argument("name"); c.add_argument("anim"); c.add_argument("frame", type=int, nargs="?", default=0)
    n = sub.add_parser("new"); n.add_argument("name")
    a = ap.parse_args()
    if a.cmd == "build":
        names = sorted(f[:-4] for f in os.listdir(ART) if f.endswith(".svg") and f[0] != ".") if a.all else a.names
        if not names: die("build what? give names, or --all")
        for x in names: build(x)
    elif a.cmd == "preview":
        for x in a.names: preview(x, a.zoom)
    elif a.cmd == "cutout": cutout(a.name, a.anim, a.frame)
    else: new(a.name)


if __name__ == "__main__":
    main()
