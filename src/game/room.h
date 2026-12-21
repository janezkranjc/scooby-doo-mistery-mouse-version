// Room loading, entry scripts, collision, object patches and scrolling.
#pragma once
#include "../core/types.h"
#include <vector>

namespace room {

void enter();          // 0x2138: load the room in 0xFF06AC and run its entry script
void enterAndShow();   // 0x2196: enter, then fade in
void show();           // 0x219A: fade in and run the after-entry script
void load();           // 0x758A
void restorePanel();   // 0x7950: redraw both planes from the room maps
void resetActors();    // 0x7A8C
void objectPass();     // 0x7C04: per-frame object timers and redraws
void scrollUpdates();  // dispatches 0xFC3A / 0xFD5E / 0xFE74 / 0xFF68 from 0xFF0AB3

// Hotspot rectangles in cells, as pointing and walk-on checks see them.
struct Cells { s16 x, y, w, h; };
Cells hotspotCells(u16 index);
bool inHotspot(u16 index, s16 col, s16 row);

// Collision. Both test one pixel against the room's collision map.
bool blockedProbe();                 // 0x7476: point at 0xFF064A / 0xFF064E
bool blockedTrial(u16 maxX, u16 maxY);   // 0x73D6: point at 0xFF0642 / 0xFF0646, with bounds

// The room's free floor split into 4-connected areas, as pad walking sees
// it (the collision test and bounds of 0x73D6). area[] holds an area number
// per pixel, -1 where blocked; size[] the pixel count of each area.
struct FloorAreas {
    int w = 0, h = 0;
    std::vector<int> area;
    std::vector<int> size;
    int at(int x, int y) const { return x >= 0 && y >= 0 && x < w && y < h ? area[size_t(y) * w + x] : -1; }
};
FloorAreas floorAreas();
int mainFloor(const FloorAreas& f);

// Additions: some verbs walk the lead to a spot outside the floor's outline
// (to look at a picture on a wall, say), and from there walking cannot bring
// him back in. leadOffFloor says whether he stands outside it and gives the
// nearest floor spot; putBackOnFloor puts him there at once, with the camera
// (used after loading a saved game). The companion's walks ignore the
// outline, so it finds its own way back.
bool leadOffFloor(int& x, int& y);
bool putBackOnFloor();

}  // namespace room
