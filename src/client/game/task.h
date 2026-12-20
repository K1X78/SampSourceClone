#ifndef SAMP_GAME_TASK_H
#define SAMP_GAME_TASK_H
#include <stddef.h>
#include <windows.h>
class CPed;
struct CVector;
#pragma pack(push, 1)
// samp.dll vtable RVA: 0x0011f434; seven slots, allocated extent 16 bytes.
class CTask
{
public:
    BOOL m_bSelfCreated;
    CPed* m_pPlayerPed;
    BYTE* m_pTaskType;
    __declspec(noinline) CTask();
    CTask(DWORD size);
    CTask(BYTE* task);
    virtual ~CTask();
    void Create(DWORD size) throw();
    void Create(BYTE* task) throw();
    virtual CTask* CreateCopy();
    virtual void Destroy();
    virtual void ApplyToPed(CPed* ped);
    virtual DWORD GetID();
    virtual BOOL IsDestroyed();
    virtual BOOL IsSimple();
};
#pragma pack(pop)
typedef char TaskSize[(sizeof(CTask) == 16) ? 1 : -1];
typedef char TaskBackendOffset[(offsetof(CTask, m_pTaskType) == 12) ? 1 : -1];
typedef char TaskPedOffset[(offsetof(CTask, m_pPlayerPed) == 8) ? 1 : -1];
// samp.dll vtable RVA: 0x0011f450
class CTaskJetpack : public CTask
{
public:
    CTaskJetpack();
    CTaskJetpack(BYTE* task);
    virtual ~CTaskJetpack();
};
// samp.dll vtable RVA: 0x0011f46c
class CTaskTakeDamageFall : public CTask
{
public:
    CTaskTakeDamageFall(DWORD fallType, DWORD number);
#if _MSC_VER >= 1400
    virtual ~CTaskTakeDamageFall();
#endif
};
typedef char JetpackWrapperSize[(sizeof(CTaskJetpack) == 16) ? 1 : -1];
typedef char FallWrapperSize[(sizeof(CTaskTakeDamageFall) == 16) ? 1 : -1];
// Descriptive wrapper names inferred from established GTA backend identities.
// samp.dll vtable RVA: 0x0011f488
class CTaskUseGoggles : public CTask
{
public:
    CTaskUseGoggles();
#if _MSC_VER >= 1400
    virtual ~CTaskUseGoggles();
#endif
};
// samp.dll vtable RVA: 0x0011f4a4
class CTaskGoToPoint : public CTask
{
public:
    // Full native DWORD flag words are forwarded without bool normalization.
    CTaskGoToPoint(DWORD moveState, const CVector* target, float radius, DWORD moveTowards, DWORD finalFlag);
#if _MSC_VER >= 1400
    virtual ~CTaskGoToPoint();
#endif
};
// samp.dll vtable RVA: 0x0011f4c0
class CTaskKillPedOnFootArmed : public CTask
{
public:
    // Wrapper argument order differs from the GTA constructor. Target is opaque GTA ped.
    CTaskKillPedOnFootArmed(DWORD competence, DWORD duckTime, DWORD duckChance, DWORD duckingConditions, void* target);
#if _MSC_VER >= 1400
    virtual ~CTaskKillPedOnFootArmed();
#endif
};
typedef char GogglesWrapperSize[(sizeof(CTaskUseGoggles) == 16) ? 1 : -1];
typedef char GoToWrapperSize[(sizeof(CTaskGoToPoint) == 16) ? 1 : -1];
typedef char KillPedWrapperSize[(sizeof(CTaskKillPedOnFootArmed) == 16) ? 1 : -1];
#endif
