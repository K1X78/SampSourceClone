#include "game/hooks.h"
#include "net/netgame.h"
#include "net/objectpool.h"
#include "chatwindow.h"
#include "exceptions.h"
#include "game/animation.h"
#include "game/building_removal.h"
#include "game/keystuff.h"
#include "game/patches.h"
#include "game/playerped.h"
#include "gui.h"
#include "main.h"
#include "net/actorpool.h"
#include "net/gangzonepool.h"
#include "net/menupool.h"
#include "net/pickuppool.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include "NetworkTypes.h"
#include "game/modelfile.h"
// 0x00151950
extern char g_gameEightByteName[9] = "SAMP03";
// 0x0015195c
BYTE* g_aimInternalCameraMode = (BYTE*)0x00B6F1A8;
// 0x00151960
BYTE* g_clientCrashPedContext = (BYTE*)0x00B7CD74;
// 0x00151964
WORD* g_hookCameraModeWord = (WORD*)0x00B6F858;
// 0x00151968: no code reads it
DWORD* g_hookUnusedSharedWord = (DWORD*)0x00B6B990;
// 0x0015196c
extern float g_gameFarClipDistance = 1.4e+03f;
// 0x00151970
WORD g_hookFaultPlayerId = 0xFFFF;
// 0x00151974
BYTE g_gameHookJump00151974[6] = { 0xFF, 0x25, 0xD1, 0xBE, 0x53, 0x0 };
// 0x0015197c
BYTE g_gameHookJump0015197c[7] = { 0xFF, 0x25, 0xBB, 0x19, 0x69, 0x0, 0x90 };
// 0x00151984
BYTE g_gameHookJump00151984[7] = { 0xFF, 0x25, 0xBA, 0xB8, 0x63, 0x0, 0x90 };
// 0x0015198c
BYTE g_gameHookJump0015198c[7] = { 0xFF, 0x25, 0x79, 0x4A, 0x58, 0x0, 0x90 };
// 0x00151994
BYTE g_gameHookJump00151994[7] = { 0xFF, 0x25, 0xAA, 0x85, 0x43, 0x0, 0x90 };
// 0x0015199c
BYTE g_gameHookJump0015199c[6] = { 0xFF, 0x25, 0x33, 0x14, 0x42, 0x0 };
// 0x001519a4
BYTE g_gameHookJump001519a4[9] = { 0xFF, 0x25, 0x61, 0x36, 0x53, 0x0, 0x90, 0x90, 0x90 };
// 0x001519b0
BYTE g_gameHookJump001519b0[7] = { 0xFF, 0x25, 0xF1, 0xC8, 0x53, 0x0, 0x90 };
// 0x001519b8
BYTE g_gameHookJump001519b8[6] = { 0xFF, 0x25, 0xBC, 0x5A, 0x4B, 0x0 };
// 0x001519c0
BYTE g_gameHookJump001519c0[10] = { 0xFF, 0x25, 0x74, 0x22, 0x50, 0x0, 0x90, 0x90, 0x90, 0x90 };
// 0x001519cc
BYTE g_gameHookJump001519cc[6] = { 0xFF, 0x25, 0x61, 0x38, 0x4C, 0x0 };
// 0x001519d4
BYTE g_gameHookJump001519d4[9] = { 0xFF, 0x25, 0x43, 0x0, 0x6A, 0x0, 0x90, 0x90, 0x90 };
// 0x001519e0
BYTE g_gameHookJump001519e0[7] = { 0xFF, 0x25, 0xD8, 0xFF, 0x5E, 0x0, 0x90 };
// 0x001519e8
BYTE g_gameHookJump001519e8[6] = { 0xFF, 0x25, 0x1B, 0x8B, 0x73, 0x0 };
// 0x001519f0
BYTE g_gameHookJump001519f0[6] = { 0xFF, 0x25, 0x5B, 0x88, 0x73, 0x0 };
// 0x001519f8
BYTE g_gameHookJump001519f8[7] = { 0xFF, 0x25, 0x36, 0xA0, 0x63, 0x0, 0x90 };
// 0x00151a00
BYTE g_gameHookJump00151a00[7] = { 0xFF, 0x25, 0x77, 0xAB, 0x5E, 0x0, 0x90 };
// 0x00151a08
BYTE g_gameHookJump00151a08[8] = { 0xFF, 0x25, 0x39, 0x88, 0x4C, 0x0, 0x90, 0x90 };
// 0x00151a10
BYTE g_gameHookJump00151a10[10] = { 0xFF, 0x25, 0x34, 0x39, 0x4D, 0x0, 0x90, 0x90, 0x90, 0x90 };
// 0x00151a1c
BYTE g_gameHookJump00151a1c[7] = { 0xFF, 0x25, 0x9, 0x46, 0x4D, 0x0, 0x90 };
// 0x00151a24
BYTE g_gameHookJump00151a24[7] = { 0xFF, 0x25, 0xE5, 0x42, 0x4D, 0x0, 0x90 };
// 0x00151a2c
BYTE g_gameHookJump00151a2c[6] = { 0xFF, 0x25, 0x29, 0x3B, 0x4D, 0x0 };
// 0x00151a34
BYTE g_gameHookJump00151a34[6] = { 0xFF, 0x25, 0x21, 0xC7, 0x59, 0x0 };
// 0x00151a3c
BYTE g_gameHookJump00151a3c[7] = { 0xFF, 0x25, 0x84, 0x80, 0x53, 0x0, 0x90 };
// 0x00151a44
BYTE g_gameHookJump00151a44[9] = { 0xFF, 0x25, 0xA6, 0x34, 0x55, 0x0, 0x90, 0x90, 0x90 };
// 0x00151a50
BYTE g_gameHookJump00151a50[6] = { 0xFF, 0x25, 0x33, 0x34, 0x4B, 0x0 };
// 0x00151a58
BYTE g_gameHookJump00151a58[8] = { 0xFF, 0x25, 0xC6, 0x84, 0x6D, 0x0, 0x90, 0x90 };
// 0x00151a60
BYTE g_gameCustomModelHookJump[6] = { 0xFF, 0x25, 0xD7, 0x87, 0x40, 0x0 };
// 0x00151a68
BYTE g_gameHookJump00151a68[6] = { 0xFF, 0x25, 0xDB, 0x74, 0x56, 0x0 };
// 0x00151a6e
BYTE g_hookHudAspectFix = 0x1;
// 0x00151a70
BYTE g_hookPedRestoreA[6] = { 0xD9, 0x96, 0x5C, 0x5, 0x0, 0x0 };
// 0x00151a78: no code reads it
BYTE g_hookPedUnusedRestoreA[6] = { 0xD9, 0x9E, 0x5C, 0x5, 0x0, 0x0 };
// 0x00151a80: no code reads it
BYTE g_hookPedUnusedRestoreB[6] = { 0xD9, 0x9E, 0x5C, 0x5, 0x0, 0x0 };
// 0x00151a88
BYTE g_hookPedRestoreB[6] = { 0xD9, 0x96, 0x5C, 0x5, 0x0, 0x0 };
// 0x00151a90
BYTE g_hookPedRemoteRestore[5] = { 0xE8, 0x17, 0x88, 0xFF, 0xFF };
// 0x00151a98: no code reads it
BYTE g_hookPedUnusedRemoteRestore[5] = { 0xE8, 0x9F, 0x37, 0xFF, 0xFF };
// 0x00151aa0
DWORD g_hookExitTaskArgument = 0xFFFFFFFF;
// 0x00151aa4
DWORD g_hookAnimationContinueA = 0x4D3AAA;
// 0x00151aa8
DWORD g_hookAnimationContinueB = 0x4D4617;
// 0x00151aac
DWORD g_hookCapture00151AAC = 0x4D4417;
// 0x00151ab0
DWORD g_hookCapture00151AB0 = 0x4D3B30;
// 0x00151ab4
WORD g_hookCapture00151AB4 = 0xFFFF;
// 0x00151ab8
DWORD g_hookKeepBuffer = 0x1;
// 0x00151abc
DWORD g_hookAllocateFunction = 0x7FB270;
// 0x00151ac0: no code reads it
WORD g_hookUnusedCapture151AC0 = 0xFFFF;
// 0x00151ac4
WORD g_hookCapture00151AC4 = 0xFFFF;
// 0x00151ac8
BYTE g_hookRenderRestore[3] = { 0xFF, 0x52, 0x20 };
// 0x00151acc
BYTE g_hookObjectRestore[5] = { 0xE8, 0x3C, 0xFF, 0xFF, 0xFF };
// 0x00151ad4
DWORD g_hookPatchOverride151AD4[3] = { 0x0, 0x0, 0x41700000 };
// 0x00151ae0
BYTE g_hookRestore5543C0[22] = { 0x8B, 0xCE, 0xE8, 0x79, 0x1, 0xFE, 0xFF, 0x84, 0xC0, 0x74, 0xB5, 0x8B, 0xCE, 0xE8, 0xE, 0xB7, 0x1C, 0x0, 0x84, 0xC0, 0x75, 0xAA };
// 0x00151af8
WORD g_hookRestore5543DC = 0x4774;
// 0x00151afc
WORD g_hookDamagePlayerId = 0xFFFF;
// 0x00151b00: no code reads it
WORD g_hookUnusedPlayerId = 0xFFFF;
// 0x00151b04: no code reads it
float g_hookUnusedStep = 0.02f;
// 0x00151b08: no code reads it
float g_hookUnusedRate = 60.0f;
// 0x00151b0c
WORD g_hookSirenVehicleId = 0xFFFF;
// 0x0018f624
__declspec(selectany) CPlayerPool* g_hookDamagePlayerPool;
// 0x0018f628
__declspec(selectany) DWORD g_hookVehicleDamageAttacker;
// 0x0018f62c
__declspec(selectany) DWORD g_hookVehicleDamageReceiver;
// 0x0018f630
__declspec(selectany) DWORD g_hookVehicleDamageWord;
// 0x0018f634
__declspec(selectany) DWORD g_hookVehicleDamageBlocked;
// 0x0018f638
__declspec(selectany) DWORD g_hookVehicleDamageReturn;
// 0x0018f644
__declspec(selectany) void* g_hookBulletHitEntity;
// 0x0018e590
__declspec(selectany) PedBulletData g_hookBulletHitData;
// 0x0018e828
__declspec(selectany) CMatrix g_hookBulletInverseMatrix;
// 0x0018ea60
__declspec(selectany) CMatrix g_hookBulletOrthoMatrix;
// 0x0018f66c
__declspec(selectany) DWORD g_hookShotArguments[8];
// 0x0018eb7c
__declspec(selectany) CVector g_hookAdjustedShotPoint;
// 0x0018f648
__declspec(selectany) DWORD g_hookShotLineResult;
// 0x002ac9cc
__declspec(selectany) DWORD g_gameLoopAddress;
// 0x0018f56c
__declspec(selectany) DWORD g_gameHookFarClipReturn;
// 0x0018f4c8
__declspec(selectany) DWORD g_hookRadarIndex;
// 0x0018f4cc
__declspec(selectany) DWORD g_hookCheatFunction;
// 0x0018f4b0
__declspec(selectany) DWORD g_hookCameraPed;
// 0x0018f540
__declspec(selectany) DWORD g_hookRenderEsi;
// 0x0018f544
__declspec(selectany) DWORD g_hookRenderEbx;
// 0x0018f568
__declspec(selectany) DWORD g_hookFreedBuffer;
// 0x0018f560
__declspec(selectany) DWORD g_hookCachedBuffer;
// 0x0018f570
__declspec(selectany) DWORD g_hookSavedEsi;
// 0x0018f5c4
__declspec(selectany) DWORD g_hookRenderReturn;
// 0x0018f5d4
__declspec(selectany) DWORD g_hookSavedFontA;
// 0x0018f5d8
__declspec(selectany) DWORD g_hookSavedFontB;
// 0x0018f504
__declspec(selectany) DWORD g_hookHudScaleX;
// 0x0018f508
__declspec(selectany) DWORD g_hookHudScaleY;
// 0x0018f50c
__declspec(selectany) float g_hookHudWidth;
// 0x0018f510
__declspec(selectany) float g_hookHudHeight;
// 0x0011c728
extern __declspec(selectany) const float g_hookHudAspectThreshold = 1.6f;
// 0x0011eb68
extern __declspec(selectany) const float g_hookHudScaleNumerator = 0.00221999991f;
// 0x002aca6c
__declspec(selectany) DWORD g_hookFogEnabled;
// 0x002aca70
__declspec(selectany) DWORD g_hookDisableFog;
// 0x0018e560
__declspec(selectany) DWORD g_hookCollisionPed;
// 0x0018e8e0
__declspec(selectany) DWORD g_hookSavedMatrix[16];
// 0x0018eab4
__declspec(selectany) DWORD g_hookSavedSpeed[3];
// 0x0018f52c
__declspec(selectany) DWORD g_hookHornArgument;
// 0x0018f530
__declspec(selectany) DWORD g_hookHornThis;
// 0x0018eb24
__declspec(selectany) DWORD g_hookHornVehicle;
// 0x0018f534
__declspec(selectany) BYTE g_hookHornStatus;
// 0x0018f4c4
__declspec(selectany) DWORD g_hookAnimationReturn;
// 0x0018e584
__declspec(selectany) DWORD g_hookAnimationClump;
// 0x0018f548
__declspec(selectany) DWORD g_hookAnimationGroup;
// 0x0018f54c
__declspec(selectany) DWORD g_hookAnimationId;
// 0x0018f550
__declspec(selectany) DWORD g_hookAnimationBlend;
// 0x0018eb90
__declspec(selectany) DWORD g_hookAnimationPed;
// 0x0018eb88
__declspec(selectany) DWORD g_hookAnimationLocalClump;
// 0x0018f4ec
__declspec(selectany) DWORD g_hookAnimationType;
// 0x0018f4f0
__declspec(selectany) DWORD g_hookQueuedAnimationGroup;
// 0x0018f4f4
__declspec(selectany) DWORD g_hookQueuedAnimationId;
// 0x0018f4f8
__declspec(selectany) DWORD g_hookQueuedAnimationBlend;
// 0x0018f5cc
__declspec(selectany) DWORD g_hookRenderObject;
// 0x0018f5b4
__declspec(selectany) DWORD g_hookMarker;
// 0x0018f5b8
__declspec(selectany) DWORD g_hookMarkerArgument;
// 0x0018f5bc
__declspec(selectany) DWORD g_hookSuppressAllMarkers;
// 0x0018f514
__declspec(selectany) BYTE g_hookCameraHudPrepared;
// 0x0018f6a8
__declspec(selectany) DWORD g_hookAudioSavedState;
// 0x0018f6ac
__declspec(selectany) DWORD g_hookAudioArgument0;
// 0x0018f6b0
__declspec(selectany) DWORD g_hookAudioArgument1;
using AimStuff::ApplyLocalAim;
using AimStuff::ApplyLocalCamera;
using AimStuff::ApplyLocalSkills;
using AimStuff::ApplyPlayerAim;
using AimStuff::ApplyPlayerCamera;
using AimStuff::ApplyPlayerSkills;
using AimStuff::GetPlayerCameraMode;
using AimStuff::UpdateAim;
using AimStuff::UpdateCamera;
using AimStuff::UpdateLocalSkills;
using KeyStuff::ApplyLocalKeys;
using KeyStuff::ApplyPlayerKeys;
using KeyStuff::GetInternalKeys;
using KeyStuff::UpdateKeys;
// Raw entry ABI: weapon ECX=ped; ped control ECX=this, [ESP+4]=ped;
// vehicle ECX=vehicle. Vehicle control preserves PUSHAD registers.
// 0x0018f4ac
__declspec(selectany) BYTE g_hookSavedPlayer;
// 0x0018f4b4
__declspec(selectany) BYTE g_hookPlayerIndex;
// 0x0018f4c0
__declspec(selectany) DWORD g_hookPedControlThis;
// 0x0018f51c
__declspec(selectany) DWORD g_hookWeaponResult;
// 0x0018f520
__declspec(selectany) DWORD g_hookRestoreSkills;
// 0x0018f524
__declspec(selectany) DWORD g_hookLocalPedControl;
// 0x0018f528
__declspec(selectany) DWORD g_hookRestoreKeys;
// 0x0018ea58
__declspec(selectany) BYTE g_hookSavedCameraMode;
// 0x0018e5c8
__declspec(selectany) WORD g_hookSavedCameraModeWord;
// 0x0018e810
__declspec(selectany) DWORD g_hookVehicleProcess;
// 0x0018e8d0
__declspec(selectany) DWORD g_hookControlVehicle;
// 0x0018ea54
__declspec(selectany) DWORD g_hookVehicleVtable;
// 0x0018e934
__declspec(selectany) DWORD g_hookVehicleKeys;
// 0x0018e938
__declspec(selectany) BYTE g_hookVehicleStatus;
// 0x0018eb20
__declspec(selectany) DWORD g_hookVehicleLean;
// 0x0018e8cc
__declspec(selectany) DWORD g_hookVehicleLeanTarget;
// 0x0018f690
__declspec(selectany) DWORD g_hookContactThis;
// 0x0018f694
__declspec(selectany) DWORD g_hookContactOther;
// 0x0018f698
__declspec(selectany) DWORD g_hookContactReturn;
// 0x0018f69c
__declspec(selectany) DWORD g_hookSirenVehicle;
// 0x0018f6a0
__declspec(selectany) BYTE g_hookSirenResult;
// 0x0018f6a4
__declspec(selectany) DWORD g_hookSirenOnce;
// 0x0018f63c
__declspec(selectany) DWORD g_hookPedQueryThis;
// 0x0018f640
__declspec(selectany) DWORD g_hookPedQueryPed;
// 0x0018e81c
__declspec(selectany) CVehicle* g_hookEnterVehicle;
// Observed first four DWORDs only, not a complete native allocation layout.
struct GameDamageResponsePrefix
{
    void* entity;
    float damage;
    DWORD bodyPart, weapon;
};
// 0x0018e7f8
__declspec(selectany) DWORD g_hookPickupBackend;
// 0x0018e5cc
__declspec(selectany) DWORD g_hookMenuTextResult;
// 0x0018f5a8
__declspec(selectany) CVector g_hookPassengerCameraPosition;
// 0x0018e580
__declspec(selectany) DWORD g_hookTrailerBackend;
// 0x0018e7fc
__declspec(selectany) CVehiclePool* g_hookTrailerPool;
// 0x0018e7f0
__declspec(selectany) WORD g_hookTrailerId;
// 0x0018f5e0
__declspec(selectany) CVehicle* g_hookTrailerVehicle;
// 0x0018f600
__declspec(selectany) DWORD g_hookObjectSavedStack;
// 0x0018f5f8
__declspec(selectany) DWORD g_hookObjectBackend;
// 0x0018f604
__declspec(selectany) DWORD g_hookObjectResult;
// 0x0018f5fc
__declspec(selectany) CObject* g_hookObjectRotationWrapper;
// 0x0018f614
__declspec(selectany) CObjectPool* g_hookObjectDrawPool;
// 0x0018f618
__declspec(selectany) DWORD g_hookObjectDrawBackend;
// 0x0018f578
__declspec(selectany) CObject* g_hookObjectDrawWrapper;
// 0x0018f580
__declspec(selectany) DWORD g_hookMaterialReturn;
// 0x0018f574
__declspec(selectany) DWORD g_hookMaterialBackend;
// 0x0018f57c
__declspec(selectany) CPlayerPool* g_hookMaterialPlayerPool;
// 0x0018f5a4
__declspec(selectany) DWORD g_hookSurfingIndex;
// 0x0018e7f4
__declspec(selectany) CRemotePlayer* g_hookSurfingRemote;
// 0x0018eac0
__declspec(selectany) GameEntityCollisionShape g_hookCollisionFirst;
// 0x0018e56c
__declspec(selectany) GameEntityCollisionShape g_hookCollisionSecond;
// 0x0018f68c
__declspec(selectany) BYTE g_hookCollisionResult;
// 0x0011e508
extern __declspec(selectany) const float g_hookCollisionBoundHigh = 3000.0f;
// 0x0018f4d0
__declspec(selectany) DWORD g_hookGate18F4D0;
// 0x0018eb2c
__declspec(selectany) DWORD g_hookRandomReturn;
// 0x0018e8b8
__declspec(selectany) DWORD g_hookRecordReturn18E8B8;
// 0x0018f5c8
__declspec(selectany) DWORD g_hookRecordEcx18F5C8;
// 0x0018e540
__declspec(selectany) DWORD g_hookCapture0018E540;
// 0x0018e544
__declspec(selectany) DWORD g_hookCapture0018E544;
// 0x0018e564
__declspec(selectany) DWORD g_hookCapture0018E564;
// 0x0018e588
__declspec(selectany) DWORD g_hookCapture0018E588;
// 0x0018e58c
__declspec(selectany) DWORD g_hookCapture0018E58C;
// 0x0018e5c4
__declspec(selectany) DWORD g_hookCapture0018E5C4;
// 0x0018e5d8
__declspec(selectany) DWORD g_hookCapture0018E5D8;
// 0x0018e800
__declspec(selectany) CVector g_hookAimRayTarget;
// 0x0018e814
__declspec(selectany) DWORD g_hookCapture0018E814;
// 0x0018e818
__declspec(selectany) DWORD g_hookCapture0018E818;
// 0x0018e86c
__declspec(selectany) DWORD g_hookCapture0018E86C;
// 0x0018e874
__declspec(selectany) DWORD g_hookCapture0018E874;
// 0x0018e8c8
__declspec(selectany) DWORD g_hookCapture0018E8C8;
// 0x0018e8d4
__declspec(selectany) DWORD g_hookCapture0018E8D4;
// 0x0018e924
__declspec(selectany) DWORD g_hookCapture0018E924;
// 0x0018e928
__declspec(selectany) DWORD g_hookCapture0018E928;
// 0x0018ea40
__declspec(selectany) CVector g_hookAimRayOrigin;
// 0x0018eaa0
__declspec(selectany) DWORD g_hookCapture0018EAA0;
// 0x0018eaa4
__declspec(selectany) DWORD g_hookCapture0018EAA4;
// 0x0018eaa8
__declspec(selectany) DWORD g_hookCapture0018EAA8;
// 0x0018eab0
__declspec(selectany) DWORD g_hookCapture0018EAB0;
// 0x0018eb1c
__declspec(selectany) DWORD g_hookCapture0018EB1C;
// 0x0018eb70
__declspec(selectany) DWORD g_hookCapture0018EB70;
// 0x0018eb78
__declspec(selectany) DWORD g_hookCapture0018EB78;
// 0x0018eb8c
__declspec(selectany) DWORD g_hookCapture0018EB8C;
// 0x0018f33c
__declspec(selectany) DWORD g_hookCapture0018F33C;
// 0x0018f340
__declspec(selectany) DWORD g_hookCapture0018F340;
// 0x0018f34c
__declspec(selectany) DWORD g_hookCapture0018F34C;
// 0x0018f350
__declspec(selectany) DWORD g_hookCapture0018F350;
// 0x0018f354
__declspec(selectany) DWORD g_hookCapture0018F354;
// 0x0018f360
__declspec(selectany) DWORD g_hookCapture0018F360;
// 0x0018f368
__declspec(selectany) DWORD g_hookCapture0018F368;
// 0x0018f37c
__declspec(selectany) DWORD g_hookCapture0018F37C;
// 0x0018f558
__declspec(selectany) DWORD g_hookCapture0018F558;
// 0x0018f55c
__declspec(selectany) DWORD g_hookCapture0018F55C;
// 0x0018f594
__declspec(selectany) DWORD g_hookCapture0018F594;
// 0x0018f598
__declspec(selectany) DWORD g_hookCapture0018F598;
// 0x0018f59c
__declspec(selectany) DWORD g_hookCapture0018F59C;
// 0x0018f5a0
__declspec(selectany) DWORD g_hookCapture0018F5A0;
// 0x0018f5e4
__declspec(selectany) DWORD g_hookCapture0018F5E4;
// 0x0018f658
__declspec(selectany) DWORD g_hookCapture0018F658;
// 0x0018f65c
__declspec(selectany) DWORD g_hookCapture0018F65C;
// 0x0018f660
__declspec(selectany) DWORD g_hookCapture0018F660;
// Additional native control/camera/patch callbacks and their shared aggregates.
// 0x0018e878
__declspec(selectany) CMatrix g_hookAimOffsetMatrix;
// 0x0018ead8
__declspec(selectany) CMatrix g_hookMountedMatrix;
// 0x0018e548
__declspec(selectany) DWORD g_hookCapture0018E548;
// 0x0018e54c
__declspec(selectany) DWORD g_hookCapture0018E54C;
// 0x0018e7e4
__declspec(selectany) DWORD g_hookCapture0018E7E4;
// 0x0018e7e8
__declspec(selectany) DWORD g_hookCapture0018E7E8;
// 0x0018e7ec
__declspec(selectany) DWORD g_hookCapture0018E7EC;
// 0x0018e80c
__declspec(selectany) DWORD g_hookCapture0018E80C;
// 0x0018e92c
__declspec(selectany) DWORD g_hookCapture0018E92C;
// 0x0018eaac
__declspec(selectany) DWORD g_hookCapture0018EAAC;
// 0x0018eb74
__declspec(selectany) DWORD g_hookCapture0018EB74;
// 0x0018f338
__declspec(selectany) DWORD g_hookCapture0018F338;
// 0x0018f344
__declspec(selectany) DWORD g_hookCapture0018F344;
// 0x0018f348
__declspec(selectany) DWORD g_hookCapture0018F348;
// 0x0018f358
__declspec(selectany) DWORD g_hookCapture0018F358;
// 0x0018f35c
__declspec(selectany) DWORD g_hookCapture0018F35C;
// 0x0018f364
__declspec(selectany) DWORD g_hookCapture0018F364;
// 0x0018f380
__declspec(selectany) DWORD g_hookCapture0018F380;
// 0x0018f48c
__declspec(selectany) DWORD g_hookCapture0018F48C;
// 0x0018f490
__declspec(selectany) DWORD g_hookCapture0018F490;
// 0x0018f608
__declspec(selectany) DWORD g_hookCapture0018F608;
// 0x0018f60c
__declspec(selectany) DWORD g_hookCapture0018F60C;
// 0x0018f610
__declspec(selectany) DWORD g_hookCapture0018F610;
// 0x002aca50
__declspec(selectany) DWORD g_clientPreviousRenderState;
// 0x002aca54
__declspec(selectany) DWORD g_clientRenderCaller;
// 0x002aca58
__declspec(selectany) DWORD g_clientRenderState;
// 0x002aca5c
__declspec(selectany) DWORD g_clientRenderValue;
// 0x0018f4a8
__declspec(selectany) DWORD g_hookIgnoreNextExit;
// 0x0018e550
__declspec(selectany) DWORD g_hookExitTask;
// 0x0018e5d4
__declspec(selectany) CVehiclePool* g_hookEventVehiclePool;
// 0x0018e568
__declspec(selectany) WORD g_hookEventVehicleId;
// 0x0018e868
__declspec(selectany) CVehicle* g_hookExitVehicle;
// 0x0018eb18
__declspec(selectany) CLocalPlayer* g_hookEventLocalPlayer;
// 0x0018eb30
__declspec(selectany) CMatrix g_hookExitMatrix;
// 0x0011c65c
extern __declspec(selectany) const float g_hookTrainExitOffset = 2.5f;
// 0x0018e5bc
__declspec(selectany) DWORD g_hookQuitDeadline;
// 0x0018f538
__declspec(selectany) DWORD g_hookDamageResponse;
// 0x0018f53c
__declspec(selectany) DWORD g_hookDamagePed;
// 0x0018e8c0
__declspec(selectany) DWORD g_hookPedControlField540;
// 0x0018f378
__declspec(selectany) CPlayerPool* g_hookFaultPlayerPool;
// 0x0018e824
__declspec(selectany) CRemotePlayer* g_hookFaultRemotePlayer;
// 0x0018f564
__declspec(selectany) void* g_devicePlateTexture;
// 0x0018f388
__declspec(selectany) char g_gameFrameNodeError[256];
// 0x0018f6b4
__declspec(selectany) bool g_gameCustomStreamRead;
// 0x0018f6b8
__declspec(selectany) void* g_gameStreamBuffer;

