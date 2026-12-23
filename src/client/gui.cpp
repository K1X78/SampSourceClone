#include "gui.h"
#include "chatwindow.h"
#include "cmdwindow.h"
#include "config.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/game.h"
#include "game/gta_globals.h"
#include "game/hooks.h"
#include "game/playerped.h"
#include "game/scripting.h"
#include "main.h"
#include "net/localplayer.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include "net/vehiclepool.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <GetTime.h>
#include <string.h>
// 0x0011748c
char g_fontDefaultFace[] = "Arial";
// 0x002acab8
__declspec(selectany) CDXUTDialog* g_guiScoreboardDialog;
// 0x002acac0
__declspec(selectany) CDXUTDialog* g_guiServerDialog;
// 0x002acac4
__declspec(selectany) CDXUTDialog* g_guiPanelDialog;
// 0x002acac8
__declspec(selectany) CDXUTDialog* g_guiDownloadDialog;
typedef char NativeDialogExtent[(sizeof(CDXUTDialog) == 0x1ea) ? 1 : -1];
// Constructor-only opaque storage is intentional: the full UI interfaces remain open.
typedef char CDeathWindowObservedExtent[(sizeof(CDeathWindow) == 0x157) ? 1 : -1];
typedef char CScoreboardObservedExtent[(sizeof(CScoreboard) == 0x44) ? 1 : -1];
typedef char CDialogObservedExtent[(sizeof(CDialog) == 0x29d) ? 1 : -1];
typedef char CRenderPanelObservedExtent[(sizeof(CRenderPanel) == 0x28) ? 1 : -1];
typedef char CDownloadWindowObservedExtent[(sizeof(CDownloadWindow) == 0x260) ? 1 : -1];
typedef char CNetStatsObservedExtent[(sizeof(CNetStats) == 0x18) ? 1 : -1];
typedef char CSrvNetStatsObservedExtent[(sizeof(CSrvNetStats) == 0x18) ? 1 : -1];
typedef char CHelpDialogObservedExtent[(sizeof(CHelpDialog) == 0x4) ? 1 : -1];
typedef char CChatBubbleObservedExtent[(sizeof(CChatBubble) == 0x44a20) ? 1 : -1];
// Allocation extent and packed manager layout observed in the original constructor.
typedef char DialogManagerExtent[(sizeof(CDXUTDialogResourceManager) == 36) ? 1 : -1];
// 0x002ac9d8
__declspec(selectany) CPlayerTags* g_devicePlayerTags;
// 0x002aca20
__declspec(selectany) CSpawnScreen* g_deviceSpawnScreen;
// 0x002ac9ec
__declspec(selectany) CLabel* g_deviceLabel;
// 0x002aca34
__declspec(selectany) CObjectMaterialText* g_deviceMaterialText;
// 0x002aca18
__declspec(selectany) CDeathWindow* g_deviceDeathWindow;
// 0x002ac9f0
__declspec(selectany) CObjectEdit* g_deviceObjectEdit;
// 0x002ac9dc
__declspec(selectany) CScoreboard* g_deviceScoreboard;
// 0x002acab0
__declspec(selectany) CDXUTDialogResourceManager* g_deviceDialogResources;
// 0x002acacc
__declspec(selectany) IDirect3DSurface9* g_deviceCursorSurface;
// 0x0012de68
__declspec(selectany) DWORD g_deviceResetMarker;

// 0x000c5290
int FontGetHeight()
{
    int height;
    if (g_chatScreenWidth < 1024)
        height = 14;
    else if (g_chatScreenWidth < 1400)
        height = 16;
    else if (g_chatScreenWidth < 1600)
        height = 18;
    else
        height = 20;
    return height + g_pConfig->GetIntValue("fontsize") * 2;
}

// 0x000c52e0
int FontGetDeathWindowHeight()
{
    int base = 14;
    if (g_chatScreenWidth < 1024)
        base = 12;
    int adjusted = (int)((DWORD)base + (DWORD)g_pConfig->GetIntValue("fontsize") * 2);
    return adjusted < base ? base : adjusted;
}

// 0x000c5320
int FontGetDialogHeight()
{
    return g_pConfig->GetIntValue("fontsize") * 2 + 20;
}

// 0x000c5340
int FontGetWeight()
{
    int weight = g_pConfig->GetIntValue("fontweight");
    if (weight == 0)
        return 700;
    return weight == 1 ? 400 : 700;
}

// 0x000c5370
const char* FontGetFace()
{
    if (g_pConfig && g_pConfig->GetStringValue("fontface"))
        return g_pConfig->GetStringValue("fontface");
    return g_fontDefaultFace;
}

