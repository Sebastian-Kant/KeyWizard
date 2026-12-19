#!/usr/bin/env python3
"""
Generates the icon images for the home screen icon bar (ui_Screen1).

Every icon is drawn with Pillow at 8x resolution, downscaled (antialiased) and
written as an LVGL 8 image source file (LV_IMG_CF_TRUE_COLOR_ALPHA, RGB565,
LV_COLOR_16_SWAP = 0), the same format SquareLine Studio uses.

Usage:  python3 tools/gen_home_icons.py            (writes into ../src)
        python3 tools/gen_home_icons.py --preview  (also writes icons_preview.png)
"""
import math
import os
import sys

from PIL import Image, ImageDraw

SIZE = 46                 # final icon size in px (set per icon in ICONS)
GRID = 36                 # icons are designed on a 36x36 grid and scaled to SIZE
SS = 8                    # supersampling factor
RED = (255, 16, 16)       # 0xFF1010, the KeyWizard red
OUT_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "src")


def s(v):
    """icon coordinates (0..36) -> canvas coordinates"""
    return int(round(v * SS * SIZE / GRID))


def new():
    im = Image.new("L", (SIZE * SS, SIZE * SS), 0)
    return im, ImageDraw.Draw(im)


def line(d, pts, w):
    pts = [(s(x), s(y)) for x, y in pts]
    d.line(pts, fill=255, width=s(w), joint="curve")
    r = s(w) / 2
    for x, y in (pts[0], pts[-1]):
        d.ellipse((x - r, y - r, x + r, y + r), fill=255)


def rrect(d, box, r, fill=True, w=0):
    box = tuple(s(v) for v in box)
    if fill:
        d.rounded_rectangle(box, radius=s(r), fill=255)
    else:
        d.rounded_rectangle(box, radius=s(r), outline=255, width=s(w))


def ellipse(d, box, fill=True, w=0):
    box = tuple(s(v) for v in box)
    if fill:
        d.ellipse(box, fill=255)
    else:
        d.ellipse(box, outline=255, width=s(w))


def erase_ellipse(d, box):
    d.ellipse(tuple(s(v) for v in box), fill=0)


# --------------------------------------------------------------------------- icons

def icon_power():
    im, d = new()
    d.arc((s(6), s(7), s(30), s(31)), start=-55, end=235, fill=255, width=s(3.6))
    # round ends of the arc
    for ang in (-55, 235):
        a = math.radians(ang)
        cx, cy, rr = 18, 19, 12 - 1.8
        x, y = cx + rr * math.cos(a), cy + rr * math.sin(a)
        ellipse(d, (x - 1.8, y - 1.8, x + 1.8, y + 1.8))
    line(d, [(18, 3.5), (18, 17)], 3.6)
    return im


def icon_key():
    im, d = new()
    ellipse(d, (2, 10, 18, 26))
    erase_ellipse(d, (6.5, 14.5, 13.5, 21.5))
    d.rectangle((s(15), s(15.5), s(34), s(20.5)), fill=255)
    d.rectangle((s(24), s(20), s(27.5), s(25.5)), fill=255)
    d.rectangle((s(30), s(20), s(33.5), s(27)), fill=255)
    return im


def icon_login():
    """small upper body (head + shoulders)"""
    im, d = new()
    ellipse(d, (11, 2.5, 25, 16.5))
    d.pieslice((s(3.5), s(19), s(32.5), s(48)), start=180, end=360, fill=255)
    d.rectangle((s(3.5), s(33.5), s(32.5), s(36)), fill=0)
    # thin gap between head and shoulders
    d.ellipse((s(9.5), s(1), s(26.5), s(18)), outline=0, width=s(1.6))
    ellipse(d, (11, 2.5, 25, 16.5))
    return im


def icon_install():
    """arrow down into a tray"""
    im, d = new()
    line(d, [(18, 3), (18, 21)], 3.6)
    line(d, [(10, 14), (18, 22), (26, 14)], 3.6)
    line(d, [(4, 22), (4, 31), (32, 31), (32, 22)], 3.6)
    return im


def icon_keyboard():
    im, d = new()
    rrect(d, (1.5, 8, 34.5, 29), 3, fill=False, w=2.6)
    for row, y in enumerate((12.5, 17.0)):
        for i in range(6):
            x = 5.5 + i * 4.4
            d.rectangle((s(x), s(y), s(x + 2.6), s(y + 2.6)), fill=255)
    d.rectangle((s(10), s(22.5), s(26), s(25)), fill=255)
    return im


