#!/usr/bin/env python3
"""Generate the Launch XY guide diagrams.

Edit the colors, labels or grid maps below, then run this file.
SVG files are always written to guide-assets/. PNG copies are written too
when Google Chrome is available for headless rendering.
"""
from __future__ import annotations

import html
import re
import shutil
import subprocess
import textwrap
from pathlib import Path

OUT = Path(__file__).resolve().parent / "guide-assets"
OUT.mkdir(exist_ok=True)

# Palette names follow the Launchpad Mini MK3 guide colors.
INK = "#1b2430"
MUTED = "#586574"
CARD = "#f4f6f9"
BORDER = "#d6dce5"
BODY = "#151b24"
OFF = "#232a35"
OFF_LINE = "#35404e"
OFF_TEXT = "#9aa5b5"
BLUE = "#00a6ff"
MINT = "#00ff96"
DIMMINT = "#14735a"
GREEN = "#12c46b"
AMBER = "#ff5a1f"
PURPLE = "#6c46f5"
PINK = "#c12686"
LIGHTPINK = "#ff4986"
DIMAMBER = "#8a3414"
RED = "#ff3d3d"
WHITE = "#f6f8fb"
DIM = "#8a94a3"
DIMRED = "#6e2929"
YELLOW = "#ffd84a"
LIT = "#d9dee6"
FONT = "-apple-system, BlinkMacSystemFont, 'Segoe UI', Helvetica, Arial, sans-serif"


def esc(value):
    return html.escape(str(value), quote=True)


class SVG:
    def __init__(self, width, height, title, subtitle=""):
        self.width = width
        self.height = height
        self.parts = [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}" font-family="{FONT}">',
            '<defs><marker id="arrow" markerWidth="10" markerHeight="10" refX="8" refY="3" '
            'orient="auto" markerUnits="strokeWidth"><path d="M0,0 L0,6 L9,3 z" fill="#586574"/>'
            '</marker></defs>',
            f'<rect width="{width}" height="{height}" fill="#ffffff"/>',
        ]
        self.text(36, 46, title, size=26, weight=800, fill=INK)
        if subtitle:
            self.text(36, 72, subtitle, size=14, fill=MUTED)

    def add(self, raw):
        self.parts.append(raw)

    def rect(self, x, y, w, h, fill="none", rx=0, stroke=None, sw=1, dash=None, opacity=None):
        attrs = [f'x="{x}"', f'y="{y}"', f'width="{w}"', f'height="{h}"', f'fill="{fill}"']
        if rx:
            attrs.append(f'rx="{rx}"')
        if stroke:
            attrs.append(f'stroke="{stroke}"')
            attrs.append(f'stroke-width="{sw}"')
        if dash:
            attrs.append(f'stroke-dasharray="{dash}"')
        if opacity is not None:
            attrs.append(f'opacity="{opacity}"')
        self.add("<rect " + " ".join(attrs) + "/>")

    def circle(self, cx, cy, r, fill, stroke=None, sw=1, dash=None):
        attrs = [f'cx="{cx}"', f'cy="{cy}"', f'r="{r}"', f'fill="{fill}"']
        if stroke:
            attrs.append(f'stroke="{stroke}"')
            attrs.append(f'stroke-width="{sw}"')
        if dash:
            attrs.append(f'stroke-dasharray="{dash}"')
        self.add("<circle " + " ".join(attrs) + "/>")

    def text(self, x, y, value, size=14, fill=INK, anchor="start", weight=500, opacity=None):
        attrs = [f'x="{x}"', f'y="{y}"', f'font-size="{size}"', f'fill="{fill}"',
                 f'text-anchor="{anchor}"', f'font-weight="{weight}"']
        if opacity is not None:
            attrs.append(f'opacity="{opacity}"')
        self.add("<text " + " ".join(attrs) + ">" + esc(value) + "</text>")

    def lines(self, cx, cy, lines, size=12, fill=INK, anchor="middle", weight=600, leading=1.15):
        if isinstance(lines, str):
            lines = lines.split("\n")
        total = leading * size * (len(lines) - 1)
        y = cy - total / 2 + size * 0.34
        for i, line in enumerate(lines):
            self.text(cx, y + i * leading * size, line, size=size, fill=fill,
                      anchor=anchor, weight=weight)

    def arrow(self, x1, y1, x2, y2, color=MUTED, sw=1.6, dash=None):
        attrs = [f'd="M{x1},{y1} L{x2},{y2}"', f'stroke="{color}"', f'stroke-width="{sw}"',
                 'fill="none"', 'marker-end="url(#arrow)"']
        if dash:
            attrs.append(f'stroke-dasharray="{dash}"')
        self.add("<path " + " ".join(attrs) + "/>")

    def label_line(self, x1, y1, x2, y2, color=BORDER, sw=1.5):
        self.add(f'<path d="M{x1},{y1} L{x2},{y2}" stroke="{color}" stroke-width="{sw}" fill="none"/>')

    def save(self, name):
        path = OUT / name
        path.write_text("\n".join(self.parts + ["</svg>"]), encoding="utf-8")
        return path


def text_for_fill(fill):
    if fill in (WHITE, LIT, YELLOW):
        return INK
    if fill == OFF:
        return OFF_TEXT
    if fill == DIM:
        return "#101820"
    return "#ffffff"


def draw_grid(svg, x, y, cols=8, rows=8, cell=48, gap=7, fills=None, labels=None,
              shape="rect", r=9, border=None, font=13, weight=700, outline=None):
    fills = fills or {}
    labels = labels or {}
    outline = outline or {}
    for row in range(rows):
        for col in range(cols):
            px = x + col * (cell + gap)
            py = y + row * (cell + gap)
            fill = fills.get((col, row), OFF) if isinstance(fills, dict) else fills(col, row)
            label = labels.get((col, row), "") if isinstance(labels, dict) else labels(col, row)
            stroke = outline.get((col, row), border or (OFF_LINE if fill == OFF else None))
            if shape == "circle":
                svg.circle(px + cell / 2, py + cell / 2, cell / 2, fill, stroke=stroke, sw=1.5)
            else:
                svg.rect(px, py, cell, cell, fill=fill, rx=r, stroke=stroke, sw=1.5)
            if label:
                svg.lines(px + cell / 2, py + cell / 2, label, size=font,
                          fill=text_for_fill(fill), weight=weight)


def button(svg, x, y, w, h, label, fill=OFF, text_fill=None, size=12,
           stroke=OFF_LINE, rx=None, weight=700):
    rx = h / 2 if rx is None else rx
    if text_fill is None:
        text_fill = "#f4f6fa" if fill == OFF else text_for_fill(fill)
    svg.rect(x, y, w, h, fill=fill, rx=rx, stroke=stroke, sw=1.5)
    if label:
        svg.lines(x + w / 2, y + h / 2, label, size=size, fill=text_fill, weight=weight)


def panel(svg, x, y, w, h, title=None):
    svg.rect(x, y, w, h, fill=CARD, rx=18, stroke=BORDER, sw=1.5)
    if title:
        svg.text(x + 22, y + 34, title, size=17, weight=800, fill=INK)


