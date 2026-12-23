#include "net/menupool.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "game/keystuff.h"
#include "main.h"
#include "net/netgame.h"
#include <string.h>

typedef char MenuRpcOptions[(HIGH_PRIORITY == 1 && RELIABLE == 8) ? 1 : -1];
// 0x000e5954
extern __declspec(selectany) const int g_menuSelectedRpc = 132;
// 0x000e5950
extern __declspec(selectany) const int g_menuExitedRpc = 140;
// 0x00007e60
CMenuPool::CMenuPool()
{
    for (BYTE i = 0; i < 128; ++i)
    {
        active[i] = 0;
        menus[i] = 0;
    }
    currentMenu = 128;
}

// 0x00007eb0
CMenu* CMenuPool::Create(BYTE id, float x, float y, BYTE columns, float width1, float width2, const void* interaction)
{
    if (menus[id])
    {
        delete menus[id];
        menus[id] = 0;
    }
    active[id] = 0;
    CMenu* menu = new CMenu(x, y, columns, width1, width2, interaction);
    if (menu)
    {
        active[id] = 1;
        menus[id] = menu;
        return menu;
    }
    return 0;
}

// 0x00007f70
BOOL CMenuPool::Delete(BYTE id)
{
    if (!active[id] || !menus[id])
        return FALSE;
    active[id] = 0;
    delete menus[id];
    menus[id] = 0;
    return TRUE;
}

// 0x00007fc0
void CMenuPool::Show(BYTE id)
{
    if (id >= 128 || !active[id] || !menus[id])
        return;
    if (currentMenu != 128)
        menus[currentMenu]->Hide();
    menus[id]->Show();
    currentMenu = id;
    pendingClose = 0;
}

// 0x00008020
void CMenuPool::Hide(BYTE id)
{
    if (id >= 128 || currentMenu == 128 || !active[id] || !menus[id])
        return;
    menus[id]->Hide();
    currentMenu = 128;
}

// 0x00008060
char* CMenuPool::GetTextPointer(const char* suffix)
{
    if (currentMenu == 128)
        return 0;
    CMenu* menu = menus[currentMenu];
    if (!menu)
        return 0;
    // Native string RVAs: HED 0x000e594c, RW1 0x000e5948, RW2 0x000e5944.
    if (!strcmp(suffix, "HED"))
        return menu->GetTitle();
    if (!strcmp(suffix, "RW1"))
        return menu->GetColumnTitle(0);
    if (!strcmp(suffix, "RW2"))
        return menu->GetColumnTitle(1);
    for (BYTE row = 0; row < 12; ++row)
    {
        if (!strcmp(suffix, &g_menuItemKeys[row * 2][4]))
            return menu->GetItem(0, row);
        if (!strcmp(suffix, &g_menuItemKeys[row * 2 + 1][4]))
            return menu->GetItem(1, row);
    }
    return 0;
}

// 0x000081c0
// 0x00008880 scalar deleting destructor
CMenuPool::~CMenuPool()
{
    if (currentMenu != 128)
        menus[currentMenu]->Hide();
    for (BYTE i = 0; i < 128; ++i)
        if (menus[i])
        {
            delete menus[i];
            menus[i] = 0;
        }
}

// 0x00008200
void CMenuPool::Process()
{
    if (currentMenu == 128)
        return;
    KeyPad* keys = KeyStuff::GetInternalKeys();
    RakClientInterface* client = g_pNetGame->GetRakClient();
    if (keys->keys1[16] && !keys->keys2[16])
    {
        BYTE row = menus[currentMenu]->GetActiveRow();
        if (row != 0xff)
        {
            pendingClose = 1;
            RakNet::BitStream stream;
            stream.Write(row);
            client->RPC(const_cast<int*>(&g_menuSelectedRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
        }
    }
    else if (keys->keys1[15] && !keys->keys2[15])
    {
        pendingClose = 1;
        client->RPC(const_cast<int*>(&g_menuExitedRpc), (RakNet::BitStream*)0, HIGH_PRIORITY, RELIABLE, 0, false);
    }
    else if (pendingClose)
    {
        Hide(currentMenu);
        pendingClose = 0;
    }
}

char g_menuItemKeys[24][MAX_MENU_TEXT + 1] = {"SAMP000", "SAMP100", "SAMP001", "SAMP101", "SAMP002", "SAMP102", "SAMP003", "SAMP103", "SAMP004", "SAMP104", "SAMP005", "SAMP105",
                                            "SAMP006", "SAMP106", "SAMP007", "SAMP107", "SAMP008", "SAMP108", "SAMP009", "SAMP109", "SAMP010", "SAMP110", "SAMP011", "SAMP111"};
