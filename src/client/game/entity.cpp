#include "game/entity.h"
#include "game/playerped.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include "net/localplayer.h"
#include "game/game.h"
#include "game/scripting.h"
#include "main.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x001181b8
extern __declspec(selectany) const float g_entityRadiansToDegrees = 57.2957763671875f;
// 0x0011c660
extern __declspec(selectany) const float g_entityEulerSign = -1.0f;
// 0x0011b31c
extern __declspec(selectany) const float g_entityBoundaryLift = 0.03999999910593033f;
#include <math.h>
#include "chatwindow.h"
#include "game/game.h"
#include "game/camera.h"
// 0x0011e644
extern __declspec(selectany) const float g_entityUnavailableDistance = 100000.0f;
#include "game/util.h"
// 0x0018de60
__declspec(selectany) GameEntityCollisionShape g_entityCollisionShapeA;
// 0x0018de4c
__declspec(selectany) GameEntityCollisionShape g_entityCollisionShapeB;
// 0x0018de7c
__declspec(selectany) void* g_entityCollisionEntity;
// 0x0011e64c
extern __declspec(selectany) const char g_entityDetachExceptionLabel[5] = "s113";

// 0x0009e950
void CEntity::GetMatrix(CMatrix* matrix)
{
    if (!m_pGameEntity || !m_pGameEntity->matrix)
        return;
    matrix->right.x = m_pGameEntity->matrix->right.x;
    matrix->right.y = m_pGameEntity->matrix->right.y;
    matrix->right.z = m_pGameEntity->matrix->right.z;
    matrix->up.x = m_pGameEntity->matrix->up.x;
    matrix->up.y = m_pGameEntity->matrix->up.y;
    matrix->up.z = m_pGameEntity->matrix->up.z;
    matrix->at.x = m_pGameEntity->matrix->at.x;
    matrix->at.y = m_pGameEntity->matrix->at.y;
    matrix->at.z = m_pGameEntity->matrix->at.z;
    matrix->position.x = m_pGameEntity->matrix->position.x;
    matrix->position.y = m_pGameEntity->matrix->position.y;
    matrix->position.z = m_pGameEntity->matrix->position.z;
}

// 0x0009ea00
void CEntity::SetMatrix(CMatrix matrix)
{
    if (!m_pGameEntity || !m_pGameEntity->matrix)
        return;
    m_pGameEntity->matrix->right.x = matrix.right.x;
    m_pGameEntity->matrix->right.y = matrix.right.y;
    m_pGameEntity->matrix->right.z = matrix.right.z;
    m_pGameEntity->matrix->up.x = matrix.up.x;
    m_pGameEntity->matrix->up.y = matrix.up.y;
    m_pGameEntity->matrix->up.z = matrix.up.z;
    m_pGameEntity->matrix->at.x = matrix.at.x;
    m_pGameEntity->matrix->at.y = matrix.at.y;
    m_pGameEntity->matrix->at.z = matrix.at.z;
    m_pGameEntity->matrix->position.x = matrix.position.x;
    m_pGameEntity->matrix->position.y = matrix.position.y;
    m_pGameEntity->matrix->position.z = matrix.position.z;
}

// 0x0009eac0
void CEntity::UpdateRwFrame()
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED)
    {
        void* object = m_pGameEntity->rwObject;
        CMatrix* matrix = m_pGameEntity->matrix;
        void* entity = m_pGameEntity;
        if (!entity || !object || !matrix)
            return;
        // GTA SA virtual addresses: matrix copy and m_pGameEntity frame update.
        // clang-format off
        __asm {
            mov edx,object
            mov eax,[edx+4]
            add eax,0x10
            push eax
            mov ecx,matrix
            mov edx,0x59ad70
            call edx
            mov ecx,entity
            mov edx,0x532b00
            call edx
        }
        // clang-format on
    }
}

// 0x0009eb20
void CEntity::GetSpeed(CVector* speed)
{
    speed->x = m_pGameEntity->moveSpeed.x;
    speed->y = m_pGameEntity->moveSpeed.y;
    speed->z = m_pGameEntity->moveSpeed.z;
}