def chip(svg, x, y, fill, label, text_fill=None, size=12, width=None):
    width = width or (len(label) * size * 0.54 + 28)
    svg.rect(x, y, width, 24, fill=fill, rx=12, stroke=OFF_LINE if fill == OFF else None)
    svg.text(x + width / 2, y + 16.5, label, size=size, fill=text_fill or text_for_fill(fill),
             anchor="middle", weight=700)
    return width


def bullets(svg, x, y, items, size=13.5, fill=INK, weight=500, bullet_color=BLUE,
            width=None, line_gap=1.32, item_gap=8, gap=None):
    if gap is not None:
        item_gap = max(3, gap - size * line_gap)
    cy = y
    for item in items:
        wrapped = []
        for raw in item.split("\n"):
            if width:
                chars = max(12, int(width / (size * 0.52)))
                wrapped.extend(textwrap.wrap(raw, width=chars) or [""])
            else:
                wrapped.append(raw)
        svg.circle(x + 4, cy - 4, 3, bullet_color)
        for line in wrapped:
            svg.text(x + 16, cy, line, size=size, fill=fill, weight=weight)
            cy += size * line_gap
        cy += item_gap
    return cy


def controller_shell(svg, x, y, grid_x, grid_y, cell=48, gap=8):
    """Draw top buttons, 8x8 grid and right button column inside one body."""
    svg.rect(x, y, 900, 590, fill=BODY, rx=28, stroke="#090c11", sw=2)
    # top row buttons
    top_labels = ["Up\narrow", "Down\narrow", "Left\narrow", "Right\narrow",
                  "Session", "Scene /\nDrums", "Keys", "User"]
    bx = x + 48
    top_y = y + 30
    for label in top_labels:
        button(svg, bx, top_y, 94, 44, label, fill=OFF, text_fill="#f4f6fa", size=11)
        bx += 105
    # grid
    draw_grid(svg, grid_x, grid_y, cell=cell, gap=gap)
    # right column buttons
    rx = grid_x + 8 * (cell + gap) + 28
    for i in range(8):
        button(svg, rx, grid_y + i * 53, 94, 42, f"R{i + 1}", fill=OFF, text_fill="#f4f6fa", size=12)
    return rx


# ---------------------------------------------------------------- diagrams

def diagram_overview():
    svg = SVG(1320, 780, "Launch XY controller map",
              "Launchpad Mini MK3 connected to the OP-XY USB-C port. No computer is needed.")
    gx, gy = 130, 225
    rcol = controller_shell(svg, 40, 100, gx, gy, cell=48, gap=8)
    # simple column/row labels
    for c in range(8):
        svg.text(gx + c * 56 + 24, 214, str(c + 1), size=11, fill=MUTED, anchor="middle", weight=700)
    for r in range(8):
        svg.text(gx - 14, gy + r * 56 + 28, str(r + 1), size=11, fill=MUTED, anchor="end", weight=700)
    svg.text(gx + 3 * 56, 194, "8 × 8 pad grid", size=13, fill="#dce4ee", anchor="middle", weight=700)
    svg.text(rcol + 47, 214, "Right button column", size=11, fill="#dce4ee", anchor="middle", weight=700)
    # highlight grid column 8
    x8 = gx + 7 * 56
    svg.rect(x8 - 4, gy - 4, 48 + 8, 8 * 48 + 7 * 8 + 8, fill="none", rx=12, stroke=YELLOW, sw=3)
    # callouts: headings use the same names as the labels on the device map
    cx = 985
    svg.text(cx, 155, "Top row", size=17, weight=800)
    svg.lines(cx, 208, ["8 buttons: Up, Down, Left, Right,", "Session, Scene, Keys and User.",
                        "They choose the mode and change", "pattern page, track bank, octave", "or grid column 8 view."],
              size=13, fill=INK, anchor="start", weight=500, leading=1.35)

    svg.text(cx, 315, "8 × 8 pad grid", size=17, weight=800)
    svg.lines(cx, 364, ["Columns 1 to 8 run left to right.", "Rows 1 to 8 run top to bottom.",
                        "This is the note grid, pattern grid,", "scene grid or settings grid."],
              size=13, fill=INK, anchor="start", weight=500, leading=1.35)

    svg.text(cx, 475, "Grid column 8", size=17, weight=800, fill="#a46500")
    svg.lines(cx, 523, ["The rightmost pad column.", "In drum and keys page Keys mode it", "shows a column 8 view."],
              size=13, fill=INK, anchor="start", weight=500, leading=1.35)

    svg.text(cx, 615, "Right button column", size=17, weight=800)
    svg.lines(cx, 690, ["8 buttons beside the grid.", "Pattern/Keys: bar length (two taps),", "pulsing sends/mixer, Shift pad.", "Keys view: Send 1, Send 2 and Mixer", "turn column 8 into the active", "track's fader (tap or hold)."],
              size=13, fill=INK, anchor="start", weight=500, leading=1.35)
    svg.save("01-controller-map.svg")