// 0x000a21f0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_000a21f0(const BYTE* object)
{
    return **(const BYTE* const*)(object + 0x3d5);
}

// Yield before entering the original game update routine.
// 0x000a2200
__declspec(naked) void GameHook_000a2200()
{
    // clang-format off
    __asm { push 1
        call dword ptr [Sleep]
        mov edx,0x561a80
        jmp edx }
    // clang-format on
}

// 0x000a2210
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
__declspec(naked) void OfficialUnused_000a2210()
{
    // clang-format off
    __asm { add esp,0x190
        ret }
    // clang-format on
}

// The comparison and repeated division retain x87 precision until the final
// float store. A rounded float ratio changes the native 16:10 boundary.
// 0x000a2220
void GamePrepareHudDraw()
{
    g_hookHudScaleX = *(DWORD*)0x859520;
    g_hookHudScaleY = *(DWORD*)0x859524;
    BYTE enabled = g_hookHudAspectFix;
    g_hookHudWidth = (float)g_pGame->GetScreenWidth();
    g_hookHudHeight = (float)g_pGame->GetScreenHeight();
    if (enabled)
    {
        if (g_hookHudWidth / g_hookHudHeight >= g_hookHudAspectThreshold)
        {
            *(float*)0x859524 = 0.00242f;
            *(float*)0x859520 = g_hookHudScaleNumerator / (g_hookHudWidth / g_hookHudHeight);
        }
    }
}

// 0x000a22a0
void GameRestoreHudDraw()
{
    *(DWORD*)0x859520 = g_hookHudScaleX;
    *(DWORD*)0x859524 = g_hookHudScaleY;
}

// 0x000a22c0
__declspec(naked) void GameHook_000a22c0()
{
    __asm pushad
    GamePrepareHudDraw();
    // clang-format off
    __asm {
        popad
        mov edx,0x58a330
        call edx
        pushad
    }
    // clang-format on
    GameRestoreHudDraw();
    __asm popad
    __asm ret
}

// Raw GTA entry ABIs: preserve live registers and native CALL/JMP/RET behavior.
// 0x000a22f0
__declspec(naked) void GameHook_000a22f0()
{
    // clang-format off
    __asm {
        pushad
        mov ecx,g_pGame
        test ecx,ecx
        mov g_hookCameraHudPrepared,0
        jz draw
        call CGame::GetPlayerPed
        test eax,eax
        jz draw
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        mov al,[eax+0x2b0]
        test al,al
        jnz player_mode
        call AimStuff::GetCameraMode
        jmp check_mode
    player_mode:
        push eax
        call AimStuff::GetPlayerCameraMode
    check_mode:
        cmp al,0x35
        jne draw
        call GamePrepareHudDraw
        mov g_hookCameraHudPrepared,1
    draw:
        popad
        mov edx,0x58e020
        call edx
        pushad
        mov al,g_hookCameraHudPrepared
        test al,al
        jz finish
    }
    *(DWORD*)0x859520 = g_hookHudScaleX;
    *(DWORD*)0x859524 = g_hookHudScaleY;
    __asm {
        mov g_hookCameraHudPrepared,0
    finish:
        popad
        ret
    }
    // clang-format on
}

// 0x000a2370
__declspec(naked) void GameHook_000a2370()
{
    // clang-format off
    __asm {
        mov edx,0x563430
        call edx
        pushad
        mov eax,g_pNetGame
        test eax,eax
        jz finish
        mov eax,[eax+0x3de]
        mov ecx,[eax+8]
        test ecx,ecx
        jz finish
        call CPlayerPool::Native013840
    finish:
        popad
        ret
    }
    // clang-format on
}

// 0x000a23a0
__declspec(naked) void GameHook_000a23a0()
{
    // clang-format off
    __asm {
        pushad
        cmp g_pGame,0
        je continue_game
        mov ecx,g_pGame
        call CGame::GetCamera
        mov ecx,eax
        call CCamera::SetToOwner
    continue_game:
        popad
        mov eax,0x52b730
        jmp eax
    }
    // clang-format on
}

// 0x000a23d0
void GameHook_000a23d0()
{
    if (g_pGame)
        g_pGame->ProcessFrameLimiter();
    if (g_pNetGame)
    {
        CObjectPool* objects = *(CObjectPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x14);
        if (objects)
        {
            __try
            {
                ((CNetGame*)g_pNetGame)->GetObjectPool()->Process();
            }
            __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s003"))
            {}
        }
    }
    if (g_debugScriptObjects)
    {
        __try
        {
            g_debugScriptObjects->Process();
        }
        __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s003d"))
        {}
    }
    if (g_pNetGame)
    {
        CVehiclePool* vehicles = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
        if (vehicles)
            vehicles->ConstructLicensePlates();
    }
    if (g_pNetGame)
    {
        CObjectPool* objects = *(CObjectPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x14);
        if (objects)
            objects->ConstructMaterials();
    }
    if (g_pChat)
        g_pChat->RenderToSurface();
    __try
    {
        // clang-format off
        __asm mov edx, 0x53bee0
        __asm call edx
        // clang-format on
    }
    __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s007"))
    {}
    if (g_pNetGame)
    {
        CTextDrawPool* textdraws = *(CTextDrawPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x20);
        if (textdraws)
            textdraws->Native01E330();
    }
}

// 0x000a2530
void GameRunPedControlBackend()
{
    __try
    {
        // GTA SA thiscall backend, ECX=the current saved ped.
        // clang-format off
        __asm {
            mov ecx, g_hookCameraPed
            mov edx, 0x60ea90
            call edx
        }
        // clang-format on
    }
    __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "playerped"))
    {
        if (*g_clientCrashPedContext && g_pNetGame)
        {
            g_hookFaultPlayerPool = *(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8);
            if (g_hookFaultPlayerPool)
            {
                g_hookFaultPlayerId = g_hookFaultPlayerPool->Find((void*)g_hookCameraPed);
                if (g_hookFaultPlayerId != 0xffff)
                {
                    g_hookFaultRemotePlayer = g_hookFaultPlayerPool->GetPlayer(g_hookFaultPlayerId);
                    if (g_hookFaultRemotePlayer)
                        g_hookFaultRemotePlayer->Remove();
                    if (g_pChat)
                        g_pChat->AddDebugMessage("Removed player %u due to error.", g_hookFaultPlayerId);
                }
            }
        }
    }
}

// 0x000a2630
__declspec(naked) void GameDisablePedControlCalls()
{
    // clang-format off
    __asm {
        mov eax, 0x90909090
        mov ecx, 0x6884c4
        mov dword ptr [ecx], eax
        mov word ptr [ecx + 4], ax
        mov edx, eax
        mov eax, 0x688200
        mov dword ptr [eax], edx
        mov word ptr [eax + 4], dx
        ret
    }
    // clang-format on
}

// 0x000a2650
__declspec(naked) void GameRestorePedControlCalls()
{
    // clang-format off
    __asm {
        mov ecx, dword ptr [g_hookPedRestoreA]
        mov eax, 0x6884c4
        mov dword ptr [eax], ecx
        mov dx, word ptr [g_hookPedRestoreA+4]
        mov word ptr [eax + 4], dx
        mov ecx, dword ptr [g_hookPedRestoreB]
        mov eax, 0x688200
        mov dword ptr [eax], ecx
        mov dx, word ptr [g_hookPedRestoreB+4]
        mov word ptr [eax + 4], dx
        ret
    }
    // clang-format on
}

// 0x000a2690
void GameDisablePedRemoteCall()
{
    // GTA SA virtual address: five-byte call site; page remains writable.
    UnFuck((void*)0x5e92f4, 5);
    memset((void*)0x5e92f4, 0x90, 5);
}

// 0x000a26b0
void GameRestorePedRemoteCall()
{
    // Native restore does not call VirtualProtect or flush the instruction cache.
    memcpy((void*)0x5e92f4, g_hookPedRemoteRestore, 5);
}

// Raw entry: ECX=GTA ped; the body runs between PUSHAD and POPAD.
// 0x000a26d0
__declspec(naked) void GameHook_000a26d0()
{
    _asm mov g_hookCameraPed, ecx
    _asm pushad

    g_hookCollisionPed = g_hookCameraPed;
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex((void*)g_hookCameraPed);
    if (g_hookCameraPed && g_hookPlayerIndex && !g_hookSavedPlayer)
    {
        KeyStuff::UpdateKeys();
        KeyStuff::ApplyPlayerKeys(g_hookPlayerIndex);
        g_hookSavedCameraMode = *g_aimInternalCameraMode;
        *g_aimInternalCameraMode = AimStuff::GetPlayerCameraMode(g_hookPlayerIndex);
        g_hookSavedCameraModeWord = *g_hookCameraModeWord;
        *g_hookCameraModeWord = AimStuff::GetPlayerCameraMode(g_hookPlayerIndex);
        if (*g_hookCameraModeWord == 4)
            *g_hookCameraModeWord = 0;
        AimStuff::UpdateCamera();
        AimStuff::ApplyPlayerCamera(g_hookPlayerIndex);
        AimStuff::UpdateAim();
        AimStuff::ApplyPlayerAim(g_hookPlayerIndex);
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(g_hookPlayerIndex);
        *g_clientCrashPedContext = g_hookPlayerIndex;
        g_hookPedControlField540 = *(DWORD*)(g_hookCollisionPed + 0x540);
        UnFuck((void*)0x5e92f4, 5);
        memset((void*)0x5e92f4, 0x90, 5);
        GameRunPedControlBackend();
        memcpy((void*)0x5e92f4, g_hookPedRemoteRestore, 5);
        AimStuff::ApplyLocalSkills();
        *g_aimInternalCameraMode = g_hookSavedCameraMode;
        *g_hookCameraModeWord = g_hookSavedCameraModeWord;
        AimStuff::ApplyLocalCamera();
        *g_clientCrashPedContext = 0;
        KeyStuff::ApplyLocalKeys();
        AimStuff::ApplyLocalAim();
    }
    else
    {
        if (g_pNetGame && *(DWORD*)(*(BYTE**)(*(BYTE**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8) + 0x1e) + 0xf4))
        {
            BYTE* settings = *(BYTE**)((BYTE*)g_pNetGame + 0x3d5);
            if (g_pGame->GetPlayerPed()->HasExceededWorldBoundries(*(float*)(settings + 5), *(float*)(settings + 9), *(float*)(settings + 0xd), *(float*)(settings + 0x11)) && !g_pGame->GetCurrentInterior() &&
                !(*(DWORD*)(g_hookCollisionPed + 0x46c) & 0x100) && (*(DWORD*)(g_hookCollisionPed + 0x46c) & 3))
            {
                g_hookVehicleKeys = (DWORD)KeyStuff::GetInternalKeys();
                *(WORD*)(g_hookVehicleKeys + 0x1c) = 0xff;
                *(WORD*)(g_hookVehicleKeys + 0x4c) = 0;
            }
        }
        if (g_pGame->GetPlayerPed())
        {
            if (g_pGame->GetPlayerPed()->unknown2f7)
            {
                g_hookVehicleKeys = (DWORD)KeyStuff::GetInternalKeys();
                *(WORD*)(g_hookVehicleKeys + 0x24) = 0;
                *(WORD*)(g_hookVehicleKeys + 0x54) = 0;
            }
            if (g_pGame->GetPlayerPed()->unknown2f6)
            {
                g_hookVehicleKeys = (DWORD)KeyStuff::GetInternalKeys();
                *(WORD*)(g_hookVehicleKeys + 0x1c) = 0;
                *(WORD*)(g_hookVehicleKeys + 0x4c) = 0;
            }
            if (g_pGame->GetPlayerPed()->unknown2f8)
            {
                g_hookVehicleKeys = (DWORD)KeyStuff::GetInternalKeys();
                *(WORD*)(g_hookVehicleKeys + 0x20) = 0;
                *(WORD*)(g_hookVehicleKeys + 0x50) = 0;
            }
        }
        memcpy((void*)0x6884c4, g_hookPedRestoreA, 6);
        memcpy((void*)0x688200, g_hookPedRestoreB, 6);
        _asm mov ecx, g_hookCameraPed
        _asm mov edx, 0x60ea90
        _asm call edx
        memset((void*)0x6884c4, 0x90, 6);
        memset((void*)0x688200, 0x90, 6);
    }

    _asm popad
    _asm ret
}