// 0x0009eb50
void CEntity::SetSpeed(CVector speed)
{
    m_pGameEntity->moveSpeed.x = speed.x;
    m_pGameEntity->moveSpeed.y = speed.y;
    m_pGameEntity->moveSpeed.z = speed.z;
}

// Pushes the new speed onto the five-entry history and applies the average.
// 0x0009eb80
void CEntity::SetAveragedSpeed(CVector speed)
{
    CVector* entry = &m_aSpeedHistory[3];
    for (int i = 4; i; i--)
    {
        entry->x = entry[1].x;
        entry->y = entry[1].y;
        entry->z = entry[1].z;
        entry--;
    }
    m_aSpeedHistory[4].x = speed.x;
    m_aSpeedHistory[4].y = speed.y;
    m_aSpeedHistory[4].z = speed.z;

    speed.x = speed.y = speed.z = 0.0f;
    for (int n = 0; n < 5; n++)
    {
        speed.x += m_aSpeedHistory[n].x;
        speed.y += m_aSpeedHistory[n].y;
        speed.z += m_aSpeedHistory[n].z;
    }
    speed.x *= 0.2f;
    speed.y *= 0.2f;
    speed.z *= 0.2f;
    m_pGameEntity->moveSpeed.x = speed.x;
    m_pGameEntity->moveSpeed.y = speed.y;
    m_pGameEntity->moveSpeed.z = speed.z;
}

// 0x0009ec70
void CEntity::GetTurnSpeed(CVector* speed)
{
    speed->x = m_pGameEntity->turnSpeed.x;
    speed->y = m_pGameEntity->turnSpeed.y;
    speed->z = m_pGameEntity->turnSpeed.z;
}

// 0x0009eca0
void CEntity::SetTurnSpeed(CVector speed)
{
    m_pGameEntity->turnSpeed.x = speed.x;
    m_pGameEntity->turnSpeed.y = speed.y;
    m_pGameEntity->turnSpeed.z = speed.z;
}

// 0x0009ecd0
void CEntity::ApplyTurnSpeed()
{
    void* entity = m_pGameEntity;
    if (!entity)
        return;
    // GTA SA virtual address: ECX thiscall m_pGameEntity.
    // clang-format off
    __asm {
        mov ecx,entity
        mov eax,0x542e20
        call eax
    }
    // clang-format on
}

// GTA returns raw float bits in EAX, not an ST0 float result.
// 0x0009ecf0
float CEntity::GetDistanceFromCentreOfMassToBaseOfModel()
{
    void* entity = m_pGameEntity;
    float distance = 0.0f;
    if (!entity)
        return 0.0f;
    // GTA SA virtual address: result is raw float bits in EAX.
    // clang-format off
    __asm {
        mov ecx,entity
        mov edx,0x536be0
        call edx
        mov distance,eax
    }
    // clang-format on
    return distance;
}

// 0x0009ed30
void CEntity::GetBoundCentre(CVector* centre)
{
    void* entity = m_pGameEntity;
    if (!entity)
        return;
    // GTA SA virtual address: ECX entity, one callee-popped pointer.
    // clang-format off
    __asm {
        push centre
        mov ecx,entity
        mov edx,0x534250
        call edx
    }
    // clang-format on
}

// GTA callees use their original ECX/stack ABI.
// 0x0009ed60
void CEntity::GetBoundRect(DWORD argument)
{
    void* entity = m_pGameEntity;
    if (!entity)
        return;
    // clang-format off
    // GTA SA virtual address: 0x00534120; ECX=entity, one callee-popped word.
    __asm {
        push argument
        mov ecx,entity
        mov edx,0x534120
        call edx
    }
    // clang-format on
}

