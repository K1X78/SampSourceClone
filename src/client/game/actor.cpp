#include "game/actor.h"
#include "game/game.h"
#include "game/playerped.h"
#include "game/scripting.h"
#include "game/util.h"
#include "main.h"
#include <string.h>
// 0x000ec2a8
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorKillCommand = {0x321, "i"}
;
// 0x000ec26c
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorImmunityCommand = {0x2ab, "iiiiii"}
;
// 0x000ec2bc
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorAnimationCommand = {0x812, "issfiiiii"}
;
// 0x00143fcc
__declspec(selectany) void* g_actorTaskBackend;
// 0x000ec258
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorCreateCommand = {0x9a, "iifffv"}
;
// 0x000ec294
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorHeadingCommand = {0x173, "if"}
;
// 0x000ec280
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorConfigurationCommand = {0x446, "ii"}
;
// 0x000ec2d0
extern __declspec(selectany) const Scripting::OpcodeInfo g_actorTaskFlagsCommand = {0x60b, "ii"}
;

// 0x0009c2b0
CActor::CActor(int model, float x, float y, float z, float heading)
{
    m_pGamePed = 0;
    m_nHandle = 0;
    invulnerable = 0;
    DWORD handle = 0;
    if (!g_pGame->IsModelAvailable(model))
    {
        g_pGame->RequestModel(model, 2);
        g_pGame->LoadRequestedModels();
        if (!g_pGame->IsModelAvailable(model))
        {
            do
            {
                ::Sleep(1);
            }
            while (!g_pGame->IsModelAvailable(model));
        }
    }
    Scripting::ProcessCommand(&g_actorCreateCommand, 5, model, (double)x, (double)y, (double)(z - 1.0f), &handle);
    Scripting::ProcessCommand(&g_actorHeadingCommand, handle, (double)heading);
    m_nHandle = handle;
    m_pGamePed = (GtaPed*)GamePoolPedGetAt(handle);
    m_pGameEntity = m_pGamePed;
    Scripting::ProcessCommand(&g_actorConfigurationCommand, m_nHandle, 0);
    Scripting::ProcessCommand(&g_actorTaskFlagsCommand, m_nHandle, 0x10006);
}

// 0x0009c400
void CActor::Destroy()
{
    void* saved = m_pGamePed;
    // GTA SA virtual address: excluded backend vtable.
    if (saved && GamePoolPedGetAt(m_nHandle) && m_pGamePed->vtable != GTA_VTABLE_DELETED)
    {
        // clang-format off
        __asm {mov ecx,saved}
        __asm {mov ebx,[ecx]}
        __asm {push 1}
        __asm {call dword ptr [ebx]} // clang-format on
        m_pGamePed = 0;
        m_pGameEntity = 0;
        return;
    }
    m_nHandle = 0;
    m_pGamePed = 0;
    m_pGameEntity = 0;
}

// 0x0009c460
void CActor::PerformAnimation(const char* name, const char* library, float speed, DWORD loop, DWORD lockX, DWORD lockY, DWORD freeze, int time)
{
    int attempts = 0;
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    if (_stricmp(library, g_pedBlockedAnimationLibrary) == 0)
        return;
    if (!g_pGame->IsAnimationLoaded(library))
    {
        g_pGame->RequestAnimation(library);
        if (!g_pGame->IsAnimationLoaded(library))
        {
            do
            {
                ::Sleep(1);
                if (++attempts == 15)
                    return;
            }
            while (!g_pGame->IsAnimationLoaded(library));
        }
    }
    Scripting::ProcessCommand(&g_actorAnimationCommand, m_nHandle, name, library, (double)speed, loop, lockX, lockY, freeze, time);
}

// 0x0009c530
DWORD GameClearActorTasks()
{
    // GTA SA virtual address: task clearing backend, thiscall with argument1.
    // clang-format off
    __asm {
        mov edx,g_actorTaskBackend
        mov ecx,[edx+0x47c]
        push 1
        mov eax,0x601640
        call eax
    }
    // clang-format on
    return 1;
}

// 0x0009c550
void CActor::ClearTasks()
{
    g_actorTaskBackend = m_pGamePed;
    if (g_actorTaskBackend)
        GameClearActorTasks();
}

// 0x0009c570
void CActor::SetRotation(float heading)
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    float radians = GameHeadingToRadians(heading);
    m_pGamePed->targetRotation = radians;
}

// 0x0009c5b0
float CActor::GetHealth()
{
    if (!m_pGamePed)
        return 0.0f;
    return m_pGamePed->health;
}

// 0x0009c5d0
void CActor::SetHealth(float health)
{
    if (!m_pGamePed)
        return;
    memcpy(&m_pGamePed->health, &health, 4);
    if (m_pGamePed->health <= 0.0f)
        Scripting::ProcessCommand(&g_actorKillCommand, m_nHandle);
}

// 0x0009c610
float CActor::GetArmour()
{
    if (!m_pGamePed)
        return 0.0f;
    return m_pGamePed->armour;
}

// 0x0009c630
void CActor::SetArmour(float armour)
{
    if (m_pGamePed)
        memcpy(&m_pGamePed->armour, &armour, 4);
}

// 0x0009c650
DWORD CActor::GetBackendFlags()
{
    if (!m_pGamePed)
        return 0;
    return m_pGamePed->pedFlags;
}

// 0x0009c660
void CActor::SetBackendFlags(DWORD flags)
{
    if (m_pGamePed)
        m_pGamePed->pedFlags = flags;
}

// 0x0009c680
BOOL CActor::IsDead()
{
    return !m_pGamePed || !(m_pGamePed->health > 0.0f);
}

// 0x0009c6b0
BYTE CActor::GetBackendByte530()
{
    return (BYTE)m_pGamePed->state;
}

// 0x0009c6c0
void CActor::SetBackendByte530(BYTE value)
{
    if (m_pGamePed)
        m_pGamePed->state = value;
}

// 0x0009c6e0
DWORD CActor::HasBackendFlag100()
{
    if (!m_pGamePed)
        return 0;
    return (m_pGamePed->pedFlags >> 8) & 1;
}

// 0x0009c700
void CActor::SetInvulnerable(BYTE enabled)
{
    if (!m_pGamePed)
        return;
    invulnerable = enabled;
    if (enabled)
        Scripting::ProcessCommand(&g_actorImmunityCommand, m_nHandle, 1, 1, 1, 1, 1);
    else
        Scripting::ProcessCommand(&g_actorImmunityCommand, m_nHandle, 0, 0, 0, 1, 0);
}

// 0x0009c750
// 0x0009c7a0 scalar deleting destructor
CActor::~CActor()
{
    Destroy();
}
