#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include "cheat.hpp"
#include "ui.hpp"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dwmapi.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

static ID3D11Device*           g_dev  = nullptr;
static ID3D11DeviceContext*    g_ctx  = nullptr;
static IDXGISwapChain*         g_sc   = nullptr;
static ID3D11RenderTargetView* g_rtv  = nullptr;
static HWND                    g_hwnd = nullptr;
static HWND                    g_roblox = nullptr;
static WNDCLASSEXW             g_wc   = {};

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (ImGui_ImplWin32_WndProcHandler(h, m, w, l)) return true;
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, w, l);
}

static void CreateOverlay() {
    g_wc = { sizeof(WNDCLASSEXW), CS_CLASSDC, WndProc, 0, 0, GetModuleHandleW(nullptr),
             nullptr, nullptr, nullptr, nullptr, L"RosseVeltOverlay", nullptr };
    RegisterClassExW(&g_wc);

    g_hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        g_wc.lpszClassName, L"RosseVelt",
        WS_POPUP, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
        nullptr, nullptr, g_wc.hInstance, nullptr);

    SetLayeredWindowAttributes(g_hwnd, 0, 255, LWA_ALPHA);
    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
}

static bool CreateD3D() {
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = g_hwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL fl;
    D3D_FEATURE_LEVEL want[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    if (FAILED(D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, want, 2,
            D3D11_SDK_VERSION, &sd, &g_sc, &g_dev, &fl, &g_ctx))) return false;

    ID3D11Texture2D* back = nullptr;
    g_sc->GetBuffer(0, IID_PPV_ARGS(&back));
    if (!back) return false;
    g_dev->CreateRenderTargetView(back, nullptr, &g_rtv);
    back->Release();
    return true;
}

static void TrackRoblox() {
    if (!g_roblox || !IsWindow(g_roblox))
        g_roblox = FindWindowW(nullptr, L"Roblox");
    if (g_roblox && IsWindow(g_roblox)) {
        RECT r; GetWindowRect(g_roblox, &r);
        SetWindowPos(g_hwnd, HWND_TOPMOST, r.left, r.top,
                     r.right - r.left, r.bottom - r.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

static void InitImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplWin32_Init(g_hwnd);
    ImGui_ImplDX11_Init(g_dev, g_ctx);
    Ui::ApplyPalette();
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    CreateOverlay();
    if (!CreateD3D()) return 1;
    InitImGui();
    Cheat::Init();

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        TrackRoblox();

        // Click-through: aktif kalau kursor nggak di atas UI
        LONG_PTR ex = GetWindowLongPtrW(g_hwnd, GWL_EXSTYLE);
        bool capture = ImGui::GetIO().WantCaptureMouse;
        if (capture && (ex & WS_EX_TRANSPARENT))
            SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex & ~WS_EX_TRANSPARENT);
        else if (!capture && !(ex & WS_EX_TRANSPARENT))
            SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex | WS_EX_TRANSPARENT);

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        Cheat::Tick();
        Ui::Render();
        Cheat::RenderEsp();

        ImGui::Render();
        const float clr[4] = { 0, 0, 0, 0 };
        g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);
        g_ctx->ClearRenderTargetView(g_rtv, clr);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        g_sc->Present(0, 0);

        if (Ui::S.destroyed) break;
    }

    Cheat::Shutdown();
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    return 0;
}
