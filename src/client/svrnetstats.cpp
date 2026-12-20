#include "svrnetstats.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x0016c7f8
__declspec(selectany) DWORD g_srvNetStatsHistory[74];
// The buffers of the server stats text, unused since Draw is a RET
// (0x0016c920..0x00174d20, as CNetStats's)
// 0x0016c920
__declspec(selectany) char g_srvNetStatsLine[1024];
// 0x0016cd20
__declspec(selectany) char g_srvNetStatsScratch[16384];
// 0x00170d20
__declspec(selectany) char g_srvNetStatsDisplay[16384];
// 0x00070cc0
CSrvNetStats::CSrvNetStats(IDirect3DDevice9* device)
{
    DWORD* state = (DWORD*)nativeState;
    state[2] = GetTickCount();
    state[1] = 0;
    state[0] = 0;
    state[4] = 0;
    state[3] = 0;
    state[5] = (DWORD)device;
    memset(g_srvNetStatsHistory, 0, sizeof(g_srvNetStatsHistory));
}

// The original DL function is RET. This is native disabled behavior,
// not a stand-in for an unrecovered renderer.
// 0x00070d00
void CSrvNetStats::Draw() {}
