#include "net/remoteplayer.h"
#include "main.h"
#include "chatwindow.h"
#include "game/aimstuff.h"
#include "game/custommodels.h"
#include "game/game.h"
#include "game/playerped.h"
#include "game/quaternion.h"
#include "game/util.h"
#include "net/localplayer.h"
#include <math.h>
#include "net/netgame.h"
#include "net/objectpool.h"
#include "net/playerpool.h"
#include "net/vehiclepool.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x001181dc
extern __declspec(selectany) const float g_remoteVehicleAxisTeleportDistance = 6.0f;
// 0x001181d0
extern __declspec(selectany) const double g_remoteUnoccupiedCorrectionThreshold = 0.05;
// 0x001181e0
extern __declspec(selectany) const float g_remoteTrailerCorrection = 0.025f;
// 0x001181fc
extern __declspec(selectany) const float g_remoteBulletOffsetMinimum = -300.0f;
// 0x00118200
extern __declspec(selectany) const float g_remoteBulletOffsetMaximum = 300.0f;
// 0x00118218
extern __declspec(selectany) const char g_remoteVendingAnimation[] = "VEND_EAT_P";
// 0x00118224
extern __declspec(selectany) const char g_remoteVendingLibrary[] = "VENDING";
// 0x00118204
extern __declspec(selectany) const char g_remoteCarryAnimation[] = "crry_prtial";
// 0x00118210
extern __declspec(selectany) const char g_remoteCarryLibrary[] = "CARRY";
// 0x00117868
extern __declspec(selectany) const char g_remoteHeadTask[] = "FollowPedSA";
// 0x0013c498
float g_remoteOnfootCorrection = 0.1f;
// 0x0013c49c
float g_remoteIncarCorrection = 0.06f;
// 0x0011797c
extern __declspec(selectany) const float g_remoteIncarTeleportDistance = 8.0f;
// 0x0013c4a0
DWORD g_remoteClampTurnSpeed = 0x1;
// 0x001181c8
extern __declspec(selectany) const float g_remoteAimZoomScale = 0.01587301678955555f;
// 0x001181cc
extern __declspec(selectany) const float g_remoteAimAspectScale = 0.003921568859368563f;
// 0x001181e4
extern __declspec(selectany) const float g_remoteAbsentDistance = 10000.0f;
// 0x001181e8
extern __declspec(selectany) const char g_remoteCarJackedText[] = "~r~Car Jacked~w~!";
#include "game/util.h"

// 0x00013600
void CRemotePlayer::ResetStateAndLabels()
{
    m_state.playerState = 0;
    m_state.showNameTag = 1;
}

// 0x00014220
BYTE CRemotePlayer::GetSpecialAction()
{
    return m_state.specialAction;
}

// 0x00014240
void CRemotePlayer::ProcessHead()
{
    if (!m_state.ped || !m_state.ped->DoesExist() || GetRawFlag1C())
        return;
    if (g_pGame && !*(DWORD*)((BYTE*)g_pGame + 0x59))
        return;
    if (m_state.ped->GetStuff())
        return;
    CMatrix matrix;
    m_state.ped->GetMatrix(&matrix);
    DWORD now = GetTickCount();
    if (now - m_state.lastHeadUpdateTick > 1000)
    {
        CameraAim* aim = AimStuff::GetPlayerAim(*((BYTE*)m_state.ped + 0x2b0));
        CVector point;
        point.x = aim->front.x * 20.0f + matrix.position.x;
        point.y = aim->front.y * 20.0f + matrix.position.y;
        point.z = aim->front.z * 20.0f + matrix.position.z;
        m_state.lastHeadUpdateTick = now;
        m_state.headDirection.x = point.x - matrix.position.x;
        m_state.headDirection.y = point.y - matrix.position.y;
        m_state.headDirection.z = point.z - matrix.position.z;
    }
    if (now - m_state.lastHeadTaskTick > 200)
    {
        CVector target;
        target.x = matrix.position.x + m_state.headDirection.x;
        target.y = matrix.position.y + m_state.headDirection.y;
        target.z = matrix.position.z + m_state.headDirection.z;
        m_state.ped->ApplyCommandTask(g_remoteHeadTask, 0, 1000, -1, &target, 0, 0.1f, 500, 3, 0);
        m_state.lastHeadTaskTick = now;
    }
}

// 0x00014390
void CRemotePlayer::SetMarkerState(BOOL enabled)
{
    if (!enabled)
    {
        DWORD marker = m_state.marker;
        if (marker)
        {
            g_pGame->DeleteMarker(marker);
            m_state.marker = 0;
        }
    }
    m_state.markerEnabled = enabled;
}

// 0x000143d0
void CRemotePlayer::SetMarkerPosition(short x, short y, short z)
{
    m_state.markerEnabled = 1;
    DWORD marker = m_state.marker;
    if (marker)
    {
        g_pGame->DeleteMarker(marker);
        m_state.marker = 0;
    }
    if (m_state.ped)
        return;
    marker = g_pGame->CreateMarker(0, (float)x, (float)y, (float)z, m_state.id, 0);
    m_state.markerZ = z;
    m_state.markerX = x;
    m_state.markerY = y;
    m_state.marker = marker;
}

// 0x00014470
BOOL CRemotePlayer::HasSurfingTarget()
{
    if (m_state.playerState == 17)
    {
        WORD id = m_state.onfoot.surfingVehicle;
        if (id && id != 0xffff && id < 4100)
            return TRUE;
    }
    return FALSE;
}

// 0x000144a0
BOOL CRemotePlayer::SurfingOnObject()
{
    if (m_state.playerState != 17)
        return FALSE;
    WORD id = m_state.onfoot.surfingVehicle;
    if (id && id != 0xffff && id >= 2000 && id < 4100)
        return TRUE;
    return FALSE;
}

// 0x000144d0
void CRemotePlayer::ApplySurfingMatrix()
{
    if (m_state.playerState != 17)
        return;
    WORD id = m_state.onfoot.surfingVehicle;
    if (!id || id == 0xffff || id >= 4100)
        return;
    BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
    CVehiclePool* vehicles = *(CVehiclePool**)(pools + 0xc);
    CObjectPool* objects = *(CObjectPool**)(pools + 0x14);
    CEntity* entity;
    if (id < 2000)
        entity = VEHICLE_POOL_GET_AT(vehicles, id);
    else
    {
        // CObjectPool::Get, expanded
        WORD object = (WORD)(id - 2000);
        BYTE* state = (BYTE*)objects;
        entity = object <= 2100 && *(DWORD*)(state + 4 + object * 4) ? *(CEntity**)(state + 0x20d4 + object * 4) : 0;
    }
    if (!entity)
        return;
    // Native +/-100 bounds; an unordered offset fails the lower test.
    if (m_state.onfoot.surfingOffset.x > g_vehicleTrainSpeedMaximum || m_state.onfoot.surfingOffset.x < g_vehicleTrainSpeedMinimum)
        return;
    if (m_state.onfoot.surfingOffset.y > g_vehicleTrainSpeedMaximum || m_state.onfoot.surfingOffset.y < g_vehicleTrainSpeedMinimum)
        return;
    if (m_state.onfoot.surfingOffset.z > g_vehicleTrainSpeedMaximum || m_state.onfoot.surfingOffset.z < g_vehicleTrainSpeedMinimum)
        return;
    CMatrix entityMatrix, pedMatrix;
    CVector speed, turnSpeed, position;
    entity->GetMatrix(&entityMatrix);
    entity->GetSpeed(&speed);
    entity->GetTurnSpeed(&turnSpeed);
    m_state.ped->GetMatrix(&pedMatrix);
    GameTransformPoint(&position, &entityMatrix, &m_state.onfoot.surfingOffset);
    pedMatrix.position = position;
    m_state.ped->ApplyMatrix(pedMatrix);
}

// 0x00014660
void CRemotePlayer::OnEnterVehicle()
{
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    CPed* ped = m_state.ped;
    if (!ped || ped->IsInVehicle())
        return;
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehicles, m_state.vehicleId);
    if (!vehicle)
        return;
    BYTE weapon = (m_state.seat ? m_state.passenger.weaponAim : m_state.incar.weaponAim) & 0x3f;
    if (m_state.ped->GetCurrentWeapon() != weapon)
    {
        m_state.ped->SetArmedWeapon(weapon, 0);
        if (m_state.ped->GetCurrentWeapon() != weapon)
        {
            m_state.ped->GiveWeapon(weapon, 9999);
            m_state.ped->SetArmedWeapon(weapon, 0);
        }
    }
    DWORD ref = vehicles->GetRef((int)m_state.vehicleId);
    BYTE seat = m_state.seat;
    m_state.ped->PutIntoVehicle(ref, seat);
}

// 0x00014730
void CRemotePlayer::OnExitVehicle()
{
    CPed* ped = m_state.ped;
    if (ped && ped->IsInVehicle())
    {
        CMatrix matrix;
        m_state.ped->GetMatrix(&matrix);
        m_state.ped->WarpFromVehicle(matrix.position.x, matrix.position.y, matrix.position.z);
        m_state.vehicle = 0;
    }
}

