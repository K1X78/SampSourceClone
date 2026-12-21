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
void CLocalPlayer::SendSpawnRequest()
{
    RakNet::BitStream stream;
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localSpawnRequestRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x00003af0
void CLocalPlayer::SetSpawnInfo(const void* info)
{
    m_state.spawnInfo = *(const LocalSpawnInfo*)info;
    m_state.hasSpawnInfo = 1;
}

// 0x00003b20
BOOL CLocalPlayer::Spawn()
{
    if (!m_state.hasSpawnInfo)
        return FALSE;
    if (m_state.rawFlag30a == 1)
    {
        m_state.rawFlag30a = 0;
        if (g_renderSecondDialog)
            *((BYTE*)g_renderSecondDialog + 0x13) = 0;
        g_pGame->SetCursorMode(0, FALSE);
    }
    CCamera* camera = g_pGame->GetCamera();
    camera->Detach();
    camera->Restore();
    g_pGame->EnableHUD(TRUE);
    m_state.ped->SetControllable(TRUE);
    if (!g_localSkipInitialState)
        m_state.ped->SetInitialState();
    else
        g_localSkipInitialState = 0;
    g_pGame->RefreshRenderer(m_state.spawnInfo.position.x, m_state.spawnInfo.position.y);
    if (m_state.ped->HasDanceState())
        m_state.ped->SetDancePoseState(0);
    m_state.ped->SetSpawnInfo(&m_state.spawnInfo.position, m_state.spawnInfo.rotation);
    if (g_customModels && m_state.spawnInfo.customModel > 20000)
    {
        if (GameIsPedModel(m_state.spawnInfo.customModel))
            m_state.ped->SetModelIndex(m_state.spawnInfo.customModel);
        else if (g_customModels->DoesExist(m_state.spawnInfo.customModel))
            m_state.ped->SetModelIndex(m_state.spawnInfo.customModel);
        else
            m_state.ped->SetModelIndex(0);
    }
    else
        m_state.ped->SetModelIndex(m_state.spawnInfo.model);
    m_state.ped->ClearWeapons();
    m_state.ped->ResetDamageEntity();
    SetSpecialAction(0);
    int weapon = m_state.spawnInfo.weapons[2];
    m_state.surfingMode = 0;
    *(DWORD*)&m_state.surfingOffset = 0;
    *(DWORD*)&m_state.surfingOffset.y = 0;
    *(DWORD*)&m_state.surfingOffset.z = 0;
    m_state.surfingId = 0xffff;
    m_state.surfingEntity = 0;
    m_state.surfingLocked = 0;
    if (weapon != -1)
        m_state.ped->GiveWeapon(weapon, m_state.spawnInfo.ammo[2]);
    weapon = m_state.spawnInfo.weapons[1];
    if (weapon != -1)
        m_state.ped->GiveWeapon(weapon, m_state.spawnInfo.ammo[1]);
    weapon = m_state.spawnInfo.weapons[0];
    if (weapon != -1)
        m_state.ped->GiveWeapon(weapon, m_state.spawnInfo.ammo[0]);
    g_pGame->DisableTrainTraffic();
    UnFuck((void*)0x50ac20, 3);
    // GTA SA virtual addresses: native three-byte permanent RET8 patch.
    *(BYTE*)0x50ac20 = 0xc2;
    *(BYTE*)0x50ac21 = 8;
    *(BYTE*)0x50ac22 = 0;
    m_state.ped->Teleport(m_state.spawnInfo.position.x, m_state.spawnInfo.position.y, m_state.spawnInfo.position.z + 0.5f);
    m_state.ped->SetRotation(m_state.spawnInfo.rotation);
    m_state.wasted = 0;
    m_state.active = 1;
    m_state.waitingForSpawnReply = 0;
    RakNet::BitStream stream;
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localSpawnRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    m_state.zoneDisplayTick = GetTickCount() + 1000;
    return TRUE;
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
void CLocalPlayer::UpdateCameraTarget()
{
    if (!((CNetGame*)g_pNetGame)->updateCameraTarget)
    {
        m_state.cameraTargets[0] = 0xffff;
        m_state.cameraTargets[1] = 0xffff;
        m_state.cameraTargets[2] = 0xffff;
        m_state.cameraTargets[3] = 0xffff;
        return;
    }
    DWORD(WINAPI * tick)() = GetTickCount;
    if (tick() - m_state.cameraTargetTick <= 100)
        return;
    WORD targets[4];
    GetCameraTarget(targets);
    if (targets[0] != m_state.cameraTargets[0] || targets[1] != m_state.cameraTargets[1] || targets[2] != m_state.cameraTargets[2] || targets[3] != m_state.cameraTargets[3])
    {
        RakNet::BitStream stream;
        stream.Write((const char*)targets, 8);
        ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localCameraTargetRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
        memcpy(m_state.cameraTargets, targets, 8);
    }
    m_state.cameraTargetTick = tick();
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
void CLocalPlayer::SendUnoccupiedData(WORD id, BYTE seat)
{
    CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
    CPlayerPool* players = pools->players;
    CVehiclePool* vehicles = pools->vehicles;
    if (id >= 2000 || !vehicles->m_bNotEmpty[id])
        return;
    CVehicle* vehicle = vehicles->m_pObjects[id];
    RakNet::BitStream stream;
    CMatrix matrix;
    CVector speed, turnSpeed;
    vehicle->GetMatrix(&matrix);
    vehicle->GetSpeed(&speed);
    vehicle->GetTurnSpeed(&turnSpeed);
    UnoccupiedSyncData data;
    data.right = matrix.right;
    data.up = matrix.up;
    data.position = matrix.position;
    data.speed = speed;
    data.vehicle = id;
    data.turnSpeed = turnSpeed;
    data.seat = seat;
    data.health = vehicle->GetHealth();
    stream.Write((BYTE)209);
    stream.Write((char*)&data, 67);
    ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
    vehicles->SetUnoccupiedSyncOwner(id, players->GetLocalId());
    vehicle->m_dwLocalUnoccupiedSync = 1;
}

// 0x00004db0
void CLocalPlayer::SendOnfootData()
{
    RakNet::BitStream stream;
    WORD leftRight, upDown;
    WORD keys = m_state.ped->GetKeys(&leftRight, &upDown);
    BYTE aim = m_state.ped->GetAim();
    CMatrix matrix;
    CVector speed;
    m_state.ped->GetMatrix(&matrix);
    m_state.ped->GetSpeed(&speed);
    LocalOnfootSyncData data;
    data.leftRight = leftRight;
    data.upDown = upDown;
    data.keys = keys;
    data.aimKeys = aim;
    data.position = matrix.position;
    GameQuaternionFromMatrixComponents(&matrix, &data.rotation);
    GameQuaternionNormalize(&data.rotation);
    if (FloatOffset(data.rotation.w, m_state.onfoot.rotation.w) < g_localQuaternionSyncThreshold && FloatOffset(data.rotation.x, m_state.onfoot.rotation.x) < g_localQuaternionSyncThreshold &&
        FloatOffset(data.rotation.y, m_state.onfoot.rotation.y) < g_localQuaternionSyncThreshold && FloatOffset(data.rotation.z, m_state.onfoot.rotation.z) < g_localQuaternionSyncThreshold)
    {
        data.rotation.w = m_state.onfoot.rotation.w;
        data.rotation.x = m_state.onfoot.rotation.x;
        data.rotation.y = m_state.onfoot.rotation.y;
        data.rotation.z = m_state.onfoot.rotation.z;
    }
    data.health = (BYTE)m_state.ped->GetHealth();
    data.armour = (BYTE)m_state.ped->GetArmour();
    data.weapon = m_state.ped->GetCurrentWeapon();
    data.specialAction = GetSpecialAction();
    data.speed = speed;
    if (m_state.surfingMode)
    {
        data.surfingOffset.x = m_state.surfingOffset.x;
        data.surfingOffset.y = m_state.surfingOffset.y;
        data.surfingOffset.z = m_state.surfingOffset.z;
        data.surfingVehicle = m_state.surfingId;
    }
    else
    {
        data.surfingOffset.x = 0;
        data.surfingOffset.y = 0;
        data.surfingOffset.z = 0;
        data.surfingVehicle = 0;
    }
    data.animation = m_state.animation;
    m_state.animationSent = 1;
    if (HasDataChanged(&m_state.onfoot, &data, 68))
    {
        stream.Write((BYTE)207);
        stream.Write((char*)&data, 68);
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        memcpy(&m_state.onfoot, &data, 68);
    }
}

// 0x00005090
void CLocalPlayer::SendAimData()
{
    RakNet::BitStream stream;
    CameraAim* aim = GetPed()->GetCameraAim();
    LocalAimSyncData data;
    data.cameraMode = GetPed()->GetCameraMode();
    memcpy(&data.front, aim, 24);
    data.aimZ = GetPed()->GetAimZ();
    float zoom = AimStuff::GetCameraExtZoom();
    data.aspect = (BYTE)(AimStuff::GetAspectRatio() * g_localAimAspectScale);
    data.zoom = (BYTE)(zoom * g_localAimZoomScale);
    DWORD* slot = (DWORD*)GetPed()->GetCurrentWeaponSlot();
    if (slot[1] == 2)
        data.weaponState = 3;
    else
        data.weaponState = slot[2] > 1 ? 2 : slot[2];
    if (GetTickCount() - m_state.lastChangedDataTick > 500 || memcmp(&m_state.aim, &data, 31))
    {
        m_state.lastChangedDataTick = GetTickCount();
        stream.Write((BYTE)203);
        stream.Write((char*)&data, 31);
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        memcpy(&m_state.aim, &data, 31);
    }
}

// 0x00005240
void CLocalPlayer::SendTrailerData(WORD id)
{
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    if (id >= 2000 || !vehicles->m_bNotEmpty[id])
        return;
    CVehicle* vehicle = vehicles->m_pObjects[id];
    if (!vehicle)
        return;
    CMatrix matrix;
    GameQuaternion rotation;
    vehicle->GetMatrix(&matrix);
    GameQuaternionFromMatrixComponents(&matrix, &rotation);
    GameQuaternionNormalize(&rotation);
    LocalTrailerSyncData data;
    data.rotation = rotation;
    data.vehicle = id;
    data.position = matrix.position;
    vehicle->GetSpeed(&data.speed);
    vehicle->GetTurnSpeed(&data.turnSpeed);
    if (GetTickCount() - m_state.lastChangedDataTick > 500 || memcmp(&m_state.trailer, &data, 54))
    {
        m_state.lastChangedDataTick = GetTickCount();
        RakNet::BitStream stream;
        stream.Write((BYTE)210);
        stream.Write((char*)&data, 54);
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        memcpy(&m_state.trailer, &data, 54);
    }
}

// 0x00005400
void CLocalPlayer::SendPassengerData()
{
    RakNet::BitStream stream;
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    WORD leftRight, upDown;
    WORD keys = m_state.ped->GetKeys(&leftRight, &upDown);
    BYTE aim = m_state.ped->GetAim();
    LocalPassengerSyncData data;
    memset(&data, 0, sizeof(data));
    data.vehicle = vehicles->Find(m_state.ped->GetVehicle());
    if (data.vehicle == 0xffff)
        return;
    data.leftRight = leftRight;
    data.upDown = upDown;
    data.keys = keys;
    data.aimKeys = aim;
    data.health = (BYTE)m_state.ped->GetHealth();
    data.armour = (BYTE)m_state.ped->GetArmour();
    data.seat = m_state.ped->GetVehicleSeatIndex();
    if (m_state.ped->HasDanceState())
        data.dance = 1;
    else
        data.dance = 0;
    data.driveby = *(BYTE*)&m_state.passengerDriveby;
    data.weapon = m_state.ped->GetCurrentWeapon();
    CMatrix matrix;
    m_state.ped->GetMatrix(&matrix);
    data.position = matrix.position;
    if (GetTickCount() - m_state.lastChangedDataTick > 500 || memcmp(&m_state.passenger, &data, 24))
    {
        m_state.lastChangedDataTick = GetTickCount();
        stream.Write((BYTE)211);
        stream.Write((char*)&data, 24);
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        memcpy(&m_state.passenger, &data, 24);
    }
    DWORD delay = 1000;
    if (m_state.passengerDriveby)
        delay = 100;
    if (GetTickCount() - m_state.lastAimSendTick > delay)
    {
        m_state.lastAimSendTick = GetTickCount();
        SendAimData();
    }
}

// 0x00005660
void CLocalPlayer::WastedNotification()
{
    RakNet::BitStream stream;
    WORD killer;
    BYTE reason = GetPed()->GetDeathInfo(&killer);
    stream.Write(reason);
    stream.Write(killer);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localWastedRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00005720
void CLocalPlayer::RequestClass(int selection)
{
    RakNet::BitStream stream;
    stream.Write(selection);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localRequestClassRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x000057c0
void CLocalPlayer::SendInteriorChange(BYTE interior)
{
    ((BYTE*)this)[0x1d3] = interior;
    RakNet::BitStream stream;
    stream.Write(interior);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localInteriorChangeRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x00005860
void CLocalPlayer::Chat(char* text)
{
    BYTE length = (BYTE)strlen(text);
    RakNet::BitStream stream;
    stream.Write(length);
    stream.Write(text, length);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localChatRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
}

// 0x00005920
void CLocalPlayer::EnterVehicle(WORD vehicle, BOOL passenger)
{
    RakNet::BitStream stream;
    BYTE flag = 0;
    if (passenger)
        flag = 1;
    stream.Write(vehicle);
    stream.Write(flag);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localEnterVehicleRpc), &stream, HIGH_PRIORITY, RELIABLE_SEQUENCED, 0, false);
    // Native looks up the vehicle only after sending, even for invalid IDs.
    CVehicle* object = ((CNetGame*)g_pNetGame)->GetVehiclePool()->Get(vehicle);
    if (object && object->IsTrainPart())
    {
        DWORD handle = object->m_nHandle;
        Scripting::ProcessCommand(&g_localTrainCameraCommand, handle, 3, 2);
        g_localTrainCameraTick = GetTickCount();
    }
}

// 0x00005a40
void CLocalPlayer::ExitVehicle(WORD vehicle)
{
    RakNet::BitStream stream;
    CVehiclePool* vehicles = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
    if (vehicle < 2000 && vehicles->m_bNotEmpty[vehicle])
    {
        CVehicle* object = vehicles->m_pObjects[vehicle];
        if (object)
        {
            if (!GetPed()->IsPassenger())
                m_state.lastVehicle = vehicle;
            if (object->IsTrainPart())
                g_pGame->GetCamera()->Restore();
            if (!object->IsRC())
            {
                stream.Write(vehicle);
                ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localExitVehicleRpc), &stream, HIGH_PRIORITY, RELIABLE_SEQUENCED, 0, false);
            }
        }
    }
}

// 0x00005b50
void CLocalPlayer::SendStats()
{
    RakNet::BitStream stream;
    int money = g_pGame->GetPlayerMoney();
    DWORD drunk = GetPed()->GetDrunkLevel();
    stream.Write((BYTE)205);
    stream.Write(money);
    stream.Write(drunk);
    ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE, 0);
}

// 0x00005c20
void CLocalPlayer::ProcessVehicleDamage(WORD id)
{
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    if (id >= 2000 || !vehicles->m_bNotEmpty[id])
        return;
    CVehicle* vehicle = vehicles->m_pObjects[id];
    if (!vehicle)
        return;
    if (id != m_state.damageVehicle)
    {
        m_state.panelsDamage = vehicle->GetPanelsDamage();
        m_state.doorsDamage = vehicle->GetDoorsDamage();
        m_state.lightsDamage = vehicle->GetLightsDamage();
        m_state.tiresDamage = vehicle->GetTires();
        m_state.damageVehicle = id;
        return;
    }
    if (m_state.panelsDamage == vehicle->GetPanelsDamage() && m_state.doorsDamage == vehicle->GetDoorsDamage() && m_state.lightsDamage == vehicle->GetLightsDamage() &&
        m_state.tiresDamage == vehicle->GetTires())
        return;
    m_state.panelsDamage = vehicle->GetPanelsDamage();
    m_state.doorsDamage = vehicle->GetDoorsDamage();
    m_state.lightsDamage = vehicle->GetLightsDamage();
    m_state.tiresDamage = vehicle->GetTires();
    RakNet::BitStream stream;
    stream.Write((WORD)m_state.damageVehicle);
    stream.Write((DWORD)m_state.panelsDamage);
    stream.Write((DWORD)m_state.doorsDamage);
    stream.Write((BYTE)m_state.lightsDamage);
    stream.Write((BYTE)m_state.tiresDamage);
    typedef char VehicleDamageReliability[(HIGH_PRIORITY == 1 && RELIABLE == 8) ? 1 : -1];
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localVehicleDamageRpc), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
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
void CLocalPlayer::UpdateWeapons()
{
    BYTE weapon = m_state.ped->GetCurrentWeapon();
    bool changed = false;
    WORD player = GetAimedPlayer();
    WORD actor = GetAimedActor();
    if (player != m_state.aimedPlayer || actor != m_state.aimedActor)
    {
        m_state.aimedPlayer = player;
        m_state.aimedActor = actor;
        changed = true;
    }
    else if (weapon == m_state.currentWeapon && GetTickCount() - m_state.weaponsUpdateTick < 100)
        return;
    if (weapon != m_state.currentWeapon)
        m_state.currentWeapon = weapon;
    RakNet::BitStream stream;
    stream.Write((BYTE)204);
    stream.Write(m_state.aimedPlayer);
    stream.Write(m_state.aimedActor);
    for (BYTE index = 0; index < 13; index++)
    {
        if (m_state.lastWeapons[index] != *(DWORD*)((BYTE*)m_state.ped->m_pGamePed + index * 0x1c + 0x5a0) ||
            m_state.lastAmmo[index] != *(DWORD*)((BYTE*)m_state.ped->m_pGamePed + index * 0x1c + 0x5ac))
        {
            m_state.lastWeapons[index] = *((BYTE*)m_state.ped->m_pGamePed + index * 0x1c + 0x5a0);
            m_state.lastAmmo[index] = *(DWORD*)((BYTE*)m_state.ped->m_pGamePed + index * 0x1c + 0x5ac);
            stream.Write(index);
            stream.Write(m_state.lastWeapons[index]);
            stream.Write(*(WORD*)&m_state.lastAmmo[index]);
            changed = true;
        }
    }
    if (changed)
    {
        m_state.weaponsUpdateTick = GetTickCount();
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE, 0);
    }
}

