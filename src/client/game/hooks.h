#ifndef SAMP_GAME_HOOKS_H
#define SAMP_GAME_HOOKS_H
#include <windows.h>

class CPlayerPool;
class CMatrix;
struct CVector;
struct PedBulletData;
struct KeyPad;
struct GtaEntity;
struct GtaPed;
struct GtaVehicle;
struct GtaMarker;
class CVehiclePool;
class CVehicle;
struct CameraAim;
extern CPlayerPool* g_hookDamagePlayerPool;
extern WORD g_hookDamagePlayerId;
extern DWORD g_hookVehicleDamageAttacker;
extern DWORD g_hookVehicleDamageReceiver;
extern DWORD g_hookVehicleDamageWord;
extern DWORD g_hookVehicleDamageBlocked;
extern DWORD g_hookVehicleDamageReturn;
extern GtaEntity* g_hookBulletHitEntity;
extern PedBulletData g_hookBulletHitData;
extern CMatrix g_hookBulletInverseMatrix;
extern CMatrix g_hookBulletOrthoMatrix;
// Shared native DWORD slots at18F66C..18F688; the three-argument hook reuses slot0.
extern DWORD g_hookShotArguments[8];
extern CVector g_hookAdjustedShotPoint;
extern DWORD g_hookShotLineResult;
BOOL GameShouldBlockVehicleDamage(void* vehicle, void* attacker, DWORD unused);
// Second pointer is deliberately unused; native RET16.
void __stdcall GameRecordBulletHit(const CVector* origin, const CVector* target, const CVector* collision, void** entity);
// Raw cdecl GTA adapter retains the full backend EAX result.
DWORD GameProcessShotLineOfSight(const CVector* origin, CVector* target, void* collision, void** entity, DWORD buildings, DWORD vehicles, DWORD peds, DWORD objects, DWORD dummies,
                                 DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough);