def diagram_pattern_view():
    svg = SVG(1320, 800, "Pattern view",
              "Press a pattern pad to launch it. Columns are tracks. Rows are patterns.")
    gx, gy, cell, gap = 78, 190, 47, 7
    fills = {}
    for c in range(8):
        fills[(c, 0)] = BLUE
        fills[(c, 1)] = BLUE
    # selected track 1 column: playing pattern light blue-green, other note
    # pattern dim light blue-green
    fills[(0, 0)] = MINT
    fills[(0, 1)] = DIMMINT
    # muted track column 3
    for r in range(8):
        fills[(2, r)] = RED
    # existing empty pattern on track 1
    fills[(0, 2)] = DIM
    # empty playing example
    fills[(3, 1)] = LIT
    labels = {(0, 0): "playing", (0, 2): "empty", (3, 1): "empty\nnow"}
    outline = {(3, 1): PINK, (0, 0): YELLOW}
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, outline=outline, font=10)
    # column headers
    for c in range(8):
        svg.text(gx + c * (cell + gap) + cell / 2, gy - 12, f"T{c + 1}", size=11,
                 fill=MUTED, anchor="middle", weight=700)
    for r in range(8):
        svg.text(gx - 12, gy + r * (cell + gap) + cell / 2 + 4, str(r + 1), size=11,
                 fill=MUTED, anchor="end", weight=700)
    svg.text(gx + 2, gy + 8 * (cell + gap) + 25, "Rows: patterns 1–8 on page 1; patterns 9–16 on page 2",
             size=13, fill=INK, weight=600)
    svg.text(gx + 2, gy + 8 * (cell + gap) + 48, "Columns: tracks 1–8 on bank 1; tracks 9–16 on bank 2",
             size=13, fill=INK, weight=600)
    # arrows callout
    svg.text(gx + 2, 145, "Up / Down: pattern page", size=12.5, fill=INK, weight=700)
    svg.text(gx + 245, 145, "Left / Right: track bank", size=12.5, fill=INK, weight=700)

    # right button column
    panel(svg, 590, 115, 370, 610, "Right button column (Pattern view)")
    rows = [
        ("1", "Bar 1", WHITE, "arm 1 (Shift: 5) · tap again: confirm"),
        ("2", "Bar 2", WHITE, "arm 2 (Shift: 6) · tap again: confirm"),
        ("3", "Bar 3", WHITE, "arm 3 (Shift: 7) · tap again: confirm"),
        ("4", "Bar 4", WHITE, "arm 4 (Shift: 8) · tap again: confirm"),
        ("5", "Send 1 (FX I)", LIGHTPINK, "pulses when active · press: fader page"),
        ("6", "Send 2 (FX II)", BLUE, "pulses when active · press: fader page"),
        ("7", "Mixer", AMBER, "pulses when active · press: mixer page"),
        ("8", "Shift pad", RED, "hold + Bar 1–4: arm bars 5–8"),
    ]
    for i, (num, name, color, sub) in enumerate(rows):
        y = 160 + i * 69
        button(svg, 612, y, 46, 42, num, fill=color, size=13)
        svg.text(674, y + 17, name, size=14, weight=800, fill=INK)
        svg.text(674, y + 36, sub, size=11.5, fill=MUTED, weight=500)

    # notes panel
    panel(svg, 990, 115, 290, 610)
    svg.text(1012, 151, "Pad colors", size=17, weight=800)
    y = 178
    for color, label in [
        (MINT, "Selected track: playing pattern"),
        (DIMMINT, "Selected track: other note patterns"),
        (BLUE, "Pattern with notes (tracks 1–8)"),
        (PURPLE, "Pattern with notes (tracks 9–16)"),
        (DIM, "Existing empty pattern"),
        (LIT, "Empty pattern playing now"),
        (RED, "Muted track / next create pad"),
        (OFF, "Missing pattern"),
    ]:
        chip(svg, 1012, y, color, label, size=10.5)
        y += 26
    svg.text(1012, 410, "Launch and create", size=17, weight=800)
    bullets(svg, 1012, 439, [
        "Press a pattern pad to launch it.",
        "Hold Shift: only the next pattern pad turns red; press it to create and launch it.",
        "Hold a used pad, then press an empty pad or the red next-pattern pad to copy it.",
        "Release the held pad to end the copy.",
    ], size=11.5, width=242)
    svg.text(1012, 600, "Active pattern", size=17, weight=800)
    svg.lines(1028, 630, ["Last pattern triggered on the pad, or", "the current pattern of the selected track.", "Selecting a track highlights its column."],
              size=12, fill=INK, anchor="start", weight=500, leading=1.35)
    svg.save("02-pattern-view.svg")


def diagram_fader_pages():
    svg = SVG(1320, 760, "Pattern view fader pages",
              "Pattern view: Send 1, Send 2 and Mixer show a fader page for all track columns. Keys view: they turn column 8 into that fader for the active track.")
    # left: send
    panel(svg, 36, 100, 610, 610, "Send fader page  ·  button 5 or 6")
    gx, gy, cell, gap = 80, 210, 36, 5
    fills = {}
    for row in range(8):
        for col in range(8):
            row_up = 7 - row
            if row_up == 5:
                fills[(col, row)] = GREEN
            elif row_up < 5:
                fills[(col, row)] = LIT
            else:
                fills[(col, row)] = OFF
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, font=10)
    for c in range(8):
        svg.text(gx + c * (cell + gap) + cell / 2, gy - 12, f"T{c + 1}", size=10,
                 fill=MUTED, anchor="middle", weight=700)
    svg.text(gx - 14, gy + 10, "100%", size=11, fill=MUTED, anchor="end")
    svg.text(gx - 14, gy + 8 * (cell + gap) - 14, "0%", size=11, fill=MUTED, anchor="end", weight=700)
    svg.lines(430, 255, ["Columns = tracks", "in the current bank", "", "Current level:", "green for Send 1,",
                         "light blue for Send 2"], size=11.5, fill=INK, anchor="start", weight=500, leading=1.35)
    bullets(svg, 74, 595, [
        "Press a row to set that track's send level.",
        "Bottom row = off. Top row = 100%.",
        "Press the button to show the page; release without changing to latch it.",
        "Change a value while holding: release restores all previous values.",
        "Tap the same button or another Send/Mixer button to close.",
    ], size=11.5, width=520)
    # right: mixer
    panel(svg, 674, 100, 610, 610, "Mixer page  ·  button 7")
    gx2, gy2 = 718, 210
    fills2 = {}
    for row in range(8):
        for col in range(8):
            row_up = 7 - row
            if row_up == 5:
                fills2[(col, row)] = BLUE
            elif row_up in (1, 2, 3, 4):
                fills2[(col, row)] = LIT
            elif row_up == 0:
                fills2[(col, row)] = RED if col == 2 else DIMRED
            else:
                fills2[(col, row)] = OFF
    draw_grid(svg, gx2, gy2, cell=cell, gap=gap, fills=fills2, font=10)
    for c in range(8):
        svg.text(gx2 + c * (cell + gap) + cell / 2, gy2 - 12, f"T{c + 1}", size=10,
                 fill=MUTED, anchor="middle", weight=700)
    svg.text(gx2 - 14, gy2 + 8, "max", size=11, fill=MUTED, anchor="end")
    svg.text(gx2 - 14, gy2 + 8 * (cell + gap) - 14, "mute", size=11, fill=MUTED, anchor="end", weight=700)
    svg.lines(1068, 255, ["Columns = tracks", "in the current bank", "", "Rows 1–7 =", "seven equal volume", "steps. Default =", "third row from top"], size=11.5, fill=INK, anchor="start",
              weight=500, leading=1.35)
    bullets(svg, 712, 595, [
        "Press a row to set that track's volume. Light blue marks the current level.",
        "Bottom row toggles track mute: dim red = unmuted, bright red = muted.",
        "Muted track: whole grid column turns red and stays muted on pattern change.",
        "A tap on the Mixer button does not change any mute.",
        "Same hold/latch rules as the send fader page.",
    ], size=11.5, width=520)
    svg.save("03-fader-pages.svg")


def diagram_delete_views():
    svg = SVG(1240, 620, "Delete views",
              "Hold the mode button 0.4 s to enter a delete view. Hold a pattern pad 0.4 s until it pulses then release; tap a scene pad.")
    panel(svg, 36, 100, 580, 470, "Pattern delete view")
    svg.text(58, 158, "Hold Session 0.4 s in Pattern view", size=12.5, fill=MUTED)
    fills = {}
    for c, r, v in [(0, 0, RED), (0, 1, RED), (0, 2, AMBER), (1, 0, RED), (1, 2, AMBER),
                    (2, 1, RED), (3, 0, RED), (3, 1, AMBER)]:
        fills[(c, r)] = v
    draw_grid(svg, 78, 190, cols=4, rows=4, cell=44, gap=7, fills=fills, font=11)
    y = 405
    chip(svg, 78, y, RED, "Has notes", size=11)
    chip(svg, 190, y, AMBER, "Existing empty pattern", size=11)
    chip(svg, 420, y, OFF, "Missing / create pad", size=11)
    svg.text(78, 458, "Hold a pattern pad 0.4 s: it pulses, then release to delete it. Later patterns shift down.", size=12.5, fill=INK)
    svg.text(78, 482, "Press Session again, or another mode button, to leave.", size=12.5, fill=INK)
    svg.text(78, 530, "Right button column and grid controls are inactive here.", size=12, fill=MUTED)

    panel(svg, 640, 100, 580, 470, "Scene delete view")
    svg.text(662, 158, "Hold Scene 0.4 s in Scene mode", size=12.5, fill=MUTED)
    fills = {(0, 0): RED, (2, 0): RED, (3, 1): RED, (1, 2): RED, (2, 3): RED}
    draw_grid(svg, 682, 190, cols=4, rows=4, cell=44, gap=7, fills=fills, font=11)
    chip(svg, 682, 405, RED, "Written scene (red, pulsing)", size=11)
    chip(svg, 908, 405, OFF, "Unused scene", size=11)
    svg.text(682, 458, "Tap a scene pad to delete that scene.", size=12.5, fill=INK)
    svg.text(682, 482, "Press Scene again, or another mode button, to leave.", size=12.5, fill=INK)
    svg.text(682, 530, "Deleting scenes does not change Pattern view.", size=12, fill=MUTED)
    svg.save("04-delete-views.svg")


