#include "ui.hpp"
#include "cheat.hpp"
#include <cstdio>

namespace Ui {

static const ImVec2 MAIN_SIZE = ImVec2(460, 320);
static const float  SIDE_W   = 130.f;
static const float  TOP_H    = 32.f;

void ApplyPalette() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 10.f;
    s.FrameRounding = 6.f;
    s.GrabRounding = 4.f;
    s.WindowBorderSize = 1.f;
    s.ItemSpacing = ImVec2(8, 6);
    s.WindowPadding = ImVec2(0, 0);

    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg]         = P.bg;
    c[ImGuiCol_ChildBg]          = P.panel;
    c[ImGuiCol_PopupBg]          = P.bg;
    c[ImGuiCol_Border]           = P.stroke;
    c[ImGuiCol_Text]             = P.text;
    c[ImGuiCol_TextDisabled]     = P.muted;
    c[ImGuiCol_FrameBg]          = P.panel;
    c[ImGuiCol_FrameBgHovered]   = P.off;
    c[ImGuiCol_FrameBgActive]    = P.accent;
    c[ImGuiCol_Button]           = P.side;
    c[ImGuiCol_ButtonHovered]    = P.accent2;
    c[ImGuiCol_ButtonActive]     = P.accent;
    c[ImGuiCol_SliderGrab]       = P.accent;
    c[ImGuiCol_SliderGrabActive] = P.accent2;
    c[ImGuiCol_CheckMark]        = P.text;
    c[ImGuiCol_Header]           = P.accent;
    c[ImGuiCol_HeaderHovered]    = P.accent2;
    c[ImGuiCol_HeaderActive]     = P.accent2;
    c[ImGuiCol_Separator]        = P.stroke;
}

static void PageDashboard() {
    ImGui::BeginChild("##dash", ImVec2(0, 0), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(14, 16));
    ImGui::PushStyleColor(ImGuiCol_Text, P.muted);
    ImGui::TextUnformatted("KEPEMILIKAN");
    ImGui::PopStyleColor();

    ImGui::SetCursorPos(ImVec2(14, 44));
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 300);
    ImGui::TextUnformatted("RosseVelt Dimiliki Oleh Valkyrie Dengan Nama RosseVelt");
    ImGui::PopTextWrapPos();

    ImGui::SetCursorPos(ImVec2(14, 140));
    ImGui::Separator();

    ImGui::SetCursorPos(ImVec2(14, 156));
    ImGui::PushStyleColor(ImGuiCol_Text, P.muted);
    ImGui::Text("Map: %s", Cheat::GetMapName());
    ImGui::Text("PlaceId: %lld", Cheat::GetPlaceId());
    ImGui::Text("Executor: External C++");
    ImGui::PopStyleColor();
    ImGui::EndChild();
}

static void PageAimbot() {
    ImGui::BeginChild("##aim", ImVec2(0, 0), true, ImGuiWindowFlags_NoScrollbar);

    // Toggle aimbot
    ImGui::SetCursorPos(ImVec2(12, 12));
    ImGui::BeginChild("##row1", ImVec2(ImGui::GetContentRegionAvail().x - 8, 40), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(12, 11));
    ImGui::TextUnformatted("Aimbot (All Maps)");
    ImGui::SameLine(ImGui::GetWindowWidth() - 40);
    ImGui::SetCursorPosY(9);
    ImGui::Checkbox("##aimt", &Cheat::Cfg.aimbot);
    ImGui::EndChild();

    // Keybind
    ImGui::SetCursorPos(ImVec2(12, 60));
    char buf[64];
    snprintf(buf, sizeof(buf), "Aimbot Keybind: %s",
             S.waitingKey ? "Press any key..." : Cheat::GetKeyName(Cheat::Cfg.aimKey).c_str());
    if (ImGui::Button(buf, ImVec2(ImGui::GetContentRegionAvail().x - 8, 40)))
        S.waitingKey = true;

    // FOV
    ImGui::SetCursorPos(ImVec2(12, 112));
    ImGui::Text("FOV: %d", Cheat::Cfg.fov);
    ImGui::SetCursorPos(ImVec2(12, 138));
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 12);
    ImGui::SliderInt("##fov", &Cheat::Cfg.fov, 0, 180, "");

    // FOV color
    ImGui::SetCursorPos(ImVec2(12, 168));
    ImGui::TextUnformatted("FOV Color");
    ImGui::SetCursorPos(ImVec2(12, 192));
    for (int i = 0; i < 6; i++) {
        ImGui::PushID(i);
        ImVec4 c = FovColors[i];
        bool sel = (Cheat::Cfg.fovColor.x == c.x && Cheat::Cfg.fovColor.y == c.y && Cheat::Cfg.fovColor.z == c.z);
        if (sel) ImGui::PushStyleColor(ImGuiCol_Border, P.text);
        else     ImGui::PushStyleColor(ImGuiCol_Border, P.stroke);
        ImGui::PushStyleColor(ImGuiCol_Button, c);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, c);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, c);
        if (ImGui::Button("##sw", ImVec2(30, 22))) Cheat::Cfg.fovColor = c;
        ImGui::PopStyleColor(4);
        ImGui::PopID();
        if (i < 5) ImGui::SameLine();
    }
    ImGui::EndChild();
}

