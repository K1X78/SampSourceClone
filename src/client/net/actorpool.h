#ifndef SAMP_ACTOR_POOL_H
#define SAMP_ACTOR_POOL_H
#include "game/actor.h"
#include <windows.h>
#pragma pack(push, 1)
// Packed native creation request; custom model is separate from constructor model.
struct ActorCreateInfo
{
    WORD id;
    int model, customModel;
    CVector position;
    float heading, health;
    BYTE invulnerable;
};
typedef char NativeActorCreateInfoExtent[(sizeof(ActorCreateInfo) == 31) ? 1 : -1];
class CActorPool
{
    typedef char ActorBackendOffset[(offsetof(CActor, m_pGamePed) == 0x48) ? 1 : -1];
    typedef char ActorInvulnerableOffset[(offsetof(CActor, invulnerable) == 0x55) ? 1 : -1];
    int largestId;
    CActor* actors[1000];
    DWORD active[1000];
    void* peds[1000];
    // Observed per-slot DWORDs; semantic roles remain unresolved. Constructor leaves both untouched.
    DWORD state2ee4[1000];
    DWORD state3e84[1000];

public:
    // Verified entry (0x1610, the one out-of-line copy); external SAMP-API1615
    // points inside its first comparison. Every native caller expands it.
    CActor* Get(WORD id)
    {
        return id < 1000 && active[id] ? actors[id] : 0;
    }
    // Raw active DWORD, not normalized to bool.
    BOOL DoesExist(WORD id);
    // Fourth float is copied raw into native ray records; semantic role unresolved.
    WORD FindInRay(float maxCameraDistance, const CVector* origin, const CVector* end, float rayValue);
    BOOL Create(const ActorCreateInfo* info);
    CActorPool();
    ~CActorPool();
    void UpdateLargestId();
    BOOL Delete(WORD id);
    void UnusedStub(DWORD, DWORD);
    // ID in AX; native failure preserves the high half of the EAX counter.
    WORD Find(void* ped);
};
#pragma pack(pop)
typedef char NativeActorPoolExtent[(sizeof(CActorPool) == 0x4e24) ? 1 : -1];
#endif