def diagram_scene_mode():
    svg = SVG(1320, 790, "Scene mode",
              "All 64 pads are scenes 1 to 64. Press a pad to select its scene.")
    gx, gy, cell, gap = 80, 185, 49, 7
    fills = {}
    for i in range(64):
        col, row = i % 8, i // 8
        if i == 0:
            fills[(col, row)] = GREEN
        elif i in (4, 11, 19, 32, 63):
            fills[(col, row)] = PURPLE
        else:
            fills[(col, row)] = OFF
    labels = {(i % 8, i // 8): str(i + 1) for i in range(64)}
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=10)
    svg.text(gx + 2, gy + 8 * (cell + gap) + 28,
             "Default order: descending. Scene 1 is top-left; scene 64 is bottom-right.", size=13, fill=INK, weight=600)
    # Side panel
    panel(svg, 570, 120, 710, 610, "Scene mode controls")
    bullets(svg, 594, 176, [
        "Press a scene pad to select that scene.",
        "Hold Scene and tap an empty scene pad: save the active scene there.",
        "Hold Scene and tap Session: save the active scene to the next empty slot.",
        "Release Scene after a save: return to Pattern view.",
        "Hold Scene 0.4 s while in Scene mode: open the Scene delete view.",
        "Press Scene again, or another mode button, to leave the delete view.",
        "A queued scene pad pulses green when current, purple otherwise.",
        "The right button column and arrows are dark in Scene mode.",
    ], size=13, gap=28)
    # color chips
    y = 390
    for color, label in [
        (GREEN, "Current scene (used)"),
        (PURPLE, "Other used scene"),
        (OFF, "Unused scene (dark)"),
    ]:
        chip(svg, 594, y, color, label, size=11)
        y += 32
    # order examples
    svg.text(594, 548, "Scene order setting", size=16, weight=800)
    # descending 3x3
    for row in range(3):
        for col in range(3):
            button(svg, 600 + col * 40, 570 + row * 34, 34, 28, str(row * 3 + col + 1),
                   fill=OFF, size=10)
    svg.text(730, 592, "Descending (default)", size=12, fill=INK, weight=700)
    svg.text(730, 610, "scene 1 top-left", size=11, fill=MUTED)
    # ascending 3x3
    for row in range(3):
        for col in range(3):
            value = (2 - row) * 3 + col + 1
            button(svg, 900 + col * 40, 570 + row * 34, 34, 28, str(value),
                   fill=OFF, size=10)
    svg.text(1030, 592, "Ascending", size=12, fill=INK, weight=700)
    svg.text(1030, 610, "scene 1 bottom-left", size=11, fill=MUTED)
    svg.save("05-scene-mode.svg")


def diagram_performance():
    svg = SVG(1320, 760, "Performance page",
              "Open from Pattern view: press and release Session. Leave: Session or another mode.")
    gx, gy, cell, gap = 80, 180, 47, 7
    fills = {}
    labels = {}
    for col in range(8):
        fills[(col, 0)] = BLUE
        fills[(col, 1)] = GREEN
        labels[(col, 0)] = "80%"
        labels[(col, 1)] = "40%"
    for row in (2, 3, 4):
        for col in range(8):
            fills[(col, row)] = PURPLE
    for row in (5, 6, 7):
        for col in range(8):
            fills[(col, row)] = RED if col < 4 else AMBER
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=10)
    # row labels at left
    svg.text(gx - 12, gy + 0 * (cell + gap) + 22, "Sends", size=11, fill=MUTED, anchor="end", weight=700)
    svg.text(gx - 12, gy + 1 * (cell + gap) + 22, "Sends", size=11, fill=MUTED, anchor="end", weight=700)
    svg.text(gx - 12, gy + 3 * (cell + gap) + 10, "Tape keys", size=11, fill=MUTED, anchor="end", weight=700)
    svg.text(gx - 12, gy + 6 * (cell + gap) + 10, "FX", size=11, fill=MUTED, anchor="end", weight=700)
    # column labels
    for c in range(8):
        svg.text(gx + c * (cell + gap) + cell / 2, gy - 12, f"Track {c + 1}", size=10,
                 fill=MUTED, anchor="middle", weight=700)

    panel(svg, 650, 120, 630, 610, "How the page works")
    end = bullets(svg, 676, 178, [
        "Bottom three rows: 24 punch-in FX. Bottom-left 4×3 = 12 percussion effects (red); bottom-right 4×3 = 12 melodic effects (amber). Hold a pad to run its effect; combinations work.",
        "Next three rows up: 24 tape keys (purple). Lowest note is bottom-left; pads rise left to right, then up. Pads pulse while held and turn white while sounding.",
        "Top two rows: FX I and FX II send preview for tracks 1 to 8. Each column is one track. Lower row = 40%; top row = 80%. Press to preview both sends; release restores previous values.",
    ], size=12.5, width=570)
    # legend chips
    y = max(455, end + 18)
    for color, label in [(RED, "Percussion FX"), (AMBER, "Melodic FX"), (PURPLE, "Tape keys"),
                         (GREEN, "Send preview 40%"), (BLUE, "Send preview 80%")]:
        chip(svg, 676, y, color, label, size=11)
        y += 33
    svg.save("06-performance-page.svg")


