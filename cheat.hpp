#pragma once
#include <imgui.h>
#include <string>
#include <windows.h>

namespace Cheat {

struct Config {
    bool  aimbot    = false;
    int   aimKey    = VK_XBUTTON1;      // Mouse4 default
    int   fov       = 90;
    ImVec4 fovColor = ImVec4(220/255.f, 50/255.f, 50/255.f, 1.f);
    bool  espPlayer = false;
    bool  espLine   = false;
};
inline Config Cfg;

void Init();
void Tick();
void RenderEsp();
void Shutdown();

const char* GetMapName();
long long   GetPlaceId();
std::string GetKeyName(int vk);

} // namespace Cheat