// 0x00006360
void CLocalPlayer::ProcessSpectating()
{
    RakNet::BitStream stream;
    WORD leftRight, upDown;
    WORD keys = m_state.ped->GetKeys(&leftRight, &upDown);
    CMatrix matrix;
    CCamera* camera = g_pGame->GetCamera();
    camera->GetMatrix(&matrix);
    CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
    CPlayerPool* players = pools->players;
    CVehiclePool* vehicles = pools->vehicles;
    if (!players || !vehicles)
        return;
    LocalSpectatorSyncData data;
    data.position = matrix.position;
    data.leftRight = leftRight;
    data.upDown = upDown;
    data.keys = keys;
    if (GetTickCount() - m_state.lastSpectatorSendTick > GetOnFootSendRate())
    {
        m_state.lastSpectatorSendTick = GetTickCount();
        stream.Write((BYTE)212);
        stream.Write((char*)&data, sizeof(data));
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE, 1);
        if (GetTickCount() - m_state.lastAimSendTick > GetOnFootSendRate() * 2)
        {
            m_state.lastAimSendTick = GetTickCount();
            SendAimData();
        }
    }
    g_pGame->EnableHUD(FALSE);
    m_state.ped->SetHealth(100.0f);
    GetPed()->Teleport(data.position.x, data.position.y, data.position.z + 20.0f);
    if (m_state.spectateType == 1 && !players->IsConnected(*(WORD*)&m_state.spectateId))
    {
        m_state.spectateType = 0;
        m_state.spectateProcessed = 0;
    }
    if (m_state.spectateType == 1)
    {
        WORD id = *(WORD*)&m_state.spectateId;
        if (players->IsConnected(id) && (!players->GetPlayer(id)->IsActive() || players->GetPlayer(id)->GetState() == 32))
        {
            m_state.spectateType = 0;
            m_state.spectateProcessed = 0;
        }
    }
    if (!m_state.spectateProcessed)
    {
        if (m_state.spectateType == 0)
        {
            m_state.ped->WarpFromVehicle(0.0f, 0.0f, 10.0f);
            g_pGame->GetCamera()->Set(50.0f, 50.0f, 50.0f, 0.0f, 0.0f, 0.0f);
            g_pGame->GetCamera()->PointAt(60.0f, 60.0f, 50.0f, 2);
            m_state.spectateProcessed = 1;
        }
        else if (m_state.spectateType == 1)
        {
            WORD id = *(WORD*)&m_state.spectateId;
            if (players->IsConnected(id))
            {
                CPed* ped = players->GetPlayer(id)->GetPed();
                if (ped)
                {
                    Scripting::ProcessCommand(&g_localPedCameraCommand, ped->m_nHandle, (DWORD)m_state.spectateCameraMode, 2);
                    m_state.spectateProcessed = 1;
                }
            }
        }
        else if (m_state.spectateType == 2)
        {
            WORD id = *(WORD*)&m_state.spectateId;
            if (vehicles->DoesExist(id))
            {
                CVehicle* vehicle = vehicles->Get(id);
                if (vehicle)
                {
                    DWORD local2 = vehicle->m_nHandle;
                    Scripting::ProcessCommand(&g_localTrainCameraCommand, local2, (DWORD)m_state.spectateCameraMode, 2);
                    m_state.spectateProcessed = 1;
                }
            }
        }
    }
}