// 0x000a29d0
__declspec(naked) void GameHook_000a29d0()
{
    // clang-format off
    __asm {
        mov g_hookCameraPed,ecx
        pushad
        mov ecx,g_hookCameraPed
        mov edx,ecx
        mov g_hookCollisionPed,edx
        mov eax,[ecx+0x40]
        xor ebx,ebx
        test eax,0x40000
        jz save
        test eax,0x800000
        jz save
        test eax,0x200000
        jz save
        mov [ecx+0x44],ebx
        mov eax,g_hookCollisionPed
        mov [eax+0x48],ebx
        mov edx,g_hookCollisionPed
    save:
        mov esi,[edx+0x14]
        cmp esi,ebx
        jz original
        mov ecx,16
        mov edi,offset g_hookSavedMatrix
        rep movsd
        mov ecx,[edx+0x44]
        mov g_hookSavedSpeed[0],ecx
        mov eax,[edx+0x48]
        mov g_hookSavedSpeed[4],eax
        mov ecx,[edx+0x4c]
        mov g_hookSavedSpeed[8],ecx
    original:
        mov ecx,g_hookCameraPed
        mov edx,0x5ddbf0
        call edx
        mov ecx,g_hookCollisionPed
        mov eax,[ecx+0x40]
        test eax,0x40000
        jz done
        test eax,0x800000
        jz done
        test eax,0x200000
        jz done
        mov eax,[ecx+0x14]
        cmp eax,ebx
        jz zero_speed
        mov edx,g_hookSavedMatrix[48]
        mov [eax+0x30],edx
        mov eax,g_hookCollisionPed
        mov ecx,[eax+0x14]
        mov edx,g_hookSavedMatrix[52]
        mov [ecx+0x34],edx
        mov eax,g_hookCollisionPed
        mov ecx,[eax+0x14]
        mov edx,g_hookSavedMatrix[56]
        mov [ecx+0x38],edx
        mov ecx,g_hookCollisionPed
    zero_speed:
        mov [ecx+0x44],ebx
        mov eax,g_hookCollisionPed
        mov [eax+0x48],ebx
    done:
        popad
        ret
    }
    // clang-format on
}

// 0x000a2ab0
__declspec(naked) void GameHook_000a2ab0()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCameraPed],ecx
        mov eax,[g_hookCameraPed]
        mov ecx,dword ptr [g_clientCrashPedContext]
        mov [g_hookCollisionPed],eax
        mov dl,byte ptr [ecx]
        push eax
        mov byte ptr [g_hookSavedPlayer],dl
        call GameFindPlayerPedIndex
        mov ecx,dword ptr [g_hookCameraPed]
        test ecx,ecx
        mov [g_hookPlayerIndex],al
        jz branch_100a2b0c
        test al,al
        jz branch_100a2b0c
        mov al,[g_hookSavedPlayer]
        test al,al
        jnz branch_100a2b0c
        call UpdateLocalSkills
        movzx eax,byte ptr [g_hookPlayerIndex]
        push eax
        call ApplyPlayerSkills
        mov dword ptr [g_hookRestoreSkills],0x1
    branch_100a2b0c:
        mov ecx,dword ptr [g_hookCameraPed]
        movsx eax,byte ptr [ecx + 0x718]
        imul eax,eax,0x1c
        mov eax,dword ptr [eax + ecx*0x1 + 0x5a0]
        push eax
        mov edx,0x5e3b60
        call edx
        mov [g_hookWeaponResult],eax
        mov eax,[g_hookRestoreSkills]
        test eax,eax
        jz branch_100a2b48
        call ApplyLocalSkills
        mov dword ptr [g_hookRestoreSkills],0x0
    branch_100a2b48:
        mov eax,[g_hookWeaponResult]
        ret
    }
    // clang-format on
}

// 0x000a2b50
__declspec(naked) void GameHook_000a2b50()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookPedControlThis],ecx
        mov eax,dword ptr [esp + 0x4]
        mov [g_hookCameraPed],eax
        mov eax,[g_clientCrashPedContext]
        mov edx,dword ptr [g_hookCameraPed]
        mov cl,byte ptr [eax]
        push edx
        mov byte ptr [g_hookSavedPlayer],cl
        call GameFindPlayerPedIndex
        mov ecx,dword ptr [g_hookCameraPed]
        test ecx,ecx
        mov [g_hookPlayerIndex],al
        jz branch_100a2ca4
        test al,al
        jz branch_100a2ca4
        mov al,[g_hookSavedPlayer]
        test al,al
        jnz branch_100a2ca4
        call UpdateKeys
        movzx eax,byte ptr [g_hookPlayerIndex]
        push eax
        call ApplyPlayerKeys
        mov ecx,dword ptr [g_aimInternalCameraMode]
        mov dl,byte ptr [ecx]
        xor eax,eax
        mov al,[g_hookPlayerIndex]
        add esp,0x4
        mov byte ptr [g_hookSavedCameraMode],dl
        push eax
        call GetPlayerCameraMode
        mov ecx,dword ptr [g_aimInternalCameraMode]
        mov byte ptr [ecx],al
        mov edx,dword ptr [g_hookCameraModeWord]
        mov ax,word ptr [edx]
        xor ecx,ecx
        mov cl,byte ptr [g_hookPlayerIndex]
        mov [g_hookSavedCameraModeWord],ax
        push ecx
        call GetPlayerCameraMode
        movzx dx,al
        mov eax,[g_hookCameraModeWord]
        mov word ptr [eax],dx
        mov eax,[g_hookCameraModeWord]
        cmp word ptr [eax],0x4
        jnz branch_100a2c11
        mov word ptr [eax],0x0
    branch_100a2c11:
        call UpdateCamera
        xor ecx,ecx
        mov cl,byte ptr [g_hookPlayerIndex]
        push ecx
        call ApplyPlayerCamera
        call UpdateAim
        movzx edx,byte ptr [g_hookPlayerIndex]
        push edx
        call ApplyPlayerAim
        call UpdateLocalSkills
        movzx eax,byte ptr [g_hookPlayerIndex]
        push eax
        call ApplyPlayerSkills
        mov ecx,dword ptr [g_clientCrashPedContext]
        mov dl,byte ptr [g_hookPlayerIndex]
        mov byte ptr [ecx],dl
        mov ecx,dword ptr [g_hookPedControlThis]
        push dword ptr [g_hookCameraPed]
        mov eax,0x624ed0
        call eax
        mov al,[g_hookSavedCameraMode]
        mov ecx,dword ptr [g_aimInternalCameraMode]
        mov byte ptr [ecx],al
        mov dx,word ptr [g_hookSavedCameraModeWord]
        mov eax,[g_hookCameraModeWord]
        mov word ptr [eax],dx
        call ApplyLocalSkills
        call ApplyLocalCamera
        mov ecx,dword ptr [g_clientCrashPedContext]
        mov byte ptr [ecx],0x0
        call ApplyLocalAim
        call ApplyLocalKeys
        jmp branch_100a2ccb
    branch_100a2ca4:
        mov dword ptr [g_hookLocalPedControl],0x1
        mov ecx,dword ptr [g_hookPedControlThis]
        push dword ptr [g_hookCameraPed]
        mov eax,0x624ed0
        call eax
        mov dword ptr [g_hookLocalPedControl],0x0
    branch_100a2ccb:
        ret 0x4
    }
    // clang-format on
}

// 0x000a2cd0
__declspec(naked) void GameHook_000a2cd0()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookPedControlThis], ecx
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCameraPed], eax
    }
    UnFuck((void*)0x858ef0, 4);
    g_hookCapture0018E588 = *(DWORD*)0x858ef0;
    *(float*)0x858ef0 = 2.0f;
    __asm {
        mov ecx, dword ptr [g_hookPedControlThis]
        push dword ptr [g_hookCameraPed]
        mov eax, 0x62a380
        call eax
        mov dword ptr [g_hookCapture0018F37C], eax
    }
    *(DWORD*)0x858ef0 = g_hookCapture0018E588;
    __asm {
        mov eax, dword ptr [g_hookCapture0018F37C]
        ret 4
    }
    // clang-format on
}

// 0x000a2d30
__declspec(naked) void GameHook_000a2d30()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCapture0018F48C], ecx
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCameraPed], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018E548], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018F364], eax
        mov eax, dword ptr [g_clientCrashPedContext]
        mov edx, dword ptr [g_hookCameraPed]
        mov cl, byte ptr [eax]
        push edx
        mov byte ptr [g_hookSavedPlayer], cl
        call GameFindPlayerPedIndex
        mov ecx, dword ptr [g_hookCameraPed]
        test ecx, ecx
        mov byte ptr [g_hookPlayerIndex], al
        je context_a2dbe
        test al, al
        je context_a2dbe
        mov al, byte ptr [g_hookSavedPlayer]
        test al, al
        jne context_a2dbe
        call AimStuff::UpdateLocalSkills
        movzx eax, byte ptr [g_hookPlayerIndex]
        push eax
        call AimStuff::ApplyPlayerSkills
        push dword ptr [g_hookCapture0018F364]
        push dword ptr [g_hookCapture0018E548]
        push dword ptr [g_hookCameraPed]
        mov ecx, dword ptr [g_hookCapture0018F48C]
        mov edx, 0x6857e0
        call edx
        call AimStuff::ApplyLocalSkills
        jmp context_a2ddd
    context_a2dbe:
        push dword ptr [g_hookCapture0018F364]
        push dword ptr [g_hookCapture0018E548]
        push dword ptr [g_hookCameraPed]
        mov ecx, dword ptr [g_hookCapture0018F48C]
        mov edx, 0x6857e0
        call edx
    context_a2ddd:
        ret 0xc
    }
    // clang-format on
}

// 0x000a2de0
__declspec(naked) void GameHook_000a2de0()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCameraPed], eax
        mov dword ptr [g_hookCapture0018F48C], ecx
        mov eax, dword ptr [g_clientCrashPedContext]
        mov edx, dword ptr [g_hookCameraPed]
        mov cl, byte ptr [eax]
        push edx
        mov byte ptr [g_hookSavedPlayer], cl
        call GameFindPlayerPedIndex
        mov ecx, dword ptr [g_hookCameraPed]
        test ecx, ecx
        mov byte ptr [g_hookPlayerIndex], al
        je context_a2e50
        test al, al
        je context_a2e50
        mov al, byte ptr [g_hookSavedPlayer]
        test al, al
        jne context_a2e50
        call AimStuff::UpdateLocalSkills
        movzx eax, byte ptr [g_hookPlayerIndex]
        push eax
        call AimStuff::ApplyPlayerSkills
        push dword ptr [g_hookCameraPed]
        mov ecx, dword ptr [g_hookCapture0018F48C]
        mov edx, 0x688810
        call edx
        call AimStuff::ApplyLocalSkills
        jmp context_a2e63
    context_a2e50:
        push dword ptr [g_hookCameraPed]
        mov ecx, dword ptr [g_hookCapture0018F48C]
        mov edx, 0x688810
        call edx
    context_a2e63:
        ret 4
    }
    // clang-format on
}

#pragma pack(push, 1)
// GTA SA vehicle fields the control hook reads and writes.
struct ControlDriver
{
    BYTE unknown00[0x598];
    DWORD type;
};
struct ControlVehicle
{
    DWORD vtable;
    BYTE unknown04[0x10];
    CMatrix* matrix;
    BYTE unknown18[0x1e];
    BYTE status;
    BYTE unknown37[0xd];
    CVector speed;
    BYTE unknown50[0x3d8];
    BYTE flags428;
    BYTE unknown429[0x37];
    ControlDriver* driver;
    BYTE unknown464[0x1e4];
    float lean, leanTarget;
};
#pragma pack(pop)
#define CONTROL_VEHICLE ((ControlVehicle*)g_hookControlVehicle)

// 0x000a2e70
__declspec(naked) void GameHook_000a2e70()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookControlVehicle],ecx
        mov eax,dword ptr [ecx]
        mov [g_hookVehicleVtable],eax
        pushad
    }
    // clang-format on
    if (g_hookVehicleVtable == 0x871120)
        g_hookVehicleProcess = 0x6b1880;
    else if (g_hookVehicleVtable == 0x8721a0)
        g_hookVehicleProcess = 0x6f1770;
    else if (g_hookVehicleVtable == 0x871360)
        g_hookVehicleProcess = 0x6b9250;
    else if (g_hookVehicleVtable == 0x871948)
        g_hookVehicleProcess = 0x6c9260;
    else if (g_hookVehicleVtable == 0x871680)
        g_hookVehicleProcess = 0x6c7050;
    else if (g_hookVehicleVtable == 0x871528)
        g_hookVehicleProcess = 0x6bfa30;
    else if (g_hookVehicleVtable == 0x8717d8)
        g_hookVehicleProcess = 0x6c8250;
    else if (g_hookVehicleVtable == 0x871ae8)
        g_hookVehicleProcess = 0x6cdcc0;
    else if (g_hookVehicleVtable == 0x872370)
        g_hookVehicleProcess = 0x6f86a0;
    else if (g_hookVehicleVtable == 0x871c28)
        g_hookVehicleProcess = 0x6ced20;
    g_hookSavedPlayer = *(BYTE*)0xb7cd74;
    if (CONTROL_VEHICLE->driver && CONTROL_VEHICLE->driver->type == 0 && CONTROL_VEHICLE->driver != GameFindLocalPed() && !g_hookSavedPlayer)
    {
        g_hookPlayerIndex = GameFindPlayerPedIndex(CONTROL_VEHICLE->driver);
        UpdateKeys();
        ApplyPlayerKeys(g_hookPlayerIndex);
        g_hookSavedCameraMode = *g_aimInternalCameraMode;
        *g_aimInternalCameraMode = GetPlayerCameraMode(g_hookPlayerIndex);
        g_hookSavedCameraModeWord = *g_hookCameraModeWord;
        *g_hookCameraModeWord = GetPlayerCameraMode(g_hookPlayerIndex);
        if (*g_hookCameraModeWord == 4)
            *g_hookCameraModeWord = 0;
        UpdateAim();
        ApplyPlayerAim(g_hookPlayerIndex);
        if (!(CONTROL_VEHICLE->flags428 & 0x10))
        {
            if (g_hookVehicleVtable == 0x871680)
                CONTROL_VEHICLE->status |= 0x20;
            g_hookVehicleKeys = (DWORD)GetInternalKeys();
            ((WORD*)g_hookVehicleKeys)[14] = 0;
            ((WORD*)g_hookVehicleKeys)[38] = 0;
            ((WORD*)g_hookVehicleKeys)[16] = 0;
            ((WORD*)g_hookVehicleKeys)[40] = 0;
        }
        else
            CONTROL_VEHICLE->status &= 0xdf;
        *(float*)&g_hookVehicleLean = CONTROL_VEHICLE->lean;
        *(float*)&g_hookVehicleLeanTarget = CONTROL_VEHICLE->leanTarget;
        *g_clientCrashPedContext = 0;
        CONTROL_VEHICLE->driver->type = 4;
        g_hookVehicleStatus = CONTROL_VEHICLE->status;
        CONTROL_VEHICLE->status = 0x1a;
        // clang-format off
        __asm {
            mov edx,g_hookControlVehicle
            lea ecx,[edx+0x138]
            mov edx,0x502280
            call edx
        }
        // clang-format on
        CONTROL_VEHICLE->status = g_hookVehicleStatus;
        CONTROL_VEHICLE->driver->type = 0;
        *g_clientCrashPedContext = g_hookPlayerIndex;
        if (CONTROL_VEHICLE->matrix)
        {
            memcpy(g_hookSavedMatrix, CONTROL_VEHICLE->matrix, sizeof(CMatrix));
            ((CVector*)g_hookSavedSpeed)->x = CONTROL_VEHICLE->speed.x;
            ((CVector*)g_hookSavedSpeed)->y = CONTROL_VEHICLE->speed.y;
            ((CVector*)g_hookSavedSpeed)->z = CONTROL_VEHICLE->speed.z;
        }
        // clang-format off
        __asm {
            mov ecx,g_hookControlVehicle
            mov eax,g_hookVehicleProcess
            call eax
        }
        // clang-format on
        if (CONTROL_VEHICLE->matrix && !GameIsVehicleInStreamingArea((void*)g_hookControlVehicle) && !GameIsTrainVehicle((void*)g_hookControlVehicle))
        {
            CONTROL_VEHICLE->matrix->position.z = ((CMatrix*)g_hookSavedMatrix)->position.z;
            CONTROL_VEHICLE->speed.z = ((CVector*)g_hookSavedSpeed)->z;
        }
        else if (CONTROL_VEHICLE->matrix && (g_hookVehicleProcess == 0x6f1770 || g_hookVehicleProcess == 0x6c9260 || g_hookVehicleProcess == 0x6c7050))
        {
            CONTROL_VEHICLE->matrix->position.z = ((CMatrix*)g_hookSavedMatrix)->position.z;
            CONTROL_VEHICLE->speed.z = ((CVector*)g_hookSavedSpeed)->z;
        }
        if (g_hookVehicleProcess == 0x6bfa30 || g_hookVehicleProcess == 0x6b9250)
        {
            CONTROL_VEHICLE->lean = *(float*)&g_hookVehicleLean;
            CONTROL_VEHICLE->leanTarget = *(float*)&g_hookVehicleLeanTarget;
            if (CONTROL_VEHICLE->leanTarget > CONTROL_VEHICLE->lean)
                CONTROL_VEHICLE->lean = (CONTROL_VEHICLE->leanTarget - CONTROL_VEHICLE->lean) * g_textDrawHalf + CONTROL_VEHICLE->lean;
            else if (CONTROL_VEHICLE->leanTarget < CONTROL_VEHICLE->lean)
                CONTROL_VEHICLE->lean = CONTROL_VEHICLE->lean - (CONTROL_VEHICLE->lean - CONTROL_VEHICLE->leanTarget) * g_textDrawHalf;
        }
        *g_clientCrashPedContext = 0;
        ApplyLocalKeys();
        *g_aimInternalCameraMode = g_hookSavedCameraMode;
        *g_hookCameraModeWord = g_hookSavedCameraModeWord;
        ApplyLocalAim();
        __asm popad
        __asm ret
    }
    else if (CONTROL_VEHICLE->driver && CONTROL_VEHICLE->driver->type == 0 && CONTROL_VEHICLE->driver == GameFindLocalPed())
    {
        if (!(CONTROL_VEHICLE->flags428 & 0x10))
        {
            if (g_hookVehicleVtable == 0x871680)
                CONTROL_VEHICLE->status |= 0x20;
            g_hookRestoreKeys = 1;
            UpdateKeys();
            g_hookVehicleKeys = (DWORD)GetInternalKeys();
            ((WORD*)g_hookVehicleKeys)[14] = 0;
            ((WORD*)g_hookVehicleKeys)[38] = 0;
            ((WORD*)g_hookVehicleKeys)[16] = 0;
            ((WORD*)g_hookVehicleKeys)[40] = 0;
        }
        else
            CONTROL_VEHICLE->status &= 0xdf;
        // clang-format off
        __asm {
            mov edx,g_hookControlVehicle
            lea ecx,[edx+0x138]
            mov edx,0x502280
            call edx
        }
        // clang-format on
        // clang-format off
        __asm {
            mov ecx,g_hookControlVehicle
            mov eax,g_hookVehicleProcess
            call eax
        }
        // clang-format on
        if (g_hookRestoreKeys)
        {
            g_hookRestoreKeys = 0;
            ApplyLocalKeys();
        }
        __asm popad
        __asm ret
    }
    else
    {
        if (GameHasOccupiedLinkedVehicle((void*)g_hookControlVehicle) || GameIsTrainVehicle((void*)g_hookControlVehicle) || GameIsVehicleInStreamingArea((void*)g_hookControlVehicle))
        {
            if (CONTROL_VEHICLE->matrix)
            {
                memcpy(g_hookSavedMatrix, CONTROL_VEHICLE->matrix, sizeof(CMatrix));
                ((CVector*)g_hookSavedSpeed)->x = CONTROL_VEHICLE->speed.x;
                ((CVector*)g_hookSavedSpeed)->y = CONTROL_VEHICLE->speed.y;
                ((CVector*)g_hookSavedSpeed)->z = CONTROL_VEHICLE->speed.z;
            }
            // clang-format off
            __asm {
                mov edx,g_hookControlVehicle
                lea ecx,[edx+0x138]
                mov edx,0x502280
                call edx
            }
            // clang-format on
            // clang-format off
            __asm {
                mov ecx,g_hookControlVehicle
                mov eax,g_hookVehicleProcess
                call eax
            }
            // clang-format on
        }
        __asm popad
        __asm ret
    }
    __asm popad
    __asm ret
}

