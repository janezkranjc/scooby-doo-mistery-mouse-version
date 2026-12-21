#include "layout.h"
#include "core/machine.h"
#include "game/addr.h"
#include "game/interrupts.h"
#include <algorithm>

namespace layout {

namespace {

// The parts of the panel that are shown side by side, as pixel spans of
// each half's 256-pixel view: the verbs, and the inventory with its arrows.
struct Span { int half, x0, x1; };
constexpr Span kSpans[2] = {{0, 2 * 8, 27 * 8}, {1, (38 - 32) * 8, (61 - 32) * 8}};
static_assert((kSpans[0].x1 - kSpans[0].x0 + kSpans[1].x1 - kSpans[1].x0) * kPanelScale == kWidth,
              "the two spans fill the width");

// Puts `n` pixels of `src` at x of canvas row `y`, each as a `scale` square.
void putScaled(Canvas& c, int y, int x, const uint16_t* src, int n, int scale) {
    for (int dy = 0; dy < scale; dy++) {
        uint16_t* row = &c.px[size_t(y + dy) * kStride + size_t(x)];
        for (int i = 0; i < n; i++)
            for (int dx = 0; dx < scale; dx++) row[i * scale + dx] = src[i];
    }
}

// Whether the panel shows one half alone when `scroll` is in use. The
// arena's bars use the whole width of the half in view. Text does too, and
// in this layout it is always put in the left half (ui.cpp), so the panel
// it replaces comes back as soon as the game scrolls away from it.
bool wholeHalf(uint16_t scroll) {
    if (BTST(0xFF09EA, 0)) return true;
    return (BTST(0xFF09DE, 2) || BTST(0xFF2A00, 1)) && (scroll & 0x1FF) == 0;
}

}  // namespace

void render(Canvas& c, bool wide) {
    Vdp& v = M.vdp;
    uint16_t line[Vdp::kMaxWidth];
    if (!wide || R32(HBlankHandler) != irq::HblSplit || v.width() != 256) {
        c.wide = false;
        c.w = v.width();
        c.h = Vdp::kHeight;
        for (int y = 0; y < Vdp::kHeight; y++) {
            irq::beforeLine(y);
            v.renderLine(y, &c.px[size_t(y) * kStride]);
        }
        return;
    }
    c.wide = true;
    c.w = kWidth;
    c.h = kHeight;
    for (int y = 0; y < kSceneLines; y++) {
        irq::beforeLine(y);
        v.renderLine(y, line);
        putScaled(c, y * kSceneScale, 0, line, 256, kSceneScale);
    }
    if (!irq::panelSplit()) {   // interrupts masked: the original would show the room's planes here
        for (int y = kPanelTop; y < kHeight; y++) std::fill_n(&c.px[size_t(y) * kStride], kWidth, uint16_t(0));
        return;
    }
    irq::beforeLine(kSceneLines);
    const uint16_t keepA = v.vramWord(0xDC00), keepB = v.vramWord(0xDC02);
    // A slide is shown as where it ends: it would show the swap button this
    // layout leaves out.
    const uint16_t scroll = RS8(0xFF0ACB) >= 0 ? (BTST(EngineFlags, 4) ? 0 : 0xFF00) : keepA;
    c.oneHalf = wholeHalf(scroll);
    c.shownHalf = (scroll & 0x1FF) ? 1 : 0;
    if (c.oneHalf) {
        // The half, centred. The margins repeat its outer columns of cells,
        // which are background, as drawn without the sprites.
        const int left = (kWidth - 256 * kPanelScale) / 2, cell = 8 * kPanelScale;
        uint16_t bare[Vdp::kMaxWidth];
        v.vramPoke(0xDC00, scroll);
        v.vramPoke(0xDC02, scroll);
        for (int y = kSceneLines; y < Vdp::kHeight; y++) {
            v.spritesOff = true;
            v.renderLine(y, bare);
            v.spritesOff = scroll != keepA;
            v.renderLine(y, line);
            const int cy = kPanelTop + (y - kSceneLines) * kPanelScale;
            putScaled(c, cy, left, line, 256, kPanelScale);
            for (int dy = 0; dy < kPanelScale; dy++) {
                uint16_t* row = &c.px[size_t(cy + dy) * kStride];
                for (int x = 0; x < left; x++) {
                    row[left - 1 - x] = bare[(cell - 1 - x % cell) / kPanelScale];
                    row[kWidth - left + x] = bare[256 - 8 + (x % cell) / kPanelScale];
                }
            }
        }
        v.vramPoke(0xDC00, keepA);
        v.vramPoke(0xDC02, keepB);
        v.spritesOff = false;
        return;
    }
    // Each half is drawn with its own scroll: 0 for the verbs and -256 for
    // the inventory. Sprites (the cell highlight) belong to the half the
    // game has scrolled in, and while it slides to neither.
    int x = 0;
    for (const Span& s : kSpans) {
        const uint16_t scroll = s.half ? 0xFF00 : 0;
        v.vramPoke(0xDC00, scroll);
        v.vramPoke(0xDC02, scroll);
        v.spritesOff = ((keepA ^ scroll) & 0x1FF) != 0;
        v.noLeftBlank = s.half == 1;
        for (int y = kSceneLines; y < Vdp::kHeight; y++) {
            v.renderLine(y, line);
            putScaled(c, kPanelTop + (y - kSceneLines) * kPanelScale, x, line + s.x0, s.x1 - s.x0, kPanelScale);
        }
        x += (s.x1 - s.x0) * kPanelScale;
    }
    v.vramPoke(0xDC00, keepA);
    v.vramPoke(0xDC02, keepB);
    v.spritesOff = false;
    v.noLeftBlank = false;
}

GamePoint toGame(const Canvas& c, int cx, int cy, int lastHalf) {
    if (!c.wide) return {cx, cy, lastHalf};
    if (cy < kPanelTop) return {cx / kSceneScale, cy / kSceneScale, lastHalf};
    const int gy = kSceneLines + (cy - kPanelTop) / kPanelScale;
    if (c.oneHalf) {
        const int gx = (cx - (kWidth - 256 * kPanelScale) / 2) / kPanelScale;
        return {std::clamp(gx, 0, 255), gy, c.shownHalf};
    }
    int x = 0;
    for (const Span& s : kSpans) {
        const int w = (s.x1 - s.x0) * kPanelScale;
        if (cx < x + w || &s == &kSpans[1]) return {s.x0 + (cx - x) / kPanelScale, gy, s.half};
        x += w;
    }
    return {cx, gy, lastHalf};
}

void drawPointer(Canvas& c, int cx, int cy) {
    if (!c.wide || !M.pointerShown) return;
    // On the pixel grid of what it is over, at its size.
    const int scale = cy < kPanelTop ? kSceneScale : kPanelScale;
    const int x = cx - cx % scale, y = cy - (cy - (cy < kPanelTop ? 0 : kPanelTop)) % scale;
    M.vdp.drawSprite(c.px.data(), kStride, c.w, c.h, x - 8 * scale, y - 8 * scale, M.pointerTile, 2, 2, scale);
}

}  // namespace layout