// 0x00014780
void CRemotePlayer::ProcessSpecialAction()
{
    CPed* ped = m_state.ped;
    if (!ped || !ped->DoesExist())
        return;
    if (m_state.specialAction == 1 && !m_state.ped->IsDucking())
    {
        m_state.ped->ClearTasksIfOnFoot();
        return;
    }
    if (m_state.specialAction != 1 && m_state.ped->IsDucking())
        m_state.ped->ClearDuckingFlag();
    if (m_state.specialAction == 11 && !m_state.ped->UsingCellphone())
    {
        m_state.ped->EnableCellphone(TRUE);
        return;
    }
    if (m_state.specialAction != 11 && m_state.ped->UsingCellphone())
    {
        m_state.ped->EnableCellphone(FALSE);
        return;
    }
    if (m_state.specialAction == 2 && !m_state.ped->HasJetpack())
    {
        m_state.jetpackState = 1;
        m_state.ped->EnableJetpack();
        return;
    }
    if (m_state.specialAction != 2 && m_state.ped->HasJetpack())
    {
        m_state.jetpackState = 0;
        m_state.ped->DisableJetpack();
        return;
    }
    if (m_state.specialAction == 10 && !m_state.ped->DoesHandsUp())
        m_state.ped->HandsUp();
    if (m_state.specialAction != 10 && m_state.ped->DoesHandsUp())
        m_state.ped->StopDancing();
    if (!m_state.ped->DoesUrinating() && m_state.specialAction == 68)
        m_state.ped->StartUrinating();
    if (m_state.ped->DoesUrinating() && m_state.specialAction != 68)
        m_state.ped->StopUrinating();
    if (m_state.specialAction == 20 && m_state.ped->GetStuff() != 1)
        m_state.ped->GiveStuff(1);
    if (m_state.specialAction == 22 && m_state.ped->GetStuff() != 2)
        m_state.ped->GiveStuff(2);
    if (m_state.specialAction == 23 && m_state.ped->GetStuff() != 3)
        m_state.ped->GiveStuff(3);
    if (m_state.specialAction == 21 && m_state.ped->GetStuff() != 4)
        m_state.ped->GiveStuff(4);
    if (m_state.ped->GetStuff())
    {
        BYTE action = m_state.specialAction;
        if (action == 20 || action == 22 || action == 23 || action == 21)
            m_state.ped->ApplyStuff();
        else
            m_state.ped->DropStuff();
    }
    if (!m_state.ped->HasDanceState() && m_state.specialAction == 24)
        m_state.ped->SetDancePoseState(1);
    if (m_state.ped->HasDanceState() && m_state.specialAction != 24 && m_state.specialAction != 3 && m_state.specialAction != 4)
        m_state.ped->SetDancePoseState(0);
    if (!m_state.ped->HasDanceStyle() && m_state.specialAction == 25)
        m_state.ped->SetSecondaryPoseState(1);
    if (m_state.ped->HasDanceStyle() && m_state.specialAction != 25 && m_state.specialAction != 3 && m_state.specialAction != 4)
        m_state.ped->SetSecondaryPoseState(0);
    m_state.ped->CheckParachuteWeapon();
}

// 0x000149f0
void CRemotePlayer::UpdateOnfootSpeedAndPosition()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return;
    CMatrix matrix;
    ped->GetMatrix(&matrix);
    if (!m_state.ped->DoesExist())
    {
        matrix.position.x = m_state.onfootTargetPosition.x;
        matrix.position.y = m_state.onfootTargetPosition.y;
        matrix.position.z = m_state.onfootTargetPosition.z;
        m_state.ped->SetMatrix(matrix);
        return;
    }
    m_state.positionInaccuracy.x = FloatOffset(m_state.onfootTargetPosition.x, matrix.position.x);
    m_state.positionInaccuracy.y = FloatOffset(m_state.onfootTargetPosition.y, matrix.position.y);
    float z = FloatOffset(m_state.onfootTargetPosition.z, matrix.position.z);
    m_state.positionInaccuracy.z = z;
    if (m_state.positionInaccuracy.x <= 0.00001f && m_state.positionInaccuracy.y <= 0.00001f && z <= 0.00001f)
        return;
    if (m_state.positionInaccuracy.x > g_quaternionMatrixTwo || m_state.positionInaccuracy.y > g_quaternionMatrixTwo || z > 1.0f)
    {
        matrix.position.x = m_state.onfootTargetPosition.x;
        matrix.position.y = m_state.onfootTargetPosition.y;
        matrix.position.z = m_state.onfootTargetPosition.z;
        m_state.ped->SetMatrix(matrix);
        return;
    }
    CVector speed;
    m_state.ped->GetSpeed(&speed);
    float correction = g_remoteOnfootCorrection;
    if (m_state.positionInaccuracy.x > g_localQuaternionSyncThreshold)
        speed.x += (m_state.onfootTargetPosition.x - matrix.position.x) * correction;
    if (m_state.positionInaccuracy.y > g_localQuaternionSyncThreshold)
        speed.y += (m_state.onfootTargetPosition.y - matrix.position.y) * correction;
    if (m_state.positionInaccuracy.z > g_localQuaternionSyncThreshold)
        speed.z += (m_state.onfootTargetPosition.z - matrix.position.z) * correction;
    m_state.ped->SetSpeed(speed);
}

// 0x00014c00
void CRemotePlayer::UpdateOnfootXYSpeedAndPosition()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return;
    CMatrix matrix;
    ped->GetMatrix(&matrix);
    if (!m_state.ped->DoesExist())
    {
        matrix.position.x = m_state.onfootTargetPosition.x;
        matrix.position.y = m_state.onfootTargetPosition.y;
        m_state.ped->SetMatrix(matrix);
        return;
    }
    m_state.positionInaccuracy.x = FloatOffset(m_state.onfootTargetPosition.x, matrix.position.x);
    m_state.positionInaccuracy.y = FloatOffset(m_state.onfootTargetPosition.y, matrix.position.y);
    if (m_state.positionInaccuracy.x <= 0.01f && m_state.positionInaccuracy.y <= 0.01f)
        return;
    if (m_state.positionInaccuracy.x > 2.0f || m_state.positionInaccuracy.y > 2.0f)
    {
        matrix.position.x = m_state.onfootTargetPosition.x;
        matrix.position.y = m_state.onfootTargetPosition.y;
        m_state.ped->SetMatrix(matrix);
        return;
    }
    CVector speed;
    m_state.ped->GetSpeed(&speed);
    if (m_state.positionInaccuracy.x > 0.001f)
        speed.x += (m_state.onfootTargetPosition.x - matrix.position.x) * 0.1f;
    if (m_state.positionInaccuracy.y > 0.001f)
        speed.y += (m_state.onfootTargetPosition.y - matrix.position.y) * 0.1f;
    m_state.ped->SetSpeed(speed);
}

// 0x00014d80
void CRemotePlayer::UpdateOnfootRotation()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return;
    CMatrix matrix;
    GameQuaternion current, result;
    ped->GetMatrix(&matrix);
    GameQuaternionFromMatrixComponents(&matrix, &current);
    GameQuaternionSlerp(&result, &m_state.onfoot.rotation, &current, 0.75f);
    GameQuaternionToMatrixComponents(&result, &matrix);
    m_state.ped->SetMatrix(matrix);
    float angle = (float)atan2(-matrix.up.x, matrix.up.y) * g_entityRadiansToDegrees;
    if (angle < 0.0f)
        angle += 360.0f;
    else if (angle >= 360.0f)
        angle -= 360.0f;
    m_state.ped->ForceRotation(angle);
}

// 0x00014e50
void CRemotePlayer::SetOnfootTarget(const CVector* position, const CVector* speed)
{
    m_state.onfootTargetPosition.x = position->x;
    m_state.onfootTargetPosition.y = position->y;
    m_state.onfootTargetPosition.z = position->z;
    m_state.onfootTargetSpeed.x = speed->x;
    m_state.onfootTargetSpeed.y = speed->y;
    m_state.onfootTargetSpeed.z = speed->z;
    m_state.ped->SetSpeed(m_state.onfootTargetSpeed);
}

// 0x00014ec0
void CRemotePlayer::UpdateIncarSpeedAndPosition()
{
    CVector speed = {0, 0, 0};
    CVehicle* vehicle = m_state.vehicle;
    if (!vehicle)
        return;
    CMatrix matrix;
    vehicle->GetMatrix(&matrix);
    if (!m_state.vehicle->CEntity::DoesExist())
    {
        matrix.position.x = m_state.incarTargetPosition.x;
        matrix.position.y = m_state.incarTargetPosition.y;
        matrix.position.z = m_state.incarTargetPosition.z;
        m_state.vehicle->SetMatrix(matrix);
        return;
    }
    m_state.positionInaccuracy.x = FloatOffset(m_state.incarTargetPosition.x, matrix.position.x);
    m_state.positionInaccuracy.y = FloatOffset(m_state.incarTargetPosition.y, matrix.position.y);
    m_state.positionInaccuracy.z = FloatOffset(m_state.incarTargetPosition.z, matrix.position.z);
    if (m_state.positionInaccuracy.x <= g_pedDrunkSpeedThreshold && m_state.positionInaccuracy.y <= g_pedDrunkSpeedThreshold && m_state.positionInaccuracy.z <= g_pedDrunkSpeedThreshold)
        return;
    float zLimit = 0.5f;
    if (m_state.vehicle->GetSubtype() == 4 || m_state.vehicle->GetSubtype() == 5 || m_state.vehicle->GetSubtype() == 3)
        zLimit = 2.0f;
    if (m_state.positionInaccuracy.x > g_remoteIncarTeleportDistance || m_state.positionInaccuracy.y > g_remoteIncarTeleportDistance || m_state.positionInaccuracy.z > zLimit)
    {
        matrix.position.x = m_state.incarTargetPosition.x;
        matrix.position.y = m_state.incarTargetPosition.y;
        matrix.position.z = m_state.incarTargetPosition.z;
        m_state.vehicle->SetMatrix(matrix);
        m_state.vehicle->SetSpeed(m_state.incarTargetSpeed);
        return;
    }
    m_state.vehicle->GetSpeed(&speed);
    if (m_state.positionInaccuracy.x > g_pedDrunkSpeedThreshold)
        speed.x += (m_state.incarTargetPosition.x - matrix.position.x) * g_remoteIncarCorrection;
    if (m_state.positionInaccuracy.y > g_pedDrunkSpeedThreshold)
        speed.y += (m_state.incarTargetPosition.y - matrix.position.y) * g_remoteIncarCorrection;
    if (m_state.positionInaccuracy.z > g_pedDrunkSpeedThreshold)
        speed.z += (m_state.incarTargetPosition.z - matrix.position.z) * g_remoteIncarCorrection;
    if (FloatOffset(speed.x, 0) > g_objectTurnVelocityScale || FloatOffset(speed.y, 0) > g_objectTurnVelocityScale || FloatOffset(speed.z, 0) > g_objectTurnVelocityScale)
        m_state.vehicle->SetSpeed(speed);
}

