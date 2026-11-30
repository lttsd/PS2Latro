import numpy as np
from PIL import Image

W, H = 71, 95


def _grid():
    y, x = np.mgrid[0:H, 0:W].astype(np.float64)
    return x / W, y / H


def _ramp(t, stops):
    pos = np.array([p for p, _ in stops])
    cols = np.array([c for _, c in stops], dtype=np.float64)
    t = np.clip(t, pos[0], pos[-1])
    return np.stack([np.interp(t, pos, cols[:, i]) for i in range(3)], axis=-1)


def _hash(i, j, salt=0):
    n = (i * 73856093) ^ (j * 19349663) ^ (salt * 83492791)
    n = (n ^ (n >> 13)) * 1274126177 & 0xFFFFFFFF
    return ((n ^ (n >> 16)) & 0xFFFF) / 65535.0


def polychrome():
    u, v = _grid()
    f = (np.sin(3.3 * u + 1.9 * np.sin(2.4 * v + 0.9) + 0.4)
         + 0.8 * np.sin(2.9 * v - 1.5 * np.sin(2.0 * u + 1.4))
         + 0.35 * np.sin(6.0 * (u - v) + 2.0))
    t = (0.5 + 0.5 * f / 2.15) * 1.55
    t = (t % 1.0)
    return _ramp(t, [
        (0.00, (215, 70, 60)), (0.10, (225, 120, 65)), (0.22, (225, 200, 70)),
        (0.36, (90, 205, 70)), (0.50, (55, 195, 215)), (0.62, (55, 70, 230)),
        (0.78, (215, 45, 200)), (0.92, (225, 60, 110)), (1.00, (215, 70, 60)),
    ])


def holographic():
    u, v = _grid()
    px, py = u * W, v * H
    cw, ch = 14.0, 24.0
    gx, gy = px / cw, py / ch
    ix, iy = np.floor(gx).astype(int), np.floor(gy).astype(int)
    fx, fy = gx - ix, gy - iy
    tri = (fx + fy > 1.0).astype(int) + 2 * ((ix + iy) % 2)
    h1 = np.vectorize(_hash)(ix, iy, tri)
    h2 = np.vectorize(_hash)(ix, iy, tri + 7)
    tints = np.array([(255, 215, 238), (222, 214, 255), (205, 236, 255), (255, 235, 220), (236, 255, 232)], dtype=np.float64)
    col = tints[(h1 * len(tints)).astype(int) % len(tints)]
    light = 0.55 + 0.45 * h2[..., None]
    edge = np.minimum(np.minimum(fx, 1 - fx), np.minimum(fy, 1 - fy))
    line = np.clip(1.0 - edge * 9.0, 0, 1)[..., None]
    img = 255 * (1 - 0.62 * light) + col * 0.62 * light
    img = img * (1 - 0.35 * line) + 255 * 0.35 * line
    return img


def foil():
    u, v = _grid()
    px, py = u * W, v * H
    dx, dy = px - 0.5 * W, py - 0.45 * H
    r = np.hypot(dx, dy)
    a = np.arctan2(dy, dx)
    period = 2.4 + r * 0.05
    rings = np.clip((np.cos(r * 2.0 * np.pi / period) - 0.72) * 3.5, 0, 1) * np.clip(r / 4.0, 0, 1)
    spokes = np.zeros_like(r)
    for k in (0.38, 1.28, 1.86, 2.62, 3.45, 5.0):
        da = np.angle(np.exp(1j * (a - k)))
        width = 0.028 + 0.0022 * r
        spokes = np.maximum(spokes, np.exp(-(da / width) ** 2) * np.clip((r - 6.0) / 22.0, 0, 1))
    glow = np.clip(np.maximum(rings * 0.55, spokes * 0.85), 0, 1)
    base = np.array([157, 157, 255], dtype=np.float64)
    return base + (255 - base) * glow[..., None]


def generate():
    atlas = np.full((256, 512, 4), 255, dtype=np.uint8)
    for x, tile in ((1, polychrome()), (72, holographic()), (143, foil())):
        t = np.clip(tile, 0, 255).astype(np.uint8)
        atlas[1:1 + H, x:x + W, :3] = t
        atlas[0, x:x + W, :3] = t[0]
        atlas[1 + H, x:x + W, :3] = t[-1]
        atlas[1:1 + H, x - 1, :3] = t[:, 0]
        atlas[1:1 + H, x + W, :3] = t[:, -1]
    return Image.fromarray(atlas, "RGBA")


if __name__ == "__main__":
    generate().save("editions_generated.png")
