#ifndef SAMP_RECOVERED_KEYSTUFF_H
#define SAMP_RECOVERED_KEYSTUFF_H
#include <windows.h>
// Buttons of GTA's pad, in the game's order.
enum PadButton
{
    PAD_DPAD_UP = 8,
    PAD_SQUARE = 14,
    PAD_CROSS = 16,
    PAD_SHOCK_LEFT = 18
};
struct KeyPad
{
    WORD keys1[24], keys2[24];  // now and in the previous frame
    BYTE opaque[212];
};
typedef char KeyPadExtent[(sizeof(KeyPad) == 308) ? 1 : -1];
extern KeyPad* g_keysInternal;
extern BYTE* g_keysDriveLeft;
extern BYTE* g_keysDriveRight;
extern KeyPad g_keysLocal;
extern KeyPad g_keysPlayers[210];
extern BYTE g_keysSavedDriveLeft;
extern BYTE g_keysSavedDriveRight;
namespace KeyStuff
{
void Initialize();
void UpdateKeys();
void ApplyLocalKeys();
void SetKeys(int player, const KeyPad* keys);
void ApplyPlayerKeys(int player);
KeyPad* GetInternalKeys();
KeyPad* GetLocalKeys();
KeyPad* GetPlayerKeys(int player);
void ResetKeys(int player);
void ResetInternalKeys();
} // namespace KeyStuff
#endif
