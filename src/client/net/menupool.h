#ifndef SAMP_MENUPOOL_H
#define SAMP_MENUPOOL_H
#include "menu.h"
struct RPCParameters;
#pragma pack(push, 1)
// Native allocation is0x402 bytes; current-menu sentinel is128.
class CMenuPool
{
    friend void ScrInitMenu(RPCParameters* parameters);
    CMenu* menus[128];
    DWORD active[128];
    // pendingClose is intentionally untouched by native construction.
    BYTE currentMenu, pendingClose;

public:
    // Native includes ID128, reading a DWORD at400 across the allocation edge.
    // 0x000177b0
    DWORD GetActiveState(BYTE id);
    void Process();
    char* GetTextPointer(const char* suffix);
    CMenuPool();
    ~CMenuPool();
    CMenu* Create(BYTE id, const char* title, float x, float y, BYTE columns, float width1, float width2, const void* interaction);
    BOOL Delete(BYTE id);
    void Show(BYTE id);
    void Hide(BYTE id);
};
#pragma pack(pop)
typedef char NativeMenuPoolExtent[(sizeof(CMenuPool) == 0x402) ? 1 : -1];
extern const int g_menuSelectedRpc;
extern const int g_menuExitedRpc;
#endif
