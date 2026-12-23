#include "game/gta_types.h"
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
// 0x00113968
extern char g_gameEightByteName[9] = "SAMP03";
// 0x00113974
BYTE* g_aimInternalCameraMode = (BYTE*)0x00B6F1A8;
// 0x00113978
BYTE* g_clientCrashPedContext = (BYTE*)0x00B7CD74;
// 0x0011397c
WORD* g_hookCameraModeWord = (WORD*)0x00B6F858;
// 0x00113980: no code reads it
DWORD* g_hookUnusedSharedWord = (DWORD*)0x00B6B990;
// 0x00113984
extern float g_gameFarClipDistance = 1.4e+03f;
// 0x00113988
WORD g_hookFaultPlayerId = 0xFFFF;
// 0x0011398c
BYTE g_gameHookJumpProcess[6] = { 0xFF, 0x25, 0xD1, 0xBE, 0x53, 0x0 };
// 0x00113994
BYTE g_gameHookJumpEnterCarAsDriver[7] = { 0xFF, 0x25, 0xBB, 0x19, 0x69, 0x0, 0x90 };
// 0x0011399c
BYTE g_gameHookJumpLeaveCar[7] = { 0xFF, 0x25, 0xBA, 0xB8, 0x63, 0x0, 0x90 };
// 0x001139a4
BYTE g_gameHookJumpRadarColor[7] = { 0xFF, 0x25, 0x79, 0x4A, 0x58, 0x0, 0x90 };
// 0x001139ac
BYTE g_gameHookJumpCheat[7] = { 0xFF, 0x25, 0xAA, 0x85, 0x43, 0x0, 0x90 };
// 0x001139b4
BYTE g_gameHookJumpGatedCall[6] = { 0xFF, 0x25, 0x33, 0x14, 0x42, 0x0 };
// 0x001139bc
BYTE g_gameHookJumpFarClip[9] = { 0xFF, 0x25, 0x61, 0x36, 0x53, 0x0, 0x90, 0x90, 0x90 };
// 0x001139c8
BYTE g_gameHookJumpQuit[7] = { 0xFF, 0x25, 0xF1, 0xC8, 0x53, 0x0, 0x90 };
// 0x001139d0
BYTE g_gameHookJumpPedDamage[6] = { 0xFF, 0x25, 0xBC, 0x5A, 0x4B, 0x0 };
// 0x001139d8
BYTE g_gameHookJumpUnused502274[10] = { 0xFF, 0x25, 0x74, 0x22, 0x50, 0x0, 0x90, 0x90, 0x90, 0x90 };
// 0x001139e4
BYTE g_gameHookJumpVirtualCall[6] = { 0xFF, 0x25, 0x61, 0x38, 0x4C, 0x0 };
// 0x001139ec
BYTE g_gameHookJumpTextGet[9] = { 0xFF, 0x25, 0x43, 0x0, 0x6A, 0x0, 0x90, 0x90, 0x90 };
// 0x001139f8
BYTE g_gameHookJumpPedSay[7] = { 0xFF, 0x25, 0xD8, 0xFF, 0x5E, 0x0, 0x90 };
// 0x00113a00
BYTE g_gameHookJumpProjectileObject[6] = { 0xFF, 0x25, 0x1B, 0x8B, 0x73, 0x0 };
// 0x00113a08
BYTE g_gameHookJumpDetonatorProjectiles[6] = { 0xFF, 0x25, 0x5B, 0x88, 0x73, 0x0 };
// 0x00113a10
BYTE g_gameHookJumpTaskNullCheck[7] = { 0xFF, 0x25, 0x36, 0xA0, 0x63, 0x0, 0x90 };
// 0x00113a18
BYTE g_gameHookJumpUnused5EAB77[7] = { 0xFF, 0x25, 0x77, 0xAB, 0x5E, 0x0, 0x90 };
// 0x00113a20
BYTE g_gameHookJumpVehicleRemap[8] = { 0xFF, 0x25, 0x39, 0x88, 0x4C, 0x0, 0x90, 0x90 };
// 0x00113a28
BYTE g_gameHookJumpAddAnimation[10] = { 0xFF, 0x25, 0x34, 0x39, 0x4D, 0x0, 0x90, 0x90, 0x90, 0x90 };
// 0x00113a34
BYTE g_gameHookJumpBlendAnimation[7] = { 0xFF, 0x25, 0x9, 0x46, 0x4D, 0x0, 0x90 };
// 0x00113a3c
BYTE g_gameHookJumpBlendHierarchy[7] = { 0xFF, 0x25, 0xE5, 0x42, 0x4D, 0x0, 0x90 };
// 0x00113a44
BYTE g_gameHookJumpAddAnimationAndSync[6] = { 0xFF, 0x25, 0x29, 0x3B, 0x4D, 0x0 };
// 0x00113a4c
BYTE g_gameHookJumpRasterDestroy[6] = { 0xFF, 0x25, 0x21, 0xC7, 0x59, 0x0 };
// 0x00113a54
BYTE g_gameHookJumpLoadObjectInstance[7] = { 0xFF, 0x25, 0x84, 0x80, 0x53, 0x0, 0x90 };
// 0x00113a5c
BYTE g_gameHookJumpAddEntityToRenderList[9] = { 0xFF, 0x25, 0xA6, 0x34, 0x55, 0x0, 0x90, 0x90, 0x90 };
// 0x00113a68
BYTE g_gameHookJumpDamageAffectsPed[6] = { 0xFF, 0x25, 0x33, 0x34, 0x4B, 0x0 };
// 0x00113a70
BYTE g_gameHookJumpUnused6D84C6[8] = { 0xFF, 0x25, 0xC6, 0x84, 0x6D, 0x0, 0x90, 0x90 };
// 0x00113a78
BYTE g_gameCustomModelHookJump[6] = { 0xFF, 0x25, 0xD7, 0x87, 0x40, 0x0 };
// 0x00113a80
BYTE g_gameHookJumpVerticalLine[6] = { 0xFF, 0x25, 0xDB, 0x74, 0x56, 0x0 };
// 0x00113a88
float* g_gameRadarHeight = (float*)0x866b74;
// 0x00113a8c
float* g_gameRadarWidth = (float*)0x866b78;
// 0x00113a90
BYTE g_hookPedRestoreA[6] = { 0xD9, 0x96, 0x5C, 0x5, 0x0, 0x0 };
// 0x00113a98: no code reads it
BYTE g_hookPedUnusedRestoreA[6] = { 0xD9, 0x9E, 0x5C, 0x5, 0x0, 0x0 };
// 0x00113aa0: no code reads it
BYTE g_hookPedUnusedRestoreB[6] = { 0xD9, 0x9E, 0x5C, 0x5, 0x0, 0x0 };
// 0x00113aa8
BYTE g_hookPedRestoreB[6] = { 0xD9, 0x96, 0x5C, 0x5, 0x0, 0x0 };
// 0x00113ab0
BYTE g_hookPedRemoteRestore[5] = { 0xE8, 0x17, 0x88, 0xFF, 0xFF };
// 0x00113ab8: no code reads it
BYTE g_hookPedUnusedRemoteRestore[5] = { 0xE8, 0x9F, 0x37, 0xFF, 0xFF };
// 0x00113ac0
DWORD g_hookExitTaskArgument = 0xFFFFFFFF;
// 0x00113ac4
DWORD g_hookAnimationContinueA = 0x4D3AAA;
// 0x00113ac8
DWORD g_hookAnimationContinueB = 0x4D4617;
// 0x00113acc
DWORD g_hookBlendHierarchyContinue = 0x4D4417;
// 0x00113ad0
DWORD g_hookAnimationSyncContinue = 0x4D3B30;
// 0x00113ad4
WORD g_hookFoundAnimation = 0xFFFF;
// 0x00113ad8
DWORD g_hookKeepBuffer = 0x1;
// 0x00113adc
DWORD g_hookAllocateFunction = 0x7FB270;
// 0x00113ae0: no code reads it
WORD g_hookUnusedCapture151AC0 = 0xFFFF;
// 0x00113ae4
WORD g_hookLightsVehicleId = 0xFFFF;
// 0x00113ae8
BYTE g_hookRenderRestore[3] = { 0xFF, 0x52, 0x20 };
// 0x00113aec
BYTE g_hookObjectRestore[5] = { 0xE8, 0x3C, 0xFF, 0xFF, 0xFF };
// 0x00113af4
DWORD g_hookVisibilityCameraPosition[3] = { 0x0, 0x0, 0x41700000 };
// 0x00113b00
BYTE g_hookVisibilityRestoreA[22] = { 0x8B, 0xCE, 0xE8, 0x79, 0x1, 0xFE, 0xFF, 0x84, 0xC0, 0x74, 0xB5, 0x8B, 0xCE, 0xE8, 0xE, 0xB7, 0x1C, 0x0, 0x84, 0xC0, 0x75, 0xAA };
// 0x00113b18
WORD g_hookVisibilityRestoreB = 0x4774;
// 0x00113b1c
WORD g_hookDamagePlayerId = 0xFFFF;
// 0x00113b20: no code reads it
WORD g_hookUnusedPlayerId = 0xFFFF;
// 0x00113b24: no code reads it
float g_hookUnusedStep = 0.02f;
// 0x00113b28: no code reads it
float g_hookUnusedRate = 60.0f;
// 0x00113b2c
WORD g_hookSirenVehicleId = 0xFFFF;
DWORD* g_hookUnusedPoolPointer = (DWORD*)0x00B744A4;
// 0x0015178c
__declspec(selectany) CPlayerPool* g_hookDamagePlayerPool;
// 0x00151790
__declspec(selectany) DWORD g_hookVehicleDamageAttacker;
// 0x00151794
__declspec(selectany) DWORD g_hookVehicleDamageReceiver;
// 0x00151798
__declspec(selectany) DWORD g_hookVehicleDamageWord;
// 0x0015179c
__declspec(selectany) DWORD g_hookVehicleDamageBlocked;
// 0x001517a0
__declspec(selectany) DWORD g_hookVehicleDamageReturn;
// 0x001517ac
__declspec(selectany) GtaEntity* g_hookBulletHitEntity;
// 0x001506f8
__declspec(selectany) PedBulletData g_hookBulletHitData;
// 0x00150990
__declspec(selectany) CMatrix g_hookBulletInverseMatrix;
// 0x00150bc8
__declspec(selectany) CMatrix g_hookBulletOrthoMatrix;
// 0x001517d4
__declspec(selectany) DWORD g_hookShotArguments[8];
// 0x00150ce4
__declspec(selectany) CVector g_hookAdjustedShotPoint;
// 0x001517b0
__declspec(selectany) DWORD g_hookShotLineResult;
// 0x002ac9cc
__declspec(selectany) DWORD g_gameLoopAddress;
// 0x001516d4
__declspec(selectany) DWORD g_gameHookFarClipReturn;
// 0x00151630
__declspec(selectany) DWORD g_hookRadarIndex;
// 0x00151634
__declspec(selectany) DWORD g_hookCheatFunction;
// 0x00151618
__declspec(selectany) GtaPed* g_hookCameraPed;
// 0x001516a8
__declspec(selectany) DWORD g_hookRenderEsi;
// 0x001516ac
__declspec(selectany) DWORD g_hookRenderEbx;
// 0x001516d0
__declspec(selectany) DWORD g_hookFreedBuffer;
// 0x001516c8
__declspec(selectany) DWORD g_hookCachedBuffer;
// 0x001516d8
__declspec(selectany) DWORD g_hookSavedEsi;
// 0x0015172c
__declspec(selectany) DWORD g_hookRenderReturn;
// 0x0015173c
__declspec(selectany) DWORD g_hookSavedFontA;
// 0x00151740
__declspec(selectany) DWORD g_hookSavedFontB;
// 0x0015166c
__declspec(selectany) DWORD g_hookHudScaleX;
// 0x00151670
__declspec(selectany) DWORD g_hookHudScaleY;
// 0x00151674
__declspec(selectany) float g_hookHudWidth;
// 0x00151678
__declspec(selectany) float g_hookHudHeight;
// 0x000eca70
extern __declspec(selectany) const float g_hookHudScaleNumerator = 0.00221999991f;
// 0x002aca6c
__declspec(selectany) DWORD g_hookFogEnabled;
// 0x002aca70
__declspec(selectany) DWORD g_hookDisableFog;
// 0x001506c8
__declspec(selectany) GtaPed* g_hookCollisionPed;
// 0x00150a48
__declspec(selectany) CMatrix g_hookSavedMatrix;
// 0x00150c1c
__declspec(selectany) CVector g_hookSavedSpeed;
// 0x00151694
__declspec(selectany) DWORD g_hookHornArgument;
// 0x00151698
__declspec(selectany) DWORD g_hookHornThis;
// 0x00150c8c
__declspec(selectany) GtaVehicle* g_hookHornVehicle;
// 0x0015169c
__declspec(selectany) BYTE g_hookHornStatus;
// 0x0015162c
__declspec(selectany) DWORD g_hookAnimationReturn;
// 0x001506ec
__declspec(selectany) DWORD g_hookAnimationClump;
// 0x001516b0
__declspec(selectany) DWORD g_hookAnimationGroup;
// 0x001516b4
__declspec(selectany) DWORD g_hookAnimationId;
// 0x001516b8
__declspec(selectany) DWORD g_hookAnimationBlend;
// 0x00150cf8
__declspec(selectany) GtaPed* g_hookAnimationPed;
// 0x00150cf0
__declspec(selectany) DWORD g_hookAnimationLocalClump;
// 0x00151654
__declspec(selectany) DWORD g_hookAnimationType;
// 0x00151658
__declspec(selectany) DWORD g_hookQueuedAnimationGroup;
// 0x0015165c
__declspec(selectany) DWORD g_hookQueuedAnimationId;
// 0x00151660
__declspec(selectany) DWORD g_hookQueuedAnimationBlend;
// 0x00151734
__declspec(selectany) GtaEntity* g_hookRenderObject;
// 0x0015171c
__declspec(selectany) GtaMarker* g_hookMarker;
// 0x00151720
__declspec(selectany) DWORD g_hookMarkerArgument;
// 0x00151724
__declspec(selectany) DWORD g_hookSuppressAllMarkers;
// 0x0015167c
__declspec(selectany) BYTE g_hookHudPrepared;
// 0x0015167d
__declspec(selectany) BYTE g_hookCameraHudPrepared;
// 0x00151810
__declspec(selectany) DWORD g_hookAudioSavedState;
// 0x00151814
__declspec(selectany) DWORD g_hookAudioArgument0;
// 0x00151818
__declspec(selectany) DWORD g_hookAudioArgument1;
// 0x00151824
__declspec(selectany) DWORD g_hookVerticalLineReturn;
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
// 0x00151614
__declspec(selectany) BYTE g_hookSavedPlayer;
// 0x0015161c
__declspec(selectany) BYTE g_hookPlayerIndex;
// 0x00151628
__declspec(selectany) DWORD g_hookPedControlThis;
// 0x00151684
__declspec(selectany) DWORD g_hookWeaponResult;
// 0x00151688
__declspec(selectany) DWORD g_hookRestoreSkills;
// 0x0015168c
__declspec(selectany) DWORD g_hookLocalPedControl;
// 0x00151690
__declspec(selectany) DWORD g_hookRestoreKeys;
// 0x00150bc0
__declspec(selectany) BYTE g_hookSavedCameraMode;
// 0x00150730
__declspec(selectany) WORD g_hookSavedCameraModeWord;
// 0x00150978
__declspec(selectany) DWORD g_hookVehicleProcess;
// 0x00150a38
__declspec(selectany) GtaVehicle* g_hookControlVehicle;
// 0x00150bbc
__declspec(selectany) DWORD g_hookVehicleVtable;
// 0x00150a9c
__declspec(selectany) KeyPad* g_hookVehicleKeys;
// 0x00150aa0
__declspec(selectany) BYTE g_hookVehicleStatus;
// 0x00150c88
__declspec(selectany) DWORD g_hookVehicleLean;
// 0x00150a34
__declspec(selectany) DWORD g_hookVehicleLeanTarget;
// 0x001517f8
__declspec(selectany) GtaVehicle* g_hookContactThis;
// 0x001517fc
__declspec(selectany) GtaVehicle* g_hookContactOther;
// 0x00151800
__declspec(selectany) DWORD g_hookContactReturn;
// 0x00151804
__declspec(selectany) DWORD g_hookSirenVehicle;
// 0x00151808
__declspec(selectany) BYTE g_hookSirenResult;
// 0x0015180c
__declspec(selectany) DWORD g_hookSirenOnce;
// 0x001517a4
__declspec(selectany) DWORD g_hookPedQueryThis;
// 0x001517a8
__declspec(selectany) DWORD g_hookPedQueryPed;
// 0x00150984
__declspec(selectany) CVehicle* g_hookEnterVehicle;
// Observed first four DWORDs only, not a complete native allocation layout.
struct GameDamageResponsePrefix
{
    void* entity;
    float damage;
    DWORD bodyPart, weapon;
};
// 0x00150960
__declspec(selectany) DWORD g_hookPickupBackend;
// 0x00150734
__declspec(selectany) char* g_hookMenuTextResult;
// 0x00151710
__declspec(selectany) CVector g_hookPassengerCameraPosition;
// 0x001506e8
__declspec(selectany) GtaVehicle* g_hookTrailerBackend;
// 0x00150964
__declspec(selectany) CVehiclePool* g_hookTrailerPool;
// 0x00150958
__declspec(selectany) WORD g_hookTrailerId;
// 0x00151748
__declspec(selectany) CVehicle* g_hookTrailerVehicle;
// 0x00151768
__declspec(selectany) DWORD g_hookObjectSavedStack;
// 0x00151760
__declspec(selectany) GtaEntity* g_hookObjectBackend;
// 0x0015176c
__declspec(selectany) DWORD g_hookObjectResult;
// 0x00151764
__declspec(selectany) CObject* g_hookObjectRotationWrapper;
// 0x0015177c
__declspec(selectany) CObjectPool* g_hookObjectDrawPool;
// 0x00151780
__declspec(selectany) GtaEntity* g_hookObjectDrawBackend;
// 0x001516e0
__declspec(selectany) CObject* g_hookObjectDrawWrapper;
// 0x001516e8
__declspec(selectany) DWORD g_hookMaterialReturn;
// 0x001516dc
__declspec(selectany) GtaEntity* g_hookMaterialBackend;
// 0x001516e4
__declspec(selectany) CPlayerPool* g_hookMaterialPlayerPool;
// 0x0015170c
__declspec(selectany) DWORD g_hookSurfingIndex;
// 0x0015095c
__declspec(selectany) CRemotePlayer* g_hookSurfingRemote;
// 0x00150c28
__declspec(selectany) GameEntityCollisionShape g_hookCollisionFirst;
// 0x001506d4
__declspec(selectany) GameEntityCollisionShape g_hookCollisionSecond;
// 0x001517f4
__declspec(selectany) BYTE g_hookCollisionResult;
// 0x000ec410
extern __declspec(selectany) const float g_hookCollisionBoundHigh = 3000.0f;
// 0x00151638
__declspec(selectany) DWORD g_hookGatedCallEnabled;
// 0x00150c94
__declspec(selectany) DWORD g_hookRandomReturn;
// 0x00150a20
__declspec(selectany) DWORD g_hookRecordedReturn;
// 0x00151730
__declspec(selectany) DWORD g_hookRecordedObject;
// 0x001506a8
__declspec(selectany) DWORD g_hookCameraCallThis;
// 0x001506ac
__declspec(selectany) DWORD g_hookSpeechForceAudible;
// 0x001506cc
__declspec(selectany) DWORD g_hookFireOrigin;
// 0x001506f0
__declspec(selectany) DWORD g_hookSavedGunConstant;
// 0x001506f4
__declspec(selectany) DWORD g_hookVirtualCallResult;
// 0x0015072c
__declspec(selectany) DWORD g_hookOpenDoorIndex;
// 0x00150740
__declspec(selectany) DWORD g_hookOpenDoorRatio;
// 0x00150968
__declspec(selectany) CVector g_hookAimRayTarget;
// 0x0015097c
__declspec(selectany) DWORD g_hookFireEnd;
// 0x00150980
__declspec(selectany) DWORD g_hookCameraCallArgument4;
// 0x001509d4
__declspec(selectany) DWORD g_hookFireFlagA;
// 0x001509dc
__declspec(selectany) DWORD g_hookCameraCallArgument2;
// 0x00150a30
__declspec(selectany) DWORD g_hookSpeechId;
// 0x00150a3c
__declspec(selectany) DWORD g_hookFireVictim;
// 0x00150a8c
__declspec(selectany) DWORD g_hookCameraCallArgument5;
// 0x00150a90
__declspec(selectany) DWORD g_hookSpeechFrontend;
// 0x00150ba8
__declspec(selectany) CVector g_hookAimRayOrigin;
// 0x00150c08
__declspec(selectany) DWORD g_hookCameraCallArgument1;
// 0x00150c0c
__declspec(selectany) DWORD g_hookSpeechProbability;
// 0x00150c10
__declspec(selectany) DWORD g_hookOpenDoorReturn;
// 0x00150c18
__declspec(selectany) DWORD g_hookRemapVehicle;
// 0x00150c84
__declspec(selectany) DWORD g_hookAnimationHierarchy;
// 0x00150cd8
__declspec(selectany) DWORD g_hookCameraCallArgument3;
// 0x00150ce0
__declspec(selectany) DWORD g_hookOpenDoorComponent;
// 0x00150cf4
__declspec(selectany) DWORD g_hookVirtualCallThis;
// 0x001514a4
__declspec(selectany) DWORD g_hookSpeechOverrideSilence;
// 0x001514a8
__declspec(selectany) DWORD g_hookSpeechDelay;
// 0x001514b4
__declspec(selectany) DWORD g_hookFireTarget;
// 0x001514b8
__declspec(selectany) DWORD g_hookRemapIndex;
// 0x001514bc
__declspec(selectany) DWORD g_hookOpenDoorPlaySound;
// 0x001514c8
__declspec(selectany) DWORD g_hookCameraCallArgument0;
// 0x001514d0
__declspec(selectany) DWORD g_hookFireFlagB;
// 0x001514e4
__declspec(selectany) DWORD g_hookGunTaskResult;
// 0x001516c0
__declspec(selectany) DWORD g_hookAnimationSyncSource;
// 0x001516c4
__declspec(selectany) DWORD g_hookAnimationKey;
// 0x001516fc
__declspec(selectany) void* g_hookOpenDoorPed;
// 0x00151700
__declspec(selectany) GtaVehicle* g_hookLightsVehicle;
// 0x00151704
__declspec(selectany) CVehiclePool* g_hookLightsVehiclePool;
// 0x00151708
__declspec(selectany) CVehicle* g_hookLightsClientVehicle;
// 0x0015174c
__declspec(selectany) DWORD g_hookFirePed;
// 0x001517c0
__declspec(selectany) DWORD g_hookTargetingPed;
// 0x001517c4
__declspec(selectany) CVector* g_hookAimCoords;
// 0x001517c8
__declspec(selectany) DWORD g_hookAimCoordsCamera;
// Additional native control/camera/patch callbacks and their shared aggregates.
// 0x001509e0
__declspec(selectany) CMatrix g_hookAimOffsetMatrix;
// 0x00150c40
__declspec(selectany) CMatrix g_hookMountedMatrix;
// 0x001506b0
__declspec(selectany) DWORD g_hookAbortPriority;
// 0x001506b4
__declspec(selectany) DWORD g_hookAimCameraOrientation;
// 0x0015094c
__declspec(selectany) DWORD g_hookVisibilitySavedCamera[3];
// 0x00150974
__declspec(selectany) DWORD g_hookAimCamera;
// 0x00150a94
__declspec(selectany) DWORD g_hookAimCameraSpeed;
// 0x00150c14
__declspec(selectany) DWORD g_hookConvertBuffer;
// 0x00150cdc
__declspec(selectany) CameraAim* g_hookAimCameraAim;
// 0x001514a0
__declspec(selectany) DWORD g_hookAimCameraSpeedTarget;
// 0x001514ac
__declspec(selectany) DWORD g_hookConvertArgument;
// 0x001514b0
__declspec(selectany) DWORD g_hookVisibilityDistance;
// 0x001514c0
__declspec(selectany) DWORD g_hookAimCameraTarget;
// 0x001514c4
__declspec(selectany) DWORD g_hookAimCameraReturn;
// 0x001514cc
__declspec(selectany) DWORD g_hookAbortEvent;
// 0x001514e8
__declspec(selectany) GtaVehicle* g_hookAimCameraVehicle;
// 0x001515f4
__declspec(selectany) DWORD g_hookPlayerOnFootTask;
// 0x001515f8
__declspec(selectany) DWORD g_hookConvertModel;
// 0x00151770
__declspec(selectany) DWORD g_hookVisibilityEntity;
// 0x00151774
__declspec(selectany) DWORD g_hookVisibilityArgument;
// 0x00151778
__declspec(selectany) DWORD g_hookVisibilityResult;
// 0x002aca50
__declspec(selectany) DWORD g_clientPreviousRenderState;
// 0x002aca54
__declspec(selectany) DWORD g_clientRenderCaller;
// 0x002aca58
__declspec(selectany) DWORD g_clientRenderState;
// 0x002aca5c
__declspec(selectany) DWORD g_clientRenderValue;
// 0x00151610
__declspec(selectany) DWORD g_hookIgnoreNextExit;
// 0x001506b8
__declspec(selectany) DWORD g_hookExitTask;
// 0x0015073c
__declspec(selectany) CVehiclePool* g_hookEventVehiclePool;
// 0x001506d0
__declspec(selectany) WORD g_hookEventVehicleId;
// 0x001509d0
__declspec(selectany) CVehicle* g_hookExitVehicle;
// 0x00150c80
__declspec(selectany) CLocalPlayer* g_hookEventLocalPlayer;
// 0x00150c98
__declspec(selectany) CMatrix g_hookExitMatrix;
// 0x000ea634
extern __declspec(selectany) const float g_hookTrainExitOffset = 2.5f;
// 0x00150724
__declspec(selectany) DWORD g_hookQuitDeadline;
// 0x001516a0
__declspec(selectany) void* g_hookDamageResponse;
// 0x001516a4
__declspec(selectany) GtaPed* g_hookDamagePed;
// 0x00150a28
__declspec(selectany) DWORD g_hookPedSavedHealth;
// 0x001514e0
__declspec(selectany) CPlayerPool* g_hookFaultPlayerPool;
// 0x0015098c
__declspec(selectany) CRemotePlayer* g_hookFaultRemotePlayer;
// 0x001516cc
__declspec(selectany) void* g_devicePlateTexture;
// 0x001514f0
__declspec(selectany) char g_gameFrameNodeError[256];
// 0x0015181c
__declspec(selectany) bool g_gameCustomStreamRead;
// 0x00151820
__declspec(selectany) void* g_gameStreamBuffer;