static void PageEsp() {
    ImGui::BeginChild("##esp", ImVec2(0, 0), true, ImGuiWindowFlags_NoScrollbar);

    ImGui::SetCursorPos(ImVec2(12, 12));
    ImGui::BeginChild("##r1", ImVec2(ImGui::GetContentRegionAvail().x - 8, 40), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(12, 11));
    ImGui::TextUnformatted("ESP Player (Rivals & Arsenal)");
    ImGui::SameLine(ImGui::GetWindowWidth() - 40);
    ImGui::SetCursorPosY(9);
    ImGui::Checkbox("##espp", &Cheat::Cfg.espPlayer);
    ImGui::EndChild();

    ImGui::SetCursorPos(ImVec2(12, 54));
    ImGui::PushStyleColor(ImGuiCol_Text, P.muted);
    ImGui::TextUnformatted("Hanya aktif di map Rivals & Arsenal");
    ImGui::PopStyleColor();

    ImGui::SetCursorPos(ImVec2(12, 80));
    ImGui::BeginChild("##r2", ImVec2(ImGui::GetContentRegionAvail().x - 8, 40), true, ImGuiWindowFlags_NoScrollbar);
    ImGui::SetCursorPos(ImVec2(12, 11));
    ImGui::TextUnformatted("ESP Line (All Maps)");
    ImGui::SameLine(ImGui::GetWindowWidth() - 40);
    ImGui::SetCursorPosY(9);
    ImGui::Checkbox("##espl", &Cheat::Cfg.espLine);
    ImGui::EndChild();
    ImGui::EndChild();
}

static void FloatButton() {
    ImGui::SetNextWindowPos(ImVec2(S.floatX, S.floatY), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(56, 56));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0, 0, 0, 0));

    ImGui::Begin("##fbtn", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBackground);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    ImVec2 c = ImVec2(p.x + 28, p.y + 28);
    ImU32 col = ImGui::GetColorU32(Cheat::Cfg.aimbot ? P.accent2 : P.accent);
    dl->AddCircleFilled(c, 28, col);
    dl->AddCircle(c, 28, ImGui::GetColorU32(P.stroke), 48, 2.f);
    dl->AddText(ImVec2(c.x - 5, c.y - 9), ImGui::GetColorU32(P.text), "A");

    ImGui::InvisibleButton("##ifb", ImVec2(56, 56));
    if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
        ImVec2 d = ImGui::GetIO().MouseDelta;
        S.floatX += d.x; S.floatY += d.y;
    } else if (ImGui::IsItemClicked()) {
        Cheat::Cfg.aimbot = !Cheat::Cfg.aimbot;
    }
    ImGui::End();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar();
}