// Original thiscall consumes one stack argument and restores only the status
// byte it saved, leaving the GTA callee's other results intact.
// 0x000a33c0
__declspec(naked) void GameHook_000a33c0()
{
    // clang-format off
    __asm {
        mov g_hookHornThis,ecx
        mov edx,[esp+4]
        mov g_hookHornArgument,edx
        mov eax,[edx+0x10]
        mov g_hookHornVehicle,eax
        mov eax,g_hookHornVehicle
        mov cl,[eax+0x36]
        mov g_hookHornStatus,cl
        mov ecx,[eax+0x460]
        test ecx,ecx
        jz non_player
        mov edx,[ecx+0x46c]
        test dh,1
        jz non_player
        mov byte ptr [eax+0x36],2
        jmp original
    non_player:
        mov byte ptr [eax+0x36],0x22
    original:
        push g_hookHornArgument
        mov ecx,g_hookHornThis
        mov edx,0x5002c0
        call edx
        mov edx,g_hookHornVehicle
        mov al,g_hookHornStatus
        mov [edx+0x36],al
        ret 4
    }
    // clang-format on
}

// 0x000a3430
BOOL GameNotifyEnterVehicle()
{
    if (g_pNetGame)
    {
        g_hookEventVehiclePool = ((CNetGame*)g_pNetGame)->GetVehiclePool();
        CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
        g_hookEventLocalPlayer = players->GetLocalPlayer();
        g_hookEventVehicleId = g_hookEventVehiclePool->Find((void*)g_hookControlVehicle);
        if (g_hookEventVehicleId == 0xffff || !g_hookEventVehiclePool->DoesExist(g_hookEventVehicleId))
            return FALSE;
        g_hookEnterVehicle = g_hookEventVehiclePool->Get(g_hookEventVehicleId);
        if (g_hookEnterVehicle->m_dwLocked || *(short*)((BYTE*)g_hookEnterVehicle->m_pGameVehicle + 0x22) == 0x23a)
            return FALSE;
        if (g_hookEventLocalPlayer && g_hookEventLocalPlayer->GetPed() && g_hookEventLocalPlayer->GetPed()->HasDanceState())
            return FALSE;
        if (g_hookEventLocalPlayer && g_hookEventLocalPlayer->GetPed() && g_hookEventLocalPlayer->GetPed()->HasDanceStyle())
            return FALSE;
        BYTE* driver = *(BYTE**)((BYTE*)g_hookEnterVehicle->m_pGameVehicle + 0x460);
        if (driver)
        {
            if (*(DWORD*)(driver + 0x598))
                return FALSE;
            WORD player = players->Find(driver);
            if (players->IsConnected(player) && players->GetPlayerInfoFlag(player))
                return FALSE;
        }
        // Native deliberately has no local-player null guard on this final path.
        if (g_hookEventLocalPlayer->GetPed() && g_hookEventLocalPlayer->GetPed()->GetCurrentWeapon() == 46)
            g_hookEventLocalPlayer->GetPed()->SetArmedWeapon(0, 0);
        g_hookEventLocalPlayer->EnterVehicle(g_hookEventVehicleId, FALSE);
    }
    return TRUE;
}

// Raw GTA task ABI: continuation jumps and original constructor stack words.
// 0x000a3580
__declspec(naked) void GameHook_000a3580()
{
    // clang-format off
    __asm {
        mov eax,[esp]
        mov g_hookAnimationReturn,eax
        mov eax,[esp+4]
        mov g_hookControlVehicle,eax
        pushad
        cmp g_hookAnimationReturn,0x570a20
        je notify
        cmp g_hookAnimationReturn,0x570a99
        jne original
    notify:
        call GameNotifyEnterVehicle
        test eax,eax
        jne original
        popad
        mov ebx,[ecx]
        test ebx,ebx
        jz cancelled
        push 1
        call dword ptr [ebx]
    cancelled:
        pop eax
        pop eax
        mov eax,0x570a9e
        jmp eax
    original:
        popad
        mov eax,[esp+4]
        push esi
        push 0
        mov ebx,0x6402f7
        jmp ebx
    }
    // clang-format on
}

// 0x000a35e0
__declspec(naked) void GameHook_000a35e0()
{
    // clang-format off
    __asm {
        mov ebp,esp
        mov g_hookExitTask,ecx
        mov eax,[ebp]
        mov g_hookAnimationReturn,eax
        mov eax,[ebp+4]
        mov g_hookControlVehicle,eax
        mov g_hookExitTaskArgument,0xffffffff
        cmp g_hookIgnoreNextExit,0
        jne clear_ignore
        cmp g_hookAnimationReturn,0x5704a1
        je notify
        cmp g_hookAnimationReturn,0x5703fc
        jne clear_ignore
    notify:
        cmp g_pNetGame,0
        je skip_exit
        call GameFindLocalPed
        mov eax,[eax+0x58c]
        cmp eax,g_hookControlVehicle
        jne skip_exit
        mov ecx,g_pNetGame
        call CNetGame::GetVehiclePool
        mov g_hookEventVehiclePool,eax
        call GameFindLocalPed
        mov ecx,[eax+0x58c]
        push ecx
        mov ecx,g_hookEventVehiclePool
        call CVehiclePool::Find
        mov g_hookEventVehicleId,ax
        movzx edx,g_hookEventVehicleId
        cmp edx,0xffff
        je skip_exit
        mov ax,g_hookEventVehicleId
        push eax
        mov ecx,g_hookEventVehiclePool
        call CVehiclePool::Get
        mov g_hookExitVehicle,eax
        mov ecx,g_pNetGame
        call CNetGame::GetPlayerPool
        mov ecx,eax
        call CPlayerPool::GetLocalPlayer
        mov g_hookEventLocalPlayer,eax
        cmp g_hookExitVehicle,0
        je skip_exit
        cmp g_hookEventLocalPlayer,0
        je skip_exit
        mov ecx,g_hookExitVehicle
        call CVehicle::IsTrainPart
        test eax,eax
        je send_exit
        mov g_hookExitTaskArgument,1
        push offset g_hookExitMatrix
        mov ecx,g_hookExitVehicle
        call CEntity::GetMatrix
        mov ecx,dword ptr [g_hookExitMatrix+0x38]
        push ecx
        fld dword ptr [g_hookExitMatrix+0x34]
        fadd g_hookTrainExitOffset
        push ecx
        fstp dword ptr [esp]
        fld dword ptr [g_hookExitMatrix+0x30]
        fadd g_hookTrainExitOffset
        push ecx
        fstp dword ptr [esp]
        mov ecx,g_hookEventLocalPlayer
        call CLocalPlayer::GetPed
        mov ecx,eax
        call CPed::WarpFromVehicle
        jmp skip_exit
    send_exit:
        mov dx,g_hookEventVehicleId
        push edx
        mov ecx,g_hookEventLocalPlayer
        call CLocalPlayer::ExitVehicle
    skip_exit:
        jmp short done
    clear_ignore:
        mov g_hookIgnoreNextExit,0
    done:
        push g_hookExitTaskArgument
        push 0x841618
        mov ecx,g_hookExitTask
        mov edx,0x63b8c0
        add edx,7
        jmp edx
    }
    // clang-format on
}

// 0x000a3780
__declspec(naked) void GameHook_000a3780()
{
    // clang-format off
    __asm {
        pushad
        cmp dword ptr [g_hookGate18F4D0], 0
        jne hook_a378e
        popad
        xor eax, eax
        ret
    hook_a378e:
        popad
        mov eax, 0x421446
        jmp eax
    }
    // clang-format on
}

// The original argument remains on the caller's stack; Get consumes its copy.
// 0x000a37a0
__declspec(naked) void GameHook_000a37a0()
{
    // clang-format off
    __asm { mov eax,[esp+4]
        mov g_hookRadarIndex,eax
        mov eax,g_hookRadarIndex
        push eax
        call PlayerColors::Get
        ret }
    // clang-format on
}

// 0x000a37c0
__declspec(naked) void GameHook_000a37c0()
{
    // clang-format off
    __asm { mov g_hookCheatFunction,eax
        pushad
        mov edx,0x96918c
        mov byte ptr [edx],1
        popad
        mov edx,0x438581
        cmp eax,0
        jmp edx }
    // clang-format on
}

// 0x000a37e0
__declspec(naked) void GameHook_000a37e0()
{
    // clang-format off
    __asm {
        fld dword ptr [g_gameFarClipDistance]
        push esi
        mov esi, dword ptr [esp + 8]
        mov edx, dword ptr [g_gameVersionAddressB]
        jmp edx
    }
    // clang-format on
}

// Native does not return. Preserve its unsigned deadline comparison/wrap behavior.
// 0x000a3800
__declspec(naked) void GameHook_000a3800()
{
    // clang-format off
    __asm {
        mov esi,dword ptr [GetTickCount]
        call esi
        add eax,2000
        mov g_hookQuitDeadline,eax
        call ClientRequestQuit
        call esi
        cmp eax,g_hookQuitDeadline
        jae exit_game
        mov edi,dword ptr [Sleep]
    wait_loop:
        push 100
        call edi
        call esi
        cmp eax,g_hookQuitDeadline
        jb wait_loop
    exit_game:
        push 0
        call dword ptr [ExitProcess]
    }
    // clang-format on
}

// 0x000a3840
WORD GameResolveDamagePlayer(void* entity)
{
    if (!entity)
        return 0xffff;
    CPlayerPool* players = *(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8);
    WORD result = players->Find(entity);
    if (result == 0xffff)
    {
        CVehiclePool* vehicles = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
        WORD vehicle = vehicles->Find(entity);
        if (vehicle != 0xffff)
        {
            BYTE* state = (BYTE*)players;
            LONG last = *(LONG*)(state + 0x22);
            for (DWORD slot = 0; (LONG)slot <= last; ++slot)
            {
                WORD player = (WORD)slot;
                if (player < 1004 && *(DWORD*)(state + 0xfd6 + player * 4))
                {
                    BYTE* entry = *(BYTE**)(state + 0x26 + player * 4);
                    BYTE* remote = entry ? *(BYTE**)(entry + 8) : 0;
                    if (*(WORD*)(remote + 2) == vehicle)
                    {
                        result = player;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

// 0x000a38e0
WORD GameResolveDamageActor(void* entity)
{
    if (!entity)
        return 0xffff;
    CActorPool* actors = *(CActorPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 4);
    return actors->Find(entity);
}

// 0x000a3910
#pragma inline_depth(0)
BOOL __stdcall GameNotifyPedDamage(void* response, void* ped)
{
    void* local = GameFindLocalPed();
    BYTE taken = 0;
    if (!g_pNetGame)
        return FALSE;
    GameDamageResponsePrefix* damage = (GameDamageResponsePrefix*)response;
    if (damage->entity != local && ped && *(DWORD*)ped == 0x86c0a8)
        return TRUE;
    if (ped != local && damage->entity != local)
        return FALSE;
    if (ped == local)
        taken = 1;
    CPlayerPool* players = ((CNetGame*)g_pNetGame)->pools->players;
    WORD player;
    if (taken)
    {
        CEntity* surfing = players->local->m_state.surfingEntity;
        if (surfing)
        {
            if (surfing->m_pEntity == damage->entity || damage->weapon == 54)
                return TRUE;
        }
        player = GameResolveDamagePlayer(damage->entity);
        players->local->SendTakeDamage(player, damage->damage, damage->weapon, damage->bodyPart);
    }
    else
    {
        player = GameResolveDamagePlayer(ped);
        if (player != 0xffff)
        {
            players->local->SendGiveDamage(player, damage->damage, damage->weapon, damage->bodyPart);
            if (*(DWORD*)((BYTE*)players->GetPlayer(player) + 0x1c))
                return TRUE;
        }
        else
        {
            WORD actor = GameResolveDamageActor(ped);
            if (actor != 0xffff)
            {
                players->local->SendActorDamage(actor, damage->damage, damage->weapon, damage->bodyPart);
                return TRUE;
            }
        }
    }
    if (((CNetGame*)g_pNetGame)->settings->unknown22)
    {
        BYTE team = players->local->m_state.team;
        if (team != 0xff && player != 0xffff)
        {
            if (((CNetGame*)g_pNetGame)->pools->players->GetPlayer(player)->m_state.team == team)
                return TRUE;
        }
    }
    return FALSE;
}
#pragma inline_depth()

// 0x000a3a70
__declspec(naked) void GameHook_000a3a70()
{
    // clang-format off
    __asm {
        mov eax,fs:[0]
        test ecx,ecx
        jz original
        mov g_hookDamageResponse,ecx
        mov ebx,[esp+4]
        test ebx,ebx
        jz original
        mov g_hookDamagePed,ebx
        pushad
        mov eax,g_hookDamagePed
        push eax
        mov ecx,g_hookDamageResponse
        push ecx
        call GameNotifyPedDamage
        test eax,eax
        jz continue_original
        popad
        ret 12
    continue_original:
        popad
    original:
        mov edx,0x4b5ac6
        jmp edx
    }
    // clang-format on
}

// clang-format off
// Intentional native one-RET callback, not a replacement for an unknown body.
// 0x000a3ac0
__declspec(naked) void GameHook_000a3ac0() { __asm ret }

// clang-format on
// 0x000a3ad0
__declspec(naked) void GameHook_000a3ad0()
{
    // clang-format off
    __asm { mov ebx,[esp+8]
        mov g_hookCameraPed,ebx
        pushad
        call GameFindLocalPed
        cmp g_hookCameraPed,eax
        jne original
    }
    *(BYTE*)0xc8a7c0 = 1;
    *(BYTE*)0xc8a7c1 = 1;
    __asm {
    original:
        popad
        mov ebx,0x73c260
        jmp ebx }
    // clang-format on
}

// Preserve the sign bit while replacing the remaining float bits by 1.0f.
// 0x000a3b00
__declspec(naked) void GameHook_000a3b00()
{
    // clang-format off
    __asm { mov eax,[esi+0x5a4]
        and eax,0x80000000
        or eax,0x3f800000
        mov [esi+0x5a4],eax
        ret }
    // clang-format on
}

// The non-null branch continues after GTA's original PUSH EDI prologue.
// 0x000a3b20
__declspec(naked) void GameHook_000a3b20()
{
    // clang-format off
    __asm { push edi
        mov edi,[esp+8]
        test edi,edi
        jz missing
        mov eax,0x4d41c5
        jmp eax
    missing:
        pop edi
        ret }
    // clang-format on
}

// 0x000a3b40
__declspec(naked) void GameHook_000a3b40()
{
    // clang-format off
    __asm {
        mov eax, dword ptr ds:[0xc17054]
        test eax, eax
        je hook_a3b50
        push 0x746929
        ret
    hook_a3b50:
        xor eax, eax
        ret
    }
    // clang-format on
}

// 0x000a3b60
__declspec(naked) void GameHook_000a3b60()
{
    // clang-format off
    __asm {
        mov edi, dword ptr [esp + 4]
        mov dword ptr [g_hookPickupBackend], edi
        mov dword ptr [g_hookCapture0018EB8C], ecx
        pushad
        mov edx, dword ptr [edi]
        mov ecx, edi
        call dword ptr [edx + 4]
        mov dword ptr [g_hookCapture0018E58C], eax
        popad
        mov eax, dword ptr fs:[0]
        mov edx, 0x4c3876
        jmp edx
    }
    // clang-format on
}

// 0x000a3b90
__declspec(naked) void GameHook_000a3b90()
{
    // clang-format off
    __asm {
        pushad
        push 0
        call GameSetupD3DFog
        add esp,4
        popad
        mov edx,0x5e7680
        call edx
        pushad
        mov eax,g_hookFogEnabled
        test eax,eax
        jz disabled
        push 1
        jmp restore
    disabled:
        push 0
    restore:
        call GameSetupD3DFog
        add esp,4
        popad
        ret
    }
    // clang-format on
}

// 0x000a3bc0
__declspec(naked) void GameHook_000a3bc0()
{
    // clang-format off
    _asm mov eax, [esp+4]
    _asm mov g_hookCapture0018E8C8, eax
    _asm mov eax, [esp+8]
    _asm mov g_hookCapture0018F340, eax
    _asm mov eax, [esp+12]
    _asm mov g_hookCapture0018EAA4, eax
    _asm mov eax, [esp+16]
    _asm mov g_hookCapture0018F33C, eax
    _asm mov eax, [esp+20]
    _asm mov g_hookCapture0018E544, eax
    _asm mov eax, [esp+24]
    _asm mov g_hookCapture0018E928, eax
    _asm pushad

    if (g_hookCapture0018E8C8 != 0x2d && g_pChat)
        g_pChat->AddDebugMessage("CPed::Say(%u,%u,%f,%u,%u,%u)", g_hookCapture0018E8C8, g_hookCapture0018F340, *(float*)&g_hookCapture0018EAA4,
                                 g_hookCapture0018F33C, g_hookCapture0018E544, g_hookCapture0018E928);

    _asm popad
    _asm mov eax, [esp+4]
    _asm test ax, ax
    _asm mov edx, 0x5effe7
    _asm jmp edx
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a3c60
__declspec(naked) void GameHook_000a3c60()
{
    // clang-format off
    __asm {
        pushad
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a3c60_a3c7c
        mov eax, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [eax + 0x18]
        test ecx, ecx
        je hook_a3c60_a3c7c
        call CGangZonePool::Draw
    hook_a3c60_a3c7c:
        popad
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a3c80
__declspec(naked) void GameHook_000a3c80()
{
    // clang-format off
    __asm {
        pushad
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a3c80_a3c9e
        mov eax, dword ptr [eax + 0x3d5]
        cmp byte ptr [eax], 0
        je hook_a3c80_a3c9e
        popad
        mov dword ptr [esi + 0x4d4], eax
        jmp hook_a3c80_a3c9f
    hook_a3c80_a3c9e:
        popad
    hook_a3c80_a3c9f:
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a3ca0
__declspec(naked) void GameHook_000a3ca0()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookPickupBackend], esi
        pushad
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a3ca0_a3cd2
        mov eax, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [eax + 0x10]
        test ecx, ecx
        je hook_a3ca0_a3cd2
        mov edx, dword ptr [g_hookPickupBackend]
        add edx, 0xff687740
        shr edx, 5
        push edx
        call CPickupPool::SendNotification
    hook_a3ca0_a3cd2:
        popad
        mov al, byte ptr [esi + 0x1c]
        cmp al, 6
        push 0x4579cb
        ret
    }
    // clang-format on
}

// 0x000a3ce0
__declspec(naked) void GameHook_000a3ce0()
{
    // clang-format off
    __asm { mov g_hookRenderEsi,esi
        mov g_hookRenderEbx,ebx
        pushad
        mov eax,g_hookRenderEbx
        mov ecx,[eax+4]
        test ecx,ecx
        jnz present
        push g_hookRenderEsi
        mov eax,0x739a40
        call eax
        add esp,4
        popad
        mov dl,0xff
        jmp resume
    present:
        popad
        mov ecx,[ebx+4]
        mov dl,[ecx+0x36]
    resume:
        push 0x738f40
        ret }
    // clang-format on
}

// EBP is an incoming GTA frame pointer, not a compiler-owned C++ frame.
// 0x000a3d20
__declspec(naked) void GameHook_000a3d20()
{
    // clang-format off
    __asm { cmp dword ptr ds:[esi-0x20],0x27
        mov edi,ss:[ebp]
        jne fallback
        mov eax,[esp]
        cmp ds:[esi-0x1c],eax
        jne fallback
        mov eax,0x738880
        jmp eax
    fallback:
        mov eax,0x7388db
        jmp eax }
    // clang-format on
}

// 0x000a3d50
__declspec(naked) void GameHook_000a3d50()
{
    // clang-format off
    __asm {
        push esi
        test ecx, ecx
        je hook_a3d64
        mov esi, dword ptr ss:[esp + 8]
        mov eax, dword ptr ds:[esi]
        mov edx, 0x63a047
        jmp edx
    hook_a3d64:
        mov esi, 0x63a04d
        jmp esi
    }
    // clang-format on
}

// 0x000a3d70
__declspec(naked) void GameHook_000a3d70()
{
    // clang-format off
    __asm {
        test eax, eax
        je hook_a3d82
        mov ecx, 0x47eab8
        mov cl, byte ptr ds:[0xa43c7c]
        jmp ecx
    hook_a3d82:
        mov esi, 0x47eaca
        jmp esi
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a3d90
__declspec(naked) void GameHook_000a3d90()
{
    // clang-format off
    __asm {
        sub esp, 0x20
        push esi
        push edi
        mov edi, dword ptr [esp + 0x2c]
        pushad
        mov dword ptr [g_hookPedControlThis], edi
        mov dword ptr [g_hookMenuTextResult], 0
        cmp dword ptr [g_pNetGame], 0
        je hook_a3d90_a3e1c
        mov eax, dword ptr [g_hookPedControlThis]
        movsx ecx, byte ptr [eax]
        cmp ecx, 0x53
        jne hook_a3d90_a3e1c
        mov edx, dword ptr [g_hookPedControlThis]
        movsx eax, byte ptr [edx + 1]
        cmp eax, 0x41
        jne hook_a3d90_a3e1c
        mov ecx, dword ptr [g_hookPedControlThis]
        movsx edx, byte ptr [ecx + 2]
        cmp edx, 0x4d
        jne hook_a3d90_a3e1c
        mov eax, dword ptr [g_hookPedControlThis]
        movsx ecx, byte ptr [eax + 3]
        cmp ecx, 0x50
        jne hook_a3d90_a3e1c
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetMenuPool
        test eax, eax
        je hook_a3d90_a3e1c
        mov edx, dword ptr [g_hookPedControlThis]
        add edx, 4
        push edx
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetMenuPool
        mov ecx, eax
        call CMenuPool::GetTextPointer
        mov dword ptr [g_hookMenuTextResult], eax
    hook_a3d90_a3e1c:
        popad
        cmp dword ptr [g_hookMenuTextResult], 0
        je hook_a3d90_a3e33
        mov eax, dword ptr [g_hookMenuTextResult]
        pop edi
        pop esi
        add esp, 0x20
        ret 4
    hook_a3d90_a3e33:
        mov eax, 0x6a0059
        jmp eax
    }
    // clang-format on
}

// 0x000a3e40
__declspec(naked) void GameHook_000a3e40()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookRandomReturn], eax
        call rand
        ret
    }
    // clang-format on
}

// 0x000a3e50
__declspec(naked) void GameHook_000a3e50()
{
    // clang-format off
    __asm { test ecx,ecx
        jnz present
        ret
    present:
        mov eax,[ecx+0x1c]
        shr eax,31
        cmp eax,1
        jne original
        ret
    original:
        mov edx,0x54dfb0
        jmp edx }
    // clang-format on
}

// 0x000a3e70
__declspec(naked) void GameHook_000a3e70()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018EAB0], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018F350], eax
    }
    UnFuck((void*)0x6d64f0, 1);
    *(BYTE*)0x6d64f0 = 0xc3;
    __asm {
        push 0
        push dword ptr [g_hookCapture0018EAB0]
        mov edx, 0x811c80
        call edx
        pop edx
        pop edx
        mov edx, 0x4c8848
        cmp byte ptr [esp + 8], 0xff
        jmp edx
    }
    // clang-format on
}

// Raw installed callback: EAX returns the preview-ped backing storage.
// 0x000a3ec0
__declspec(naked) void GameHook_000a3ec0()
{
    // clang-format off
    __asm {
        mov eax,offset g_gamePreviewPed
        ret
    }
    // clang-format on
}

// 0x000a3ed0
void GameSetEightByteName(const char* name)
{
    memset(g_gameEightByteName, 0, 8);
    strcpy(g_gameEightByteName, name);
}

// 0x000a3f00
bool GameCopyEightByteName(void* output)
{
    memset(output, 0, 8);
    memcpy(output, g_gameEightByteName, 8);
    return true;
}

// 0x000a3f30
__declspec(naked) void GameHook_000a3f30()
{
    // clang-format off
    __asm {
        mov edx,[esp]
        mov g_hookAnimationReturn,edx
        mov edx,[esp+4]
        mov g_hookAnimationClump,edx
        mov edx,[esp+8]
        mov g_hookAnimationGroup,edx
        mov edx,[esp+12]
        mov g_hookAnimationId,edx
        pushad
        call GameFindLocalPed
        mov g_hookAnimationPed,eax
        cmp g_hookAnimationPed,0
        jz missing
        mov eax,g_hookAnimationPed
        mov ecx,[eax+0x18]
        mov g_hookAnimationLocalClump,ecx
        jmp test_clump
    missing:
        mov g_hookAnimationLocalClump,0
    test_clump:
        mov edx,g_hookAnimationClump
        cmp edx,g_hookAnimationLocalClump
        jne original
        cmp g_hookAnimationGroup,0
        jne queue
        cmp g_hookAnimationId,0xa0
        je original
    queue:
        mov g_hookAnimationType,1
        mov eax,g_hookAnimationGroup
        mov g_hookQueuedAnimationGroup,eax
        mov ecx,g_hookAnimationId
        mov g_hookQueuedAnimationId,ecx
    original:
        popad
        mov eax,[esp+12]
        mov edx,dword ptr ds:[0xb4ea34]
        jmp dword ptr [g_hookAnimationContinueA]
    }
    // clang-format on
}

// 0x000a3fe0
__declspec(naked) void GameHook_000a3fe0()
{
    // clang-format off
    __asm {
        mov edx,[esp]
        mov g_hookAnimationReturn,edx
        mov edx,[esp+4]
        mov g_hookAnimationClump,edx
        mov edx,[esp+8]
        mov g_hookAnimationGroup,edx
        mov edx,[esp+12]
        mov g_hookAnimationId,edx
        mov edx,[esp+16]
        mov g_hookAnimationBlend,edx
        pushad
        call GameFindLocalPed
        mov g_hookAnimationPed,eax
        cmp g_hookAnimationPed,0
        jz missing
        mov eax,g_hookAnimationPed
        mov ecx,[eax+0x18]
        mov g_hookAnimationLocalClump,ecx
        jmp test_clump
    missing:
        mov g_hookAnimationLocalClump,0
    test_clump:
        mov edx,g_hookAnimationClump
        cmp edx,g_hookAnimationLocalClump
        jne original
        cmp g_hookAnimationGroup,0
        jne queue
        cmp g_hookAnimationId,0xa0
        je original
    queue:
        mov g_hookAnimationType,2
        mov eax,g_hookAnimationGroup
        mov g_hookQueuedAnimationGroup,eax
        mov ecx,g_hookAnimationId
        mov g_hookQueuedAnimationId,ecx
        mov edx,g_hookAnimationBlend
        mov g_hookQueuedAnimationBlend,edx
    original:
        popad
        sub esp,0x14
        mov ecx,[esp+0x18]
        jmp dword ptr [g_hookAnimationContinueB]
    }
    // clang-format on
}

// 0x000a40a0
__declspec(naked) void GameHook_000a40a0()
{
    // clang-format off
    __asm {
        mov edx, dword ptr [esp]
        mov dword ptr [g_hookAnimationReturn], edx
        mov edx, dword ptr [esp + 4]
        mov dword ptr [g_hookAnimationClump], edx
        mov edx, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018EB1C], edx
        mov edx, dword ptr [esp + 0xc]
        mov dword ptr [g_hookAnimationId], edx
        mov edx, dword ptr [esp + 0x10]
        mov dword ptr [g_hookAnimationBlend], edx
        pushad
        call GameFindLocalPed
        mov dword ptr [g_hookAnimationPed], eax
        cmp dword ptr [g_hookAnimationPed], 0
        je raw_a40f5
        mov eax, dword ptr [g_hookAnimationPed]
        mov ecx, dword ptr [eax + 0x18]
        mov dword ptr [g_hookAnimationLocalClump], ecx
        jmp raw_a40ff
    raw_a40f5:
        mov dword ptr [g_hookAnimationLocalClump], 0
    raw_a40ff:
        popad
        push -1
        push 0x83bd6b
        jmp dword ptr [g_hookCapture00151AAC]
    }
    // clang-format on
}

// 0x000a4110
__declspec(naked) void GameHook_000a4110()
{
    // clang-format off
    __asm {
        mov edx, dword ptr [esp + 4]
        mov dword ptr [g_hookAnimationClump], edx
        mov edx, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018F558], edx
        mov edx, dword ptr [esp + 0xc]
        mov dword ptr [g_hookAnimationGroup], edx
        mov edx, dword ptr [esp + 0x10]
        mov dword ptr [g_hookAnimationId], edx
        pushad
        mov eax, dword ptr [g_hookAnimationId]
        push eax
        mov ecx, dword ptr [g_hookAnimationGroup]
        push ecx
        call GameGetAnimationGroupKey
        mov dword ptr [g_hookCapture0018F55C], eax
        mov edx, dword ptr [g_hookCapture0018F55C]
        push edx
        call GameFindAnimationByKey
        add esp, 4
        mov word ptr [g_hookCapture00151AB4], ax
        popad
        jmp dword ptr [g_hookCapture00151AB0]
    }
    // clang-format on
}

// 0x000a4170
__declspec(naked) void GameHook_000a4170()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookRecordReturn18E8B8], eax
        pushad
        popad
        mov eax, 0x4c95c0
        jmp eax
    }
    // clang-format on
}