// 0x000151c0
void CRemotePlayer::UpdateIncarRotation()
{
    CVector turnSpeed = {0, 0, 0};
    CVehicle* vehicle = m_state.vehicle;
    if (!vehicle)
        return;
    if (g_remoteClampTurnSpeed)
    {
        vehicle->GetTurnSpeed(&turnSpeed);
        float* values = (float*)&turnSpeed;
        for (int i = 0; i < 3; ++i)
        {
            if (values[i] > 0.02f)
                values[i] = 0.02f;
            else if (values[i] < -0.02f)
                values[i] = -0.02f;
        }
        m_state.vehicle->SetTurnSpeed(turnSpeed);
    }
    CMatrix matrix;
    GameQuaternion current, result;
    m_state.vehicle->GetMatrix(&matrix);
    GameQuaternionFromMatrix(&matrix, &current);
    GameQuaternionSlerp(&result, &m_state.incarTargetRotation, &current, 0.75f);
    GameQuaternionNormalize(&result);
    GameQuaternionToMatrix(&result, &matrix);
    m_state.vehicle->SetMatrix(matrix);
}

// 0x00015330
void CRemotePlayer::SetIncarTarget(const CMatrix* matrix, const CVector* position, const CVector* speed)
{
    GameQuaternionFromMatrix(matrix, &m_state.incarTargetRotation);
    m_state.incarTargetPosition = *position;
    m_state.incarTargetSpeed = *speed;
    m_state.vehicle->SetSpeed(*speed);
}

// 0x000153a0
void CRemotePlayer::UpdateTrain(const CMatrix* target, const CVector* targetSpeed, float trainSpeed)
{
    BOOL teleport = FALSE;
    if (!m_state.ped || !m_state.vehicle)
        return;
    CMatrix current;
    m_state.vehicle->GetMatrix(&current);
    if ((target->position.x >= current.position.x ? target->position.x - current.position.x : current.position.x - target->position.x) > g_objectRotationFactor)
        teleport = TRUE;
    if ((target->position.y >= current.position.y ? target->position.y - current.position.y : current.position.y - target->position.y) > g_objectRotationFactor)
        teleport = TRUE;
    if (teleport)
        m_state.vehicle->Teleport(target->position.x, target->position.y, target->position.z);
    CVector speed;
    m_state.vehicle->GetSpeed(&speed);
    speed.x = targetSpeed->x;
    speed.y = targetSpeed->y;
    speed.z = targetSpeed->z;
    m_state.vehicle->SetSpeed(speed);
    m_state.vehicle->SetTrainSpeed(trainSpeed);
}

// 0x000154a0
void CRemotePlayer::UpdateAim(const void* data)
{
    const LocalAimSyncData* sync = (const LocalAimSyncData*)data;
    CPed* ped = m_state.ped;
    if (!ped)
        return;
    ped->SetCameraMode(sync->cameraMode);
    CameraAim aim;
    CVector up = {0, 0, 0};
    CVector direction;
    aim.front.x = sync->front.x;
    aim.front.y = sync->front.y;
    aim.front.z = sync->front.z;
    direction.x = sync->front.x;
    direction.y = sync->front.y;
    direction.z = sync->front.z;
    GameBuildAimUpVector(&direction, &up);
    aim.up = *(AimVector*)&up;
    aim.source.x = sync->source.x;
    aim.source.y = sync->source.y;
    aim.source.z = sync->source.z;
    aim.sourceBeforeLookBehind.x = sync->source.x;
    aim.sourceBeforeLookBehind.y = sync->source.y;
    aim.sourceBeforeLookBehind.z = sync->source.z;
    m_state.ped->SetAim(&aim);
    m_state.ped->SetAimZ(sync->aimZ);
    m_state.ped->SetCameraExtZoomAndAspectRatio(sync->zoom * g_remoteAimZoomScale, sync->aspect * g_remoteAimAspectScale);
    DWORD* slot = (DWORD*)m_state.ped->GetCurrentWeaponSlot();
    if (sync->weaponState == 3)
        slot[1] = 2;
    else if (sync->weaponState != 2)
        slot[2] = sync->weaponState;
    else if (slot[2] < 2)
        slot[2] = 2;
}

// 0x00015600
void CRemotePlayer::UpdateUnoccupied(const void* data)
{
    const UnoccupiedSyncData* sync = (const UnoccupiedSyncData*)data;
    WORD id = sync->vehicle;
    if (!id || id == 0xffff)
        return;
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    if (!vehicles)
        return;
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehicles, id);
    // Native publishes the owner even for an invalid/nonexistent vehicle index.
    vehicles->SetUnoccupiedSyncOwner(id, m_state.id);
    if (!vehicle || vehicle->HasDriver() || vehicle->GetTractor())
        return;
    CMatrix matrix;
    vehicle->GetMatrix(&matrix);
    matrix.up.x = sync->up.x;
    matrix.up.y = sync->up.y;
    matrix.up.z = sync->up.z;
    matrix.right.x = sync->right.x;
    matrix.right.y = sync->right.y;
    matrix.right.z = sync->right.z;
    if (FloatOffset(sync->position.x, matrix.position.x) <= g_objectMutationStep && FloatOffset(sync->position.y, matrix.position.y) <= g_objectMutationStep && FloatOffset(sync->position.z, matrix.position.z) <= g_objectMutationStep)
        return;
    if (FloatOffset(sync->position.x, matrix.position.x) > g_remoteVehicleAxisTeleportDistance || FloatOffset(sync->position.y, matrix.position.y) > g_remoteVehicleAxisTeleportDistance || FloatOffset(sync->position.z, matrix.position.z) > g_frameScaleMultiplier)
    {
        matrix.position = sync->position;
        vehicle->SetMatrix(matrix);
        vehicle->SetSpeed(sync->speed);
        vehicle->SetTurnSpeed(sync->turnSpeed);
        return;
    }
    vehicle->SetMatrix(matrix);
    vehicle->SetSpeed(sync->speed);
    vehicle->SetTurnSpeed(sync->turnSpeed);
    CVector speed = {0, 0, 0};
    vehicle->GetSpeed(&speed);
    if (FloatOffset(sync->position.x, matrix.position.x) > g_remoteUnoccupiedCorrectionThreshold)
        speed.x += (sync->position.x - matrix.position.x) * g_remoteIncarCorrection;
    if (FloatOffset(sync->position.y, matrix.position.y) > g_remoteUnoccupiedCorrectionThreshold)
        speed.y += (sync->position.y - matrix.position.y) * g_remoteIncarCorrection;
    if (FloatOffset(sync->position.z, matrix.position.z) > g_remoteUnoccupiedCorrectionThreshold)
        speed.z += (sync->position.z - matrix.position.z) * g_remoteIncarCorrection;
    vehicle->SetSpeed(speed);
    vehicle->m_dwRemoteUnoccupiedSync = 1;
}

// 0x00015950
void CRemotePlayer::UpdateTrailer(const void* data)
{
    const LocalTrailerSyncData* sync = (const LocalTrailerSyncData*)data;
    WORD id = sync->vehicle;
    if (!id || id == 0xffff)
        return;
    CVehiclePool* vehiclePool = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    CVehicle* trailer = VEHICLE_POOL_GET_AT(vehiclePool, id);
    CVehicle* tractor = m_state.vehicle;
    if (!tractor || !trailer)
        return;
    if (!trailer->IsTrailer() && !tractor->IsTowtruck())
        return;
    if (tractor->GetTrailer() != trailer)
    {
        tractor->SetTrailer(trailer);
        tractor->AttachTrailer();
    }
    CMatrix matrix;
    trailer->GetMatrix(&matrix);
    GameQuaternionToMatrixComponents(&sync->rotation, &matrix);
    if (FloatOffset(sync->position.x, matrix.position.x) <= g_textDrawHalf && FloatOffset(sync->position.y, matrix.position.y) <= g_textDrawHalf && FloatOffset(sync->position.z, matrix.position.z) <= g_textDrawHalf)
        return;
    if (FloatOffset(sync->position.x, matrix.position.x) > g_remoteVehicleAxisTeleportDistance || FloatOffset(sync->position.y, matrix.position.y) > g_remoteVehicleAxisTeleportDistance || FloatOffset(sync->position.z, matrix.position.z) > g_frameScaleMultiplier)
    {
        matrix.position.x = sync->position.x;
        matrix.position.y = sync->position.y;
        matrix.position.z = sync->position.z;
        trailer->SetMatrix(matrix);
        trailer->SetSpeed(sync->speed);
        trailer->SetTurnSpeed(sync->turnSpeed);
        return;
    }
    trailer->SetMatrix(matrix);
    trailer->SetTurnSpeed(sync->turnSpeed);
    CVector speed = {0, 0, 0};
    trailer->GetSpeed(&speed);
    if (FloatOffset(sync->position.x, matrix.position.x) > g_pedDrunkSpeedThreshold)
        speed.x += (sync->position.x - matrix.position.x) * g_remoteTrailerCorrection;
    if (FloatOffset(sync->position.y, matrix.position.y) > g_pedDrunkSpeedThreshold)
        speed.y += (sync->position.y - matrix.position.y) * g_remoteTrailerCorrection;
    if (FloatOffset(sync->position.z, matrix.position.z) > g_pedDrunkSpeedThreshold)
        speed.z += (sync->position.z - matrix.position.z) * g_remoteTrailerCorrection;
    trailer->SetSpeed(speed);
}

