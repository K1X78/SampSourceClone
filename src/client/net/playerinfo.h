#ifndef SAMP_PLAYERINFO_H
#define SAMP_PLAYERINFO_H
#include <stddef.h>
#include <string>
#include <windows.h>
#include "compat/vc7string.hpp"
class CRemotePlayer;
#pragma pack(push, 1)
class CPlayerInfo
{
public:
    // 0x0006e270
    int GetScore() { return score; }
    // 0x0006e280
    DWORD GetPing() { return ping; }
    // Native VC7 string length is at info+24; no terminator scan.
    // 0x0006e300
    DWORD GetNameLength() { return (DWORD)name.size(); }
    // 0x000170c0
    const char* GetName() { return name.c_str(); }
    // 0x0000e2d0
    DWORD GetNpcFlag() { return npc; }
    // 0x0000e2e0
    void SetScore(int value) { score = value; }
    // 0x0000e2f0
    void SetPing(DWORD value) { ping = value; }
    // 0x000010a0
    CRemotePlayer* GetRemotePlayer() { return remote; }

    int score;
    DWORD npc;
    CRemotePlayer* remote;
    DWORD ping;
    samp::client::compat::Vc7String name;
    // 0x0001da20
    void SetName(const char* text);
    CPlayerInfo(const char* name, DWORD npc);
    ~CPlayerInfo();
};
#pragma pack(pop)
typedef char PlayerInfoStringExtent[(sizeof(samp::client::compat::Vc7String) == 28) ? 1 : -1];
typedef char PlayerInfoNameOffset[(offsetof(CPlayerInfo, name) == 0x10) ? 1 : -1];
typedef char PlayerInfoExtent[(sizeof(CPlayerInfo) == 0x2c) ? 1 : -1];
#endif