// Yield before entering the original game update routine.
// 0x000a23e0
__declspec(naked) void GameUpdateYieldHook()
{
    // clang-format off
    __asm { push 1
        call dword ptr [Sleep]
        mov edx,0x561a80
        jmp edx }
    // clang-format on
}

// The comparison and repeated division retain x87 precision until the final
// float store. A rounded float ratio changes the native 16:10 boundary.
// 0x000a23f0
// Not called.
__declspec(naked) void GameDiscardFrameHook()
{
    // clang-format off
    __asm { add esp,0x190
        ret }
    // clang-format on
}

// 0x000a2400
void GamePrepareHudDraw()
{
    if (!g_hookHudAspectFix)
        return;
    g_hookHudScaleX = *(DWORD*)0x859520;
    g_hookHudScaleY = *(DWORD*)0x859524;
    g_hookHudWidth = (float)g_pGame->GetScreenWidth();
    g_hookHudHeight = (float)g_pGame->GetScreenHeight();
    if (g_pGame->GetScreenWidth() > 0 && g_pGame->GetScreenHeight() > 0)
    {
        if (g_hookHudWidth / g_hookHudHeight >= 1.6f)
        {
            *g_gameRadarHeight = 82.0f;
            *g_gameRadarWidth = 96.0f;
            *(float*)0x859524 = 0.00242f;
            *(float*)0x859520 = g_hookHudScaleNumerator / (g_hookHudWidth / g_hookHudHeight);
            g_hookHudPrepared = 1;
        }
        else
        {
            *g_gameRadarHeight = 76.0f;
            *g_gameRadarWidth = 94.0f;
        }
    }
}

