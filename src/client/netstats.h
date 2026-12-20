#ifndef SAMP_CLIENT_NETSTATS_H
#define SAMP_CLIENT_NETSTATS_H
#include <stddef.h>
#include <windows.h>
struct IDirect3DDevice9;
class CNetStats
{
public:
    DWORD lastTotalSent, lastTotalReceived, lastUpdateTick, uploadRate, downloadRate;
    IDirect3DDevice9* device;
    CNetStats(IDirect3DDevice9* device);
    void Draw();
};
typedef char NetStatsExtent[(sizeof(CNetStats) == 24) ? 1 : -1];
typedef char NetStatsTickOffset[(offsetof(CNetStats, lastUpdateTick) == 8) ? 1 : -1];
// Native buffers have unsafe writes/concatenations; overflow adjacency is unproven.
extern char g_netStatsLine[1024];
extern char g_netStatsScratch[16384];
extern char g_netStatsDisplay[16384];
extern DWORD g_netStatsShotCompMode;
extern const char g_netStatsRatesFormat[49];
// 0x0011b858
extern const char g_netStatsModelsFormat[140];
extern const char g_netStatsOnFootFormat[22];
extern const char g_netStatsInCarFormat[21];
extern const char g_netStatsMemoryFormat[46];
extern const char g_netStatsProcessFormat[37];
extern const char g_netStatsTitle[21];
#endif
