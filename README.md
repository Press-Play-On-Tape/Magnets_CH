# Magnets for CHGame

Fill every slot on the board with a magnet or a neutral tile. The red numbers (top and left) count the + poles in each column and row, and the blue numbers (bottom and right) count the − poles. No two like poles may touch, except corner to corner. A number is grey until your count matches it.

There are three boards, small (6 × 5), medium (8 × 7) and large (10 × 9). On hard, half of the numbers are hidden.

This is Press Play On Tape's Magnets for the Arduboy FX, ported to CHGame. The Arduboy project is kept, untouched, in [original/](original/). The splash screen is Regicide's.

## Controls

| Button | Menus | Puzzle | The strip at the bottom |
|---|---|---|---|
| D-pad | Up / down: choose | Move. Down from the last row goes to the strip | Left / right: choose. Up: back to the board |
| A | Choose | − +, then + −, then empty | Choose |
| B | Back | Neutral tile, or empty again | Back to the board |
| START or SELECT | | Go to the strip | Back to the board |
| START, held 3 s | Back to the CHGame menu | Same | Same |

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data and the game:

```
python3 scripts/make_art.py
sh scripts/build.sh
```

`make_art.py` writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every sprite, 4×) so you can check the result. Don't edit `sheet.png`: it is not read.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** 16, in [art/palette/Magnets.clr](art/palette/) for the Mac colour picker (Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`). `Magnets.ase` and `.gpl` are the same for other paint programs. `Magnets_Splash.*` hold the splash's colours. Any other colour becomes the nearest of the 16.
- **Changing the colours themselves:** they are in two places that must agree, `GAME` in [scripts/palette.py](scripts/palette.py) and `Palettes::Game` in [src/utils/Palettes.h](src/utils/Palettes.h). `make_art.py` stops if they don't. Then run `python3 scripts/make_swatches.py` to remake the swatch files.
- **Tiles:** `Tile_<board>_<H or V>_<kind>`. Each PNG is two frames side by side, the tile and the tile with the cursor on it (they flash between the two).
- **Words:** two frames too, not chosen and chosen. The `*_Heading` and `Hint_*` are single pictures.
- **Numbers:** `Numbers_Plus` and `Numbers_Minus` (count right) and `Numbers_Wait` (not yet), 0 to 9, each 5 × 7.
- **Positions:** all under `Layout` in [src/utils/Constants.h](src/utils/Constants.h).

`scripts/convert_arduboy_art.py` made the first PNGs. It never overwrites one already in `art/` unless you name it or pass `--force`, so your edits are safe.

### From 128 × 64 to 128 × 128

Nothing was scaled. MAGNETS, HOORAY! and the waves are the original's, pixel for pixel, in colour. The tiles were drawn again for cells of 18, 13 and 10 pixels (they were 9 or 6), so every board fills the screen and is all in view. That leaves no need to scroll, or for the TILE SIZE option, so OPTIONS is now the sound. The menu beside the board is a strip under it, and the waves beside the board have gone.

## Sound

The original was silent, and lit its LED green or red to say whether a magnet fits. CHGame has no coloured LED, so there are short sounds instead, and the status LED blinks for a magnet that touches a like pole. A short tune plays with HOORAY! They are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Put right from the Arduboy version

- **Making a puzzle** could put like poles together in the solution (in about 1 in 5 small and medium puzzles, and half of the large ones), so the numbers might have no answer and SOLVE's board did not count as solved. Every puzzle now has a proper solution, with the same share of neutral tiles as before (`Fill_Neutral` in Constants.h).
- **Finishing a puzzle** did not check the numbers along the bottom, or like poles touching at the second halves of two tiles.
- **Turning the layouts** left to right and upside down had no effect on the board played. It now gives four boards from each of the 12 layouts a size.
- **A hint** that filled the last slot did not end the game, and a hint with nothing left to add showed whatever was in memory.

A hint compares the board with the solution the puzzle was made from. If a puzzle has more than one answer, which is likelier on hard, it can call a magnet incorrect that would also work. The original did the same. Any proper answer wins.

## Building

Open `Magnets_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
python3 scripts/make_chgame.py # packs both into build/Magnets_CH.chgame, for the SD card menu
```

The game uses about 34 KB of the 50.9 KB of flash and 12.4 KB of the 18.4 KB of RAM. The menu picture, `docs/cart.png`, is the title screen, made by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library, pressing the game's own buttons: every screen, size and level, wrong moves, hints, the menu, and the save read back as if the game had been turned off and on. It also makes 30,000 puzzles and checks each against the rules. It saves a frame of each step to `scripts/host_test/shots/`.