// 0x0009ed90
BOOL CEntity::SetModelIndex(int model)
{
    if (!m_pGameEntity)
        return FALSE;
    BOOL loaded = FALSE;
    int polls = 0;
    if (!g_pGame->IsModelAvailable(model) && !GameGetModelData1c(model))
    {
        g_pGame->RequestModel(model, 2);
        g_pGame->LoadRequestedModels();
        while (!g_pGame->IsModelAvailable(model))
        {
            Sleep(1);
            if (++polls > 200)
            {
                if (g_pChat)
                    g_pChat->AddDebugMessage(g_gameModelTimeoutWarning, model);
                return FALSE;
            }
        }
        loaded = TRUE;
    }
    void* entity = m_pGameEntity;
    // GTA SA virtual slots8/5. Native retains the entity and model through both.
    // clang-format off
    __asm {
        mov esi,entity
        mov edi,model
        mov edx,[esi]
        mov ecx,esi
        call dword ptr [edx+0x20]
        mov eax,[esi]
        mov edx,edi
        push edi
        mov ecx,esi
        mov word ptr [esi+0x22],dx
        call dword ptr [eax+0x14]
    }
    // clang-format on
    return loaded;
}

// 0x0009ee70
int CEntity::GetModelIndex()
{
    return m_pGameEntity->model;
}

// 0x0009ee80
void CEntity::Teleport(float x, float y, float z)
{
    GtaPhysical* entity = m_pGameEntity;
    if (entity && entity->vtable != GTA_VTABLE_DELETED)
    {
        short model = entity->model;
        if (model == 0x21a || model == 0x219 || model == 0x1c1)
            Scripting::ProcessCommand(&g_entityTeleportCommand, m_nHandle, (double)x, (double)y, (double)z);
        else
        {
            // clang-format off
            __asm {
                mov ecx,entity
                mov edx,[ecx]
                push 0
                push z
                push y
                push x
                call dword ptr [edx+0x38]
            }
            // clang-format on
        }
    }
}

// Native thiscall; preserve uninitialized GetMatrix outputs and extended ST0.
// 0x0009ef00
float CEntity::GetDistanceToLocalPlayer()
{
    CMatrix matrix, playerMatrix;
    CPed* player = g_pGame->GetPlayerPed();
    if (!player)
        return g_entityUnavailableDistance;
    GetMatrix(&matrix);
    if (g_pNetGame)
    {
        CLocalPlayer* local = g_pNetGame->pools->players->local;
        if (local && (local->IsSpectating() || local->GetRCModeState()))
            g_pGame->GetCamera()->GetMatrix(&playerMatrix);
        else
            player->GetMatrix(&playerMatrix);
    }
    else
        player->GetMatrix(&playerMatrix);
    float z = matrix.position.z - playerMatrix.position.z;
    float y = matrix.position.y - playerMatrix.position.y;
    float x = matrix.position.x - playerMatrix.position.x;
    return (float)sqrt(x * x + y * y + z * z);
}

// Native thiscall; preserve uninitialized GetMatrix outputs and extended ST0.
// 0x0009efd0
float CEntity::GetDistanceToCamera()
{
    if (!m_pGameEntity || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return g_entityUnavailableDistance;
    CMatrix matrix;
    GetMatrix(&matrix);
    // GTA SA camera position; native reads Z, Y, X.
    float z = matrix.position.z - *(const float*)0xb6f9d4;
    float y = matrix.position.y - *(const float*)0xb6f9d0;
    float x = matrix.position.x - *(const float*)0xb6f9cc;
    return (float)sqrt(x * x + y * y + z * z);
}

// Native thiscall; preserve uninitialized GetMatrix outputs and extended ST0.
// 0x0009f030
float CEntity::GetDistanceToLocalPlayerNoHeight()
{
    CMatrix matrix, playerMatrix;
    CPed* player = g_pGame->GetPlayerPed();
    if (!player)
        return g_entityUnavailableDistance;
    GetMatrix(&matrix);
    if (g_pNetGame)
    {
        CLocalPlayer* local = g_pNetGame->pools->players->local;
        if (local && (local->IsSpectating() || local->GetRCModeState()))
            g_pGame->GetCamera()->GetMatrix(&playerMatrix);
        else
            player->GetMatrix(&playerMatrix);
    }
    else
        player->GetMatrix(&playerMatrix);
    float y = matrix.position.y - playerMatrix.position.y;
    float x = matrix.position.x - playerMatrix.position.x;
    return (float)sqrt(x * x + y * y);
}

// 0x0009f0f0
float CEntity::GetDistanceToPoint(float x, float y, float z)
{
    CMatrix matrix;
    GetMatrix(&matrix);
    float dz = matrix.position.z - z;
    float dy = matrix.position.y - y;
    float dx = matrix.position.x - x;
    return (float)sqrt(dx * dx + dy * dy + dz * dz);
}

// 0x0009f140
void CEntity::Add()
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED && !m_pGameEntity->movingListNode)
    {
        CVector zero = {0.0f, 0.0f, 0.0f};
        SetSpeed(zero);
        SetTurnSpeed(zero);
        GameWorldAdd(m_pGameEntity);
        CMatrix matrix;
        GetMatrix(&matrix);
        Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
    }
}