// 0x000a4190
__declspec(naked) void GameHook_000a4190()
{
    // clang-format off
    __asm { mov eax,[esp+4]
        mov g_hookFreedBuffer,eax
        pushad
        cmp g_hookKeepBuffer,0
        je original
        cmp g_hookCachedBuffer,0
        je original
        mov eax,g_hookFreedBuffer
        cmp eax,g_hookCachedBuffer
        jne original
        popad
        mov eax,1
        ret
    original:
        popad
        push esi
        mov esi,[esp+8]
        push esi
        mov edx,g_gameHookFarClipReturn
        jmp edx }
    // clang-format on
}

// 0x000a41d0
void* GameGetVehiclePlateTexture()
{
    if (g_hookCachedBuffer)
    {
        // clang-format off
        __asm {
            mov eax, g_hookCachedBuffer
            mov edx, 0x34
            lea esi, [edx+eax]
            mov eax, [esi]
            mov g_devicePlateTexture, eax
        }
        // clang-format on
        return g_devicePlateTexture;
    }
    return 0;
}

// Native leaves the cache published during the hooked raster-destroy call.
// 0x000a4200
void GameReleaseCachedRasterBuffer()
{
    DWORD target = 0x7fb060;
    if (g_gameVersion == 1)
        target = 0x7fb020;
    if (g_hookCachedBuffer)
    {
        // clang-format off
        __asm {
            push g_hookCachedBuffer
            mov edx, target
            call edx
            pop edx
        }
        // clang-format on
    }
    g_hookCachedBuffer = 0;
}

// 0x000a4240
__declspec(naked) void* GameAllocateHookBuffer()
{
    // clang-format off
    __asm {
        cmp dword ptr [g_gameVersion], 1
        push ebx
        jne hook_a4254
        mov dword ptr [g_hookAllocateFunction], 0x7fb230
    hook_a4254:
        push 0x604
        push 0x20
        push 0x10
        push 0x40
        mov ebx, dword ptr [g_hookAllocateFunction]
        call ebx
        mov dword ptr [g_hookCachedBuffer], eax
        pop ebx
        pop ebx
        pop ebx
        pop ebx
        pop ebx
        ret
    }
    // clang-format on
}

// Preserve the native sticky allocator selection and four POP EBX operations.
// 0x000a4280
__declspec(naked) void GameHook_000a4280()
{
    // clang-format off
    __asm { mov eax,g_hookCachedBuffer
        test eax,eax
        jnz cached
        cmp g_gameVersion,1
        jne allocate
        mov g_hookAllocateFunction,0x7fb230
    allocate:
        push 0x604
        push 0x20
        push 0x10
        push 0x40
        mov ebx,g_hookAllocateFunction
        call ebx
        mov g_hookCachedBuffer,eax
        pop ebx
        pop ebx
        pop ebx
        pop ebx
    cached:
        mov eax,g_hookCachedBuffer
        ret }
    // clang-format on
}

// clang-format off
// 0x000a42c0
__declspec(naked) void GameHook_000a42c0() { __asm { mov g_hookSavedEsi,esi
        ret } }

// Raw installed GTA ABI; void() is an installation-address type only.
// 0x000a42d0
__declspec(naked) void GameHook_000a42d0()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookMaterialReturn], eax
        mov dword ptr [g_hookMaterialBackend], ecx
        pushad
        mov eax, dword ptr [g_hookMaterialBackend]
        test eax, eax
        je hook_a42d0_a42f3
        mov cx, word ptr [eax + 0x22]
        mov word ptr [g_clientCrashLastRenderedObject], cx
    hook_a42d0_a42f3:
        mov ecx, dword ptr [g_pNetGame]
        test ecx, ecx
        mov dword ptr [g_hookObjectDrawWrapper], 0
        mov esi, 0x80000000
        je hook_a42d0_a4366
        test eax, eax
        je hook_a42d0_a4366
        test dword ptr [eax + 0x1c], esi
        je hook_a42d0_a4366
        mov edx, dword ptr [ecx + 0x3de]
        mov ecx, dword ptr [edx + 0x14]
        push eax
        call CObjectPool::Find
        test eax, eax
        mov dword ptr [g_hookObjectDrawWrapper], eax
        jne hook_a42d0_a435a
        mov eax, dword ptr [g_pNetGame]
        mov ecx, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [ecx + 8]
        test ecx, ecx
        mov dword ptr [g_hookMaterialPlayerPool], ecx
        je hook_a42d0_a4361
        mov edx, dword ptr [g_hookMaterialBackend]
        push edx
        call CPlayerPool::FindAccessory
        test eax, eax
        mov dword ptr [g_hookObjectDrawWrapper], eax
        je hook_a42d0_a4361
    hook_a42d0_a435a:
        mov ecx, eax
        call CObject::BeforeMaterialRender
    hook_a42d0_a4361:
        mov eax, dword ptr [g_hookMaterialBackend]
    hook_a42d0_a4366:
        mov ecx, dword ptr [g_debugScriptObjects]
        test ecx, ecx
        je hook_a42d0_a438f
        test eax, eax
        je hook_a42d0_a438f
        test dword ptr [eax + 0x1c], esi
        je hook_a42d0_a438f
        push eax
        call CObjectPool::Find
        test eax, eax
        mov dword ptr [g_hookObjectDrawWrapper], eax
        je hook_a42d0_a438f
        mov ecx, eax
        call CObject::BeforeMaterialRender
    hook_a42d0_a438f:
        popad
        mov eax, 0x59f180
        call eax
        pushad
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        mov ecx, dword ptr [g_hookObjectDrawWrapper]
        je hook_a42d0_a43b6
        test ecx, ecx
        je hook_a42d0_a43b6
        call CObject::AfterMaterialRender
        mov ecx, dword ptr [g_hookObjectDrawWrapper]
    hook_a42d0_a43b6:
        mov eax, dword ptr [g_debugScriptObjects]
        test eax, eax
        je hook_a42d0_a43c8
        test ecx, ecx
        je hook_a42d0_a43c8
        call CObject::AfterMaterialRender
    hook_a42d0_a43c8:
        popad
        ret
    }
    // clang-format on
}

// 0x000a43d0
__declspec(naked) void GameHook_000a43d0()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookCapture0018EAA8], eax
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F594], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018EB78], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018E5C4], eax
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [g_hookCapture0018E5D8], eax
        mov eax, dword ptr [esp + 0x14]
        mov dword ptr [g_hookCapture0018F354], eax
        pushad
        call GameFindLocalPed
        cmp dword ptr [g_hookCapture0018F594], eax
        jne raw_a4444
        cmp dword ptr [g_pNetGame], 0
        je raw_a4444
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetPlayerPool
        mov ecx, eax
        call CPlayerPool::GetLocalPlayer
        mov ecx, eax
        call CLocalPlayer::GetPed
        mov ecx, eax
        call CPed::HasDanceState
        test eax, eax
        je raw_a4444
        popad
        ret 0x14
    raw_a4444:
        popad
        mov eax, 0x6a6ae0
        jmp eax
    }
    // clang-format on
}

// 0x000a4450
__declspec(naked) void GameHook_000a4450()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCapture0018F598], esi
        pushad
        cmp dword ptr [g_pNetGame], 0
        je raw_a4505
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetVehiclePool
        mov dword ptr [g_hookCapture0018F59C], eax
        mov eax, dword ptr [g_hookCapture0018F598]
        push eax
        mov ecx, dword ptr [g_hookCapture0018F59C]
        call CVehiclePool::Find
        mov word ptr [g_hookCapture00151AC4], ax
        movzx ecx, word ptr [g_hookCapture00151AC4]
        cmp ecx, 0xffff
        je raw_a4505
        mov dx, word ptr [g_hookCapture00151AC4]
        push edx
        mov ecx, dword ptr [g_hookCapture0018F59C]
        call CVehiclePool::Get
        mov dword ptr [g_hookCapture0018F5A0], eax
        cmp dword ptr [g_hookCapture0018F5A0], 0
        je raw_a4505
        mov ecx, dword ptr [g_hookCapture0018F5A0]
        call CVehicle::GetField54
        test eax, eax
        je raw_a44e7
        mov eax, dword ptr [g_hookCapture0018F598]
        movzx ecx, byte ptr [eax + 0x428]
        or ecx, 0x40
        mov edx, dword ptr [g_hookCapture0018F598]
        mov byte ptr [edx + 0x428], cl
        jmp raw_a4505
    raw_a44e7:
        mov eax, dword ptr [g_hookCapture0018F598]
        movzx ecx, byte ptr [eax + 0x428]
        and ecx, 0xbf
        mov edx, dword ptr [g_hookCapture0018F598]
        mov byte ptr [edx + 0x428], cl
    raw_a4505:
        popad
        mov eax, 0x6d55c0
        jmp eax
    }
    // clang-format on
}

// 0x000a4510
__declspec(naked) void GameHook_000a4510()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCapture0018E80C], ecx
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookCapture0018F35C], eax
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F358], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018E54C], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018E92C], eax
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [g_hookCapture0018F338], eax
        pushad
        push dword ptr [g_hookCapture0018F338]
        push dword ptr [g_hookCapture0018E92C]
        push dword ptr [g_hookCapture0018E54C]
        push dword ptr [g_hookCapture0018F358]
        mov ecx, dword ptr [g_hookCapture0018E80C]
        mov edx, 0x521500
        call edx
        mov ecx, dword ptr [g_pGame]
        push offset g_hookAimOffsetMatrix
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::GetAimOffsetMatrix
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::IsInVehicle
        test eax, eax
        je context_a4647
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::GetVehicle
        test eax, eax
        mov dword ptr [g_hookCapture0018F380], eax
        je context_a4647
        mov esi, dword ptr [eax + 0x14]
        push 0x42b40000
        push 2
        mov ecx, 0x10
        mov edi, offset g_hookMountedMatrix
        push offset g_hookMountedMatrix
        rep movsd
        call GameRotateRwMatrixOnAxis
        push 0x42b40000
        push 0
        push offset g_hookMountedMatrix
        call GameRotateRwMatrixOnAxis
        add esp, 0x18
        call AimStuff::GetInternalAim
        mov ecx, dword ptr [g_hookMountedMatrix]
        mov dword ptr [g_hookCapture0018EB74], eax
        mov dword ptr [eax], ecx
        fld dword ptr [g_hookMountedMatrix+0x4]
        mov edx, dword ptr [g_hookCapture0018EB74]
        fstp dword ptr [edx + 4]
        mov eax, dword ptr [g_hookCapture0018EB74]
        fld dword ptr [g_hookMountedMatrix+0x8]
        fstp dword ptr [eax + 8]
        mov ecx, dword ptr [g_hookCapture0018EB74]
        fld dword ptr [g_hookMountedMatrix+0x10]
        fstp dword ptr [ecx + 0x24]
        mov edx, dword ptr [g_hookCapture0018EB74]
        fld dword ptr [g_hookMountedMatrix+0x14]
        fstp dword ptr [edx + 0x28]
        mov eax, dword ptr [g_hookCapture0018EB74]
        fld dword ptr [g_hookMountedMatrix+0x18]
        fstp dword ptr [eax + 0x2c]
    context_a4647:
        fld dword ptr [g_hookAimOffsetMatrix+0x30]
        mov ecx, dword ptr [g_hookCapture0018E80C]
        fstp dword ptr [ecx + 0x19c]
        mov edx, dword ptr [g_hookCapture0018E80C]
        fld dword ptr [g_hookAimOffsetMatrix+0x34]
        fstp dword ptr [edx + 0x1a0]
        mov eax, dword ptr [g_hookCapture0018E80C]
        fld dword ptr [g_hookAimOffsetMatrix+0x38]
        fstp dword ptr [eax + 0x1a4]
        popad
        ret 0x10
    }
    // clang-format on
}