void Render() {
    if (S.destroyed) return;

    ImGui::SetNextWindowPos(ImVec2(S.mainX, S.mainY), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(MAIN_SIZE, ImGuiCond_FirstUseEver);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, P.bg);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar
        | ImGuiWindowFlags_NoScrollWithMouse;

    if (!ImGui::Begin("##main", nullptr, flags)) {
        ImGui::End(); ImGui::PopStyleColor(); ImGui::PopStyleVar();
        FloatButton();
        return;
    }

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 wp = ImGui::GetWindowPos();
    dl->AddRectFilled(wp, ImVec2(wp.x + MAIN_SIZE.x, wp.y + TOP_H),
                      ImGui::GetColorU32(P.panel));
    dl->AddText(ImVec2(wp.x + 12, wp.y + 9),
                ImGui::GetColorU32(P.muted), "RosseVelt  •  Valkyrie");

    // Min / Close
    ImGui::SetCursorPos(ImVec2(MAIN_SIZE.x - 60, 5));
    if (ImGui::Button("-", ImVec2(26, 22))) S.minimized = true;
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, P.danger);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, P.danger);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, P.danger);
    if (ImGui::Button("X", ImVec2(26, 22))) { S.destroyed = true; }
    ImGui::PopStyleColor(3);

    // Drag region
    ImGui::SetCursorPos(ImVec2(0, 0));
    ImGui::InvisibleButton("##drag", ImVec2(MAIN_SIZE.x - 70, TOP_H));
    if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
        ImVec2 d = ImGui::GetIO().MouseDelta;
        S.mainX += d.x; S.mainY += d.y;
        ImGui::SetWindowPos(ImVec2(S.mainX, S.mainY));
    }

    // Sidebar
    dl->AddRectFilled(ImVec2(wp.x, wp.y + TOP_H),
                      ImVec2(wp.x + SIDE_W, wp.y + MAIN_SIZE.y),
                      ImGui::GetColorU32(P.side));
    ImGui::SetCursorPos(ImVec2(12, TOP_H + 10));
    ImGui::TextUnformatted("RosseVelt");
    dl->AddLine(ImVec2(wp.x + 12, wp.y + TOP_H + 44),
                ImVec2(wp.x + SIDE_W - 12, wp.y + TOP_H + 44),
                ImGui::GetColorU32(P.stroke));

    const char* names[3] = { "Dashboard", "Aimbot", "ESP" };
    Page pages[3] = { DASHBOARD, AIMBOT, ESP };
    for (int i = 0; i < 3; i++) {
        ImGui::SetCursorPos(ImVec2(8, TOP_H + 56 + i * 40));
        ImGui::PushStyleColor(ImGuiCol_Button, S.page == pages[i] ? P.accent : P.side);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, P.accent2);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, P.accent2);
        char lbl[32]; snprintf(lbl, sizeof(lbl), "  %s##nav%d", names[i], i);
        if (ImGui::Button(lbl, ImVec2(SIDE_W - 16, 34))) S.page = pages[i];
        ImGui::PopStyleColor(3);
    }

    // Content
    ImGui::SetCursorPos(ImVec2(SIDE_W + 8, TOP_H + 8));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, P.bg);
    ImGui::BeginChild("##content",
        ImVec2(MAIN_SIZE.x - SIDE_W - 16, MAIN_SIZE.y - TOP_H - 16),
        false, ImGuiWindowFlags_NoScrollbar);
    switch (S.page) {
        case DASHBOARD: PageDashboard(); break;
        case AIMBOT:    PageAimbot();    break;
        case ESP:       PageEsp();       break;
    }
    ImGui::EndChild();
    ImGui::PopStyleColor();

    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();

    // Reopen tab when minimized
    if (S.minimized) {
        ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(44, 44));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, P.panel);
        if (ImGui::Begin("##reopen", nullptr,
                ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar)) {
            ImGui::PushStyleColor(ImGuiCol_Button, P.accent);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, P.accent2);
            if (ImGui::Button("R", ImVec2(44, 44))) S.minimized = false;
            ImGui::PopStyleColor(2);
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar();
    }

    FloatButton();
}

} // namespace Ui