// 0x00015c60
void CRemotePlayer::ResetData()
{
    m_state.vehicleId = 0;
    *(DWORD*)&m_state.reportedHealth = 0;
    *(DWORD*)&m_state.reportedArmour = 0;
    m_state.vehicle = 0;
    m_state.seat = 0;
    m_state.passengerDriveby = 0;
    m_state.markerX = 0;
    m_state.markerY = 0;
    m_state.markerZ = 0;
    m_state.specialAction = 0;
    m_state.appliedAnimation = 0;
    m_state.status = 2;
    memset(&m_state.onfoot, 0, 68);
    memset(&m_state.incar, 0, 63);
    memset(&m_state.passenger, 0, 24);
    memset(m_state.unknownf5, 0, 31);
    memset(&m_state.headDirection, 0, 12);
    DWORD marker = m_state.marker;
    if (marker)
    {
        g_pGame->DeleteMarker(marker);
        m_state.marker = 0;
    }
    m_state.markerEnabled = 0;
    if (g_pNetGame)
        m_state.lastNetworkTimestamp = (DWORD)((CNetGame*)g_pNetGame)->GetCounter();
}

// 0x00015d50
__declspec(naked) float CRemotePlayer::GetDistanceToPlayer(CRemotePlayer* other)
{
    // clang-format off
    __asm {
        mov ecx,dword ptr [ecx+4]
        sub esp,80h
        test ecx,ecx
        jnz have_ped
        fld g_remoteAbsentDistance
        add esp,80h
        ret 4
    have_ped:
        lea eax,[esp]
        push eax
        call CEntity::GetMatrix
        mov edx,dword ptr [esp+84h]
        lea ecx,[esp+40h]
        push ecx
        mov ecx,dword ptr [edx+4]
        call CEntity::GetMatrix
        fld dword ptr [esp+38h]
        fsub dword ptr [esp+78h]
        fld dword ptr [esp+34h]
        fsub dword ptr [esp+74h]
        fld dword ptr [esp+30h]
        fsub dword ptr [esp+70h]
        fld st(0)
        fmul st,st(1)
        fld st(2)
        fmul st,st(3)
        faddp st(1),st
        fld st(3)
        fmul st,st(4)
        faddp st(1),st
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        add esp,80h
        ret 4
    }
    // clang-format on
}

// 0x00015dd0
__declspec(naked) float CRemotePlayer::GetDistanceToLocalPlayer()
{
    // clang-format off
    __asm {
        mov eax,ecx
        mov ecx,dword ptr [eax+4]
        test ecx,ecx
        jnz select_entity
        fld g_remoteAbsentDistance
        ret
    select_entity:
        cmp byte ptr [eax+1ah],13h
        jne selected
        mov eax,dword ptr [eax+8]
        test eax,eax
        jz selected
        mov ecx,eax
    selected:
        jmp CEntity::GetDistanceToLocalPlayer
    }
    // clang-format on
}

// 0x00015e00
void CRemotePlayer::SetColor(DWORD color)
{
    PlayerColors::Set(m_state.id, color);
}

// 0x00015e20
DWORD CRemotePlayer::GetColorAsRGBA()
{
    return PlayerColors::Get(m_state.id);
}

// 0x00015e30
DWORD CRemotePlayer::GetColorAsARGB()
{
    return (PlayerColors::Get(m_state.id) >> 8) | 0xff000000;
}

// 0x00015e50
void CRemotePlayer::EnterVehicle(WORD id, BOOL passenger)
{
    BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
    CVehiclePool* vehicles = *(CVehiclePool**)(pools + 0xc);
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehicles, id);
    CPed* ped = m_state.ped;
    if (!ped || !vehicle || ped->IsInVehicle())
        return;
    DWORD ref = vehicles->GetRef((int)id);
    if (!ref || ref == 0xffff)
        return;
    m_state.ped->SetKeys(0, 0, 0);
    m_state.ped->EnterVehicle(ref, passenger);
}

// 0x00015ee0
void CRemotePlayer::ExitVehicle()
{
    CPed* ped = m_state.ped;
    if (!ped || !ped->IsInVehicle())
        return;
    m_state.ped->SetKeys(0, 0, 0);
    m_state.ped->ExitVehicle();
}

// 0x00015f10
void CRemotePlayer::ChangeState(BYTE newState, BYTE oldState)
{
    if (newState != 19 || oldState != 17)
        return;
    CPed* ped = g_pGame->GetPlayerPed();
    if (!ped || !ped->IsInVehicle() || ped->IsPassenger())
        return;
    CVehiclePool* vehicles = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
    WORD id = vehicles->Find(ped->GetVehicle());
    if (id != *(WORD*)((BYTE*)this + 2))
        return;
    CMatrix matrix;
    ped->GetMatrix(&matrix);
    float z = matrix.position.z + 1.0f;
    ped->WarpFromVehicle(matrix.position.x, matrix.position.y, z);
    g_pGame->DisplayGameText(g_remoteCarJackedText, 1000, 5);
}

// 0x00015fd0
int CRemotePlayer::GetStatus()
{
    if (!m_state.ped)
        return 0;
    if (!m_state.ped->DoesExist())
        return 0;
    if (m_state.ped->GetVehicleTransitionTaskState())
        return 0;
    if (!m_state.ped->HasTaskType704())
        return (int)m_state.status;
    return 0;
}

// 0x00016010
void CRemotePlayer::UpdateBullet(const void* data)
{
    CPed* ped = m_state.ped;
    if (!ped || !ped->DoesExist())
        return;
    const BulletSyncData* sync = (const BulletSyncData*)data;
    PedBulletData bullet;
    memset(&bullet, 0, sizeof(bullet));
    bullet.origin.x = sync->origin.x;
    bullet.origin.y = sync->origin.y;
    bullet.origin.z = sync->origin.z;
    bullet.target.x = sync->target.x;
    bullet.target.y = sync->target.y;
    bullet.target.z = sync->target.z;
    bullet.offset.x = sync->offset.x;
    bullet.offset.y = sync->offset.y;
    bullet.offset.z = sync->offset.z;
    BYTE type = sync->type;
    if (type)
    {
        if (bullet.offset.x > 300.0f || bullet.offset.x < -300.0f || bullet.offset.y > 300.0f || bullet.offset.y < -300.0f || bullet.offset.z > 300.0f || bullet.offset.z < -300.0f)
            return;
        if (type == 1)
        {
            CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
            if (players)
            {
                WORD player = sync->targetId;
                if (player == players->GetLocalId())
                    bullet.entity = g_pGame->GetPlayerPed()->GetGtaActor();
                else
                {
                    if (player == m_state.id)
                        return;
                    if (players->IsConnected(player))
                    {
                        CPed* target = players->GetPlayer(player)->GetPed();
                        if (target)
                            bullet.entity = target->GetGtaActor();
                    }
                }
            }
        }
        else if (type == 2)
        {
            CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
            if (vehicles)
            {
                WORD vehicle = sync->targetId;
                if (vehicles->DoesExist(vehicle))
                    bullet.entity = vehicles->Get(vehicle)->m_pGameVehicle;
            }
        }
    }
    if (m_state.ped->DoesExist())
    {
        BYTE weapon = sync->weapon;
        if (m_state.ped->GetCurrentWeapon() != weapon)
        {
            m_state.ped->SetArmedWeapon(weapon, 1);
            weapon = sync->weapon;
            if (m_state.ped->GetCurrentWeapon() != weapon)
            {
                m_state.ped->GiveWeapon(weapon, 9999);
                m_state.ped->SetArmedWeapon(sync->weapon, 1);
            }
        }
    }
    m_state.ped->SetBulletData(&bullet);
    m_state.ped->FireWeapon();
}

// 0x00016230
void CRemotePlayer::SetState(BYTE state)
{
    if (state != m_state.playerState)
    {
        ChangeState(state, m_state.playerState);
        m_state.playerState = state;
    }
}

// 0x00016250
CRemotePlayer::CRemotePlayer()
{
    DWORD(WINAPI * tick)() = GetTickCount;
    m_state.vehicleId = 0;
    m_state.playerState = 0;
    m_state.id = 0xffff;
    m_state.ped = 0;
    m_state.updateType = 0;
    m_state.team = 0xff;
    m_state.showNameTag = 1;
    m_state.unknown0c = 0;
    m_state.jetpackState = 0;
    m_state.marker = 0;
    m_state.specialAction = 0;
    m_state.rawFlag1c = 0;
    m_state.scriptedAnimation = 0;
    m_state.lastHeadUpdateTick = tick();
    m_state.lastHeadTaskTick = tick();
    m_state.lastUpdateTick = tick();
    ResetData();
}

