#!/usr/bin/env python3
"""Generate the BuildSim pixel-art texture set (white-on-transparent; the
materials modulate with MIC tints). Output: Content/Art/PixelSrc/*.png
Imported into UE by Content/Python/make_pixel_material.py (headless).

Design rules: chunky filled silhouettes, 2-3px strokes, centered, no AA
(UE imports with Filter=Nearest).
"""
import os
from PIL import Image, ImageDraw

OUT = os.path.join(os.path.dirname(__file__), '..', 'Content', 'Art', 'PixelSrc')
WHITE = (255, 255, 255, 255)
CLEAR = (0, 0, 0, 0)


def canvas(sz):
    return Image.new('RGBA', (sz, sz), CLEAR)


def save(img, name):
    os.makedirs(OUT, exist_ok=True)
    img.save(os.path.join(OUT, name + '.png'), optimize=True)
    print('gen', name)


def thick_line(d, p0, p1, w):
    d.line([p0, p1], fill=WHITE, width=w)


def tri(d, cx, cy, r, angle_deg):
    import math
    pts = []
    for k in range(3):
        a = math.radians(angle_deg + k * 120)
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    d.polygon(pts, fill=WHITE)


# --- building icons (32x32) ---

def miner():
    img, d = canvas(32), None
    d = ImageDraw.Draw(img)
    # handle
    thick_line(d, (9, 26), (20, 11), 3)
    # pick head (two prongs)
    d.polygon([(12, 9), (26, 3), (28, 7), (15, 13)], fill=WHITE)
    d.polygon([(12, 9), (8, 18), (11, 21), (15, 13)], fill=WHITE)
    save(img, 'icon_miner')


def factory():
    img, d = canvas(32), None
    d = ImageDraw.Draw(img)
    # sawtooth roof + body
    d.polygon([(4, 28), (4, 12), (9, 17), (14, 12), (19, 17), (24, 12),
               (24, 28)], fill=WHITE)
    d.rectangle([24, 12, 28, 28], fill=WHITE)  # annex block
    d.rectangle([6, 4, 10, 12], fill=WHITE)    # chimney
    d.rectangle([14, 21, 19, 28], fill=CLEAR)  # door cutout
    save(img, 'icon_factory')


def splitter():
    img, d = canvas(32), None
    d = ImageDraw.Draw(img)
    thick_line(d, (3, 16), (15, 16), 3)
    thick_line(d, (14, 16), (25, 7), 3)
    thick_line(d, (14, 16), (25, 25), 3)
    tri(d, 27, 6, 4, 45)    # arrow head up-right
    tri(d, 27, 26, 4, 135)  # arrow head down-right
    save(img, 'icon_splitter')


def sink():
    img, d = canvas(32), None
    d = ImageDraw.Draw(img)
    # bin
    thick_line(d, (7, 10), (7, 22), 3)
    thick_line(d, (25, 10), (25, 22), 3)
    thick_line(d, (7, 22), (25, 22), 3)
    # down arrow
    thick_line(d, (16, 3), (16, 15), 3)
    d.polygon([(11, 13), (21, 13), (16, 20)], fill=WHITE)
    save(img, 'icon_sink')


def belt():
    img, d = canvas(32), None
    d = ImageDraw.Draw(img)
    # two stacked chevrons
    for oy in (4, 14):
        thick_line(d, (8, 6 + oy), (18, 12 + oy), 3)
        thick_line(d, (18, 12 + oy), (8, 18 + oy), 3)
    save(img, 'icon_belt')


# --- belt body scrolling arrow tile (16x16, panned by the material) ---

def belt_arrow():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    # Filled triangle pointing DOWN the +V axis (apex at high V = downstream,
    # verified by screenshot + PCA: V runs same as local +X). A solid triangle
    # reads as an arrow at any size — the previous open chevron's two 45deg
    # strokes merged across tiles into diagonal slashes that observers kept
    # reading as "perpendicular to the belt". Centered on the tile (bisector
    # == belt center line by construction; tileU == belt width).
    d.polygon([(8, 13), (3, 4), (13, 4)], fill=WHITE)
    save(img, 'tex_belt_arrow')


