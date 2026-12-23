#include "textdrawselection.h"
#include "cmdwindow.h"
#include "main.h"
#include "net/netgame.h"
#include "net/textdrawpool.h"
#include "game/textdraw.h"
#include "BitStream.h"
#include "RakClientInterface.h"
typedef char TextDrawClickRpcOptions[(HIGH_PRIORITY == 1 && RELIABLE_ORDERED == 9) ? 1 : -1];
// 0x000e6274
extern __declspec(selectany) const int g_textDrawClickRpc = 83;

// 0x000712b0
void CTextDrawSelection::ResetTextDraws()
{
    if (!g_pNetGame)
        return;
    CTextDrawPool* pool = g_pNetGame->GetTextDrawPool();
    if (!pool)
        return;
    for (int i = 0; i != 2304; ++i)
    {
        CTextDraw* draw = pool->Get(i);
        if (draw)
            draw->SetHover(0, 0);
    }
}

// 0x00071310
void CTextDrawSelection::UpdateHovered()
{
    // GTA SA VA: 0x00c97c1c (game window handle, outside samp.dll).
    POINT point;
    GetCursorPos(&point);
    ScreenToClient(*(HWND*)0xc97c1c, &point);
    if (!g_pNetGame)
        return;
    CTextDrawPool* pool = g_pNetGame->GetTextDrawPool();
    if (!pool)
        return;
    int i = 0;
    hoveredId = 0xffff;
    for (; i != 2304; ++i)
    {
        CTextDraw* draw = pool->Get(i);
        if (!draw)
            continue;
        draw->SetHover(0, 0);
        RECT* rect = pool->Get(i)->GetSelectableRect();
        if (!rect)
            continue;
        if (!PtInRect(rect, point))
            continue;
        hoveredId = i;
        pool->Get(i)->SetHover(1, hoverColor);
    }
}

// 0x00071410
void CTextDrawSelection::Process()
{
    if (!enabled)
        return;
    g_pGame->SetCursorMode(2, FALSE);
    g_pGame->EnableHUD(FALSE);
    UpdateHovered();
}

// 0x00071440
void CTextDrawSelection::Enable(DWORD color)
{
    enabled = 1;
    hoverColor = ((color & 0xff) << 24) | ((color & 0xff00) << 8) | ((color & 0xff0000) >> 8) | ((color & 0xff000000) >> 24);
    hoveredId = 0xffff;
}

// 0x00071480
void CTextDrawSelection::SendNotification()
{
    RakNet::BitStream stream;
    stream.Write(hoveredId);
    g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_textDrawClickRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00071520
void CTextDrawSelection::Disable()
{
    enabled = 0;
    g_pGame->SetCursorMode(0, FALSE);
    if (g_pInput->GetEnabledState())
    {
        g_pInput->Close();
        g_pInput->Open();
    }
    hoveredId = 0xffff;
    SendNotification();
    ResetTextDraws();
}

// 0x00071570
BOOL CTextDrawSelection::MsgProc(UINT message, WPARAM, LPARAM)
{
    if (enabled && message == WM_LBUTTONUP)
    {
        if (hoveredId != 0xffff)
            SendNotification();
        return TRUE;
    }
    return FALSE;
}
