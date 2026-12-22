#pragma once
#include <imgui.h>

namespace Ui {

inline ImVec4 RGB(int r, int g, int b, int a = 255) {
    return ImVec4(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
}

struct Palette {
    ImVec4 bg      = RGB(8, 12, 22);
    ImVec4 panel   = RGB(14, 20, 34);
    ImVec4 side    = RGB(10, 16, 28);
    ImVec4 accent  = RGB(30, 58, 138);
    ImVec4 accent2 = RGB(45, 78, 168);
    ImVec4 text    = RGB(205, 215, 235);
    ImVec4 muted   = RGB(95, 110, 135);
    ImVec4 stroke  = RGB(28, 40, 62);
    ImVec4 danger  = RGB(190, 50, 50);
    ImVec4 off     = RGB(24, 32, 48);
};
inline Palette P;

inline ImVec4 FovColors[] = {
    RGB(220, 50, 50),    // red
    RGB(220, 200, 60),   // yellow
    RGB(70, 190, 90),    // green
    RGB(40, 80, 180),    // dark blue
    RGB(20, 20, 25),     // black
    RGB(140, 70, 200),   // purple
};

enum Page { DASHBOARD, AIMBOT, ESP };

struct State {
    Page page = DASHBOARD;
    bool minimized = false;
    bool destroyed = false;
    bool waitingKey = false;
    float mainX = 500, mainY = 300;
    float floatX = 20, floatY = 220;
};
inline State S;

void ApplyPalette();
void Render();

} // namespace Ui
