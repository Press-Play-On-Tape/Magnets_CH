#!/usr/bin/env python3
"""Makes the first PNGs of art/ from the Arduboy original's.

    python3 scripts/convert_arduboy_art.py                 only those missing
    python3 scripts/convert_arduboy_art.py Title_Magnets   that one, again
    python3 scripts/convert_arduboy_art.py --force         all of them, again

It NEVER overwrites a PNG already in art/ unless you name it or pass --force,
so edits made by hand are safe. To build the game from the PNGs, run
scripts/make_art.py, not this.

The lettering and the waves are the original's, pixel for pixel, in colour.
The tiles are drawn again, for the bigger cells the taller screen has room
for (18, 13 and 10 pixels; the original's were 9 and 6). The menus' words
are set in the original's small letters. The Splash_* are Regicide's, copied.
"""
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OLD = ROOT / "original" / "images"

(BLACK, NIGHT, NAVY, SLATE, STEEL, SILVER, WHITE, DKRED, RED, PINK, DKBLUE, BLUE, SKY, YELLOW, ORANGE) = range(15)


def canvas(w, h, c=CLEAR):
    return [[c] * w for _ in range(h)]


def beside(*frames):
    """Frames side by side: a sheet."""
    return [sum((f[y] for f in frames), []) for y in range(len(frames[0]))]


