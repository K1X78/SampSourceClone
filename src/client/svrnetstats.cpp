#include "svrnetstats.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x0012e968
__declspec(selectany) DWORD g_srvNetStatsHistory[74];
// The buffers of the server stats text, unused since Draw is a RET
// (0x0012ea90..0x00136e90, as CNetStats's)
// 0x0012ea90
__declspec(selectany) char g_srvNetStatsLine[1024];
// 0x0012ee90
__declspec(selectany) char g_srvNetStatsScratch[16384];
// 0x00132e90
__declspec(selectany) char g_srvNetStatsDisplay[16384];
// 0x00071220
CSrvNetStats::CSrvNetStats(IDirect3DDevice9* device)
{
    updateTime = GetTickCount();
    bytesSent = 0;
    bytesReceived = 0;
    sendRate = 0;
    receiveRate = 0;
    this->device = device;
    memset(g_srvNetStatsHistory, 0, sizeof(g_srvNetStatsHistory));
}

// The original DL function is RET. This is native disabled behavior,
// not a stand-in for an unrecovered renderer.
// 0x00071260
void CSrvNetStats::Draw() {}