// 0x000162c0
// 0x00013610 scalar deleting destructor
CRemotePlayer::~CRemotePlayer()
{
    DWORD marker = m_state.marker;
    if (marker)
    {
        g_pGame->DeleteMarker(marker);
        m_state.marker = 0;
    }
    CPed* ped = m_state.ped;
    m_state.markerEnabled = 0;
    if (ped)
    {
        g_pGame->RemovePed(ped);
        m_state.ped = 0;
    }
}

// 0x00016310
extern "C" char asm_d_07a8f637af[];
#pragma comment(linker, "/alternatename:_asm_d_07a8f637af=?g_remoteVendingAnimation@@3QBDB") // @0x10118218
extern "C" char asm_d_12d37f9b6a[];
#pragma comment(linker, "/alternatename:_asm_d_12d37f9b6a=__real@00000000") // @0x101179b0
extern "C" char asm_d_55f4234040[];
#pragma comment(linker, "/alternatename:_asm_d_55f4234040=?g_remoteCarryAnimation@@3QBDB") // @0x10118204
extern "C" char asm_d_d02db97b6b[];
#pragma comment(linker, "/alternatename:_asm_d_d02db97b6b=?g_remoteCarryLibrary@@3QBDB") // @0x10118210
extern "C" char asm_d_e8fa99650f[];
#pragma comment(linker, "/alternatename:_asm_d_e8fa99650f=?g_gameVendingLibrary@@3QBDB") // @0x10118224
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_032b6caccd();
#pragma comment(linker, "/alternatename:_asm_f_032b6caccd=?SetIncarTarget@CRemotePlayer@@QAEXPBVCMatrix@@PBUCVector@@1@Z")
extern "C" void asm_f_06a4c021c7();
#pragma comment(linker, "/alternatename:_asm_f_06a4c021c7=?DoesExist@CVehicle@@QAEHXZ")
extern "C" void asm_f_0bc0306730();
#pragma comment(linker, "/alternatename:_asm_f_0bc0306730=?SetArmedWeapon@CPed@@QAEXKE@Z")
extern "C" void asm_f_14407211d9();
#pragma comment(linker, "/alternatename:_asm_f_14407211d9=?EnablePassengerDrivebyMode@CPed@@QAEHXZ")
extern "C" void asm_f_158c40a86c();
#pragma comment(linker, "/alternatename:_asm_f_158c40a86c=?EnableSiren@CVehicle@@QAEXH@Z")
extern "C" void asm_f_1aee8eed6f();
#pragma comment(linker, "/alternatename:_asm_f_1aee8eed6f=?SetCollisionProcessed@CEntity@@QAEXH@Z")
extern "C" void asm_f_1ca6606cc5();
#pragma comment(linker, "/alternatename:_asm_f_1ca6606cc5=?ProcessSpecialAction@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_223c501779();
#pragma comment(linker, "/alternatename:_asm_f_223c501779=?ApplyPackedAnimation@CPed@@QAEXK@Z")
extern "C" void asm_f_2506669b12();
#pragma comment(linker, "/alternatename:_asm_f_2506669b12=?SetState@CPed@@QAEXE@Z")
extern "C" void asm_f_26a7580a15();
#pragma comment(linker, "/alternatename:_asm_f_26a7580a15=?ProcessVehicleHorn@CPed@@QAEXXZ")
extern "C" void asm_f_28070e67f5();
#pragma comment(linker, "/alternatename:_asm_f_28070e67f5=?StopTaskType1022@CPed@@QAEXXZ")
extern "C" void asm_f_2cb4f56b05();
#pragma comment(linker, "/alternatename:_asm_f_2cb4f56b05=?DoesExist@CEntity@@QAEHXZ")
extern "C" void asm_f_30affe7f70();
#pragma comment(linker, "/alternatename:_asm_f_30affe7f70=?HasTaskType1022@CPed@@QAEHXZ")
extern "C" void asm_f_3a799adb7b();
#pragma comment(linker, "/alternatename:_asm_f_3a799adb7b=?DetachTrailer@CVehicle@@QAEXXZ")
extern "C" void asm_f_41b21a879a();
#pragma comment(linker, "/alternatename:_asm_f_41b21a879a=?SetLandingGearState@CVehicle@@QAEXH@Z")
extern "C" void asm_f_41fba33e68();
#pragma comment(linker, "/alternatename:_asm_f_41fba33e68=?GetState@CPed@@QAEEXZ")
extern "C" void asm_f_54ba112634();
#pragma comment(linker, "/alternatename:_asm_f_54ba112634=?UpdateIncarSpeedAndPosition@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_58abc68300();
#pragma comment(linker, "/alternatename:_asm_f_58abc68300=?HasSurfingTarget@CRemotePlayer@@QAEHXZ")
extern "C" void asm_f_599717a98c();
#pragma comment(linker, "/alternatename:_asm_f_599717a98c=?SetCollisionFlag@CEntity@@QAEXH@Z")
extern "C" void asm_f_5db59c0fa2();
#pragma comment(linker, "/alternatename:_asm_f_5db59c0fa2=?IsRC@CVehicle@@QAEHXZ")
extern "C" void asm_f_5dd469226a();
#pragma comment(linker, "/alternatename:_asm_f_5dd469226a=?GameQuaternionToMatrixComponents@@YAXPBUGameQuaternion@@PAVCMatrix@@@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_76e6c60e75();
#pragma comment(linker, "/alternatename:_asm_f_76e6c60e75=?SetHealth@CVehicle@@QAEXM@Z")
extern "C" void asm_f_7a5e22d843();
#pragma comment(linker, "/alternatename:_asm_f_7a5e22d843=?SetOnfootTarget@CRemotePlayer@@QAEXPBUCVector@@0@Z")
extern "C" void asm_f_7de50a99d7();
#pragma comment(linker, "/alternatename:_asm_f_7de50a99d7=?SetSpeed@CEntity@@QAEXUCVector@@@Z")
extern "C" void asm_f_7eb8de1e8f();
#pragma comment(linker, "/alternatename:_asm_f_7eb8de1e8f=?GameQuaternionNormalize@@YAXPAUGameQuaternion@@@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_852052caa6();
#pragma comment(linker, "/alternatename:_asm_f_852052caa6=?SetKeys@CPed@@QAEXGGG@Z")
extern "C" void asm_f_93c68e8a19();
#pragma comment(linker, "/alternatename:_asm_f_93c68e8a19=?HasTaskType401@CPed@@QAEHXZ")
extern "C" void asm_f_95c1c3e2d0();
#pragma comment(linker, "/alternatename:_asm_f_95c1c3e2d0=?ProcessHead@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_a422e3b175();
#pragma comment(linker, "/alternatename:_asm_f_a422e3b175=?UpdateOnfootSpeedAndPosition@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_a6630cc4bd();
#pragma comment(linker, "/alternatename:_asm_f_a6630cc4bd=?DestroyParachute@CPed@@QAEXXZ")
extern "C" void asm_f_a97391d674();
#pragma comment(linker, "/alternatename:_asm_f_a97391d674=?SetBackendFloat64c@CVehicle@@QAEXM@Z")
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_b81ce2b184();
#pragma comment(linker, "/alternatename:_asm_f_b81ce2b184=?UpdateTrain@CRemotePlayer@@QAEXPBVCMatrix@@PBUCVector@@M@Z")
extern "C" void asm_f_b9ae7d5ffc();
#pragma comment(linker, "/alternatename:_asm_f_b9ae7d5ffc=?SetMatrix@CEntity@@QAEXVCMatrix@@@Z")
extern "C" void asm_f_bfdbe4a153();
#pragma comment(linker, "/alternatename:_asm_f_bfdbe4a153=?UpdateOnfootRotation@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_d330730a5c();
#pragma comment(linker, "/alternatename:_asm_f_d330730a5c=?ResetData@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_dddbd941b9();
#pragma comment(linker, "/alternatename:_asm_f_dddbd941b9=?SetTrailer@CVehicle@@QAEXPAV1@@Z")
extern "C" void asm_f_e86f6dcaa6();
#pragma comment(linker, "/alternatename:_asm_f_e86f6dcaa6=?ApplyAnimation@CPed@@QAEXPBD0MKKKKH@Z")
extern "C" void asm_f_e960194761();
#pragma comment(linker, "/alternatename:_asm_f_e960194761=?SetHydraThrusters@CVehicle@@QAEXK@Z")
extern "C" void asm_f_ec2d84a778();
#pragma comment(linker, "/alternatename:_asm_f_ec2d84a778=?GetSubtype@CVehicle@@QAEHXZ")
extern "C" void asm_f_ef79cfeb17();
#pragma comment(linker, "/alternatename:_asm_f_ef79cfeb17=?RemovePed@CGame@@QAEHPAVCPed@@@Z")
extern "C" void asm_f_f115e3c9e6();
#pragma comment(linker, "/alternatename:_asm_f_f115e3c9e6=?GetTrailer@CVehicle@@QAEPAV1@XZ")
extern "C" void asm_f_f22416055b();
#pragma comment(linker, "/alternatename:_asm_f_f22416055b=?GiveWeapon@CPed@@QAEXHH@Z")
extern "C" void asm_f_f282bbba6a();
#pragma comment(linker, "/alternatename:_asm_f_f282bbba6a=?SetDancePoseState@CPed@@QAEXK@Z")
extern "C" void asm_f_f36f37ab4e();
#pragma comment(linker, "/alternatename:_asm_f_f36f37ab4e=?UpdateIncarRotation@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_fa374f5a08();
#pragma comment(linker, "/alternatename:_asm_f_fa374f5a08=?SetHealth@CPed@@QAEXM@Z")
extern "C" void asm_f_fd9bee2b44();
#pragma comment(linker, "/alternatename:_asm_f_fd9bee2b44=?HasDanceState@CPed@@QAEHXZ")
__declspec(naked) void CRemotePlayer::Process()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x90
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x04  ; mov eax, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x13 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c3c
    __asm _emit 0x8a __asm _emit 0x4d __asm _emit 0x1a  ; mov cl, byte ptr [ebp + 0x1a]
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xeb __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c1f
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xc5 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0x1c5]
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x1a  ; mov al, byte ptr [ebp + 0x1a]
    __asm _emit 0x2b __asm _emit 0xf1  ; sub esi, ecx
    __asm _emit 0x3c __asm _emit 0x11  ; cmp al, 0x11
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], esi
    __asm _emit 0xbb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 2
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x92 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100164ea
    __asm _emit 0x80 __asm _emit 0xbd __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x10  ; cmp byte ptr [ebp + 0x1c4], 0x10
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x85 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100164ea
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x75 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100164ea
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_58abc68300
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x18  ; jne 0x10016398
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0x62  ; lea eax, [ebp + 0x62]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4d __asm _emit 0x42  ; lea ecx, [ebp + 0x42]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_7a5e22d843
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_a422e3b175
    __asm _emit 0xeb __asm _emit 0x0f  ; jmp 0x100163a7
    __asm _emit 0x8d __asm _emit 0x55 __asm _emit 0x62  ; lea edx, [ebp + 0x62]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0x42  ; lea eax, [ebp + 0x42]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_7a5e22d843
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x5d  ; je 0x10016410
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x5d __asm _emit 0x60  ; mov bl, byte ptr [ebp + 0x60]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xcb  ; mov cl, bl
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc1  ; cmp al, cl
    __asm _emit 0x74 __asm _emit 0x44  ; je 0x1001640b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_0bc0306730
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x5d __asm _emit 0x60  ; mov bl, byte ptr [ebp + 0x60]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xd3  ; mov dl, bl
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc2  ; cmp al, dl
    __asm _emit 0x74 __asm _emit 0x23  ; je 0x1001640b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x68 __asm _emit 0x0f __asm _emit 0x27 __asm _emit 0x00 __asm _emit 0x00  ; push 0x270f
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_f22416055b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x60  ; mov al, byte ptr [ebp + 0x60]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe0 __asm _emit 0x3f  ; and eax, 0x3f
    __asm _emit 0x50  ; push eax
    __asm call asm_f_0bc0306730
    __asm _emit 0xbb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 2
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x40  ; mov al, byte ptr [ebp + 0x40]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x79 __asm _emit 0x25  ; jns 0x1001643f
    __asm call asm_f_8154aaaeef
    __asm _emit 0x3c __asm _emit 0x22  ; cmp al, 0x22
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1001643b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x3c __asm _emit 0x23  ; cmp al, 0x23
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x1001643b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x3c __asm _emit 0x24  ; cmp al, 0x24
    __asm _emit 0x75 __asm _emit 0x17  ; jne 0x10016452
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0xeb __asm _emit 0x0b  ; jmp 0x1001644a
    __asm call asm_f_41fba33e68
    __asm _emit 0x3c __asm _emit 0x0c  ; cmp al, 0xc
    __asm _emit 0x75 __asm _emit 0x0a  ; jne 0x10016452
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_2506669b12
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x7c  ; mov eax, dword ptr [ebp + 0x7c]
    __asm _emit 0x39 __asm _emit 0x85 __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1c0], eax
    __asm _emit 0x74 __asm _emit 0x51  ; je 0x100164ae
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001646a
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_223c501779
    __asm _emit 0x39 __asm _emit 0x7d __asm _emit 0x7c  ; cmp dword ptr [ebp + 0x7c], edi
    __asm _emit 0x75 __asm _emit 0x30  ; jne 0x1001649f
    __asm _emit 0x81 __asm _emit 0xbd __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x7c __asm _emit 0x06 __asm _emit 0x04 __asm _emit 0x18  ; cmp dword ptr [ebp + 0x1c0], 0x1804067c
    __asm _emit 0x75 __asm _emit 0x24  ; jne 0x1001649f
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x40  ; push 0x40800000
    __asm push offset asm_d_e8fa99650f  ; 6824821110
    __asm push offset asm_d_07a8f637af  ; 6818821110
    __asm call asm_f_e86f6dcaa6
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x7c __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [ebp + 0x7c], 0xffffffff
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x7c  ; mov eax, dword ptr [ebp + 0x7c]
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1c0], eax
    __asm _emit 0x89 __asm _emit 0xbd __asm _emit 0xcd __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1cd], edi
    __asm _emit 0x39 __asm _emit 0xbd __asm _emit 0xcd __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1cd], edi
    __asm _emit 0x75 __asm _emit 0x2c  ; jne 0x100164e2
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x75 __asm _emit 0x28  ; jne 0x100164e2
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_93c68e8a19
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x1c  ; je 0x100164e2
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x40  ; push 0x40800000
    __asm push offset asm_d_d02db97b6b  ; 6810821110
    __asm push offset asm_d_55f4234040  ; 6804821110
    __asm call asm_f_e86f6dcaa6
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x08  ; mov dword ptr [ebp + 8], edi
    __asm _emit 0xe9 __asm _emit 0x2b __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10016815
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x13  ; cmp byte ptr [ebp + 0x1a], 0x13
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xde __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100166d2
    __asm _emit 0x80 __asm _emit 0xbd __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x11  ; cmp byte ptr [ebp + 0x1c4], 0x11
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100166d2
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xc1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100166d2
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x3b __asm _emit 0xcf  ; cmp ecx, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x20 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c3c
    __asm call asm_f_06a4c021c7
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x13 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c3c
    __asm _emit 0x8d __asm _emit 0xb5 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [ebp + 0x88]
    __asm _emit 0x56  ; push esi
    __asm call asm_f_7eb8de1e8f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x56  ; push esi
    __asm call asm_f_5dd469226a
    __asm _emit 0x8d __asm _emit 0xb5 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [ebp + 0x98]
    __asm _emit 0x8b __asm _emit 0xd6  ; mov edx, esi
    __asm _emit 0x8b __asm _emit 0x02  ; mov eax, dword ptr [edx]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x08  ; mov edx, dword ptr [edx + 8]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; mov dword ptr [esp + 0x60], ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; mov dword ptr [esp + 0x50], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x58  ; mov dword ptr [esp + 0x58], edx
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x1a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x21a
    __asm _emit 0x74 __asm _emit 0x3b  ; je 0x100165a9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x19 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x219
    __asm _emit 0x74 __asm _emit 0x2c  ; je 0x100165a9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0xc1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1c1
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x100165a9
    __asm _emit 0x8d __asm _emit 0x85 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [ebp + 0xa4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_032b6caccd
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_54ba112634
    __asm _emit 0xeb __asm _emit 0x1a  ; jmp 0x100165c3
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xbb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x95 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [ebp + 0xa4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b81ce2b184
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x08 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x208
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x100165e1
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0xbb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_e960194761
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_ec2d84a778
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x74 __asm _emit 0x0d  ; je 0x100165fb
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_ec2d84a778
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x06  ; cmp eax, 6
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x1001660a
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xbb]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_a97391d674
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x95 __asm _emit 0xb7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; movzx edx, byte ptr [ebp + 0xb7]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_158c40a86c
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x85 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; movzx eax, byte ptr [ebp + 0xb8]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_41b21a879a
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0xb0]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_76e6c60e75
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [ebp + 0xb9]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xc7  ; cmp ax, di
    __asm _emit 0x74 __asm _emit 0x06  ; je 0x1001664b
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x72 __asm _emit 0x1d  ; jb 0x10016668
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_f115e3c9e6
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x10016668
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_3a799adb7b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x57  ; push edi
    __asm call asm_f_dddbd941b9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x9d __asm _emit 0xb6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov bl, byte ptr [ebp + 0xb6]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xd3  ; mov dl, bl
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc2  ; cmp al, dl
    __asm _emit 0x74 __asm _emit 0x4a  ; je 0x100166c9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_0bc0306730
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x9d __asm _emit 0xb6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov bl, byte ptr [ebp + 0xb6]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xcb  ; mov cl, bl
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc1  ; cmp al, cl
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x100166c9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x68 __asm _emit 0x0f __asm _emit 0x27 __asm _emit 0x00 __asm _emit 0x00  ; push 0x270f
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_f22416055b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x8a __asm _emit 0x95 __asm _emit 0xb6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dl, byte ptr [ebp + 0xb6]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x3f  ; and edx, 0x3f
    __asm _emit 0x52  ; push edx
    __asm call asm_f_0bc0306730
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; mov esi, dword ptr [esp + 0x1c]
    __asm _emit 0xe9 __asm _emit 0x3e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10016810
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x12  ; cmp byte ptr [ebp + 0x1a], 0x12
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1001681c
    __asm _emit 0x80 __asm _emit 0xbd __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x12  ; cmp byte ptr [ebp + 0x1c4], 0x12
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x33 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1001681c
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x23 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001681c
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x3b __asm _emit 0xcf  ; cmp ecx, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x38 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c3c
    __asm call asm_f_06a4c021c7
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x2b __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016c3c
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x58  ; je 0x10016775
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x5d __asm _emit 0x27  ; mov bl, byte ptr [ebp + 0x27]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xcb  ; mov cl, bl
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc1  ; cmp al, cl
    __asm _emit 0x74 __asm _emit 0x44  ; je 0x10016775
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_0bc0306730
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8a __asm _emit 0x5d __asm _emit 0x27  ; mov bl, byte ptr [ebp + 0x27]
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0xd3  ; mov dl, bl
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0x3a __asm _emit 0xc2  ; cmp al, dl
    __asm _emit 0x74 __asm _emit 0x23  ; je 0x10016775
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x68 __asm _emit 0x0f __asm _emit 0x27 __asm _emit 0x00 __asm _emit 0x00  ; push 0x270f
    __asm _emit 0x83 __asm _emit 0xe3 __asm _emit 0x3f  ; and ebx, 0x3f
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_f22416055b
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x27  ; mov al, byte ptr [ebp + 0x27]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x83 __asm _emit 0xe0 __asm _emit 0x3f  ; and eax, 0x3f
    __asm _emit 0x50  ; push eax
    __asm call asm_f_0bc0306730
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_41fba33e68
    __asm _emit 0x3c __asm _emit 0x32  ; cmp al, 0x32
    __asm _emit 0x75 __asm _emit 0x5c  ; jne 0x100167dd
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x26  ; mov al, byte ptr [ebp + 0x26]
    __asm _emit 0xb3 __asm _emit 0x40  ; mov bl, 0x40
    __asm _emit 0x84 __asm _emit 0xc3  ; test bl, al
    __asm _emit 0x74 __asm _emit 0x30  ; je 0x100167ba
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_30affe7f70
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x1f  ; jne 0x100167b5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x100167b5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_14407211d9
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100167b5
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x20], 1
    __asm _emit 0x84 __asm _emit 0x5d __asm _emit 0x26  ; test byte ptr [ebp + 0x26], bl
    __asm _emit 0x75 __asm _emit 0x23  ; jne 0x100167dd
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_30affe7f70
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x17  ; je 0x100167dd
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x100167dd
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_28070e67f5
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x20  ; mov dword ptr [ebp + 0x20], edi
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x26  ; mov al, byte ptr [ebp + 0x26]
    __asm _emit 0xb3 __asm _emit 0x80  ; mov bl, 0x80
    __asm _emit 0x84 __asm _emit 0xc3  ; test bl, al
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x100167fb
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_fd9bee2b44
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100167f6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xeb __asm _emit 0x12  ; jmp 0x10016808
    __asm _emit 0x84 __asm _emit 0x5d __asm _emit 0x26  ; test byte ptr [ebp + 0x26], bl
    __asm _emit 0x75 __asm _emit 0x15  ; jne 0x10016810
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_fd9bee2b44
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10016810
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_f282bbba6a
    __asm _emit 0xbb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 2
    __asm _emit 0xc6 __asm _emit 0x85 __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ebp + 0x1c4], 0
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x11  ; cmp byte ptr [ebp + 0x1a], 0x11
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xb1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100169d7
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xa1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100169d7
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_bfdbe4a153
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_95c1c3e2d0
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_1ca6606cc5
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x3e  ; mov cx, word ptr [ebp + 0x3e]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x3c  ; mov dx, word ptr [ebp + 0x3c]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x40  ; mov ax, word ptr [ebp + 0x40]
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x20  ; mov dword ptr [ebp + 0x20], edi
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_852052caa6
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_58abc68300
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x1001688a
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0x7d __asm _emit 0x7a __asm _emit 0xd0 __asm _emit 0x07  ; cmp word ptr [ebp + 0x7a], 0x7d0
    __asm _emit 0x73 __asm _emit 0x2f  ; jae 0x100168ad
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm call asm_f_1aee8eed6f
    __asm _emit 0x57  ; push edi
    __asm _emit 0xeb __asm _emit 0x1b  ; jmp 0x100168a5
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x18 __asm _emit 0x03  ; cmp byte ptr [ebp + 0x18], 3
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x1001689c
    __asm _emit 0x57  ; push edi
    __asm call asm_f_1aee8eed6f
    __asm _emit 0x57  ; push edi
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x100168a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_1aee8eed6f
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_599717a98c
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x45 __asm _emit 0x62  ; fld dword ptr [ebp + 0x62]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x52  ; jp 0x10016911
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x45 __asm _emit 0x66  ; fld dword ptr [ebp + 0x66]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x40  ; jp 0x10016911
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x45 __asm _emit 0x6a  ; fld dword ptr [ebp + 0x6a]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x2e  ; jp 0x10016911
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x62  ; mov edx, dword ptr [ebp + 0x62]
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x66  ; mov eax, dword ptr [ebp + 0x66]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xcc  ; mov ecx, esp
    __asm _emit 0x89 __asm _emit 0x11  ; mov dword ptr [ecx], edx
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x6a  ; mov edx, dword ptr [ebp + 0x6a]
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x04  ; mov dword ptr [ecx + 4], eax
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x08  ; mov dword ptr [ecx + 8], edx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_7de50a99d7
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x10016927
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xb8 __asm _emit 0x0b __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xbb8
    __asm _emit 0xeb __asm _emit 0x0e  ; jmp 0x1001691f
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10016927
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xdc __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x5dc
    __asm _emit 0x7c __asm _emit 0x06  ; jl 0x10016927
    __asm _emit 0x89 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1d1], ebx
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x2b __asm _emit 0x85 __asm _emit 0xc5 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebp + 0x1c5]
    __asm _emit 0x3d __asm _emit 0xb8 __asm _emit 0x0b __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0xbb8
    __asm _emit 0x0f __asm _emit 0x86 __asm _emit 0xad __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jbe 0x10016beb
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x3c  ; mov word ptr [ebp + 0x3c], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x3e  ; mov word ptr [ebp + 0x3e], ax
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x08  ; mov dword ptr [eax], ecx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x04  ; mov dword ptr [eax + 4], edx
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x08  ; mov dword ptr [eax + 8], ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_7de50a99d7
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; lea edx, [esp + 0x60]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x46  ; mov ecx, dword ptr [ebp + 0x46]
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x42  ; mov eax, dword ptr [ebp + 0x42]
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x4a  ; mov edx, dword ptr [ebp + 0x4a]
    __asm _emit 0x89 __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x94], ecx
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x40  ; sub esp, 0x40
    __asm _emit 0x8b __asm _emit 0xfc  ; mov edi, esp
    __asm _emit 0x89 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd0], eax
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd8], edx
    __asm _emit 0xb9 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x10
    __asm _emit 0x8d __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [esp + 0xa0]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_b9ae7d5ffc
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; mov esi, dword ptr [esp + 0x1c]
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0xbb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 2
    __asm _emit 0xe9 __asm _emit 0x14 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10016beb
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x13  ; cmp byte ptr [ebp + 0x1a], 0x13
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x79 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10016b5a
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x69 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10016b5a
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x3b __asm _emit 0xcf  ; cmp ecx, edi
    __asm _emit 0x74 __asm _emit 0x31  ; je 0x10016a29
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x1a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x21a
    __asm _emit 0x74 __asm _emit 0x25  ; je 0x10016a29
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x19 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x219
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x10016a29
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0xc1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1c1
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x10016a29
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_f36f37ab4e
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x20  ; mov dword ptr [ebp + 0x20], edi
    __asm call asm_f_a6630cc4bd
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x3b __asm _emit 0xcf  ; cmp ecx, edi
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x10016a4c
    __asm call asm_f_5db59c0fa2
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10016a4c
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x08  ; call dword ptr [eax + 8]
    __asm _emit 0x39 __asm _emit 0x7d __asm _emit 0x1c  ; cmp dword ptr [ebp + 0x1c], edi
    __asm _emit 0x74 __asm _emit 0x6a  ; je 0x10016abb
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xa4]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x55  ; jp 0x10016abb
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xa8]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x40  ; jp 0x10016abb
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xac]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x2b  ; jp 0x10016abb
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x08  ; mov ecx, dword ptr [ebp + 8]
    __asm _emit 0x3b __asm _emit 0xcf  ; cmp ecx, edi
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x10016abb
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xa4]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x02  ; mov dword ptr [edx], eax
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xa8]
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x04  ; mov dword ptr [edx + 4], eax
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xac]
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x08  ; mov dword ptr [edx + 8], eax
    __asm call asm_f_7de50a99d7
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov cx, word ptr [ebp + 0x84]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0x82 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dx, word ptr [ebp + 0x82]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0x86 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [ebp + 0x86]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_852052caa6
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_26a7580a15
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xa4]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x3a  ; jp 0x10016b38
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xa8]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x25  ; jp 0x10016b38
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x85 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [ebp + 0xac]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7a __asm _emit 0x10  ; jp 0x10016b38
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x10016b4e
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xb8 __asm _emit 0x0b __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xbb8
    __asm _emit 0xeb __asm _emit 0x0e  ; jmp 0x10016b46
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10016b4e
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xdc __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x5dc
    __asm _emit 0x7e __asm _emit 0x06  ; jle 0x10016b4e
    __asm _emit 0x89 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_95c1c3e2d0
    __asm _emit 0xe9 __asm _emit 0x91 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10016beb
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x12  ; cmp byte ptr [ebp + 0x1a], 0x12
    __asm _emit 0x75 __asm _emit 0x44  ; jne 0x10016ba4
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x38  ; je 0x10016ba4
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_a6630cc4bd
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x2e  ; mov cx, word ptr [ebp + 0x2e]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm call asm_f_852052caa6
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10016b9b
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xb8 __asm _emit 0x0b __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xbb8
    __asm _emit 0x7c __asm _emit 0x06  ; jl 0x10016b9b
    __asm _emit 0x89 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_95c1c3e2d0
    __asm _emit 0xeb __asm _emit 0x47  ; jmp 0x10016beb
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x02  ; mov dword ptr [edx], eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x4a __asm _emit 0x04  ; mov dword ptr [edx + 4], ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x08  ; mov dword ptr [edx + 8], eax
    __asm call asm_f_7de50a99d7
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm call asm_f_852052caa6
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x20  ; mov dword ptr [ebp + 0x20], edi
    __asm _emit 0x80 __asm _emit 0x7d __asm _emit 0x1a __asm _emit 0x20  ; cmp byte ptr [ebp + 0x1a], 0x20
    __asm _emit 0x74 __asm _emit 0x0d  ; je 0x10016bfe
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x7a __asm _emit 0x44  ; push 0x447a0000
    __asm call asm_f_fa374f5a08
    __asm _emit 0x39 __asm _emit 0x9d __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x1d1], ebx
    __asm _emit 0x75 __asm _emit 0x36  ; jne 0x10016c3c
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xdc __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x5dc
    __asm _emit 0x7d __asm _emit 0x2e  ; jge 0x10016c3c
    __asm _emit 0x89 __asm _emit 0xbd __asm _emit 0xd1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x1d1], edi
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x90
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x10016c3c
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_d330730a5c
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x04  ; mov ecx, dword ptr [ebp + 4]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_ef79cfeb17
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x04  ; mov dword ptr [ebp + 4], edi
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x90
    __asm _emit 0xc3  ; ret 
}