// 0x000a24c0
void GameRestoreHudDraw()
{
    if (g_hookHudPrepared == 1)
    {
        *(DWORD*)0x859520 = g_hookHudScaleX;
        *(DWORD*)0x859524 = g_hookHudScaleY;
        *g_gameRadarHeight = 76.0f;
        *g_gameRadarWidth = 94.0f;
        g_hookHudPrepared = 0;
    }
}

// 0x000a2500
__declspec(naked) void GameRadarDrawHook()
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
// 0x000a2550
__declspec(naked) void GameCrosshairDrawHook()
{
    _asm pushad
    g_hookCameraHudPrepared = 0;
    if (g_pGame && g_pGame->GetPlayerPed() && g_pGame->GetPlayerPed()->GetCameraMode() == 0x35)
    {
        GamePrepareHudDraw();
        g_hookCameraHudPrepared = 1;
    }
    _asm popad
    _asm mov edx, 0x58e020
    _asm call edx
    _asm pushad
    if (g_hookCameraHudPrepared)
    {
        GameRestoreHudDraw();
        g_hookCameraHudPrepared = 0;
    }
    _asm popad
    _asm ret
}

// 0x000a2600
__declspec(naked) void GamePlayerPosesHook()
{
    _asm mov edx, 0x563430
    _asm call edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->GetPlayerPool())
        g_pNetGame->GetPlayerPool()->ProcessPosesAndAccessories();
    _asm popad
    _asm ret
}

// 0x000a2630
__declspec(naked) void GameCameraProcessHook()
{
    _asm pushad
    if (g_pGame)
        g_pGame->GetCamera()->SetToOwner();
    _asm popad
    _asm mov eax, 0x52b730
    _asm jmp eax
}

// 0x000a2660
void GameProcessHook()
{
    if (g_pGame)
        g_pGame->ProcessFrameLimiter();
    if (g_pNetGame)
    {
        CObjectPool* objects = g_pNetGame->GetObjectPool();
        if (objects)
        {
            __try
            {
                g_pNetGame->GetObjectPool()->Process();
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
        CVehiclePool* vehicles = g_pNetGame->GetVehiclePool();
        if (vehicles)
            vehicles->ConstructLicensePlates();
    }
    if (g_pNetGame)
    {
        CObjectPool* objects = g_pNetGame->GetObjectPool();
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
        CTextDrawPool* textdraws = g_pNetGame->GetTextDrawPool();
        if (textdraws)
            textdraws->CreatePreviews();
    }
}

// 0x000a27c0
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
            g_hookFaultPlayerPool = g_pNetGame->GetPlayerPool();
            if (g_hookFaultPlayerPool)
            {
                g_hookFaultPlayerId = g_hookFaultPlayerPool->Find(g_hookCameraPed);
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

// 0x000a28c0
__declspec(naked) void GameDisablePedControlCalls()
{
    memset((void*)0x6884c4, 0x90, 6);
    memset((void*)0x688200, 0x90, 6);
    _asm ret
}

// 0x000a28e0
__declspec(naked) void GameRestorePedControlCalls()
{
    memcpy((void*)0x6884c4, g_hookPedRestoreA, 6);
    memcpy((void*)0x688200, g_hookPedRestoreB, 6);
    _asm ret
}

// 0x000a2920
void GameDisablePedRemoteCall()
{
    // GTA SA virtual address: five-byte call site; page remains writable.
    UnFuck((void*)0x5e92f4, 5);
    memset((void*)0x5e92f4, 0x90, 5);
}

// 0x000a2940
void GameRestorePedRemoteCall()
{
    // Native restore does not call VirtualProtect or flush the instruction cache.
    memcpy((void*)0x5e92f4, g_hookPedRemoteRestore, 5);
}

// Raw entry: ECX=GTA ped; the body runs between PUSHAD and POPAD.
// 0x000a2960
__declspec(naked) void GamePlayerPedProcessControlHook()
{
    _asm mov g_hookCameraPed, ecx
    _asm pushad

    g_hookCollisionPed = g_hookCameraPed;
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex(g_hookCameraPed);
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
        g_hookPedSavedHealth = *(DWORD*)&g_hookCollisionPed->health;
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
        if (g_pNetGame && g_pNetGame->pools->players->local->m_state.active)
        {
            CNetGameSettings* settings = g_pNetGame->settings;
            if (g_pGame->GetPlayerPed()->HasExceededWorldBoundries(settings->worldBounds[0], settings->worldBounds[1], settings->worldBounds[2], settings->worldBounds[3]) && !g_pGame->GetCurrentInterior() &&
                !(g_hookCollisionPed->pedFlags & GTA_PED_IN_VEHICLE) && (g_hookCollisionPed->pedFlags & 3))
            {
                g_hookVehicleKeys = KeyStuff::GetInternalKeys();
                g_hookVehicleKeys->keys1[PAD_SQUARE] = 0xff;
                g_hookVehicleKeys->keys2[PAD_SQUARE] = 0;
            }
        }
        if (g_pGame->GetPlayerPed())
        {
            if (g_pGame->GetPlayerPed()->m_bBlockCrouchKey)
            {
                g_hookVehicleKeys = KeyStuff::GetInternalKeys();
                g_hookVehicleKeys->keys1[PAD_SHOCK_LEFT] = 0;
                g_hookVehicleKeys->keys2[PAD_SHOCK_LEFT] = 0;
            }
            if (g_pGame->GetPlayerPed()->m_bBlockJumpKey)
            {
                g_hookVehicleKeys = KeyStuff::GetInternalKeys();
                g_hookVehicleKeys->keys1[PAD_SQUARE] = 0;
                g_hookVehicleKeys->keys2[PAD_SQUARE] = 0;
            }
            if (g_pGame->GetPlayerPed()->m_bBlockSprintKey)
            {
                g_hookVehicleKeys = KeyStuff::GetInternalKeys();
                g_hookVehicleKeys->keys1[PAD_CROSS] = 0;
                g_hookVehicleKeys->keys2[PAD_CROSS] = 0;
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

// 0x000a2c60
__declspec(naked) void GameCivilianPedProcessControlHook()
{
    _asm mov g_hookCameraPed, ecx
    _asm pushad
    g_hookCollisionPed = g_hookCameraPed;
    if ((g_hookCollisionPed->physicalFlags & 0x40000) && (g_hookCollisionPed->physicalFlags & 0x800000) && (g_hookCollisionPed->physicalFlags & 0x200000))
    {
        g_hookCollisionPed->moveSpeed.x = 0.0f;
        g_hookCollisionPed->moveSpeed.y = 0.0f;
    }
    if (g_hookCollisionPed->matrix)
    {
        memcpy(&g_hookSavedMatrix, g_hookCollisionPed->matrix, sizeof(CMatrix));
        g_hookSavedSpeed.x = g_hookCollisionPed->moveSpeed.x;
        g_hookSavedSpeed.y = g_hookCollisionPed->moveSpeed.y;
        g_hookSavedSpeed.z = g_hookCollisionPed->moveSpeed.z;
    }
    _asm mov ecx, g_hookCameraPed
    _asm mov edx, 0x5ddbf0
    _asm call edx
    if ((g_hookCollisionPed->physicalFlags & 0x40000) && (g_hookCollisionPed->physicalFlags & 0x800000) && (g_hookCollisionPed->physicalFlags & 0x200000))
    {
        if (g_hookCollisionPed->matrix)
        {
            g_hookCollisionPed->matrix->position.x = g_hookSavedMatrix.position.x;
            g_hookCollisionPed->matrix->position.y = g_hookSavedMatrix.position.y;
            g_hookCollisionPed->matrix->position.z = g_hookSavedMatrix.position.z;
        }
        g_hookCollisionPed->moveSpeed.x = 0.0f;
        g_hookCollisionPed->moveSpeed.y = 0.0f;
    }
    _asm popad
    _asm ret
}

// 0x000a2d40
__declspec(naked) void GameWeaponSkillHook()
{
    _asm mov g_hookCameraPed, ecx
    g_hookCollisionPed = g_hookCameraPed;
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex(g_hookCameraPed);
    if (g_hookCameraPed && g_hookPlayerIndex && !g_hookSavedPlayer)
    {
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(g_hookPlayerIndex);
        g_hookRestoreSkills = 1;
    }
    _asm mov ecx, g_hookCameraPed
    _asm movsx eax, byte ptr [ecx + 0x718]
    _asm imul eax, eax, 0x1c
    _asm mov eax, [eax + ecx + 0x5a0]
    _asm push eax
    _asm mov edx, 0x5e3b60
    _asm call edx
    _asm mov g_hookWeaponResult, eax
    if (g_hookRestoreSkills)
    {
        AimStuff::ApplyLocalSkills();
        g_hookRestoreSkills = 0;
    }
    _asm mov eax, g_hookWeaponResult
    _asm ret
}

// 0x000a2de0
__declspec(naked) void GameUseGunSetPedPositionHook()
{
    _asm mov g_hookPedControlThis, ecx
    _asm mov eax, [esp + 4]
    _asm mov g_hookCameraPed, eax
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex(g_hookCameraPed);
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
        _asm mov ecx, g_hookPedControlThis
        _asm push g_hookCameraPed
        _asm mov eax, 0x624ed0
        _asm call eax
        *g_aimInternalCameraMode = g_hookSavedCameraMode;
        *g_hookCameraModeWord = g_hookSavedCameraModeWord;
        AimStuff::ApplyLocalSkills();
        AimStuff::ApplyLocalCamera();
        *g_clientCrashPedContext = 0;
        AimStuff::ApplyLocalAim();
        KeyStuff::ApplyLocalKeys();
    }
    else
    {
        g_hookLocalPedControl = 1;
        _asm mov ecx, g_hookPedControlThis
        _asm push g_hookCameraPed
        _asm mov eax, 0x624ed0
        _asm call eax
        g_hookLocalPedControl = 0;
    }
    _asm ret 4
}

// 0x000a2f60
__declspec(naked) void GameUseGunProcessPedHook()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookPedControlThis], ecx
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCameraPed], eax
    }
    UnFuck((void*)0x858ef0, 4);
    g_hookSavedGunConstant = *(DWORD*)0x858ef0;
    *(float*)0x858ef0 = 2.0f;
    __asm {
        mov ecx, dword ptr [g_hookPedControlThis]
        push dword ptr [g_hookCameraPed]
        mov eax, 0x62a380
        call eax
        mov dword ptr [g_hookGunTaskResult], eax
    }
    *(DWORD*)0x858ef0 = g_hookSavedGunConstant;
    __asm {
        mov eax, dword ptr [g_hookGunTaskResult]
        ret 4
    }
    // clang-format on
}

// 0x000a2fc0
__declspec(naked) void GamePlayerOnFootAbortHook()
{
    _asm mov g_hookPlayerOnFootTask, ecx
    _asm mov eax, [esp + 4]
    _asm mov g_hookCameraPed, eax
    _asm mov eax, [esp + 8]
    _asm mov g_hookAbortPriority, eax
    _asm mov eax, [esp + 0xc]
    _asm mov g_hookAbortEvent, eax
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex(g_hookCameraPed);
    if (g_hookCameraPed && g_hookPlayerIndex && !g_hookSavedPlayer)
    {
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(g_hookPlayerIndex);
        _asm push g_hookAbortEvent
        _asm push g_hookAbortPriority
        _asm push g_hookCameraPed
        _asm mov ecx, g_hookPlayerOnFootTask
        _asm mov edx, 0x6857e0
        _asm call edx
        AimStuff::ApplyLocalSkills();
    }
    else
    {
        _asm push g_hookAbortEvent
        _asm push g_hookAbortPriority
        _asm push g_hookCameraPed
        _asm mov ecx, g_hookPlayerOnFootTask
        _asm mov edx, 0x6857e0
        _asm call edx
    }
    _asm ret 0xc
}

// 0x000a3070
__declspec(naked) void GamePlayerOnFootProcessPedHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookCameraPed, eax
    _asm mov g_hookPlayerOnFootTask, ecx
    g_hookSavedPlayer = *g_clientCrashPedContext;
    g_hookPlayerIndex = GameFindPlayerPedIndex(g_hookCameraPed);
    if (g_hookCameraPed && g_hookPlayerIndex && !g_hookSavedPlayer)
    {
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(g_hookPlayerIndex);
        _asm push g_hookCameraPed
        _asm mov ecx, g_hookPlayerOnFootTask
        _asm mov edx, 0x688810
        _asm call edx
        AimStuff::ApplyLocalSkills();
    }
    else
    {
        _asm push g_hookCameraPed
        _asm mov ecx, g_hookPlayerOnFootTask
        _asm mov edx, 0x688810
        _asm call edx
    }
    _asm ret 4
}

// Only bikes have the lean angles.
#define CONTROL_VEHICLE ((GtaBike*)g_hookControlVehicle)