def diagram_keys_full():
    svg = SVG(1320, 760, "Keys mode  ·  Expanded view",
              "8 × 8 isomorphic note grid. Shown by pressing Keys a second time on an instrument track in Keys mode.")
    gx, gy, cell, gap = 80, 185, 48, 7
    # simple scale map: root bottom-left, mostly white notes with some dark for visual
    fills = {}
    for row in range(8):
        for col in range(8):
            fills[(col, row)] = WHITE
    fills[(0, 7)] = BLUE
    for c, r in [(2, 7), (4, 7), (6, 7), (1, 6), (3, 6), (5, 6), (7, 6), (0, 5), (2, 5), (4, 5),
                 (6, 5), (1, 4), (3, 4), (5, 4), (7, 4), (0, 3), (2, 3), (4, 3), (6, 3)]:
        fills[(c, r)] = OFF
    fills[(1, 7)] = GREEN
    labels = {(0, 7): "root", (1, 7): "playing"}
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=9)
    svg.text(gx + 2, gy + 8 * (cell + gap) + 28,
             "Root = bottom-left, light blue. Scale notes = white. Playing note = green (red while recording).",
             size=13, fill=INK, weight=600)
    svg.text(gx + 2, gy + 8 * (cell + gap) + 50,
             "Dark = outside the Brain scale in chromatic mode, or outside MIDI 0 to 127.",
             size=12.5, fill=MUTED, weight=500)
    # right column
    panel(svg, 590, 130, 330, 530, "Right button column")
    rows = [("Bar 1–4", WHITE), ("Send 1 (FX I)", OFF), ("Send 2 (FX II)", OFF),
            ("Mixer", OFF), ("Shift pad", PURPLE)]
    for i, (label, color) in enumerate(rows):
        y = 196 + i * 58
        button(svg, 614, y, 150, 40, label, fill=color, size=12)
    svg.text(614, 516, "No track selection here. The right column", size=11.5, fill=MUTED)
    svg.text(614, 536, "acts on the XY's active track:", size=11.5, fill=MUTED)
    svg.text(614, 566, "Bars: active track pattern length.", size=11.5, fill=MUTED)
    svg.text(614, 586, "Send/Mix are dark in Expanded view.", size=11.5, fill=MUTED)
    svg.text(614, 606, "Shift: bars 5–8; next-pattern create pad.", size=11.5, fill=MUTED)
    # notes panel
    panel(svg, 950, 130, 330, 530)
    svg.text(972, 166, "Controls", size=17, weight=800)
    end = bullets(svg, 972, 204, [
        "Press a pad to play its note.",
        "Release to release it.",
        "Up / Down arrows: shift the active XY track's octave.",
        "Press Keys a second time on an instrument track to return to Keys page.",
        "Expanded view ignores Left / Right.",
    ], size=12, width=265)
    ny = max(400, end + 20)
    svg.text(972, ny, "Notes stay clear", size=17, weight=800)
    bullets(svg, 972, ny + 32, [
        "Holding several pads with the same note keeps the note playing until the last one is released. Duplicate messages are ignored."
    ], size=12, width=265)
    svg.save("07-keys-full.svg")