// Raw GTA callback ABIs; address-only declarations, never ordinary void() calls.
void GameVehicleDamageHook();
void GameFireInstantHitHook();
void GameFireSniperHook();
void GameAddBulletHook();
extern DWORD g_gameLoopAddress;
extern DWORD g_gameHookFarClipReturn;
extern BYTE g_gameHookJumpAddAnimation[10];
extern BYTE g_gameHookJumpBlendAnimation[7];
extern BYTE g_gameHookJumpEnterCarAsDriver[7];
extern BYTE g_gameHookJumpLeaveCar[7];
extern BYTE g_gameHookJumpCheat[7];
extern BYTE g_gameHookJumpRadarColor[7];
extern BYTE g_gameHookJumpQuit[7];
extern BYTE g_gameHookJumpPedDamage[6];
extern BYTE g_gameHookJumpProjectileObject[6];
extern BYTE g_gameHookJumpDetonatorProjectiles[6];
extern BYTE g_gameHookJumpTextGet[9];
extern BYTE g_gameHookJumpRasterDestroy[6];
extern BYTE g_gameHookJumpLoadObjectInstance[7];
extern BYTE g_gameHookJumpAddEntityToRenderList[9];
extern BYTE g_gameHookJumpDamageAffectsPed[6];
extern BYTE g_gameHookJumpVerticalLine[6];
// Raw callback declarations for installing addresses. Recovered bodies and exact
// entry ABIs are tracked in the callback review; remaining bodies stay open.
// Do not call these through the provisional void() types from ordinary C++.
void GameUpdateYieldHook();
void GameRadarDrawHook();
void GameCrosshairDrawHook();
void GamePlayerPosesHook();
void GameCameraProcessHook();
void GameProcessHook();
void GamePlayerPedProcessControlHook();
void GameCivilianPedProcessControlHook();
void GameWeaponSkillHook();
void GameUseGunSetPedPositionHook();
void GameVehicleProcessControlHook();
void GameVehicleAudioHook();
void GameEnterCarAsDriverHook();
void GameLeaveCarHook();
void GameRadarColorHook();
void GameCheatHook();
void GameQuitHook();
void GamePedDamageHook();
void GameEmptyHook();
void GameLocalWeaponStateHook();
void GameTrainSpeedHook();
void GameAnimationNullCheckHook();
void GamePedRenderHook();
void GameGangZoneDrawHook();
void GameCJWalkHook();
void GamePickupHook();
void GameProjectileObjectHook();
void GameDetonatorProjectilesHook();
void GameTextGetHook();
void GamePedProcessCollisionHook();
// Raw installed ABI: no arguments, returns the preview backing pointer in EAX.
// The void() declaration is an installation-address type, not a calling prototype.
void GamePreviewPedHook();
void GameAddAnimationHook();
void GameBlendAnimationHook();
void GameRasterDestroyHook();
void GameRasterCreateHook();
void GameLicensePlateHook();
void GameObjectRenderHook();
void GameWorldProcessHook();
void GamePlayerCenterHook();
void GameLoadObjectInstanceHook();
void GameObjectCreateRwObjectHook();
void GameObjectDeleteRwObjectHook();
void GameFontRenderHook();
void GameBreakTowLinkHook();
void GameAttachedEntityHook();
void GameRenderEverythingHook();
void GameRenderFadingEntitiesHook();
void GameAddEntityToRenderListHook();
void GameDamageAffectsPedHook();
void GameNullArgumentHook();
struct GameEntityCollisionShape;
BYTE __cdecl GameCollisionShapesHook(GameEntityCollisionShape* first, GameEntityCollisionShape* second);
void GameVehicleCollisionHook();
void GameAttachedEntityCheckHook();
void GameAutomobileCollisionHook();
void GameBikeCollisionHook();
void GameMonsterTruckCollisionHook();
void GameBoatCollisionHook();
void GameUsesSirenHook();
void GameAudioStateHook();
void GameVerticalLineHook();
void GameInitializePoolsHook();
void GameInstallHook(DWORD address, DWORD function, DWORD storage, const BYTE* jumpCode, int size);
void GamePrepareHooks();
void GameInstallHooks();
// Raw GTA callback; not an ordinary void() call interface.
void GameRequestModelHook();
void GameInstallModelInfoHook();
extern BYTE g_gameCustomModelHookJump[6];

void GameReleaseCachedRasterBuffer();

void GameDisablePedRemoteCall();
void GameRestorePedRemoteCall();

void GameWriteProtectedDword(DWORD address, DWORD value);
void GameWriteProtectedRelativeBranch(DWORD address, DWORD target, BYTE opcode);

// Raw GameHook_* declarations below are installation addresses, not ordinary
// C++ call interfaces: native register inputs, stack prologues and tail jumps.
void GameRestoreHudDraw();
void GameDisablePedControlCalls();
void GameRestorePedControlCalls();
void GameGatedCallHook();
void GameFarClipHook();
void GameMouseDeviceHook();
void GameTaskNullCheckHook();
void GameScriptNullCheckHook();
void GameRandomHook();
void* GameAllocateHookBuffer();
void GameFrameLimiterHook();
void GameMessagesDisplayHook();
void GamePassThroughHook();
void GameRecordReturnHook();
void GameRecordObjectHook();
extern DWORD g_hookGatedCallEnabled;
extern DWORD g_hookRandomReturn;
extern DWORD g_hookRecordedReturn;
extern DWORD g_hookRecordedObject;