// 0x000a3100
__declspec(naked) void GameVehicleProcessControlHook()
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
    if (CONTROL_VEHICLE->driver && CONTROL_VEHICLE->driver->pedType == 0 && CONTROL_VEHICLE->driver != GameFindLocalPed() && !g_hookSavedPlayer)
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
        if (!(CONTROL_VEHICLE->vehicleFlags[0] & 0x10))
        {
            if (g_hookVehicleVtable == 0x871680)
                CONTROL_VEHICLE->status |= 0x20;
            g_hookVehicleKeys = GetInternalKeys();
            g_hookVehicleKeys->keys1[PAD_SQUARE] = 0;
            g_hookVehicleKeys->keys2[PAD_SQUARE] = 0;
            g_hookVehicleKeys->keys1[PAD_CROSS] = 0;
            g_hookVehicleKeys->keys2[PAD_CROSS] = 0;
        }
        else
            CONTROL_VEHICLE->status &= 0xdf;
        *(float*)&g_hookVehicleLean = CONTROL_VEHICLE->leanAngle;
        *(float*)&g_hookVehicleLeanTarget = CONTROL_VEHICLE->desiredLeanAngle;
        *g_clientCrashPedContext = 0;
        CONTROL_VEHICLE->driver->pedType = 4;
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
        CONTROL_VEHICLE->driver->pedType = 0;
        *g_clientCrashPedContext = g_hookPlayerIndex;
        if (CONTROL_VEHICLE->matrix)
        {
            memcpy(&g_hookSavedMatrix, CONTROL_VEHICLE->matrix, sizeof(CMatrix));
            g_hookSavedSpeed.x = CONTROL_VEHICLE->moveSpeed.x;
            g_hookSavedSpeed.y = CONTROL_VEHICLE->moveSpeed.y;
            g_hookSavedSpeed.z = CONTROL_VEHICLE->moveSpeed.z;
        }
        // clang-format off
        __asm {
            mov ecx,g_hookControlVehicle
            mov eax,g_hookVehicleProcess
            call eax
        }
        // clang-format on
        if (CONTROL_VEHICLE->matrix && !GameIsVehicleInStreamingArea(g_hookControlVehicle) && !GameIsTrainVehicle(g_hookControlVehicle))
        {
            CONTROL_VEHICLE->matrix->position.z = g_hookSavedMatrix.position.z;
            CONTROL_VEHICLE->moveSpeed.z = g_hookSavedSpeed.z;
        }
        else if (CONTROL_VEHICLE->matrix && (g_hookVehicleProcess == 0x6f1770 || g_hookVehicleProcess == 0x6c9260 || g_hookVehicleProcess == 0x6c7050))
        {
            CONTROL_VEHICLE->matrix->position.z = g_hookSavedMatrix.position.z;
            CONTROL_VEHICLE->moveSpeed.z = g_hookSavedSpeed.z;
        }
        if (g_hookVehicleProcess == 0x6bfa30 || g_hookVehicleProcess == 0x6b9250)
        {
            CONTROL_VEHICLE->leanAngle = *(float*)&g_hookVehicleLean;
            CONTROL_VEHICLE->desiredLeanAngle = *(float*)&g_hookVehicleLeanTarget;
            if (CONTROL_VEHICLE->desiredLeanAngle > CONTROL_VEHICLE->leanAngle)
                CONTROL_VEHICLE->leanAngle = (CONTROL_VEHICLE->desiredLeanAngle - CONTROL_VEHICLE->leanAngle) * g_textDrawHalf + CONTROL_VEHICLE->leanAngle;
            else if (CONTROL_VEHICLE->desiredLeanAngle < CONTROL_VEHICLE->leanAngle)
                CONTROL_VEHICLE->leanAngle = CONTROL_VEHICLE->leanAngle - (CONTROL_VEHICLE->leanAngle - CONTROL_VEHICLE->desiredLeanAngle) * g_textDrawHalf;
        }
        *g_clientCrashPedContext = 0;
        ApplyLocalKeys();
        *g_aimInternalCameraMode = g_hookSavedCameraMode;
        *g_hookCameraModeWord = g_hookSavedCameraModeWord;
        ApplyLocalAim();
        __asm popad
        __asm ret
    }
    else if (CONTROL_VEHICLE->driver && CONTROL_VEHICLE->driver->pedType == 0 && CONTROL_VEHICLE->driver == GameFindLocalPed())
    {
        if (!(CONTROL_VEHICLE->vehicleFlags[0] & 0x10))
        {
            if (g_hookVehicleVtable == 0x871680)
                CONTROL_VEHICLE->status |= 0x20;
            g_hookRestoreKeys = 1;
            UpdateKeys();
            g_hookVehicleKeys = GetInternalKeys();
            g_hookVehicleKeys->keys1[PAD_SQUARE] = 0;
            g_hookVehicleKeys->keys2[PAD_SQUARE] = 0;
            g_hookVehicleKeys->keys1[PAD_CROSS] = 0;
            g_hookVehicleKeys->keys2[PAD_CROSS] = 0;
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
        if (GameHasOccupiedLinkedVehicle(g_hookControlVehicle) || GameIsTrainVehicle(g_hookControlVehicle) || GameIsVehicleInStreamingArea(g_hookControlVehicle))
        {
            if (CONTROL_VEHICLE->matrix)
            {
                memcpy(&g_hookSavedMatrix, CONTROL_VEHICLE->matrix, sizeof(CMatrix));
                g_hookSavedSpeed.x = CONTROL_VEHICLE->moveSpeed.x;
                g_hookSavedSpeed.y = CONTROL_VEHICLE->moveSpeed.y;
                g_hookSavedSpeed.z = CONTROL_VEHICLE->moveSpeed.z;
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
// 0x000a3650
__declspec(naked) void GameVehicleAudioHook()
{
    _asm mov g_hookHornThis, ecx
    _asm mov edx, [esp + 4]
    _asm mov g_hookHornArgument, edx
    _asm mov eax, [edx + 0x10]
    _asm mov g_hookHornVehicle, eax
    g_hookHornStatus = g_hookHornVehicle->status;
    if (g_hookHornVehicle->driver && (g_hookHornVehicle->driver->pedFlags & GTA_PED_IN_VEHICLE))
        g_hookHornVehicle->status = 2;
    else
        g_hookHornVehicle->status = 0x22;
    _asm push g_hookHornArgument
    _asm mov ecx, g_hookHornThis
    _asm mov edx, 0x5002c0
    _asm call edx
    g_hookHornVehicle->status = g_hookHornStatus;
    _asm ret 4
}

// 0x000a36c0
BOOL GameNotifyEnterVehicle()
{
    if (g_pNetGame)
    {
        g_hookEventVehiclePool = g_pNetGame->GetVehiclePool();
        CPlayerPool* players = g_pNetGame->GetPlayerPool();
        g_hookEventLocalPlayer = players->GetLocalPlayer();
        g_hookEventVehicleId = g_hookEventVehiclePool->Find(g_hookControlVehicle);
        if (g_hookEventVehicleId == 0xffff || !g_hookEventVehiclePool->DoesExist(g_hookEventVehicleId))
            return FALSE;
        g_hookEnterVehicle = g_hookEventVehiclePool->Get(g_hookEventVehicleId);
        if (g_hookEnterVehicle->m_dwLocked || g_hookEnterVehicle->m_pGameVehicle->model == 570)
            return FALSE;
        if (g_hookEventLocalPlayer && g_hookEventLocalPlayer->GetPed() && g_hookEventLocalPlayer->GetPed()->HasDanceState())
            return FALSE;
        if (g_hookEventLocalPlayer && g_hookEventLocalPlayer->GetPed() && g_hookEventLocalPlayer->GetPed()->HasDanceStyle())
            return FALSE;
        GtaPed* driver = g_hookEnterVehicle->m_pGameVehicle->driver;
        if (driver)
        {
            if (driver->pedType)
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
// 0x000a3820
__declspec(naked) void GameEnterCarAsDriverHook()
{
    _asm mov eax, [esp]
    _asm mov g_hookAnimationReturn, eax
    _asm mov eax, [esp + 4]
    _asm mov g_hookControlVehicle, eax
    _asm pushad
    if ((g_hookAnimationReturn == 0x570a20 || g_hookAnimationReturn == 0x570a99) && !GameNotifyEnterVehicle())
    {
        _asm popad
        _asm mov ebx, [ecx]
        _asm test ebx, ebx
        _asm jz cancelled
        _asm push 1
        _asm call [ebx]
    cancelled:
        _asm pop eax
        _asm pop eax
        _asm mov eax, 0x570a9e
        _asm jmp eax
    }
    _asm popad
    _asm mov eax, [esp + 4]
    _asm push esi
    _asm push 0
    _asm mov ebx, 0x6402f7
    _asm jmp ebx
}

// 0x000a3880
__declspec(naked) void GameLeaveCarHook()
{
    _asm mov ebp, esp
    _asm mov g_hookExitTask, ecx
    _asm mov eax, [ebp]
    _asm mov g_hookAnimationReturn, eax
    _asm mov eax, [ebp + 4]
    _asm mov g_hookControlVehicle, eax
    g_hookExitTaskArgument = 0xffffffff;
    if (!g_hookIgnoreNextExit && (g_hookAnimationReturn == 0x5704a1 || g_hookAnimationReturn == 0x5703fc))
    {
        if (g_pNetGame && ((GtaPed*)GameFindLocalPed())->vehicle == g_hookControlVehicle)
        {
            g_hookEventVehiclePool = g_pNetGame->GetVehiclePool();
            g_hookEventVehicleId = g_hookEventVehiclePool->Find(((GtaPed*)GameFindLocalPed())->vehicle);
            if (g_hookEventVehicleId != 0xffff)
            {
                g_hookExitVehicle = g_hookEventVehiclePool->Get(g_hookEventVehicleId);
                g_hookEventLocalPlayer = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
                if (g_hookExitVehicle && g_hookEventLocalPlayer)
                {
                    if (g_hookExitVehicle->IsTrainPart())
                    {
                        g_hookExitTaskArgument = 1;
                        g_hookExitVehicle->GetMatrix(&g_hookExitMatrix);
                        g_hookEventLocalPlayer->GetPed()->WarpFromVehicle(g_hookExitMatrix.position.x + g_hookTrainExitOffset, g_hookExitMatrix.position.y + g_hookTrainExitOffset, g_hookExitMatrix.position.z);
                    }
                    else
                        g_hookEventLocalPlayer->ExitVehicle(g_hookEventVehicleId);
                }
            }
        }
    }
    else
        g_hookIgnoreNextExit = 0;
    _asm push g_hookExitTaskArgument
    _asm push 0x841618
    _asm mov ecx, g_hookExitTask
    _asm mov edx, 0x63b8c0
    _asm add edx, 7
    _asm jmp edx
}

// 0x000a3a20
__declspec(naked) void GameGatedCallHook()
{
    _asm pushad
    if (!g_hookGatedCallEnabled)
    {
        _asm popad
        _asm xor eax, eax
        _asm ret
    }
    _asm popad
    _asm mov eax, 0x421446
    _asm jmp eax
}

// The original argument remains on the caller's stack; Get consumes its copy.
// 0x000a3a40
__declspec(naked) void GameRadarColorHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookRadarIndex, eax
    PlayerColors::Get(g_hookRadarIndex);
    _asm ret
}

// 0x000a3a60
__declspec(naked) void GameCheatHook()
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

// 0x000a3a80
__declspec(naked) void GameFarClipHook()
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
// 0x000a3aa0
__declspec(naked) void GameQuitHook()
{
    g_hookQuitDeadline = GetTickCount() + 2000;
    ClientRequestQuit();
    while (GetTickCount() < g_hookQuitDeadline)
        Sleep(100);
    ExitProcess(0);
}

// 0x000a3ae0
WORD GameResolveDamagePlayer(void* entity)
{
    if (!entity)
        return 0xffff;
    CPlayerPool* players = g_pNetGame->GetPlayerPool();
    WORD result = players->Find(entity);
    if (result == 0xffff)
    {
        CVehiclePool* vehicles = g_pNetGame->GetVehiclePool();
        WORD vehicle = vehicles->Find(entity);
        if (vehicle != 0xffff)
        {
            int last = players->largestId;
            for (int slot = 0; slot <= last; ++slot)
            {
                WORD player = (WORD)slot;
                if (player < 1004 && players->connected[player])
                {
                    CPlayerInfo* info = players->players[player];
                    CRemotePlayer* remote = info ? info->remote : 0;
                    if (remote->m_state.vehicleId == vehicle)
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

// 0x000a3b80
WORD GameResolveDamageActor(void* entity)
{
    if (!entity)
        return 0xffff;
    CActorPool* actors = g_pNetGame->GetActorPool();
    return actors->Find(entity);
}

// 0x000a3bb0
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
    CPlayerPool* players = g_pNetGame->pools->players;
    WORD player;
    if (taken)
    {
        CEntity* surfing = players->local->m_state.surfingEntity;
        if (surfing)
        {
            if (surfing->m_pGameEntity == damage->entity || damage->weapon == 54)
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
            if (players->GetPlayer(player)->m_state.isNpc)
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
    if (g_pNetGame->settings->teamDamageDisabled)
    {
        BYTE team = players->local->m_state.team;
        if (team != 0xff && player != 0xffff)
        {
            if (g_pNetGame->pools->players->GetPlayer(player)->m_state.team == team)
                return TRUE;
        }
    }
    return FALSE;
}
#pragma inline_depth()

// 0x000a3d10
__declspec(naked) void GamePedDamageHook()
{
    _asm mov eax, fs:[0]
    _asm test ecx, ecx
    _asm jz original
    _asm mov g_hookDamageResponse, ecx
    _asm mov ebx, [esp + 4]
    _asm test ebx, ebx
    _asm jz original
    _asm mov g_hookDamagePed, ebx
    _asm pushad
    if (GameNotifyPedDamage(g_hookDamageResponse, g_hookDamagePed))
    {
        _asm popad
        _asm ret 0xc
    }
    _asm popad
    original:
    _asm mov edx, 0x4b5ac6
    _asm jmp edx
}

// clang-format off
// Intentional native one-RET callback, not a replacement for an unknown body.
// 0x000a3d60
__declspec(naked) void GameEmptyHook() { __asm ret }

// clang-format on
// 0x000a3d70
__declspec(naked) void GameLocalWeaponStateHook()
{
    _asm mov ebx, [esp + 8]
    _asm mov g_hookCameraPed, ebx
    _asm pushad
    if (g_hookCameraPed == GameFindLocalPed())
    {
        *(BYTE*)0xc8a7c0 = 1;
        *(BYTE*)0xc8a7c1 = 1;
    }
    _asm popad
    _asm mov ebx, 0x73c260
    _asm jmp ebx
}

// Preserve the sign bit while replacing the remaining float bits by 1.0f.
// 0x000a3da0
__declspec(naked) void GameTrainSpeedHook()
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
// 0x000a3dc0
__declspec(naked) void GameAnimationNullCheckHook()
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

// 0x000a3de0
__declspec(naked) void GameMouseDeviceHook()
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

// 0x000a3e00
__declspec(naked) void GameVirtualCallHook()
{
    // clang-format off
    __asm {
        mov edi, dword ptr [esp + 4]
        mov dword ptr [g_hookPickupBackend], edi
        mov dword ptr [g_hookVirtualCallThis], ecx
        pushad
        mov edx, dword ptr [edi]
        mov ecx, edi
        call dword ptr [edx + 4]
        mov dword ptr [g_hookVirtualCallResult], eax
        popad
        mov eax, dword ptr fs:[0]
        mov edx, 0x4c3876
        jmp edx
    }
    // clang-format on
}

// 0x000a3e30
__declspec(naked) void GamePedRenderHook()
{
    _asm pushad
    GameSetupD3DFog(0);
    _asm popad
    _asm mov edx, 0x5e7680
    _asm call edx
    _asm pushad
    if (g_hookFogEnabled)
        GameSetupD3DFog(1);
    else
        GameSetupD3DFog(0);
    _asm popad
    _asm ret
}

// 0x000a3e60
__declspec(naked) void GamePedSayHook()
{
    // clang-format off
    _asm mov eax, [esp+4]
    _asm mov g_hookSpeechId, eax
    _asm mov eax, [esp+8]
    _asm mov g_hookSpeechDelay, eax
    _asm mov eax, [esp+12]
    _asm mov g_hookSpeechProbability, eax
    _asm mov eax, [esp+16]
    _asm mov g_hookSpeechOverrideSilence, eax
    _asm mov eax, [esp+20]
    _asm mov g_hookSpeechForceAudible, eax
    _asm mov eax, [esp+24]
    _asm mov g_hookSpeechFrontend, eax
    _asm pushad

    if (g_hookSpeechId != 0x2d && g_pChat)
        g_pChat->AddDebugMessage("CPed::Say(%u,%u,%f,%u,%u,%u)", g_hookSpeechId, g_hookSpeechDelay, *(float*)&g_hookSpeechProbability,
                                 g_hookSpeechOverrideSilence, g_hookSpeechForceAudible, g_hookSpeechFrontend);

    _asm popad
    _asm mov eax, [esp+4]
    _asm test ax, ax
    _asm mov edx, 0x5effe7
    _asm jmp edx
    // clang-format on
}

// 0x000a3f00
__declspec(naked) void GameGangZoneDrawHook()
{
    _asm pushad
    if (g_pNetGame && g_pNetGame->pools->gangZones)
        g_pNetGame->pools->gangZones->Draw();
    _asm popad
    _asm ret
}

// 0x000a3f20
__declspec(naked) void GameCJWalkHook()
{
    _asm pushad
    if (g_pNetGame && g_pNetGame->GetUseCJWalk())
    {
        _asm popad
        _asm mov dword ptr [esi + 0x4d4], eax
    }
    else
    {
        _asm popad
    }
    _asm ret
}

// 0x000a3f40
__declspec(naked) void GamePickupHook()
{
    _asm mov g_hookPickupBackend, esi
    _asm pushad
    if (g_pNetGame && g_pNetGame->GetPickupPool())
        g_pNetGame->GetPickupPool()->SendNotification((g_hookPickupBackend - 0x9788c0) / 32);
    _asm popad
    _asm mov al, byte ptr [esi + 0x1c]
    _asm cmp al, 6
    _asm push 0x4579cb
    _asm ret
}

// 0x000a3f80
__declspec(naked) void GameProjectileObjectHook()
{
    _asm mov g_hookRenderEsi, esi
    _asm mov g_hookRenderEbx, ebx
    _asm pushad
    if (!((DWORD*)g_hookRenderEbx)[1])
    {
        _asm push g_hookRenderEsi
        _asm mov eax, 0x739a40
        _asm call eax
        _asm add esp, 4
        _asm popad
        _asm mov dl, 0xff
    }
    else
    {
        _asm popad
        _asm mov ecx, [ebx + 4]
        _asm mov dl, [ecx + 0x36]
    }
    _asm push 0x738f40
    _asm ret
}

// EBP is an incoming GTA frame pointer, not a compiler-owned C++ frame.
// 0x000a3fc0
__declspec(naked) void GameDetonatorProjectilesHook()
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

// 0x000a3ff0
__declspec(naked) void GameTaskNullCheckHook()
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

// 0x000a4010
__declspec(naked) void GameScriptNullCheckHook()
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

// 0x000a4030
__declspec(naked) void GameTextGetHook()
{
    _asm sub esp, 0x20
    _asm push esi
    _asm push edi
    _asm mov edi, [esp + 0x2c]
    _asm pushad
    _asm mov g_hookPedControlThis, edi
    g_hookMenuTextResult = 0;
    if (g_pNetGame && ((char*)g_hookPedControlThis)[0] == 'S' && ((char*)g_hookPedControlThis)[1] == 'A' && ((char*)g_hookPedControlThis)[2] == 'M' && ((char*)g_hookPedControlThis)[3] == 'P' && g_pNetGame->GetMenuPool())
        g_hookMenuTextResult = g_pNetGame->GetMenuPool()->GetTextPointer((char*)g_hookPedControlThis + 4);
    _asm popad
    if (g_hookMenuTextResult)
    {
        _asm mov eax, g_hookMenuTextResult
        _asm pop edi
        _asm pop esi
        _asm add esp, 0x20
        _asm ret 4
    }
    _asm mov eax, 0x6a0059
    _asm jmp eax
}

// 0x000a40e0
__declspec(naked) void GameRandomHook()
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

// 0x000a40f0
__declspec(naked) void GamePedProcessCollisionHook()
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

// 0x000a4110
__declspec(naked) void GameVehicleRemapHook()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookRemapVehicle], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookRemapIndex], eax
    }
    UnFuck((void*)0x6d64f0, 1);
    *(BYTE*)0x6d64f0 = 0xc3;
    __asm {
        push 0
        push dword ptr [g_hookRemapVehicle]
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
// 0x000a4160
__declspec(naked) void GamePreviewPedHook()
{
    // clang-format off
    __asm {
        mov eax,offset g_gamePreviewPed
        ret
    }
    // clang-format on
}

// 0x000a4170
void GameSetEightByteName(const char* name)
{
    memset(g_gameEightByteName, 0, 8);
    strcpy(g_gameEightByteName, name);
}

// 0x000a41a0
bool GameCopyEightByteName(void* output)
{
    memset(output, 0, 8);
    memcpy(output, g_gameEightByteName, 8);
    return true;
}

// 0x000a41d0
__declspec(naked) void GameAddAnimationHook()
{
    _asm mov edx, [esp]
    _asm mov g_hookAnimationReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookAnimationClump, edx
    _asm mov edx, [esp + 8]
    _asm mov g_hookAnimationGroup, edx
    _asm mov edx, [esp + 12]
    _asm mov g_hookAnimationId, edx
    _asm pushad
    g_hookAnimationPed = (GtaPed*)GameFindLocalPed();
    if (g_hookAnimationPed)
        g_hookAnimationLocalClump = (DWORD)g_hookAnimationPed->rwObject;
    else
        g_hookAnimationLocalClump = 0;
    if (g_hookAnimationClump == g_hookAnimationLocalClump && (g_hookAnimationGroup != 0 || g_hookAnimationId != 0xa0))
    {
        g_hookAnimationType = 1;
        g_hookQueuedAnimationGroup = g_hookAnimationGroup;
        g_hookQueuedAnimationId = g_hookAnimationId;
    }
    _asm popad
    _asm mov eax, [esp + 12]
    _asm mov edx, ds:[0xb4ea34]
    _asm jmp g_hookAnimationContinueA
}

// 0x000a4280
__declspec(naked) void GameBlendAnimationHook()
{
    _asm mov edx, [esp]
    _asm mov g_hookAnimationReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookAnimationClump, edx
    _asm mov edx, [esp + 8]
    _asm mov g_hookAnimationGroup, edx
    _asm mov edx, [esp + 12]
    _asm mov g_hookAnimationId, edx
    _asm mov edx, [esp + 16]
    _asm mov g_hookAnimationBlend, edx
    _asm pushad
    g_hookAnimationPed = (GtaPed*)GameFindLocalPed();
    if (g_hookAnimationPed)
        g_hookAnimationLocalClump = (DWORD)g_hookAnimationPed->rwObject;
    else
        g_hookAnimationLocalClump = 0;
    if (g_hookAnimationClump == g_hookAnimationLocalClump && (g_hookAnimationGroup != 0 || g_hookAnimationId != 0xa0))
    {
        g_hookAnimationType = 2;
        g_hookQueuedAnimationGroup = g_hookAnimationGroup;
        g_hookQueuedAnimationId = g_hookAnimationId;
        g_hookQueuedAnimationBlend = g_hookAnimationBlend;
    }
    _asm popad
    _asm sub esp, 0x14
    _asm mov ecx, [esp + 0x18]
    _asm jmp g_hookAnimationContinueB
}

// 0x000a4340
__declspec(naked) void GameBlendHierarchyHook()
{
    _asm mov edx, [esp]
    _asm mov g_hookAnimationReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookAnimationClump, edx
    _asm mov edx, [esp + 8]
    _asm mov g_hookAnimationHierarchy, edx
    _asm mov edx, [esp + 12]
    _asm mov g_hookAnimationId, edx
    _asm mov edx, [esp + 16]
    _asm mov g_hookAnimationBlend, edx
    _asm pushad
    g_hookAnimationPed = (GtaPed*)GameFindLocalPed();
    if (g_hookAnimationPed)
        g_hookAnimationLocalClump = (DWORD)g_hookAnimationPed->rwObject;
    else
        g_hookAnimationLocalClump = 0;
    _asm popad
    _asm push -1
    _asm push 0x83bd6b
    _asm jmp g_hookBlendHierarchyContinue
}

// 0x000a43b0
__declspec(naked) void GameAddAnimationAndSyncHook()
{
    _asm mov edx, [esp + 4]
    _asm mov g_hookAnimationClump, edx
    _asm mov edx, [esp + 8]
    _asm mov g_hookAnimationSyncSource, edx
    _asm mov edx, [esp + 0xc]
    _asm mov g_hookAnimationGroup, edx
    _asm mov edx, [esp + 0x10]
    _asm mov g_hookAnimationId, edx
    _asm pushad
    g_hookAnimationKey = GameGetAnimationGroupKey(g_hookAnimationGroup, g_hookAnimationId);
    g_hookFoundAnimation = GameFindAnimationByKey(g_hookAnimationKey);
    _asm popad
    _asm jmp g_hookAnimationSyncContinue
}

// 0x000a4410
__declspec(naked) void GameRecordReturnHook()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookRecordedReturn], eax
        pushad
        popad
        mov eax, 0x4c95c0
        jmp eax
    }
    // clang-format on
}

// 0x000a4430
__declspec(naked) void GameRasterDestroyHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookFreedBuffer, eax
    _asm pushad
    if (g_hookKeepBuffer && g_hookCachedBuffer && g_hookFreedBuffer == g_hookCachedBuffer)
    {
        _asm popad
        _asm mov eax, 1
        _asm ret
    }
    _asm popad
    _asm push esi
    _asm mov esi, [esp + 8]
    _asm push esi
    _asm mov edx, g_gameHookFarClipReturn
    _asm jmp edx
}

// 0x000a4470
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
// 0x000a44a0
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

// 0x000a44e0
void* GameAllocateHookBuffer()
{
    if (g_gameVersion == 1)
        g_hookAllocateFunction = 0x7fb230;
    // clang-format off
    __asm {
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
    }
    // clang-format on
}

// Preserve the native sticky allocator selection and four POP EBX operations.
// 0x000a4520
__declspec(naked) void GameRasterCreateHook()
{
    if (!g_hookCachedBuffer)
    {
        if (g_gameVersion == 1)
            g_hookAllocateFunction = 0x7fb230;
        _asm push 0x604
        _asm push 0x20
        _asm push 0x10
        _asm push 0x40
        _asm mov ebx, g_hookAllocateFunction
        _asm call ebx
        _asm mov g_hookCachedBuffer, eax
        _asm pop ebx
        _asm pop ebx
        _asm pop ebx
        _asm pop ebx
    }
    _asm mov eax, g_hookCachedBuffer
    _asm ret
}

// clang-format off
// 0x000a4560
__declspec(naked) void GameLicensePlateHook() { __asm { mov g_hookSavedEsi,esi
        ret } }

// 0x000a4570
__declspec(naked) void GameObjectRenderHook()
{
    _asm mov eax, [esp]
    _asm mov g_hookMaterialReturn, eax
    _asm mov g_hookMaterialBackend, ecx
    _asm pushad
    if (g_hookMaterialBackend)
        g_clientCrashLastRenderedObject = g_hookMaterialBackend->model;
    g_hookObjectDrawWrapper = 0;
    if (g_pNetGame && g_hookMaterialBackend && (g_hookMaterialBackend->entityFlags & 0x80000000))
    {
        g_hookObjectDrawWrapper = g_pNetGame->GetObjectPool()->Find(g_hookMaterialBackend);
        if (g_hookObjectDrawWrapper)
            g_hookObjectDrawWrapper->BeforeMaterialRender();
        else
        {
            g_hookMaterialPlayerPool = g_pNetGame->GetPlayerPool();
            if (g_hookMaterialPlayerPool)
            {
                g_hookObjectDrawWrapper = g_hookMaterialPlayerPool->FindAccessory(g_hookMaterialBackend);
                if (g_hookObjectDrawWrapper)
                    g_hookObjectDrawWrapper->BeforeMaterialRender();
            }
        }
    }
    if (g_debugScriptObjects && g_hookMaterialBackend && (g_hookMaterialBackend->entityFlags & 0x80000000))
    {
        g_hookObjectDrawWrapper = g_debugScriptObjects->Find(g_hookMaterialBackend);
        if (g_hookObjectDrawWrapper)
            g_hookObjectDrawWrapper->BeforeMaterialRender();
    }
    _asm popad
    _asm mov eax, 0x59f180
    _asm call eax
    _asm pushad
    if (g_pNetGame && g_hookObjectDrawWrapper)
        g_hookObjectDrawWrapper->AfterMaterialRender();
    if (g_debugScriptObjects && g_hookObjectDrawWrapper)
        g_hookObjectDrawWrapper->AfterMaterialRender();
    _asm popad
    _asm ret
}

// 0x000a4670
__declspec(naked) void GameOpenDoorHook()
{
    _asm mov eax, [esp]
    _asm mov g_hookOpenDoorReturn, eax
    _asm mov eax, [esp + 4]
    _asm mov g_hookOpenDoorPed, eax
    _asm mov eax, [esp + 8]
    _asm mov g_hookOpenDoorComponent, eax
    _asm mov eax, [esp + 0xc]
    _asm mov g_hookOpenDoorIndex, eax
    _asm mov eax, [esp + 0x10]
    _asm mov g_hookOpenDoorRatio, eax
    _asm mov eax, [esp + 0x14]
    _asm mov g_hookOpenDoorPlaySound, eax
    _asm pushad
    if (g_hookOpenDoorPed == GameFindLocalPed() && g_pNetGame && g_pNetGame->GetPlayerPool()->GetLocalPlayer()->GetPed()->HasDanceState())
    {
        _asm popad
        _asm ret 0x14
    }
    _asm popad
    _asm mov eax, 0x6a6ae0
    _asm jmp eax
}

// 0x000a46f0
__declspec(naked) void GameVehicleLightsHook()
{
    _asm mov g_hookLightsVehicle, esi
    _asm pushad
    if (g_pNetGame)
    {
        g_hookLightsVehiclePool = g_pNetGame->GetVehiclePool();
        g_hookLightsVehicleId = g_hookLightsVehiclePool->Find(g_hookLightsVehicle);
        if (g_hookLightsVehicleId != 0xffff)
        {
            g_hookLightsClientVehicle = g_hookLightsVehiclePool->Get(g_hookLightsVehicleId);
            if (g_hookLightsClientVehicle)
            {
                if (g_hookLightsClientVehicle->GetLightsState())
                    g_hookLightsVehicle->vehicleFlags[0] |= 0x40;
                else
                    g_hookLightsVehicle->vehicleFlags[0] &= 0xbf;
            }
        }
    }
    _asm popad
    _asm mov eax, 0x6d55c0
    _asm jmp eax
}

// 0x000a47b0
__declspec(naked) void GameAimWeaponCameraHook()
{
    _asm mov g_hookAimCamera, ecx
    _asm mov eax, [esp]
    _asm mov g_hookAimCameraReturn, eax
    _asm mov eax, [esp + 4]
    _asm mov g_hookAimCameraTarget, eax
    _asm mov eax, [esp + 8]
    _asm mov g_hookAimCameraOrientation, eax
    _asm mov eax, [esp + 0xc]
    _asm mov g_hookAimCameraSpeed, eax
    _asm mov eax, [esp + 0x10]
    _asm mov g_hookAimCameraSpeedTarget, eax
    _asm pushad
    _asm push g_hookAimCameraSpeedTarget
    _asm push g_hookAimCameraSpeed
    _asm push g_hookAimCameraOrientation
    _asm push g_hookAimCameraTarget
    _asm mov ecx, g_hookAimCamera
    _asm mov edx, 0x521500
    _asm call edx
    g_pGame->GetPlayerPed()->GetAimOffsetMatrix(&g_hookAimOffsetMatrix);
    if (g_pGame->GetPlayerPed()->IsInVehicle())
    {
        g_hookAimCameraVehicle = (GtaVehicle*)g_pGame->GetPlayerPed()->GetVehicle();
        if (g_hookAimCameraVehicle)
        {
            memcpy(&g_hookMountedMatrix, g_hookAimCameraVehicle->matrix, sizeof(CMatrix));
            GameRotateRwMatrixOnAxis(&g_hookMountedMatrix, 2, 90.0f);
            GameRotateRwMatrixOnAxis(&g_hookMountedMatrix, 0, 90.0f);
            g_hookAimCameraAim = AimStuff::GetInternalAim();
            g_hookAimCameraAim->front.x = g_hookMountedMatrix.right.x;
            g_hookAimCameraAim->front.y = g_hookMountedMatrix.right.y;
            g_hookAimCameraAim->front.z = g_hookMountedMatrix.right.z;
            g_hookAimCameraAim->up.x = g_hookMountedMatrix.up.x;
            g_hookAimCameraAim->up.y = g_hookMountedMatrix.up.y;
            g_hookAimCameraAim->up.z = g_hookMountedMatrix.up.z;
        }
    }
    ((CVector*)(g_hookAimCamera + 0x19c))->x = g_hookAimOffsetMatrix.position.x;
    ((CVector*)(g_hookAimCamera + 0x19c))->y = g_hookAimOffsetMatrix.position.y;
    ((CVector*)(g_hookAimCamera + 0x19c))->z = g_hookAimOffsetMatrix.position.z;
    _asm popad
    _asm ret 0x10
}

// 0x000a4920
__declspec(naked) void GameStreamingConvertHook()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookConvertBuffer], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookConvertModel], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookConvertArgument], eax
        pushad
        popad
        mov eax, 0x40c6b0
        jmp eax
    }
    // clang-format on
}

// Moves players who stand on a vehicle or object along with it.
// 0x000a4950
__declspec(naked) void GameWorldProcessHook()
{
    _asm mov edx, 0x5647f0
    _asm call edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->GetPlayerPool())
        g_pNetGame->GetPlayerPool()->GetLocalPlayer()->ApplySurfingPhysics();
    if (g_pNetGame && g_pNetGame->GetPlayerPool())
    {
        for (g_hookSurfingIndex = 0; g_hookSurfingIndex != 1004; g_hookSurfingIndex++)
        {
            if (g_pNetGame->GetPlayerPool()->IsConnected((WORD)g_hookSurfingIndex))
            {
                g_hookSurfingRemote = g_pNetGame->GetPlayerPool()->GetPlayer((WORD)g_hookSurfingIndex);
                if (g_hookSurfingRemote && g_hookSurfingRemote->IsActive())
                    g_hookSurfingRemote->ApplySurfingMatrix();
            }
        }
    }
    _asm popad
    _asm ret
}

