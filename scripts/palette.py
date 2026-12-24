"""Magnets' colours: the one place they are defined for the scripts.

The Arduboy original had four greys. These are new: red for a plus, blue for
a minus, each in dark, middle and light. Every one is exact in RGB444, the
12-bit colour the CHGame screen shows (each channel a multiple of 17), so a
colour picked from the swatches (art/palette/Magnets.clr) is the colour on
the screen. 15 is "clear": the sprites never draw it.

If you change GAME, change Palettes::Game in src/utils/Palettes.h to match,
then run:

    python3 scripts/make_art.py         (the sprites)
    python3 scripts/make_swatches.py    (the swatch files)
"""

# (name, (r, g, b)), by palette index.
GAME = [
    ("black",       (0x00, 0x00, 0x00)),    #  0  outlines
    ("night",       (0x11, 0x11, 0x33)),    #  1  the background
    ("navy",        (0x22, 0x22, 0x55)),    #  2  the menu strip, empty slots
    ("slate",       (0x44, 0x44, 0x66)),    #  3  a neutral tile's shadow
    ("steel",       (0x88, 0x88, 0xAA)),    #  4  a neutral tile, unlit words, numbers not yet right
    ("silver",      (0xBB, 0xBB, 0xCC)),    #  5  a neutral tile's light edge
    ("white",       (0xFF, 0xFF, 0xFF)),    #  6  + and -, lit words
    ("dark red",    (0x88, 0x11, 0x11)),    #  7
    ("red",         (0xEE, 0x22, 0x33)),    #  8  plus
    ("pink",        (0xFF, 0x88, 0x88)),    #  9
    ("dark blue",   (0x00, 0x22, 0x88)),    # 10
    ("blue",        (0x11, 0x66, 0xDD)),    # 11  minus
    ("sky",         (0x77, 0xCC, 0xFF)),    # 12
    ("yellow",      (0xFF, 0xDD, 0x33)),    # 13  the cursor, HOORAY!
    ("orange",      (0xFF, 0x88, 0x22)),    # 14  HOORAY!'s shading
    ("clear",       (0xFF, 0x00, 0xFF)),    # 15  see-through: never drawn
]

# The splash screen's own colours (Press Play On Tape's splash, Regicide's),
# loaded while it shows: Palettes::Splash.
SPLASH = [
    ("black",       (0, 0, 0)),
    ("white",       (255, 255, 255)),
    ("blue",        (0, 0, 255)),
    ("light blue",  (37, 155, 255)),
    ("red",         (251, 0, 61)),
    ("orange",      (253, 146, 9)),
    ("yellow",      (255, 255, 10)),
    ("dark green",  (15, 119, 64)),
] + [("", (0, 0, 0))] * 7 + [("clear", (255, 0, 255))]

PAL = [c for _, c in GAME]
SPLASH_PAL = [c for _, c in SPLASH]

CLEAR = 15
