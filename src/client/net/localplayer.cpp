#include "net/localplayer.h"
#include "main.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "chatwindow.h"
#include "cmdprocs.h"
#include "cmdwindow.h"
#include "game/actor.h"
#include "game/aimstuff.h"
#include "game/camera.h"
#include "game/custommodels.h"
#include "game/game.h"
#include "game/gta_globals.h"
#include "game/playerped.h"
#include "game/quaternion.h"
#include "game/textdraw.h"
#include "game/util.h"
#include "gui.h"
#include "net/actorpool.h"
#include "net/objectpool.h"
#include "net/playerinfo.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include <stdio.h>
#include <string.h>
// VC7 runtime helper; library entry, not a recovered SA-MP method.
extern "C" __int64 __cdecl _ftol2();
// 0x00117944
extern __declspec(selectany) const float g_localQuaternionSyncThreshold = 0.00001f;
// 0x00117948
extern __declspec(selectany) const float g_localAimZoomScale = 63.0f;
// 0x0011794c
extern __declspec(selectany) const float g_localAimAspectScale = 255.0f;
// 0x00117950
extern __declspec(selectany) const int g_localWastedRpc = 53;
// 0x00117978
extern __declspec(selectany) const float g_localUnoccupiedRange = 90.0f;
// 0x00117880
extern __declspec(selectany) const int g_localSpawnRpc = 52;
// 0x0013c0a0
extern DWORD g_localSkipInitialState = 0x1;
// The selected RakNet dependency uses SA-MP's shifted reliability enumeration.
typedef char LocalRpcReliability[(HIGH_PRIORITY == 1 && RELIABLE_ORDERED == 9 && RELIABLE_SEQUENCED == 10) ? 1 : -1];
// 0x0011787c
extern __declspec(selectany) const int g_localSpawnRequestRpc = 129;
// 0x00117954
extern __declspec(selectany) const int g_localRequestClassRpc = 128;
// 0x00117958
extern __declspec(selectany) const int g_localInteriorChangeRpc = 118;
// 0x0011795c
extern __declspec(selectany) const int g_localChatRpc = 101;
// 0x00117960
extern __declspec(selectany) const int g_localEnterVehicleRpc = 26;
// 0x00117964
extern __declspec(selectany) const int g_localExitVehicleRpc = 154;
// 0x0011796c
extern __declspec(selectany) const int g_localPlayerDamageRpc = 115;
// 0x00117974
extern __declspec(selectany) const int g_localActorDamageRpc = 177;
// 0x00117970
extern __declspec(selectany) const float g_localDamageScale = 0.33f;
// 0x00117840
extern __declspec(selectany) const Scripting::OpcodeInfo g_localTrainCameraCommand = {0x158, "iii"}
;
// 0x0013c0a4
extern DWORD g_localTrainCameraTick = 0xFFFFFFFF;
#include "game/keystuff.h"
// Shared native surfing work buffers; matrix.position aliases are not new globals.
// 0x001569a8
__declspec(selectany) CVector g_localSurfPedTurnSpeed;
// 0x001569b8
__declspec(selectany) CMatrix g_localSurfPedMatrix;
// 0x001569f8
__declspec(selectany) CVector g_localSurfEntitySpeed;
// 0x00156a08
__declspec(selectany) CMatrix g_localSurfInverseMatrix;
// 0x00156a48
__declspec(selectany) CVector g_localSurfPedSpeed;
// 0x00156a58
__declspec(selectany) CMatrix g_localSurfEntityMatrix;
// 0x00156aa4
__declspec(selectany) CVector g_localSurfEntityTurnSpeed;
// 0x0013c0a8
extern DWORD g_localOnFootSendRate = 30;
// 0x0013c0ac
extern DWORD g_localInCarSendRate = 30;
// 0x00117888
extern __declspec(selectany) const char g_localWorldBoundaryText[] = "Stay within the ~r~world boundries";
// 0x00117968
extern __declspec(selectany) const int g_localVehicleDamageRpc = 106;
// 0x00117854
extern __declspec(selectany) const Scripting::OpcodeInfo g_localPedCameraCommand = {0x159, "iii"}
;
// 0x001178ac
extern __declspec(selectany) const float g_localCameraRayLength = 70.0f;
// 0x001178b0
extern __declspec(selectany) const int g_localCameraTargetRpc = 168;
// 0x00117920
extern __declspec(selectany) const char g_localCameraTargetObjectText[] = "CAMERA_TARGET_TYPE_OBJECT: ID(%u)";
// 0x001178fc
extern __declspec(selectany) const char g_localCameraTargetVehicleText[] = "CAMERA_TARGET_TYPE_VEHICLE: ID(%u)";
// 0x001178d8
extern __declspec(selectany) const char g_localCameraTargetPlayerText[] = "CAMERA_TARGET_TYPE_PLAYER: ID(%u)";
// 0x001178b4
extern __declspec(selectany) const char g_localCameraTargetActorText[] = "CAMERA_TARGET_TYPE_ACTOR: ID(%u)";
// 0x0013c0b0
extern DWORD g_localAimSendRate = 30;
DWORD g_rpcInitValue13C0B4 = 0x2;
// 0x00117980
extern __declspec(selectany) const char g_localClassSelectionMessage[] = "Returning to class selection after next death";
#pragma pack(push, 1)
struct LocalSpectatorSyncData
{
    WORD leftRight, upDown, keys;
    CVector position;
};
#pragma pack(pop)

// 0x00002d20
void __stdcall AimStuff::GetCameraExtZoomAndAspectRatio(float* zoom, float* aspect)
{
    // Keeps the out-of-line helper the original has (the transcribed code calls it).
    if (0)
    {
        ((CRemotePlayer*)0)->GetState();
    }
    *zoom = GetCameraExtZoom();
    *aspect = GetAspectRatio();
}

// 0x00002e90
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_00002e90(const BYTE* object)
{
    return *(const DWORD*)(object + 0x28);
}

// 0x00002ea0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_00002ea0(const BYTE* object)
{
    return *(const DWORD*)(object + 0x80);
}

// 0x00002eb0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int OfficialUnused_00002eb0()
{
    return 1;
}

// 0x00002ec0
void CLocalPlayer::ResetData()
{
    m_state.hasSpawnInfo = 0;
    m_state.wantsAnotherClass = 0;
    m_state.waitingForSpawnReply = 0;
    *(DWORD*)&m_state.selectedClass = 0;
    m_state.interior = 0;
    m_state.lastVehicle = 0xffff;
    m_state.rcMode = 0;
    m_state.damageVehicle = 0xffff;
    m_state.cameraTargets[0] = 0xffff;
    m_state.cameraTargets[1] = 0xffff;
    m_state.cameraTargets[2] = 0xffff;
    memset(&m_state.headDirection, 0, 12);
    memset(&m_state.aim, 0, 31);
    memset(&m_state.trailer, 0, 54);
    memset(&m_state.onfoot, 0, 68);
    memset(&m_state.incar, 0, 63);
    DWORD(WINAPI * tick)() = GetTickCount;
    memset(&m_state.passenger, 0, 24);
    m_state.animation = 0;
    m_state.animationSent = 0;
    m_state.aimedPlayer = 0xffff;
    m_state.aimedActor = 0xffff;
    m_state.weaponsUpdateTick = tick();
    m_state.currentWeapon = 0;
    DWORD last = tick();
    m_state.surfingEntity = 0;
    m_state.surfingLocked = 0;
    m_state.cameraTargetTick = last;
}

// 0x00002fd0
void CLocalPlayer::ProcessHead()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return;
    if (g_pGame && !*(DWORD*)((BYTE*)g_pGame + 0x59))
        return;
    if (ped->GetStuff())
        return;
    if (g_deviceObjectEdit && *(DWORD*)(g_deviceObjectEdit + 0x80))
        return;
    CMatrix matrix;
    m_state.ped->GetMatrix(&matrix);
    DWORD now = GetTickCount();
    if (now - m_state.headUpdateTick > 1000)
    {
        CameraAim* aim = AimStuff::GetInternalAim();
        CVector point;
        point.x = aim->front.x * 20.0f + matrix.position.x;
        point.y = aim->front.y * 20.0f + matrix.position.y;
        point.z = aim->front.z * 20.0f + matrix.position.z;
        m_state.headUpdateTick = now;
        m_state.headDirection.x = point.x - matrix.position.x;
        m_state.headDirection.y = point.y - matrix.position.y;
        m_state.headDirection.z = point.z - matrix.position.z;
    }
    if (now - m_state.headTaskTick > 200)
    {
        CVector target;
        target.x = matrix.position.x + m_state.headDirection.x;
        target.y = matrix.position.y + m_state.headDirection.y;
        target.z = matrix.position.z + m_state.headDirection.z;
        m_state.ped->ApplyCommandTask(g_remoteHeadTask, 0, 2000, -1, &target, 0, 0.1f, 500, 3, 0);
        m_state.headTaskTick = now;
    }
}

// 0x00003110
void CLocalPlayer::SetSpecialAction(BYTE action)
{
    switch (action)
    {
        case 0:
            if (m_state.ped->DoesDancing())
                m_state.ped->StopDancing();
            if (m_state.ped->UsingCellphone())
                m_state.ped->EnableCellphone(FALSE);
            if (m_state.ped->DoesUrinating())
                m_state.ped->StopUrinating();
            if (m_state.ped->GetStuff())
                m_state.ped->DropStuff();
            if (m_state.ped->HasJetpack())
                m_state.ped->DisableJetpack();
            if (m_state.ped->HasDanceState())
                m_state.ped->SetDancePoseState(0);
            if (m_state.ped->HasDanceStyle())
                m_state.ped->SetSecondaryPoseState(0);
            break;
        case 2:
            if (!m_state.ped->HasJetpack())
                m_state.ped->EnableJetpack();
            break;
        case 5:
            m_state.ped->StartDancing(0);
            break;
        case 6:
            m_state.ped->StartDancing(1);
            break;
        case 7:
            m_state.ped->StartDancing(2);
            break;
        case 8:
            m_state.ped->StartDancing(3);
            break;
        case 10:
            m_state.ped->HandsUp();
            break;
        case 11:
            if (!m_state.ped->IsInVehicle())
                m_state.ped->EnableCellphone(TRUE);
            break;
        case 13:
            if (m_state.ped->UsingCellphone())
                m_state.ped->EnableCellphone(FALSE);
            break;
        case 68:
            if (!m_state.ped->IsInVehicle())
                GetPed()->StartUrinating();
            break;
        case 20:
            if (!GetPed()->IsInVehicle())
                GetPed()->GiveStuff(1);
            break;
        case 22:
            if (!GetPed()->IsInVehicle())
                GetPed()->GiveStuff(2);
            break;
        case 23:
            if (!GetPed()->IsInVehicle())
                GetPed()->GiveStuff(3);
            break;
        case 21:
            if (!GetPed()->IsInVehicle())
                GetPed()->GiveStuff(4);
            break;
        case 24:
            if (!GetPed()->HasDanceState())
                GetPed()->SetDancePoseState(1);
            break;
        case 25:
            if (!GetPed()->HasDanceStyle())
                GetPed()->SetSecondaryPoseState(1);
            break;
    }
}

// 0x00003390
BYTE CLocalPlayer::GetSpecialAction()
{
    if (GetPed()->HasJetpack())
        return 2;
    if (GetPed()->DoesDancing())
    {
        switch (*(DWORD*)((BYTE*)GetPed() + 0x2d6))
        {
            case 0:
                return 5;
            case 1:
                return 6;
            case 2:
                return 7;
            case 3:
                return 8;
        }
    }
    if (GetPed()->DoesHandsUp())
        return 10;
    if (GetPed()->UsingCellphone())
        return 11;
    if (GetPed()->DoesUrinating())
        return 68;
    if (GetPed()->IsDucking())
        return 1;
    if (GetPed()->GetVehicleTransitionTaskState())
        return 3;
    if (GetPed()->HasTaskType704())
        return 4;
    if (GetPed()->GetStuff())
    {
        if (GetPed()->GetStuff() == 1)
            return 20;
        if (GetPed()->GetStuff() == 2)
            return 22;
        if (GetPed()->GetStuff() == 3)
            return 23;
        if (GetPed()->GetStuff() == 4)
            return 21;
    }
    if (GetPed()->HasDanceState())
        return 24;
    if (GetPed()->HasDanceStyle())
        return 25;
    return 0;
}

// 0x000034b0
void CLocalPlayer::ApplySurfingPhysics()
{
    if (!m_state.surfingEntity)
        return;
    m_state.surfingEntity->GetMatrix(&g_localSurfEntityMatrix);
    m_state.ped->GetMatrix(&g_localSurfPedMatrix);
    m_state.surfingEntity->GetSpeed(&g_localSurfEntitySpeed);
    m_state.surfingEntity->GetTurnSpeed(&g_localSurfEntityTurnSpeed);
    WORD leftRight, upDown;
    m_state.ped->GetKeys(&leftRight, &upDown);
    KeyStuff::GetInternalKeys();
    if (m_state.surfingLocked && !leftRight && !upDown && !m_state.ped->HasTaskType211())
    {
        GameTransformPoint(&g_localSurfPedMatrix.position, &g_localSurfEntityMatrix, &m_state.surfingOffset);
        m_state.ped->ApplyMatrix(g_localSurfPedMatrix);
        m_state.ped->GetSpeed(&g_localSurfPedSpeed);
        memcpy(&g_localSurfPedSpeed.x, &g_localSurfEntitySpeed.x, 8);
        m_state.ped->SetSpeed(g_localSurfPedSpeed);
        m_state.ped->GetTurnSpeed(&g_localSurfPedTurnSpeed);
        g_localSurfPedTurnSpeed.z = g_localSurfEntityTurnSpeed.z;
        m_state.ped->SetTurnSpeed(g_localSurfPedTurnSpeed);
    }
    else
    {
        GameInvertRwMatrix(&g_localSurfInverseMatrix, &g_localSurfEntityMatrix);
        GameTransformPoint(&m_state.surfingOffset, &g_localSurfInverseMatrix, &g_localSurfPedMatrix.position);
    }
}

// 0x00003630
void CLocalPlayer::SetSurfingEntity(CEntity* entity, DWORD locked)
{
    m_state.surfingEntity = entity;
    m_state.surfingLocked = locked;
}

// 0x00003650
extern "C" char asm_d_5d0e477a27[];
#pragma comment(linker, "/alternatename:_asm_d_5d0e477a27=__real@41f00000") // @0x10117878
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_04c8727676();
#pragma comment(linker, "/alternatename:_asm_f_04c8727676=?Get@CObjectPool@@QAEPAVCEntity@@G@Z")
extern "C" void asm_f_0d45bf7cc7();
#pragma comment(linker, "/alternatename:_asm_f_0d45bf7cc7=?HasTaskType208@CPed@@QAEHXZ")
extern "C" void asm_f_12807129bb();
#pragma comment(linker, "/alternatename:_asm_f_12807129bb=?HasTaskType704@CPed@@QAEHXZ")
extern "C" void asm_f_1b6b0623ba();
#pragma comment(linker, "/alternatename:_asm_f_1b6b0623ba=?GetId@CObjectPool@@QAEHPAX@Z")
extern "C" void asm_f_735133384f();
#pragma comment(linker, "/alternatename:_asm_f_735133384f=?GetDistanceToLocalPlayer@CEntity@@QAEMXZ")
extern "C" void asm_f_7aa383836a();
#pragma comment(linker, "/alternatename:_asm_f_7aa383836a=?Get@CVehiclePool@@QAEPAVCVehicle@@G@Z")
extern "C" void asm_f_98256d9622();
#pragma comment(linker, "/alternatename:_asm_f_98256d9622=?GetFloor@CPed@@QAEPAXXZ")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_b175ecaa1f();
#pragma comment(linker, "/alternatename:_asm_f_b175ecaa1f=?ApplySurfingPhysics@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_d4dee54975();
#pragma comment(linker, "/alternatename:_asm_f_d4dee54975=?GetVehicleTransitionTaskState@CPed@@QAEHXZ")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
extern "C" void asm_f_efe8283b9b();
#pragma comment(linker, "/alternatename:_asm_f_efe8283b9b=?IsMoving@CObject@@QAEHXZ")
extern "C" void asm_f_f0691be427();
#pragma comment(linker, "/alternatename:_asm_f_f0691be427=?HasDriver@CVehicle@@QAEHXZ")
__declspec(naked) void CLocalPlayer::ProcessSurfing()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x57  ; push edi
    __asm call asm_f_98256d9622
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x0c  ; mov ecx, dword ptr [eax + 0xc]
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x14  ; mov edx, dword ptr [eax + 0x14]
    __asm _emit 0xbb __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 0xffff
    __asm _emit 0x8b __asm _emit 0xeb  ; mov ebp, ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 0
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xbe __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10003750
    __asm _emit 0x57  ; push edi
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xdb  ; test bx, bx
    __asm _emit 0x74 __asm _emit 0x78  ; je 0x10003717
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xdd  ; cmp bx, bp
    __asm _emit 0x74 __asm _emit 0x73  ; je 0x10003717
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfb __asm _emit 0xd0 __asm _emit 0x07  ; cmp bx, 0x7d0
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10003750
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc3  ; movzx eax, bx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x81 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x8b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10003750
    __asm _emit 0x8b __asm _emit 0xd1  ; mov edx, ecx
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x82 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [edx + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x7e  ; je 0x10003750
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_f0691be427
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x1c  ; jne 0x100036f9
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x39 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x239
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x100036f9
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x3a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x23a
    __asm _emit 0x75 __asm _emit 0x57  ; jne 0x10003750
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_735133384f
    __asm fcomp dword ptr [asm_d_5d0e477a27]  ; d81d78781110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x43  ; jp 0x10003750
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 1
    __asm _emit 0xeb __asm _emit 0x39  ; jmp 0x10003750
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x57  ; push edi
    __asm call asm_f_1b6b0623ba
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xed  ; test bp, bp
    __asm _emit 0x74 __asm _emit 0x28  ; je 0x10003750
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; cmp bp, 0xffff
    __asm _emit 0x74 __asm _emit 0x21  ; je 0x10003750
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_04c8727676
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x10003750
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_efe8283b9b
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10003750
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 2
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_0d45bf7cc7
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xf0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000394f
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_12807129bb
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xe1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000394f
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_d4dee54975
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xd2 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000394f
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10003867
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x2e6]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x75 __asm _emit 0x1a  ; jne 0x100037af
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2fa], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], edi
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc3  ; ret 
    __asm mov ebx, dword ptr [GetTickCount]  ; 8b1d4c721110
    __asm _emit 0xbd __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 1
    __asm _emit 0x3b __asm _emit 0xc5  ; cmp eax, ebp
    __asm _emit 0x75 __asm _emit 0x42  ; jne 0x10003800
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0xda __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x2da]
    __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x7d0
    __asm _emit 0x72 __asm _emit 0x33  ; jb 0x10003800
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e6], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xea __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2ea], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xee __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2ee], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xf2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2f2], edi
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [esi + 0x2d8], 0xffff
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], edi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2fa], edi
    __asm _emit 0x39 __asm _emit 0xae __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + 0x2e6], ebp
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000393d
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0xda __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x2da]
    __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x7d0
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x1e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1000393d
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [esi + 0x2d8]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x73 __asm _emit 0x0c  ; jae 0x1000383a
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_7aa383836a
    __asm _emit 0xeb __asm _emit 0x0f  ; jmp 0x10003849
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x05 __asm _emit 0x30 __asm _emit 0xf8 __asm _emit 0xff __asm _emit 0xff  ; add eax, 0xfffff830
    __asm _emit 0x50  ; push eax
    __asm call asm_f_04c8727676
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x10003859
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], eax
    __asm _emit 0x89 __asm _emit 0xae __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], ebp
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x89 __asm _emit 0xae __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2fa], ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x75 __asm _emit 0x4b  ; jne 0x100038b7
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x2d8], bx
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xda __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2da], eax
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [esi + 0x2d8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_7aa383836a
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x39 __asm _emit 0xbe __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + 0x2e6], edi
    __asm _emit 0x75 __asm _emit 0x13  ; jne 0x100038af
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], ebx
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], edi
    __asm call asm_f_b175ecaa1f
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], ebx
    __asm _emit 0xeb __asm _emit 0x63  ; jmp 0x1000391a
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x75 __asm _emit 0x6f  ; jne 0x1000392b
    __asm _emit 0x81 __asm _emit 0xc5 __asm _emit 0xd0 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00  ; add ebp, 0x7d0
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0xae __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x2d8], bp
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov cx, word ptr [esi + 0x2d8]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xe9 __asm _emit 0xd0 __asm _emit 0x07  ; sub cx, 0x7d0
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xda __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2da], eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm call asm_f_04c8727676
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x38  ; je 0x1000392b
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x2e6]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x17  ; jne 0x10003914
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], 0
    __asm call asm_f_b175ecaa1f
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], edi
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e6], eax
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2fa], 2
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esi + 0x2fa], 0xffffffff
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xfa __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2fa], eax
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], eax
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], eax
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc3  ; ret 
}