// 0x000a4a10
__declspec(naked) void GamePlayerCenterHook()
{
    if (g_pGame && g_pGame->GetPlayerPed() && g_pGame->GetPlayerPed()->IsInVehicle() && g_pGame->GetPlayerPed()->IsPassenger())
    {
        _asm lea eax, g_hookPassengerCameraPosition
        _asm ret
    }
    _asm mov edx, 0x56e090
    _asm jmp edx
}

// 0x000a4a70
__declspec(naked) void GameLoadObjectInstanceHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookMarker, eax
    _asm mov eax, [esp + 8]
    _asm mov g_hookMarkerArgument, eax
    _asm pushad
    if (g_hookMarker && GameShouldSuppressMarker(g_hookMarker->model, g_hookMarker->x, g_hookMarker->y, g_hookMarker->z))
        g_hookMarker->model = 0x4b64;
    if (g_hookSuppressAllMarkers)
        g_hookMarker->model = 0x4b64;
    _asm popad
    _asm push -1
    _asm push 0x83c931
    _asm mov eax, 0x538097
    _asm jmp eax
}

// clang-format on
// 0x000a4af0
__declspec(naked) void GameObjectCreateRwObjectHook()
{
    _asm mov eax, [esp]
    _asm mov g_hookRenderReturn, eax
    _asm pushad
    UnFuck((void*)0x4096aa, 3);
    memset((void*)0x4096aa, 0x90, 3);
    _asm popad
    _asm mov eax, 0x533d30
    _asm call eax
    _asm pushad
    memcpy((void*)0x4096aa, g_hookRenderRestore, 3);
    _asm popad
    _asm ret
}