// 0x00016c50
BOOL CRemotePlayer::Spawn(BYTE team, int model, int customModel, const CVector* position, float rotation, DWORD color, BYTE fightingStyle)
{
    (void)team;
    if (!g_pGame->IsStarted())
        return FALSE;
    CPed* ped = m_state.ped;
    if (ped)
    {
        g_pGame->RemovePed(ped);
        m_state.ped = 0;
    }
    ped = g_pGame->CreatePed(model, position->x, position->y, position->z, rotation, 1, (BOOL)m_state.rawFlag1c);
    if (ped)
    {
        if (g_customModels && customModel > 20000)
        {
            if (GameIsPedModel(customModel))
                ped->SetModelIndex(customModel);
            else if (g_customModels->DoesExist(customModel))
                ped->SetModelIndex(customModel);
        }
        if (color)
            PlayerColors::Set(m_state.id, color);
        DWORD marker = m_state.marker;
        if (marker)
        {
            g_pGame->DeleteMarker(marker);
            m_state.marker = 0;
        }
        if (*(DWORD*)(*(BYTE**)((BYTE*)g_pNetGame + 0x3d5) + 0x30))
            ped->CreateArrow(m_state.id);
        m_state.ped = ped;
        m_state.reportedHealth = 100.0f;
        ped->SetKeys(0, 0, 0);
        if (fightingStyle != 4)
            ped->SetFightingStyle(fightingStyle);
        if (m_state.playerState != 33)
            m_state.playerState = 33;
        return TRUE;
    }
    if (m_state.playerState)
        m_state.playerState = 0;
    return FALSE;
}