// 0x0009f210
BOOL CEntity::DoesExist()
{
    return m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED && m_pGameEntity->movingListNode ? TRUE : FALSE;
}

// 0x0009f240
void CEntity::Remove()
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED && m_pGameEntity->movingListNode)
        GameWorldRemove(m_pGameEntity);
}

// 0x0009f260
BOOL CEntity::EnforceWorldBoundries(float positiveX, float negativeX, float positiveY, float negativeY)
{
    if (!m_pGameEntity)
        return FALSE;
    CMatrix matrix;
    CVector speed;
    GetMatrix(&matrix);
    GetSpeed(&speed);
    if (matrix.position.x > positiveX)
    {
        if (speed.x != 0.0f)
        {
            speed.x = -0.2f;
            speed.z = 0.1f;
        }
        SetSpeed(speed);
        matrix.position.z += g_entityBoundaryLift;
        SetMatrix(matrix);
        return TRUE;
    }
    else if (matrix.position.x < negativeX)
    {
        if (speed.x != 0.0f)
        {
            speed.x = 0.2f;
            speed.z = 0.1f;
        }
        SetSpeed(speed);
        matrix.position.z += g_entityBoundaryLift;
        SetMatrix(matrix);
        return TRUE;
    }
    else if (matrix.position.y > positiveY)
    {
        if (speed.y != 0.0f)
        {
            speed.y = -0.2f;
            speed.z = 0.1f;
        }
        SetSpeed(speed);
        matrix.position.z += g_entityBoundaryLift;
        SetMatrix(matrix);
        return TRUE;
    }
    else if (matrix.position.y < negativeY)
    {
        if (speed.y != 0.0f)
        {
            speed.y = 0.2f;
            speed.z = 0.1f;
        }
        SetSpeed(speed);
        matrix.position.z += g_entityBoundaryLift;
        SetMatrix(matrix);
        return TRUE;
    }
    return FALSE;
}

// 0x0009f400
BOOL CEntity::HasExceededWorldBoundries(float positiveX, float negativeX, float positiveY, float negativeY)
{
    if (!m_pGameEntity)
        return FALSE;
    CMatrix matrix;
    GetMatrix(&matrix);
    if (matrix.position.x > positiveX)
        return TRUE;
    else if (matrix.position.x < negativeX)
        return TRUE;
    else if (matrix.position.y > positiveY)
        return TRUE;
    else if (matrix.position.y < negativeY)
        return TRUE;
    return FALSE;
}

// 0x0009f470
void CEntity::SetCollisionFlag(BOOL enabled)
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED)
    {
        if (enabled)
            m_pGameEntity->entityFlags |= GTA_ENTITY_USES_COLLISION;
        else
            m_pGameEntity->entityFlags &= ~GTA_ENTITY_USES_COLLISION;
    }
}

// 0x0009f4a0
DWORD CEntity::GetCollisionFlag()
{
    if (!m_pGameEntity || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return 1;
    return *(BYTE*)&m_pGameEntity->entityFlags & GTA_ENTITY_USES_COLLISION;
}

// 0x0009f4c0
void CEntity::SetCollisionProcessed(BOOL processed)
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED)
    {
        if (processed)
            m_pGameEntity->entityFlags &= 0x7ffffffd;
        else
            m_pGameEntity->entityFlags |= 0x80000002;
    }
}