// 0x00003970
DWORD CLocalPlayer::HasDataChanged(const void* previous, const void* current, DWORD length)
{
    if (GetTickCount() - m_state.lastChangedDataTick > 500)
    {
        m_state.lastChangedDataTick = GetTickCount();
        return 1;
    }
    if (memcmp(previous, current, length))
    {
        m_state.lastChangedDataTick = GetTickCount();
        return 1;
    }
    return 0;
}

// 0x000039c0
DWORD CLocalPlayer::GetInCarSendRate()
{
    if (m_state.ped)
    {
        if (((CNetGame*)g_pNetGame)->LanMode())
            return 15;
        return g_pGame->CountUsedPlayerSlots() + g_localInCarSendRate;
    }
    else
        return 1000;
}

// 0x00003a00
DWORD CLocalPlayer::GetOnFootSendRate()
{
    if (m_state.ped)
    {
        if (((CNetGame*)g_pNetGame)->LanMode())
            return 15;
        return g_pGame->CountUsedPlayerSlots() + g_localOnFootSendRate;
    }
    else
        return 1000;
}

// 0x00003a40
DWORD CLocalPlayer::GetSendRate()
{
    CPed* ped = m_state.ped;
    if (ped)
    {
        return ped->IsInVehicle() ? GetInCarSendRate() : GetOnFootSendRate();
    }
    else
        return 1000;
}

// 0x00003a70
extern "C" char asm_d_0dbc9e0401[];
#pragma comment(linker, "/alternatename:_asm_d_0dbc9e0401=?g_localSpawnRequestRpc@@3HB") // @0x1011787c
extern "C" void asm_g_11266b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::SendSpawnRequest()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11266b + 11  ; 686b261110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm call asm_f_8986ea64a1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_0dbc9e0401  ; 687c781110
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x00003af0
void CLocalPlayer::SetSpawnInfo(const void* info)
{
    m_state.spawnInfo = *(const LocalSpawnInfo*)info;
    m_state.hasSpawnInfo = 1;
}

// 0x00003b20
extern "C" void asm_g_11268b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_1683ef6782[];
#pragma comment(linker, "/alternatename:_asm_d_1683ef6782=?g_localSpawnRpc@@3HB") // @0x10117880
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" char asm_d_5e1798b102[];
#pragma comment(linker, "/alternatename:_asm_d_5e1798b102=__real@3f000000") // @0x10117884
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_b028be4bc7[];
#pragma comment(linker, "/alternatename:_asm_d_b028be4bc7=?g_localSkipInitialState@@3KA") // @0x1013c0a0
extern "C" char asm_d_f29bfd3b43[];
#pragma comment(linker, "/alternatename:_asm_d_f29bfd3b43=?g_renderSecondDialog@@3PAVCDXUTDialog@@A") // @0x102acabc
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_06838c4b74();
#pragma comment(linker, "/alternatename:_asm_f_06838c4b74=?Detach@CCamera@@QAEXXZ")
extern "C" void asm_f_177db5eb11();
#pragma comment(linker, "/alternatename:_asm_f_177db5eb11=?ResetDamageEntity@CPed@@QAEXXZ")
extern "C" void asm_f_1abe35a46d();
#pragma comment(linker, "/alternatename:_asm_f_1abe35a46d=?DisableTrainTraffic@CGame@@QAEXXZ")
extern "C" void asm_f_335d86059e();
#pragma comment(linker, "/alternatename:_asm_f_335d86059e=?ClearWeapons@CPed@@QAEXXZ")
extern "C" void asm_f_35635274c0();
#pragma comment(linker, "/alternatename:_asm_f_35635274c0=?Restore@CCamera@@QAEXXZ")
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_5b09630eb7();
#pragma comment(linker, "/alternatename:_asm_f_5b09630eb7=?RefreshRenderer@CGame@@QAEXMM@Z")
extern "C" void asm_f_5db22ab5d9();
#pragma comment(linker, "/alternatename:_asm_f_5db22ab5d9=?SetSpecialAction@CLocalPlayer@@QAEXE@Z")
extern "C" void asm_f_6660da33bd();
#pragma comment(linker, "/alternatename:_asm_f_6660da33bd=?SetRotation@CPed@@QAEXM@Z")
extern "C" void asm_f_7c6b2df70d();
#pragma comment(linker, "/alternatename:_asm_f_7c6b2df70d=?SetSpawnInfo@CPed@@QAEXPBUCVector@@M@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_a3407964bf();
#pragma comment(linker, "/alternatename:_asm_f_a3407964bf=?DoesExist@CCustomModels@@QAEHH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_d5a7d4c808();
#pragma comment(linker, "/alternatename:_asm_f_d5a7d4c808=?SetControllable@CPed@@QAEXH@Z")
extern "C" void asm_f_e2a97298d3();
#pragma comment(linker, "/alternatename:_asm_f_e2a97298d3=?UnFuck@@YAXPAXK@Z")
extern "C" void asm_f_eb3906e77c();
#pragma comment(linker, "/alternatename:_asm_f_eb3906e77c=?SetCursorMode@CGame@@QAEXHH@Z")
extern "C" void asm_f_f22416055b();
#pragma comment(linker, "/alternatename:_asm_f_f22416055b=?GiveWeapon@CPed@@QAEXHH@Z")
extern "C" void asm_f_f282bbba6a();
#pragma comment(linker, "/alternatename:_asm_f_f282bbba6a=?SetDancePoseState@CPed@@QAEXK@Z")
extern "C" void asm_f_f392d7553f();
#pragma comment(linker, "/alternatename:_asm_f_f392d7553f=?SetInitialState@CPed@@QAEXXZ")
extern "C" void asm_f_fb2ad75655();
#pragma comment(linker, "/alternatename:_asm_f_fb2ad75655=?EnableHUD@CGame@@QAEXH@Z")
extern "C" void asm_f_fc6eae4d57();
#pragma comment(linker, "/alternatename:_asm_f_fc6eae4d57=?GameIsPedModel@@YGHH@Z")
extern "C" void asm_f_fd9bee2b44();
#pragma comment(linker, "/alternatename:_asm_f_fd9bee2b44=?HasDanceState@CPed@@QAEHXZ")
extern "C" void asm_f_fe989139dc();
#pragma comment(linker, "/alternatename:_asm_f_fe989139dc=?SetModelIndex@CPed@@QAEXH@Z")
__declspec(naked) BOOL CLocalPlayer::Spawn()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11268b + 11  ; 688b261110
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x81 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x181]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x75 __asm _emit 0x19  ; jne 0x10003b64
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xbe __asm _emit 0x0a __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; cmp dword ptr [esi + 0x30a], 1
    __asm _emit 0x75 __asm _emit 0x1f  ; jne 0x10003b8c
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0x0a __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x30a], ebx
    __asm mov eax, dword ptr [asm_d_f29bfd3b43]  ; a1bcca2a10
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x03  ; je 0x10003b7f
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x13  ; mov byte ptr [eax + 0x13], bl
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_eb3906e77c
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x04  ; mov edi, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_06838c4b74
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_35635274c0
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_fb2ad75655
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_d5a7d4c808
    __asm cmp dword ptr [asm_d_b028be4bc7], ebx  ; 391da0c01310
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x10003bca
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_f392d7553f
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x10003bd0
    __asm mov dword ptr [asm_d_b028be4bc7], ebx  ; 891da0c01310
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x5d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x15d]
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x59 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x159]
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0x59 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esi + 0x159]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_5b09630eb7
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_fd9bee2b44
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10003c02
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_f282bbba6a
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x65 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x165]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x57  ; push edi
    __asm call asm_f_7c6b2df70d
    __asm cmp dword ptr [asm_d_297d7cae8b], ebx  ; 391d28ca2a10
    __asm _emit 0x74 __asm _emit 0x43  ; je 0x10003c5c
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x154]
    __asm _emit 0x3d __asm _emit 0x20 __asm _emit 0x4e __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x4e20
    __asm _emit 0x7e __asm _emit 0x36  ; jle 0x10003c5c
    __asm _emit 0x50  ; push eax
    __asm call asm_f_fc6eae4d57
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10003c38
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x154]
    __asm _emit 0xeb __asm _emit 0x2a  ; jmp 0x10003c62
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x154]
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_a3407964bf
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10003c59
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x154]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xeb __asm _emit 0x0c  ; jmp 0x10003c65
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x10003c65
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x150]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_fe989139dc
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_335d86059e
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_177db5eb11
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_5db22ab5d9
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x71 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x171]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0xff  ; cmp eax, -1
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e6], ebx
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xea __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2ea], ebx
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xee __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2ee], ebx
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xf2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2f2], ebx
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [esi + 0x2d8], 0xffff
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2de], ebx
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e2], ebx
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10003cc7
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x7d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x17d]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_f22416055b
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x6d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x16d]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0xff  ; cmp eax, -1
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10003ce1
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x79 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x179]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_f22416055b
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x69 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x169]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0xff  ; cmp eax, -1
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10003cfb
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x75 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x175]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_f22416055b
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_1abe35a46d
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0xac __asm _emit 0x50 __asm _emit 0x00  ; push 0x50ac20
    __asm call asm_f_e2a97298d3
    __asm _emit 0xc6 __asm _emit 0x05 __asm _emit 0x20 __asm _emit 0xac __asm _emit 0x50 __asm _emit 0x00 __asm _emit 0xc2  ; mov byte ptr [0x50ac20], 0xc2
    __asm _emit 0xc6 __asm _emit 0x05 __asm _emit 0x21 __asm _emit 0xac __asm _emit 0x50 __asm _emit 0x00 __asm _emit 0x08  ; mov byte ptr [0x50ac21], 8
    __asm _emit 0x88 __asm _emit 0x1d __asm _emit 0x22 __asm _emit 0xac __asm _emit 0x50 __asm _emit 0x00  ; mov byte ptr [0x50ac22], bl
    __asm _emit 0xd9 __asm _emit 0x86 __asm _emit 0x61 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esi + 0x161]
    __asm fadd dword ptr [asm_d_5e1798b102]  ; d80584781110
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x5d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x15d]
    __asm _emit 0x8b __asm _emit 0x0f  ; mov ecx, dword ptr [edi]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0xd9 __asm _emit 0x1c __asm _emit 0x24  ; fstp dword ptr [esp]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm call asm_f_577e736fbf
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x65 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x165]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_6660da33bd
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0xf8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xf8], ebx
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xf4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xf4], 1
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0x06 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x306], ebx
    __asm call asm_f_8986ea64a1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_1683ef6782  ; 6880781110
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x05 __asm _emit 0xe8 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; add eax, 0x3e8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x0e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x30e], eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x00003de0
void CLocalPlayer::SetColor(DWORD color)
{
    CPlayerPool* pool = *(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8);
    PlayerColors::Set(*(WORD*)pool, color);
}

// 0x00003e00
DWORD CLocalPlayer::GetColorAsRGBA()
{
    return PlayerColors::Get(*(WORD*)(*(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8)));
}

// 0x00003e20
DWORD CLocalPlayer::GetColorAsARGB()
{
    return (PlayerColors::Get(*(WORD*)(*(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8))) >> 8) | 0xff000000;
}

// 0x00003e40
void CLocalPlayer::ProcessWorldBoundaries()
{
    if (g_pGame->GetCurrentInterior())
        return;
    CNetGameSettings* settings = ((CNetGame*)g_pNetGame)->settings;
    if (m_state.ped->EnforceWorldBoundries(settings->worldBounds[0], settings->worldBounds[1], settings->worldBounds[2], settings->worldBounds[3]))
    {
        m_state.ped->SetArmedWeapon(0, 0);
        g_pGame->DisplayGameText(g_localWorldBoundaryText, 1000, 5);
    }
}

// 0x00003ea0
void CLocalPlayer::ProcessVehicleWorldBoundaries()
{
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    WORD id = vehicles->Find(m_state.ped->GetVehicle());
    if (g_pGame->GetCurrentInterior() || id == 0xffff || id >= 2000 || !vehicles->m_bNotEmpty[id])
        return;
    CVehicle* vehicle = vehicles->m_pObjects[id];
    if (!vehicle)
        return;
    CNetGameSettings* settings = ((CNetGame*)g_pNetGame)->settings;
    if (vehicle->EnforceWorldBoundries(settings->worldBounds[0], settings->worldBounds[1], settings->worldBounds[2], settings->worldBounds[3]))
        g_pGame->DisplayGameText(g_localWorldBoundaryText, 1000, 5);
}

// 0x00003f40
void CLocalPlayer::RequestSpawn()
{
    if (m_state.rawFlag30a)
    {
        SendSpawnRequest();
        m_state.waitingForSpawnReply = 1;
    }
}

// 0x00003f60
void CLocalPlayer::PrepareForClassSelection()
{
    CPed* ped = m_state.ped;
    m_state.spawnPermission = 0;
    if (ped)
    {
        ped->SetInitialState();
        m_state.ped->SetHealth(100.0f);
        m_state.ped->SetControllable(FALSE);
    }
    DWORD(WINAPI * tick)() = GetTickCount;
    m_state.initialSelectionTick = tick();
    m_state.classSelectionTick = tick();
}

// 0x00003fb0
void CLocalPlayer::PrepareForClassSelection_Outcome(BOOL outcome)
{
    if (outcome)
    {
        CPed* ped = m_state.ped;
        if (ped)
        {
            ped->ClearWeapons();
            m_state.ped->SetModelIndex(m_state.spawnInfo.model);
        }
        m_state.spawnPermission = 1;
    }
}

// 0x00004080
void CLocalPlayer::ToggleSpectating(BOOL enabled)
{
    if (m_state.spectating && !m_state.wantsAnotherClass && !enabled)
        Spawn();
    else if (m_state.wantsAnotherClass && !enabled)
    {
        m_state.active = 0;
        m_state.hasSpawnInfo = 0;
    }
    m_state.spectating = enabled;
    m_state.spectateType = 0;
    m_state.spectateProcessed = 0;
    m_state.spectateId = 0xffffffff;
}

// 0x000040f0
void CLocalPlayer::SpectateVehicle(WORD id)
{
    CVehiclePool* pool = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
    if (pool && id < 2000 && pool->m_bNotEmpty[id])
    {
        m_state.spectateType = 2;
        m_state.spectateId = id;
        m_state.spectateProcessed = 0;
    }
}

// 0x00004140
void CLocalPlayer::SpectatePlayer(WORD id)
{
    CPlayerPool* pool = *(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8);
    if (!pool || id >= 1004 || !pool->connected[id])
        return;
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, id);
    BYTE state = *((BYTE*)remote + 0x1a);
    if (state && *((BYTE*)PLAYER_POOL_GET_PLAYER_AT(pool, id) + 0x1a) != 32)
    {
        m_state.spectateType = 1;
        m_state.spectateId = id;
        m_state.spectateProcessed = 0;
    }
}

// 0x000041c0
DWORD CLocalPlayer::NeedsToSendOnfootData(WORD keys, WORD upDown, WORD leftRight)
{
    return keys != m_state.onfoot.keys || upDown != m_state.onfoot.upDown || leftRight != m_state.onfoot.leftRight ? 1 : 0;
}