def old(name):
    """An original PNG as levels: None clear, 0 black, 1 dark, 2 mid, 3 white."""
    im = Image.open(OLD / name).convert("RGBA")

    def level(p):
        if p[3] < 128 or (p[0] > 200 and p[1] < 150):
            return None
        return 0 if p[0] < 40 else 1 if p[0] < 120 else 2 if p[0] < 200 else 3
    return [[level(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def recolour(px, f):
    return [[CLEAR if v is None else f(x, y, v) for x, v in enumerate(row)] for y, row in enumerate(px)]


# --- the original's small letters (Title.png, Select.png, Hints.png) ------------

F = {
    "A": ".##.|#..#|#..#|####|#..#|#..#", "C": ".##.|#..#|#...|#...|#..#|.##.", "D": "###.|#..#|#..#|#..#|#..#|###.",
    "E": "####|#...|###.|#...|#...|####", "F": "####|#...|###.|#...|#...|#...", "G": ".###|#...|#...|#.##|#..#|.###",
    "H": "#..#|#..#|####|#..#|#..#|#..#", "I": "#|#|#|#|#|#", "L": "#...|#...|#...|#...|#...|####",
    "M": "#..#|####|#..#|#..#|#..#|#..#", "N": "#..#|##.#|#.##|#..#|#..#|#..#", "O": ".##.|#..#|#..#|#..#|#..#|.##.",
    "P": "###.|#..#|#..#|###.|#...|#...", "R": "###.|#..#|#..#|###.|#..#|#..#", "S": ".###|#...|.##.|...#|...#|###.",
    "T": "####|.#..|.#..|.#..|.#..|.#..", "U": "#..#|#..#|#..#|#..#|#..#|.##.", "V": "#..#|#..#|#..#|#..#|#.#.|.#..",
    "W": "#..#|#..#|#..#|#..#|####|#..#", "X": "#..#|#..#|.##.|#..#|#..#|#..#", "Y": "#.#|#.#|#.#|.#.|.#.|.#.",
    "Z": "####|...#|..#.|.#..|#...|####", ":": ".|#|.|.|#|.", " ": "..|..|..|..|..|..",
}


def word(text, colour, w=None):
    """A word with a black outline, 8 rows high."""
    dots = set()
    x = 1
    for ch in text:
        g = F[ch].split("|")
        dots |= {(x + i, 1 + j) for j, row in enumerate(g) for i, c in enumerate(row) if c == "#"}
        x += len(g[0]) + 1
    out = canvas(w or x, 8)
    for (i, j) in dots:
        for a in (-1, 0, 1):
            for b in (-1, 0, 1):
                out[j + b][i + a] = BLACK
    for (i, j) in dots:
        out[j][i] = colour
    return out


def option(text):
    return beside(word(text, STEEL), word(text, WHITE))


# --- the tiles ------------------------------------------------------------------

def pole(px, x0, y0, s, plus, body):
    """The + or - in the middle of an s x s half."""
    thick, arm = {17: (3, 9), 12: (2, 8), 9: (1, 5)}[s]
    a, t = (s - arm) // 2, (s - thick) // 2
    for i in range(arm):
        for j in range(thick):
            px[y0 + t + j][x0 + a + i] = WHITE
            if plus:
                px[y0 + a + i][x0 + t + j] = WHITE


def shape(w, h):
    """The tile's outline: the box without its corners (rounder when big)."""
    r = 2 if min(w, h) > 12 else 1

    def inside(x, y):
        if not (0 <= x < w and 0 <= y < h):
            return False
        cx, cy = min(x, w - 1 - x), min(y, h - 1 - y)
        return cx + cy >= r
    return inside


def tile(cell, across, kind, selected):
    s = cell - 1                                    # a half; the gap between tiles is 1
    w, h = (cell + s, s) if across else (s, cell + s)
    inside = shape(w, h)
    px = canvas(w, h)

    if kind == "Blank":
        for y in range(h):
            for x in range(w):
                if inside(x, y):
                    edge = not all(inside(x + a, y + b) for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                    px[y][x] = ((YELLOW if selected else STEEL) if (x + y) % 2 == 0 else NAVY) if edge else NAVY
        return px

    first_plus = kind == "PlusMinus"
    for y in range(h):
        for x in range(w):
            if not inside(x, y):
                continue
            along = x if across else y
            if kind == "Neutral":
                light, mid, dark = SILVER, STEEL, SLATE
            elif (along < s) == first_plus:
                light, mid, dark = PINK, RED, DKRED
            else:
                light, mid, dark = SKY, BLUE, DKBLUE
            top = not (inside(x, y - 1) and inside(x - 1, y))
            low = not (inside(x, y + 1) and inside(x + 1, y))
            c = dark if low else light if top else mid
            if kind != "Neutral" and along == s:    # the seam between the poles
                c = BLACK
            if selected and (top or low):
                c = YELLOW
            px[y][x] = c
    if kind != "Neutral":
        pole(px, 0, 0, s, first_plus, None)
        pole(px, cell if across else 0, 0 if across else cell, s, not first_plus, None)
    return px


# --- the numbers: 5 x 7 -----------------------------------------------------------

DIGITS = [
    ".###.|##.##|##.##|##.##|##.##|##.##|.###.", "..##.|.###.|..##.|..##.|..##.|..##.|.####",
    "####.|...##|...##|.###.|##...|##...|#####", "####.|...##|...##|.###.|...##|...##|####.",
    "##.##|##.##|##.##|#####|...##|...##|...##", "#####|##...|####.|...##|...##|...##|####.",
    ".###.|##...|####.|##.##|##.##|##.##|.###.", "#####|...##|..##.|..##.|.##..|.##..|.##..",
    ".###.|##.##|##.##|.###.|##.##|##.##|.###.", ".###.|##.##|##.##|##.##|.####|...##|.###.",
]


def numbers(c):
    return beside(*[[[c if v == "#" else CLEAR for v in row] for row in d.split("|")] for d in DIGITS])


def corner(plus):
    """The + and - in the corners of the board: whose numbers are whose."""
    light, mid, dark = (PINK, RED, DKRED) if plus else (SKY, BLUE, DKBLUE)
    inside = shape(9, 9)
    px = canvas(9, 9)
    for y in range(9):
        for x in range(9):
            if inside(x, y):
                px[y][x] = dark if not (inside(x, y + 1) and inside(x + 1, y)) else mid
    pole(px, 0, 0, 9, plus, None)
    return px


# --- the big lettering and the waves ------------------------------------------------

def magnets():
    """MAG red, NETS blue: the two ends of a magnet, lit from above."""
    def f(x, y, v):
        light, mid, dark = (PINK, RED, DKRED) if x < 54 else (SKY, BLUE, DKBLUE)
        return [BLACK, dark, mid if y > 8 else light, light if y < 11 else mid][v]
    return recolour(old("Titles/Magnets.png"), f)


def wave(name, light, mid, dark):
    return recolour(old(name), lambda x, y, v: [CLEAR, dark, mid, light][v])


def arrow(right=True):
    rows = ["x..", "xx.", "xxx", "xxx", "xx.", "x.."]
    out = canvas(5, 8)
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "x":
                for a in (-1, 0, 1):
                    for b in (-1, 0, 1):
                        if out[1 + y + b][1 + x + a] == CLEAR:
                            out[1 + y + b][1 + x + a] = BLACK
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "x":
                out[1 + y][1 + x] = YELLOW
    return out


def radio(on):
    rows = ["..xxxx..", ".xoooox.", "xoxxxxox", "xoxxxxox", "xoxxxxox", "xoxxxxox", ".xoooox.", "..xxxx.."]
    px = [[{"x": BLACK, "o": STEEL, ".": CLEAR}[c] for c in r] for r in rows]
    if on:
        for y in (3, 4):
            for x in (3, 4):
                px[y][x] = YELLOW
    return px


def panel():
    """The strip along the bottom of the puzzle, behind the menu's words."""
    px = canvas(128, 15, NAVY)
    px[0] = [STEEL] * 128
    px[1] = [SLATE] * 128
    return px


def pictures():
    p = {
        "Title_Magnets": magnets,
        "Wave_Top": lambda: wave("Titles/Wave_Top.png", PINK, RED, DKRED),
        "Wave_Bot": lambda: wave("Titles/Wave_Bot.png", SKY, BLUE, DKBLUE),
        "Menu_Arrow": arrow,
        "Menu_Radio": lambda: beside(radio(False), radio(True)),
        "Game_Panel": panel,
        "Game_Plus": lambda: corner(True),
        "Game_Minus": lambda: corner(False),
        "Hint_Incorrect": lambda: word("SELECTED MAGNET INCORRECT", WHITE),
        "Hint_Added": lambda: word("HINT: MAGNET ADDED", WHITE),
        "Hint_None": lambda: word("ALL MAGNETS PLACED", WHITE),
        "Numbers_Plus": lambda: numbers(PINK),
        "Numbers_Minus": lambda: numbers(SKY),
        "Numbers_Wait": lambda: numbers(STEEL),
    }
    for name, text in (("Title_NewGame", "NEW GAME"), ("Title_Options", "OPTIONS"), ("Size_Small", "SMALL"),
                       ("Size_Medium", "MEDIUM"), ("Size_Large", "LARGE"), ("Mode_Easy", "EASY"), ("Mode_Hard", "HARD"),
                       ("Sound_On", "ON"), ("Sound_Off", "OFF"), ("Game_Clear", "CLEAR"), ("Game_Hint", "HINT"),
                       ("Game_Solve", "SOLVE"), ("Game_Exit", "EXIT")):
        p[name] = lambda t=text: option(t)
    for name, text in (("Size_Heading", "SIZE"), ("Mode_Heading", "MODE"), ("Sound_Heading", "SOUND")):
        p[name] = lambda t=text: word(t, YELLOW)
    for i in range(7):                              # H O O R A Y !
        p[f"Hooray_{i:02d}"] = lambda i=i: recolour(old(f"Titles/Hooray_{i:02d}.png"),
                                                    lambda x, y, v: [BLACK, DKRED, ORANGE, YELLOW][v])
    for board, cell in (("Small", 18), ("Medium", 13), ("Large", 10)):
        for way, across in (("H", True), ("V", False)):
            for kind in ("MinusPlus", "PlusMinus", "Neutral", "Blank"):
                p[f"Tile_{board}_{way}_{kind}"] = lambda c=cell, a=across, k=kind: beside(tile(c, a, k, False), tile(c, a, k, True))
        p[f"Cursor_{board}_X"] = lambda c=cell: canvas(c - 1, 1, YELLOW)
        p[f"Cursor_{board}_Y"] = lambda c=cell: canvas(1, c - 1, YELLOW)
    return p


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    im.putpalette([v for c in PAL for v in c])
    im.putdata([c for row in px for c in row])
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    args = sys.argv[1:]
    force = "--force" in args
    names = [a.removesuffix(".png") for a in args if a != "--force"]
    pics = pictures()
    unknown = [n for n in names if n not in pics]
    if unknown:
        sys.exit("not a picture this makes: " + ", ".join(unknown))
    ART.mkdir(exist_ok=True)
    made = kept = 0
    for name, make in pics.items():
        if names and name not in names:
            continue
        if (ART / f"{name}.png").exists() and not force and name not in names:
            kept += 1
            continue
        save(name, make())
        made += 1
    print(f"made {made} PNGs in art/; left {kept} as they were")


if __name__ == "__main__":
    main()