// 0x0009f500
void CEntity::SetBackendFlag40000(BOOL enabled)
{
    if (!m_pGameEntity || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return;
    if (enabled)
        m_pGameEntity->entityFlags |= 0x40000;
    else
    {
        m_pGameEntity->entityFlags &= ~0x40000u;
        Add();
    }
}

// 0x0009f540
void CEntity::SetBackendFlags80400()
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED)
        m_pGameEntity->entityFlags |= 0x80400;
}

// 0x0009f560
void CEntity::SetBackendHighFlag()
{
    if (m_pGameEntity && m_pGameEntity->vtable != GTA_VTABLE_DELETED)
        m_pGameEntity->entityFlags |= 0x80000000;
}

// 0x0009f580
void CEntity::SetBackendFlag2000(BOOL clear)
{
    if (!m_pGameEntity || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return;
    DWORD entity = (DWORD)m_pGameEntity;
    // Observed raw physical DWORD bit13; semantic name remains unconfirmed.
    // clang-format off
    if (!clear)
    {
        __asm mov edx,entity
        __asm mov eax,[edx+0x40]
        __asm or ah,0x20
        __asm mov [edx+0x40],eax
    }
    else
    {
        __asm mov edx,entity
        __asm mov eax,[edx+0x40]
        __asm and ah,0xdf
        __asm mov [edx+0x40],eax
    }
    // clang-format on
}

// 0x0009f5c0
void CEntity::ClearBackendFlag8()
{
    if (m_pGameEntity)
        m_pGameEntity->physicalFlags &= ~8u;
}

// GTA callees use their original ECX/stack ABI.
// 0x0009f5d0
void CEntity::SetClumpAlpha(DWORD argument)
{
    if (!m_pGameEntity || !m_pGameEntity->rwObject || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return;
    void* entity = m_pGameEntity;
    // GTA SA virtual addresses: 0x00863C40 sentinel; 0x00732B00 cdecl m_pGameEntity.
    // Native reloads the render pointer after its presence/sentinel checks.
    // clang-format off
    __asm {
        mov eax,entity
        mov edx,[eax+0x18]
        push argument
        push edx
        mov eax,0x732b00
        call eax
        pop edx
        pop edx
    }
    // clang-format on
}

// 0x0009f610
DWORD CEntity::GetRwObjectWord38()
{
    GtaPhysical* entity = m_pGameEntity;
    if (!entity)
        return 0;
    DWORD* object = entity->rwObject;
    if (!object || entity->vtable == GTA_VTABLE_DELETED)
        return 0;
    return object[14];
}

// Native x87 precision/spill boundaries and repeated m_pGameEntity loads are significant.
// 0x0009f630
void CEntity::SetEulerRotation(float x, float y, float z)
{
    x *= 0.017453292f;
    y *= 0.017453292f;
    z *= 0.017453292f;
    float cosX = (float)cos(x);
    float sinX = (float)sin(x);
    float cosY = (float)cos(y);
    float sinY = (float)sin(y);
    float cosZ = (float)cos(z);
    float sinZ = (float)sin(z);
    float sinZsinX = sinZ * sinX;
    float cosZsinX = cosZ * sinX;
    m_pGameEntity->matrix->right.x = cosZ * cosY - sinZsinX * sinY;
    m_pGameEntity->matrix->right.y = cosZsinX * sinY + sinZ * cosY;
    m_pGameEntity->matrix->right.z = -(sinY * cosX);
    m_pGameEntity->matrix->up.x = -(sinZ * cosX);
    m_pGameEntity->matrix->up.y = cosZ * cosX;
    m_pGameEntity->matrix->up.z = sinX;
    m_pGameEntity->matrix->at.x = sinZsinX * cosY + cosZ * sinY;
    m_pGameEntity->matrix->at.y = sinZ * sinY - cosZsinX * cosY;
    m_pGameEntity->matrix->at.z = cosY * cosX;
}

// 0x0009f730
void CEntity::GetEulerInverted(float* x, float* y, float* z)
{
    if (m_pGameEntity)
    {
        void* matrix = m_pGameEntity->matrix;
        if (matrix)
        {
            // GTA SA virtual address: ECX matrix and four callee-popped words.
            // clang-format off
            __asm {
                push 0x15
                push z
                push y
                push x
                mov ecx,matrix
                mov eax,0x59a840
                call eax
            }
            // clang-format on
        }
        // The brackets keep the two multiplications apart, as in the official DLL.
        *x = (*x * g_entityRadiansToDegrees) * g_entityEulerSign;
        *y = (*y * g_entityRadiansToDegrees) * g_entityEulerSign;
        *z = (*z * g_entityRadiansToDegrees) * g_entityEulerSign;
    }
}

// 0x0009f7a0
void CEntity::GetRwMatrixAngles(float* x, float* y, float* z)
{
    if (!m_pGameEntity)
        return;
    CMatrix* matrix = m_pGameEntity->matrix;
    if (!matrix)
        return;
    float angle = 0;
    GameQueryRwMatrixAngle(matrix, 0, &angle);
    *x = angle;
    GameQueryRwMatrixAngle(matrix, 1, &angle);
    *y = angle;
    GameQueryRwMatrixAngle(matrix, 2, &angle);
    *z = angle;
}

// GTA callees use their original ECX/stack ABI.
// 0x0009f810
void CEntity::ApplyTurnForce(DWORD a1, DWORD a2, DWORD a3, DWORD a4, DWORD a5, DWORD a6)
{
    void* entity = m_pGameEntity;
    if (!entity)
        return;
    // clang-format off
    // GTA SA virtual address: 0x00542A50; six raw words, callee pops 24 bytes.
    __asm {
        push a6
        push a5
        push a4
        push a3
        push a2
        push a1
        mov eax,0x542a50
        mov ecx,entity
        call eax
    }
    // clang-format on
}

// GTA callees use their original ECX/stack ABI.
// 0x0009f840
void CEntity::AddAudioEvent(DWORD argument)
{
    void* entity = m_pGameEntity;
    if (!entity)
        return;
    // GTA SA virtual address: ECX subobject, two callee-popped words.
    // clang-format off
    __asm {
        push 0
        push argument
        mov edx,entity
        lea ecx,[edx+0x138]
        mov edx,0x4f6420
        call edx
    }
    // clang-format on
}

// 0x0009f870
int CEntity::GetModelAtomicCount()
{
    if (m_pGameEntity)
    {
        DWORD clump = GameGetModelData1c(m_pGameEntity->model);
        if (clump)
            return GameRwCountClumpAtomics((void*)clump);
    }
    return -1;
}

// 0x0009f8a0
DWORD* CEntity::GetRwObject()
{
    if (!m_pGameEntity)
        return 0;
    return m_pGameEntity->rwObject;
}

// Incoming ECX is unused; original owner/name is not established.
// GTA SA virtual addresses: 0x00733160 and 0x00553260.
// 0x0009f8b0
void __cdecl GameDetachBackendRwObject(void* entity, void* object)
{
    if (!entity || !object)
        return;
    __try
    {
        DWORD vtable = ((GtaEntity*)entity)->vtable;
        void* self = entity;
        if (((GtaEntity*)entity)->model >= 400 && ((GtaEntity*)entity)->model <= 611)
        {
            // clang-format off
            __asm {
                push object
                mov edx, 0x733160
                call edx
                pop edx
            }
            // clang-format on
        }
        // clang-format off
        __asm {
            mov eax, vtable
            mov ecx, self
            call dword ptr [eax+0x44]
            mov eax, vtable
            mov ecx, self
            call dword ptr [eax+0x48]
            push self
            mov edx, 0x553260
            call edx
            pop edx
        }
        // clang-format on
    }
    __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), g_entityDetachExceptionLabel))
    {}
}