// 0x00016da0
void CRemotePlayer::UpdateOnfoot(const void* data, DWORD timestamp)
{
    const LocalOnfootSyncData* sync = (const LocalOnfootSyncData*)data;
    m_state.vehicle = 0;
    if (timestamp && (int)(timestamp - m_state.lastNetworkTimestamp) < 0)
        return;
    m_state.lastNetworkTimestamp = timestamp;
    m_state.onfoot = *sync;
    m_state.reportedHealth = (float)sync->health;
    m_state.reportedArmour = (float)sync->armour;
    m_state.updateType = 16;
    m_state.lastUpdateTick = GetTickCount();
    m_state.specialAction = sync->specialAction;
    if (m_state.onfoot.animation & 0x80000000)
        m_state.onfoot.animation = 0;
    CPed* ped = m_state.ped;
    if (ped && ped->IsInVehicle() && m_state.specialAction != 3 && m_state.specialAction != 4 && !m_state.ped->HasTaskType704())
        OnExitVehicle();
    if (m_state.playerState != 17)
        m_state.playerState = 17;
}

// 0x00016e70
void CRemotePlayer::UpdateIncar(const void* data, DWORD timestamp)
{
    const LocalIncarSyncData* sync = (const LocalIncarSyncData*)data;
    if (timestamp && (int)(timestamp - m_state.lastNetworkTimestamp) < 0)
        return;
    m_state.lastNetworkTimestamp = timestamp;
    m_state.incar = *sync;
    m_state.vehicleId = sync->vehicle;
    m_state.vehicle = ((CNetGame*)g_pNetGame)->GetVehiclePool()->Get(m_state.vehicleId);
    m_state.seat = 0;
    m_state.reportedHealth = (float)sync->pedHealth;
    m_state.reportedArmour = (float)sync->armour;
    m_state.updateType = 17;
    m_state.lastUpdateTick = GetTickCount();
    m_state.specialAction = 0;
    CPed* ped = m_state.ped;
    if (ped && !ped->IsInVehicle())
        OnEnterVehicle();
    if (m_state.playerState != 19)
    {
        ChangeState(19, m_state.playerState);
        m_state.playerState = 19;
    }
}

