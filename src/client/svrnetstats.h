#ifndef SAMP_SERVER_NETSTATS_H
#define SAMP_SERVER_NETSTATS_H
#include <windows.h>
struct IDirect3DDevice9;
class CSrvNetStats
{
public:
    // Observed allocation extent, not a complete recovered interface.
    BYTE nativeState[0x18];
    CSrvNetStats(IDirect3DDevice9* device);
    void Draw();
};
extern DWORD g_srvNetStatsHistory[74];
#endif
