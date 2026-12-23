#ifndef SAMP_OBJECT_SELECTION_H
#define SAMP_OBJECT_SELECTION_H
#include <windows.h>
#pragma pack(push, 1)
class CObjectSelection
{
public:
    DWORD enabled;
    WORD objectId;
    WORD DefineObject();
    // 0x0000e590
    DWORD IsEnabled() { return enabled; }
    void DrawLabels();
    void SendNotification();
    BOOL MsgProc(UINT message, WPARAM wparam, LPARAM lparam);
    void Enable(BOOL enabled);
    CObjectSelection();
    void Draw();
};
#pragma pack(pop)
typedef char ObjectSelectionExtent[(sizeof(CObjectSelection) == 6) ? 1 : -1];
extern const float g_objectSelectionMaxDistance;
extern const char g_objectSelectionLabelFormat[36];
extern const int g_objectSelectionRpc;
#endif