// 0x000a4680
__declspec(naked) void GameHook_000a4680()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018EAAC], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018F490], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018F344], eax
        pushad
        popad
        mov eax, 0x40c6b0
        jmp eax
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an installation-address type only.
// 0x000a46b0
__declspec(naked) void GameHook_000a46b0()
{
    // clang-format off
    __asm {
        mov edx, 0x5647f0
        call edx
        pushad
        mov esi, dword ptr [g_pNetGame]
        test esi, esi
        je hook_a46b0_a4768
        mov eax, dword ptr [esi + 0x3de]
        mov eax, dword ptr [eax + 8]
        test eax, eax
        je hook_a46b0_a46e1
        mov ecx, dword ptr [eax + 0x1e]
        call CLocalPlayer::ApplySurfingPhysics
        mov esi, dword ptr [g_pNetGame]
    hook_a46b0_a46e1:
        test esi, esi
        // je hook_a46b0_a4768 in its long form, as the original encodes it
        _emit 0x0f
        _emit 0x84
        _emit 0x7f
        _emit 0x00
        _emit 0x00
        _emit 0x00
        mov ecx, dword ptr [esi + 0x3de]
        mov eax, dword ptr [ecx + 8]
        test eax, eax
        je hook_a46b0_a4768
        xor edx, edx
        mov dword ptr [g_hookSurfingIndex], edx
        mov edi, edi
    hook_a46b0_a4700:
        cmp dx, 0x3ec
        jae hook_a46b0_a4759
        mov eax, dword ptr [esi + 0x3de]
        mov ecx, dword ptr [eax + 8]
        movzx eax, dx
        shl eax, 2
        mov edi, dword ptr [eax + ecx + 0xfd6]
        test edi, edi
        je hook_a46b0_a4759
        mov eax, dword ptr [eax + ecx + 0x26]
        test eax, eax
        je hook_a46b0_a472e
        mov ecx, dword ptr [eax + 8]
        jmp hook_a46b0_a4730
    hook_a46b0_a472e:
        xor ecx, ecx
    hook_a46b0_a4730:
        test ecx, ecx
        mov dword ptr [g_hookSurfingRemote], ecx
        je hook_a46b0_a4759
        mov eax, dword ptr [ecx + 4]
        test eax, eax
        je hook_a46b0_a4759
        mov al, byte ptr [ecx + 0x1a]
        test al, al
        je hook_a46b0_a4759
        call CRemotePlayer::ApplySurfingMatrix
        mov esi, dword ptr [g_pNetGame]
        mov edx, dword ptr [g_hookSurfingIndex]
    hook_a46b0_a4759:
        inc edx
        cmp edx, 0x3ec
        mov dword ptr [g_hookSurfingIndex], edx
        jne hook_a46b0_a4700
    hook_a46b0_a4768:
        popad
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a4770
__declspec(naked) void GameHook_000a4770()
{
    // clang-format off
    __asm {
        cmp dword ptr [g_pGame], 0
        je hook_a4770_a47bb
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        test eax, eax
        je hook_a4770_a47bb
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::IsInVehicle
        test eax, eax
        je hook_a4770_a47bb
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::IsPassenger
        test eax, eax
        je hook_a4770_a47bb
        lea eax, [g_hookPassengerCameraPosition]
        ret
    hook_a4770_a47bb:
        mov edx, 0x56e090
        jmp edx
    }
    // clang-format on
}

// 0x000a47d0
__declspec(naked) void GameHook_000a47d0()
{
    // clang-format off
    __asm {
        mov eax,[esp+4]
        mov g_hookMarker,eax
        mov eax,[esp+8]
        mov g_hookMarkerArgument,eax
        pushad
        cmp g_hookMarker,0
        je override_all
        mov eax,g_hookMarker
        mov ecx,[eax+8]
        push ecx
        mov edx,g_hookMarker
        mov eax,[edx+4]
        push eax
        mov ecx,g_hookMarker
        mov edx,[ecx]
        push edx
        mov eax,g_hookMarker
        mov ecx,[eax+0x1c]
        push ecx
        call GameShouldSuppressMarker
        add esp,16
        test eax,eax
        je override_all
        mov edx,g_hookMarker
        mov dword ptr [edx+0x1c],0x4b64
    override_all:
        cmp g_hookSuppressAllMarkers,0
        je original
        mov eax,g_hookMarker
        mov dword ptr [eax+0x1c],0x4b64
    original:
        popad
        push -1
        push 0x83c931
        mov eax,0x538097
        jmp eax
    }
    // clang-format on
}

// clang-format on
// 0x000a4850
__declspec(naked) void GameHook_000a4850()
{
    // clang-format off
    __asm { mov eax,[esp]
        mov g_hookRenderReturn,eax
        pushad
        push 3
        push 0x4096aa
        call UnFuck
        mov eax,0x90909090
        mov ecx,0x4096aa
        mov word ptr [ecx],ax
        add esp,8
        mov byte ptr [ecx+2],al
        popad
        mov eax,0x533d30
        call eax
        pushad
        mov ax,word ptr g_hookRenderRestore
        mov edx,0x4096aa
        mov word ptr [edx],ax
        mov cl,byte ptr g_hookRenderRestore[2]
        mov byte ptr [edx+2],cl
        popad
        ret }
    // clang-format on
}

// 0x000a48a0
__declspec(naked) void GameHook_000a48a0()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookRenderReturn], eax
        mov dword ptr [g_hookRecordEcx18F5C8], ecx
        pushad
        popad
        mov eax, 0x5a2bd0
        jmp eax
    }
    // clang-format on
}

// 0x000a48c0
__declspec(naked) void GameHook_000a48c0()
{
    // clang-format off
    __asm {
        mov eax,[esp]
        mov g_hookRenderReturn,eax
        mov g_hookRenderObject,ecx
        pushad
        mov eax,g_hookRenderObject
        movsx ecx,word ptr [eax+0x22]
        cmp ecx,0xe02
        je patch
        mov edx,g_hookRenderObject
        movsx eax,word ptr [edx+0x22]
        cmp eax,0xe9f
        je patch
        mov ecx,g_hookRenderObject
        movsx edx,word ptr [ecx+0x22]
        cmp edx,0x2314
        je patch
        mov eax,g_hookRenderObject
        movsx ecx,word ptr [eax+0x22]
        cmp ecx,0x2313
        jne original
    patch:
        push 5
        push 0x71791f
        call UnFuck
        add esp,8
        mov edx,0x90909090
        mov eax,0x71791f
        mov [eax],edx
        mov [eax+4],dl
        popad
        mov eax,0x534030
        call eax
        pushad
        mov ecx,0x71791f
        mov edx,dword ptr g_hookObjectRestore
        mov [ecx],edx
        mov al,byte ptr g_hookObjectRestore[4]
        mov [ecx+4],al
        popad
        ret
    original:
        popad
        mov eax,0x534030
        jmp eax
    }
    // clang-format on
}

// 0x000a4960
__declspec(naked) void GameHook_000a4960()
{
    __asm pushad
    UnFuck((void*)0x858ba4, 4);
    UnFuck((void*)0x858f84, 4);
    g_hookSavedFontA = *(DWORD*)0x858ba4;
    g_hookSavedFontB = *(DWORD*)0x858f84;
    *(float*)0x858ba4 = 40.0f;
    *(float*)0x858f84 = 50.0f;
    // clang-format off
    __asm {
        popad
        mov eax,0x717d30
        call eax
        pushad
    }
    // clang-format on
    *(DWORD*)0x858ba4 = g_hookSavedFontA;
    *(DWORD*)0x858f84 = g_hookSavedFontB;
    __asm popad
    __asm ret
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a49d0
__declspec(naked) void GameHook_000a49d0()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookTrailerBackend], ecx
        pushad
        cmp dword ptr [g_pNetGame], 0
        je hook_a49d0_a4a90
        cmp dword ptr [g_vehicleDetachingTrailer], 0
        jne hook_a49d0_a4a90
        cmp dword ptr [g_hookTrailerBackend], 0
        je hook_a49d0_a4a90
        mov eax, dword ptr [g_hookTrailerBackend]
        fld dword ptr [eax + 0x4c0]
        fcomp dword ptr [g_objectScaleLowerBound]
        fnstsw ax
        test ah, 0x41
        jne hook_a49d0_a4a90
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetVehiclePool
        mov dword ptr [g_hookTrailerPool], eax
        mov ecx, dword ptr [g_hookTrailerBackend]
        mov edx, dword ptr [ecx + 0x4c4]
        push edx
        mov ecx, dword ptr [g_hookTrailerPool]
        call CVehiclePool::Find
        mov word ptr [g_hookTrailerId], ax
        movzx eax, word ptr [g_hookTrailerId]
        cmp eax, 0xffff
        je hook_a49d0_a4a90
        mov cx, word ptr [g_hookTrailerId]
        push ecx
        mov ecx, dword ptr [g_hookTrailerPool]
        call CVehiclePool::Get
        mov dword ptr [g_hookTrailerVehicle], eax
        cmp dword ptr [g_hookTrailerVehicle], 0
        je hook_a49d0_a4a90
        mov ecx, dword ptr [g_hookTrailerVehicle]
        call CVehicle::DriverIsPlayerPed
        test eax, eax
        jne hook_a49d0_a4a90
        mov edx, dword ptr [g_hookTrailerVehicle]
        cmp dword ptr [edx + 0x48], 0
        je hook_a49d0_a4a90
        popad
        ret
    hook_a49d0_a4a90:
        popad
        mov eax, 0x6a4400
        jmp eax
    }
    // clang-format on
}

// 0x000a4aa0
__declspec(naked) void GameHook_000a4aa0()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCapture0018E540], ecx
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F360], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018EAA0], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018E874], eax
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [g_hookCapture0018EB70], eax
        mov eax, dword ptr [esp + 0x14]
        mov dword ptr [g_hookCapture0018E818], eax
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [g_hookCapture0018E924], eax
        pushad
        popad
        push dword ptr [g_hookCapture0018E924]
        push dword ptr [g_hookCapture0018E818]
        push dword ptr [g_hookCapture0018EB70]
        push dword ptr [g_hookCapture0018E874]
        push dword ptr [g_hookCapture0018EAA0]
        push dword ptr [g_hookCapture0018F360]
        mov ecx, dword ptr [g_hookCapture0018E540]
        mov eax, 0x514970
        call eax
        pushad
        popad
        ret 0x18
    }
    // clang-format on
}

// 0x000a4b20
__declspec(naked) void GameHook_000a4b20()
{
    // clang-format off
    __asm {
        mov ebx, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F5E4], ebx
        mov ebx, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018E564], ebx
        mov ebx, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018E814], ebx
        pushad
        cmp dword ptr [g_pGame], 0
        je raw_a4b73
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        test eax, eax
        je raw_a4b73
        push offset g_hookAimRayTarget
        push offset g_hookAimRayOrigin
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::GetCameraAimRay
    raw_a4b73:
        popad
        mov ebx, 0x742300
        jmp ebx
    }
    // clang-format on
}

// 0x000a4b80
__declspec(naked) void GameHook_000a4b80()
{
    // clang-format off
    __asm {
        mov ebx, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F5E4], ebx
        mov ebx, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018E564], ebx
        mov ebx, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCapture0018E814], ebx
        mov ebx, dword ptr [esp + 0x10]
        mov dword ptr [g_hookCapture0018E8D4], ebx
        mov ebx, dword ptr [esp + 0x14]
        mov dword ptr [g_hookCapture0018F34C], ebx
        mov ebx, dword ptr [esp + 0x18]
        mov dword ptr [g_hookCapture0018E86C], ebx
        mov ebx, dword ptr [esp + 0x1c]
        mov dword ptr [g_hookCapture0018F368], ebx
        pushad
        cmp dword ptr [g_pGame], 0
        je raw_a4bfb
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        test eax, eax
        je raw_a4bfb
        push offset g_hookAimRayTarget
        push offset g_hookAimRayOrigin
        mov ecx, dword ptr [g_pGame]
        call CGame::GetPlayerPed
        mov ecx, eax
        call CPed::GetCameraAimRay
    raw_a4bfb:
        popad
        mov ebx, 0x73fb10
        jmp ebx
    }
    // clang-format on
}

// 0x000a4c10
__declspec(naked) void GameHook_000a4c10()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        push eax
        mov eax, 0x5618d0
        call eax
        pop edx
        pushad
        mov ecx, dword ptr [g_pGame]
        test ecx, ecx
        je hook_a4c2d
        call CGame::ProcessFrameLimiter
    hook_a4c2d:
        popad
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a4c30
__declspec(naked) void GameHook_000a4c30()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookObjectSavedStack], esp
        mov dword ptr [g_hookObjectBackend], ecx
        pushad
        mov ecx, dword ptr [g_hookObjectBackend]
        mov ebx, 0x546ff0
        call ebx
        mov dword ptr [g_hookObjectResult], eax
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a4c30_a4c81
        mov eax, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [eax + 0x14]
        test ecx, ecx
        je hook_a4c30_a4c81
        mov edx, dword ptr [g_hookObjectBackend]
        push edx
        call CObjectPool::Find
        test eax, eax
        mov dword ptr [g_hookObjectRotationWrapper], eax
        je hook_a4c30_a4c81
        mov ecx, eax
        call CObject::UpdateAttachedObjectRotation
    hook_a4c30_a4c81:
        popad
        mov eax, dword ptr [g_hookObjectResult]
        ret
    }
    // clang-format on
}

// 0x000a4c90
__declspec(naked) void GameHook_000a4c90()
{
    // clang-format off
    __asm {
        mov ecx, dword ptr [g_pGame]
        call CGame::IsMenuVisible
        test eax, eax
        je hook_a4ca0
        ret
    hook_a4ca0:
        mov edx, 0x69efc0
        jmp edx
    }
    // clang-format on
}

// 0x000a4cb0
__declspec(naked) void GameHook_000a4cb0()
{
    // clang-format off
    __asm {
        pushad
        popad
        mov eax, 0x61e3f0
        jmp eax
    }
    // clang-format on
}

