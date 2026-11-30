#!/usr/bin/env python3
"""Builds Balatro.pak from a Balatro.exe (needs Pillow: pip install pillow)."""
import math, os, shutil, struct, subprocess, sys, zipfile, io
from PIL import Image, ImageDraw, ImageFont
import lua_loc
import gen_editions

TEXTURES = [
    "8BitDeck", "BlindChips", "Enhancers", "Jokers", "ShopSignAnimation",
    "Tarots", "boosters", "gamepad_ui", "tags", "ui_assets", "balatro", "Vouchers",
]
SOUNDS = [  # (name, max seconds)
    ("ambientFire2", 4.5), ("button", 0), ("cancel", 0), ("card1", 0), ("chips1", 0),
    ("coin3", 0), ("highlight1", 0), ("multhit1", 0), ("tarot1", 0), ("whoosh1", 0), ("win", 0),
]
MUSIC = "music1"


def decode_pcm(ogg, seconds=0):
    """ogg -> raw 16-bit stereo 44100 Hz PCM (needs ffmpeg in PATH)."""
    ffmpeg = shutil.which("ffmpeg")
    if not ffmpeg:
        sys.exit("ffmpeg not found in PATH (winget install ffmpeg)")
    cmd = [ffmpeg, "-v", "error", "-i", "pipe:0", "-f", "s16le", "-ar", "44100", "-ac", "2"]
    if seconds:
        cmd += ["-t", str(seconds)]
    r = subprocess.run(cmd + ["pipe:1"], input=ogg, capture_output=True)
    if r.returncode != 0 or not r.stdout:
        sys.exit("ffmpeg failed: " + r.stderr.decode(errors="replace"))
    return r.stdout[: len(r.stdout) & ~3]


BG_W, BG_H, BG_FRAMES = 192, 108, 8

def swirl_frame(t):
    """Main menu background: the original splash shader evaluated on the CPU."""
    size = math.hypot(BG_W, BG_H)
    mid = (BG_W / size / 2, BG_H / size / 2)
    c1 = (0.996, 0.373, 0.333)
    c2 = (0.0, 0.616, 1.0)
    black = (0.186, 0.233, 0.242)
    vort = 0.4
    spd0 = t * vort
    out = bytearray()
    for py in range(BG_H):
        for px in range(BG_W):
            ux = (px + 0.5 - BG_W / 2) / size
            uy = (py + 0.5 - BG_H / 2) / size
            ul = math.hypot(ux, uy)
            ang = math.atan2(uy, ux) + (2.2 + 0.4 * min(6.0, spd0)) * ul - 1.0 - spd0 * 0.05 - min(6.0, spd0) * spd0 * 0.02
            sx = (ul * math.cos(ang) + mid[0]) - mid[0]
            sy = (ul * math.sin(ang) + mid[1]) - mid[1]
            sx *= 30.0
            sy *= 30.0
            speed = t * 6.0 * vort + 1033.0
            u2x = u2y = sx + sy
            for _ in range(5):
                m = math.sin(max(sx, sy))
                u2x += m + sx
                u2y += m + sy
                sx += 0.5 * math.cos(5.1123314 + 0.353 * u2y + speed * 0.131121)
                sy += 0.5 * math.sin(u2x - 0.113 * speed)
                k = math.cos(sx + sy) - math.sin(sx * 0.711 - sy)
                sx -= k
                sy -= k
            smoke = min(2.0, max(-2.0, 1.5 + math.hypot(sx, sy) * 0.12 - 0.17 * min(10.0, t * 1.2 - 4.0)))
            if smoke < 0.2:
                smoke = (smoke - 0.2) * 0.6 + 0.2
            c1p = max(0.0, 1.0 - 2.0 * abs(1.0 - smoke))
            c2p = max(0.0, 1.0 - 2.0 * smoke)
            cb = 1.0 - min(1.0, c1p + c2p)
            flash = max(0.0, max(c1p, c2p) * 5.0 - 4.4)
            for k in range(3):
                v = c1[k] * c1p + c2[k] * c2p + cb * black[k]
                v = v * (1.0 - flash) + flash
                out.append(max(0, min(255, int(v * 255.0))))
            out.append(255)
    return bytes(out)


FONT_CELL_W, FONT_CELL_H = 8, 14

CP437_FIX = {"\u00c1": "A", "\u00cd": "I", "\u00d3": "O", "\u00da": "U", "\u201c": '"', "\u201d": '"', "\u2018": "'", "\u2019": "'", "\u2026": "...", "\u2014": "-", "\u2013": "-", "\u00ab": '"', "\u00bb": '"', "\u00d1": "N", "\u00dc": "U", "\u00a0": " "}


def encode_lang(text):
    out = bytearray()
    for ch in text:
        ch = CP437_FIX.get(ch, ch)
        try:
            out += ch.encode("cp437")
        except UnicodeEncodeError:
            out += b"?"
    return bytes(out)


