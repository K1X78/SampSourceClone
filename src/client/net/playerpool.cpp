#include "net/playerpool.h"
#include "main.h"
#include "net/netgame.h"
#include "net/playerinfo.h"
#include <string.h>
#include "NetworkTypes.h"
DWORD GetCachedActivePlayerCount();
#include "game/game.h"
#include "game/playerped.h"
#include "net/actorpool.h"
#include "net/localplayer.h"
#include "net/playerinfo.h"
#include "net/remoteplayer.h"
// 0x0013c428: quit reason names (no code reads them)
char g_playerQuitReasons[3][32] = { "Timeout", "Leaving", "Kicked" };
// 0x00156b84
__declspec(selectany) DWORD g_playerPoolProcessCount;
// 0x0011817c
extern __declspec(selectany) const char g_playerPoolRemoteException[] = "s001";
// 0x00118174
extern __declspec(selectany) const char g_playerPoolLocalException[] = "s002";
// 0x00156ac0
__declspec(selectany) DWORD g_cachedActivePlayerCount;
// 0x00156ac4
__declspec(selectany) DWORD g_activePlayerCountCountdown;
struct OfficialUnusedString : public std::string
{
    std::string& AssignText(const char* text);
};

// 0x00003ff0
DWORD GetCachedActivePlayerCount()
{
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    WORD id = 0;
    if (g_activePlayerCountCountdown)
    {
        --g_activePlayerCountCountdown;
        return g_cachedActivePlayerCount;
    }
    DWORD count = 0;
    g_activePlayerCountCountdown = 30;
    g_cachedActivePlayerCount = count;
    if (pool)
    {
        int largest = pool->GetLargestId();
        for (; (int)id <= largest; ++id)
        {
            if (id < 1004 && pool->connected[id])
            {
                CPlayerInfo* info = pool->players[id];
                CRemotePlayer* remote = info ? info->remote : 0;
                // The native body deliberately has no null-remote guard here.
                if (*(void**)((BYTE*)remote + 4) && *((BYTE*)remote + 0x1a))
                    g_cachedActivePlayerCount = ++count;
            }
        }
    }
    return count;
}

// 0x0000b5b0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
std::string& OfficialUnusedString::AssignText(const char* text)
{
    return assign(text, strlen(text));
}

// 0x00013630
void CPlayerPool::SetAt(WORD player, CPlayerInfo* info)
{
    if (player <= 1004)
        *(CPlayerInfo**)((BYTE*)this + 0x26 + (DWORD)player * 4) = info;
}

// 0x00013650
void CPlayerPool::UpdateLargestId()
{
    int largest = 0;
    for (int id = 0; id < 1004; id++)
        if (connected[id])
            largest = id;
    largestId = largest;
}

// 0x000136c0
BOOL CPlayerPool::Process()
{
    ++g_playerPoolProcessCount;
    for (WORD id = 0; id < 1004; ++id)
        if (connected[id] == 1)
        {
            __try
            {
                GetPlayer(id)->Process();
            }
            __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), g_playerPoolRemoteException))
            {
                if (GetPlayer(id))
                    GetPlayer(id)->Remove();
            }
        }
    __try
    {
        if (local)
            local->Process();
    }
    __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), g_playerPoolLocalException))
    {
        // Native local-player handler performs no cleanup and returns normally.
    }
    return TRUE;
}

// 0x000137c0
WORD CPlayerPool::Find(void* ped)
{
    for (WORD player = 0; player <= largestId; ++player)
    {
        if (IsConnected(player) == 1)
        {
            // Native dereferences the remote player even for inconsistent records.
            CPed* wrapper = GetPlayer(player)->GetPed();
            if (wrapper && wrapper->GetGtaActor() && ped == wrapper->GetGtaActor())
                return GetPlayer(player)->GetId();
        }
    }
    return 0xffff;
}

// 0x00013840
void CPlayerPool::Native013840()
{
    CLocalPlayer* local = this->GetLocalPlayer();
    if (local && local->GetPed())
    {
        local->GetPed()->ProcessAnimationPose();
        local = this->GetLocalPlayer();
        local->GetPed()->ProcessAccessories();
    }
    // Native captures the highest ID once; the WORD counter wraps naturally.
    int highest = largestId;
    for (WORD player = 0; (int)player <= highest; ++player)
    {
        if (player >= 1004 || connected[player] != 1)
            continue;
        CPlayerInfo* entry = players[player];
        CRemotePlayer* remote = entry ? entry->remote : 0;
        // Preserve the native unchecked remote+4 read for inconsistent records.
        if (remote->GetPed())
        {
            remote->GetPed()->ProcessAnimationPose();
            remote->GetPed()->ProcessAccessories();
        }
    }
}

// 0x000138c0
int CPlayerPool::GetCount(BOOL includeFlagged)
{
    int count = 0;
    if (includeFlagged)
    {
        for (int id = 0; id < 1004; id++)
            if (IsConnected(id) == 1)
                count++;
    }
    else
    {
        for (int id = 0; id < 1004; id++)
            if (IsConnected(id) == 1 && !GetPlayerInfo(id)->GetNpcFlag())
                count++;
    }
    return count;
}

// 0x000139f0
void CPlayerPool::Deactivate()
{
    local->m_state.active = 0;
    *(DWORD*)&this->local->m_state.selectedClass = 0;
    for (WORD id = 0; id < 1004; id++)
    {
        if (id < 1004 && connected[id] == 1)
        {
            CRemotePlayer* remote = players[id] ? players[id]->remote : 0;
            remote->m_state.playerState = 0;
            remote->ShowNameTag(1);
        }
    }
}