// 0x00016f60
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_b0e4d323cf();
#pragma comment(linker, "/alternatename:_asm_f_b0e4d323cf=?OnEnterVehicle@CRemotePlayer@@QAEXXZ")
__declspec(naked) void CRemotePlayer::UpdatePassenger(const void* data)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xd0  ; mov edx, eax
    __asm _emit 0x8b __asm _emit 0x3a  ; mov edi, dword ptr [edx]
    __asm _emit 0x8d __asm _emit 0x4e __asm _emit 0x24  ; lea ecx, [esi + 0x24]
    __asm _emit 0x89 __asm _emit 0x39  ; mov dword ptr [ecx], edi
    __asm _emit 0x8b __asm _emit 0x7a __asm _emit 0x04  ; mov edi, dword ptr [edx + 4]
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x04  ; mov dword ptr [ecx + 4], edi
    __asm _emit 0x8b __asm _emit 0x7a __asm _emit 0x08  ; mov edi, dword ptr [edx + 8]
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x08  ; mov dword ptr [ecx + 8], edi
    __asm _emit 0x8b __asm _emit 0x7a __asm _emit 0x0c  ; mov edi, dword ptr [edx + 0xc]
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], edi
    __asm _emit 0x8b __asm _emit 0x7a __asm _emit 0x10  ; mov edi, dword ptr [edx + 0x10]
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x10  ; mov dword ptr [ecx + 0x10], edi
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x14  ; mov edx, dword ptr [edx + 0x14]
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x14  ; mov dword ptr [ecx + 0x14], edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x08  ; mov cx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x02  ; mov word ptr [esi + 2], cx
    __asm _emit 0x8a __asm _emit 0x50 __asm _emit 0x02  ; mov dl, byte ptr [eax + 2]
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0x88 __asm _emit 0x56 __asm _emit 0x1b  ; mov byte ptr [esi + 0x1b], dl
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x02  ; mov cx, word ptr [esi + 2]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x0c  ; mov edx, dword ptr [edx + 0xc]
    __asm _emit 0x73 __asm _emit 0x17  ; jae 0x10016fd0
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x8a __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [edx + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10016fd0
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x8a __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + ecx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10016fd2
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x08  ; mov dword ptr [esi + 8], edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x48 __asm _emit 0x04  ; movzx ecx, byte ptr [eax + 4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fild dword ptr [esp + 0xc]
    __asm _emit 0xd9 __asm _emit 0x9e __asm _emit 0xb0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fstp dword ptr [esi + 0x1b0]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x50 __asm _emit 0x05  ; movzx edx, byte ptr [eax + 5]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x12  ; mov byte ptr [esi + 0x1c4], 0x12
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fild dword ptr [esp + 0xc]
    __asm _emit 0xd9 __asm _emit 0x9e __asm _emit 0xac __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fstp dword ptr [esi + 0x1ac]
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc5 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x1c5], eax
    __asm _emit 0xc6 __asm _emit 0x46 __asm _emit 0x18 __asm _emit 0x00  ; mov byte ptr [esi + 0x18], 0
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10017027
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10017027
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_b0e4d323cf
    __asm _emit 0x80 __asm _emit 0x7e __asm _emit 0x1a __asm _emit 0x12  ; cmp byte ptr [esi + 0x1a], 0x12
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x10017031
    __asm _emit 0xc6 __asm _emit 0x46 __asm _emit 0x1a __asm _emit 0x12  ; mov byte ptr [esi + 0x1a], 0x12
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00017040
void CRemotePlayer::Remove()
{
    if (m_state.ped)
    {
        ResetData();
        g_pGame->RemovePed(m_state.ped);
        m_state.ped = 0;
    }
    m_state.playerState = 0;
    m_state.showNameTag = 1;
}

// 0x00017080
void CRemotePlayer::Kill()
{
    if (m_state.ped)
    {
        m_state.ped->SetKeys(0, 0, 0);
        m_state.ped->Kill();
    }
    if (m_state.playerState != 32)
        m_state.playerState = 32;
    ResetData();
}

// 0x00017120
void CRemotePlayer::Chat(char* text)
{
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    WORD id = m_state.id;
    // Native expands the name lookup with the missing-slot result first.
    const char* name;
    if (id == pool->localId)
        name = pool->localName.c_str();
    else if (id > 1004)
        name = 0;
    else if (!pool->players[id])
        name = 0;
    else
        name = pool->players[id]->GetName();
    g_pChat->AddChatMessage(name, (PlayerColors::Get(id) >> 8) | 0xff000000, text);
}

