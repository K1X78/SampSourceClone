#include "net/textdrawpool.h"
#include "game/textdraw.h"
#include "gui.h"

// 0x0001e7a0
CTextDrawPool::CTextDrawPool()
{
    for (int i = 0; i != 2304; ++i)
    {
        draws[i] = 0;
        active[i] = 0;
    }
    GameInitializeTextDrawTextures();
}

// 0x0001e7f0
void CTextDrawPool::Delete(WORD id)
{
    CTextDraw* draw = draws[id];
    if (!draw)
        return;
    delete draw;
    draws[id] = 0;
    active[id] = 0;
}

// 0x0001e830
void CTextDrawPool::Draw()
{
    int i = 0;
    if (g_deviceScoreboard && g_deviceScoreboard->IsEnabled())
        return;
    for (; i != 2304; i++)
        if (active[i])
            draws[i]->Draw();
}

// 0x0001e870
void CTextDrawPool::CreatePreviews()
{
    for (int i = 0; i != 2304; i++)
        if (active[i])
            draws[i]->CreatePreview();
}

// 0x0001e8a0
void CTextDrawPool::OnLostDevice()
{
    for (int i = 0; i != 2304; i++)
        if (active[i])
            draws[i]->OnLostDevice();
}

// 0x0001e8d0
// 0x000087e0 scalar deleting destructor
CTextDrawPool::~CTextDrawPool()
{
    for (int i = 0; i < 2304; ++i)
    {
        CTextDraw* draw = draws[i];
        if (!draw)
            continue;
        delete draw;
        draws[i] = 0;
        active[i] = 0;
    }
}

// 0x0001e910
CTextDraw* CTextDrawPool::Create(WORD id, const TextDrawTransmit* info, const char* text)
{
    if (draws[id])
        Delete(id);
    CTextDraw* draw = new CTextDraw(info, text);
    if (draw)
    {
        draws[id] = draw;
        active[id] = 1;
        return draw;
    }
    return 0;
}
