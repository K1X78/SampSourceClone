#ifndef SAMP_SERVER_NETSTATS_H
#define SAMP_SERVER_NETSTATS_H
#include <windows.h>
struct IDirect3DDevice9;
class CSrvNetStats
{
public:
    // Only set by the constructor: 0.3.DL doesn't draw these statistics.
    DWORD bytesReceived, bytesSent;
    DWORD updateTime;
    DWORD receiveRate, sendRate;
    IDirect3DDevice9* device;
    CSrvNetStats(IDirect3DDevice9* device);
    void Draw();
};
extern DWORD g_srvNetStatsHistory[74];
#endif