// 0x0009f960
void CEntity::RenderNow()
{
    DWORD vtable = m_pGameEntity->vtable;
    DWORD entity = (DWORD)m_pGameEntity;
    void* object = GetRwObject();
    // Vehicle models get their materials set up for the draw.
    if (m_pGameEntity->model >= 400 && m_pGameEntity->model <= 611 && object)
    {
        _asm push object
        _asm mov edx, 0x733160
        _asm call edx
        _asm pop edx
    }
    // GTA SA vtable slot 17.
    _asm mov eax, vtable
    _asm mov ecx, entity
    _asm call dword ptr [eax + 0x44]
    if (m_pGameEntity->model >= 400 && m_pGameEntity->model <= 611)
    {
        if (object)
        {
            _asm push entity
            _asm mov edx, 0x553260
            _asm call edx
            _asm pop edx
        }
    }
    else if (object)
    {
        _asm push entity
        _asm mov edx, 0x553260
        _asm call edx
        _asm pop edx
    }
}

// 0x0009f9f0
void CEntity::DeleteRwObject()
{
    if (m_pGameEntity && m_pGameEntity->rwObject)
    {
        void* entity = m_pGameEntity;
        // GTA SA vtable slot8, ECX entity.
        // clang-format off
        __asm {
            mov ecx,entity
            mov eax,[ecx]
            call dword ptr [eax+0x20]
        }
        // clang-format on
    }
}

