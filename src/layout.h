// Side-by-side panel layout, an addition. The console shows a 256-pixel
// window onto a 512-pixel panel and slides it between the verbs and the
// inventory. Here the room view above the panel is shown at three times its
// size and the panel under it at twice its size, both pixel for pixel, with
// the verbs and the inventory side by side as in the point-and-click
// adventures of the time. The swap button between them is left out.
//
//   0..503    the room, lines 0-167 at 3x
//   504..615  the panel, lines 168-223 at 2x: panel columns 2-26 (the
//             verbs) in x 0-399, columns 38-60 (the inventory and its page
//             arrows) in x 400-767
//
// Conversations, text boxes and the arena's energy bars use the whole
// width of one half, so while one of them is up the panel shows that half
// alone, at 2x and centred, the way the game scrolls it.
//
// Screens without the panel (title, menus, cutscenes) are shown as the
// console draws them.
#pragma once
#include <cstdint>
#include <vector>

namespace layout {

constexpr int kSceneLines = 168;                          // above the panel split
constexpr int kPanelLines = 56;
constexpr int kSceneScale = 3, kPanelScale = 2;
constexpr int kWidth = 256 * kSceneScale;                 // 768
constexpr int kPanelTop = kSceneLines * kSceneScale;      // 504
constexpr int kHeight = kPanelTop + kPanelLines * kPanelScale;   // 616
constexpr int kStride = kWidth, kMaxHeight = kHeight;     // room for any picture

struct Canvas {
    int w = 256, h = 224;   // the part of `px` this frame uses
    bool wide = false;      // this frame is in the side-by-side layout
    bool oneHalf = false;   // its panel shows one half alone (text, the arena)
    int shownHalf = 0;      // that half, 0 verbs or 1 inventory
    std::vector<uint16_t> px = std::vector<uint16_t>(size_t(kStride) * kMaxHeight);   // 9-bit colour
};

// Renders the frame the game has just finished, in place of
// Vdp::renderFrame. With `wide`, a frame with the panel comes out side by side.
void render(Canvas& c, bool wide);

// A position in the picture as a game pixel, and the panel half it is over.
struct GamePoint { int x, y, half; };
GamePoint toGame(const Canvas& c, int cx, int cy, int lastHalf);

// Draws the mouse arrow with its centre at picture position (cx, cy), when
// the game asks for it (Machine::pointerShown) and the frame is side by side.
void drawPointer(Canvas& c, int cx, int cy);

}  // namespace layout