# --- item icons (16x16) ---

def ore():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.polygon([(3, 12), (6, 5), (10, 8), (13, 12)], fill=WHITE)
    d.rectangle([7, 10, 10, 12], fill=WHITE)
    save(img, 'icon_ore')


def ingot():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.polygon([(3, 10), (13, 10), (11, 5), (5, 5)], fill=WHITE)
    save(img, 'icon_ingot')


def gear():
    import math
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    for k in range(8):
        a = math.radians(k * 45)
        cx, cy = 8 + 5.2 * math.cos(a), 8 + 5.2 * math.sin(a)
        d.rectangle([cx - 1.4, cy - 1.4, cx + 1.4, cy + 1.4], fill=WHITE)
    d.ellipse([4, 4, 12, 12], fill=WHITE)
    d.ellipse([6.5, 6.5, 9.5, 9.5], fill=CLEAR)
    save(img, 'icon_gear')


def plate():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.rectangle([3, 6, 13, 9], fill=WHITE)
    d.rectangle([4, 11, 12, 12], fill=WHITE)
    save(img, 'icon_plate')


def screw():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.ellipse([5, 2, 11, 7], fill=WHITE)      # head
    d.rectangle([7, 6, 9, 13], fill=WHITE)    # shaft
    thick_line(d, (6, 9), (10, 9), 1)         # thread marks
    thick_line(d, (6, 11), (10, 11), 1)
    save(img, 'icon_screw')


def wire():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    for x in (2, 5, 8):
        d.ellipse([x, 5, x + 5, 11], outline=WHITE, width=1)
    thick_line(d, (4, 11), (12, 13), 1)
    save(img, 'icon_wire')


def circuit():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.rectangle([3, 3, 12, 12], outline=WHITE, width=1)
    d.point([(6, 6), (10, 6), (6, 10), (10, 10)], fill=WHITE)
    thick_line(d, (6, 6), (6, 3), 1)
    thick_line(d, (10, 10), (10, 12), 1)
    thick_line(d, (6, 10), (3, 10), 1)
    save(img, 'icon_circuit')


def controller():
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    d.rectangle([5, 5, 11, 11], fill=WHITE)
    for i in (5, 8, 11):
        d.rectangle([i - 0.5, 2, i + 0.5, 4], fill=WHITE)   # top pins
        d.rectangle([i - 0.5, 12, i + 0.5, 14], fill=WHITE)  # bottom pins
        d.rectangle([2, i - 0.5, 4, i + 0.5], fill=WHITE)   # left pins
        d.rectangle([12, i - 0.5, 14, i + 0.5], fill=WHITE)  # right pins
    d.rectangle([7, 7, 9, 9], fill=CLEAR)
    save(img, 'icon_controller')




def ore_patch():
    """Speckle cluster for ground ore veins (16px tile, white on clear).
    A handful of small lumps scattered so a whole cell reads as 'ore field',
    not one giant glyph (the single-lump icon_ore read as a triangle at
    full-cell scale)."""
    img, d = canvas(16), None
    d = ImageDraw.Draw(img)
    lumps = [(3, 4), (9, 2), (6, 7), (12, 8), (4, 12), (10, 13)]
    for cx, cy in lumps:
        d.polygon([(cx - 2, cy + 1), (cx, cy - 1), (cx + 2, cy + 1)], fill=WHITE)
        d.rectangle([cx - 1, cy + 1, cx + 1, cy + 2], fill=WHITE)
    save(img, 'icon_orepatch')


if __name__ == '__main__':
    miner(); factory(); splitter(); sink(); belt()
    belt_arrow()
    ore(); ingot(); gear(); plate(); screw(); wire(); circuit(); controller(); ore_patch()
    print('done ->', os.path.abspath(OUT))