// GTA vtable slot 10 (+28), ProcessControl. Native does not check m_pGameEntity.
// 0x0009fa20
void CEntity::ProcessControl()
{
    DWORD vtable = m_pGameEntity->vtable;
    void* entity = m_pGameEntity;
    // GTA SA vtable slot10; no null check in native.
    // clang-format off
    __asm {
        mov eax,vtable
        mov ecx,entity
        call dword ptr [eax+0x28]
    }
    // clang-format on
}

// 0x0009fa40
bool CEntity::TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, BYTE mode)
{
    if (!m_pGameEntity || m_pGameEntity->vtable == GTA_VTABLE_DELETED)
        return false;
    float radius = GameGetModelCollisionRadius(m_pGameEntity->model);
    if (radius <= 0.0f)
        return false;
    g_entityCollisionShapeA = *first;
    g_entityCollisionShapeB = *second;
    g_entityCollisionEntity = m_pGameEntity;
    if (mode)
    {
        if (GameEntityCollisionQueryDirect(&g_entityCollisionShapeA, &g_entityCollisionShapeB, g_entityCollisionEntity))
            return true;
    }
    else if (GameEntityCollisionQueryScoped(&g_entityCollisionShapeA, &g_entityCollisionShapeB, g_entityCollisionEntity))
        return true;
    return false;
}

// 0x0009fb20
bool CEntity::IsIgnored()
{
    if (m_pGameEntity && m_pGameEntity == *(void**)0xb7cd68)
        return true;
    return false;
}

// 0x0009fb40
void CEntity::ApplyMatrix(CMatrix matrix)
{
    DWORD address = (DWORD)m_pGameEntity;
    // Reading the matrix through the copy keeps the entity in the official DLL's register.
    if (m_pGameEntity && ((GtaEntity*)address)->matrix)
    {
        DWORD vtable = m_pGameEntity->vtable;
        DWORD entity = address;
        // GTA SA vtable slot 3, Remove.
        _asm mov eax, vtable
        _asm mov ecx, entity
        _asm call dword ptr [eax + 0xc]
        SetMatrix(matrix);
        UpdateRwFrame();
        // GTA SA vtable slot 2, Add.
        _asm mov eax, vtable
        _asm mov ecx, entity
        _asm call dword ptr [eax + 8]
    }
}


// GTA callees use their original ECX/stack ABI.
// 0x0009fba0
void CEntity::ApplyLinearSpeed()
{
    if (m_pGameEntity)
    {
        // GTA SA timestep VA. Capture before GetMatrix, as in native.
        float timeStep = *(const float*)0xb7cb5c;
        CMatrix matrix;
        GetMatrix(&matrix);
        matrix.position.x += timeStep * m_pGameEntity->moveSpeed.x;
        matrix.position.y += timeStep * m_pGameEntity->moveSpeed.y;
        matrix.position.z += timeStep * m_pGameEntity->moveSpeed.z;
        ApplyMatrix(matrix);
    }
}

// 0x0009fc20
BOOL CEntity::IsStationary()
{
    if (!DoesExist())
        return FALSE;
    if (m_pGameEntity->moveSpeed.x == 0.0f && m_pGameEntity->moveSpeed.y == 0.0f && m_pGameEntity->moveSpeed.z == 0.0f)
        return TRUE;
    return FALSE;
}