// 0x000041f0
DWORD CLocalPlayer::NeedsToSendIncarData(WORD keys, WORD upDown, WORD leftRight)
{
    return keys != m_state.incar.keys || upDown != m_state.incar.upDown || leftRight != m_state.incar.leftRight ? 1 : 0;
}

// 0x00004230
BYTE CLocalPlayer::GetAimTargetOffset(WORD* id, CVector* offset)
{
    CVector hit;
    void* entity = m_state.ped->GetCameraAimHit(&hit);
    BYTE kind = 0;
    WORD selected = 0xffff;
    if (!entity)
        return 0;
    CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
    CObjectPool* objects = pools->objects;
    CPlayerPool* players = pools->players;
    CVehiclePool* vehicles = pools->vehicles;
    WORD playerId = players->Find(entity);
    if (playerId != 0xffff)
    {
        kind = 1;
        selected = playerId;
    }
    else
    {
        WORD vehicleId = vehicles->Find(entity);
        if (vehicleId != 0xffff)
        {
            kind = 2;
            selected = vehicleId;
        }
        else
        {
            WORD objectId = objects->GetId(entity);
            if (objectId != 0xffff)
            {
                kind = 3;
                selected = objectId;
            }
        }
    }
    if (selected == 0)
        return 0;
    offset->x = hit.x - (*(CMatrix**)((BYTE*)entity + 0x14))->position.x;
    offset->y = hit.y - (*(CMatrix**)((BYTE*)entity + 0x14))->position.y;
    offset->z = hit.z - (*(CMatrix**)((BYTE*)entity + 0x14))->position.z;
    *id = selected;
    return kind;
}

// 0x00004300
// 0x001178ac
extern __declspec(selectany) const DWORD asm_d_531e0f308e = 0x428c0000;
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_51c1764c2e();
#pragma comment(linker, "/alternatename:_asm_f_51c1764c2e=?GameProcessLineOfSightRaw@@YAEPBUCVector@@0PAXPAPAXKKKKKKKK@Z")
extern "C" void asm_f_91f22a0c04();
#pragma comment(linker, "/alternatename:_asm_f_91f22a0c04=?FindInRay@CActorPool@@QAEGMPBUCVector@@0M@Z")
extern "C" void asm_f_ce59fbd773();
#pragma comment(linker, "/alternatename:_asm_f_ce59fbd773=?FindInRay@CPlayerPool@@QAEGMPBUCVector@@0M@Z")
extern "C" void asm_f_d17de0f9ad();
#pragma comment(linker, "/alternatename:_asm_f_d17de0f9ad=?FindInRay@CObjectPool@@QAEGMPBUCVector@@0@Z")
extern "C" void asm_f_e067c015a0();
#pragma comment(linker, "/alternatename:_asm_f_e067c015a0=?GetInternalAim@AimStuff@@YGPAUCameraAim@@XZ")
extern "C" void asm_f_f1ca868dcf();
#pragma comment(linker, "/alternatename:_asm_f_f1ca868dcf=?FindInRay@CVehiclePool@@QAEGMPBUCVector@@0M@Z")
__declspec(naked) bool CLocalPlayer::GetCameraTarget(WORD* targets)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x50  ; sub esp, 0x50
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm call asm_f_e067c015a0
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 8], 0
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x5c  ; mov edi, dword ptr [esp + 0x5c]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp dword ptr [esp + 0x20]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x10  ; fadd dword ptr [esi + 0x10]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x48  ; fstp dword ptr [esp + 0x48]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; lea eax, [esp + 0x44]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; fadd dword ptr [esp + 0x48]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3c  ; fstp dword ptr [esp + 0x3c]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; fadd dword ptr [esp + 0x4c]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x40  ; fstp dword ptr [esp + 0x40]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x07 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [edi], 0xffff
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x47 __asm _emit 0x02 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [edi + 2], 0xffff
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x47 __asm _emit 0x04 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [edi + 4], 0xffff
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x47 __asm _emit 0x06 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [edi + 6], 0xffff
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; fadd dword ptr [esp + 0x50]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; fstp dword ptr [esp + 0x44]
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3c  ; fstp dword ptr [esp + 0x3c]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x10  ; fadd dword ptr [esi + 0x10]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x40  ; fstp dword ptr [esp + 0x40]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; fstp dword ptr [esp + 0x44]
    __asm call asm_f_51c1764c2e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x30  ; add esp, 0x30
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x100043f9
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x14  ; mov ecx, dword ptr [edx + 0x14]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x42  ; push 0x42200000
    __asm call asm_f_d17de0f9ad
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x03  ; je 0x10004425
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x07  ; mov word ptr [edi], ax
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; fstp dword ptr [esp + 0x24]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x10  ; fadd dword ptr [esi + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; lea eax, [esp + 0x44]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; fstp dword ptr [esp + 0x44]
    __asm call asm_f_51c1764c2e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x30  ; add esp, 0x30
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x100044a0
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x0c  ; mov ecx, dword ptr [edx + 0xc]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x42  ; push 0x42200000
    __asm call asm_f_f1ca868dcf
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x100044d2
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x02  ; mov word ptr [edi + 2], ax
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; fstp dword ptr [esp + 0x24]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x10  ; fadd dword ptr [esi + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; lea eax, [esp + 0x44]
    __asm fmul dword ptr [asm_d_531e0f308e]  ; d80dac781110
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; fstp dword ptr [esp + 0x44]
    __asm call asm_f_51c1764c2e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x30  ; add esp, 0x30
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1000454d
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x08  ; mov ecx, dword ptr [edx + 8]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x40 __asm _emit 0x3f  ; push 0x3f400000
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xa0 __asm _emit 0x41  ; push 0x41a00000
    __asm call asm_f_ce59fbd773
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1000457f
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x04  ; mov word ptr [edi + 4], ax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x04  ; mov ecx, dword ptr [ecx + 4]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x40 __asm _emit 0x3f  ; push 0x3f400000
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xa0 __asm _emit 0x41  ; push 0x41a00000
    __asm call asm_f_91f22a0c04
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x100045b0
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x06  ; mov word ptr [edi + 6], ax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xb0 __asm _emit 0x01  ; mov al, 1
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x000045c0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1126ab();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_ffb36ae41c[];
#pragma comment(linker, "/alternatename:_asm_d_ffb36ae41c=?g_localCameraTargetRpc@@3HB") // @0x101178b0
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_3fc0625015();
#pragma comment(linker, "/alternatename:_asm_f_3fc0625015=?GetCameraTarget@CLocalPlayer@@QAE_NPAG@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::UpdateCameraTarget()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1126ab + 11  ; 68ab261110
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8a __asm _emit 0x88 __asm _emit 0x33 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov cl, byte ptr [eax + 0x233]
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0x37  ; jne 0x10004624
    __asm _emit 0xb8 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xffff
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x108], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x0a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x10a], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x10c], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x0e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x10e], ax
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x57  ; push edi
    __asm mov edi, dword ptr [GetTickCount]  ; 8b3d4c721110
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0x10 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x110]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x64  ; cmp eax, 0x64
    __asm _emit 0x0f __asm _emit 0x86 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jbe 0x100046f4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_3fc0625015
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov dx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x96 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dx, word ptr [esi + 0x108]
    __asm _emit 0x75 __asm _emit 0x2a  ; jne 0x10004680
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a  ; mov ax, word ptr [esp + 0xa]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x86 __asm _emit 0x0a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp ax, word ptr [esi + 0x10a]
    __asm _emit 0x75 __asm _emit 0x1c  ; jne 0x10004680
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov cx, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x8e __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp cx, word ptr [esi + 0x10c]
    __asm _emit 0x75 __asm _emit 0x0e  ; jne 0x10004680
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0e  ; mov dx, word ptr [esp + 0xe]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x96 __asm _emit 0x0e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dx, word ptr [esi + 0x10e]
    __asm _emit 0x74 __asm _emit 0x6c  ; je 0x100046ec
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_012c0dabb8
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_ffb36ae41c  ; 68b0781110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x8e __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x108], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x96 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x10c], edx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x10 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x110], eax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00004710
void CLocalPlayer::DrawCameraTargetLabels()
{
    if (!g_commandCameraTargetLabels)
        return;
    char text[257];
    memset(text, 0, sizeof(text));
    g_deviceLabel->Begin();
    if (m_state.cameraTargets[0] != 0xffff)
    {
        sprintf(text, g_localCameraTargetObjectText, m_state.cameraTargets[0]);
        CObjectPool* pool = ((CNetGame*)g_pNetGame)->GetObjectPool();
        CEntity* entity = pool->Get(m_state.cameraTargets[0]);
        if (entity)
        {
            CMatrix matrix;
            entity->GetMatrix(&matrix);
            if (g_deviceObjectEdit)
                ((CObjectEdit*)g_deviceObjectEdit)->RenderAxes(&matrix, 1.0f);
            CVector position = matrix.position;
            g_deviceLabel->Draw(&position, text, 0xffd47b75, TRUE, FALSE);
        }
    }
    if (m_state.cameraTargets[1] != 0xffff)
    {
        sprintf(text, g_localCameraTargetVehicleText, m_state.cameraTargets[1]);
        CVehiclePool* pool = ((CNetGame*)g_pNetGame)->GetVehiclePool();
        CEntity* entity = VEHICLE_POOL_GET_AT(pool, m_state.cameraTargets[1]);
        if (entity)
        {
            CMatrix matrix;
            entity->GetMatrix(&matrix);
            if (g_deviceObjectEdit)
                ((CObjectEdit*)g_deviceObjectEdit)->RenderAxes(&matrix, 1.0f);
            CVector position = matrix.position;
            g_deviceLabel->Draw(&position, text, 0xffd47b75, TRUE, FALSE);
        }
    }
    if (m_state.cameraTargets[2] != 0xffff)
    {
        sprintf(text, g_localCameraTargetPlayerText, m_state.cameraTargets[2]);
        CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
        CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, m_state.cameraTargets[2]);
        CEntity* entity;
        if (remote)
            entity = remote->GetPed();
        else
            entity = 0;
        if (entity)
        {
            CMatrix matrix;
            entity->GetMatrix(&matrix);
            if (g_deviceObjectEdit)
                ((CObjectEdit*)g_deviceObjectEdit)->RenderAxes(&matrix, 1.0f);
            CVector position = matrix.position;
            g_deviceLabel->Draw(&position, text, 0xffd47b75, TRUE, FALSE);
        }
    }
    if (m_state.cameraTargets[3] != 0xffff)
    {
        sprintf(text, g_localCameraTargetActorText, m_state.cameraTargets[3]);
        CEntity* entity = ((CNetGame*)g_pNetGame)->GetActorPool()->Get(m_state.cameraTargets[3]);
        if (entity)
        {
            CMatrix matrix;
            entity->GetMatrix(&matrix);
            if (g_deviceObjectEdit)
                ((CObjectEdit*)g_deviceObjectEdit)->RenderAxes(&matrix, 1.0f);
            CVector position = matrix.position;
            g_deviceLabel->Draw(&position, text, 0xffd47b75, TRUE, FALSE);
        }
    }
    g_deviceLabel->End();
}

// 0x00004a30
WORD CLocalPlayer::GetAimedPlayer()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return 0xffff;
    void* target = ped->GetAimedPed();
    if (!target)
        return 0xffff;
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (!pool)
        return 0xffff;
    return pool->Find(target);
}

// 0x00004a60
WORD CLocalPlayer::GetAimedActor()
{
    CPed* ped = m_state.ped;
    if (!ped)
        return 0xffff;
    void* target = ped->GetAimedPed();
    if (!target)
        return 0xffff;
    CActorPool* pool = ((CNetGame*)g_pNetGame)->GetActorPool();
    if (!pool)
        return 0xffff;
    return (WORD)pool->Find(target);
}

// 0x00004af0
CLocalPlayer::CLocalPlayer()
{
    DWORD(WINAPI * tick)() = GetTickCount;
    m_state.classSelectionTick = tick();
    m_state.headUpdateTick = tick();
    m_state.headTaskTick = tick();
    m_state.rcMode = 0;
    m_state.surfingMode = 0;
    m_state.surfingTick = tick();
    m_state.rawSurfState2fa = 0;
    m_state.ped = g_pGame->GetPlayerPed();
    m_state.active = 0;
    m_state.wasted = 0;
    m_state.unknown131 = 0;
    m_state.zoneDisplayTick = 0;
    m_state.lastSendTick = tick();
    m_state.lastSpectatorSendTick = tick();
    m_state.lastChangedDataTick = tick();
    m_state.lastAimSendTick = m_state.lastSendTick;
    m_state.lastStatsSendTick = m_state.lastSendTick;
    m_state.spectating = 0;
    m_state.spectateType = 0;
    m_state.spectateId = 0xffffffff;
    m_state.rawFlag30a = 0;
    ResetData();
    for (BYTE slot = 0; slot < 13; slot++)
    {
        m_state.lastWeapons[slot] = 0;
        m_state.lastAmmo[slot] = 0;
    }
    m_state.team = 0xff;
}

// 0x00004bd0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1126cb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_54fb1107a6();
#pragma comment(linker, "/alternatename:_asm_f_54fb1107a6=?GetHealth@CVehicle@@QAEMXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bf16d604f4();
#pragma comment(linker, "/alternatename:_asm_f_bf16d604f4=?GetSpeed@CEntity@@QAEXPAUCVector@@@Z")
extern "C" void asm_f_e71a0b646c();
#pragma comment(linker, "/alternatename:_asm_f_e71a0b646c=?GetTurnSpeed@CEntity@@QAEXPAUCVector@@@Z")
__declspec(naked) void CLocalPlayer::SendUnoccupiedData(WORD id, BYTE seat)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1126cb + 11  ; 68cb261110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x1b8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x58 __asm _emit 0x0c  ; mov ebx, dword ptr [eax + 0xc]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xac __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov bp, word ptr [esp + 0x1d0]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfd __asm _emit 0xd0 __asm _emit 0x07  ; cmp bp, 0x7d0
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x73 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10004d88
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xfd  ; movzx edi, bp
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0xbb __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebx + edi*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x5f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10004d87
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0xbb __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [ebx + edi*4 + 0x1134]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xb4]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x74  ; lea edx, [esp + 0x74]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1d4], 0
    __asm call asm_f_6975d070f0
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_bf16d604f4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_e71a0b646c
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x74  ; mov edx, dword ptr [esp + 0x74]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x7c  ; mov ecx, dword ptr [esp + 0x7c]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x78  ; mov eax, dword ptr [esp + 0x78]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x33  ; mov dword ptr [esp + 0x33], edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x84]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3b  ; mov dword ptr [esp + 0x3b], ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x8c]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x37  ; mov dword ptr [esp + 0x37], eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x88]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3f  ; mov dword ptr [esp + 0x3f], edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0xa4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x47  ; mov dword ptr [esp + 0x47], ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xac]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x43  ; mov dword ptr [esp + 0x43], eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xa8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4b  ; mov dword ptr [esp + 0x4b], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x53  ; mov dword ptr [esp + 0x53], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; mov ecx, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4f  ; mov dword ptr [esp + 0x4f], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x57  ; mov dword ptr [esp + 0x57], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5f  ; mov dword ptr [esp + 0x5f], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5b  ; mov dword ptr [esp + 0x5b], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x63  ; mov dword ptr [esp + 0x63], edx
    __asm _emit 0x8a __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xdc __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dl, byte ptr [esp + 0x1dc]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6b  ; mov dword ptr [esp + 0x6b], ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x30  ; mov word ptr [esp + 0x30], bp
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x67  ; mov dword ptr [esp + 0x67], eax
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x32  ; mov byte ptr [esp + 0x32], dl
    __asm call asm_f_54fb1107a6
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6f  ; fstp dword ptr [esp + 0x6f]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xc0]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xd1  ; mov byte ptr [esp + 0x1c], 0xd1
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x43  ; push 0x43
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xbc]
    __asm call asm_f_012c0dabb8
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0xc0]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x18  ; call dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x00  ; mov ax, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x84 __asm _emit 0x7b __asm _emit 0x34 __asm _emit 0x8e __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [ebx + edi*2 + 0x8e34], ax
    __asm _emit 0xc7 __asm _emit 0x46 __asm _emit 0x7f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x7f], 1
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1d0], 0xffffffff
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xb4]
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1c0]
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1c4
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}

