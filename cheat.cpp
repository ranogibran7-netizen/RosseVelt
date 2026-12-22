#include "cheat.hpp"
#include <cstdio>
#include <vector>
#include <string>
#include <cmath>

namespace Cheat {

struct Target {
    std::string name;
    ImVec2      screenPos;
    float       distance;
    bool        alive;
};

static std::vector<Target> g_targets;

void Init() {
    // FILL: Hyperion bypass + read memory (RobloxPlayerBeta.exe)
    // Tanpa bypass, g_targets tetap kosong -> aimbot cuma gerak via SendInput
    // tanpa target real; ESP bakal kosong juga.
}

void Tick() {
    // Wait-for-key (keybind rebind)
    if (Ui_waitingKey_hook()) { /* handled in main? see note */ }

    // Toggle aimbot via keybind (key-down edge)
    static bool wasDown = false;
    bool down = (GetAsyncKeyState(Cfg.aimKey) & 0x8000) != 0;
    if (down && !wasDown) Cfg.aimbot = !Cfg.aimbot;
    wasDown = down;

    // FILL: baca target dari memori Roblox
    // for each player:
    //   head = player.head.position
    //   screenPos = world_to_screen(head)
    //   g_targets.push_back({ player.name, screenPos, dist, alive });

    if (Cfg.aimbot && !g_targets.empty()) {
        ImVec2 center(ImGui::GetIO().DisplaySize.x / 2,
                      ImGui::GetIO().DisplaySize.y / 2);
        Target* best = nullptr;
        float bestD = (float)Cfg.fov;
        for (auto& t : g_targets) {
            if (!t.alive) continue;
            float dx = t.screenPos.x - center.x;
            float dy = t.screenPos.y - center.y;
            float d  = sqrtf(dx*dx + dy*dy);
            if (d < bestD) { bestD = d; best = &t; }
        }
        if (best) {
            float dx = (best->screenPos.x - center.x) * 0.30f;
            float dy = (best->screenPos.y - center.y) * 0.30f;
            INPUT in = {};
            in.type = INPUT_MOUSE;
            in.mi.dx = (LONG)dx;
            in.mi.dy = (LONG)dy;
            in.mi.dwFlags = MOUSEEVENTF_MOVE;
            SendInput(1, &in, sizeof(in));
        }
    }
}

void RenderEsp() {
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    ImVec2 disp = ImGui::GetIO().DisplaySize;
    ImVec2 center(disp.x / 2, disp.y / 2);

    if (Cfg.aimbot) {
        dl->AddCircle(center, (float)Cfg.fov, ImGui::GetColorU32(Cfg.fovColor), 64, 1.5f);
    }

    if (Cfg.espLine) {
        ImVec2 bottom(disp.x / 2, disp.y);
        for (auto& t : g_targets) {
            if (!t.alive) continue;
            dl->AddLine(bottom, t.screenPos, ImGui::GetColorU32(Cfg.fovColor), 1.5f);
        }
    }

    if (Cfg.espPlayer) {
        const char* map = GetMapName();
        bool allow = (strstr(map, "Arsenal") || strstr(map, "Rivals"));
        if (allow) {
            for (auto& t : g_targets) {
                if (!t.alive) continue;
                ImVec2 sz = ImGui::CalcTextSize(t.name.c_str());
                ImVec2 p(t.screenPos.x - sz.x / 2, t.screenPos.y - 24);
                dl->AddText(ImVec2(p.x + 1, p.y + 1), IM_COL32(0,0,0,200), t.name.c_str());
                dl->AddText(p, ImGui::GetColorU32(ImVec4(205/255.f, 215/255.f, 235/255.f, 1)),
                            t.name.c_str());
            }
        }
    }
}

void Shutdown() {
    // optional: free anything
}

const char* GetMapName() {
    return "Unknown";   // FILL: read place name dari memori
}

long long GetPlaceId() {
    return 0;           // FILL: read placeId dari memori
}

std::string GetKeyName(int vk) {
    switch (vk) {
        case VK_LBUTTON:  return "LMB";
        case VK_RBUTTON:  return "RMB";
        case VK_MBUTTON:  return "MMB";
        case VK_XBUTTON1: return "Mouse4";
        case VK_XBUTTON2: return "Mouse5";
        case VK_SHIFT:    return "Shift";
        case VK_CONTROL:  return "Ctrl";
        case VK_SPACE:    return "Space";
        case VK_INSERT:   return "Insert";
    }
    if (vk >= 'A' && vk <= 'Z') return std::string(1, (char)vk);
    if (vk >= '0' && vk <= '9') return std::string(1, (char)vk);
    return "?";
}

} // namespace Cheat