def icon_mouse():
    im, d = new()
    rrect(d, (8, 2, 28, 34), 10, fill=False, w=2.6)
    line(d, [(9, 14), (27, 14)], 2.2)
    line(d, [(18, 3), (18, 14)], 2.2)
    rrect(d, (16, 6, 20, 11.5), 2)
    return im


def icon_shortcuts():
    """two squares with a '+' and a bent arrow, like the old shortcuts image"""
    im, d = new()
    rrect(d, (2, 2, 16, 16), 3.5)
    rrect(d, (19, 19, 34, 34), 3.5)
    line(d, [(26.5, 4), (26.5, 13)], 2.4)
    line(d, [(22, 8.5), (31, 8.5)], 2.4)
    line(d, [(5, 20), (5, 28), (14, 28)], 2.2)
    line(d, [(11, 24.5), (14.5, 28), (11, 31.5)], 2.2)
    return im


def icon_scripts():
    """terminal prompt  >_"""
    im, d = new()
    line(d, [(4, 7), (15, 17), (4, 27)], 3.8)
    line(d, [(18, 29), (32, 29)], 3.8)
    return im


def star_points(cx, cy, ro, ri, n=5, rot=-90):
    pts = []
    for i in range(2 * n):
        r = ro if i % 2 == 0 else ri
        a = math.radians(rot + i * 180 / n)
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    return pts


def icon_favourites():
    im, d = new()
    outer = [(s(x), s(y)) for x, y in star_points(18, 19, 17.5, 7.2)]
    inner = [(s(x), s(y)) for x, y in star_points(18, 19, 11.6, 3.9)]
    d.polygon(outer, fill=255)
    d.polygon(inner, fill=0)
    return im


def icon_player():
    """music note"""
    im, d = new()
    # note heads (tilted ellipses)
    for cx, cy in ((9, 28), (27, 25)):
        head = Image.new("L", (s(12), s(12)), 0)
        hd = ImageDraw.Draw(head)
        hd.ellipse((0, s(2.5), s(12), s(9.5)), fill=255)
        head = head.rotate(25, resample=Image.BICUBIC)
        im.paste(255, (s(cx - 6), s(cy - 6)), head)
    d.rectangle((s(13), s(6), s(15.6), s(27.5)), fill=255)
    d.rectangle((s(31), s(3), s(33.6), s(24.5)), fill=255)
    d.polygon([(s(13), s(6)), (s(33.6), s(3)), (s(33.6), s(8.5)), (s(13), s(11.5))], fill=255)
    return im


def icon_ota():
    """wifi waves with an up arrow (update over the air)"""
    im, d = new()
    cx, cy = 14, 30
    for r in (6.5, 13, 19.5):
        d.arc((s(cx - r), s(cy - r), s(cx + r), s(cy + r)), start=225, end=315, fill=255, width=s(3))
    ellipse(d, (cx - 2.4, cy - 2.4, cx + 2.4, cy + 2.4))
    line(d, [(30, 33), (30, 18)], 2.8)
    line(d, [(25.5, 22.5), (30, 18), (34.5, 22.5)], 2.8)
    return im


def lock_body(d):
    rrect(d, (5, 18, 31, 35), 3.5)
    erase_ellipse(d, (15.2, 21.7, 20.8, 27.3))
    d.rectangle((s(16.7), s(24.5), s(19.3), s(31)), fill=0)


def icon_lock_closed():
    im, d = new()
    lock_body(d)
    d.arc((s(9.5), s(5), s(26.5), s(22)), start=180, end=360, fill=255, width=s(3.6))
    d.rectangle((s(9.5), s(13.5), s(13.1), s(19)), fill=255)
    d.rectangle((s(22.9), s(13.5), s(26.5), s(19)), fill=255)
    return im


def icon_lock_open():
    """shackle lifted, left leg out of the body"""
    im, d = new()
    lock_body(d)
    d.arc((s(9.5), s(0.5), s(26.5), s(17.5)), start=180, end=360, fill=255, width=s(3.6))
    d.rectangle((s(9.5), s(9), s(13.1), s(12.5)), fill=255)
    d.rectangle((s(22.9), s(9), s(26.5), s(19)), fill=255)
    return im


