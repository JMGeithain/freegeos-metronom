#!/usr/bin/env python3
"""Programmsymbol des Metronoms: hellgraue Kachel, braunes Holz-Metronom
(Pyramide) mit schwarzem Fenster, weisser Skala und silbernem Pendel.
Gezeichnet Punkt fuer Punkt in den 16 GEOS-Farben.

Erzeugt Metronom/micon.goh (gross 64x40, normal 48x30, klein 32x20,
Werkzeug 15x15 - alle 4 Bit mit Maske), icon/metronom-64x40.pcx zum
Nachbearbeiten im Icon-Editor und icon/vorschau.png.
Aufruf:  python3 make_icon.py"""
import os
from PIL import Image

here = os.path.dirname(os.path.abspath(__file__))
GEOS = [(0,0,0),(0,0,170),(0,170,0),(0,170,170),(170,0,0),(170,0,170),(170,85,0),
        (170,170,170),(85,85,85),(85,85,255),(85,255,85),(85,255,255),(255,85,85),
        (255,85,255),(255,255,85),(255,255,255)]
T = -1
BLACK, BROWN, LGRAY, DGRAY, YELLOW, WHITE = 0, 6, 7, 8, 14, 15


def rrect(img, x0, y0, w, h, r, c):
    for y in range(h):
        for x in range(w):
            dx = max(r - x - 1, x - (w - r), 0)
            dy = max(r - y - 1, y - (h - r), 0)
            if dx * dx + dy * dy <= r * r - r // 2:
                img[y0 + y][x0 + x] = c


def trap(img, cx, y0, y1, w0, w1, c):
    """Trapez: Mitte cx, oben y0 Halbbreite w0, unten y1 Halbbreite w1"""
    for y in range(y0, y1 + 1):
        f = (y - y0) / max(1, y1 - y0)
        hw = w0 + (w1 - w0) * f
        for x in range(round(cx - hw), round(cx + hw) + 1):
            if 0 <= x < len(img[0]):
                img[y][x] = c


def line(img, x0, y0, x1, y1, c):
    n = max(abs(x1 - x0), abs(y1 - y0), 1)
    for i in range(n + 1):
        img[round(y0 + (y1 - y0) * i / n)][round(x0 + (x1 - x0) * i / n)] = c