// 0x000066b0
void CLocalPlayer::SendTakeDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart)
{
    // Native scales and stores the float before constructing the stream.
    damage *= g_localDamageScale;
    RakNet::BitStream stream;
    stream.Write1();
    stream.Write(player);
    stream.Write(damage);
    stream.Write(weapon);
    stream.Write(bodyPart);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localPlayerDamageRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x000067c0
void CLocalPlayer::SendGiveDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart)
{
    damage *= g_localDamageScale;
    RakNet::BitStream stream;
    stream.Write0();
    stream.Write(player);
    stream.Write(damage);
    stream.Write(weapon);
    stream.Write(bodyPart);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localPlayerDamageRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x000068d0
void CLocalPlayer::SendActorDamage(WORD actor, float damage, DWORD weapon, DWORD bodyPart)
{
    RakNet::BitStream stream;
    stream.Write0();
    stream.Write(actor);
    stream.Write(damage);
    stream.Write(weapon);
    stream.Write(bodyPart);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_localActorDamageRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x000069d0
void CLocalPlayer::SendBullet(PedBulletData* data)
{
    if (!m_state.ped)
        return;
    BYTE type = 0;
    WORD id = 0xffff;
    BulletSyncData payload;
    memset(&payload, 0, sizeof(payload));
    if (m_state.ped->GetCurrentWeapon() == 34 && !data->entity)
        return;
    if (data->entity)
    {
        BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
        CPlayerPool* players = *(CPlayerPool**)(pools + 8);
        CVehiclePool* vehicles = *(CVehiclePool**)(pools + 0xc);
        CObjectPool* objects = *(CObjectPool**)(pools + 0x14);
        // Native requires player and vehicle pools, but does not check objects.
        if (players && vehicles)
        {
            WORD found = players->Find(data->entity);
            if (found != 0xffff)
            {
                type = 1;
                id = found;
            }
            else
            {
                found = vehicles->Find(data->entity);
                if (found != 0xffff)
                {
                    type = 2;
                    id = found;
                }
                else
                {
                    found = objects->GetId(data->entity);
                    if (found != 0xffff)
                    {
                        type = 3;
                        id = found;
                    }
                    else
                    {
                        BYTE* backend = (BYTE*)data->entity;
                        CVector world = {0, 0, 0};
                        CMatrix* matrix = *(CMatrix**)(backend + 0x14);
                        if (matrix)
                        {
                            GameTransformPoint(&world, matrix, &data->offset);
                            data->offset.x = world.x;
                            data->offset.y = world.y;
                            data->offset.z = world.z;
                        }
                        else
                        {
                            data->offset.x = *(float*)(backend + 4) + data->offset.x;
                            data->offset.y = *(float*)(backend + 8) + data->offset.y;
                            data->offset.z = *(float*)(backend + 0xc) + data->offset.z;
                        }
                    }
                }
            }
        }
    }
    payload.type = type;
    payload.targetId = id;
    payload.origin.x = data->origin.x;
    payload.origin.y = data->origin.y;
    payload.origin.z = data->origin.z;
    payload.target.x = data->target.x;
    payload.target.y = data->target.y;
    payload.target.z = data->target.z;
    payload.offset.x = data->offset.x;
    payload.offset.y = data->offset.y;
    payload.offset.z = data->offset.z;
    payload.weapon = m_state.ped->GetCurrentWeapon();
    RakNet::BitStream stream;
    stream.Write((BYTE)206);
    stream.Write((const char*)&payload, 40);
    typedef char BulletReliability[(HIGH_PRIORITY == 1 && UNRELIABLE_SEQUENCED == 7) ? 1 : -1];
    ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 0);
}

// 0x00006c10
bool CLocalPlayer::ProcessUnoccupiedSync(WORD id, CVehicle* vehicle)
{
    GetTickCount();
    BYTE* backend = (BYTE*)vehicle->m_pGameVehicle;
    CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (!backend || !m_state.ped || vehicle->IsTrainPart())
        return false;
    BYTE* driver = *(BYTE**)(backend + 0x460);
    // Someone else is driving, or the vehicle is out of range: stop syncing it.
    if ((driver && (*(DWORD*)(driver + 0x46c) & 0x100)) || vehicle->GetDistanceToLocalPlayer() > g_localUnoccupiedRange)
    {
        vehicle->m_dwLocalUnoccupiedSync = 0;
        vehicle->m_dwRemoteUnoccupiedSync = 0;
        return false;
    }
    // Parked vehicles and trailers being towed are left alone too.
    if (vehicle->IsStationary() || vehicle->GetTractor())
    {
        vehicle->m_dwLocalUnoccupiedSync = 0;
        vehicle->m_dwRemoteUnoccupiedSync = 0;
        return false;
    }
    for (int seat = 0; seat <= 7; ++seat)
    {
        BYTE* passenger = *(BYTE**)(backend + 0x464 + seat * 4);
        if (passenger && !*(DWORD*)(passenger + 0x598))
        {
            if (passenger == *(BYTE**)((BYTE*)m_state.ped + 0x2a4))
            {
                SendUnoccupiedData(id, (BYTE)(seat + 1));
                return true;
            }
            return false;
        }
    }
    int closest = 0, largest = players->GetLargestId();
    float best = 100000.0f;
    if (largest < players->GetLocalId())
        largest = players->GetLocalId();
    for (int index = 0; index <= largest; ++index)
    {
        CPed* ped;
        if (index == players->GetLocalId())
            ped = m_state.ped;
        else
        {
            WORD player = (WORD)index;
            if (player > 1004 || !players->players[player] || !players->players[player]->remote)
                continue;
            ped = players->players[player]->remote->GetPed();
        }
        if (!ped || !ped->DoesExist())
            continue;
        float distance = ped->GetDistanceToEntity(vehicle);
        if (index)
        {
            if (distance < best)
            {
                best = distance;
                closest = index;
            }
        }
        else
            best = distance;
    }
    if (closest == players->GetLocalId() && best <= g_localUnoccupiedRange)
    {
        SendUnoccupiedData(id, 0);
        return true;
    }
    return false;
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
void CLocalPlayer::SendIncarData()
{
    RakNet::BitStream stream;
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    WORD leftRight, upDown;
    WORD keys = m_state.ped->GetKeys(&leftRight, &upDown);
    BYTE aim = GetPed()->GetAim();
    LocalIncarSyncData data;
    memset(&data, 0, sizeof(data));
    if (!GetPed())
        return;
    data.vehicle = vehicles->Find(GetPed()->GetVehicle());
    if (data.vehicle == 0xffff)
        return;
    data.leftRight = leftRight;
    data.upDown = upDown;
    data.keys = keys;
    data.aimKeys = aim;
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehicles, data.vehicle);
    if (!vehicle)
        return;
    CMatrix matrix;
    CVector speed;
    GameQuaternion rotation;
    vehicle->GetMatrix(&matrix);
    vehicle->GetSpeed(&speed);
    GameQuaternionFromMatrixComponents(&matrix, &rotation);
    GameQuaternionNormalize(&rotation);
    data.rotation = rotation;
    if (FloatOffset(data.rotation.w, m_state.incar.rotation.w) < 0.00001f && FloatOffset(data.rotation.x, m_state.incar.rotation.x) < 0.00001f && FloatOffset(data.rotation.y, m_state.incar.rotation.y) < 0.00001f && FloatOffset(data.rotation.z, m_state.incar.rotation.z) < 0.00001f)
        data.rotation = m_state.incar.rotation;
    data.position = matrix.position;
    data.speed = speed;
    data.health = vehicle->GetHealth();
    data.pedHealth = (BYTE)GetPed()->GetHealth();
    data.armour = (BYTE)GetPed()->GetArmour();
    data.weapon = GetPed()->GetCurrentWeapon();
    data.trailer = 0;
    CVehicle* trailer = vehicle->GetTrailer();
    if (trailer && trailer->m_pGameVehicle && trailer->GetTractor() == vehicle)
    {
        vehicle->SetTrailer(trailer);
        data.trailer = vehicles->Find(trailer->m_pGameVehicle);
    }
    else
        vehicle->SetTrailer(0);
    if (vehicle->GetModelIndex() == 520)
        data.modelData = vehicle->GetHydraThrusters();
    else if (vehicle->GetModelIndex() == 538 || vehicle->GetModelIndex() == 537 || vehicle->GetModelIndex() == 449)
        data.trainSpeed = vehicle->GetTrainSpeed();
    else if (vehicle->GetSubtype() == 2 || vehicle->GetSubtype() == 6)
        data.trainSpeed = vehicle->GetBackendFloat648();
    else
        data.modelData = 0;
    data.siren = vehicle->SirenEnabled() != 0;
    data.landingGear = vehicle->GetLandingGearState() != 0;
    if (HasDataChanged(&m_state.incar, &data, 63))
    {
        stream.Write((BYTE)200);
        stream.Write((char*)&data, 63);
        ((CNetGame*)g_pNetGame)->GetRakClient()->Send(&stream, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 1);
        memcpy(&m_state.incar, &data, 63);
    }
    if (data.trailer && data.trailer < 2000)
        SendTrailerData(data.trailer);
    if (vehicle->HasTurret() || GetTickCount() - m_state.lastAimSendTick > 1000)
    {
        m_state.lastAimSendTick = GetTickCount();
        SendAimData();
    }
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

