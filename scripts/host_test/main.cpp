// Plays Magnets on this computer (not the board), pressing the game's own
// buttons: every screen, each size and level, wrong moves, hints, the menu,
// puzzles solved, and the save read back as if the game had been turned off
// and on. It also makes thousands of puzzles and checks each against the
// rules, worked out here afresh. It saves a frame of each step to shots/
// (run.sh), and stops on any undefined behaviour (UBSan) or a sprite drawn
// out of shape.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <set>
#include "CHGame.h"
#include "src/Magnets.h"
#include "src/utils/Palettes.h"
#include "src/utils/Puzzles.h"
#include "src/utils/Utils.h"

HostChGame chgame;
uint32_t hostMicros = 0;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount[16] = {}, audio::melodies = 0, audio::leds = 0; bool audio::on_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;

static Magnets *magnets;
static Cookie *cookie;

static void fail(const char *what) { fprintf(stderr, "FAILED at frame %u: %s\n", chgame.frameCount, what); exit(1); }
static void expect(bool ok, const char *what) { if (!ok) fail(what); }

// --- the framebuffer --------------------------------------------------------------

static int clipX0 = 0, clipY0 = 0, clipX1 = GFX_W, clipY1 = GFX_H;
void gfx_setClip(int x, int y, int w, int h) { clipX0 = x; clipY0 = y; clipX1 = x + w; clipY1 = y + h; }
void gfx_resetClip() { gfx_setClip(0, 0, GFX_W, GFX_H); }

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < clipX0 || y < clipY0 || x >= clipX1 || y >= clipY1) return;
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;     // the waves and HOORAY! run off it
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { for (int y = 0; y < GFX_H; y++) for (int x = 0; x < GFX_W; x++) gfx_pixel(x, y, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) gfx_pixel(x + i, y + j, c); }
void gfx_hline(int x, int y, int w, uint8_t c) { gfx_fillRect(x, y, w, 1, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { gfx_fillRect(x, y, 1, h, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) {
    gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c);
}
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flip) {
    if (!spr) fail("a null sprite");
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int xx = (flip & SPR_FLIP_H) ? x + w - 1 - (col + i) : x + col + i;
                gfx_pixel(xx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static std::string shotDir = "shots";
static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    std::string path = shotDir + "/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %7u  %s\n", chgame.frameCount, name.c_str());
}

// --- a frame, as Magnets_CH.ino's loop() runs it -----------------------------------

static void frame(uint8_t buttons = 0) {
    chgame.setButtons(buttons);
    cookie->flush();
    magnets->loop();
    chgame.frameCount++;
    hostMicros += 19231;
}
static void press(uint8_t b) { frame(b); frame(0); }
static void wait(int n) { while (n-- > 0) frame(0); }
static GameState state() { return magnets->getState(); }
static Game &game() { return magnets->getGame(); }

static void boot() {
    delete magnets; delete cookie;
    magnets = new Magnets(); cookie = new Cookie();
    pal::init(Palettes::Splash);
    cookie->load();
    magnets->setup(cookie);
    frame();
}
static void toTitle() { wait(40); press(A_BUTTON); expect(state() == GameState::Title_Play, "the splash did not lead to the title"); }

// --- the rules, afresh ---------------------------------------------------------------

static int pole(uint8_t t) {        // +1, -1, 0
    switch (t) { case 2: case 4: case 12: case 22: return 1; case 1: case 3: case 11: case 21: return -1; }
    return 0;
}
static bool blank(uint8_t t) { return t == 51 || t == 52 || t == 61 || t == 62; }
static void partner(uint8_t t, int &dx, int &dy) {
    dx = dy = 0;
    switch (t) {
        case 51: case 1: case 4: case 31: dx = 1; return;
        case 52: case 2: case 3: case 32: dx = -1; return;
        case 61: case 11: case 22: case 41: dy = 1; return;
        case 62: case 12: case 21: case 42: dy = -1; return;
    }
    fail("a cell with no tile in it");
}
// Tiles whole, no like poles touching; no blanks if it is to be complete.
static bool legal(const Game &g, const Game::Grid &a, bool complete) {
    int w = g.getWidth(), h = g.getHeight();
    for (int y = 1; y <= h; y++) for (int x = 1; x <= w; x++) {
        int dx, dy; partner(a[y][x], dx, dy);
        int px = x + dx, py = y + dy, bx, by;
        if (px < 1 || py < 1 || px > w || py > h) return false;
        partner(a[py][px], bx, by);
        if (bx != -dx || by != -dy || pole(a[py][px]) != -pole(a[y][x])) return false;
        if (complete && blank(a[y][x])) return false;
        if (pole(a[y][x]) && ((x < w && pole(a[y][x + 1]) == pole(a[y][x])) || (y < h && pole(a[y + 1][x]) == pole(a[y][x])))) return false;
    }
    return true;
}
static bool numbersMatch(const Game &g, const Game::Grid &a, const Game::Grid &want) {
    int w = g.getWidth(), h = g.getHeight();
    auto ok = [](int n, int v) { return v == 255 || v == n; };
    for (int y = 1; y <= h; y++) { int p = 0, m = 0; for (int x = 1; x <= w; x++) { p += pole(a[y][x]) > 0; m += pole(a[y][x]) < 0; } if (!ok(p, want[y][0]) || !ok(m, want[y][w + 1])) return false; }
    for (int x = 1; x <= w; x++) { int p = 0, m = 0; for (int y = 1; y <= h; y++) { p += pole(a[y][x]) > 0; m += pole(a[y][x]) < 0; } if (!ok(p, want[0][x]) || !ok(m, want[h + 1][x])) return false; }
    return true;
}
static bool solved(const Game &g) { return legal(g, g.puzzle, true) && numbersMatch(g, g.puzzle, g.solution); }

// --- playing ---------------------------------------------------------------------------

static void moveTo(int x, int y) {
    while (game().getX() != x) press(game().getX() < x ? RIGHT_BUTTON : LEFT_BUTTON);
    while (game().getY() != y) press(game().getY() < y ? DOWN_BUTTON : UP_BUTTON);
}
static void choose(GameState want) {
    if (state() == GameState::Play) press(START_BUTTON);
    while (state() != want) press(state() < want ? RIGHT_BUTTON : LEFT_BUTTON);
}
static const char *SIZES[] = { "Small", "Medium", "Large" }, *LEVELS[] = { "Easy", "Hard" };

static void startGame(int size, int level, bool shots) {
    expect(state() == GameState::Title_Play, "not at the title");
    press(A_BUTTON); expect(state() == GameState::Title_SelectSize, "no sizes");
    for (int i = 0; i < 3; i++) press(UP_BUTTON);
    for (int i = 0; i < size; i++) press(DOWN_BUTTON);
    expect((int)game().getGameSize() == size, "the wrong size");
    if (shots) shot(std::string("04_Size_") + SIZES[size]);
    press(A_BUTTON); expect(state() == GameState::Title_SelectHardness, "no levels");
    press(level ? DOWN_BUTTON : UP_BUTTON);
    if (shots) shot(std::string("05_Mode_") + LEVELS[level]);
    press(A_BUTTON); expect(state() == GameState::Play, "no game");
}

// Fill the board in as the solution, with the game's own buttons, up to (not) the last tile.
static void playSolution(const std::string &tag) {
    Game &g = game();
    int tiles = 0, total = g.getWidth() * g.getHeight() / 2 + (g.getWidth() * g.getHeight() % 2);
    for (int y = 1; y <= g.getHeight(); y++) for (int x = 1; x <= g.getWidth(); x++) {
        if (!Game::isStart(g.puzzle[y][x])) continue;
        // Alternate between the tile's two halves: either works.
        int cx = x, cy = y;
        if (tiles & 1) { if (Game::isAcross(g.puzzle[y][x])) cx++; else cy++; }
        moveTo(cx, cy);
        for (int tries = 0; g.puzzle[y][x] != g.solution[y][x]; tries++) {
            expect(tries < 4, "the buttons cannot make a tile");
            expect(state() == GameState::Play, "the game ended before it was solved");
            press(Game::kindOf(g.solution[y][x]) == TileKind::Neutral ? B_BUTTON : A_BUTTON);
            expect((state() == GameState::Play_Hooray) == solved(g), "HOORAY! and the rules do not agree");
        }
        if (++tiles == total / 2) shot("10_Play_" + tag);
        if (state() == GameState::Play_Hooray) break;       // another solution, in hard
    }
    expect(state() == GameState::Play_Hooray, "solved, but no HOORAY!");
}

int main(int argc, char **argv) {
    if (argc > 1) shotDir = argv[1];

    boot();
    shot("01_Splash_0"); for (int i = 1; i < 4; i++) { while (chgame.frameCount % 84 != 21 * i + 5) frame(); shot("01_Splash_" + std::to_string(i)); }
    press(A_BUTTON); expect(state() == GameState::Title_Play, "the splash did not lead to the title");
    wait(10); shot("02_Title_Start"); wait(45); shot("02_Title_Rising"); wait(200); shot("02_Title");

    // OPTIONS: the sound off, kept, and back on.
    press(DOWN_BUTTON); shot("03_Title_Options"); press(A_BUTTON); expect(state() == GameState::Title_Sound_On, "no sound options"); shot("03_Sound_On");
    press(DOWN_BUTTON); press(A_BUTTON); shot("03_Sound_Off"); press(B_BUTTON); wait(2);
    expect(!audio::on_ && save::stores == 1, "the sound was not turned off and saved");
    boot(); expect(!audio::on_, "the sound came back on"); toTitle();
    press(DOWN_BUTTON); press(A_BUTTON); expect(state() == GameState::Title_Sound_Off, "options open in the wrong place");
    press(UP_BUTTON); press(A_BUTTON); press(B_BUTTON); press(UP_BUTTON); wait(2); expect(audio::on_, "the sound stayed off");

    // Every size and level, played with the buttons.
    for (int size = 0; size < 3; size++) for (int level = 0; level < 2; level++) {
        std::string tag = std::string(SIZES[size]) + "_" + LEVELS[level];
        startGame(size, level, true); wait(3);
        Game &g = game(); int w = g.getWidth(), h = g.getHeight();
        shot("10_New_" + tag);

        // The cursor to every corner; the last row leads on to the menu.
        moveTo(w, h); wait(2); shot("11_Corner_" + tag);
        press(DOWN_BUTTON); expect(state() == GameState::Play_Menu_Clear, "down from the last row is not the menu");
        press(UP_BUTTON); expect(state() == GameState::Play && g.getY() == h, "up from the menu is not the board");
        moveTo(1, 1); for (int i = 0; i < 40; i++) frame(DOWN_BUTTON); expect(state() == GameState::Play, "holding down ran into the menu"); frame(); moveTo(1, 1);
        for (int i = 0; i < 200; i++) frame(DOWN_BUTTON); expect(state() == GameState::Play && g.getY() == h, "holding down ran into the menu"); frame();

        // Two like poles together: said to be wrong.
        g.clearPuzzle(); moveTo(1, 1);
        int bad = audio::sfxCount[2], leds = audio::leds;
        for (int y = 1; y <= h && audio::sfxCount[2] == bad; y++) for (int x = 1; x <= w && audio::sfxCount[2] == bad; x++) if (Game::isStart(g.puzzle[y][x])) { moveTo(x, y); press(A_BUTTON); }
        expect(audio::sfxCount[2] == bad + 1 && audio::leds == leds + 1 && !legal(g, g.puzzle, false), "no warning of like poles");

        // Hints: first the tiles that are wrong, then new ones, to the end.
        choose(GameState::Play_Menu_Clear); press(A_BUTTON); expect(state() == GameState::Play && !memcmp(g.puzzle[1] + 1, g.reset[1] + 1, w), "not cleared");
        moveTo(1, 1); while (g.puzzle[1][1] == g.solution[1][1] || blank(g.puzzle[1][1])) press(blank(g.puzzle[1][1]) ? A_BUTTON : B_BUTTON);
        choose(GameState::Play_Menu_Hint); shot("12_Menu_" + tag); press(A_BUTTON);
        expect(state() == GameState::Play_Hint && magnets->getHint().hintType == HintType::InvalidTile, "a wrong tile was not found"); shot("13_Hint_Incorrect_" + tag);
        wait(100); expect(state() == GameState::Play, "the hint did not go away");
        g.clearPuzzle(); moveTo(1, 1);
        for (int i = 0; state() != GameState::Play_Hooray; i++) {
            expect(i <= w * h / 2, "hints never finish the puzzle");
            choose(GameState::Play_Menu_Hint); press(A_BUTTON);
            if (i == 0) { expect(magnets->getHint().hintType == HintType::TileAdded, "no tile added"); shot("13_Hint_Added_" + tag); }
            if (state() == GameState::Play_Hint) press(B_BUTTON);
        }
        expect(solved(g), "HOORAY! for a puzzle not solved");
        wait(24); shot("20_Hooray_Falling_" + tag); wait(120); shot("20_Hooray_" + tag);
        press(A_BUTTON); expect(state() == GameState::Title_Play, "HOORAY! did not lead to the title");

        startGame(size, level, false); playSolution(tag); wait(150); press(B_BUTTON);
        expect(state() == GameState::Title_Play, "HOORAY! did not lead to the title");

        // Solve, a hint with nothing left to add, and out.
        startGame(size, level, false); choose(GameState::Play_Menu_Solve); press(A_BUTTON);
        expect(solved(g), "SOLVE did not"); shot("14_Solved_" + tag);
        choose(GameState::Play_Menu_Exit); shot("15_Exit_" + tag); press(A_BUTTON); expect(state() == GameState::Title_Play, "EXIT did not");
    }

    // The size and level last played, after turning it off and on.
    boot(); expect(game().getGameSize() == GameSize::Large && game().getGameLevel() == GameLevel::Hard, "the size and level were not kept");

    // Thousands of puzzles, each by the rules; and spoilt ones never pass.
    static Game g; long made = 0, neutral = 0, tiles = 0, spoilt = 0;
    for (int size = 0; size < 3; size++) for (int level = 0; level < 2; level++) for (int n = 0; n < 5000; n++) {
        g.setGameSize((GameSize)size); g.setGameLevel((GameLevel)level); g.setup(); g.loadPuzzle(); made++;
        int w = g.getWidth(), h = g.getHeight(), hidden = 0;
        expect(legal(g, g.solution, true) && numbersMatch(g, g.solution, g.solution), "a puzzle that breaks the rules");
        for (int x = 1; x <= w; x++) hidden += (g.solution[0][x] == 255) + (g.solution[h + 1][x] == 255);
        for (int y = 1; y <= h; y++) hidden += (g.solution[y][0] == 255) + (g.solution[y][w + 1] == 255);
        expect(hidden == (level ? (w / 2 + h / 2) * 2 : 0), "the wrong count of hidden numbers");
        for (int y = 1; y <= h; y++) for (int x = 1; x <= w; x++) { tiles++; neutral += !pole(g.solution[y][x]); }
        expect(!g.isGameComplete(), "a blank board is complete");
        g.copy_SolutionToPuzzle(); expect(g.isGameComplete(), "the solution is not a solution");
        for (int k = 0; k < 6; k++) {
            g.setX(rand() % w + 1); g.setY(rand() % h + 1); g.setTile((TileKind)(rand() % 4));
            expect(g.isGameComplete() == solved(g), "isGameComplete() and the rules do not agree"); spoilt += !solved(g);
        }
    }
    printf("%ld puzzles made, all by the rules; %ld%% of their cells neutral; %ld spoilt boards, none passed\n", made, neutral * 100 / tiles, spoilt);
    printf("all passed: %u frames, %d saves\n", chgame.frameCount, save::stores);
    return 0;
}