// 0x00004db0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1126eb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_f442a6a623[];
#pragma comment(linker, "/alternatename:_asm_d_f442a6a623=__real@3727c5ac") // @0x10117944
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_3839a7a1f9();
#pragma comment(linker, "/alternatename:_asm_f_3839a7a1f9=?GetKeys@CPed@@QAEGPAG0@Z")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_63b18f5240();
#pragma comment(linker, "/alternatename:_asm_f_63b18f5240=?GameQuaternionFromMatrixComponents@@YAXPBVCMatrix@@PAUGameQuaternion@@@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_68bb0cdd5b();
#pragma comment(linker, "/alternatename:_asm_f_68bb0cdd5b=?GetHealth@CPed@@QAEMXZ")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_7eb8de1e8f();
#pragma comment(linker, "/alternatename:_asm_f_7eb8de1e8f=?GameQuaternionNormalize@@YAXPAUGameQuaternion@@@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_939f56cdfb();
#pragma comment(linker, "/alternatename:_asm_f_939f56cdfb=?GetSpecialAction@CLocalPlayer@@QAEEXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bf16d604f4();
#pragma comment(linker, "/alternatename:_asm_f_bf16d604f4=?GetSpeed@CEntity@@QAEXPAUCVector@@@Z")
extern "C" void asm_f_d6f9577d51();
#pragma comment(linker, "/alternatename:_asm_f_d6f9577d51=?GetAim@CPed@@QAEEXZ")
extern "C" void asm_f_e92b0d0295();
#pragma comment(linker, "/alternatename:_asm_f_e92b0d0295=?GetArmour@CPed@@QAEMXZ")
extern "C" void asm_f_f5c2abcc07();
#pragma comment(linker, "/alternatename:_asm_f_f5c2abcc07=?FloatOffset@@YAMMM@Z")
__declspec(naked) void CLocalPlayer::SendOnfootData()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1126eb + 11  ; 68eb261110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0xb0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x1b0
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xac]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x89 __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1d0], edi
    __asm call asm_f_3839a7a1f9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm call asm_f_d6f9577d51
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x6c  ; lea edx, [esp + 0x6c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8a __asm _emit 0xd8  ; mov bl, al
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60  ; lea eax, [esp + 0x60]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_bf16d604f4
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov cx, word ptr [esp + 0x14]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov al, byte ptr [esp + 0x40]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dx, word ptr [esp + 0x18]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov word ptr [esp + 0x1c], cx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x9c]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1e  ; mov word ptr [esp + 0x1e], dx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0xa0]
    __asm _emit 0x24 __asm _emit 0x3f  ; and al, 0x3f
    __asm _emit 0xc0 __asm _emit 0xe3 __asm _emit 0x06  ; shl bl, 6
    __asm _emit 0x0a __asm _emit 0xc3  ; or al, bl
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x22  ; mov dword ptr [esp + 0x22], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2e  ; lea ecx, [esp + 0x2e]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x26  ; mov dword ptr [esp + 0x26], edx
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov byte ptr [esp + 0x40], al
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xa4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x70  ; lea edx, [esp + 0x70]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x28  ; mov word ptr [esp + 0x28], si
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x32  ; mov dword ptr [esp + 0x32], eax
    __asm call asm_f_63b18f5240
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x36  ; lea eax, [esp + 0x36]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_7eb8de1e8f
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x4c  ; mov ecx, dword ptr [ebp + 0x4c]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3a  ; mov edx, dword ptr [esp + 0x3a]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x76  ; jp 0x10004f14
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x50  ; mov eax, dword ptr [ebp + 0x50]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x32  ; mov ecx, dword ptr [esp + 0x32]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x58  ; jp 0x10004f14
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x54  ; mov edx, dword ptr [ebp + 0x54]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x36  ; mov eax, dword ptr [esp + 0x36]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x3a  ; jp 0x10004f14
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x58  ; mov ecx, dword ptr [ebp + 0x58]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3a  ; mov edx, dword ptr [esp + 0x3a]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x1c  ; jp 0x10004f14
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x4c  ; mov eax, dword ptr [ebp + 0x4c]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x50  ; mov ecx, dword ptr [ebp + 0x50]
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x54  ; mov edx, dword ptr [ebp + 0x54]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2e  ; mov dword ptr [esp + 0x2e], eax
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x58  ; mov eax, dword ptr [ebp + 0x58]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x32  ; mov dword ptr [esp + 0x32], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x36  ; mov dword ptr [esp + 0x36], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3a  ; mov dword ptr [esp + 0x3a], eax
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm call asm_f_68bb0cdd5b
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3e  ; mov byte ptr [esp + 0x3e], al
    __asm call asm_f_e92b0d0295
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3f  ; mov byte ptr [esp + 0x3f], al
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov cl, byte ptr [esp + 0x40]
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x24 __asm _emit 0x3f  ; and al, 0x3f
    __asm _emit 0x32 __asm _emit 0xc8  ; xor cl, al
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov byte ptr [esp + 0x40], cl
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_939f56cdfb
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; mov ecx, dword ptr [esp + 0x60]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x64  ; mov edx, dword ptr [esp + 0x64]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x41  ; mov byte ptr [esp + 0x41], al
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; mov eax, dword ptr [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4a  ; mov dword ptr [esp + 0x4a], eax
    __asm _emit 0x39 __asm _emit 0xbd __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + 0x2e6], edi
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x42  ; mov dword ptr [esp + 0x42], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x46  ; mov dword ptr [esp + 0x46], edx
    __asm _emit 0x74 __asm _emit 0x2c  ; je 0x10004fa3
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xea __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0x2ea]
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0xee __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0x2ee]
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xf2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0x2f2]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4e  ; mov dword ptr [esp + 0x4e], ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov cx, word ptr [ebp + 0x2d8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x52  ; mov dword ptr [esp + 0x52], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x56  ; mov dword ptr [esp + 0x56], eax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5a  ; mov word ptr [esp + 0x5a], cx
    __asm _emit 0xeb __asm _emit 0x1d  ; jmp 0x10004fc0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4e __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x4e], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x52 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x52], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x56 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x56], 0
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x5a  ; mov word ptr [esp + 0x5a], di
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0x100]
    __asm mov ebx, dword ptr [GetTickCount]  ; 8b1d4c721110
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x5c  ; mov dword ptr [esp + 0x5c], edx
    __asm _emit 0xc7 __asm _emit 0x85 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x104], 1
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x2b __asm _emit 0x85 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebp + 0x128]
    __asm _emit 0x3d __asm _emit 0xf4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1f4
    __asm _emit 0x77 __asm _emit 0x12  ; ja 0x10004ffb
    __asm _emit 0xb9 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x11
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; lea edi, [esp + 0x1c]
    __asm _emit 0x8d __asm _emit 0x75 __asm _emit 0x3a  ; lea esi, [ebp + 0x3a]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xf3 __asm _emit 0xa7  ; repe cmpsd dword ptr [esi], dword ptr es:[edi]
    __asm _emit 0x74 __asm _emit 0x5e  ; je 0x10005059
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xb8]
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x128], eax
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xcf  ; mov byte ptr [esp + 0x1c], 0xcf
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x44  ; push 0x44
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xb4]
    __asm call asm_f_012c0dabb8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0xb8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0x7d __asm _emit 0x3a  ; lea edi, [ebp + 0x3a]
    __asm _emit 0xb9 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x11
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; lea esi, [esp + 0x1c]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xac]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1c8], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1c0]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xbc __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1bc
    __asm _emit 0xc3  ; ret 
}

// 0x00005090
extern "C" char asm_d_4f5a3c9708[];
#pragma comment(linker, "/alternatename:_asm_d_4f5a3c9708=?g_localAimZoomScale@@3MB") // @0x10117948
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11270b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fe84b54190[];
#pragma comment(linker, "/alternatename:_asm_d_fe84b54190=__real@437f0000") // @0x1011794c
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_4263951a36();
#pragma comment(linker, "/alternatename:_asm_f_4263951a36=?GetPlayerCameraMode@AimStuff@@YGEE@Z")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_65668e6be6();
#pragma comment(linker, "/alternatename:_asm_f_65668e6be6=?GetCameraExtZoom@AimStuff@@YGMXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_6bbf15e1c9();
#pragma comment(linker, "/alternatename:_asm_f_6bbf15e1c9=?GetCameraAim@CPed@@QAEPAUCameraAim@@XZ")
extern "C" void asm_f_6d2a2b9b3e();
#pragma comment(linker, "/alternatename:_asm_f_6d2a2b9b3e=?GetCurrentWeaponSlot@CPed@@QAEPAXXZ")
extern "C" void asm_f_749f2610b5();
#pragma comment(linker, "/alternatename:_asm_f_749f2610b5=?GetCameraMode@AimStuff@@YGEXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b31586b6dc();
#pragma comment(linker, "/alternatename:_asm_f_b31586b6dc=?GetAimZ@CPed@@QAEMXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cbb9e448b9();
#pragma comment(linker, "/alternatename:_asm_f_cbb9e448b9=?GetAspectRatio@AimStuff@@YGMXZ")
__declspec(naked) void CLocalPlayer::SendAimData()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11270b + 11  ; 680b271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x13c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8b __asm _emit 0x0b  ; mov ecx, dword ptr [ebx]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x154], 0
    __asm call asm_f_6bbf15e1c9
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x8b __asm _emit 0x03  ; mov eax, dword ptr [ebx]
    __asm _emit 0x8a __asm _emit 0x80 __asm _emit 0xb0 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [eax + 0x2b0]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100050e1
    __asm call asm_f_749f2610b5
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100050e7
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4263951a36
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov byte ptr [esp + 0x14], al
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x15  ; mov dword ptr [esp + 0x15], eax
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x19  ; mov dword ptr [esp + 0x19], ecx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x08  ; mov edx, dword ptr [esi + 8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1d  ; mov dword ptr [esp + 0x1d], edx
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x0c  ; mov eax, dword ptr [esi + 0xc]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x21  ; mov dword ptr [esp + 0x21], eax
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x10  ; mov ecx, dword ptr [esi + 0x10]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x25  ; mov dword ptr [esp + 0x25], ecx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x14  ; mov edx, dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0x0b  ; mov ecx, dword ptr [ebx]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x29  ; mov dword ptr [esp + 0x29], edx
    __asm call asm_f_b31586b6dc
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x2d  ; fstp dword ptr [esp + 0x2d]
    __asm call asm_f_65668e6be6
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x34  ; fstp dword ptr [esp + 0x34]
    __asm call asm_f_cbb9e448b9
    __asm fmul dword ptr [asm_d_fe84b54190]  ; d80d4c791110
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; fld dword ptr [esp + 0x34]
    __asm fmul dword ptr [asm_d_4f5a3c9708]  ; d80d48791110
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x32  ; mov byte ptr [esp + 0x32], al
    __asm call asm_f_51dca890c5
    __asm _emit 0x8a __asm _emit 0xc8  ; mov cl, al
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x31  ; mov al, byte ptr [esp + 0x31]
    __asm _emit 0x32 __asm _emit 0xc8  ; xor cl, al
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x8b __asm _emit 0x0b  ; mov ecx, dword ptr [ebx]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x31  ; mov byte ptr [esp + 0x31], al
    __asm call asm_f_6d2a2b9b3e
    __asm _emit 0x83 __asm _emit 0x78 __asm _emit 0x04 __asm _emit 0x02  ; cmp dword ptr [eax + 4], 2
    __asm _emit 0x75 __asm _emit 0x08  ; jne 0x10005171
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x31  ; mov al, byte ptr [esp + 0x31]
    __asm _emit 0x0c __asm _emit 0xc0  ; or al, 0xc0
    __asm _emit 0xeb __asm _emit 0x19  ; jmp 0x1000518a
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x76 __asm _emit 0x05  ; jbe 0x1000517e
    __asm _emit 0xb8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 2
    __asm _emit 0x8a __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x31  ; mov dl, byte ptr [esp + 0x31]
    __asm _emit 0xc0 __asm _emit 0xe0 __asm _emit 0x06  ; shl al, 6
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0x0a __asm _emit 0xc2  ; or al, dl
    __asm mov ebp, dword ptr [GetTickCount]  ; 8b2d4c721110
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x31  ; mov byte ptr [esp + 0x31], al
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x2b __asm _emit 0x83 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebx + 0x128]
    __asm _emit 0x3d __asm _emit 0xf4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1f4
    __asm _emit 0x77 __asm _emit 0x15  ; ja 0x100051b8
    __asm _emit 0xb9 __asm _emit 0x1f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x1f
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; lea edi, [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0xb3 __asm _emit 0xd5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [ebx + 0xd5]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xf3 __asm _emit 0xa6  ; repe cmpsb byte ptr [esi], byte ptr es:[edi]
    __asm _emit 0x74 __asm _emit 0x5b  ; je 0x10005213
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0x89 __asm _emit 0x83 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebx + 0x128], eax
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xcb  ; mov byte ptr [esp + 0x1c], 0xcb
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x1f  ; push 0x1f
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm call asm_f_012c0dabb8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; lea eax, [esp + 0x44]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0xbb __asm _emit 0xd5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [ebx + 0xd5]
    __asm _emit 0xb9 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 7
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; lea esi, [esp + 0x14]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x66 __asm _emit 0xa5  ; movsw word ptr es:[edi], word ptr [esi]
    __asm _emit 0xa4  ; movsb byte ptr es:[edi], byte ptr [esi]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x154], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x14c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x148
    __asm _emit 0xc3  ; ret 
}

// 0x00005240
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11272b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_63b18f5240();
#pragma comment(linker, "/alternatename:_asm_f_63b18f5240=?GameQuaternionFromMatrixComponents@@YAXPBVCMatrix@@PAUGameQuaternion@@@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_7eb8de1e8f();
#pragma comment(linker, "/alternatename:_asm_f_7eb8de1e8f=?GameQuaternionNormalize@@YAXPAUGameQuaternion@@@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bf16d604f4();
#pragma comment(linker, "/alternatename:_asm_f_bf16d604f4=?GetSpeed@CEntity@@QAEXPAUCVector@@@Z")
extern "C" void asm_f_e71a0b646c();
#pragma comment(linker, "/alternatename:_asm_f_e71a0b646c=?GetTurnSpeed@CEntity@@QAEXPAUCVector@@@Z")
__declspec(naked) void CLocalPlayer::SendTrailerData(WORD id)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11272b + 11  ; 682b271110
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0xa0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x1a0
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov di, word ptr [esp + 0x1b8]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xd0 __asm _emit 0x07  ; cmp di, 0x7d0
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x0c  ; mov ecx, dword ptr [ecx + 0xc]
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x65 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x100053e5
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc7  ; movzx eax, di
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x81 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x53 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100053e5
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x81 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [ecx + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x42 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100053e4
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x5c  ; lea edx, [esp + 0x5c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6975d070f0
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; lea ecx, [esp + 0x60]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_63b18f5240
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_7eb8de1e8f
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov eax, dword ptr [esp + 0x20]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x42  ; mov dword ptr [esp + 0x42], ecx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x98]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3e  ; mov dword ptr [esp + 0x3e], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x32  ; mov dword ptr [esp + 0x32], ecx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x42  ; lea ecx, [esp + 0x42]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3a  ; mov dword ptr [esp + 0x3a], edx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x90]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3e  ; mov dword ptr [esp + 0x3e], eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x94]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x28  ; mov word ptr [esp + 0x28], di
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2e  ; mov dword ptr [esp + 0x2e], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x32  ; mov dword ptr [esp + 0x32], eax
    __asm call asm_f_bf16d604f4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4e  ; lea edx, [esp + 0x4e]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_e71a0b646c
    __asm mov ebp, dword ptr [GetTickCount]  ; 8b2d4c721110
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x2b __asm _emit 0x83 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebx + 0x128]
    __asm _emit 0x3d __asm _emit 0xf4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1f4
    __asm _emit 0x77 __asm _emit 0x17  ; ja 0x10005355
    __asm _emit 0xb9 __asm _emit 0x1b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x1b
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; lea edi, [esp + 0x24]
    __asm _emit 0x8d __asm _emit 0x73 __asm _emit 0x04  ; lea esi, [ebx + 4]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0xf3 __asm _emit 0xa7  ; repe cmpsw word ptr [esi], word ptr es:[edi]
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x8e __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100053e3
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x9c]
    __asm _emit 0x89 __asm _emit 0x83 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebx + 0x128], eax
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xa8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c4], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xd2  ; mov byte ptr [esp + 0x1c], 0xd2
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x36  ; push 0x36
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xa4]
    __asm call asm_f_012c0dabb8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0xa8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0x7b __asm _emit 0x04  ; lea edi, [ebx + 4]
    __asm _emit 0xb9 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xd
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x24  ; lea esi, [esp + 0x24]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x9c]
    __asm _emit 0x66 __asm _emit 0xa5  ; movsw word ptr es:[edi], word ptr [esi]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1b8], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1a8]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xac __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1ac
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00005400
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11274b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_0c7a3c0f04();
#pragma comment(linker, "/alternatename:_asm_f_0c7a3c0f04=?GetVehicle@CPed@@QAEPAXXZ")
extern "C" void asm_f_3839a7a1f9();
#pragma comment(linker, "/alternatename:_asm_f_3839a7a1f9=?GetKeys@CPed@@QAEGPAG0@Z")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_68bb0cdd5b();
#pragma comment(linker, "/alternatename:_asm_f_68bb0cdd5b=?GetHealth@CPed@@QAEMXZ")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_9f79329910();
#pragma comment(linker, "/alternatename:_asm_f_9f79329910=?GetVehicleSeatIndex@CPed@@QAEHXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c379c67611();
#pragma comment(linker, "/alternatename:_asm_f_c379c67611=?SendAimData@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_d6f9577d51();
#pragma comment(linker, "/alternatename:_asm_f_d6f9577d51=?GetAim@CPed@@QAEEXZ")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
extern "C" void asm_f_e92b0d0295();
#pragma comment(linker, "/alternatename:_asm_f_e92b0d0295=?GetArmour@CPed@@QAEMXZ")
extern "C" void asm_f_fd9bee2b44();
#pragma comment(linker, "/alternatename:_asm_f_fd9bee2b44=?HasDanceState@CPed@@QAEHXZ")
__declspec(naked) void CLocalPlayer::SendPassengerData()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11274b + 11  ; 684b271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x178
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm call asm_f_8986ea64a1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x0c  ; mov esi, dword ptr [ecx + 0xc]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; lea edx, [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x98 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x198], 0
    __asm call asm_f_3839a7a1f9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_d6f9577d51
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8a __asm _emit 0xd8  ; mov bl, al
    __asm call asm_f_0c7a3c0f04
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov word ptr [esp + 0x14], ax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x96 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10005630
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x17  ; mov cl, byte ptr [esp + 0x17]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov dx, word ptr [esp + 0x30]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov ax, word ptr [esp + 0x2c]
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0xc0 __asm _emit 0xe3 __asm _emit 0x06  ; shl bl, 6
    __asm _emit 0x0a __asm _emit 0xcb  ; or cl, bl
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x17  ; mov byte ptr [esp + 0x17], cl
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1a  ; mov word ptr [esp + 0x1a], dx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov word ptr [esp + 0x1c], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1e  ; mov word ptr [esp + 0x1e], di
    __asm call asm_f_68bb0cdd5b
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov byte ptr [esp + 0x18], al
    __asm call asm_f_e92b0d0295
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x19  ; mov byte ptr [esp + 0x19], al
    __asm call asm_f_9f79329910
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x16  ; mov cl, byte ptr [esp + 0x16]
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x24 __asm _emit 0x3f  ; and al, 0x3f
    __asm _emit 0x32 __asm _emit 0xc8  ; xor cl, al
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x16  ; mov byte ptr [esp + 0x16], cl
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm call asm_f_fd9bee2b44
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x16  ; mov al, byte ptr [esp + 0x16]
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1000550f
    __asm _emit 0x0c __asm _emit 0x80  ; or al, 0x80
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10005511
    __asm _emit 0x24 __asm _emit 0x7f  ; and al, 0x7f
    __asm _emit 0x8a __asm _emit 0x95 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dl, byte ptr [ebp + 0x1cf]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0xc0 __asm _emit 0xe2 __asm _emit 0x06  ; shl dl, 6
    __asm _emit 0x32 __asm _emit 0xd0  ; xor dl, al
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x40  ; and dl, 0x40
    __asm _emit 0x32 __asm _emit 0xc2  ; xor al, dl
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x16  ; mov byte ptr [esp + 0x16], al
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x17  ; mov cl, byte ptr [esp + 0x17]
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x24 __asm _emit 0x3f  ; and al, 0x3f
    __asm _emit 0x32 __asm _emit 0xc8  ; xor cl, al
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x17  ; mov byte ptr [esp + 0x17], cl
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; mov ecx, dword ptr [esp + 0x64]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x68  ; mov edx, dword ptr [esp + 0x68]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6c  ; mov eax, dword ptr [esp + 0x6c]
    __asm mov ebx, dword ptr [GetTickCount]  ; 8b1d4c721110
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], eax
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x2b __asm _emit 0x85 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebp + 0x128]
    __asm _emit 0x3d __asm _emit 0xf4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1f4
    __asm _emit 0x77 __asm _emit 0x12  ; ja 0x10005587
    __asm _emit 0xb9 __asm _emit 0x06 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 6
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; lea edi, [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x75 __asm _emit 0x7e  ; lea esi, [ebp + 0x7e]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0xf3 __asm _emit 0xa7  ; repe cmpsd dword ptr [esi], dword ptr es:[edi]
    __asm _emit 0x74 __asm _emit 0x7a  ; je 0x10005601
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x128], eax
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xd3  ; mov byte ptr [esp + 0x1c], 0xd3
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x18  ; push 0x18
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x7c  ; lea ecx, [esp + 0x7c]
    __asm call asm_f_012c0dabb8
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x80]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x18  ; call dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0x7e  ; lea eax, [ebp + 0x7e]
    __asm _emit 0x89 __asm _emit 0x08  ; mov dword ptr [eax], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x04  ; mov dword ptr [eax + 4], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x08  ; mov dword ptr [eax + 8], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x10  ; mov dword ptr [eax + 0x10], ecx
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x14  ; mov dword ptr [eax + 0x14], edx
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0x1cf]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xbe __asm _emit 0xe8 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, 0x3e8
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10005615
    __asm _emit 0xbe __asm _emit 0x64 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, 0x64
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x2b __asm _emit 0x85 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebp + 0x13b]
    __asm _emit 0x3b __asm _emit 0xc6  ; cmp eax, esi
    __asm _emit 0x76 __asm _emit 0x0f  ; jbe 0x10005630
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x13b], eax
    __asm call asm_f_c379c67611
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x190], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x188]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x184
    __asm _emit 0xc3  ; ret 
}