// 0x000c53a0
void ClientInitializeDialogResources()
{
    g_deviceDialogResources = new CDXUTDialogResourceManager;
    g_deviceDialogResources->OnCreateDevice(g_gameD3DDevice);
    g_deviceDialogResources->OnResetDevice();
}

// 0x000c5620
void ClientInitializeGui()
{
    if (g_guiScoreboardDialog)
    {
        delete g_guiScoreboardDialog;
        g_guiScoreboardDialog = 0;
    }
    if (g_renderFirstDialog)
    {
        delete g_renderFirstDialog;
        g_renderFirstDialog = 0;
    }
    if (g_deviceCursorSurface)
    {
        g_deviceCursorSurface->Release();
        g_deviceCursorSurface = 0;
    }
    if (g_renderSecondDialog)
    {
        delete g_renderSecondDialog;
        g_renderSecondDialog = 0;
    }
    if (g_guiServerDialog)
    {
        delete g_guiServerDialog;
        g_guiServerDialog = 0;
    }
    if (g_guiPanelDialog)
    {
        delete g_guiPanelDialog;
        g_guiPanelDialog = 0;
    }
    if (g_guiDownloadDialog)
    {
        delete g_guiDownloadDialog;
        g_guiDownloadDialog = 0;
    }
    g_guiScoreboardDialog = new CDXUTDialog;
    g_guiScoreboardDialog->Init(g_deviceDialogResources);
    g_guiScoreboardDialog->SetCallback(ClientGuiScoreboardEvent, 0);
    g_guiScoreboardDialog->SetSize(640, 480);
    g_guiScoreboardDialog->SetLocation(0, 0);
    g_guiScoreboardDialog->SetBackgroundColors(0x960a0a0a);
    g_guiScoreboardDialog->EnableMouseInput(true);
    g_guiScoreboardDialog->EnableKeyboardInput(true);
    g_guiScoreboardDialog->SetVisible(false);
    if (g_deviceScoreboard)
        g_deviceScoreboard->ResetDialogControls(g_guiScoreboardDialog);
    g_renderFirstDialog = new CDXUTDialog;
    g_renderFirstDialog->Init(g_deviceDialogResources);
    g_renderFirstDialog->SetCallback(ClientGuiInputEvent, 0);
    g_renderFirstDialog->SetLocation(0, 0);
    g_renderFirstDialog->SetSize(g_pGame->GetScreenWidth(), g_pGame->GetScreenHeight());
    g_renderFirstDialog->EnableMouseInput(true);
    g_renderFirstDialog->EnableKeyboardInput(true);
    g_renderSecondDialog = new CDXUTDialog;
    g_renderSecondDialog->Init(g_deviceDialogResources);
    g_renderSecondDialog->SetCallback(ClientGuiSpawnEvent, 0);
    g_renderSecondDialog->SetLocation(0, 0);
    g_renderSecondDialog->SetSize(310, 40);
    g_renderSecondDialog->SetBackgroundColors(0x960a0a0a);
    g_renderSecondDialog->EnableMouseInput(true);
    g_renderSecondDialog->EnableKeyboardInput(false);
    g_renderSecondDialog->SetVisible(false);
    ((CDXUTDialogDL*)g_renderSecondDialog)->AddButton(6, "<<", 10, 5, 90, 30, 0, false, 0);
    ((CDXUTDialogDL*)g_renderSecondDialog)->AddButton(5, ">>", 110, 5, 90, 30, 0, false, 0);
    ((CDXUTDialogDL*)g_renderSecondDialog)->AddButton(4, "Spawn", 210, 5, 90, 30, 0, false, 0);
    if (g_pChat)
        g_pChat->ResetDialogControls(g_renderFirstDialog);
    if (g_pInput)
        g_pInput->ResetDialogControls(g_renderFirstDialog);
    g_guiServerDialog = new CDXUTDialog;
    g_guiServerDialog->Init(g_deviceDialogResources);
    g_guiServerDialog->SetCallback(ClientGuiDialogEvent, 0);
    g_guiServerDialog->SetLocation(0, 0);
    g_guiServerDialog->SetSize(600, 300);
    g_guiServerDialog->EnableMouseInput(true);
    g_guiServerDialog->EnableKeyboardInput(true);
    g_guiServerDialog->SetBackgroundColors(0xdc050505);
    g_guiServerDialog->SetVisible(false);
    if (g_renderDialog)
        g_renderDialog->ResetDialogControls(g_guiServerDialog);
    g_guiPanelDialog = new CDXUTDialog;
    g_guiPanelDialog->Init(g_deviceDialogResources);
    g_guiPanelDialog->SetCallback(ClientGuiPanelEvent, 0);
    g_guiPanelDialog->SetLocation(0, 0);
    g_guiPanelDialog->SetSize(500, 160);
    g_guiPanelDialog->EnableMouseInput(true);
    g_guiPanelDialog->EnableKeyboardInput(true);
    g_guiPanelDialog->SetBackgroundColors(0xdc050505);
    g_guiPanelDialog->SetVisible(false);
    if (g_renderPanel)
        g_renderPanel->ResetDialogControls(g_guiPanelDialog);
    g_guiDownloadDialog = new CDXUTDialog;
    g_guiDownloadDialog->Init(g_deviceDialogResources);
    g_guiDownloadDialog->SetCallback(ClientGuiDownloadEvent, 0);
    g_guiDownloadDialog->SetLocation(0, 0);
    g_guiDownloadDialog->SetSize(500, 160);
    g_guiDownloadDialog->EnableMouseInput(true);
    g_guiDownloadDialog->EnableKeyboardInput(false);
    g_guiDownloadDialog->SetBackgroundColors(0xdc050505);
    g_guiDownloadDialog->SetVisible(false);
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->ResetDialogControls(g_guiDownloadDialog);
    if (!g_deviceCursorSurface)
    {
        g_gameD3DDevice->CreateOffscreenPlainSurface(32, 32, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &g_deviceCursorSurface, 0);
        D3DXLoadSurfaceFromFileA(g_deviceCursorSurface, 0, 0, "mouse.png", 0, D3DX_FILTER_NONE, 0, 0);
        if (g_deviceCursorSurface)
            g_gameD3DDevice->SetCursorProperties(0, 0, g_deviceCursorSurface);
    }
}