// 0x000a4b40
__declspec(naked) void GameRecordObjectHook()
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp]
        mov dword ptr [g_hookRenderReturn], eax
        mov dword ptr [g_hookRecordedObject], ecx
        pushad
        popad
        mov eax, 0x5a2bd0
        jmp eax
    }
    // clang-format on
}

// 0x000a4b60
__declspec(naked) void GameObjectDeleteRwObjectHook()
{
    _asm mov eax, [esp]
    _asm mov g_hookRenderReturn, eax
    _asm mov g_hookRenderObject, ecx
    _asm pushad
    if (g_hookRenderObject->model == 3586 || g_hookRenderObject->model == 3743 || g_hookRenderObject->model == 8980 || g_hookRenderObject->model == 8979)
    {
        UnFuck((void*)0x71791f, 5);
        memset((void*)0x71791f, 0x90, 5);
        _asm popad
        _asm mov eax, 0x534030
        _asm call eax
        _asm pushad
        memcpy((void*)0x71791f, g_hookObjectRestore, 5);
        _asm popad
        _asm ret
    }
    _asm popad
    _asm mov eax, 0x534030
    _asm jmp eax
}

// 0x000a4c00
__declspec(naked) void GameFontRenderHook()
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

// 0x000a4c70
__declspec(naked) void GameBreakTowLinkHook()
{
    _asm mov g_hookTrailerBackend, ecx
    _asm pushad
    if (g_pNetGame && !g_vehicleDetachingTrailer && g_hookTrailerBackend && g_hookTrailerBackend->health > 0.0f)
    {
        g_hookTrailerPool = g_pNetGame->GetVehiclePool();
        g_hookTrailerId = g_hookTrailerPool->Find(g_hookTrailerBackend->tractor);
        if (g_hookTrailerId != 0xffff)
        {
            g_hookTrailerVehicle = g_hookTrailerPool->Get(g_hookTrailerId);
            if (g_hookTrailerVehicle && !g_hookTrailerVehicle->DriverIsPlayerPed() && g_hookTrailerVehicle->m_pTrailer)
            {
                _asm popad
                _asm ret
            }
        }
    }
    _asm popad
    _asm mov eax, 0x6a4400
    _asm jmp eax
}

// 0x000a4d40
__declspec(naked) void GameCameraCallHook()
{
    // clang-format off
    __asm {
        mov dword ptr [g_hookCameraCallThis], ecx
        mov eax, dword ptr [esp + 4]
        mov dword ptr [g_hookCameraCallArgument0], eax
        mov eax, dword ptr [esp + 8]
        mov dword ptr [g_hookCameraCallArgument1], eax
        mov eax, dword ptr [esp + 0xc]
        mov dword ptr [g_hookCameraCallArgument2], eax
        mov eax, dword ptr [esp + 0x10]
        mov dword ptr [g_hookCameraCallArgument3], eax
        mov eax, dword ptr [esp + 0x14]
        mov dword ptr [g_hookCameraCallArgument4], eax
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [g_hookCameraCallArgument5], eax
        pushad
        popad
        push dword ptr [g_hookCameraCallArgument5]
        push dword ptr [g_hookCameraCallArgument4]
        push dword ptr [g_hookCameraCallArgument3]
        push dword ptr [g_hookCameraCallArgument2]
        push dword ptr [g_hookCameraCallArgument1]
        push dword ptr [g_hookCameraCallArgument0]
        mov ecx, dword ptr [g_hookCameraCallThis]
        mov eax, 0x514970
        call eax
        pushad
        popad
        ret 0x18
    }
    // clang-format on
}

// 0x000a4dc0
__declspec(naked) void GameWeaponFireHook()
{
    _asm mov ebx, [esp + 4]
    _asm mov g_hookFirePed, ebx
    _asm mov ebx, [esp + 8]
    _asm mov g_hookFireOrigin, ebx
    _asm mov ebx, [esp + 12]
    _asm mov g_hookFireEnd, ebx
    _asm pushad
    if (g_pGame && g_pGame->GetPlayerPed())
        g_pGame->GetPlayerPed()->GetCameraAimRay(&g_hookAimRayOrigin, &g_hookAimRayTarget);
    _asm popad
    _asm mov ebx, 0x742300
    _asm jmp ebx
}

// 0x000a4e20
__declspec(naked) void GameWeaponFireInstantHitHook()
{
    _asm mov ebx, [esp + 4]
    _asm mov g_hookFirePed, ebx
    _asm mov ebx, [esp + 8]
    _asm mov g_hookFireOrigin, ebx
    _asm mov ebx, [esp + 12]
    _asm mov g_hookFireEnd, ebx
    _asm mov ebx, [esp + 16]
    _asm mov g_hookFireVictim, ebx
    _asm mov ebx, [esp + 20]
    _asm mov g_hookFireTarget, ebx
    _asm mov ebx, [esp + 24]
    _asm mov g_hookFireFlagA, ebx
    _asm mov ebx, [esp + 28]
    _asm mov g_hookFireFlagB, ebx
    _asm pushad
    if (g_pGame && g_pGame->GetPlayerPed())
        g_pGame->GetPlayerPed()->GetCameraAimRay(&g_hookAimRayOrigin, &g_hookAimRayTarget);
    _asm popad
    _asm mov ebx, 0x73fb10
    _asm jmp ebx
}

// 0x000a4eb0
__declspec(naked) void GameFrameLimiterHook()
{
    _asm mov eax, dword ptr [esp + 4]
    _asm push eax
    _asm mov eax, 0x5618d0
    _asm call eax
    _asm pop edx
    _asm pushad
    if (g_pGame)
        g_pGame->ProcessFrameLimiter();
    _asm popad
    _asm ret
}

// 0x000a4ed0
__declspec(naked) void GameAttachedEntityHook()
{
    _asm mov g_hookObjectSavedStack, esp
    _asm mov g_hookObjectBackend, ecx
    _asm pushad
    _asm mov ecx, g_hookObjectBackend
    _asm mov ebx, 0x546ff0
    _asm call ebx
    _asm mov g_hookObjectResult, eax
    if (g_pNetGame && g_pNetGame->GetObjectPool())
    {
        g_hookObjectRotationWrapper = g_pNetGame->GetObjectPool()->Find(g_hookObjectBackend);
        if (g_hookObjectRotationWrapper)
            g_hookObjectRotationWrapper->UpdateAttachedObjectRotation();
    }
    _asm popad
    _asm mov eax, g_hookObjectResult
    _asm ret
}

// 0x000a4f30
__declspec(naked) void GameMessagesDisplayHook()
{
    if (g_pGame->IsMenuVisible())
    {
        _asm ret
    }
    _asm mov edx, 0x69efc0
    _asm jmp edx
}

// 0x000a4f50
__declspec(naked) void GamePassThroughHook()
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

// 0x000a4f60
__declspec(naked) void GameEntityVisibilityHook()
{
    _asm mov eax, [esp + 4]
    _asm mov edx, g_hookVisibilityEntity
    _asm cmp eax, edx
    _asm je selected
    _asm mov edx, 0x554230
    _asm jmp edx
    selected:
    _asm mov edx, [esp + 4]
    _asm mov g_hookVisibilityArgument, edx
    _asm mov edx, [esp + 8]
    _asm mov g_hookVisibilityDistance, edx
    _asm pushad
    memcpy(g_hookVisibilitySavedCamera, (void*)0xb76870, 12);
    memcpy((void*)0xb76870, g_hookVisibilityCameraPosition, 12);
    UnFuck((void*)0x5543c0, 32);
    memset((void*)0x5543c0, 0x90, 22);
    memset((void*)0x5543dc, 0x90, 2);
    _asm push g_hookVisibilityDistance
    _asm push g_hookVisibilityArgument
    _asm mov edx, 0x554230
    _asm call edx
    _asm mov g_hookVisibilityResult, eax
    _asm pop edx
    _asm pop edx
    memcpy((void*)0xb76870, g_hookVisibilitySavedCamera, 12);
    memcpy((void*)0x5543c0, g_hookVisibilityRestoreA, 22);
    memcpy((void*)0x5543dc, &g_hookVisibilityRestoreB, 2);
    _asm popad
    _asm mov eax, g_hookVisibilityResult
    _asm ret
}