// 0x00005660
extern "C" void asm_g_11276b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_ec74bad5cb[];
#pragma comment(linker, "/alternatename:_asm_d_ec74bad5cb=?g_localWastedRpc@@3HB") // @0x10117950
extern "C" void asm_f_2c38b4d6d4();
#pragma comment(linker, "/alternatename:_asm_f_2c38b4d6d4=?GetDeathInfo@CPed@@QAEEPAG@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::WastedNotification()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11276b + 11  ; 686b271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x120
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_2c38b4d6d4
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], al
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edx
    __asm call asm_f_6712370bef
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_ec74bad5cb  ; 6850791110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00005720
extern "C" void asm_g_11278b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_3103b0dce1[];
#pragma comment(linker, "/alternatename:_asm_d_3103b0dce1=??_C@_01IFKFHFEL@?$IA?$AA@") // @0x10117954
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::RequestClass(int selection)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11278b + 11  ; 688b271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_3103b0dce1  ; 6854791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x000057c0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_c517b42187[];
#pragma comment(linker, "/alternatename:_asm_d_c517b42187=??_C@_01MHEDDDHA@v?$AA@") // @0x10117958
extern "C" void asm_g_1127ab();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::SendInteriorChange(BYTE interior)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1127ab + 11  ; 68ab271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8a __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov bl, byte ptr [esp + 0x12c]
    __asm _emit 0x88 __asm _emit 0x99 __asm _emit 0xd3 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x1d3], bl
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm call asm_f_6712370bef
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_c517b42187  ; 6858791110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00005860
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1127cb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_c35315f00c[];
#pragma comment(linker, "/alternatename:_asm_d_c35315f00c=?g_localChatRpc@@3HB") // @0x1011795c
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::Chat(char* text)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1127cb + 11  ; 68cb271110
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x130]
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0xa4 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x10005890
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov byte ptr [esp + 0x14], bl
    __asm call asm_f_6712370bef
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xcb  ; movzx ecx, bl
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_012c0dabb8
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_c35315f00c  ; 685c791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00005920
extern "C" char asm_d_008bcc85db[];
#pragma comment(linker, "/alternatename:_asm_d_008bcc85db=?g_localTrainCameraTick@@3KA") // @0x1013c0a4
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_7ebefb2416[];
#pragma comment(linker, "/alternatename:_asm_d_7ebefb2416=?g_localTrainCameraCommand@@3UOpcodeInfo@Scripting@@B") // @0x10117840
extern "C" void asm_g_1127eb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_9cd1bea25f[];
#pragma comment(linker, "/alternatename:_asm_d_9cd1bea25f=?g_localEnterVehicleRpc@@3HB") // @0x10117960
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cf8fbe575e();
#pragma comment(linker, "/alternatename:_asm_f_cf8fbe575e=?IsTrainPart@CVehicle@@QAEHXZ")
__declspec(naked) void CLocalPlayer::EnterVehicle(WORD vehicle, BOOL passenger)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1127eb + 11  ; 68eb271110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x138]
    __asm _emit 0x32 __asm _emit 0xdb  ; xor bl, bl
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0x74 __asm _emit 0x02  ; je 0x10005960
    __asm _emit 0xb3 __asm _emit 0x01  ; mov bl, 1
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x134]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], esi
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov byte ptr [esp + 0x14], bl
    __asm call asm_f_6712370bef
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_9cd1bea25f  ; 6860791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xd0 __asm _emit 0x07  ; cmp si, 0x7d0
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x0c  ; mov eax, dword ptr [ecx + 0xc]
    __asm _emit 0x73 __asm _emit 0x44  ; jae 0x10005a0c
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xce  ; movzx ecx, si
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x36  ; je 0x10005a0c
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x10005a0c
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_cf8fbe575e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x20  ; je 0x10005a0c
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x44  ; mov esi, dword ptr [esi + 0x44]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x56  ; push esi
    __asm push offset asm_d_7ebefb2416  ; 6840781110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm mov dword ptr [asm_d_008bcc85db], eax  ; a3a4c01310
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}

// 0x00005a40
extern "C" char asm_d_33f93c60e8[];
#pragma comment(linker, "/alternatename:_asm_d_33f93c60e8=?g_localExitVehicleRpc@@3HB") // @0x10117964
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11280b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_35635274c0();
#pragma comment(linker, "/alternatename:_asm_f_35635274c0=?Restore@CCamera@@QAEXXZ")
extern "C" void asm_f_5ac7add5fe();
#pragma comment(linker, "/alternatename:_asm_f_5ac7add5fe=?IsPassenger@CPed@@QAEHXZ")
extern "C" void asm_f_5db59c0fa2();
#pragma comment(linker, "/alternatename:_asm_f_5db59c0fa2=?IsRC@CVehicle@@QAEHXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cf8fbe575e();
#pragma comment(linker, "/alternatename:_asm_f_cf8fbe575e=?IsTrainPart@CVehicle@@QAEHXZ")
__declspec(naked) void CLocalPlayer::ExitVehicle(WORD vehicle)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11280b + 11  ; 680b281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_8986ea64a1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x130]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xd0 __asm _emit 0x07  ; cmp si, 0x7d0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x0c  ; mov ecx, dword ptr [ecx + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x87 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10005b1a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc6  ; movzx eax, si
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x81 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x79  ; je 0x10005b1a
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x81 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [ecx + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x6c  ; je 0x10005b19
    __asm _emit 0x8b __asm _emit 0x0b  ; mov ecx, dword ptr [ebx]
    __asm call asm_f_5ac7add5fe
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10005abf
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0xb3 __asm _emit 0xfe __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [ebx + 0xfe], si
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_cf8fbe575e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10005ad8
    __asm mov edx, dword ptr [asm_d_fd4553962f]  ; 8b153cca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm call asm_f_35635274c0
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_5db59c0fa2
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x36  ; jne 0x10005b19
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], esi
    __asm call asm_f_6712370bef
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_33f93c60e8  ; 6864791110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00005b50
extern "C" void asm_g_11282b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_6e806923af();
#pragma comment(linker, "/alternatename:_asm_f_6e806923af=?GetPlayerMoney@CGame@@QAEHXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_f5ea2e5e22();
#pragma comment(linker, "/alternatename:_asm_f_f5ea2e5e22=?GetDrunkLevel@CPed@@QAEKXZ")
__declspec(naked) void CLocalPlayer::SendStats()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11282b + 11  ; 682b281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_8986ea64a1
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_6e806923af
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_f5ea2e5e22
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0xcd  ; mov byte ptr [esp + 0x14], 0xcd
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edi
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], esi
    __asm call asm_f_6712370bef
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x06  ; push 6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00005c20
extern "C" void asm_g_11284b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_d723157ddc[];
#pragma comment(linker, "/alternatename:_asm_d_d723157ddc=?g_rpcDamageVehicle@@3HB") // @0x10117968
extern "C" void asm_f_5d4bd14364();
#pragma comment(linker, "/alternatename:_asm_f_5d4bd14364=?GetLightsDamage@CVehicle@@QAEEXZ")
extern "C" void asm_f_63ce38f556();
#pragma comment(linker, "/alternatename:_asm_f_63ce38f556=?GetTires@CVehicle@@QAEEXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_a08101a66c();
#pragma comment(linker, "/alternatename:_asm_f_a08101a66c=?GetDoorsDamage@CVehicle@@QAEKXZ")
extern "C" void asm_f_a264322c6b();
#pragma comment(linker, "/alternatename:_asm_f_a264322c6b=?GetPanelsDamage@CVehicle@@QAEKXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::ProcessVehicleDamage(WORD id)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11284b + 11  ; 684b281110
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov bx, word ptr [esp + 0x130]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfb __asm _emit 0xd0 __asm _emit 0x07  ; cmp bx, 0x7d0
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x0c  ; mov ecx, dword ptr [ecx + 0xc]
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xb4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10005e14
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc3  ; movzx eax, bx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x81 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa2 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10005e14
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x81 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [ecx + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x91 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10005e13
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x9e __asm _emit 0x1c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp bx, word ptr [esi + 0x31c]
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x74 __asm _emit 0x3e  ; je 0x10005ccb
    __asm call asm_f_a264322c6b
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x1e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x31e], eax
    __asm call asm_f_a08101a66c
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x22 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x322], eax
    __asm call asm_f_5d4bd14364
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x88 __asm _emit 0x86 __asm _emit 0x26 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x326], al
    __asm call asm_f_63ce38f556
    __asm _emit 0x88 __asm _emit 0x86 __asm _emit 0x27 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x327], al
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0x1c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x31c], bx
    __asm _emit 0xe9 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10005e13
    __asm call asm_f_a264322c6b
    __asm _emit 0x39 __asm _emit 0x86 __asm _emit 0x1e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + 0x31e], eax
    __asm _emit 0x75 __asm _emit 0x31  ; jne 0x10005d09
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_a08101a66c
    __asm _emit 0x39 __asm _emit 0x86 __asm _emit 0x22 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + 0x322], eax
    __asm _emit 0x75 __asm _emit 0x22  ; jne 0x10005d09
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_5d4bd14364
    __asm _emit 0x38 __asm _emit 0x86 __asm _emit 0x26 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp byte ptr [esi + 0x326], al
    __asm _emit 0x75 __asm _emit 0x13  ; jne 0x10005d09
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_63ce38f556
    __asm _emit 0x38 __asm _emit 0x86 __asm _emit 0x27 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp byte ptr [esi + 0x327], al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x0a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10005e13
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_a264322c6b
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x1e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x31e], eax
    __asm call asm_f_a08101a66c
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x22 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x322], eax
    __asm call asm_f_5d4bd14364
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x88 __asm _emit 0x86 __asm _emit 0x26 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x326], al
    __asm call asm_f_63ce38f556
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x88 __asm _emit 0x86 __asm _emit 0x27 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x327], al
    __asm call asm_f_8986ea64a1
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x1c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dx, word ptr [esi + 0x31c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x13c], 0
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x1e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x31e]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x22 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x322]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x8a __asm _emit 0x96 __asm _emit 0x26 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dl, byte ptr [esi + 0x326]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov byte ptr [esp + 0x18], dl
    __asm call asm_f_6712370bef
    __asm _emit 0x8a __asm _emit 0x8e __asm _emit 0x27 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov cl, byte ptr [esi + 0x327]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov byte ptr [esp + 0x14], cl
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_6712370bef
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_d723157ddc  ; 6868791110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00005e30
void CLocalPlayer::NextClass()
{
    if (!m_state.rawFlag30a)
        return;
    m_state.spawnPermission = 0;
    CMatrix matrix;
    m_state.ped->GetMatrix(&matrix);
    CNetGameSettings* settings = ((CNetGame*)g_pNetGame)->settings;
    if (m_state.selectedClass == settings->spawnsAvailable - 1)
        m_state.selectedClass = 0;
    else
        m_state.selectedClass++;
    g_pGame->GetAudio()->Play(1052, matrix.position.x, matrix.position.y, matrix.position.z);
    RequestClass(m_state.selectedClass);
}

// 0x00005ec0
void CLocalPlayer::PrevClass()
{
    if (!m_state.rawFlag30a)
        return;
    m_state.spawnPermission = 0;
    CMatrix matrix;
    m_state.ped->GetMatrix(&matrix);
    if (m_state.selectedClass == 0)
        m_state.selectedClass = ((CNetGame*)g_pNetGame)->settings->spawnsAvailable - 1;
    else
        m_state.selectedClass--;
    g_pGame->GetAudio()->Play(1053, matrix.position.x, matrix.position.y, matrix.position.z);
    RequestClass(m_state.selectedClass);
}

// 0x00005f40
void CLocalPlayer::ProcessClassSelection()
{
    if (!g_pGame->IsMenuVisible())
    {
        g_pGame->EnableHUD(FALSE);
        g_pGame->SetCursorMode(2, FALSE);
    }
    if (g_renderDialog && g_renderDialog->active)
        return;
    if (!m_state.rawFlag30a)
    {
        g_renderSecondDialog->SetVisible(true);
        RECT rectangle;
        GetClientRect(g_inputGameWindow, &rectangle);
        g_renderSecondDialog->SetLocation(rectangle.right / 2 - g_renderSecondDialog->GetWidth() / 2, rectangle.bottom - g_renderSecondDialog->GetHeight() - 50);
        m_state.rawFlag30a = 1;
        RequestClass(m_state.selectedClass);
        return;
    }
    if (GetTickCount() - m_state.initialSelectionTick < 2000)
        return;
    if (!m_state.waitingForSpawnReply)
    {
        if (!m_state.spawnPermission)
            return;
        if ((GetAsyncKeyState(VK_SHIFT) & 0x8000) && !g_pInput->GetEnabledState())
        {
            RequestSpawn();
            return;
        }
    }
    if (!GetSpawnPermission())
        return;
    DWORD elapsed = GetTickCount() - m_state.classSelectionTick;
    if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && elapsed > 250)
    {
        m_state.classSelectionTick = GetTickCount();
        PrevClass();
        return;
    }
    if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && elapsed > 250)
    {
        m_state.classSelectionTick = GetTickCount();
        NextClass();
    }
}