def _check_rows(filled):
    im, d = new()
    for y0 in (3, 19):
        if filled:
            rrect(d, (2, y0, 16, y0 + 14), 2.5)
            pts = [(s(5), s(y0 + 7.5)), (s(8), s(y0 + 10.5)), (s(13), s(y0 + 4))]
            d.line(pts, fill=0, width=s(2.6), joint="curve")
        else:
            rrect(d, (2, y0, 16, y0 + 14), 2.5, fill=False, w=2.6)
        line(d, [(21, y0 + 7), (33, y0 + 7)], 3.2)
    return im


def icon_check_all():
    """two ticked boxes with list lines = activate all"""
    return _check_rows(True)


def icon_uncheck_all():
    """two empty boxes with list lines = deactivate all"""
    return _check_rows(False)


# (file name, drawing function, size in px)
ICONS = [
    # home screen icon bar
    ("poweroff_s", icon_power, 46),
    ("passkeys_s", icon_key, 46),
    ("login_s", icon_login, 46),
    ("install_s", icon_install, 46),
    ("keyboard_s", icon_keyboard, 46),
    ("mouse_s", icon_mouse, 46),
    ("shortcuts_s", icon_shortcuts, 46),
    ("scripts_s", icon_scripts, 46),
    ("favourites_s", icon_favourites, 46),
    ("player_s", icon_player, 46),
    ("ota_s", icon_ota, 46),
    # small status icons on the passkeys / login data screens
    ("passkeys_xs", icon_key, 30),
    ("login_xs", icon_login, 30),
    ("lock_closed_xs", icon_lock_closed, 30),
    ("lock_open_xs", icon_lock_open, 30),
    # install screen (winget)
    ("check_all_m", icon_check_all, 36),
    ("uncheck_all_m", icon_uncheck_all, 36),
    ("install_m", icon_install, 36),
]

# --------------------------------------------------------------------------- output


def rgb565(rgb):
    r, g, b = rgb
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)


def write_c(name, alpha):
    var = f"ui_img_{name}_png"
    col = rgb565(RED)
    lo, hi = col & 0xFF, col >> 8
    px = alpha.load()
    rows = []
    for y in range(SIZE):
        row = []
        for x in range(SIZE):
            a = px[x, y]
            if a == 0:
                row.append("0x00,0x00,0x00")
            else:
                row.append(f"0x{lo:02X},0x{hi:02X},0x{a:02X}")
        rows.append("    " + ",".join(row) + ",")
    src = f"""// Generated by tools/gen_home_icons.py - do not edit by hand
// LVGL version: 8.3.11

#include "ui.h"

#ifndef LV_ATTRIBUTE_MEM_ALIGN
    #define LV_ATTRIBUTE_MEM_ALIGN
#endif

// IMAGE DATA: {name} ({SIZE}x{SIZE})
const LV_ATTRIBUTE_MEM_ALIGN uint8_t {var}_data[] = {{
{chr(10).join(rows)}
}};
const lv_img_dsc_t {var} = {{
    .header.always_zero = 0,
    .header.w = {SIZE},
    .header.h = {SIZE},
    .data_size = sizeof({var}_data),
    .header.cf = LV_IMG_CF_TRUE_COLOR_ALPHA,
    .data = {var}_data
}};
"""
    path = os.path.join(OUT_DIR, f"{var}.c")
    with open(path, "w", newline="\n") as f:
        f.write(src)
    return path


def main():
    global SIZE
    previews = []
    for name, fn, size in ICONS:
        SIZE = size
        alpha = fn().resize((SIZE, SIZE), Image.LANCZOS)
        print("wrote", os.path.relpath(write_c(name, alpha)))
        previews.append(alpha)
    if "--preview" in sys.argv:
        pad = 8
        cell = max(a.width for a in previews)
        out = Image.new("RGB", (len(previews) * (cell + pad) + pad, cell + 2 * pad), (0, 0, 0))
        for i, a in enumerate(previews):
            out.paste(Image.new("RGB", a.size, RED), (pad + i * (cell + pad), pad), a)
        out = out.resize((out.width * 4, out.height * 4), Image.NEAREST)
        out.save("icons_preview.png")
        print("wrote icons_preview.png")


if __name__ == "__main__":
    main()
