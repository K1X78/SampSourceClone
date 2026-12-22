#ifndef SAMP_ACTOR_H
#define SAMP_ACTOR_H
#include "game/entity.h"
#pragma pack(push, 1)
// samp.dll vtable RVA: 0x0011e318
class CActor : public CEntity
{
    friend class CActorPool;
    GtaPed* m_pGamePed;
    BYTE unknown4c[9];
    BYTE invulnerable;

public:
    // 0x0000e280
    GtaPed* GetGamePed() { return m_pGamePed; }
    // Five native stack DWORDs; scalar coordinates preserve the 20-byte ABI.
    CActor(int model, float x, float y, float z, float heading);
    void PerformAnimation(const char* name, const char* library, float speed, DWORD loop, DWORD lockX, DWORD lockY, DWORD freeze, int time);
    void ClearTasks();
    virtual ~CActor();
    void Destroy();
    void SetRotation(float heading);
    float GetHealth();
    void SetHealth(float health);
    float GetArmour();
    void SetArmour(float armour);
    DWORD GetBackendFlags();
    void SetBackendFlags(DWORD flags);
    BOOL IsDead();
    BYTE GetBackendByte530();
    void SetBackendByte530(BYTE value);
    DWORD HasBackendFlag100();
    void SetInvulnerable(BYTE enabled);
};
#pragma pack(pop)
typedef char NativeActorExtent[(sizeof(CActor) == 0x56) ? 1 : -1];
extern void* g_actorTaskBackend;
DWORD GameClearActorTasks();
#endif
