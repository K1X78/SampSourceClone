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
    // 0x0006e830
    int GetScore() { return score; }
    // 0x0006e840
    DWORD GetPing() { return ping; }
    // Native VC7 string length is at info+0x28; no terminator scan.
    DWORD GetNameLength() { return (DWORD)name.size(); }
    // 0x000175b0
    const char* GetName() { return name.c_str(); }
    // 0x0000e440
    DWORD GetNpcFlag() { return npc; }
    // 0x0000e450
    void SetScore(int value) { score = value; }
    // 0x0000e460
    void SetPing(DWORD value) { ping = value; }
    // 0x000010a0
    CRemotePlayer* GetRemotePlayer() { return remote; }

    DWORD unknown00;
    int score;
    DWORD npc;
    DWORD ping;
    CRemotePlayer* remote;
    samp::client::compat::Vc7String name;
    // 0x0001df60
    void SetName(const char* text);
    CPlayerInfo(const char* name, DWORD npc);
    ~CPlayerInfo();
};
#pragma pack(pop)
typedef char PlayerInfoStringExtent[(sizeof(samp::client::compat::Vc7String) == 28) ? 1 : -1];
typedef char PlayerInfoNameOffset[(offsetof(CPlayerInfo, name) == 0x14) ? 1 : -1];
typedef char PlayerInfoExtent[(sizeof(CPlayerInfo) == 0x30) ? 1 : -1];
#endif
