#ifndef SAMP_TEXTDRAW_SELECTION_H
#define SAMP_TEXTDRAW_SELECTION_H
#include <windows.h>
#pragma pack(push, 1)
class CTextDrawSelection
{
public:
    CTextDrawSelection();
    DWORD enabled, hoverColor;
    WORD hoveredId;
    // 0x0000e580
    DWORD IsEnabled() { return enabled; }
    void Enable(DWORD color);
    void UpdateHovered();
    void SendNotification();
    void ResetTextDraws();
    BOOL MsgProc(UINT message, WPARAM wparam, LPARAM lparam);
    void Disable();
    void Process();
};
#pragma pack(pop)
typedef char NativeTextDrawSelectionSize[(sizeof(CTextDrawSelection) == 10) ? 1 : -1];
extern const int g_textDrawClickRpc;
#endif