// 0x000a5090
__declspec(naked) void GameRenderEverythingHook()
{
    _asm mov eax, 0x553aa0
    _asm call eax
    if (g_pNetGame)
    {
        g_hookObjectDrawPool = g_pNetGame->GetObjectPool();
        if (g_hookObjectDrawPool)
            g_hookObjectDrawPool->Draw();
    }
    if (g_debugScriptObjects)
        g_debugScriptObjects->Draw();
    _asm ret
}

// 0x000a50d0
__declspec(naked) void GameRenderFadingEntitiesHook()
{
    _asm mov eax, 0x5531e0
    _asm call eax
    if (g_pNetGame)
    {
        g_hookObjectDrawPool = g_pNetGame->GetObjectPool();
        if (g_hookObjectDrawPool)
            g_hookObjectDrawPool->DrawLast();
    }
    if (g_debugScriptObjects)
        g_debugScriptObjects->DrawLast();
    _asm ret
}

// 0x000a5110
__declspec(naked) void GameAddEntityToRenderListHook()
{
    _asm push esi
    _asm mov esi, [esp + 8]
    _asm mov g_hookObjectDrawBackend, esi
    _asm pushad
    if (g_pNetGame && g_hookObjectDrawBackend && g_hookObjectDrawBackend->vtable == 0x866f60 && (g_hookObjectDrawBackend->entityFlags & 0x80000000))
    {
        g_hookObjectDrawWrapper = g_pNetGame->GetObjectPool()->Find(g_hookObjectDrawBackend);
        if (g_hookObjectDrawWrapper && (g_hookObjectDrawWrapper->hasMaterials || g_hookObjectDrawWrapper->streamingDistance > 300.0f || g_hookObjectDrawWrapper->timeVisibilityEnabled))
        {
            _asm popad
            _asm pop esi
            _asm ret
        }
    }
    if (g_debugScriptObjects && g_hookObjectDrawBackend && g_hookObjectDrawBackend->vtable == 0x866f60 && (g_hookObjectDrawBackend->entityFlags & 0x80000000))
    {
        g_hookObjectDrawWrapper = g_debugScriptObjects->Find(g_hookObjectDrawBackend);
        if (g_hookObjectDrawWrapper && (g_hookObjectDrawWrapper->hasMaterials || g_hookObjectDrawWrapper->streamingDistance > 300.0f))
        {
            _asm popad
            _asm pop esi
            _asm ret
        }
    }
    _asm popad
    _asm mov esi, g_hookObjectDrawBackend
    _asm movsx eax, word ptr [esi + 0x22]
    _asm mov edx, 0x5534b9
    _asm jmp edx
}

// 0x000a5240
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
    CNetGame* net = g_pNetGame;
    CPlayerPool* players = net->GetPlayerPool();
    g_hookDamagePlayerPool = players;
    if (!players)
        return FALSE;
    if (net->settings->teamDamageDisabled)
    {
        BYTE team = players->GetLocalPlayer()->GetTeam();
        if (team == 0xff)
            return FALSE;
        if (net->GetPlayerPool()->GetPlayer(id)->GetTeam() == team)
            return TRUE;
    }
    return FALSE;
}

// 0x000a5330
__declspec(naked) void GameVehicleDamageHook()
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

// 0x000a53a0
__declspec(naked) void GameDamageAffectsPedHook()
{
    _asm mov g_hookPedQueryThis, ecx
    _asm mov eax, [esp + 4]
    _asm mov g_hookPedQueryPed, eax
    _asm pushad
    if (g_pNetGame && g_hookPedQueryPed == (DWORD)GameFindLocalPed() && *g_clientCrashPedContext)
    {
        _asm popad
        _asm xor eax, eax
        _asm mov al, 1
        _asm ret 4
    }
    _asm popad
    _asm sub esp, 12
    _asm push esi
    _asm mov esi, ecx
    _asm mov eax, 0x4b35a6
    _asm jmp eax
}

// 0x000a53f0
__declspec(naked) void GameNullArgumentHook()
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

// 0x000a5400
// Not called.
int GameReturnTwoHook()
{
    return 2;
}

// 0x000a5410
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
        g_hookBulletHitEntity = (GtaEntity*)*entity;
        if (g_hookBulletHitEntity && g_hookBulletHitEntity->matrix)
        {
            if (!g_netStatsShotCompMode)
            {
                memset(&g_hookBulletInverseMatrix, 0, sizeof(g_hookBulletInverseMatrix));
                memset(&g_hookBulletOrthoMatrix, 0, sizeof(g_hookBulletOrthoMatrix));
                GameOrthoNormalizeRwMatrix(&g_hookBulletOrthoMatrix, g_hookBulletHitEntity->matrix);
                GameInvertRwMatrix(&g_hookBulletInverseMatrix, &g_hookBulletOrthoMatrix);
                GameTransformPoint(&g_hookBulletHitData.offset, &g_hookBulletInverseMatrix, collision);
            }
            else
            {
                g_hookBulletHitData.offset.x = collision->x - g_hookBulletHitEntity->matrix->position.x;
                g_hookBulletHitData.offset.y = collision->y - g_hookBulletHitEntity->matrix->position.y;
                g_hookBulletHitData.offset.z = collision->z - g_hookBulletHitEntity->matrix->position.z;
            }
            g_hookBulletHitData.entity = g_hookBulletHitEntity;
        }
    }
    g_pGame->GetPlayerPed()->SetBulletData(&g_hookBulletHitData);
}

// 0x000a5530
__declspec(naked) void GameClearWeaponTargetHook()
{
    _asm mov g_hookTargetingPed, ecx
    _asm pushad
    if (g_pGame && g_pGame->UsingGamepad())
    {
        _asm popad
        _asm mov ecx, g_hookTargetingPed
        _asm ret
    }
    _asm mov ecx, g_hookTargetingPed
    _asm mov edx, 0x60dc50
    _asm call edx
    _asm popad
    _asm mov ecx, g_hookTargetingPed
    _asm ret
}

// 0x000a5570
__declspec(naked) void GameUpdateAimCoordsHook()
{
    // clang-format off
    _asm mov g_hookAimCoordsCamera, ecx
    _asm mov eax, [esp+4]
    _asm mov g_hookAimCoords, eax
    _asm pushad

    if (g_pNetGame && g_pChat)
        g_pChat->AddDebugMessage("Joypad: %d LocalContext: %u UpdateCameraAim: %f %f %f", g_pGame->UsingGamepad(), g_hookLocalPedControl,
                                 g_hookAimCoords->x, g_hookAimCoords->y, g_hookAimCoords->z);

    _asm mov ecx, g_hookAimCoordsCamera
    _asm push g_hookAimCoords
    _asm mov eax, 0x50cb10
    _asm call eax
    _asm popad
    _asm ret 4
    // clang-format on
}

// 0x000a55f0
// Not called.
int GameReturnZeroHook()
{
    return 0;
}

// 0x000a5600
DWORD GameProcessShotLineOfSight(const CVector* origin, CVector* target, void* collision, void** entity, DWORD buildings, DWORD vehicles, DWORD peds, DWORD objects,
                                 DWORD dummies, DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough)
{
    if (g_netStatsShotCompMode != 2 && g_pedFiringContext && g_pedFiringContext != g_pGame->GetPlayerPed() && g_pedFiringData)
    {
        GtaEntity* hit = (GtaEntity*)g_pedFiringData->entity;
        if (hit && hit->vtable != GTA_VTABLE_DELETED && hit->matrix)
        {
            if (g_netStatsShotCompMode == 0)
                GameTransformPoint(&g_hookAdjustedShotPoint, hit->matrix, &g_pedFiringData->offset);
            else
            {
                g_hookAdjustedShotPoint.x = ((GtaEntity*)g_pedFiringData->entity)->matrix->position.x + g_pedFiringData->offset.x;
                g_hookAdjustedShotPoint.y = ((GtaEntity*)g_pedFiringData->entity)->matrix->position.y + g_pedFiringData->offset.y;
                g_hookAdjustedShotPoint.z = ((GtaEntity*)g_pedFiringData->entity)->matrix->position.z + g_pedFiringData->offset.z;
            }
            target->x = g_hookAdjustedShotPoint.x - origin->x + g_hookAdjustedShotPoint.x;
            target->y = g_hookAdjustedShotPoint.y - origin->y + g_hookAdjustedShotPoint.y;
            target->z = g_hookAdjustedShotPoint.z - origin->z + g_hookAdjustedShotPoint.z;
        }
    }
    g_hookShotLineResult =
        GameProcessLineOfSightRaw(origin, target, collision, entity, buildings, vehicles, peds, objects, dummies, seeThrough, cameraIgnore, shootThrough);
    if (g_netStatsShotCompMode != 2 && g_pedFiringContext)
    {
        if (g_pedFiringContext != g_pGame->GetPlayerPed() && g_pedFiringData && !g_pedFiringData->entity)
        {
            if (*entity == GameFindLocalPed() ||
                ((((GtaPed*)GameFindLocalPed())->pedFlags & GTA_PED_IN_VEHICLE) && *entity == ((GtaPed*)GameFindLocalPed())->vehicle))
            {
                *entity = 0;
                ((CVector*)collision)->x = 0.0f;
                ((CVector*)collision)->y = 0.0f;
                ((CVector*)collision)->z = 0.0f;
                return 0;
            }
        }
    }
    if (g_pedFiringContext && g_pedFiringContext == g_pGame->GetPlayerPed())
        GameRecordBulletHit(origin, target, (const CVector*)collision, entity);
    return g_hookShotLineResult;
}

// 0x000a57e0
__declspec(naked) void GameFireInstantHitHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookShotArguments[0], eax
    _asm mov eax, [esp + 8]
    _asm mov g_hookShotArguments[4], eax
    _asm mov eax, [esp + 12]
    _asm mov g_hookShotArguments[8], eax
    _asm mov eax, [esp + 16]
    _asm mov g_hookShotArguments[12], eax
    _asm mov eax, [esp + 20]
    _asm mov g_hookShotArguments[16], eax
    _asm mov eax, [esp + 24]
    _asm mov g_hookShotArguments[20], eax
    _asm mov eax, [esp + 28]
    _asm mov g_hookShotArguments[24], eax
    _asm mov eax, [esp + 32]
    _asm mov g_hookShotArguments[28], eax
    _asm pushad
    if (g_hookShotArguments[0] != (DWORD)GameFindLocalPed())
    {
        _asm popad
        _asm ret 0x20
    }
    if (g_pNetGame && g_pNetGame->GetPlayerPool())
        g_pNetGame->GetPlayerPool()->ForceCollision();
    if (g_pGame && g_pGame->GetPlayerPed())
        g_pGame->GetPlayerPed()->FireWeapon();
    if (g_pNetGame && g_pNetGame->GetPlayerPool())
        g_pNetGame->GetPlayerPool()->RestoreCollision();
    _asm popad
    _asm ret 0x20
}

// 0x000a58a0
__declspec(naked) void GameFireSniperHook()
{
    _asm mov eax, [esp + 4]
    _asm mov g_hookShotArguments, eax
    _asm pushad
    if (g_hookShotArguments[0] != (DWORD)GameFindLocalPed())
    {
        _asm popad
        _asm ret 0xc
    }
    if (g_pGame && g_pGame->GetPlayerPed())
        g_pGame->GetPlayerPed()->FireWeapon();
    _asm popad
    _asm ret 0xc
}

// 0x000a58f0
__declspec(naked) void GameAddBulletHook()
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

// 0x000a5950
BYTE __cdecl GameCollisionShapesHook(GameEntityCollisionShape* first, GameEntityCollisionShape* second)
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
            if (g_pNetGame->GetObjectPool()->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
        if (g_debugScriptObjects && !g_hookCollisionResult)
        {
            if (g_debugScriptObjects->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
        if (g_pNetGame && !g_pNetGame->disableVehicleCollisions && !g_hookCollisionResult)
        {
            if (g_pNetGame->GetVehiclePool()->TestCollisionShapes(&g_hookCollisionFirst, &g_hookCollisionSecond))
                g_hookCollisionResult = 1;
        }
    }
    return g_hookCollisionResult;
}

// 0x000a5ac0
__declspec(naked) void GameVehicleCollisionHook()
{
    _asm pushad
    if (g_pNetGame && g_pNetGame->disableVehicleCollisions)
    {
        _asm popad
        _asm xor eax, eax
        _asm ret
    }
    _asm popad
    _asm mov eax, 0x41a990
    _asm jmp eax
}

// 0x000a5af0
__declspec(naked) void GameAttachedEntityCheckHook()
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
// 0x000a5b10
__declspec(naked) void GameAutomobileCollisionHook()
{
    _asm mov g_hookContactThis, ecx
    _asm mov edx, [esp]
    _asm mov g_hookContactReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookContactOther, edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->disableVehicleCollisions && g_hookContactThis && g_hookContactOther && g_hookContactOther->model >= 400 && g_hookContactOther->model <= 611 && g_hookContactThis->driver && g_hookContactOther->driver)
    {
        _asm popad
        _asm mov eax, 0
        _asm ret 8
    }
    _asm popad
    _asm mov edx, 0x6ace70
    _asm jmp edx
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5bb0
__declspec(naked) void GameBikeCollisionHook()
{
    _asm mov g_hookContactThis, ecx
    _asm mov edx, [esp]
    _asm mov g_hookContactReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookContactOther, edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->disableVehicleCollisions && g_hookContactThis && g_hookContactOther && g_hookContactOther->model >= 400 && g_hookContactOther->model <= 611 && g_hookContactThis->driver && g_hookContactOther->driver)
    {
        _asm popad
        _asm mov eax, 0
        _asm ret 8
    }
    _asm popad
    _asm mov edx, 0x6bdea0
    _asm jmp edx
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5c50
__declspec(naked) void GameMonsterTruckCollisionHook()
{
    _asm mov g_hookContactThis, ecx
    _asm mov edx, [esp]
    _asm mov g_hookContactReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookContactOther, edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->disableVehicleCollisions && g_hookContactThis && g_hookContactOther && g_hookContactOther->model >= 400 && g_hookContactOther->model <= 611 && g_hookContactThis->driver && g_hookContactOther->driver)
    {
        _asm popad
        _asm mov eax, 0
        _asm ret 8
    }
    _asm popad
    _asm mov edx, 0x6c8ae0
    _asm jmp edx
}