// 0x000060d0
extern "C" void asm_g_11286b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_0c710d35c0();
#pragma comment(linker, "/alternatename:_asm_f_0c710d35c0=?Find@CActorPool@@QAEGPAX@Z")
extern "C" void asm_f_5e0dde619f();
#pragma comment(linker, "/alternatename:_asm_f_5e0dde619f=?GetAimedPed@CPed@@QAEPAXXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_a435b206b2();
#pragma comment(linker, "/alternatename:_asm_f_a435b206b2=?Find@CPlayerPool@@QAEGPAX@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::UpdateWeapons()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11286b + 11  ; 686b281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x57  ; push edi
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x8a __asm _emit 0xd8  ; mov bl, al
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13 __asm _emit 0x00  ; mov byte ptr [esp + 0x13], 0
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1000610b
    __asm _emit 0xbf __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xffff
    __asm _emit 0xeb __asm _emit 0x32  ; jmp 0x1000613d
    __asm call asm_f_5e0dde619f
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1000611b
    __asm _emit 0xbf __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xffff
    __asm _emit 0xeb __asm _emit 0x22  ; jmp 0x1000613d
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x08  ; mov ecx, dword ptr [edx + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10006135
    __asm _emit 0xbf __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xffff
    __asm _emit 0xeb __asm _emit 0x08  ; jmp 0x1000613d
    __asm _emit 0x50  ; push eax
    __asm call asm_f_a435b206b2
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1000614a
    __asm _emit 0xb8 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xffff
    __asm _emit 0xeb __asm _emit 0x30  ; jmp 0x1000617a
    __asm call asm_f_5e0dde619f
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1000615a
    __asm _emit 0xb8 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xffff
    __asm _emit 0xeb __asm _emit 0x20  ; jmp 0x1000617a
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10006174
    __asm _emit 0xb8 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xffff
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x1000617a
    __asm _emit 0x50  ; push eax
    __asm call asm_f_0c710d35c0
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xbe __asm _emit 0x89 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp di, word ptr [esi + 0x189]
    __asm _emit 0x75 __asm _emit 0x3a  ; jne 0x100061bd
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x86 __asm _emit 0x8b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp ax, word ptr [esi + 0x18b]
    __asm _emit 0x75 __asm _emit 0x31  ; jne 0x100061bd
    __asm _emit 0x3a __asm _emit 0x9e __asm _emit 0x8d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp bl, byte ptr [esi + 0x18d]
    __asm _emit 0x75 __asm _emit 0x44  ; jne 0x100061d8
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0x85 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x185]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x64  ; cmp eax, 0x64
    __asm _emit 0x73 __asm _emit 0x2b  ; jae 0x100061d0
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0x89 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x189], di
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x8b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esi + 0x18b], ax
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13 __asm _emit 0x01  ; mov byte ptr [esp + 0x13], 1
    __asm _emit 0x3a __asm _emit 0x9e __asm _emit 0x8d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp bl, byte ptr [esi + 0x18d]
    __asm _emit 0x74 __asm _emit 0x06  ; je 0x100061de
    __asm _emit 0x88 __asm _emit 0x9e __asm _emit 0x8d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x18d], bl
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x148], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xcc  ; mov byte ptr [esp + 0x1c], 0xcc
    __asm call asm_f_6712370bef
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x89 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov cx, word ptr [esi + 0x189]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_6712370bef
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x8b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [esi + 0x18b]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x32 __asm _emit 0xdb  ; xor bl, bl
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ecx
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0x8e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esi + 0x18e]
    __asm _emit 0x8d __asm _emit 0xae __asm _emit 0x9b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ebp, [esi + 0x19b]
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8b __asm _emit 0x16  ; mov edx, dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x2a4]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x17  ; movzx edx, byte ptr [edi]
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x3b __asm _emit 0x90 __asm _emit 0xa0 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp edx, dword ptr [eax + 0x5a0]
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x10006280
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x00  ; mov edx, dword ptr [ebp]
    __asm _emit 0x3b __asm _emit 0x90 __asm _emit 0xac __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp edx, dword ptr [eax + 0x5ac]
    __asm _emit 0x74 __asm _emit 0x6d  ; je 0x100062ed
    __asm _emit 0x8a __asm _emit 0x80 __asm _emit 0xa0 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [eax + 0x5a0]
    __asm _emit 0x88 __asm _emit 0x07  ; mov byte ptr [edi], al
    __asm _emit 0x8b __asm _emit 0x16  ; mov edx, dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x2a4]
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x08 __asm _emit 0xac __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx + 0x5ac]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0x00  ; mov dword ptr [ebp], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov byte ptr [esp + 0x1c], bl
    __asm call asm_f_6712370bef
    __asm _emit 0x8a __asm _emit 0x07  ; mov al, byte ptr [edi]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov byte ptr [esp + 0x1c], al
    __asm call asm_f_6712370bef
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x00  ; mov dx, word ptr [ebp]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17 __asm _emit 0x01  ; mov byte ptr [esp + 0x17], 1
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x1c  ; add ecx, 0x1c
    __asm _emit 0xfe __asm _emit 0xc3  ; inc bl
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x83 __asm _emit 0xc5 __asm _emit 0x04  ; add ebp, 4
    __asm _emit 0x80 __asm _emit 0xfb __asm _emit 0x0d  ; cmp bl, 0xd
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ecx
    __asm _emit 0x0f __asm _emit 0x82 __asm _emit 0x5d __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jb 0x10006260
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; mov al, byte ptr [esp + 0x17]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x74 __asm _emit 0x25  ; je 0x10006331
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x85 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x185], eax
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x06  ; push 6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x138], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x00006360
extern "C" char asm_d_38e56ac0f6[];
#pragma comment(linker, "/alternatename:_asm_d_38e56ac0f6=__real@41a00000") // @0x10117874
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_7ebefb2416[];
#pragma comment(linker, "/alternatename:_asm_d_7ebefb2416=?g_localTrainCameraCommand@@3UOpcodeInfo@Scripting@@B") // @0x10117840
extern "C" void asm_g_11288b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_f1fec87baf[];
#pragma comment(linker, "/alternatename:_asm_d_f1fec87baf=?g_localPedCameraCommand@@3UOpcodeInfo@Scripting@@B") // @0x10117854
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_1abd0f3ce1();
#pragma comment(linker, "/alternatename:_asm_f_1abd0f3ce1=?PointAt@CCamera@@QAEXMMMH@Z")
extern "C" void asm_f_27365a27fe();
#pragma comment(linker, "/alternatename:_asm_f_27365a27fe=?GetPlayer@CPlayerPool@@QAEPAVCRemotePlayer@@G@Z")
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_3839a7a1f9();
#pragma comment(linker, "/alternatename:_asm_f_3839a7a1f9=?GetKeys@CPed@@QAEGPAG0@Z")
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_7aa383836a();
#pragma comment(linker, "/alternatename:_asm_f_7aa383836a=?Get@CVehiclePool@@QAEPAVCVehicle@@G@Z")
extern "C" void asm_f_894459102a();
#pragma comment(linker, "/alternatename:_asm_f_894459102a=?GetMatrix@CCamera@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_9cbed399ff();
#pragma comment(linker, "/alternatename:_asm_f_9cbed399ff=?IsConnected@CPlayerPool@@QAEKG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c379c67611();
#pragma comment(linker, "/alternatename:_asm_f_c379c67611=?SendAimData@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_ca3aaccae5();
#pragma comment(linker, "/alternatename:_asm_f_ca3aaccae5=?Set@CCamera@@QAEXMMMMMM@Z")
extern "C" void asm_f_dbb00c857f();
#pragma comment(linker, "/alternatename:_asm_f_dbb00c857f=?GetOnFootSendRate@CLocalPlayer@@QAEKXZ")
extern "C" void asm_f_eb76198f23();
#pragma comment(linker, "/alternatename:_asm_f_eb76198f23=?DoesExist@CVehiclePool@@QAEHG@Z")
extern "C" void asm_f_ee2c226242();
#pragma comment(linker, "/alternatename:_asm_f_ee2c226242=?WarpFromVehicle@CPed@@QAEXMMM@Z")
extern "C" void asm_f_fa374f5a08();
#pragma comment(linker, "/alternatename:_asm_f_fa374f5a08=?SetHealth@CPed@@QAEXM@Z")
extern "C" void asm_f_fb2ad75655();
#pragma comment(linker, "/alternatename:_asm_f_fb2ad75655=?EnableHUD@CGame@@QAEXH@Z")
__declspec(naked) void CLocalPlayer::ProcessSpectating()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11288b + 11  ; 688b281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x178
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x70  ; lea ecx, [esp + 0x70]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x194], 0
    __asm call asm_f_3839a7a1f9
    __asm mov edx, dword ptr [asm_d_fd4553962f]  ; 8b153cca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_894459102a
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x08  ; mov edi, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9f __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006677
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x97 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006677
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; mov edx, dword ptr [esp + 0x60]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; mov eax, dword ptr [esp + 0x64]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; mov ecx, dword ptr [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1e  ; mov dword ptr [esp + 0x1e], edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dx, word ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x22  ; mov dword ptr [esp + 0x22], eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov ax, word ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x26  ; mov dword ptr [esp + 0x26], ecx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov word ptr [esp + 0x1c], dx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1e  ; mov word ptr [esp + 0x1e], ax
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; mov word ptr [esp + 0x20], bx
    __asm call asm_f_dbb00c857f
    __asm mov ebp, dword ptr [GetTickCount]  ; 8b2d4c721110
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0x37 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x137]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x76 __asm _emit 0x73  ; jbe 0x100064a0
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x37 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x137], eax
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xd4  ; mov byte ptr [esp + 0x1c], 0xd4
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x12  ; push 0x12
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x7c  ; lea ecx, [esp + 0x7c]
    __asm call asm_f_012c0dabb8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x06  ; push 6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x80]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dbb00c857f
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0xd1 __asm _emit 0xe3  ; shl ebx, 1
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x2b __asm _emit 0x86 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [esi + 0x13b]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x76 __asm _emit 0x0f  ; jbe 0x100064a0
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x13b], eax
    __asm call asm_f_c379c67611
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_fb2ad75655
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xc8 __asm _emit 0x42  ; push 0x42c80000
    __asm call asm_f_fa374f5a08
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2a  ; fld dword ptr [esp + 0x2a]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm fadd dword ptr [asm_d_38e56ac0f6]  ; d80574781110
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x26  ; mov edx, dword ptr [esp + 0x26]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x22  ; mov eax, dword ptr [esp + 0x22]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xd9 __asm _emit 0x1c __asm _emit 0x24  ; fstp dword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_577e736fbf
    __asm _emit 0x80 __asm _emit 0xbe __asm _emit 0x13 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; cmp byte ptr [esi + 0x313], 1
    __asm _emit 0x75 __asm _emit 0x76  ; jne 0x10006558
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x14 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [esi + 0x314]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x73 __asm _emit 0x0c  ; jae 0x100064fb
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x39 __asm _emit 0x9c __asm _emit 0x8f __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [edi + ecx*4 + 0xfd6], ebx
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10006507
    __asm _emit 0x88 __asm _emit 0x9e __asm _emit 0x13 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x313], bl
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x318], ebx
    __asm _emit 0x80 __asm _emit 0xbe __asm _emit 0x13 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; cmp byte ptr [esi + 0x313], 1
    __asm _emit 0x75 __asm _emit 0x48  ; jne 0x10006558
    __asm _emit 0x33 __asm _emit 0xed  ; xor ebp, ebp
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xae __asm _emit 0x14 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov bp, word ptr [esi + 0x314]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfd __asm _emit 0xec __asm _emit 0x03  ; cmp bp, 0x3ec
    __asm _emit 0x73 __asm _emit 0x38  ; jae 0x10006558
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd5  ; movzx edx, bp
    __asm _emit 0x39 __asm _emit 0x9c __asm _emit 0x97 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [edi + edx*4 + 0xfd6], ebx
    __asm _emit 0x74 __asm _emit 0x2c  ; je 0x10006558
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_27365a27fe
    __asm _emit 0x39 __asm _emit 0x58 __asm _emit 0x04  ; cmp dword ptr [eax + 4], ebx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x1000654c
    __asm _emit 0x38 __asm _emit 0x58 __asm _emit 0x1a  ; cmp byte ptr [eax + 0x1a], bl
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1000654c
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_27365a27fe
    __asm _emit 0x80 __asm _emit 0x78 __asm _emit 0x1a __asm _emit 0x20  ; cmp byte ptr [eax + 0x1a], 0x20
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10006558
    __asm _emit 0x88 __asm _emit 0x9e __asm _emit 0x13 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x313], bl
    __asm _emit 0x89 __asm _emit 0x9e __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x318], ebx
    __asm _emit 0x39 __asm _emit 0x9e __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + 0x318], ebx
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xe6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000664a
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x313]
    __asm _emit 0x3a __asm _emit 0xc3  ; cmp al, bl
    __asm _emit 0x75 __asm _emit 0x51  ; jne 0x100065bf
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x41  ; push 0x41200000
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_ee2c226242
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x48 __asm _emit 0x42  ; push 0x42480000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x48 __asm _emit 0x42  ; push 0x42480000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x48 __asm _emit 0x42  ; push 0x42480000
    __asm call asm_f_ca3aaccae5
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x04  ; mov ecx, dword ptr [ecx + 4]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x48 __asm _emit 0x42  ; push 0x42480000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x70 __asm _emit 0x42  ; push 0x42700000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x70 __asm _emit 0x42  ; push 0x42700000
    __asm call asm_f_1abd0f3ce1
    __asm _emit 0xe9 __asm _emit 0x81 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10006640
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x39  ; jne 0x100065fc
    __asm _emit 0x33 __asm _emit 0xed  ; xor ebp, ebp
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xae __asm _emit 0x14 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov bp, word ptr [esi + 0x314]
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_9cbed399ff
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x72  ; je 0x1000664a
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_27365a27fe
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x63  ; je 0x1000664a
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x96 __asm _emit 0x12 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; movzx edx, byte ptr [esi + 0x312]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x44  ; mov eax, dword ptr [eax + 0x44]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_f1fec87baf  ; 6854781110
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x10006638
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x75 __asm _emit 0x4a  ; jne 0x1000664a
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x30  ; mov ebp, dword ptr [esp + 0x30]
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xbe __asm _emit 0x14 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov di, word ptr [esi + 0x314]
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0x57  ; push edi
    __asm call asm_f_eb76198f23
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x31  ; je 0x1000664a
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_7aa383836a
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x25  ; je 0x1000664a
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x8e __asm _emit 0x12 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; movzx ecx, byte ptr [esi + 0x312]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x44  ; mov eax, dword ptr [eax + 0x44]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_7ebefb2416  ; 6840781110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x318], 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x190], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x178]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x184
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x70  ; lea ecx, [esp + 0x70]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x18c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x184]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x184
    __asm _emit 0xc3  ; ret 
}

// 0x000066b0
extern "C" char asm_d_51d9dda83e[];
#pragma comment(linker, "/alternatename:_asm_d_51d9dda83e=?g_localDamageScale@@3MB") // @0x10117970
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_8527ceaafd[];
#pragma comment(linker, "/alternatename:_asm_d_8527ceaafd=?g_localPlayerDamageRpc@@3HB") // @0x1011796c
extern "C" void asm_g_1128ab();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_f128a94454();
#pragma comment(linker, "/alternatename:_asm_f_f128a94454=?Write1@BitStream@RakNet@@QAEXXZ")
__declspec(naked) void CLocalPlayer::SendTakeDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1128ab + 11  ; 68ab281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0x12c]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm fmul dword ptr [asm_d_51d9dda83e]  ; d80d70791110
    __asm _emit 0xd9 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fstp dword ptr [esp + 0x12c]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm call asm_f_f128a94454
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x12c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_8527ceaafd  ; 686c791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
}

// 0x000067c0
extern "C" char asm_d_51d9dda83e[];
#pragma comment(linker, "/alternatename:_asm_d_51d9dda83e=?g_localDamageScale@@3MB") // @0x10117970
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_8527ceaafd[];
#pragma comment(linker, "/alternatename:_asm_d_8527ceaafd=?g_localPlayerDamageRpc@@3HB") // @0x1011796c
extern "C" void asm_g_1128cb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_87bdad86cc();
#pragma comment(linker, "/alternatename:_asm_f_87bdad86cc=?Write0@BitStream@RakNet@@QAEXXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::SendGiveDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1128cb + 11  ; 68cb281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0x12c]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm fmul dword ptr [asm_d_51d9dda83e]  ; d80d70791110
    __asm _emit 0xd9 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fstp dword ptr [esp + 0x12c]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm call asm_f_87bdad86cc
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x12c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_8527ceaafd  ; 686c791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
}

// 0x000068d0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_85611c3ea0[];
#pragma comment(linker, "/alternatename:_asm_d_85611c3ea0=?g_localActorDamageRpc@@3HB") // @0x10117974
extern "C" void asm_g_1128eb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_87bdad86cc();
#pragma comment(linker, "/alternatename:_asm_f_87bdad86cc=?Write0@BitStream@RakNet@@QAEXXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void CLocalPlayer::SendActorDamage(WORD actor, float damage, DWORD weapon, DWORD bodyPart)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1128eb + 11  ; 68eb281110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm call asm_f_87bdad86cc
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x12c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm call asm_f_6712370bef
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_85611c3ea0  ; 6874791110
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x64  ; call dword ptr [eax + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
}

