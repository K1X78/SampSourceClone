// Screenshot capture (F8). The original keeps this function in its own unit,
// linked just before the Direct3D device hook: its exception table sits ahead
// of the device hook's tables in samp.dll.
#include "main.h"
#include "gui.h"
#include "chatwindow.h"
#include "game/game.h"
#include "game/gta_globals.h"
// multimon.h (through DXUT) maps it to its stub; samp.dll calls the import.
#ifdef GetSystemMetrics
#undef GetSystemMetrics
#endif

// 0x000755c0
void ClientCaptureScreenshot()
{
    g_renderScreenshotRequested = 0;
    std::string path;
    int index = ClientFindScreenshotFilename(&path);
    IDirect3DSurface9* surface;
    g_gameD3DDevice->CreateOffscreenPlainSurface(GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), D3DFMT_A8R8G8B8, D3DPOOL_SCRATCH, &surface, 0);
    if (SUCCEEDED(g_gameD3DDevice->GetFrontBufferData(0, surface)))
    {
        POINT origin = {0, 0};
        ClientToScreen(g_inputGameWindow, &origin);
        RECT rect;
        GetClientRect(g_inputGameWindow, &rect);
        rect.left += origin.x;
        rect.right += origin.x;
        rect.top += origin.y;
        rect.bottom += origin.y;
        D3DXSaveSurfaceToFileA(path.c_str(), D3DXIFF_PNG, surface, 0, &rect);
        g_pChat->AddInfoMessage(g_screenshotTakenMessage, index);
    }
    else
        g_pChat->AddDebugMessage(g_screenshotFailureMessage);
    // Original does not release surface and does not check create/save HRESULTs.
}