def icon(W, H, tile, k, tool=False):
    """k = Groessenfaktor (Hoehe des Metronoms in Punkten)"""
    img = [[T] * W for _ in range(H)]
    if not tool:
        tx, ty = (W - tile) // 2, (H - tile) // 2
        rrect(img, tx, ty, tile, tile, max(2, tile // 5), LGRAY)
    cx = W // 2
    top = (H - k) // 2
    bot = top + k - 1
    base_h = max(2, k // 7)
    # Gehaeuse mit Spitze
    roof = max(1, round(k * 0.10))
    trap(img, cx, top, top + roof, 0, k * 0.13, BROWN)
    trap(img, cx, top + roof, bot - base_h, k * 0.13, k * 0.30, BROWN)
    # Sockel
    trap(img, cx, bot - base_h + 1, bot, k * 0.36, k * 0.40, BROWN)
    if k >= 12:
        line(img, round(cx - k * 0.36), bot - base_h + 1, round(cx + k * 0.36), bot - base_h + 1, BLACK)
    # Fenster
    wy0 = top + max(3, k * 0.26)
    wy1 = bot - base_h - 1
    trap(img, cx, round(wy0), wy1, max(1, k * 0.08), k * 0.20, BLACK)
    # Skala
    if k >= 14:
        for y in range(round(wy0) + 1, wy1):
            img[y][cx] = WHITE
            if k >= 24:
                img[y][cx - 1] = WHITE
    # Pendel schraeg mit Gewicht
    px, py = cx, wy1
    tx_, ty_ = cx + round(k * 0.09), top + max(2, round(k * 0.24))
    rod = WHITE if k < 24 else LGRAY
    line(img, px, py, tx_, ty_, rod)
    if k >= 24:
        line(img, px + 1, py, tx_ + 1, ty_, rod)
    if k >= 14:
        wy = round(top + k * 0.45)
        f = (py - wy) / (py - ty_)
        wx = round(px + (tx_ - px) * f)
        ww = max(1, k // 17)
        for y in range(wy - ww, wy + ww + 1):
            for x in range(wx - ww - 1, wx + ww + 2):
                img[y][x] = WHITE if k < 24 else LGRAY
        if k >= 24:
            for y in range(wy - ww - 1, wy + ww + 2):
                img[y][wx - ww - 2] = DGRAY
                img[y][wx + ww + 2] = DGRAY
            for x in range(wx - ww - 2, wx + ww + 3):
                img[wy - ww - 1][x] = DGRAY
                img[wy + ww + 1][x] = DGRAY
    return img


SIZES = [
    ('MLargeIconMoniker', 'large', 'icon', 64, 40, 40, 34),
    ('MSmallIconMoniker', 'standard', 'icon', 48, 30, 30, 26),
    ('MTinyIconMoniker', 'tiny', 'icon', 32, 20, 20, 17),
    ('MMiniIconMoniker', 'tiny', 'tool', 15, 15, 15, 15),
]


def bitmap(img):
    W = len(img[0])
    out = []
    for row in img:
        for x in range(0, W, 8):
            b = 0
            for k in range(8):
                if x + k < W and row[x + k] != T:
                    b |= 0x80 >> k
            out.append(b)
        for x in range(0, W, 2):
            a = max(row[x], 0)
            b = max(row[x + 1], 0) if x + 1 < W else 0
            out.append((a << 4) | b)
    return out


def fmt(d):
    return ',\n'.join('\t\t' + ', '.join('0x%02x' % v for v in d[i:i + 16])
                      for i in range(0, len(d), 16))


def to_image(img, bg):
    W, H = len(img[0]), len(img)
    im = Image.new('RGB', (W, H), bg)
    for y in range(H):
        for x in range(W):
            if img[y][x] != T:
                im.putpixel((x, y), GEOS[img[y][x]])
    return im


parts = ['/* Erzeugt von tools/make_icon.py - Metronom-Symbol (Holz-Pyramide) */\n\n']
imgs = []
for name, size, style, W, H, tile, k in SIZES:
    img = icon(W, H, tile, k, tool=(style == 'tool'))
    imgs.append(img)
    d = bitmap(img)
    parts.append('@visMoniker %s = {\n    size = %s;\n    style = %s;\n    aspectRatio = normal;\n'
                 '    color = color4;\n    cachedSize = %d, %d;\n    gstring {\n'
                 '\tGSDrawBitmapAtCP(%d),\n\tBitmap(%d, %d, BMC_UNCOMPACTED, (BMF_4BIT | BMT_MASK)),\n'
                 '%s,\n\tGSEndString()\n    }\n}\n\n' % (name, size, style, W, H, len(d) + 6, W, H, fmt(d)))
with open(os.path.join(here, '..', 'Metronom', 'micon.goh'), 'w') as f:
    f.write(''.join(parts))

pal = Image.new('P', (64, 40))
flat = []
for c in GEOS:
    flat += list(c)
pal.putpalette(flat + [0] * (768 - len(flat)))
pal.putdata([15 if v == T else v for row in imgs[0] for v in row])
pal.save(os.path.join(here, '..', 'icon', 'metronom-64x40.pcx'))

row = []
for bg in ((255, 255, 255), (170, 170, 170)):
    ims = [to_image(i, bg).resize((len(i[0]) * 4, len(i) * 4), Image.NEAREST) for i in imgs]
    w = sum(i.width for i in ims) + 20 * len(ims)
    canvas = Image.new('RGB', (w, 170), bg)
    x = 10
    for i in ims:
        canvas.paste(i, (x, 5))
        x += i.width + 20
    row.append(canvas)
prev = Image.new('RGB', (row[0].width, 340))
prev.paste(row[0], (0, 0))
prev.paste(row[1], (0, 170))
prev.save(os.path.join(here, '..', 'icon', 'vorschau.png'))
print('micon.goh, metronom-64x40.pcx und vorschau.png geschrieben')