def read_rows(path):
    if not os.path.exists(path):
        return None
    rows = {}
    for line in open(path, encoding="utf8").read().split("\n"):
        if "\t" in line:
            key, val = line.split("\t", 1)
            rows[key] = val
    return rows


def official_names(z):
    """English -> Spanish item names, read from the game's own localization files."""
    try:
        en = lua_loc.parse(z.read("localization/en-us.lua").decode("utf8"))
        es = lua_loc.parse(z.read("localization/es_419.lua").decode("utf8"))
    except KeyError:
        return {}
    names = {}
    for group, items in en["descriptions"].items():
        for key, item in items.items():
            other = es["descriptions"].get(group, {}).get(key)
            if other and "name" in item and "name" in other:
                names[item["name"]] = other["name"]
    return names


def build_lang(z, here):
    names = official_names(z)
    rows = {}
    keys_path = os.path.join(here, "lang_official_names.txt")
    if os.path.exists(keys_path):
        for key in open(keys_path, encoding="utf8").read().split("\n"):
            if key in names:
                rows[key] = names[key]
    for fname in ("lang_es.txt", "lang_es.local.txt"):
        extra = read_rows(os.path.join(here, fname))
        if extra:
            rows.update(extra)
    if not rows:
        return None
    return f"{len(rows)}\n" + "".join(f"{k}\t{v}\n" for k, v in rows.items())