// Additional raw hook entries: address-only declarations, not C++ call interfaces.
extern DWORD g_hookBlendHierarchyContinue;
extern DWORD g_hookAnimationSyncContinue;
extern WORD g_hookFoundAnimation;
extern WORD g_hookLightsVehicleId;
extern DWORD g_hookCameraCallThis;
extern DWORD g_hookSpeechForceAudible;
extern DWORD g_hookFireOrigin;
extern DWORD g_hookSavedGunConstant;
extern DWORD g_hookVirtualCallResult;
extern DWORD g_hookOpenDoorIndex;
extern DWORD g_hookOpenDoorRatio;
extern CVector g_hookAimRayTarget;
extern DWORD g_hookFireEnd;
extern DWORD g_hookCameraCallArgument4;
extern DWORD g_hookFireFlagA;
extern DWORD g_hookCameraCallArgument2;
extern DWORD g_hookSpeechId;
extern DWORD g_hookFireVictim;
extern DWORD g_hookCameraCallArgument5;
extern DWORD g_hookSpeechFrontend;
extern CVector g_hookAimRayOrigin;
extern DWORD g_hookCameraCallArgument1;
extern DWORD g_hookSpeechProbability;
extern DWORD g_hookOpenDoorReturn;
extern DWORD g_hookRemapVehicle;
extern DWORD g_hookAnimationHierarchy;
extern DWORD g_hookCameraCallArgument3;
extern DWORD g_hookOpenDoorComponent;
extern DWORD g_hookVirtualCallThis;
extern DWORD g_hookSpeechOverrideSilence;
extern DWORD g_hookSpeechDelay;
extern DWORD g_hookFireTarget;
extern DWORD g_hookRemapIndex;
extern DWORD g_hookOpenDoorPlaySound;
extern DWORD g_hookCameraCallArgument0;
extern DWORD g_hookFireFlagB;
extern DWORD g_hookGunTaskResult;
extern DWORD g_hookAnimationSyncSource;
extern DWORD g_hookAnimationKey;
extern void* g_hookOpenDoorPed;
extern GtaVehicle* g_hookLightsVehicle;
extern CVehiclePool* g_hookLightsVehiclePool;
extern CVehicle* g_hookLightsClientVehicle;
extern DWORD g_hookFirePed;
extern DWORD g_hookTargetingPed;
extern CVector* g_hookAimCoords;
extern DWORD g_hookAimCoordsCamera;
void GameUseGunProcessPedHook();
void GameVirtualCallHook();
void GamePedSayHook();
void GameVehicleRemapHook();
void GameBlendHierarchyHook();
void GameAddAnimationAndSyncHook();
void GameOpenDoorHook();
void GameVehicleLightsHook();
void GameCameraCallHook();
void GameWeaponFireHook();
void GameWeaponFireInstantHitHook();
void GameClearWeaponTargetHook();
void GameUpdateAimCoordsHook();

// Raw installation-only entries; register/stack ABI is documented in analysis.
extern CMatrix g_hookAimOffsetMatrix;
extern CMatrix g_hookMountedMatrix;
extern DWORD g_hookVisibilityCameraPosition[3];
extern BYTE g_hookVisibilityRestoreA[22];
extern WORD g_hookVisibilityRestoreB;
extern DWORD g_hookAbortPriority;
extern DWORD g_hookAimCameraOrientation;
extern DWORD g_hookVisibilitySavedCamera[3];
extern DWORD g_hookAimCamera;
extern DWORD g_hookAimCameraSpeed;
extern DWORD g_hookConvertBuffer;
extern CameraAim* g_hookAimCameraAim;
extern DWORD g_hookAimCameraSpeedTarget;
extern DWORD g_hookConvertArgument;
extern DWORD g_hookVisibilityDistance;
extern DWORD g_hookAimCameraTarget;
extern DWORD g_hookAimCameraReturn;
extern DWORD g_hookAbortEvent;
extern GtaVehicle* g_hookAimCameraVehicle;
extern DWORD g_hookPlayerOnFootTask;
extern DWORD g_hookConvertModel;
extern DWORD g_hookVisibilityEntity;
extern DWORD g_hookVisibilityArgument;
extern DWORD g_hookVisibilityResult;
void GamePlayerOnFootAbortHook();
void GamePlayerOnFootProcessPedHook();
void GameAimWeaponCameraHook();
void GameStreamingConvertHook();
void GameEntityVisibilityHook();