// 0x000a4cc0
__declspec(naked) void GameHook_000a4cc0()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov edx, dword ptr [g_hookCapture0018F608]
        cmp eax, edx
        je context_a4cd5
        mov edx, 0x554230
        jmp edx
    context_a4cd5:
        mov edx, dword ptr [esp + 4]
        mov dword ptr [g_hookCapture0018F60C], edx
        mov edx, dword ptr [esp + 8]
        mov dword ptr [g_hookCapture0018F348], edx
        pushad
        mov eax, 0xb76870
        mov ecx, dword ptr [eax]
        mov dword ptr [g_hookCapture0018E7E4], ecx
        mov edx, dword ptr [eax + 4]
        mov dword ptr [g_hookCapture0018E7E8], edx
        mov eax, dword ptr [eax + 8]
        mov dword ptr [g_hookCapture0018E7EC], eax
        mov ecx, 0xb76870
        mov edx, dword ptr [g_hookPatchOverride151AD4]
        mov dword ptr [ecx], edx
        mov eax, dword ptr [g_hookPatchOverride151AD4+0x4]
        mov dword ptr [ecx + 4], eax
        mov edx, dword ptr [g_hookPatchOverride151AD4+0x8]
        mov dword ptr [ecx + 8], edx
        push 0x20
        push 0x5543c0
        call UnFuck
        add esp, 8
        mov eax, 0x90909090
        mov ecx, 0x5543c0
        mov dword ptr [ecx], eax
        mov dword ptr [ecx + 4], eax
        mov dword ptr [ecx + 8], eax
        mov dword ptr [ecx + 0xc], eax
        mov dword ptr [ecx + 0x10], eax
        mov word ptr [ecx + 0x14], ax
        mov edx, 0x90909090
        mov eax, 0x5543dc
        mov word ptr [eax], dx
        push dword ptr [g_hookCapture0018F348]
        push dword ptr [g_hookCapture0018F60C]
        mov edx, 0x554230
        call edx
        mov dword ptr [g_hookCapture0018F610], eax
        pop edx
        pop edx
        mov ecx, 0xb76870
        mov edx, dword ptr [g_hookCapture0018E7E4]
        mov dword ptr [ecx], edx
        mov eax, dword ptr [g_hookCapture0018E7E8]
        mov dword ptr [ecx + 4], eax
        mov edx, dword ptr [g_hookCapture0018E7EC]
        mov dword ptr [ecx + 8], edx
        mov eax, 0x5543c0
        mov ecx, dword ptr [g_hookRestore5543C0]
        mov dword ptr [eax], ecx
        mov edx, dword ptr [g_hookRestore5543C0+0x4]
        mov dword ptr [eax + 4], edx
        mov ecx, dword ptr [g_hookRestore5543C0+0x8]
        mov dword ptr [eax + 8], ecx
        mov edx, dword ptr [g_hookRestore5543C0+0xc]
        mov dword ptr [eax + 0xc], edx
        mov ecx, dword ptr [g_hookRestore5543C0+0x10]
        mov dword ptr [eax + 0x10], ecx
        mov dx, word ptr [g_hookRestore5543C0+0x14]
        mov word ptr [eax + 0x14], dx
    }
    *(WORD*)0x5543dc = g_hookRestore5543DC;
    __asm {
        popad
        mov eax, dword ptr [g_hookCapture0018F610]
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a4df0
__declspec(naked) void GameHook_000a4df0()
{
    // clang-format off
    __asm {
        mov eax, 0x553aa0
        call eax
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a4df0_a4e18
        mov eax, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [eax + 0x14]
        test ecx, ecx
        mov dword ptr [g_hookObjectDrawPool], ecx
        je hook_a4df0_a4e18
        call CObjectPool::Draw
    hook_a4df0_a4e18:
        mov ecx, dword ptr [g_debugScriptObjects]
        test ecx, ecx
        je hook_a4df0_a4e27
        call CObjectPool::Draw
    hook_a4df0_a4e27:
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a4e30
__declspec(naked) void GameHook_000a4e30()
{
    // clang-format off
    __asm {
        mov eax, 0x5531e0
        call eax
        mov eax, dword ptr [g_pNetGame]
        test eax, eax
        je hook_a4e30_a4e58
        mov eax, dword ptr [eax + 0x3de]
        mov ecx, dword ptr [eax + 0x14]
        test ecx, ecx
        mov dword ptr [g_hookObjectDrawPool], ecx
        je hook_a4e30_a4e58
        call CObjectPool::DrawLast
    hook_a4e30_a4e58:
        mov ecx, dword ptr [g_debugScriptObjects]
        test ecx, ecx
        je hook_a4e30_a4e67
        call CObjectPool::DrawLast
    hook_a4e30_a4e67:
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an address declaration only.
// 0x000a4e70
__declspec(naked) void GameHook_000a4e70()
{
    // clang-format off
    __asm {
        push esi
        mov esi, dword ptr [esp + 8]
        mov dword ptr [g_hookObjectDrawBackend], esi
        pushad
        cmp dword ptr [g_pNetGame], 0
        je hook_a4e70_a4f0e
        cmp dword ptr [g_hookObjectDrawBackend], 0
        je hook_a4e70_a4f0e
        mov eax, dword ptr [g_hookObjectDrawBackend]
        cmp dword ptr [eax], 0x866f60
        jne hook_a4e70_a4f0e
        mov ecx, dword ptr [g_hookObjectDrawBackend]
        mov edx, dword ptr [ecx + 0x1c]
        and edx, 0x80000000
        je hook_a4e70_a4f0e
        mov eax, dword ptr [g_hookObjectDrawBackend]
        push eax
        mov ecx, dword ptr [g_pNetGame]
        call CNetGame::GetObjectPool
        mov ecx, eax
        call CObjectPool::Find
        mov dword ptr [g_hookObjectDrawWrapper], eax
        cmp dword ptr [g_hookObjectDrawWrapper], 0
        je hook_a4e70_a4f0e
        mov ecx, dword ptr [g_hookObjectDrawWrapper]
        cmp dword ptr [ecx + 0x118b], 0
        jne hook_a4e70_a4f0b
        mov edx, dword ptr [g_hookObjectDrawWrapper]
        fld dword ptr [edx + 0x54]
        fcomp dword ptr [g_objectStreamingNearDistance]
        fnstsw ax
        test ah, 0x41
        je hook_a4e70_a4f0b
        mov eax, dword ptr [g_hookObjectDrawWrapper]
        movzx ecx, byte ptr [eax + 0x1199]
        test ecx, ecx
        je hook_a4e70_a4f0e
    hook_a4e70_a4f0b:
        popad
        pop esi
        ret
    hook_a4e70_a4f0e:
        cmp dword ptr [g_debugScriptObjects], 0
        je hook_a4e70_a4f85
        cmp dword ptr [g_hookObjectDrawBackend], 0
        je hook_a4e70_a4f85
        mov edx, dword ptr [g_hookObjectDrawBackend]
        cmp dword ptr [edx], 0x866f60
        jne hook_a4e70_a4f85
        mov eax, dword ptr [g_hookObjectDrawBackend]
        mov ecx, dword ptr [eax + 0x1c]
        and ecx, 0x80000000
        je hook_a4e70_a4f85
        mov edx, dword ptr [g_hookObjectDrawBackend]
        push edx
        mov ecx, dword ptr [g_debugScriptObjects]
        call CObjectPool::Find
        mov dword ptr [g_hookObjectDrawWrapper], eax
        cmp dword ptr [g_hookObjectDrawWrapper], 0
        je hook_a4e70_a4f85
        mov eax, dword ptr [g_hookObjectDrawWrapper]
        cmp dword ptr [eax + 0x118b], 0
        jne hook_a4e70_a4f82
        mov ecx, dword ptr [g_hookObjectDrawWrapper]
        fld dword ptr [ecx + 0x54]
        fcomp dword ptr [g_objectStreamingNearDistance]
        fnstsw ax
        test ah, 0x41
        jne hook_a4e70_a4f85
    hook_a4e70_a4f82:
        popad
        pop esi
        ret
    hook_a4e70_a4f85:
        popad
        mov esi, dword ptr [g_hookObjectDrawBackend]
        movsx eax, word ptr [esi + 0x22]
        mov edx, 0x5534b9
        jmp edx
    }
    // clang-format on
}

// 0x000a4fa0
BOOL GameShouldBlockVehicleDamage(void* vehicle, void* attacker, DWORD unused)
{
    (void)unused;
    if (!g_pNetGame || !g_pGame || !g_pGame->GetPlayerPed() || !g_pGame->GetPlayerPed()->IsInVehicle() || g_pGame->GetPlayerPed()->IsPassenger() ||
        g_pGame->GetPlayerPed()->GetVehicle() != vehicle)
        return FALSE;
    WORD id = GameResolveDamagePlayer(attacker);
    g_hookDamagePlayerId = id;
    if (id == 0xffff)
        return FALSE;
    CNetGame* net = (CNetGame*)g_pNetGame;
    CPlayerPool* players = net->GetPlayerPool();
    g_hookDamagePlayerPool = players;
    if (!players)
        return FALSE;
    if (net->settings->unknown22)
    {
        BYTE team = players->GetLocalPlayer()->GetTeam();
        if (team == 0xff)
            return FALSE;
        if (net->GetPlayerPool()->GetPlayer(id)->GetTeam() == team)
            return TRUE;
    }
    return FALSE;
}

// 0x000a5090
__declspec(naked) void GameHook_000a5090()
{
    // clang-format off
    __asm {
        mov g_hookVehicleDamageReceiver,ecx
        mov eax,[esp]
        mov g_hookVehicleDamageReturn,eax
        mov eax,[esp+4]
        mov g_hookVehicleDamageAttacker,eax
        mov eax,[esp+8]
        mov g_hookVehicleDamageWord,eax
        pushad
    }
    g_hookVehicleDamageBlocked = GameShouldBlockVehicleDamage((void*)g_hookVehicleDamageReceiver, (void*)g_hookVehicleDamageAttacker, g_hookVehicleDamageWord);
    __asm {
        popad
        cmp g_hookVehicleDamageBlocked,0
        je vehicle_damage_continue
        xor eax,eax
        ret 18h
    vehicle_damage_continue:
    }
    if (g_gameVersion == 1)
    {
        __asm {
            push -1
            mov eax,404cdch
            jmp eax
        }
    }
    else
    {
        __asm {
            push -1
            mov eax,404ce3h
            jmp eax
        }
    }
    // clang-format on
}

// 0x000a5100
__declspec(naked) void GameHook_000a5100()
{
    // clang-format off
    __asm {
        mov g_hookPedQueryThis,ecx
        mov eax,[esp+4]
        mov g_hookPedQueryPed,eax
        pushad
        cmp g_pNetGame,0
        je original
        call GameFindLocalPed
        cmp g_hookPedQueryPed,eax
        jne original
        mov eax,g_clientCrashPedContext
        movzx ecx,byte ptr [eax]
        test ecx,ecx
        je original
        popad
        xor eax,eax
        mov al,1
        ret 4
    original:
        popad
        sub esp,12
        push esi
        mov esi,ecx
        mov eax,0x4b35a6
        jmp eax
    }
    // clang-format on
}

// 0x000a5150
__declspec(naked) void GameHook_000a5150()
{
    // clang-format off
    __asm { mov eax,[esp+4]
        test eax,eax
        jz missing
        mov eax,0x6ff350
        jmp eax
    missing:
        ret }
    // clang-format on
}

// 0x000a5160
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int OfficialUnused_000a5160()
{
    return 2;
}

// 0x000a5170
void __stdcall GameRecordBulletHit(const CVector* origin, const CVector* target, const CVector* collision, void** entity)
{
    (void)target;
    memset(&g_hookBulletHitData, 0, sizeof(g_hookBulletHitData));
    g_hookBulletHitData.origin.x = origin->x;
    g_hookBulletHitData.origin.y = origin->y;
    g_hookBulletHitData.origin.z = origin->z;
    g_hookBulletHitData.target.x = collision->x;
    g_hookBulletHitData.target.y = collision->y;
    g_hookBulletHitData.target.z = collision->z;
    if (entity)
    {
        g_hookBulletHitEntity = *entity;
        if (g_hookBulletHitEntity && ((EntityBackendPrefix*)g_hookBulletHitEntity)->matrix)
        {
            if (!g_netStatsShotCompMode)
            {
                memset(&g_hookBulletInverseMatrix, 0, sizeof(g_hookBulletInverseMatrix));
                memset(&g_hookBulletOrthoMatrix, 0, sizeof(g_hookBulletOrthoMatrix));
                GameOrthoNormalizeRwMatrix(&g_hookBulletOrthoMatrix, ((EntityBackendPrefix*)g_hookBulletHitEntity)->matrix);
                GameInvertRwMatrix(&g_hookBulletInverseMatrix, &g_hookBulletOrthoMatrix);
                GameTransformPoint(&g_hookBulletHitData.offset, &g_hookBulletInverseMatrix, collision);
            }
            else
            {
                g_hookBulletHitData.offset.x = collision->x - ((EntityBackendPrefix*)g_hookBulletHitEntity)->matrix->position.x;
                g_hookBulletHitData.offset.y = collision->y - ((EntityBackendPrefix*)g_hookBulletHitEntity)->matrix->position.y;
                g_hookBulletHitData.offset.z = collision->z - ((EntityBackendPrefix*)g_hookBulletHitEntity)->matrix->position.z;
            }
            g_hookBulletHitData.entity = g_hookBulletHitEntity;
        }
    }
    g_pGame->GetPlayerPed()->SetBulletData(&g_hookBulletHitData);
}

// 0x000a5290
__declspec(naked) void GameHook_000a5290()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCapture0018F658], ecx
        pushad
        mov ecx, dword ptr [g_pGame]
        test ecx, ecx
        je raw_a52b2
        call CGame::UsingGamepad
        test eax, eax
        je raw_a52b2
        popad
        mov ecx, dword ptr [g_hookCapture0018F658]
        ret
    raw_a52b2:
        mov ecx, dword ptr [g_hookCapture0018F658]
        mov edx, 0x60dc50
        call edx
        popad
        mov ecx, dword ptr [g_hookCapture0018F658]
        ret
    }
    // clang-format on
}

// 0x000a52d0
__declspec(naked) void GameHook_000a52d0()
{
    // clang-format off
    _asm mov g_hookCapture0018F660, ecx
    _asm mov eax, [esp+4]
    _asm mov g_hookCapture0018F65C, eax
    _asm pushad

    if (g_pNetGame && g_pChat)
        g_pChat->AddDebugMessage("Joypad: %d LocalContext: %u UpdateCameraAim: %f %f %f", g_pGame->UsingGamepad(), g_hookLocalPedControl,
                                 ((CVector*)g_hookCapture0018F65C)->x, ((CVector*)g_hookCapture0018F65C)->y, ((CVector*)g_hookCapture0018F65C)->z);

    _asm mov ecx, g_hookCapture0018F660
    _asm push g_hookCapture0018F65C
    _asm mov eax, 0x50cb10
    _asm call eax
    _asm popad
    _asm ret 4
    // clang-format on
}

// 0x000a5350
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int OfficialUnused_000a5350()
{
    return 0;
}

// 0x000a5360
__declspec(naked) DWORD GameProcessShotLineOfSight(const CVector* origin, CVector* target, void* collision, void** entity, DWORD buildings, DWORD vehicles, DWORD peds,
                                                   DWORD objects, DWORD dummies, DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough)
{
    // clang-format off
    __asm {
        cmp g_netStatsShotCompMode,2
        push ebx
        mov ebx,[esp+0ch]
        push ebp
        mov ebp,[esp+0ch]
        push esi
        push edi
        je shot_los_backend
        mov eax,g_pedFiringContext
        test eax,eax
        je shot_los_backend
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        cmp g_pedFiringContext,eax
        je shot_los_backend
        mov eax,g_pedFiringData
        test eax,eax
        je shot_los_backend
        mov ecx,[eax+28h]
        test ecx,ecx
        je shot_los_backend
        cmp dword ptr [ecx],863c40h
        je shot_los_backend
        mov ecx,[ecx+14h]
        test ecx,ecx
        je shot_los_backend
        mov edx,g_netStatsShotCompMode
        test edx,edx
        jne shot_los_translation
        add eax,1ch
        push eax
        push ecx
        push offset g_hookAdjustedShotPoint
        call GameTransformPoint
        add esp,0ch
        jmp shot_los_endpoint
    shot_los_translation:
        mov ecx,[eax+28h]
        mov edx,[ecx+14h]
        fld dword ptr [edx+30h]
        fadd dword ptr [eax+1ch]
        fstp dword ptr [g_hookAdjustedShotPoint]
        mov ecx,[eax+28h]
        mov edx,[ecx+14h]
        fld dword ptr [edx+34h]
        fadd dword ptr [eax+20h]
        fstp dword ptr [g_hookAdjustedShotPoint+4]
        mov ecx,[eax+28h]
        mov edx,[ecx+14h]
        fld dword ptr [edx+38h]
        fadd dword ptr [eax+24h]
        fstp dword ptr [g_hookAdjustedShotPoint+8]
    shot_los_endpoint:
        fld dword ptr [g_hookAdjustedShotPoint]
        fsub dword ptr [ebp]
        fadd dword ptr [g_hookAdjustedShotPoint]
        fstp dword ptr [ebx]
        fld dword ptr [g_hookAdjustedShotPoint+4]
        fsub dword ptr [ebp+4]
        fadd dword ptr [g_hookAdjustedShotPoint+4]
        fstp dword ptr [ebx+4]
        fld dword ptr [g_hookAdjustedShotPoint+8]
        fsub dword ptr [ebp+8]
        fadd dword ptr [g_hookAdjustedShotPoint+8]
        fstp dword ptr [ebx+8]
    shot_los_backend:
        mov eax,[esp+40h]
        mov ecx,[esp+3ch]
        mov edx,[esp+38h]
        mov edi,[esp+20h]
        mov esi,[esp+1ch]
        push eax
        mov eax,[esp+38h]
        push ecx
        mov ecx,[esp+38h]
        push edx
        mov edx,[esp+38h]
        push eax
        mov eax,[esp+38h]
        push ecx
        mov ecx,[esp+38h]
        push edx
        push eax
        push ecx
        push edi
        push esi
        push ebx
        push ebp
        call GameProcessLineOfSightRaw
        mov g_hookShotLineResult,eax
        mov eax,g_netStatsShotCompMode
        add esp,30h
        cmp eax,2
        je shot_los_record_local
        mov eax,g_pedFiringContext
        test eax,eax
        je shot_los_return
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        cmp g_pedFiringContext,eax
        je shot_los_record_local
        mov eax,g_pedFiringData
        test eax,eax
        je shot_los_record_local
        mov ecx,[eax+28h]
        test ecx,ecx
        jne shot_los_record_local
        call GameFindLocalPed
        cmp [edi],eax
        je shot_los_clear_hit
        call GameFindLocalPed
        mov ecx,[eax+46ch]
        test ch,1
        je shot_los_record_local
        call GameFindLocalPed
        mov edx,[edi]
        cmp edx,[eax+58ch]
        jne shot_los_record_local
    shot_los_clear_hit:
        xor eax,eax
        mov [edi],eax
        pop edi
        mov [esi],eax
        mov [esi+4],eax
        mov [esi+8],eax
        pop esi
        pop ebp
        pop ebx
        ret
    shot_los_record_local:
        mov eax,g_pedFiringContext
        test eax,eax
        je shot_los_return
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        cmp g_pedFiringContext,eax
        jne shot_los_return
        push edi
        push esi
        push ebx
        push ebp
        call GameRecordBulletHit
    shot_los_return:
        mov eax,g_hookShotLineResult
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    }
    // clang-format on
}

// 0x000a5540
__declspec(naked) void GameHook_000a5540()
{
    // clang-format off
    __asm {
        mov eax,[esp+4]
        mov g_hookShotArguments,eax
        mov eax,[esp+8]
        mov [g_hookShotArguments+4],eax
        mov eax,[esp+0ch]
        mov [g_hookShotArguments+8],eax
        mov eax,[esp+10h]
        mov [g_hookShotArguments+12],eax
        mov eax,[esp+14h]
        mov [g_hookShotArguments+16],eax
        mov eax,[esp+18h]
        mov [g_hookShotArguments+20],eax
        mov eax,[esp+1ch]
        mov [g_hookShotArguments+24],eax
        mov eax,[esp+20h]
        mov [g_hookShotArguments+28],eax
        pushad
        call GameFindLocalPed
        cmp g_hookShotArguments,eax
        je shot_with_collision
        popad
        ret 20h
    shot_with_collision:
        mov eax,g_pNetGame
        test eax,eax
        je shot_fire_local
        mov eax,[eax+3deh]
        mov ecx,[eax+8]
        test ecx,ecx
        je shot_fire_local
        call CPlayerPool::ForceCollision
    shot_fire_local:
        mov ecx,g_pGame
        test ecx,ecx
        je shot_restore_collision
        call CGame::GetPlayerPed
        test eax,eax
        je shot_restore_collision
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        mov ecx,eax
        call CPed::FireWeapon
    shot_restore_collision:
        mov eax,g_pNetGame
        test eax,eax
        je shot_finished
        mov ecx,[eax+3deh]
        mov ecx,[ecx+8]
        test ecx,ecx
        je shot_finished
        call CPlayerPool::RestoreCollision
    shot_finished:
        popad
        ret 20h
    }
    // clang-format on
}

// 0x000a5600
__declspec(naked) void GameHook_000a5600()
{
    // clang-format off
    __asm {
        mov eax,[esp+4]
        mov g_hookShotArguments,eax
        pushad
        call GameFindLocalPed
        cmp g_hookShotArguments,eax
        je shot_three_local
        popad
        ret 0ch
    shot_three_local:
        mov ecx,g_pGame
        test ecx,ecx
        je shot_three_finished
        call CGame::GetPlayerPed
        test eax,eax
        je shot_three_finished
        mov ecx,g_pGame
        call CGame::GetPlayerPed
        mov ecx,eax
        call CPed::FireWeapon
    shot_three_finished:
        popad
        ret 0ch
    }
    // clang-format on
}

// 0x000a5650
__declspec(naked) void GameHook_000a5650()
{
    // clang-format off
    __asm {
        push ebp
        mov ebp,esp
        fld dword ptr [ebp+1ch]
        fmul dword ptr [g_frameScaleNumerator]
        fstp dword ptr [ebp+1ch]
        fld dword ptr [ebp+20h]
        fmul dword ptr [g_frameScaleNumerator]
        fstp dword ptr [ebp+20h]
        fld dword ptr [ebp+24h]
        fmul dword ptr [g_frameScaleNumerator]
        fstp dword ptr [ebp+24h]
        push dword ptr [ebp+24h]
        push dword ptr [ebp+20h]
        push dword ptr [ebp+1ch]
        push dword ptr [ebp+18h]
        push dword ptr [ebp+14h]
        push dword ptr [ebp+10h]
        push dword ptr [ebp+0ch]
        push dword ptr [ebp+8]
        mov edx,736010h
        call edx
        add esp,20h
        mov edx,7360d0h
        call edx
        pop ebp
        ret
    }
    // clang-format on
}

// Raw installed GTA ABI; void() is an installation-address type only.
// 0x000a56b0
BYTE __cdecl GameHook_000a56b0(GameEntityCollisionShape* first, GameEntityCollisionShape* second)
{
    g_hookCollisionFirst = *first;
    g_hookCollisionSecond = *second;
    g_hookCollisionResult = 0;
    // clang-format off
    _asm push second
    _asm push first
    _asm mov edx, 0x41ac40
    _asm call edx
    _asm mov g_hookCollisionResult, al
    _asm pop edx
    _asm pop edx
    // clang-format on
    CVector* position = (CVector*)second;
    if (position->x > 3000.0f || position->x < -3000.0f || position->y > 3000.0f || position->y < -3000.0f)
    {
        if (g_pNetGame && !g_hookCollisionResult)
        {
            if (((CNetGame*)g_pNetGame)->GetObjectPool()->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
        if (g_debugScriptObjects && !g_hookCollisionResult)
        {
            if (g_debugScriptObjects->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
        if (g_pNetGame && !((CNetGame*)g_pNetGame)->disableVehicleCollisions && !g_hookCollisionResult)
        {
            if (((CNetGame*)g_pNetGame)->GetVehiclePool()->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
    }
    return g_hookCollisionResult;
}

// 0x000a5820
__declspec(naked) void GameHook_000a5820()
{
    // clang-format off
    __asm {
        pushad
        cmp g_pNetGame,0
        je original
        mov eax,g_pNetGame
        movzx ecx,byte ptr [eax+0x232]
        test ecx,ecx
        je original
        popad
        xor eax,eax
        ret
    original:
        popad
        mov eax,0x41a990
        jmp eax
    }
    // clang-format on
}

// 0x000a5850
__declspec(naked) void GameHook_000a5850()
{
    // clang-format off
    __asm { mov eax,[esp+4]
        test eax,eax
        jz skip
        mov ecx,[eax+0xfc]
        cmp ecx,0
        jne skip
        mov edx,0x563f40
        jmp edx
    skip:
        mov eax,1
        ret }
    // clang-format on
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5870
__declspec(naked) void GameHook_000a5870()
{
    // clang-format off
    __asm {
        mov g_hookContactThis,ecx
        mov edx,[esp]
        mov g_hookContactReturn,edx
        mov edx,[esp+4]
        mov g_hookContactOther,edx
        pushad
        cmp g_pNetGame,0
        je original
        mov eax,g_pNetGame
        movzx ecx,byte ptr [eax+0x232]
        test ecx,ecx
        je original
        cmp g_hookContactThis,0
        je original
        cmp g_hookContactOther,0
        je original
        mov edx,g_hookContactOther
        movsx eax,word ptr [edx+0x22]
        cmp eax,400
        jl original
        mov ecx,g_hookContactOther
        movsx edx,word ptr [ecx+0x22]
        cmp edx,611
        jg original
        mov eax,g_hookContactThis
        cmp dword ptr [eax+0x460],0
        je original
        mov ecx,g_hookContactOther
        cmp dword ptr [ecx+0x460],0
        je original
        popad
        mov eax,0
        ret 8
    original:
        popad
        mov edx,0x6ace70
        jmp edx
    }
    // clang-format on
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5910
__declspec(naked) void GameHook_000a5910()
{
    // clang-format off
    __asm {
        mov g_hookContactThis,ecx
        mov edx,[esp]
        mov g_hookContactReturn,edx
        mov edx,[esp+4]
        mov g_hookContactOther,edx
        pushad
        cmp g_pNetGame,0
        je original
        mov eax,g_pNetGame
        movzx ecx,byte ptr [eax+0x232]
        test ecx,ecx
        je original
        cmp g_hookContactThis,0
        je original
        cmp g_hookContactOther,0
        je original
        mov edx,g_hookContactOther
        movsx eax,word ptr [edx+0x22]
        cmp eax,400
        jl original
        mov ecx,g_hookContactOther
        movsx edx,word ptr [ecx+0x22]
        cmp edx,611
        jg original
        mov eax,g_hookContactThis
        cmp dword ptr [eax+0x460],0
        je original
        mov ecx,g_hookContactOther
        cmp dword ptr [ecx+0x460],0
        je original
        popad
        mov eax,0
        ret 8
    original:
        popad
        mov edx,0x6bdea0
        jmp edx
    }
    // clang-format on
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a59b0
__declspec(naked) void GameHook_000a59b0()
{
    // clang-format off
    __asm {
        mov g_hookContactThis,ecx
        mov edx,[esp]
        mov g_hookContactReturn,edx
        mov edx,[esp+4]
        mov g_hookContactOther,edx
        pushad
        cmp g_pNetGame,0
        je original
        mov eax,g_pNetGame
        movzx ecx,byte ptr [eax+0x232]
        test ecx,ecx
        je original
        cmp g_hookContactThis,0
        je original
        cmp g_hookContactOther,0
        je original
        mov edx,g_hookContactOther
        movsx eax,word ptr [edx+0x22]
        cmp eax,400
        jl original
        mov ecx,g_hookContactOther
        movsx edx,word ptr [ecx+0x22]
        cmp edx,611
        jg original
        mov eax,g_hookContactThis
        cmp dword ptr [eax+0x460],0
        je original
        mov ecx,g_hookContactOther
        cmp dword ptr [ecx+0x460],0
        je original
        popad
        mov eax,0
        ret 8
    original:
        popad
        mov edx,0x6c8ae0
        jmp edx
    }
    // clang-format on
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5a50
__declspec(naked) void GameHook_000a5a50()
{
    // clang-format off
    __asm {
        mov g_hookContactThis,ecx
        mov edx,[esp]
        mov g_hookContactReturn,edx
        mov edx,[esp+4]
        mov g_hookContactOther,edx
        pushad
        cmp g_pNetGame,0
        je original
        mov eax,g_pNetGame
        movzx ecx,byte ptr [eax+0x232]
        test ecx,ecx
        je original
        cmp g_hookContactThis,0
        je original
        cmp g_hookContactOther,0
        je original
        mov edx,g_hookContactOther
        movsx eax,word ptr [edx+0x22]
        cmp eax,400
        jl original
        mov ecx,g_hookContactOther
        movsx edx,word ptr [ecx+0x22]
        cmp edx,611
        jg original
        mov eax,g_hookContactThis
        cmp dword ptr [eax+0x460],0
        je original
        mov ecx,g_hookContactOther
        cmp dword ptr [ecx+0x460],0
        je original
        popad
        mov eax,0
        ret 8
    original:
        popad
        mov edx,0x546d00
        jmp edx
    }
    // clang-format on
}

// Raw siren query returns AL. The one-shot path deliberately leaves upper EAX.
// 0x000a5af0
__declspec(naked) void GameHook_000a5af0()
{
    // clang-format off
    __asm {
        mov eax,g_hookSirenOnce
        test eax,eax
        je backend
        mov g_hookSirenOnce,0
        mov al,1
        ret
    backend:
        mov g_hookSirenVehicle,ecx
        mov edx,0x6d8470
        call edx
        mov g_hookSirenResult,al
        mov al,g_hookSirenResult
        test al,al
        jne finish
        pushad
        mov eax,g_pNetGame
        test eax,eax
        je restore
        mov eax,[eax+0x3de]
        mov ecx,[eax+0xc]
        test ecx,ecx
        je restore
        mov edx,g_hookSirenVehicle
        push edx
        call CVehiclePool::Find
        cmp ax,0xffff
        mov g_hookSirenVehicleId,ax
        je restore
        mov ecx,g_pNetGame
        mov edx,[ecx+0x3de]
        mov ecx,[edx+0xc]
        push eax
        call CVehiclePool::Get
        mov ecx,eax
        call CVehicle::HasSiren
        test eax,eax
        je restore
        mov g_hookSirenResult,1
    restore:
        popad
    finish:
        mov al,g_hookSirenResult
        ret
    }
    // clang-format on
}

// 0x000a5b80
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
__declspec(naked) void OfficialUnused_000a5b80()
{
    // clang-format off
    __asm { mov edx,0x72b850
        call edx
        ret }
    // clang-format on
}

// 0x000a5b90
__declspec(naked) void GameHook_000a5b90()
{
    // clang-format off
    __asm {
        mov edx,[esp+4]
        mov g_hookAudioArgument0,edx
        mov edx,[esp+8]
        mov g_hookAudioArgument1,edx
    }
    g_hookAudioSavedState = *(DWORD*)0xb72914;
    if (g_pGame && (*(BYTE**)g_pGame)[4])
        *(DWORD*)0xb72914 = 1;
    __asm {
        push g_hookAudioArgument1
        push g_hookAudioArgument0
        mov edx,0x505a00
        call edx
    }
    *(DWORD*)0xb72914 = g_hookAudioSavedState;
    __asm ret 8
    // clang-format on
}

// 0x000a5bf0
__declspec(naked) void GameHook_000a5bf0()
{
    // clang-format off
    __asm {
        cmp ebp,0
        jl custom_model_negative
        push esi
        push edi
        lea edi,[ebp+ebp*4]
        mov eax,0x4087f0
        jmp eax
    custom_model_negative:
        pop ebp
        pop ebx
        ret
    }
    // clang-format on
}

// 0x000a5c10
DWORD __cdecl GameFrameNodeNameHook(void* arg0, DWORD count, void* arg2)
{
    DWORD result = 0;
    if (count >= 24)
    {
        if (g_pGame)
        {
            _snprintf(g_gameFrameNodeError, 256, "SA-MP: FrameNode name was too long (%u). SA-MP must exit.", count);
            ShowWindow(g_inputGameWindow, SW_MINIMIZE);
            MessageBoxA(0, g_gameFrameNodeError, "SA-MP", MB_ICONWARNING);
        }
        // clang-format off
        __asm mov esp,0
        __asm int 3
        // clang-format on
    }
    // clang-format off
    __asm {
        push arg2
        push count
        push arg0
        mov edx, 0x72fa50
        call edx
        mov result, eax
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
    return result;
}

// 0x000a5c90
DWORD __cdecl GameDataReadHook(void* arg0, DWORD count, void* arg2)
{
    DWORD result = 0;
    if (g_gameCustomStreamRead)
    {
        g_gameStreamBuffer = calloc(1, count);
        GameReadStream(arg0, g_gameStreamBuffer, count);
        GameParseStreamData(g_gameStreamBuffer, count, arg2);
        if (g_gameStreamBuffer)
        {
            free(g_gameStreamBuffer);
            g_gameStreamBuffer = 0;
        }
        return (DWORD)arg0;
    }
    // clang-format off
    __asm {
        push arg2
        push count
        push arg0
        mov eax, 0x6f9fd0
        call eax
        mov result, eax
        pop eax
        pop eax
        pop eax
    }
    // clang-format on
    return result;
}

// Continue into GTA after its 44-byte local-frame allocation, forwarding the
// observed argument-byte override rather than translating this into a C++ call.
// 0x000a5d20
__declspec(naked) void GameHook_000a5d20()
{
    // clang-format off
    __asm { mov eax,[esp+0x14]
        test eax,eax
        jz original
        mov byte ptr [esp+0x20],1
    original:
        sub esp,0x2c
        mov eax,0x407c37
        jmp eax }
    // clang-format on
}

// Jump stubs of hooks the DLL no longer installs; no code reads them.
// 0x000a5d40
void GameWriteProtectedDword(DWORD address, DWORD value)
{
    BOOL(WINAPI * protect)(LPVOID, SIZE_T, DWORD, PDWORD) = VirtualProtect;
    DWORD oldProtection, ignoredProtection;
    protect((void*)address, 4, PAGE_EXECUTE_READWRITE, &oldProtection);
    *(DWORD*)address = value;
    protect((void*)address, 4, oldProtection, &ignoredProtection);
}

// 0x000a5d80
void GameInstallHook(DWORD address, DWORD function, DWORD storage, const BYTE* jumpCode, int size)
{
    DWORD oldProtect, ignored;
    VirtualProtect((void*)storage, 4, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(DWORD*)storage = function;
    VirtualProtect((void*)storage, 4, oldProtect, &ignored);
    VirtualProtect((void*)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    memcpy((void*)address, jumpCode, size);
    VirtualProtect((void*)address, size, oldProtect, &ignored);
}

// Opcode byte is passed through without restricting it to CALL/JMP.
// 0x000a5df0
// inline: patches.cpp expands the same definition (one COMDAT body)
inline void GameWriteProtectedRelativeBranch(DWORD address, DWORD target, BYTE opcode)
{
    BOOL(WINAPI * protect)(LPVOID, SIZE_T, DWORD, PDWORD) = VirtualProtect;
    DWORD oldProtection, ignoredProtection;
    protect((void*)address, 5, PAGE_EXECUTE_READWRITE, &oldProtection);
    *(BYTE*)address = opcode;
    *(DWORD*)(address + 1) = target - address - 5;
    protect((void*)address, 5, oldProtection, &ignoredProtection);
}

// 0x000a5e30
void GamePrepareHooks()
{
    UnFuck((void*)0x53eb13, 4);
    *(DWORD*)0x0053eb13 = g_gameLoopAddress - 0x53eb17;
    GameWriteProtectedRelativeBranch(0x0058fc53, (DWORD)GameHook_000a22c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0058fbbf, (DWORD)GameHook_000a22f0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053c104, (DWORD)GameHook_000a23a0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053e981, (DWORD)GameHook_000a23d0, 0xe8);
    GameWriteProtectedDword(0x0086d1b0, (DWORD)GameHook_000a3b90);
    GameWriteProtectedDword(0x0086c0f0, (DWORD)GameHook_000a3b90);
    GameWriteProtectedDword(0x0086c168, (DWORD)GameHook_000a3b90);
    GameWriteProtectedDword(0x0086c248, (DWORD)GameHook_000a3b90);
    GameWriteProtectedDword(0x0086c3a0, (DWORD)GameHook_000a3b90);
    GameWriteProtectedRelativeBranch(0x0053e930, (DWORD)GameHook_000a2200, 0xe8);
    return;
}

// 0x000a6020
void GameInstallHooks()
{
    GamePrepareHooks();
    GameInstallHook(0x4d3aa0, (DWORD)GameHook_000a3f30, 0x4d3934, g_gameHookJump00151a10, 10);
    GameInstallHook(0x4d4610, (DWORD)GameHook_000a3fe0, 0x4d4609, g_gameHookJump00151a1c, 7);
    GameWriteProtectedDword(0x0086d190, (DWORD)GameHook_000a26d0);
    GameWriteProtectedDword(0x0086c0d0, (DWORD)GameHook_000a29d0);
    GameWriteProtectedDword(0x0086d744, (DWORD)GameHook_000a2b50);
    GameWriteProtectedRelativeBranch(0x007330a2, (DWORD)GameHook_000a2ab0, 0xe8);
    GameWriteProtectedDword(0x0086d194, (DWORD)GameHook_000a3e50);
    GameWriteProtectedRelativeBranch(0x005689fd, (DWORD)GameHook_000a46b0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053ea03, (DWORD)GameHook_000a2370, 0xe8);
    GameWriteProtectedDword(0x00871148, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x008721c8, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871388, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871970, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x008716a8, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871550, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871800, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871b10, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00872398, (DWORD)GameHook_000a2e70);
    GameWriteProtectedDword(0x00871c50, (DWORD)GameHook_000a2e70);
    GameWriteProtectedRelativeBranch(0x00501b1d, (DWORD)GameHook_000a33c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x00501b42, (DWORD)GameHook_000a33c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x00501fc2, (DWORD)GameHook_000a33c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x00502067, (DWORD)GameHook_000a33c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x005021ae, (DWORD)GameHook_000a33c0, 0xe8);
    GameWriteProtectedRelativeBranch(0x005869bf, (DWORD)GameHook_000a3c60, 0xe8);
    GameWriteProtectedRelativeBranch(0x005759e4, (DWORD)GameHook_000a3c60, 0xe8);
    GameWriteProtectedRelativeBranch(0x00609a4e, (DWORD)GameHook_000a3c80, 0xe8);
    GameWriteProtectedRelativeBranch(0x004579c6, (DWORD)GameHook_000a3ca0, 0xe9);
    GameWriteProtectedRelativeBranch(0x0073c252, (DWORD)GameHook_000a3ad0, 0xe9);
    GameWriteProtectedRelativeBranch(0x0073ace2, (DWORD)GameHook_000a3ac0, 0xe8);
    GameWriteProtectedRelativeBranch(0x006f8cf8, (DWORD)GameHook_000a3b00, 0xe8);
    GameInstallHook(0x6402f0, (DWORD)GameHook_000a3580, 0x6919bb, g_gameHookJump0015197c, 7);
    GameInstallHook(0x63b8c0, (DWORD)GameHook_000a35e0, 0x63b8ba, g_gameHookJump00151984, 7);
    GameInstallHook(0x438576, (DWORD)GameHook_000a37c0, 0x4385aa, g_gameHookJump00151994, 7);
    GameInstallHook(0x584770, (DWORD)GameHook_000a37a0, 0x584a79, g_gameHookJump0015198c, 7);
    GameInstallHook(0x53c900, (DWORD)GameHook_000a3800, 0x53c8f1, g_gameHookJump001519b0, 7);
    GameInstallHook(0x4b5ac0, (DWORD)GameHook_000a3a70, 0x4b5abc, g_gameHookJump001519b8, 6);
    GameWriteProtectedRelativeBranch(0x004d41c0, (DWORD)GameHook_000a3b20, 0xe9);
    GameWriteProtectedRelativeBranch(0x004e7427, (DWORD)GameHook_000a3ec0, 0xe8);
    GameInstallHook(0x738f3a, (DWORD)GameHook_000a3ce0, 0x738b1b, g_gameHookJump001519e8, 6);
    GameInstallHook(0x738877, (DWORD)GameHook_000a3d20, 0x73885b, g_gameHookJump001519f0, 6);
    GameInstallHook(0x6a0050, (DWORD)GameHook_000a3d90, 0x6a0043, g_gameHookJump001519d4, 9);
    GameWriteProtectedRelativeBranch(0x006fded6, (DWORD)GameHook_000a4280, 0xe8);
    if (g_gameVersion == 1)
    {
        GameInstallHook(0x7fb020, (DWORD)GameHook_000a4190, 0x59c721, g_gameHookJump00151a34, 6);
        g_gameHookFarClipReturn = 0x7fb026;
    }
    else
    {
        GameInstallHook(0x7fb060, (DWORD)GameHook_000a4190, 0x59c721, g_gameHookJump00151a34, 6);
        g_gameHookFarClipReturn = 0x7fb066;
    }
    GameWriteProtectedRelativeBranch(0x006d0e7e, (DWORD)GameHook_000a42c0, 0xe8);
    GameWriteProtectedDword(0x00866fa8, (DWORD)GameHook_000a42d0);
    GameWriteProtectedRelativeBranch(0x00586c0a, (DWORD)GameHook_000a4770, 0xe8);
    GameInstallHook(0x538090, (DWORD)GameHook_000a47d0, 0x538084, g_gameHookJump00151a3c, 7);
    GameWriteProtectedRelativeBranch(0x00718599, (DWORD)GameHook_000a4960, 0xe8);
    GameWriteProtectedDword(0x00866f7c, (DWORD)GameHook_000a4850);
    GameWriteProtectedDword(0x00866f80, (DWORD)GameHook_000a48c0);
    GameWriteProtectedDword(0x008585e8, (DWORD)GameHook_000a48c0);
    GameWriteProtectedDword(0x00871218, (DWORD)GameHook_000a49d0);
    GameWriteProtectedDword(0x00871778, (DWORD)GameHook_000a49d0);
    GameWriteProtectedDword(0x008718d0, (DWORD)GameHook_000a49d0);
    GameWriteProtectedDword(0x00871a40, (DWORD)GameHook_000a49d0);
    GameWriteProtectedDword(0x00871be0, (DWORD)GameHook_000a49d0);
    GameWriteProtectedRelativeBranch(0x005648d3, (DWORD)GameHook_000a4c30, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053dfdd, (DWORD)GameHook_000a4df0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053e019, (DWORD)GameHook_000a4e30, 0xe8);
    GameInstallHook(0x5534b0, (DWORD)GameHook_000a4e70, 0x5534a6, g_gameHookJump00151a44, 9);
    GameWriteProtectedRelativeBranch(0x005342f9, (DWORD)GameHook_000a5150, 0xe8);
    GameInstallHook(0x4b35a0, (DWORD)GameHook_000a5100, 0x4b3433, g_gameHookJump00151a50, 6);
    GameWriteProtectedRelativeBranch(0x0041b02e, (DWORD)GameHook_000a56b0, 0xe8);
    GameWriteProtectedRelativeBranch(0x0041af80, (DWORD)GameHook_000a5820, 0xe8);
    GameWriteProtectedRelativeBranch(0x0041ab78, (DWORD)GameHook_000a5850, 0xe8);
    GameWriteProtectedDword(0x00871178, (DWORD)GameHook_000a5870);
    GameWriteProtectedDword(0x008716d8, (DWORD)GameHook_000a5870);
    GameWriteProtectedDword(0x008719a0, (DWORD)GameHook_000a5870);
    GameWriteProtectedDword(0x00871b40, (DWORD)GameHook_000a5870);
    GameWriteProtectedDword(0x008713b8, (DWORD)GameHook_000a5910);
    GameWriteProtectedDword(0x00871580, (DWORD)GameHook_000a5910);
    GameWriteProtectedDword(0x00871830, (DWORD)GameHook_000a59b0);
    GameWriteProtectedDword(0x008721f8, (DWORD)GameHook_000a5a50);
    GameWriteProtectedRelativeBranch(0x006e0954, (DWORD)GameHook_000a5af0, 0xe8);
    GameWriteProtectedRelativeBranch(0x006b2bcb, (DWORD)GameHook_000a5af0, 0xe8);
    GameWriteProtectedRelativeBranch(0x004f77da, (DWORD)GameHook_000a5af0, 0xe8);
    GameWriteProtectedDword(0x00872a74, (DWORD)GameHook_000a5b90);
    GameInstallHook(0x5674e0, (DWORD)GameHook_000a5d20, 0x5674db, g_gameHookJump00151a68, 6);
    return;
}

// 0x000a6d30
void GameInstallModelInfoHook()
{
    GameInstallHook(0x4087ea, (DWORD)GameHook_000a5bf0, 0x4087d7, g_gameCustomModelHookJump, 6);
}

// 0x000a6d50
void GameInstallShotHooks()
{
    GameWriteProtectedRelativeBranch(0x742495, (DWORD)GameHook_000a5540, 0xe8);
    GameWriteProtectedRelativeBranch(0x7424ec, (DWORD)GameHook_000a5540, 0xe8);
    GameWriteProtectedRelativeBranch(0x742548, (DWORD)GameHook_000a5540, 0xe8);
    GameWriteProtectedRelativeBranch(0x740721, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x740b69, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x736247, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x7424cb, (DWORD)GameHook_000a5600, 0xe8);
    GameWriteProtectedRelativeBranch(0x73ac4b, (DWORD)GameHook_000a5650, 0xe8);
}

// 0x000a6f00
void GameInstallVehicleDamageFilter()
{
    GameWriteProtectedRelativeBranch(0x6d7c90, (DWORD)GameHook_000a5090, 0xe9);
}