def diagram_keys_hybrid():
    svg = SVG(1320, 770, "Keys mode  ·  Keys page",
              "Always the starting instrument track layout. Press Keys a second time in Keys mode for Expanded view.")
    gx, gy, cell, gap = 80, 185, 48, 7
    fills = {}
    labels = {}
    # bottom-left 6x6 note grid (cols 1-6, rows 3-8)
    for col in range(6):
        for row in range(2, 8):
            fills[(col, row)] = WHITE
    fills[(0, 7)] = BLUE
    for c, r in [(2, 7), (4, 7), (1, 6), (3, 6), (5, 6), (0, 5), (2, 5), (4, 5), (1, 4), (3, 4), (5, 4),
                 (0, 3), (2, 3), (4, 3)]:
        fills[(c, r)] = OFF
    # top-corner arpeggiator page (default): 2x4 grid, columns 1-4 rows 1-2
    for col in range(4):
        fills[(col, 0)] = PURPLE
        fills[(col, 1)] = PURPLE
    # columns 5 and 6: dark on the arpeggiator page
    fills[(4, 0)] = OFF
    fills[(4, 1)] = OFF
    fills[(5, 0)] = OFF
    fills[(5, 1)] = OFF
    # column 7 rows 1-3 dark, row 4 Undo, rows 5-6 dim amber Clear notes/parameters, rows 7-8 pitch bend
    for row in range(3):
        fills[(6, row)] = OFF
    fills[(6, 3)] = RED
    fills[(6, 4)] = DIMAMBER
    fills[(6, 5)] = DIMAMBER
    fills[(6, 6)] = GREEN
    fills[(6, 7)] = GREEN
    # column 8: default Pattern launch view with Shift released (pattern 1 has
    # notes, pattern 2 exists empty, pattern 3 slot is dark; hold Shift to make
    # slot 3 the red next-pattern pad)
    fills[(7, 0)] = BLUE
    fills[(7, 1)] = DIM
    for row in range(2, 8):
        fills[(7, row)] = OFF
    labels[(0, 7)] = "root"
    labels[(0, 0)] = "arp\non"
    labels[(0, 1)] = "hold"
    labels[(1, 0)] = "rate\n+"
    labels[(1, 1)] = "rate\n-"
    labels[(2, 0)] = "type\n+"
    labels[(2, 1)] = "type\n-"
    labels[(3, 0)] = "range\n+"
    labels[(3, 1)] = "range\n-"
    labels[(6, 3)] = "undo"
    labels[(6, 4)] = "clr\nnotes"
    labels[(6, 5)] = "clr\nparams"
    labels[(6, 6)] = "bend\nup"
    labels[(6, 7)] = "bend\ndown"
    labels[(7, 0)] = "1"
    labels[(7, 1)] = "2"
    labels[(7, 2)] = "3"
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=8.5)
    # short column headers; the side panel explains each zone
    svg.text(gx + 3 * (cell + gap) - gap / 2, gy - 14, "Cols 1–6", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 6 * (cell + gap) + cell / 2, gy - 14, "Col 7", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 7 * (cell + gap) + cell / 2, gy - 14, "Col 8", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    # right column
    panel(svg, 590, 130, 330, 520, "Right button column")
    rows = [("Bar 1–4", WHITE), ("Send 1 (FX I)", LIGHTPINK), ("Send 2 (FX II)", BLUE),
            ("Mixer", AMBER), ("Shift pad", RED)]
    for i, (label, color) in enumerate(rows):
        y = 196 + i * 54
        button(svg, 614, y, 150, 38, label, fill=color, size=12)
    svg.text(614, 496, "Same right-column controls as Expanded", size=11.5, fill=MUTED)
    svg.text(614, 516, "view. They act on the XY's active track.", size=11.5, fill=MUTED)
    svg.text(614, 546, "Send/Mix: column 8 fader for active", size=11.5, fill=MUTED)
    svg.text(614, 566, "track. Tap to open or close; hold to", size=11.5, fill=MUTED)
    svg.text(614, 586, "preview live and restore on release.", size=11.5, fill=MUTED)
    svg.text(614, 614, "Hold Shift: next-pattern pad turns red.", size=11.5, fill=MUTED)
    svg.text(614, 636, "Active Send/Mix button pulses.", size=11.5, fill=MUTED)
    # notes panel
    panel(svg, 950, 130, 330, 520)
    svg.text(972, 166, "Keys page controls", size=17, weight=800)
    bullets(svg, 972, 206, [
        "Top corner rows 1–2: Left / Right switch Arpeggiator (default, purple arrows) and Filter (light blue arrows). No bar pads here.",
        "Arpeggiator page (shown): 2×4 grid in columns 1–4 — col 1 toggle/hold, col 2 rate up/down, col 3 type up/down, col 4 range up/down.",
        "Filter page: row 1 cols 1–7 On/off, type left, type right, Frequency, Resonance, Envelope, Key; row 2 cols 1–7 seven-pad fader for the selected target.",
        "Column 7 row 4: red Undo (bright when available, dim when not; hold 0.4 s, then release to undo). Rows 5–6: dim amber Clear notes / Clear parameters (hold 0.4 s, then tap again to clear). Rows 7–8: green pitch bend up/down.",
        "Bottom-left 6×6: note grid.",
        "Column 8: active column 8 view (pattern launch by default). Shift + Left / Right changes the view. Hold Shift and press the red next-pattern pad to create and launch the next pattern.",
        "Press Keys a second time to switch to Expanded view.",
    ], size=10.5, width=265)
    svg.save("08-keys-hybrid.svg")


def diagram_keys_drum():
    svg = SVG(1320, 770, "Keys mode  ·  Drum layout",
              "Drum track layout: drum pads, arpeggiator and filter top-corner pages, Clear pads, Shift + drum pad mute, green velocity modifiers and column 8.")
    gx, gy, cell, gap = 80, 185, 48, 7
    fills = {}
    labels = {}
    # top-corner arpeggiator page (default): 2x4 grid, columns 1-4 rows 1-2
    for col in range(4):
        fills[(col, 0)] = PURPLE
        fills[(col, 1)] = PURPLE
    # columns 5 and 6: dark on the arpeggiator page
    fills[(4, 0)] = OFF
    fills[(4, 1)] = OFF
    fills[(5, 0)] = OFF
    fills[(5, 1)] = OFF
    # column 7 rows 1-3 dark, row 4 Undo, rows 5-6 dim amber Clear notes/parameters, rows 7-8
    # green velocity modifiers
    for row in range(3):
        fills[(6, row)] = OFF
    fills[(6, 3)] = RED
    fills[(6, 4)] = DIMAMBER
    fills[(6, 5)] = DIMAMBER
    fills[(6, 6)] = GREEN
    fills[(6, 7)] = GREEN
    # bottom-left 6x4 drum pads light blue
    for col in range(6):
        for row in range(4, 8):
            fills[(col, row)] = BLUE
    # column 8: default Pattern launch view with Shift released
    fills[(7, 0)] = BLUE
    fills[(7, 1)] = DIM
    for row in range(2, 8):
        fills[(7, row)] = OFF
    labels[(0, 0)] = "arp\non"
    labels[(0, 1)] = "hold"
    labels[(1, 0)] = "rate\n+"
    labels[(1, 1)] = "rate\n-"
    labels[(2, 0)] = "type\n+"
    labels[(2, 1)] = "type\n-"
    labels[(3, 0)] = "range\n+"
    labels[(3, 1)] = "range\n-"
    labels[(6, 3)] = "undo"
    labels[(6, 4)] = "clr\nnotes"
    labels[(6, 5)] = "clr\nparams"
    labels[(6, 6)] = "vel\n+"
    labels[(6, 7)] = "vel\n-"
    labels[(7, 0)] = "1"
    labels[(7, 1)] = "2"
    labels[(7, 2)] = "3"
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=8.5)
    svg.text(gx + 3 * (cell + gap) - gap / 2, gy - 14, "Cols 1–6", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 6 * (cell + gap) + cell / 2, gy - 14, "Col 7", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 7 * (cell + gap) + cell / 2, gy - 14, "Col 8", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    # right column
    panel(svg, 590, 130, 330, 520, "Right button column")
    rows = [("Bar 1–4", WHITE), ("Send 1 (FX I)", GREEN), ("Send 2 (FX II)", BLUE),
            ("Mixer", AMBER), ("Shift pad", PURPLE)]
    for i, (label, color) in enumerate(rows):
        y = 196 + i * 54
        button(svg, 614, y, 150, 38, label, fill=color, size=12)
    svg.text(614, 496, "Same right-column controls as Expanded", size=11.5, fill=MUTED)
    svg.text(614, 516, "view. They act on the XY's active track.", size=11.5, fill=MUTED)
    svg.text(614, 546, "Send/Mix: column 8 fader for active", size=11.5, fill=MUTED)
    svg.text(614, 566, "track. Tap to open or close; hold to", size=11.5, fill=MUTED)
    svg.text(614, 586, "preview live and restore on release.", size=11.5, fill=MUTED)
    svg.text(614, 614, "Hold Shift: next-pattern pad turns red.", size=11.5, fill=MUTED)
    svg.text(614, 636, "Active Send/Mix button pulses.", size=11.5, fill=MUTED)
    # notes panel
    panel(svg, 950, 130, 330, 520)
    svg.text(972, 166, "Drum controls", size=17, weight=800)
    bullets(svg, 972, 206, [
        "Top corner rows 1–2: Left / Right switch Arpeggiator (default, purple arrows) and Filter (light blue arrows). No bar pads here.",
        "Arpeggiator page (shown): 2×4 grid in columns 1–4 — col 1 toggle/hold, col 2 rate up/down, col 3 type up/down, col 4 range up/down.",
        "Filter page: row 1 cols 1–7 On/off, type left, type right, Frequency, Resonance, Envelope, Key; row 2 cols 1–7 seven-pad fader.",
        "Column 7 row 4: red Undo (bright when available, dim when not; hold 0.4 s, then release to undo). Rows 5–6: dim amber Clear notes / Clear parameters (hold 0.4 s, then tap again to clear). Rows 7–8: green velocity modifiers; default hit 96, hold row 7 for +48 (127), row 8 for -48 (48), both for normal.",
        "Bottom-left 6×4: 24 drum pads (light blue; dark if no sample).",
        "Hold Shift and tap a drum pad to mute it; hold Shift and tap the muted pad again to unmute.",
        "Col 8: active column 8 view (pattern launch by default). Shift + Left / Right cycles views. Hold Shift for the red next-pattern create pad.",
        "Up / Down arrows transpose the active track.",
    ], size=10.5, width=265)
    svg.save("09-keys-drum.svg")


def diagram_keys_loopview():
    svg = SVG(1320, 790, "Keys mode  ·  Loopview track layout",
              "Active track machine is loopview: Keys mode shows sends, filter faders, filter controls and loop mutes.")
    gx, gy, cell, gap = 80, 185, 48, 7
    fills = {}
    labels = {}
    # default all off; faders with sample levels
    # cutoff col4 (index4), resonance col5 (index5), send1 col6, send2 col7
    # level row_up 5 -> row index2 marker, rows below lit
    for col, marker in [(4, AMBER), (5, PINK), (6, GREEN), (7, BLUE)]:
        for row in range(8):
            row_up = 7 - row
            if row_up == 5:
                fills[(col, row)] = marker
            elif row_up < 5:
                fills[(col, row)] = LIT
            else:
                fills[(col, row)] = OFF
    # left controls columns 0..3
    # top row: col0 filter on/off green, cols1..3 filter choices: SVF, ladder, z lowpass
    fills[(0, 0)] = GREEN
    fills[(1, 0)] = BLUE
    fills[(2, 0)] = OFF
    fills[(3, 0)] = OFF
    # row 2: col0 z hipass, col1 dynamic; col2,3 dark
    fills[(0, 1)] = OFF
    fills[(1, 1)] = OFF
    for row in range(2, 7):
        for col in range(4):
            fills[(col, row)] = OFF
    # bottom row loop mutes cols0..3
    fills[(0, 7)] = RED
    fills[(1, 7)] = DIMRED
    fills[(2, 7)] = DIMRED
    fills[(3, 7)] = OFF
    labels[(0, 0)] = "filter\non"
    labels[(1, 0)] = "SVF"
    labels[(2, 0)] = "ladder"
    labels[(3, 0)] = "z low\npass"
    labels[(0, 1)] = "z high\npass"
    labels[(1, 1)] = "dynamic"
    labels[(0, 7)] = "loop 1"
    labels[(1, 7)] = "loop 2"
    labels[(2, 7)] = "loop 3"
    labels[(3, 7)] = "loop 4"
    labels[(4, 0)] = ""
    labels[(5, 0)] = ""
    labels[(6, 0)] = ""
    labels[(7, 0)] = ""
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=9)
    svg.text(gx + 2 * (cell + gap) - gap / 2, gy - 14, "Filter controls", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 4 * (cell + gap) + cell / 2, gy - 14, "Cutoff", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 5 * (cell + gap) + cell / 2, gy - 14, "Reso", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 6 * (cell + gap) + cell / 2, gy - 14, "FX I", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    svg.text(gx + 7 * (cell + gap) + cell / 2, gy - 14, "FX II", size=10.5, fill=MUTED,
             anchor="middle", weight=700)
    # right column note
    panel(svg, 590, 130, 330, 570, "Right button column")
    rows = [("Bar 1–4", WHITE), ("Send 1 (FX I)", OFF), ("Send 2 (FX II)", OFF),
            ("Mixer", OFF), ("Shift pad", PURPLE)]
    for i, (label, color) in enumerate(rows):
        y = 196 + i * 58
        button(svg, 614, y, 150, 40, label, fill=color, size=12)
    svg.text(614, 508, "Right column bars (two-tap length) and Shift", size=11.3, fill=MUTED)
    svg.text(614, 528, "act on the active XY track. Send/Mix are", size=11.3, fill=MUTED)
    svg.text(614, 548, "dark in Loopview Keys because column 8 is", size=11.3, fill=MUTED)
    svg.text(614, 568, "the grid's FX II fader here.", size=11.3, fill=MUTED)
    svg.text(614, 596, "Loopview layout appears when the active", size=11.3, fill=MUTED)
    svg.text(614, 616, "track's machine is loopview.", size=11.3, fill=MUTED)
    # notes
    panel(svg, 950, 130, 330, 570)
    svg.text(972, 166, "Loopview controls", size=17, weight=800)
    bullets(svg, 972, 206, [
        "Columns 1–4, top two rows: filter on/off and five filter choices (SVF, ladder, z lowpass, z hipass, dynamic).",
        "Columns 1–4, bottom row: loop 1–4 mute/unmute.",
        "Columns 5 and 6: cutoff (amber) and resonance (pink) faders.",
        "Columns 7 and 8: FX I (light pink) and FX II (light blue) send faders.",
        "Each fader uses all eight rows. Press a row to set that level.",
        "Change the XY active track or leave Keys mode to return to the normal Keys grid.",
    ], size=11.5, width=265)
    svg.save("10-keys-loopview.svg")


def diagram_column8_views():
    svg = SVG(1400, 1080, "Grid column 8 views and top-corner pages",
              "Drum and keys page instrument Keys mode: Shift + Left / Right arrows or Send 1/Send 2/Mixer cycle column 8 views. Plain Left / Right switch the top-corner pages (Arpeggiator default, Filter).")
    views = [
        ("Patterns 1–8", "pattern launch · default", [
            (BLUE, "1"), (BLUE, "2"), (DIM, "3 empty"), (RED, "4 next"),
            (OFF, "5"), (OFF, "6"), (OFF, "7"), (OFF, "8")]),
        ("Patterns 9–16", "page 2 · skipped if empty", [
            (BLUE, "9"), (BLUE, "10"), (DIM, "11 empty"), (RED, "12 next"),
            (OFF, "13"), (OFF, "14"), (OFF, "15"), (OFF, "16")]),
        ("Velocity", "rows 16–127", [
            (MINT, "127 current"), (LIT, "112"), (LIT, "96"), (LIT, "80"),
            (LIT, "64"), (LIT, "48"), (LIT, "32"), (LIT, "16")]),
        ("General volume", "press row = level", [
            (OFF, "top"), (OFF, ""), (BLUE, "current"), (LIT, "below"),
            (LIT, "below"), (LIT, "below"), (LIT, "below"), (DIMRED, "mute")]),
        ("Send 1 volume", "FX I", [
            (OFF, "100%"), (OFF, ""), (LIGHTPINK, "level"), (LIT, ""),
            (LIT, ""), (LIT, ""), (LIT, ""), (LIT, "off")]),
        ("Send 2 volume", "FX II", [
            (OFF, "100%"), (OFF, ""), (BLUE, "level"), (LIT, ""),
            (LIT, ""), (LIT, ""), (LIT, ""), (LIT, "off")]),
    ]
    width = 190
    gap = 18
    x0 = 40
    for i, (title, sub, pads) in enumerate(views):
        x = x0 + i * (width + gap)
        panel(svg, x, 120, width, 520)
        svg.text(x + width / 2, 160, title, size=13.5, weight=800, anchor="middle")
        svg.text(x + width / 2, 182, sub, size=9.5, fill=MUTED, anchor="middle")
        for row, (color, label) in enumerate(pads):
            y = 210 + row * 46
            button(svg, x + 22, y, 146, 38, label, fill=color, size=9.5)
        if i < len(views) - 1:
            svg.arrow(x + width + 2, 350, x + width + gap - 2, 350, color=INK, sw=2)
    svg.text(54, 680, "Press behavior", size=17, weight=800)
    end = bullets(svg, 54, 716, [
        "Pattern launch (default): patterns 1–8, then patterns 9–16 when that page has notes. Pads use Pattern view colours: light blue with notes (pulsing while queued or playing), dim white existing empty (pulsing while playing), red only on the next pattern pad while Shift is held, dark otherwise. Press a pattern to launch it; hold Shift and press the red pad to create and launch the next pattern.",
        "Tapping Send 1, Send 2 or Mixer in the right column selects that column 8 view for the active XY track and makes that button pulse in its colour; tapping the same button closes it and another switches. Holding the button and pressing column 8 pads changes the live value only; release restores it and the previous view.",
        "Velocity: rows 0–7 give 16, 32, 48, 64, 80, 96, 112 and 127. Keys tracks default to row 7 (127); drum tracks have their own level, defaulting to row 5 (96). The current row is light blue-green.",
        "General volume: rows 1–7 set active track volume; bottom pad toggles active track mute.",
        "Send 1 / Send 2: rows set the active track's stored send level (bottom off, top 100%).",
        "Plain Left / Right switch the top-corner pages: Arpeggiator (default; 2×4 grid: toggle/hold, rate, type, range) and Filter (row 1 selectors, row 2 seven-pad fader). The arrows show the page colour: purple arpeggiator, light blue filter.",
        "On the Filter page, row 1 cols 1–7 are On/off, type left, type right, Frequency, Resonance, Envelope and Key; row 2 cols 1–7 write stored cutoff, resonance, envelope or key values. Column 8 keeps the active column 8 view.",
        "Column 7 row 4 holds the red Undo pad (bright when available, dim when not; hold 0.4 s, then release to undo). Rows 5–6 hold dim amber Clear notes and Clear parameters pads on both pages (hold 0.4 s, then tap again to clear). Arpeggiator and Filter take rows 1–2; no bar pads.",
        "The keys and drum pads keep their normal colours.",
    ], size=12.5, width=1280)
    footer_y = max(930, end + 18)
    svg.text(54, footer_y,
             "Reset column 8 to Pattern launch, the top corner to Arpeggiator and the filter target to Frequency when the XY active track changes,",
             size=12, fill=MUTED)
    svg.text(54, footer_y + 20,
             "when you toggle Keys page/Expanded view, or when you leave Keys mode. Expanded view ignores Left / Right.",
             size=12, fill=MUTED)
    svg.save("11-column8-views.svg")


def diagram_user_settings():
    svg = SVG(1320, 820, "User settings mode",
              "Press User to open. Pads set root, scale, Brain, custom scale, quantization, length and order.")
    gx, gy, cell, gap = 70, 175, 48, 7
    fills = {}
    labels = {}
    # row 0: black keys above their naturals + brain (physical row 1 top)
    labels[(0, 0)] = "C#"
    labels[(1, 0)] = "D#"
    labels[(3, 0)] = "F#"
    labels[(4, 0)] = "G#"
    labels[(5, 0)] = "A#"
    labels[(7, 0)] = "Brain"
    for c in (0, 1, 3, 4, 5):
        fills[(c, 0)] = PURPLE
    fills[(7, 0)] = AMBER
    # row1: white keys cols0..6 + custom col7
    for c, name in enumerate(["C", "D", "E", "F", "G", "A", "B"]):
        labels[(c, 1)] = name
        fills[(c, 1)] = WHITE
    labels[(7, 1)] = "custom"
    fills[(7, 1)] = GREEN
    # row2: scales cols0..7
    for c, name in enumerate(["chromatic", "major", "dorian", "phrygian", "lydian", "mixolydian", "minor", "locrian"]):
        labels[(c, 2)] = name
        fills[(c, 2)] = BLUE
    # row5: settings controls
    labels[(0, 5)] = "launch\nquant"
    labels[(1, 5)] = "new pat\nlength"
    labels[(3, 5)] = "scene\nquant"
    labels[(4, 5)] = "scene\norder"
    for c in (0, 1, 3, 4):
        fills[(c, 5)] = DIM
    # blank/dark rows
    draw_grid(svg, gx, gy, cell=cell, gap=gap, fills=fills, labels=labels, font=8.5)
    svg.text(gx + 4 * (cell + gap) - gap / 2, gy - 12, "8 × 8 settings grid · rows 1 to 8 top to bottom",
             size=12, fill=MUTED, anchor="middle", weight=600)
    # row labels left
    for r, label in [(0, "Row 1"), (1, "Row 2"), (2, "Row 3"), (5, "Row 6")]:
        svg.text(gx - 12, gy + r * (cell + gap) + cell / 2 + 4, label, size=10.5,
                 fill=MUTED, anchor="end", weight=700)
    # notes panel
    panel(svg, 560, 120, 720, 650, "Settings")
    end = bullets(svg, 586, 178, [
        "Rows 1–2: root keys (sharps above their naturals) and Brain. Keys outside the chosen key/scale are dimmed. Press a key to set root; Brain replaces both root and scale.",
        "Row 2, last pad: custom scale. Tap to select; hold to edit the 12-note keyboard (root stays on).",
        "Row 3: scales — chromatic, major, dorian, phrygian, lydian, mixolydian, minor, locrian.",
        "Row 6, pad 1: launch quantization. Cycles off, 1/32, 1/16, 1/8, 1/4, 1/2, 1 bar, pattern.",
        "Row 6, pad 2: new pattern length. Cycles 1 to 8 bars (default 1).",
        "Row 6, pad 4: scene launch quantization. Uses the same choices as launch quantization.",
        "Row 6, pad 5: scene order. Descending (default, purple) or ascending (light blue).",
        "Row 6, pad 7: dark. The old Keys layout setting is removed; Keys mode always starts on the Keys page.",
        "Other pads are dark. Settings save in the Launch XY settings on the OP-XY. A short popup on the OP-XY screen shows the new setting.",
    ], size=12.5, width=650)
    dy = max(520, end + 20)
    svg.text(586, dy, "Defaults", size=16, weight=800)
    svg.lines(602, dy + 30, [
        "Root C · scale chromatic · Brain off · launch quantization 1/32 · new pattern length 1 bar",
        "Scene launch quantization 1/32 · scene order descending",
        "Launch XY is on by default. The enable setting has no Launchpad pad now.",
    ], size=12, fill=INK, anchor="start", weight=500, leading=1.45)
    # mini legend chips
    cy = max(680, dy + 125)
    chip(svg, 586, cy, AMBER, "Brain on", size=11)
    chip(svg, 700, cy, GREEN, "Custom / selected", size=11)
    chip(svg, 884, cy, BLUE, "Scale / value pad", size=11)
    chip(svg, 1070, cy, PURPLE, "Black keys", size=11)
    svg.save("12-user-settings.svg")


def render_pngs():
    chrome = shutil.which("google-chrome") or shutil.which("chromium") or shutil.which("chromium-browser")
    if not chrome:
        for candidate in ("/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
                          "/Applications/Chromium.app/Contents/MacOS/Chromium"):
            if Path(candidate).exists():
                chrome = candidate
                break
    if not chrome:
        print("No Chrome found; SVG files written, PNG copies skipped.")
        return
    for svg_path in sorted(OUT.glob("*.svg")):
        text = svg_path.read_text(encoding="utf-8")
        import re
        m = re.search(r'width="(\d+)" height="(\d+)"', text)
        w, h = (int(m.group(1)), int(m.group(2))) if m else (1320, 800)
        png_path = svg_path.with_suffix(".png")
        cmd = [chrome, "--headless=new", "--disable-gpu", "--hide-scrollbars",
               "--force-device-scale-factor=1", f"--window-size={w},{h}",
               f"--screenshot={png_path}", svg_path.as_uri()]
        try:
            subprocess.run(cmd, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=60)
        except Exception as exc:
            print(f"PNG render failed for {svg_path.name}: {exc}")
    print(f"Wrote SVG and PNG diagrams to {OUT}")


def main():
    diagram_overview()
    diagram_pattern_view()
    diagram_fader_pages()
    diagram_delete_views()
    diagram_scene_mode()
    diagram_performance()
    diagram_keys_full()
    diagram_keys_hybrid()
    diagram_keys_drum()
    diagram_keys_loopview()
    diagram_column8_views()
    diagram_user_settings()
    render_pngs()


if __name__ == "__main__":
    main()