// Raw ABI entries are declared in hooks.h for address installation only.
// Recovered bodies are naked because callers supply registers or an in-flight
// GTA stack frame, and some paths tail-jump into the original game function.
extern DWORD g_hookRadarIndex;
extern DWORD g_hookCheatFunction;
extern GtaPed* g_hookCameraPed;
extern DWORD g_hookRenderEsi;
extern DWORD g_hookRenderEbx;
extern DWORD g_hookFreedBuffer;
extern DWORD g_hookKeepBuffer;
extern DWORD g_hookCachedBuffer;
extern DWORD g_hookAllocateFunction;
extern DWORD g_hookSavedEsi;
extern DWORD g_hookRenderReturn;
extern BYTE g_hookRenderRestore[3];
extern DWORD g_hookSavedFontA;
extern DWORD g_hookSavedFontB;

extern DWORD g_hookHudScaleX;
extern DWORD g_hookHudScaleY;
extern float g_hookHudWidth;
extern float g_hookHudHeight;
extern BYTE g_hookHudAspectFix;
extern float* g_gameRadarHeight;
extern float* g_gameRadarWidth;
extern const float g_hookHudScaleNumerator;
extern DWORD g_hookFogEnabled;
extern DWORD g_hookDisableFog;
extern GtaPed* g_hookCollisionPed;
extern CMatrix g_hookSavedMatrix;
extern CVector g_hookSavedSpeed;
extern DWORD g_hookHornArgument;
extern DWORD g_hookHornThis;
extern GtaVehicle* g_hookHornVehicle;
extern BYTE g_hookHornStatus;
extern DWORD g_hookAnimationReturn;
extern DWORD g_hookAnimationClump;
extern DWORD g_hookAnimationGroup;
extern DWORD g_hookAnimationId;
extern DWORD g_hookAnimationBlend;
extern GtaPed* g_hookAnimationPed;
extern DWORD g_hookAnimationLocalClump;
extern DWORD g_hookAnimationType;
extern DWORD g_hookQueuedAnimationGroup;
extern DWORD g_hookQueuedAnimationId;
extern DWORD g_hookQueuedAnimationBlend;
extern DWORD g_hookAnimationContinueA;
extern DWORD g_hookAnimationContinueB;
extern GtaEntity* g_hookRenderObject;
extern BYTE g_hookObjectRestore[5];
extern GtaMarker* g_hookMarker;
extern DWORD g_hookMarkerArgument;
extern DWORD g_hookSuppressAllMarkers;
void GamePrepareHudDraw();
void GameSetupD3DFog(DWORD enabled);

extern BYTE g_hookHudPrepared;
extern BYTE g_hookCameraHudPrepared;
extern DWORD g_hookAudioSavedState;
extern DWORD g_hookAudioArgument0;
extern DWORD g_hookAudioArgument1;
extern DWORD g_hookVerticalLineReturn;

extern WORD* g_hookCameraModeWord;
extern BYTE g_hookSavedPlayer;
extern BYTE g_hookPlayerIndex;
extern DWORD g_hookPedControlThis;
extern DWORD g_hookWeaponResult;
extern DWORD g_hookRestoreSkills;
extern DWORD g_hookLocalPedControl;
extern DWORD g_hookRestoreKeys;
extern BYTE g_hookSavedCameraMode;
extern WORD g_hookSavedCameraModeWord;
extern DWORD g_hookVehicleProcess;
extern GtaVehicle* g_hookControlVehicle;
extern DWORD g_hookVehicleVtable;
extern KeyPad* g_hookVehicleKeys;
extern BYTE g_hookVehicleStatus;
extern DWORD g_hookVehicleLean;
extern DWORD g_hookVehicleLeanTarget;
extern int g_gameVehicleModel;
extern DWORD g_gameLinkedVehicle;
extern float g_gameVehicleDistanceSquared;
extern CMatrix* g_gameLocalPedMatrix;
extern CMatrix* g_gameVehicleMatrix;
extern const float g_gameStreamingDistanceSquared;
BYTE __stdcall GameFindPlayerPedIndex(void* ped);
BOOL __stdcall GameIsTrainVehicle(void* vehicle);
BOOL __stdcall GameHasOccupiedLinkedVehicle(void* vehicle);
BOOL __stdcall GameIsVehicleInStreamingArea(void* vehicle);