// 0x000c5430
void ClientRefreshGuiFonts()
{
    if (g_guiScoreboardDialog)
        g_guiScoreboardDialog->InitFont();
    if (g_renderFirstDialog)
        g_renderFirstDialog->InitFont();
    if (g_renderSecondDialog)
        g_renderSecondDialog->InitFont();
    if (g_guiServerDialog)
        g_guiServerDialog->InitFont();
    if (g_guiPanelDialog)
        g_guiPanelDialog->InitFont();
    if (g_guiDownloadDialog)
        g_guiDownloadDialog->InitFont();
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->ResetFonts();
}

// 0x000c54a0
void CALLBACK ClientGuiDialogEvent(UINT event, int id, CDXUTControl* control, void* context)
{
    switch (id)
    {
    case 19:
        if (event == 0x601)
        {
            if (g_renderDialog && !g_pInput->IsActive())
                g_renderDialog->Close(1);
            return;
        }
        break;
    case 20:
        if (event == 0x101)
        {
            if (g_renderDialog)
                g_renderDialog->Close(1);
            return;
        }
        break;
    case 21:
        if (event == 0x101)
        {
            if (g_renderDialog)
                g_renderDialog->Close(0);
            return;
        }
        break;
    }
    if (event == 0x701 && g_renderDialog)
        g_renderDialog->Close(1);
}

// 0x000c5530
void CALLBACK ClientGuiInputEvent(UINT event, int id, CDXUTControl* control, void* context)
{
    switch (id)
    {
    case 1:
        if (event == 0x601 && g_pInput && !g_pInput->IsActive())
            g_pInput->ProcessInput();
        break;
    }
}

// 0x000c5570
void CALLBACK ClientGuiScoreboardEvent(UINT event, int id, CDXUTControl* control, void* context)
{
    if (g_guiScoreboardDialog && event == 0x701 && g_deviceScoreboard)
        g_deviceScoreboard->SendNotification();
}

// 0x000c55a0
void CALLBACK ClientGuiSpawnEvent(UINT event, int id, CDXUTControl* control, void* context)
{
    // Native resolves the local player even for events that do not dispatch a command.
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    switch (id)
    {
    case 4:
        if (event == 0x101)
            local->RequestSpawn();
        break;
    case 5:
        if (event == 0x101)
            local->NextClass();
        break;
    case 6:
        if (event == 0x101)
            local->PrevClass();
        break;
    }
}

// Both empty callbacks are confirmed native RET 16 bodies.
// 0x000c5600
void CALLBACK ClientGuiPanelEvent(UINT event, int id, CDXUTControl* control, void* context) {}

// 0x000c5610
void CALLBACK ClientGuiDownloadEvent(UINT event, int id, CDXUTControl* control, void* context) {}