def build_font(ttf_bytes):
    """m6x11plus rendered on a 16x16 grid (CP437 order) plus a table with the advance of each glyph."""
    font = ImageFont.truetype(io.BytesIO(ttf_bytes), 16)
    atlas = Image.new("RGBA", (FONT_CELL_W * 16, FONT_CELL_H * 16), (0, 0, 0, 0))
    widths = bytearray(256)
    for code in range(256):
        try:
            ch = bytes([code]).decode("cp437")
        except UnicodeDecodeError:
            ch = ""
        printable = 32 <= code < 127 or (code >= 128 and ch and ord(ch) < 0x250 and ch.isprintable())
        if not printable:
            widths[code] = 4
            continue
        bb = font.getbbox(ch, anchor="la")
        ox = max(0, -bb[0])
        adv = max(1, min(FONT_CELL_W, max(int(round(font.getlength(ch))), ox + max(bb[2], 0))))
        widths[code] = adv
        if ch == " ":
            continue
        cell = Image.new("L", (FONT_CELL_W, FONT_CELL_H), 0)
        d = ImageDraw.Draw(cell)
        d.text((ox, -3), ch, font=font, fill=255, anchor="la")
        px = cell.load()
        for y in range(FONT_CELL_H):
            for x in range(adv):
                if px[x, y] >= 128:
                    atlas.putpixel(((code % 16) * FONT_CELL_W + x, (code // 16) * FONT_CELL_H + y), (255, 255, 255, 255))
    return atlas, bytes(widths)


GAME_BG_FRAMES = 8
GAME_BG_SPIN = 0.35
GAME_BG_RANGE = 1.4

def paint_frame(t):
    """In-game background: the paint amount of the original shader, as an 8-bit index. The game colours it with a palette."""
    size = math.hypot(BG_W, BG_H)
    mid = (BG_W / size / 2, BG_H / size / 2)
    out = bytearray()
    for py in range(BG_H):
        for px in range(BG_W):
            ux = (px + 0.5 - BG_W / 2) / size - 0.12
            uy = (py + 0.5 - BG_H / 2) / size
            ul = math.hypot(ux, uy)
            ang = math.atan2(uy, ux) + 302.2 - 10.0 * (GAME_BG_SPIN * ul + (1.0 - GAME_BG_SPIN))
            sx = ul * math.cos(ang) * 30.0
            sy = ul * math.sin(ang) * 30.0
            speed = t * 2.0
            u2x = u2y = sx + sy
            for _ in range(5):
                m = math.sin(max(sx, sy))
                u2x += m + sx
                u2y += m + sy
                sx += 0.5 * math.cos(5.1123314 + 0.353 * u2y + speed * 0.131121)
                sy += 0.5 * math.sin(u2x - 0.113 * speed)
                k = math.cos(sx + sy) - math.sin(sx * 0.711 - sy)
                sx -= k
                sy -= k
            base = math.hypot(sx, sy) * 0.035
            out.append(max(0, min(255, int(base / GAME_BG_RANGE * 255.0 + 0.5))))
    return bytes(out)

def to_indexed(im):
    """Returns (indices bytes, palette bytes RGBA*256). Index 0 is always transparent."""
    im = im.convert("RGBA")
    w, h = im.size
    raw = im.tobytes()
    px = [tuple(raw[i:i + 4]) for i in range(0, len(raw), 4)]
    colors = {}
    for p in set(px):
        if p[3] != 0:
            colors[p] = None
    if len(colors) <= 255:
        pal = [(0, 0, 0, 0)] + sorted(colors)
        lut = {c: i for i, c in enumerate(pal)}
        idx = bytes(0 if p[3] == 0 else lut[p] for p in px)
    else:
        q = im.quantize(colors=255, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
        qp = q.getpalette("RGBA")
        pal = [(0, 0, 0, 0)] + [tuple(qp[i * 4:i * 4 + 4]) for i in range(255)]
        qi = list(q.tobytes())
        idx = bytes(0 if p[3] == 0 else qi[i] + 1 for i, p in enumerate(px))
    pal += [(0, 0, 0, 0)] * (256 - len(pal))
    return idx, b"".join(bytes(c) for c in pal[:256])

def main():
    if len(sys.argv) < 2:
        print("usage: make_pak.py Balatro.exe [Balatro.pak]")
        return 1
    exe = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else "Balatro.pak"
    z = zipfile.ZipFile(exe)
    entries = []  # (name, kind, w, h, data)

    for n in TEXTURES:
        name = f"resources/textures/1x/{n}.png"
        im = Image.open(io.BytesIO(z.read(name)))
        idx, pal = to_indexed(im)
        entries.append((name, 2, im.width, im.height, idx + pal))
        print(f"{name}: {im.width}x{im.height}")
    st = Image.open(io.BytesIO(z.read("resources/textures/1x/stickers.png"))).convert("RGBA")
    strip = Image.new("RGBA", (71 * 3, 95), (0, 0, 0, 0))
    for i, (cx, cy) in enumerate([(0, 0), (0, 2), (1, 2)]):  # eternal, perishable, rental
        strip.paste(st.crop((cx * 71, cy * 95, cx * 71 + 71, cy * 95 + 95)), (i * 71, 0))
    idx, pal = to_indexed(strip)
    entries.append(("stickers.png", 2, strip.width, strip.height, idx + pal))
    stakes = Image.new("RGBA", (71 * 8, 95), (0, 0, 0, 0))
    for i, (cx, cy) in enumerate([(1, 0), (2, 0), (3, 0), (0, 1), (4, 0), (1, 1), (2, 1), (3, 1)]):  # white..gold, as shared_stickers in game.lua
        stakes.paste(st.crop((cx * 71, cy * 95, cx * 71 + 71, cy * 95 + 95)), (i * 71, 0))
    idx, pal = to_indexed(stakes)
    entries.append(("stake_stickers.png", 2, stakes.width, stakes.height, idx + pal))
    here = os.path.dirname(os.path.abspath(__file__))
    im = gen_editions.generate()
    idx, pal = to_indexed(im)
    entries.append(("editions.png", 2, im.width, im.height, idx + pal))
    atlas, widths = build_font(z.read("resources/fonts/m6x11plus.ttf"))
    idx, pal = to_indexed(atlas)
    entries.append(("font_m6x11", 2, atlas.width, atlas.height, idx + pal))
    entries.append(("font_m6x11_widths", 0, 0, 0, widths))
    for i in range(GAME_BG_FRAMES):
        entries.append((f"game_bg{i}", 2, BG_W, BG_H, paint_frame(40.0 + i * 0.4) + bytes(1024)))
        print(f"game_bg{i}")
    for i in range(BG_FRAMES):
        entries.append((f"menu_bg{i}", 1, BG_W, BG_H, swirl_frame(14.0 + i * 0.35)))
        print(f"menu_bg{i}")
    for n, secs in SOUNDS:
        pcm = decode_pcm(z.read(f"resources/sounds/{n}.ogg"), secs)
        entries.append((f"snd/{n}.pcm", 0, 0, 0, pcm))
        print(f"snd/{n}.pcm: {len(pcm) // 1024} KB")
    pcm = decode_pcm(z.read(f"resources/sounds/{MUSIC}.ogg"))
    entries.append((f"mus/{MUSIC}.pcm", 0, 0, 0, pcm))
    print(f"mus/{MUSIC}.pcm: {len(pcm) / 1048576:.1f} MB")

    lang = build_lang(z, here)
    if lang:
        entries.append(("lang_es", 0, 0, 0, encode_lang(lang)))
        print("lang_es")

    start = 16 + 80 * len(entries)
    start = (start + 63) & ~63
    body = bytearray()
    index = bytearray()
    for name, kind, w, h, data in entries:
        off = start + len(body)
        index += struct.pack("<56sIIIIII", name.encode(), off, len(data), kind, w, h, 0)
        body += data
        body += b"\0" * (-len(body) % 64)
    with open(out, "wb") as f:
        f.write(struct.pack("<4sIII", b"BPAK", 1, len(entries), 0))
        f.write(index)
        f.write(b"\0" * (start - f.tell()))
        f.write(body)
    print(f"{out}: {os.path.getsize(out) / 1048576:.1f} MB")
    return 0

if __name__ == "__main__":
    sys.exit(main())
