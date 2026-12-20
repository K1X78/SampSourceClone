#ifndef SAMP_PLAYER_POOL_H
#define SAMP_PLAYER_POOL_H
#include "playerinfo.h"
#include <stddef.h>
#include <string>
#include <windows.h>
#include "compat/vc7string.hpp"
// Packed native pool; inclusive ID1004 accesses retain observed adjacent storage behavior.
class CRemotePlayer;
class CLocalPlayer;
class CObject;
struct CVector;
#pragma pack(push, 1)
class CPlayerPool
{
public:
    // 0x0000e340
    void SetScore(WORD id, int value)
    {
        if (id == localId)
        {
            localScore = value;
            return;
        }
        if (id > 1004)
            return;
        if (players[id])
            players[id]->SetScore(value);
    }
    // 0x0000e380
    void SetPing(WORD id, DWORD value)
    {
        if (id == localId)
        {
            localPing = value;
            return;
        }
        if (id > 1004)
            return;
        if (players[id])
            players[id]->SetPing(value);
    }

    // 0x0000e330
    void SetLocalId(WORD id) { localId = id; }

    // ECX and stack arguments unused; original class ownership is not established.
    // 0x00002dd0
    int GetLargestId() { return largestId; }
    // 0x00002de0
    WORD GetLocalId() { return localId; }

    // Descriptive name: native returns a raw player-info pointer, not a BOOL.
    // Native accepts adjacent ID1004 without checking connected state.
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x000010d0
    CPlayerInfo* GetPlayerInfo(WORD player)
    {
        if (player > 1004 || !players[player])
            return 0;
        return players[player];
    }
    // 0x0000a1d0
    const char* GetLocalPlayerName() { return localName.c_str(); }
    // Native adjusts this by2 to the embedded VC7 string; external B580 anchor does not.
    // 0x0000b5e0
    void SetLocalPlayerName(const char* text) { localName.assign(text, strlen(text)); }
    // Raw slot write, including adjacent ID1004; no ownership/connected-state change.
    void SetAt(WORD player, CPlayerInfo* info);
    BOOL Process();
    // Fourth raw word is copied into both native ray records.
    WORD FindInRay(float maxCameraDistance, const CVector* origin, const CVector* end, float rayValue);
    WORD localId;
    samp::client::compat::Vc7String localName;
    CLocalPlayer* local;
    int largestId;
    CPlayerInfo* players[1004];
    DWORD connected[1004];
    DWORD savedCollision[1004];
    DWORD localPing;
    int localScore;
    // Connected slots must equal1, not merely be nonzero.
    void Deactivate();
    // Native admits adjacent ID1004, without a connected-state requirement.
    // 0x0001da50
    void SetName(WORD player, const char* text);
    CPlayerPool();
    ~CPlayerPool();
    // Native constructs the info before validating the inclusive ID1004.
    BOOL Create(WORD id, const char* name, DWORD npc);
    // Native reason word is ignored; this entry pops eight bytes.
    BOOL Delete(WORD id, BYTE reason);
    void UpdateLargestId();
    void ForceCollision();
    void RestoreCollision();
    int GetCount(BOOL includeFlagged);
    // 0x0006e290
    int GetScore(WORD player)
    {
        if (player > 1004)
            return 0;
        if (!players[player])
            return 0;
        return players[player]->GetScore();
    }
    // 0x0006e2b0
    DWORD GetPing(WORD player)
    {
        if (player > 1004)
            return 0;
        if (!players[player])
            return 0;
        return players[player]->GetPing();
    }
    // 0x0006e2e0
    int GetLocalScore() { return localScore; }
    // 0x0006e2f0
    DWORD GetLocalPing() { return localPing; }
    // MSVC small-string storage; native accepts the adjacent ID1004 as well.
    // 0x000170d0
    const char* GetName(WORD player)
    {
        if (player == localId)
            return localName.c_str();
        if (player > 1004)
            return 0;
        if (!players[player])
            return 0;
        return players[player]->GetName();
    }
    // Local accessories first, then connected remote-player accessories.
    CObject* FindAccessory(void* backend);
    // Local pose/accessories first, then remote slots whose connected DWORD equals1.
    void Native013840();
    // Matches the GTA ped backend and retains live pool reloads after backend calls.
    WORD Find(void* ped);
    // Native accepts player <=1004; allocation adjacency is not established here.
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x000010f0
    CRemotePlayer* GetPlayer(WORD player)
    {
        if (player <= 1004)
        {
            CPlayerInfo* entry = players[player];
            if (entry)
                return entry->GetRemotePlayer();
        }
        return 0;
    }
    // 0x00001a80
    CLocalPlayer* GetLocalPlayer() { return local; }
    // Returns the raw slot DWORD, not a normalized bool.
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x000010b0
    DWORD IsConnected(WORD player)
    {
        if (player >= 1004)
            return 0;
        return *(DWORD*)((BYTE*)this + 0xfd6 + player * 4);
    }
    // Raw player-info DWORD +4; broader flag semantics not established.
    // 0x0000e300
    DWORD GetPlayerInfoFlag(WORD player)
    {
        if (player > 1004)
            return 0;
        if (!players[player])
            return 0;
        return players[player]->GetNpcFlag();
    }
};
#pragma pack(pop)
// Native callers expand the lookup in place; there is no standalone copy.
#define PLAYER_POOL_GET_PLAYER_AT(pool, player)     ((WORD)(player) <= 1004 && *(BYTE**)((BYTE*)(pool) + 0x26 + (WORD)(player) * 4)          ? *(CRemotePlayer**)(*(BYTE**)((BYTE*)(pool) + 0x26 + (WORD)(player) * 4) + 8)          : (CRemotePlayer*)0)
typedef char PlayerPoolLocalNameOffset[(offsetof(CPlayerPool, localName) == 2) ? 1 : -1];
typedef char PlayerPoolLocalOffset[(offsetof(CPlayerPool, local) == 0x1e) ? 1 : -1];
typedef char PlayerPoolPlayersOffset[(offsetof(CPlayerPool, players) == 0x26) ? 1 : -1];
typedef char PlayerPoolConnectedOffset[(offsetof(CPlayerPool, connected) == 0xfd6) ? 1 : -1];
typedef char PlayerPoolCollisionOffset[(offsetof(CPlayerPool, savedCollision) == 0x1f86) ? 1 : -1];
typedef char PlayerPoolExtent[(sizeof(CPlayerPool) == 0x2f3e) ? 1 : -1];
extern DWORD g_playerPoolProcessCount;
extern const char g_playerPoolRemoteException[];
extern const char g_playerPoolLocalException[];
#endif

#ifndef SAMP_CACHED_ACTIVE_PLAYER_COUNT_H
#define SAMP_CACHED_ACTIVE_PLAYER_COUNT_H
extern DWORD g_cachedActivePlayerCount;
extern DWORD g_activePlayerCountCountdown;
// No this pointer consumed; original class ownership not established.
DWORD GetCachedActivePlayerCount();
#endif