// 0x000069d0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11290b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_1b6b0623ba();
#pragma comment(linker, "/alternatename:_asm_f_1b6b0623ba=?GetId@CObjectPool@@QAEHPAX@Z")
extern "C" void asm_f_594baa92cc();
#pragma comment(linker, "/alternatename:_asm_f_594baa92cc=?GameTransformPoint@@YAXPAUCVector@@PBVCMatrix@@PBU1@@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_a435b206b2();
#pragma comment(linker, "/alternatename:_asm_f_a435b206b2=?Find@CPlayerPool@@QAEGPAX@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
__declspec(naked) void CLocalPlayer::SendBullet(PedBulletData* data)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11290b + 11  ; 680b291110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x154
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], ecx
    __asm _emit 0x8b __asm _emit 0x09  ; mov ecx, dword ptr [ecx]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xf1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006bea
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x32 __asm _emit 0xdb  ; xor bl, bl
    __asm _emit 0xbd __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 0xffff
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], eax
    __asm call asm_f_8154aaaeef
    __asm _emit 0x3c __asm _emit 0x22  ; cmp al, 0x22
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x170]
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x10006a48
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x28  ; mov eax, dword ptr [esi + 0x28]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006be7
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x28  ; mov edx, dword ptr [esi + 0x28]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xd5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006b28
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x0c  ; mov edi, dword ptr [eax + 0xc]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x14  ; mov eax, dword ptr [eax + 0x14]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb2 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006b27
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xaa __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006b27
    __asm _emit 0x52  ; push edx
    __asm call asm_f_a435b206b2
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10006a92
    __asm _emit 0xb3 __asm _emit 0x01  ; mov bl, 1
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0xe9 __asm _emit 0x95 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10006b27
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x28  ; mov ecx, dword ptr [esi + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x06  ; je 0x10006aa9
    __asm _emit 0xb3 __asm _emit 0x02  ; mov bl, 2
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0xeb __asm _emit 0x7e  ; jmp 0x10006b27
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x28  ; mov edx, dword ptr [esi + 0x28]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; mov ecx, dword ptr [esp + 0x4c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_1b6b0623ba
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x06  ; je 0x10006ac2
    __asm _emit 0xb3 __asm _emit 0x03  ; mov bl, 3
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0xeb __asm _emit 0x65  ; jmp 0x10006b27
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x28  ; mov eax, dword ptr [esi + 0x28]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x14], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x14  ; mov ecx, dword ptr [eax + 0x14]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x28  ; je 0x10006b0c
    __asm _emit 0x8d __asm _emit 0x7e __asm _emit 0x1c  ; lea edi, [esi + 0x1c]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_594baa92cc
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x89 __asm _emit 0x0f  ; mov dword ptr [edi], ecx
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x20  ; mov dword ptr [esi + 0x20], edx
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x24  ; mov dword ptr [esi + 0x24], eax
    __asm _emit 0xeb __asm _emit 0x1b  ; jmp 0x10006b27
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x04  ; fld dword ptr [eax + 4]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x1c  ; fadd dword ptr [esi + 0x1c]
    __asm _emit 0xd9 __asm _emit 0x5e __asm _emit 0x1c  ; fstp dword ptr [esi + 0x1c]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x08  ; fld dword ptr [eax + 8]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x20  ; fadd dword ptr [esi + 0x20]
    __asm _emit 0xd9 __asm _emit 0x5e __asm _emit 0x20  ; fstp dword ptr [esi + 0x20]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x0c  ; fld dword ptr [eax + 0xc]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x24  ; fadd dword ptr [esi + 0x24]
    __asm _emit 0xd9 __asm _emit 0x5e __asm _emit 0x24  ; fstp dword ptr [esi + 0x24]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x08  ; mov edx, dword ptr [esi + 8]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x0c  ; mov eax, dword ptr [esi + 0xc]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1f  ; mov dword ptr [esp + 0x1f], ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x10  ; mov ecx, dword ptr [esi + 0x10]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2b  ; mov dword ptr [esp + 0x2b], ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x23  ; mov dword ptr [esp + 0x23], edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x14  ; mov edx, dword ptr [esi + 0x14]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x27  ; mov dword ptr [esp + 0x27], eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x18  ; mov eax, dword ptr [esi + 0x18]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x37  ; mov dword ptr [esp + 0x37], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; mov ecx, dword ptr [esp + 0x44]
    __asm _emit 0x8b __asm _emit 0x09  ; mov ecx, dword ptr [ecx]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2f  ; mov dword ptr [esp + 0x2f], edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x33  ; mov dword ptr [esp + 0x33], eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x24  ; mov eax, dword ptr [esi + 0x24]
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov byte ptr [esp + 0x1c], bl
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x1d  ; mov word ptr [esp + 0x1d], bp
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3b  ; mov dword ptr [esp + 0x3b], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3f  ; mov dword ptr [esp + 0x3f], eax
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x43  ; mov byte ptr [esp + 0x43], al
    __asm call asm_f_8986ea64a1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x174], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0xce  ; mov byte ptr [esp + 0x18], 0xce
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x28  ; push 0x28
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_012c0dabb8
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58  ; lea eax, [esp + 0x58]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x168], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x154]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x160
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x00006c10
extern "C" char asm_d_67e57059c0[];
#pragma comment(linker, "/alternatename:_asm_d_67e57059c0=?g_localUnoccupiedRange@@3MB") // @0x10117978
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_2cb4f56b05();
#pragma comment(linker, "/alternatename:_asm_f_2cb4f56b05=?DoesExist@CEntity@@QAEHXZ")
extern "C" void asm_f_735133384f();
#pragma comment(linker, "/alternatename:_asm_f_735133384f=?GetDistanceToLocalPlayer@CEntity@@QAEMXZ")
extern "C" void asm_f_b462b3b8b3();
#pragma comment(linker, "/alternatename:_asm_f_b462b3b8b3=?GetDistanceToEntity@CPed@@QAEMPAVCEntity@@@Z")
extern "C" void asm_f_cec449a724();
#pragma comment(linker, "/alternatename:_asm_f_cec449a724=?SendUnoccupiedData@CLocalPlayer@@QAEXGE@Z")
extern "C" void asm_f_cf8fbe575e();
#pragma comment(linker, "/alternatename:_asm_f_cf8fbe575e=?IsTrainPart@CVehicle@@QAEHXZ")
extern "C" void asm_f_ec9b3ffbc7();
#pragma comment(linker, "/alternatename:_asm_f_ec9b3ffbc7=?IsStationary@CEntity@@QAEHXZ")
extern "C" void asm_f_ef39149c92();
#pragma comment(linker, "/alternatename:_asm_f_ef39149c92=?GetTractor@CVehicle@@QAEPAV1@XZ")
__declspec(naked) bool CLocalPlayer::ProcessUnoccupiedSync(WORD id, CVehicle* vehicle)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], ecx
    __asm call dword ptr [GetTickCount]  ; ff154c721110
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; mov edi, dword ptr [esp + 0x24]
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x77 __asm _emit 0x4c  ; mov esi, dword ptr [edi + 0x4c]
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x69 __asm _emit 0x08  ; mov ebp, dword ptr [ecx + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x8e __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006dce
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x39 __asm _emit 0x1a  ; cmp dword ptr [edx], ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x82 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006dce
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_cf8fbe575e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x73 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10006dce
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x60 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x460]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10006c74
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0x6c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x46c]
    __asm _emit 0xf6 __asm _emit 0xc5 __asm _emit 0x01  ; test ch, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x51 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10006dc5
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_735133384f
    __asm fcomp dword ptr [asm_d_67e57059c0]  ; d81d78791110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x39 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10006dc5
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_ec9b3ffbc7
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x2a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10006dc5
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_ef39149c92
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x1b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10006dc5
    __asm _emit 0x8d __asm _emit 0x96 __asm _emit 0x64 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esi + 0x464]
    __asm _emit 0x8b __asm _emit 0x0a  ; mov ecx, dword ptr [edx]
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10006cbe
    __asm _emit 0x39 __asm _emit 0x99 __asm _emit 0x98 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ecx + 0x598], ebx
    __asm _emit 0x74 __asm _emit 0x42  ; je 0x10006d00
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x04  ; add edx, 4
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x07  ; cmp eax, 7
    __asm _emit 0x7e __asm _emit 0xe9  ; jle 0x10006cb0
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x45 __asm _emit 0x00  ; movzx eax, word ptr [ebp]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm _emit 0x8b __asm _emit 0x5d __asm _emit 0x22  ; mov ebx, dword ptr [ebp + 0x22]
    __asm _emit 0x3b __asm _emit 0xd8  ; cmp ebx, eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x50 __asm _emit 0xc3 __asm _emit 0x47  ; mov dword ptr [esp + 0x10], 0x47c35000
    __asm _emit 0x7d __asm _emit 0x02  ; jge 0x10006ce0
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x10006d8e
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x4d __asm _emit 0x00  ; movzx ecx, word ptr [ebp]
    __asm _emit 0x3b __asm _emit 0xf1  ; cmp esi, ecx
    __asm _emit 0x75 __asm _emit 0x35  ; jne 0x10006d2d
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x3a  ; mov edi, dword ptr [edx]
    __asm _emit 0xeb __asm _emit 0x49  ; jmp 0x10006d49
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x32  ; mov esi, dword ptr [edx]
    __asm _emit 0x3b __asm _emit 0x8e __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp ecx, dword ptr [esi + 0x2a4]
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10006dce
    __asm _emit 0xfe __asm _emit 0xc0  ; inc al
    __asm _emit 0x8b __asm _emit 0xca  ; mov ecx, edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_cec449a724
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb0 __asm _emit 0x01  ; mov al, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xec __asm _emit 0x03  ; cmp si, 0x3ec
    __asm _emit 0x77 __asm _emit 0x51  ; ja 0x10006d85
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc6  ; movzx eax, si
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x85 __asm _emit 0x26  ; mov eax, dword ptr [ebp + eax*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x46  ; je 0x10006d85
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x10006d85
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x04  ; mov edi, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x38  ; je 0x10006d85
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x10006d85
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_b462b3b8b3
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x10006d7d
    __asm _emit 0xd8 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; fcom dword ptr [esp + 0x10]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x10  ; jp 0x10006d83
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], esi
    __asm _emit 0xeb __asm _emit 0x08  ; jmp 0x10006d85
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10006d85
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x0f __asm _emit 0x8e __asm _emit 0x62 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jle 0x10006cf0
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x55 __asm _emit 0x00  ; movzx edx, word ptr [ebp]
    __asm _emit 0x39 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; cmp dword ptr [esp + 0x18], edx
    __asm _emit 0x75 __asm _emit 0x36  ; jne 0x10006dce
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm fcomp dword ptr [asm_d_67e57059c0]  ; d81d78791110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x7a __asm _emit 0x25  ; jp 0x10006dce
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov eax, dword ptr [esp + 0x20]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm call asm_f_cec449a724
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb0 __asm _emit 0x01  ; mov al, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
    __asm _emit 0x89 __asm _emit 0x5f __asm _emit 0x7f  ; mov dword ptr [edi + 0x7f], ebx
    __asm _emit 0x89 __asm _emit 0x9f __asm _emit 0x83 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edi + 0x83], ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}

// 0x00006de0
void CLocalPlayer::ProcessPassengerEntry()
{
    BYTE* keys = (BYTE*)KeyStuff::GetInternalKeys();
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    if (*(WORD*)(keys + 0x10) && !*(WORD*)(keys + 0x40))
    {
        WORD id = vehicles->FindNearestToLocalPlayer();
        if (id < 2000 && vehicles->m_bNotEmpty[id])
        {
            CVehicle* vehicle = vehicles->Get(id);
            if (vehicle->GetDistanceToLocalPlayer() < 8.0f)
            {
                if (m_state.ped->GetCurrentWeapon() == 46)
                    m_state.ped->SetArmedWeapon(0, 0);
                m_state.ped->EnterVehicle(vehicle->m_nHandle, TRUE);
                EnterVehicle(id, TRUE);
            }
        }
    }
}

// 0x00006e80
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11292b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_f442a6a623[];
#pragma comment(linker, "/alternatename:_asm_d_f442a6a623=__real@3727c5ac") // @0x10117944
extern "C" void asm_f_012c0dabb8();
#pragma comment(linker, "/alternatename:_asm_f_012c0dabb8=?Write@BitStream@RakNet@@QAEXPBDH@Z")
extern "C" void asm_f_0c7a3c0f04();
#pragma comment(linker, "/alternatename:_asm_f_0c7a3c0f04=?GetVehicle@CPed@@QAEPAXXZ")
extern "C" void asm_f_2aa8347637();
#pragma comment(linker, "/alternatename:_asm_f_2aa8347637=?GetTrainSpeed@CVehicle@@QAEMXZ")
extern "C" void asm_f_3839a7a1f9();
#pragma comment(linker, "/alternatename:_asm_f_3839a7a1f9=?GetKeys@CPed@@QAEGPAG0@Z")
extern "C" void asm_f_4c30b0ec5d();
#pragma comment(linker, "/alternatename:_asm_f_4c30b0ec5d=?HasDataChanged@CLocalPlayer@@QAEKPBX0K@Z")
extern "C" void asm_f_51d13507ef();
#pragma comment(linker, "/alternatename:_asm_f_51d13507ef=?SirenEnabled@CVehicle@@QAEHXZ")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_54fb1107a6();
#pragma comment(linker, "/alternatename:_asm_f_54fb1107a6=?GetHealth@CVehicle@@QAEMXZ")
extern "C" void asm_f_63b18f5240();
#pragma comment(linker, "/alternatename:_asm_f_63b18f5240=?GameQuaternionFromMatrixComponents@@YAXPBVCMatrix@@PAUGameQuaternion@@@Z")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_68bb0cdd5b();
#pragma comment(linker, "/alternatename:_asm_f_68bb0cdd5b=?GetHealth@CPed@@QAEMXZ")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_78616fda8d();
#pragma comment(linker, "/alternatename:_asm_f_78616fda8d=?GetLandingGearState@CVehicle@@QAEHXZ")
extern "C" void asm_f_7eb8de1e8f();
#pragma comment(linker, "/alternatename:_asm_f_7eb8de1e8f=?GameQuaternionNormalize@@YAXPAUGameQuaternion@@@Z")
extern "C" void asm_f_8154aaaeef();
#pragma comment(linker, "/alternatename:_asm_f_8154aaaeef=?GetCurrentWeapon@CPed@@QAEEXZ")
extern "C" void asm_f_8950269503();
#pragma comment(linker, "/alternatename:_asm_f_8950269503=?HasTurret@CVehicle@@QAEHXZ")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_8e8c304d10();
#pragma comment(linker, "/alternatename:_asm_f_8e8c304d10=?SendTrailerData@CLocalPlayer@@QAEXG@Z")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bc9aa56531();
#pragma comment(linker, "/alternatename:_asm_f_bc9aa56531=?GetHydraThrusters@CVehicle@@QAEKXZ")
extern "C" void asm_f_bf16d604f4();
#pragma comment(linker, "/alternatename:_asm_f_bf16d604f4=?GetSpeed@CEntity@@QAEXPAUCVector@@@Z")
extern "C" void asm_f_c379c67611();
#pragma comment(linker, "/alternatename:_asm_f_c379c67611=?SendAimData@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_d1d102bf10();
#pragma comment(linker, "/alternatename:_asm_f_d1d102bf10=?GetBackendFloat648@CVehicle@@QAEMXZ")
extern "C" void asm_f_d6f9577d51();
#pragma comment(linker, "/alternatename:_asm_f_d6f9577d51=?GetAim@CPed@@QAEEXZ")
extern "C" void asm_f_dddbd941b9();
#pragma comment(linker, "/alternatename:_asm_f_dddbd941b9=?SetTrailer@CVehicle@@QAEXPAV1@@Z")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
extern "C" void asm_f_e92b0d0295();
#pragma comment(linker, "/alternatename:_asm_f_e92b0d0295=?GetArmour@CPed@@QAEMXZ")
extern "C" void asm_f_ec2d84a778();
#pragma comment(linker, "/alternatename:_asm_f_ec2d84a778=?GetSubtype@CVehicle@@QAEHXZ")
extern "C" void asm_f_ef39149c92();
#pragma comment(linker, "/alternatename:_asm_f_ef39149c92=?GetTractor@CVehicle@@QAEPAV1@XZ")
extern "C" void asm_f_f115e3c9e6();
#pragma comment(linker, "/alternatename:_asm_f_f115e3c9e6=?GetTrailer@CVehicle@@QAEPAV1@XZ")
extern "C" void asm_f_f5c2abcc07();
#pragma comment(linker, "/alternatename:_asm_f_f5c2abcc07=?FloatOffset@@YAMMM@Z")
__declspec(naked) void CLocalPlayer::SendIncarData()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11292b + 11  ; 682b291110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0xc0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x1c0
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xbc]
    __asm call asm_f_8986ea64a1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x51 __asm _emit 0x0c  ; mov edx, dword ptr [ecx + 0xc]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1e0], 0
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edx
    __asm call asm_f_3839a7a1f9
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm call asm_f_d6f9577d51
    __asm _emit 0x8a __asm _emit 0xd8  ; mov bl, al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xf
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x20  ; lea edi, [esp + 0x20]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x66 __asm _emit 0xab  ; stosw word ptr es:[edi], ax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x8e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10007291
    __asm call asm_f_0c7a3c0f04
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; mov edi, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov word ptr [esp + 0x20], ax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x6e __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10007291
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dx, word ptr [esp + 0x18]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov cx, word ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x22  ; mov word ptr [esp + 0x22], dx
    __asm _emit 0x8a __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x56  ; mov dl, byte ptr [esp + 0x56]
    __asm _emit 0x80 __asm _emit 0xe2 __asm _emit 0x3f  ; and dl, 0x3f
    __asm _emit 0xc0 __asm _emit 0xe3 __asm _emit 0x06  ; shl bl, 6
    __asm _emit 0x0a __asm _emit 0xd3  ; or dl, bl
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov word ptr [esp + 0x24], cx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x26  ; mov word ptr [esp + 0x26], si
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x56  ; mov byte ptr [esp + 0x56], dl
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x3b __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10007291
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x87 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [edi + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x29 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10007291
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x87 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [edi + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x1a __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10007291
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x7c  ; lea eax, [esp + 0x7c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_6975d070f0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x70  ; lea ecx, [esp + 0x70]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_bf16d604f4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; lea edx, [esp + 0x60]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x80]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_63b18f5240
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_7eb8de1e8f
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; mov ecx, dword ptr [esp + 0x74]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x70  ; mov edx, dword ptr [esp + 0x70]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6c  ; mov eax, dword ptr [esp + 0x6c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], ecx
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0x9e __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0x9e]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x78  ; mov edx, dword ptr [esp + 0x78]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], edx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x0f __asm _emit 0x8a __asm _emit 0x8b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jp 0x10007077
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0xa2 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0xa2]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x6a  ; jp 0x10007077
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0xa6]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov edx, dword ptr [esp + 0x30]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x49  ; jp 0x10007077
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xaa __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xaa]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; mov ecx, dword ptr [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_f5c2abcc07
    __asm fcomp dword ptr [asm_d_f442a6a623]  ; d81d44791110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x28  ; jp 0x10007077
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0x9e __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0x9e]
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0xa2 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + 0xa2]
    __asm _emit 0x8b __asm _emit 0x8d __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + 0xa6]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edx
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0xaa __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0xaa]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], edx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xb0]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xac]
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0xb4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; mov ecx, dword ptr [esp + 0x74]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x70  ; mov eax, dword ptr [esp + 0x70]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x78  ; mov edx, dword ptr [esp + 0x78]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], ecx
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], edx
    __asm call asm_f_54fb1107a6
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; fstp dword ptr [esp + 0x50]
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm call asm_f_68bb0cdd5b
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; mov byte ptr [esp + 0x54], al
    __asm call asm_f_e92b0d0295
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0x00  ; mov ecx, dword ptr [ebp]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x55  ; mov byte ptr [esp + 0x55], al
    __asm call asm_f_8154aaaeef
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x56  ; mov cl, byte ptr [esp + 0x56]
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x24 __asm _emit 0x3f  ; and al, 0x3f
    __asm _emit 0x32 __asm _emit 0xc8  ; xor cl, al
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x56  ; mov byte ptr [esp + 0x56], cl
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x59 __asm _emit 0x00 __asm _emit 0x00  ; mov word ptr [esp + 0x59], 0
    __asm call asm_f_f115e3c9e6
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x74 __asm _emit 0x2e  ; je 0x10007135
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x4c  ; mov eax, dword ptr [edi + 0x4c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x10007135
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_ef39149c92
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x75 __asm _emit 0x1c  ; jne 0x10007135
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_dddbd941b9
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x4c  ; mov eax, dword ptr [edi + 0x4c]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x59  ; mov word ptr [esp + 0x59], ax
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x1000713e
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_dddbd941b9
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x08 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x208
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x10007159
    __asm call asm_f_bc9aa56531
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5b  ; mov dword ptr [esp + 0x5b], eax
    __asm _emit 0xeb __asm _emit 0x5e  ; jmp 0x100071b7
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x1a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x21a
    __asm _emit 0x74 __asm _emit 0x47  ; je 0x100071ac
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x19 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x219
    __asm _emit 0x74 __asm _emit 0x39  ; je 0x100071ac
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0xc1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1c1
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x100071ac
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_ec2d84a778
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x100071a3
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_ec2d84a778
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x06  ; cmp eax, 6
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x100071a3
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x5b], 0
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x100071b7
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_d1d102bf10
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100071b3
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_2aa8347637
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5b  ; fstp dword ptr [esp + 0x5b]
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_51d13507ef
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x95 __asm _emit 0xc1  ; setne cl
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x57  ; mov byte ptr [esp + 0x57], cl
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_78616fda8d
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x6a __asm _emit 0x3f  ; push 0x3f
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x0f __asm _emit 0x95 __asm _emit 0xc2  ; setne dl
    __asm _emit 0x8d __asm _emit 0xbd __asm _emit 0x96 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [ebp + 0x96]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x64  ; mov byte ptr [esp + 0x64], dl
    __asm call asm_f_4c30b0ec5d
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x56  ; je 0x10007246
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xc8]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0xc8  ; mov byte ptr [esp + 0x1c], 0xc8
    __asm call asm_f_6712370bef
    __asm _emit 0x6a __asm _emit 0x3f  ; push 0x3f
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xc4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xc4]
    __asm call asm_f_012c0dabb8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0xc8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x18  ; call dword ptr [edx + 0x18]
    __asm _emit 0xb9 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xf
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x20  ; lea esi, [esp + 0x20]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x66 __asm _emit 0xa5  ; movsw word ptr es:[edi], word ptr [esi]
    __asm _emit 0xa4  ; movsb byte ptr es:[edi], byte ptr [esi]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x59  ; mov ax, word ptr [esp + 0x59]
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x10007262
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x73 __asm _emit 0x0c  ; jae 0x10007262
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x59  ; mov ecx, dword ptr [esp + 0x59]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_8e8c304d10
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_8950269503
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm mov esi, dword ptr [GetTickCount]  ; 8b354c721110
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x10007282
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x2b __asm _emit 0x85 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub eax, dword ptr [ebp + 0x13b]
    __asm _emit 0x3d __asm _emit 0xe8 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x3e8
    __asm _emit 0x76 __asm _emit 0x0f  ; jbe 0x10007291
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0x3b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x13b], eax
    __asm call asm_f_c379c67611
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xbc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1d8], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1d0]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xcc __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1cc
    __asm _emit 0xc3  ; ret 
}