class CObjectPool;
// The debug script's object pool (game/debugscript.cpp).
extern CObjectPool* g_debugScriptObjects;
class CObject;
extern DWORD g_hookPickupBackend;
extern char* g_hookMenuTextResult;
extern CVector g_hookPassengerCameraPosition;
extern GtaVehicle* g_hookTrailerBackend;
extern CVehiclePool* g_hookTrailerPool;
extern WORD g_hookTrailerId;
extern CVehicle* g_hookTrailerVehicle;
extern DWORD g_hookObjectSavedStack;
extern GtaEntity* g_hookObjectBackend;
extern DWORD g_hookObjectResult;
extern CObject* g_hookObjectRotationWrapper;
extern CObjectPool* g_hookObjectDrawPool;
extern GtaEntity* g_hookObjectDrawBackend;
extern CObject* g_hookObjectDrawWrapper;
class CPlayerPool;
class CRemotePlayer;
struct GameEntityCollisionShape;
extern DWORD g_hookMaterialReturn;
extern GtaEntity* g_hookMaterialBackend;
extern CPlayerPool* g_hookMaterialPlayerPool;
extern DWORD g_hookSurfingIndex;
extern CRemotePlayer* g_hookSurfingRemote;
extern GameEntityCollisionShape g_hookCollisionFirst;
extern GameEntityCollisionShape g_hookCollisionSecond;
extern BYTE g_hookCollisionResult;
extern const float g_hookCollisionBoundHigh;

extern GtaVehicle* g_hookContactThis;
extern GtaVehicle* g_hookContactOther;
extern DWORD g_hookContactReturn;
extern DWORD g_hookSirenVehicle;
extern BYTE g_hookSirenResult;
extern DWORD g_hookSirenOnce;
extern WORD g_hookSirenVehicleId;
extern DWORD g_hookPedQueryThis;
extern DWORD g_hookPedQueryPed;

extern DWORD g_clientPreviousRenderState;

extern DWORD g_clientRenderCaller;

extern DWORD g_clientRenderState;

extern DWORD g_clientRenderValue;

// Installs the recovered callback into the current RenderWare engine table.
void ClientInstallRenderStateHook();

// Naked two-word GTA render-state callback; tail-jumps through original target.
void ClientRenderStateHook();

class CLocalPlayer;
extern DWORD g_hookPedSavedHealth;
extern CPlayerPool* g_hookFaultPlayerPool;
extern WORD g_hookFaultPlayerId;
extern CRemotePlayer* g_hookFaultRemotePlayer;
extern BYTE g_hookPedRestoreA[6];
extern BYTE g_hookPedRestoreB[6];
extern BYTE g_hookPedRemoteRestore[5];
void GameRunPedControlBackend();
// samp.dll RVA: unknown (reconstruction-only body helper extracted from A26D0; no standalone native entry)
// Native policy helpers; their protocol send methods remain separate dependencies.
BOOL GameNotifyEnterVehicle();
BOOL __stdcall GameNotifyPedDamage(void* response, void* ped);
extern DWORD g_hookIgnoreNextExit;
extern DWORD g_hookExitTask;
extern CVehiclePool* g_hookEventVehiclePool;
extern WORD g_hookEventVehicleId;
extern CVehicle* g_hookExitVehicle;
extern CLocalPlayer* g_hookEventLocalPlayer;
extern CMatrix g_hookExitMatrix;
extern DWORD g_hookExitTaskArgument;
extern const float g_hookTrainExitOffset;
extern DWORD g_hookQuitDeadline;
extern void* g_hookDamageResponse;
extern GtaPed* g_hookDamagePed;
WORD GameResolveDamagePlayer(void* entity);
WORD GameResolveDamageActor(void* entity);
extern CVehicle* g_hookEnterVehicle;
#endif