// 0x00013a40
CObject* CPlayerPool::FindAccessory(void* backend)
{
    CLocalPlayer* local = this->GetLocalPlayer();
    CPed* ped = local ? local->m_state.ped : 0;
    if (ped)
        for (int slot = 0; slot < 10; slot++)
        {
            CEntity* object = (CEntity*)ped->GetAccessory(slot);
            if (object && object->m_pGameEntity == backend)
                return (CObject*)ped->GetAccessory(slot);
        }
    int highest = largestId;
    for (WORD player = 0; (int)player <= highest; ++player)
    {
        if (player >= 1004 || connected[player] != 1)
            continue;
        CPlayerInfo* entry = players[player];
        CRemotePlayer* remote = entry ? entry->remote : 0;
        // Native dereferences remote+4 even for inconsistent records.
        ped = remote->m_state.ped;
        if (!ped)
            continue;
        for (int slot = 0; slot < 10; slot++)
        {
            CEntity* object = (CEntity*)ped->GetAccessory(slot);
            if (object && object->m_pGameEntity == backend)
                return (CObject*)ped->GetAccessory(slot);
        }
    }
    return 0;
}

// 0x00013b50
void CPlayerPool::ForceCollision()
{
    int highest = largestId;
    for (WORD id = 0; (int)id <= highest; id++)
    {
        if (id >= 1004 || connected[id] != 1)
            continue;
        CRemotePlayer* remote = players[id] ? players[id]->remote : 0;
        CPed* ped = remote->GetPed();
        if (ped && !ped->IsInVehicle())
        {
            savedCollision[id] = ped->GetCollisionFlag();
            ped->SetCollisionFlag(TRUE);
        }
    }
}

// 0x00013bd0
void CPlayerPool::RestoreCollision()
{
    int highest = largestId;
    for (WORD id = 0; (int)id <= highest; id++)
    {
        if (id >= 1004 || connected[id] != 1)
            continue;
        CRemotePlayer* remote = players[id] ? players[id]->remote : 0;
        CPed* ped = remote->GetPed();
        if (ped && !ped->IsInVehicle())
        {
            if (savedCollision[id])
                ped->SetCollisionFlag(1);
            else
                ped->SetCollisionFlag(0);
        }
    }
}

// 0x00013c50
WORD CPlayerPool::FindInRay(float maxCameraDistance, const CVector* origin, const CVector* end, float rayValue)
{
    struct RayPoint
    {
        CVector point;
        float value;
        DWORD unknown10;
    };
    RayPoint from, to;
    from.point.x = origin->x;
    from.point.y = origin->y;
    from.point.z = origin->z;
    from.value = rayValue;
    to.point.x = end->x;
    to.point.y = end->y;
    to.point.z = end->z;
    to.value = rayValue;
    float closest = 100000.0f;
    DWORD selected = 0xffff;
    for (int i = 0; i <= largestId; ++i)
    {
        if (!connected[i])
            continue;
        CPed* ped = GetPlayer((WORD)i)->GetPed();
        if (!ped || !ped->DoesExist())
            continue;
        if (!(ped->GetDistanceToCamera() < maxCameraDistance))
            continue;
        CVector centre;
        ped->GetBoundCentre(&centre);
        if (!GameTestEntityLineSphere(&from.point, &to.point, ped->m_pGameEntity, &centre, 1.5f, 1))
            continue;
        float distance = ped->GetDistanceToPoint(origin->x, origin->y, origin->z);
        if (distance < closest)
        {
            closest = distance;
            selected = i;
        }
    }
    return selected;
}

// 0x00013e10
// 0x00013f20 scalar deleting destructor
CPlayerInfo::~CPlayerInfo()
{
    if (remote)
    {
        delete remote;
        remote = 0;
    }
}

// 0x00013e80
CPlayerPool::CPlayerPool()
{
    for (WORD id = 0; id < 1004; id++)
    {
        if (id <= 1004)
            players[id] = 0;
        connected[id] = 0;
    }
    local = new CLocalPlayer;
    localScore = 0;
    localPing = 0;
    localId = 0;
    largestId = 0;
}

// 0x00013f40
BOOL CPlayerPool::Delete(WORD id, BYTE reason)
{
    (void)reason;
    if (id >= 1004 || !connected[id] || !players[id])
        return FALSE;
    if (local && local->IsSpectating() && local->m_state.spectateId == id)
        local->ToggleSpectating(FALSE);
    connected[id] = 0;
    delete players[id];
    players[id] = 0;
    UpdateLargestId();
    return TRUE;
}

// 0x00013fd0
// 0x00008470 scalar deleting destructor
CPlayerPool::~CPlayerPool()
{
    if (local)
        delete local;
    local = 0;
    for (WORD id = 0; id < 1004; id++)
        Delete(id, 0);
}

// 0x00014060
CPlayerInfo::CPlayerInfo(const char* text, DWORD isNpc)
{
    npc = isNpc;
    ping = 0;
    score = 0;
    name.assign(text, strlen(text));
    remote = new CRemotePlayer;
}

// 0x00014100
BOOL CPlayerPool::Create(WORD id, const char* name, DWORD npc)
{
    CPlayerInfo* info = new CPlayerInfo(name, npc);
    if (id > 1004)
        return FALSE;
    BYTE* state = (BYTE*)this;
    CPlayerInfo** slot = (CPlayerInfo**)(state + 0x26 + id * 4);
    *slot = info;
    if (info)
    {
    info->remote->SetId(id);
    if (npc)
    {
        CRemotePlayer* remote = *slot ? (*slot)->remote : 0;
        remote->SetRawFlag1C(1);
    }
    *(DWORD*)(state + 0xfd6 + id * 4) = 1;
    UpdateLargestId();
    return TRUE;
    }
    return FALSE;
}