// 0x000072d0
BOOL CLocalPlayer::Process()
{
    if (m_state.active && m_state.ped)
    {
        g_deviceSpawnScreen->SetText(0);
        if ((!m_state.wasted && m_state.ped->GetState() == 54) || m_state.ped->IsDead())
        {
            DWORD classSelection = m_state.wantsAnotherClass;
            if (m_state.spectating && !classSelection)
                Spawn();
            else if (classSelection)
            {
                m_state.active = 0;
                m_state.hasSpawnInfo = 0;
            }
            m_state.spectating = 0;
            m_state.spectateType = 0;
            m_state.spectateId = 0xffffffff;
            m_state.spectateProcessed = 0;
            if (m_state.ped->DoesDancing())
                m_state.ped->StopDancing();
            if (m_state.ped->UsingCellphone())
                m_state.ped->EnableCellphone(FALSE);
            if (m_state.ped->DoesUrinating())
                m_state.ped->StopUrinating();
            if (m_state.ped->GetStuff())
                m_state.ped->DropStuff();
            m_state.ped->SetDrunkLevel(0);
            m_state.ped->SetControllable(TRUE);
            if (GetRCModeState())
            {
                m_state.rcMode = 0;
                m_state.ped->Add();
            }
            if (m_state.ped->IsInVehicle() && !m_state.ped->IsPassenger())
            {
                SendIncarData();
                CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
                m_state.lastVehicle = vehicles->Find(m_state.ped->GetVehicle());
            }
            m_state.ped->CallBackend730AndVehicle490();
            WastedNotification();
            m_state.active = 0;
            m_state.wasted = 1;
            g_pGame->EnableZoneDisplaying(0);
            return TRUE;
        }
        WORD leftRight, upDown;
        WORD keys = m_state.ped->GetKeys(&leftRight, &upDown);
        DrawCameraTargetLabels();
        if (m_state.ped->DoesDancing())
        {
            g_pGame->EnableHUD(FALSE);
            m_state.ped->ProcessDancing();
            if (*(WORD*)((BYTE*)KeyStuff::GetInternalKeys() + 0x1e))
                m_state.ped->StopDancing();
        }
        if (m_state.ped->HasDanceState())
            m_state.ped->ProcessDancePoseWeapon();
        if (m_state.ped->HasDanceStyle())
            m_state.ped->ProcessSecondaryPoseWeapon();
        if (m_state.ped->DoesHandsUp() && *(WORD*)((BYTE*)KeyStuff::GetInternalKeys() + 0x1e))
            m_state.ped->SetControllable(TRUE);
        if ((m_state.ped->DoesUrinating() && *(WORD*)((BYTE*)KeyStuff::GetInternalKeys() + 0x1e)) || (m_state.ped->DoesUrinating() && m_state.ped->IsInVehicle()))
            m_state.ped->StopUrinating();
        if (m_state.ped->GetStuff())
        {
            if (!*(WORD*)((BYTE*)KeyStuff::GetInternalKeys() + 0x1e) && !m_state.ped->IsInVehicle())
                m_state.ped->ApplyStuff();
            else
                m_state.ped->DropStuff();
        }
        m_state.ped->ProcessDrunk();
        if (m_state.ped->IsInVehicle() && m_state.ped->DoesDancing())
            m_state.ped->StopDancing();
        m_state.ped->ResetLocalControlWord();
        DWORD animation = m_state.ped->GetPackedAnimation();
        if (!animation)
        {
            if (m_state.animation && m_state.animationSent)
                m_state.animation = 0;
        }
        else
        {
            m_state.animation = animation;
            m_state.animationSent = 0;
        }
        DWORD(WINAPI * tick)() = GetTickCount;
        DWORD now = tick();
        if (g_localTrainCameraTick != 0xffffffff && now - g_localTrainCameraTick > 5000 && !m_state.ped->IsInVehicle())
        {
            g_pGame->GetCamera()->Restore();
            g_localTrainCameraTick = 0xffffffff;
        }
        if ((int)now >= *(int*)&m_state.zoneDisplayTick)
            g_pGame->EnableZoneDisplaying(((CNetGame*)g_pNetGame)->settings->zoneNames);
        g_pGame->ProcessCheckpoints();
        if (now - m_state.lastStatsSendTick > 1000)
        {
            SendStats();
            m_state.lastStatsSendTick = now;
        }
        UpdateWeapons();
        BYTE interior = g_pGame->GetCurrentInterior();
        if (interior != m_state.interior)
            SendInteriorChange(interior);
        UpdateCameraTarget();
        if (m_state.spectating)
        {
            ProcessSpectating();
            m_state.passengerDriveby = 0;
        }
        else if (m_state.ped->GetState() == 50 && !m_state.ped->IsPassenger())
        {
            m_state.ped->RemoveWeaponWhenEnteringVehicle();
            ProcessHead();
            ProcessVehicleWorldBoundaries();
            if (now - m_state.lastAimSendTick > 1000)
            {
                m_state.lastAimSendTick = now;
                SendAimData();
            }
            CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
            if (vehicles)
                m_state.currentVehicle = vehicles->Find(m_state.ped->GetVehicle());
            WORD id = m_state.currentVehicle;
            CVehicle* vehicle = vehicles->Get(id);
            ProcessVehicleDamage(id);
            if (vehicle && !m_state.rcMode && vehicle->IsRC())
            {
                m_state.ped->Remove();
                m_state.rcMode = 1;
            }
            if (m_state.rcMode)
            {
                if (!vehicle)
                {
                    m_state.ped->SetHealth(0.0f);
                    m_state.ped->Kill();
                }
                if (m_state.rcMode && vehicle && vehicle->GetHealth() == 0.0f)
                {
                    m_state.ped->SetHealth(0.0f);
                    m_state.ped->Kill();
                }
            }
            DWORD rate = GetInCarSendRate();
            if (now - m_state.lastSendTick > rate)
            {
                m_state.lastSendTick = tick();
                SendIncarData();
            }
            m_state.passengerDriveby = 0;
        }
        else if (m_state.ped->GetState() == 1 || m_state.ped->GetState() == 12)
        {
            ProcessSurfing();
            ProcessHead();
            if (m_state.rcMode)
            {
                m_state.rcMode = 0;
                m_state.ped->Add();
            }
            ProcessPassengerEntry();
            ProcessWorldBoundaries();
            if (m_state.currentVehicle != 0xffff)
            {
                m_state.lastVehicle = m_state.currentVehicle;
                m_state.currentVehicle = 0xffff;
            }
            if (NeedsToSendOnfootData(keys, upDown, leftRight) || now - m_state.lastSendTick > GetOnFootSendRate())
            {
                m_state.lastSendTick = tick();
                SendOnfootData();
            }
            if (!(keys & 0x84))
            {
                if (now - m_state.lastAimSendTick <= 1000)
                    goto aim_done;
            }
            else if (g_netStatsShotCompMode == 2)
            {
                if (now - m_state.lastAimSendTick <= g_localAimSendRate)
                    goto aim_done;
            }
            else if (now - m_state.lastAimSendTick <= 100)
                goto aim_done;
            m_state.lastAimSendTick = now;
            SendAimData();
        aim_done:
            m_state.passengerDriveby = 0;
        }
        else if (m_state.ped->GetState() == 50 && m_state.ped->IsPassenger())
        {
            ProcessHead();
            if (m_state.rcMode)
            {
                m_state.rcMode = 0;
                m_state.ped->Add();
            }
            BYTE* pad = (BYTE*)KeyStuff::GetInternalKeys();
            m_state.ped->GetCurrentWeapon();
            if (!m_state.passengerDriveby)
            {
                if (*(WORD*)(pad + 0x24) && m_state.ped->EnablePassengerDrivebyMode())
                    m_state.passengerDriveby = 1;
            }
            else if (m_state.ped->GetCurrentWeapon() == 0 || !m_state.ped->CurrentWeaponHasAmmo())
            {
                if (m_state.passengerDriveby)
                {
                    m_state.ped->StopTaskType1022();
                    m_state.passengerDriveby = 0;
                }
            }
            DWORD rate = GetInCarSendRate();
            if (now - m_state.lastSendTick > rate)
            {
                m_state.lastSendTick = tick();
                SendPassengerData();
            }
        }
    }
    if (!m_state.active && m_state.ped && (int)m_state.ped->GetDrunkLevel() > 0)
    {
        m_state.ped->SetDrunkLevel(0);
        m_state.ped->ProcessDrunk();
    }
    if (m_state.spectating && !m_state.active)
    {
        if (m_state.rawFlag30a == 1)
        {
            m_state.rawFlag30a = 0;
            if (g_renderSecondDialog)
                *((BYTE*)g_renderSecondDialog + 0x13) = 0;
            g_pGame->SetCursorMode(0, FALSE);
        }
        ProcessSpectating();
        return TRUE;
    }
    if (!m_state.wantsAnotherClass && GetAsyncKeyState(VK_F4) != 0)
    {
        m_state.wantsAnotherClass = 1;
        g_pChat->AddInfoMessage(g_localClassSelectionMessage);
    }
    if (m_state.wasted && m_state.ped->GetState() != 55 && m_state.ped->GetState() != 54)
    {
        if (m_state.ped->HasAccessory())
            m_state.ped->DeleteAllAccessories();
        if (m_state.ped->HasDanceState())
            m_state.ped->SetDancePoseState(0);
        if (m_state.spawnPermission && !m_state.wantsAnotherClass && ((CNetGame*)g_pNetGame)->GetState() == CNetGame::StateConnected)
        {
            if (m_state.ped->GetHealth() > 0.0f)
                Spawn();
            return TRUE;
        }
        m_state.wasted = 0;
        PrepareForClassSelection();
        m_state.wantsAnotherClass = 0;
        return TRUE;
    }
    if (m_state.ped->GetState() != 55 && m_state.ped->GetState() != 54 && ((CNetGame*)g_pNetGame)->GetState() == CNetGame::StateConnected && !m_state.active && !m_state.spectating)
        ProcessClassSelection();
    return TRUE;
}

// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
// 003a70: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11266b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11266b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11266b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11266b[9] = {(const void*)0xffffffff, (const void*)asm_g_11266b, (const void*)0x19930520, (const void*)0x1, asm_t_11266b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 003b20: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11268b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11268b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11268b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11268b[9] = {(const void*)0xffffffff, (const void*)asm_g_11268b, (const void*)0x19930520, (const void*)0x1, asm_t_11268b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0045c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1126ab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1126ab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1126ab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1126ab[9] = {(const void*)0xffffffff, (const void*)asm_g_1126ab, (const void*)0x19930520, (const void*)0x1, asm_t_1126ab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 004bd0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1126cb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1126cb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1126cb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1126cb[9] = {(const void*)0xffffffff, (const void*)asm_g_1126cb, (const void*)0x19930520, (const void*)0x1, asm_t_1126cb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 004db0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1126eb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1126eb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1126eb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1126eb[9] = {(const void*)0xffffffff, (const void*)asm_g_1126eb, (const void*)0x19930520, (const void*)0x1, asm_t_1126eb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005090: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11270b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11270b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11270b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11270b[9] = {(const void*)0xffffffff, (const void*)asm_g_11270b, (const void*)0x19930520, (const void*)0x1, asm_t_11270b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005240: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11272b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11272b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11272b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11272b[9] = {(const void*)0xffffffff, (const void*)asm_g_11272b, (const void*)0x19930520, (const void*)0x1, asm_t_11272b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005400: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11274b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11274b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11274b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11274b[9] = {(const void*)0xffffffff, (const void*)asm_g_11274b, (const void*)0x19930520, (const void*)0x1, asm_t_11274b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005660: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11276b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11276b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11276b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11276b[9] = {(const void*)0xffffffff, (const void*)asm_g_11276b, (const void*)0x19930520, (const void*)0x1, asm_t_11276b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005720: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11278b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11278b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11278b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11278b[9] = {(const void*)0xffffffff, (const void*)asm_g_11278b, (const void*)0x19930520, (const void*)0x1, asm_t_11278b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0057c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1127ab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1127ab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1127ab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1127ab[9] = {(const void*)0xffffffff, (const void*)asm_g_1127ab, (const void*)0x19930520, (const void*)0x1, asm_t_1127ab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005860: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1127cb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1127cb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1127cb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1127cb[9] = {(const void*)0xffffffff, (const void*)asm_g_1127cb, (const void*)0x19930520, (const void*)0x1, asm_t_1127cb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005920: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1127eb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1127eb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1127eb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1127eb[9] = {(const void*)0xffffffff, (const void*)asm_g_1127eb, (const void*)0x19930520, (const void*)0x1, asm_t_1127eb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005a40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11280b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11280b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11280b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11280b[9] = {(const void*)0xffffffff, (const void*)asm_g_11280b, (const void*)0x19930520, (const void*)0x1, asm_t_11280b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005b50: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11282b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11282b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11282b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11282b[9] = {(const void*)0xffffffff, (const void*)asm_g_11282b, (const void*)0x19930520, (const void*)0x1, asm_t_11282b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 005c20: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11284b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11284b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11284b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11284b[9] = {(const void*)0xffffffff, (const void*)asm_g_11284b, (const void*)0x19930520, (const void*)0x1, asm_t_11284b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0060d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11286b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11286b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11286b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11286b[9] = {(const void*)0xffffffff, (const void*)asm_g_11286b, (const void*)0x19930520, (const void*)0x1, asm_t_11286b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 006360: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11288b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11288b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11288b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11288b[9] = {(const void*)0xffffffff, (const void*)asm_g_11288b, (const void*)0x19930520, (const void*)0x1, asm_t_11288b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0066b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1128ab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1128ab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1128ab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1128ab[9] = {(const void*)0xffffffff, (const void*)asm_g_1128ab, (const void*)0x19930520, (const void*)0x1, asm_t_1128ab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0067c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1128cb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1128cb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1128cb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1128cb[9] = {(const void*)0xffffffff, (const void*)asm_g_1128cb, (const void*)0x19930520, (const void*)0x1, asm_t_1128cb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0068d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1128eb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1128eb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1128eb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1128eb[9] = {(const void*)0xffffffff, (const void*)asm_g_1128eb, (const void*)0x19930520, (const void*)0x1, asm_t_1128eb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0069d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11290b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11290b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11290b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11290b[9] = {(const void*)0xffffffff, (const void*)asm_g_11290b, (const void*)0x19930520, (const void*)0x1, asm_t_11290b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 006e80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11292b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11292b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11292b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11292b[9] = {(const void*)0xffffffff, (const void*)asm_g_11292b, (const void*)0x19930520, (const void*)0x1, asm_t_11292b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
