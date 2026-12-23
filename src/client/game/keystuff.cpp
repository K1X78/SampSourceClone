#include "game/util.h"
#include "game/keystuff.h"
#include "NetworkTypes.h"
// 0x00113b48
DWORD g_playerDefaultColors[1000] = {
#include "game/player_color_values.inc"
};
KeyPad* g_keysInternal = (KeyPad*)0x00B73458;
// 0x00114aec
BYTE* g_keysDriveLeft = (BYTE*)0x00B6F1A4;
// 0x00114af0
BYTE* g_keysDriveRight = (BYTE*)0x00B6F1A5;
// 0x001527c8
__declspec(selectany) KeyPad g_keysLocal;
// 0x00152900
__declspec(selectany) KeyPad g_keysPlayers[210];
// 0x001625a8
__declspec(selectany) BYTE g_keysSavedDriveLeft;
// 0x001625a9
__declspec(selectany) BYTE g_keysSavedDriveRight;
// 0x00151828
__declspec(selectany) DWORD g_playerColors[1000];

// 0x000a7210
void __stdcall PlayerColors::Set(DWORD index, DWORD color)
{
    if (index < sizeof(g_playerColors))
        g_playerColors[index] = color;
}

// 0x000a7230
DWORD __stdcall PlayerColors::Get(DWORD index)
{
    if (index == 1004)
        return 0x89a4c440;
    if (index == 1005)
        return 0xaa0000ff;
    if (index == 1006)
        return 0xe2c063ff;
    if (index < sizeof(g_playerColors))
        return g_playerColors[index];
    return index;
}

// 0x000a7280
void PlayerColors::Initialize()
{
    memcpy(g_playerColors, g_playerDefaultColors, sizeof(g_playerColors));
}

// 0x000a72a0
void KeyStuff::Initialize()
{
    memset(&g_keysLocal, 0, sizeof(g_keysLocal));
    memset(g_keysPlayers, 0, sizeof(g_keysPlayers));
}
// 0x000a72c0
void KeyStuff::UpdateKeys()
{
    memcpy(&g_keysLocal, g_keysInternal, sizeof(KeyPad));
    g_keysSavedDriveLeft = *g_keysDriveLeft;
    g_keysSavedDriveRight = *g_keysDriveRight;
}
// 0x000a7300
void KeyStuff::ApplyLocalKeys()
{
    memcpy(g_keysInternal, &g_keysLocal, sizeof(KeyPad));
    *g_keysDriveLeft = g_keysSavedDriveLeft;
    *g_keysDriveRight = g_keysSavedDriveRight;
}
// 0x000a7340
void KeyStuff::SetKeys(int player, const KeyPad* keys)
{
    memcpy(&g_keysPlayers[player], keys, sizeof(KeyPad));
}
// 0x000a7360
void KeyStuff::ApplyPlayerKeys(int player)
{
    memcpy(g_keysInternal, &g_keysPlayers[player], sizeof(KeyPad));
    *g_keysDriveLeft = g_keysPlayers[player].keys1[5] != 0;
    *g_keysDriveRight = g_keysPlayers[player].keys1[7] != 0;
}
// 0x000a73b0
KeyPad* KeyStuff::GetInternalKeys()
{
    return g_keysInternal;
}
// 0x000a73c0
KeyPad* KeyStuff::GetLocalKeys()
{
    return &g_keysLocal;
}
// 0x000a73d0
KeyPad* KeyStuff::GetPlayerKeys(int player)
{
    return &g_keysPlayers[player];
}
// 0x000a73e0
void KeyStuff::ResetKeys(int player)
{
    memset(&g_keysPlayers[player], 0, sizeof(KeyPad));
}
// 0x000a7400
void KeyStuff::ResetInternalKeys()
{
    memset(g_keysInternal, 0, 96);
}