// Raw GTA collision method ABI; suppression returns with RET8.
// 0x000a5cf0
__declspec(naked) void GameBoatCollisionHook()
{
    _asm mov g_hookContactThis, ecx
    _asm mov edx, [esp]
    _asm mov g_hookContactReturn, edx
    _asm mov edx, [esp + 4]
    _asm mov g_hookContactOther, edx
    _asm pushad
    if (g_pNetGame && g_pNetGame->disableVehicleCollisions && g_hookContactThis && g_hookContactOther && g_hookContactOther->model >= 400 && g_hookContactOther->model <= 611 && g_hookContactThis->driver && g_hookContactOther->driver)
    {
        _asm popad
        _asm mov eax, 0
        _asm ret 8
    }
    _asm popad
    _asm mov edx, 0x546d00
    _asm jmp edx
}

// Raw siren query returns AL. The one-shot path deliberately leaves upper EAX.
// 0x000a5d90
__declspec(naked) void GameUsesSirenHook()
{
    if (g_hookSirenOnce)
    {
        g_hookSirenOnce = 0;
        _asm mov al, 1
        _asm ret
    }
    _asm mov g_hookSirenVehicle, ecx
    _asm mov edx, 0x6d8470
    _asm call edx
    _asm mov g_hookSirenResult, al
    if (!g_hookSirenResult)
    {
        _asm pushad
        if (g_pNetGame && g_pNetGame->GetVehiclePool())
        {
            g_hookSirenVehicleId = g_pNetGame->GetVehiclePool()->Find((void*)g_hookSirenVehicle);
            if (g_hookSirenVehicleId != 0xffff && g_pNetGame->GetVehiclePool()->Get(g_hookSirenVehicleId)->HasSiren())
                g_hookSirenResult = 1;
        }
        _asm popad
    }
    _asm mov al, g_hookSirenResult
    _asm ret
}

// 0x000a5e20
// Not called.
__declspec(naked) void GameForwardCallHook()
{
    // clang-format off
    __asm { mov edx,0x72b850
        call edx
        ret }
    // clang-format on
}

// 0x000a5e30
__declspec(naked) void GameAudioStateHook()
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

// 0x000a5e90
__declspec(naked) void GameRequestModelHook()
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

// 0x000a5eb0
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

// 0x000a5f30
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
// 0x000a5fc0
__declspec(naked) void GameVerticalLineHook()
{
    // clang-format off
    __asm { mov eax,[esp]
        mov g_hookVerticalLineReturn,eax
        cmp eax,0x59e8f9
        je original
        mov eax,[esp+0x14]
        test eax,eax
        jz original
        mov byte ptr [esp+0x20],1
    original:
        sub esp,0x2c
        mov eax,0x407c37
        jmp eax }
    // clang-format on
}

// 0x000a5ff0
__declspec(naked) void GameInitializePoolsHook()
{
    // clang-format off
    __asm { mov edx,0x550f10
        call edx
        ret }
    // clang-format on
}

// Jump stubs of hooks the DLL no longer installs; no code reads them.
// 0x000a6000
void GameWriteProtectedDword(DWORD address, DWORD value)
{
    BOOL(WINAPI * protect)(LPVOID, SIZE_T, DWORD, PDWORD) = VirtualProtect;
    DWORD oldProtection, ignoredProtection;
    protect((void*)address, 4, PAGE_EXECUTE_READWRITE, &oldProtection);
    *(DWORD*)address = value;
    protect((void*)address, 4, oldProtection, &ignoredProtection);
}

// 0x000a6040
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
// 0x000a60b0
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

// 0x000a60f0
void GamePrepareHooks()
{
    UnFuck((void*)0x53eb13, 4);
    *(DWORD*)0x0053eb13 = g_gameLoopAddress - 0x53eb17;
    GameWriteProtectedRelativeBranch(0x0058fc53, (DWORD)GameRadarDrawHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0058fbbf, (DWORD)GameCrosshairDrawHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053c104, (DWORD)GameCameraProcessHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053e981, (DWORD)GameProcessHook, 0xe8);
    GameWriteProtectedDword(0x0086d1b0, (DWORD)GamePedRenderHook);
    GameWriteProtectedDword(0x0086c0f0, (DWORD)GamePedRenderHook);
    GameWriteProtectedDword(0x0086c168, (DWORD)GamePedRenderHook);
    GameWriteProtectedDword(0x0086c248, (DWORD)GamePedRenderHook);
    GameWriteProtectedDword(0x0086c3a0, (DWORD)GamePedRenderHook);
    GameWriteProtectedRelativeBranch(0x0053e930, (DWORD)GameUpdateYieldHook, 0xe8);
    return;
}

// 0x000a62e0
void GameInstallHooks()
{
    GamePrepareHooks();
    GameInstallHook(0x4d3aa0, (DWORD)GameAddAnimationHook, 0x4d3934, g_gameHookJumpAddAnimation, 10);
    GameInstallHook(0x4d4610, (DWORD)GameBlendAnimationHook, 0x4d4609, g_gameHookJumpBlendAnimation, 7);
    GameWriteProtectedDword(0x0086d190, (DWORD)GamePlayerPedProcessControlHook);
    GameWriteProtectedDword(0x0086c0d0, (DWORD)GameCivilianPedProcessControlHook);
    GameWriteProtectedDword(0x0086d744, (DWORD)GameUseGunSetPedPositionHook);
    GameWriteProtectedRelativeBranch(0x007330a2, (DWORD)GameWeaponSkillHook, 0xe8);
    GameWriteProtectedDword(0x0086d194, (DWORD)GamePedProcessCollisionHook);
    GameWriteProtectedRelativeBranch(0x005689fd, (DWORD)GameWorldProcessHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053ea03, (DWORD)GamePlayerPosesHook, 0xe8);
    GameWriteProtectedDword(0x00871148, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x008721c8, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871388, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871970, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x008716a8, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871550, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871800, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871b10, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00872398, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedDword(0x00871c50, (DWORD)GameVehicleProcessControlHook);
    GameWriteProtectedRelativeBranch(0x00501b1d, (DWORD)GameVehicleAudioHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x00501b42, (DWORD)GameVehicleAudioHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x00501fc2, (DWORD)GameVehicleAudioHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x00502067, (DWORD)GameVehicleAudioHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x005021ae, (DWORD)GameVehicleAudioHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x005869bf, (DWORD)GameGangZoneDrawHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x005759e4, (DWORD)GameGangZoneDrawHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x00609a4e, (DWORD)GameCJWalkHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x004579c6, (DWORD)GamePickupHook, 0xe9);
    GameWriteProtectedRelativeBranch(0x0073c252, (DWORD)GameLocalWeaponStateHook, 0xe9);
    GameWriteProtectedRelativeBranch(0x0073ace2, (DWORD)GameEmptyHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x006f8cf8, (DWORD)GameTrainSpeedHook, 0xe8);
    GameInstallHook(0x6402f0, (DWORD)GameEnterCarAsDriverHook, 0x6919bb, g_gameHookJumpEnterCarAsDriver, 7);
    GameInstallHook(0x63b8c0, (DWORD)GameLeaveCarHook, 0x63b8ba, g_gameHookJumpLeaveCar, 7);
    GameInstallHook(0x438576, (DWORD)GameCheatHook, 0x4385aa, g_gameHookJumpCheat, 7);
    GameInstallHook(0x584770, (DWORD)GameRadarColorHook, 0x584a79, g_gameHookJumpRadarColor, 7);
    GameInstallHook(0x53c900, (DWORD)GameQuitHook, 0x53c8f1, g_gameHookJumpQuit, 7);
    GameInstallHook(0x4b5ac0, (DWORD)GamePedDamageHook, 0x4b5abc, g_gameHookJumpPedDamage, 6);
    GameWriteProtectedRelativeBranch(0x004d41c0, (DWORD)GameAnimationNullCheckHook, 0xe9);
    GameWriteProtectedRelativeBranch(0x004e7427, (DWORD)GamePreviewPedHook, 0xe8);
    GameInstallHook(0x738f3a, (DWORD)GameProjectileObjectHook, 0x738b1b, g_gameHookJumpProjectileObject, 6);
    GameInstallHook(0x738877, (DWORD)GameDetonatorProjectilesHook, 0x73885b, g_gameHookJumpDetonatorProjectiles, 6);
    GameInstallHook(0x6a0050, (DWORD)GameTextGetHook, 0x6a0043, g_gameHookJumpTextGet, 9);
    GameWriteProtectedRelativeBranch(0x006fded6, (DWORD)GameRasterCreateHook, 0xe8);
    if (g_gameVersion == 1)
    {
        GameInstallHook(0x7fb020, (DWORD)GameRasterDestroyHook, 0x59c721, g_gameHookJumpRasterDestroy, 6);
        g_gameHookFarClipReturn = 0x7fb026;
    }
    else
    {
        GameInstallHook(0x7fb060, (DWORD)GameRasterDestroyHook, 0x59c721, g_gameHookJumpRasterDestroy, 6);
        g_gameHookFarClipReturn = 0x7fb066;
    }
    GameWriteProtectedRelativeBranch(0x006d0e7e, (DWORD)GameLicensePlateHook, 0xe8);
    GameWriteProtectedDword(0x00866fa8, (DWORD)GameObjectRenderHook);
    GameWriteProtectedRelativeBranch(0x00586c0a, (DWORD)GamePlayerCenterHook, 0xe8);
    GameInstallHook(0x538090, (DWORD)GameLoadObjectInstanceHook, 0x538084, g_gameHookJumpLoadObjectInstance, 7);
    GameWriteProtectedRelativeBranch(0x00718599, (DWORD)GameFontRenderHook, 0xe8);
    GameWriteProtectedDword(0x00866f7c, (DWORD)GameObjectCreateRwObjectHook);
    GameWriteProtectedDword(0x00866f80, (DWORD)GameObjectDeleteRwObjectHook);
    GameWriteProtectedDword(0x008585e8, (DWORD)GameObjectDeleteRwObjectHook);
    GameWriteProtectedDword(0x00871218, (DWORD)GameBreakTowLinkHook);
    GameWriteProtectedDword(0x00871778, (DWORD)GameBreakTowLinkHook);
    GameWriteProtectedDword(0x008718d0, (DWORD)GameBreakTowLinkHook);
    GameWriteProtectedDword(0x00871a40, (DWORD)GameBreakTowLinkHook);
    GameWriteProtectedDword(0x00871be0, (DWORD)GameBreakTowLinkHook);
    GameWriteProtectedRelativeBranch(0x005648d3, (DWORD)GameAttachedEntityHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053dfdd, (DWORD)GameRenderEverythingHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0053e019, (DWORD)GameRenderFadingEntitiesHook, 0xe8);
    GameInstallHook(0x5534b0, (DWORD)GameAddEntityToRenderListHook, 0x5534a6, g_gameHookJumpAddEntityToRenderList, 9);
    GameWriteProtectedRelativeBranch(0x005342f9, (DWORD)GameNullArgumentHook, 0xe8);
    GameInstallHook(0x4b35a0, (DWORD)GameDamageAffectsPedHook, 0x4b3433, g_gameHookJumpDamageAffectsPed, 6);
    GameWriteProtectedRelativeBranch(0x0041b02e, (DWORD)GameCollisionShapesHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0041af80, (DWORD)GameVehicleCollisionHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x0041ab78, (DWORD)GameAttachedEntityCheckHook, 0xe8);
    GameWriteProtectedDword(0x00871178, (DWORD)GameAutomobileCollisionHook);
    GameWriteProtectedDword(0x008716d8, (DWORD)GameAutomobileCollisionHook);
    GameWriteProtectedDword(0x008719a0, (DWORD)GameAutomobileCollisionHook);
    GameWriteProtectedDword(0x00871b40, (DWORD)GameAutomobileCollisionHook);
    GameWriteProtectedDword(0x008713b8, (DWORD)GameBikeCollisionHook);
    GameWriteProtectedDword(0x00871580, (DWORD)GameBikeCollisionHook);
    GameWriteProtectedDword(0x00871830, (DWORD)GameMonsterTruckCollisionHook);
    GameWriteProtectedDword(0x008721f8, (DWORD)GameBoatCollisionHook);
    GameWriteProtectedRelativeBranch(0x006e0954, (DWORD)GameUsesSirenHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x006b2bcb, (DWORD)GameUsesSirenHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x004f77da, (DWORD)GameUsesSirenHook, 0xe8);
    GameWriteProtectedDword(0x00872a74, (DWORD)GameAudioStateHook);
    GameInstallHook(0x5674e0, (DWORD)GameVerticalLineHook, 0x5674db, g_gameHookJumpVerticalLine, 6);
    return;
}

// 0x000a6ff0
void GameInstallModelInfoHook()
{
    GameInstallHook(0x4087ea, (DWORD)GameRequestModelHook, 0x4087d7, g_gameCustomModelHookJump, 6);
}

// 0x000a7010
void GameInstallShotHooks()
{
    GameWriteProtectedRelativeBranch(0x742495, (DWORD)GameFireInstantHitHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x7424ec, (DWORD)GameFireInstantHitHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x742548, (DWORD)GameFireInstantHitHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x740721, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x740b69, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x736247, (DWORD)GameProcessShotLineOfSight, 0xe8);
    GameWriteProtectedRelativeBranch(0x7424cb, (DWORD)GameFireSniperHook, 0xe8);
    GameWriteProtectedRelativeBranch(0x73ac4b, (DWORD)GameAddBulletHook, 0xe8);
}

// 0x000a71c0
void GameInstallVehicleDamageFilter()
{
    GameWriteProtectedRelativeBranch(0x6d7c90, (DWORD)GameVehicleDamageHook, 0xe9);
}
