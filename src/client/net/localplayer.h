#ifndef SAMP_LOCAL_PLAYER_INTERFACE_H
#define SAMP_LOCAL_PLAYER_INTERFACE_H
#include "game/quaternion.h"
#include "game/scripting.h"
#include <stddef.h>
#include <windows.h>
// Native synchronization records shared by senders and receivers, as in 0.2x.
// Plain packed storage; no standalone native constructors are established.
#pragma pack(push, 1)
struct LocalOnfootSyncData
{
    WORD leftRight, upDown, keys;
    CVector position;
    GameQuaternion rotation;
    BYTE health, armour;
    union
    {
        BYTE weaponAim;
        struct
        {
            BYTE weapon : 6, aimKeys : 2;
        };
    };
    BYTE specialAction;
    CVector speed, surfingOffset;
    WORD surfingVehicle;
    DWORD animation;
};
struct LocalIncarSyncData
{
    WORD vehicle, leftRight, upDown, keys;
    GameQuaternion rotation;
    CVector position, speed;
    float health;
    BYTE pedHealth, armour;
    union
    {
        BYTE weaponAim;
        struct
        {
            BYTE weapon : 6, aimKeys : 2;
        };
    };
    BYTE siren, landingGear;
    WORD trailer;
    union
    {
        DWORD modelData;
        float trainSpeed;
    };
};
#pragma pack(pop)
typedef char LocalOnfootSyncExtent[(sizeof(LocalOnfootSyncData) == 68) ? 1 : -1];
typedef char LocalIncarSyncExtent[(sizeof(LocalIncarSyncData) == 63) ? 1 : -1];

#pragma pack(push, 1)
struct LocalAimSyncData
{
    BYTE cameraMode;
    CVector front, source;
    float aimZ;
    BYTE zoom : 6;
    BYTE weaponState : 2;
    BYTE aspect;
};
struct LocalTrailerSyncData
{
    WORD vehicle;
    CVector position;
    GameQuaternion rotation;
    CVector speed, turnSpeed;
};
struct LocalPassengerSyncData
{
    WORD vehicle;
    union
    {
        BYTE seatFlags;
        struct
        {
            BYTE seat : 6, driveby : 1, dance : 1;
        };
    };
    union
    {
        BYTE weaponAim;
        struct
        {
            BYTE weapon : 6, aimKeys : 2;
        };
    };
    BYTE health, armour;
    WORD leftRight, upDown, keys;
    CVector position;
};
#pragma pack(pop)
typedef char LocalAimSyncExtent[(sizeof(LocalAimSyncData) == 31) ? 1 : -1];
typedef char LocalTrailerSyncExtent[(sizeof(LocalTrailerSyncData) == 54) ? 1 : -1];
typedef char LocalPassengerSyncExtent[(sizeof(LocalPassengerSyncData) == 24) ? 1 : -1];

#pragma pack(push, 1)
struct UnoccupiedSyncData
{
    WORD vehicle;
    BYTE seat;
    CVector right, up, position, speed, turnSpeed;
    float health;
};
#pragma pack(pop)
typedef char UnoccupiedSyncExtent[(sizeof(UnoccupiedSyncData) == 67) ? 1 : -1];

#pragma pack(push, 1)
struct BulletSyncData
{
    BYTE type;
    WORD targetId;
    CVector origin, target, offset;
    BYTE weapon;
};
#pragma pack(pop)
typedef char BulletSyncExtent[(sizeof(BulletSyncData) == 40) ? 1 : -1];
typedef char OnfootPositionOffset[(offsetof(LocalOnfootSyncData, position) == 6) ? 1 : -1];
typedef char OnfootRotationOffset[(offsetof(LocalOnfootSyncData, rotation) == 0x12) ? 1 : -1];
typedef char OnfootHealthOffset[(offsetof(LocalOnfootSyncData, health) == 0x22) ? 1 : -1];
typedef char OnfootSpeedOffset[(offsetof(LocalOnfootSyncData, speed) == 0x26) ? 1 : -1];
typedef char OnfootSurfingOffset[(offsetof(LocalOnfootSyncData, surfingOffset) == 0x32) ? 1 : -1];
typedef char OnfootAnimationOffset[(offsetof(LocalOnfootSyncData, animation) == 0x40) ? 1 : -1];
typedef char IncarRotationOffset[(offsetof(LocalIncarSyncData, rotation) == 8) ? 1 : -1];
typedef char IncarPositionOffset[(offsetof(LocalIncarSyncData, position) == 0x18) ? 1 : -1];
typedef char IncarSpeedOffset[(offsetof(LocalIncarSyncData, speed) == 0x24) ? 1 : -1];
typedef char IncarHealthOffset[(offsetof(LocalIncarSyncData, health) == 0x30) ? 1 : -1];
typedef char IncarPedHealthOffset[(offsetof(LocalIncarSyncData, pedHealth) == 0x34) ? 1 : -1];
typedef char IncarTrailerOffset[(offsetof(LocalIncarSyncData, trailer) == 0x39) ? 1 : -1];
typedef char IncarModelDataOffset[(offsetof(LocalIncarSyncData, modelData) == 0x3b) ? 1 : -1];
typedef char AimZOffset[(offsetof(LocalAimSyncData, aimZ) == 25) ? 1 : -1];
typedef char AimAspectOffset[(offsetof(LocalAimSyncData, aspect) == 30) ? 1 : -1];
typedef char TrailerRotationOffset[(offsetof(LocalTrailerSyncData, rotation) == 14) ? 1 : -1];
typedef char TrailerSpeedOffset[(offsetof(LocalTrailerSyncData, speed) == 30) ? 1 : -1];
typedef char PassengerKeysOffset[(offsetof(LocalPassengerSyncData, keys) == 10) ? 1 : -1];
typedef char PassengerPositionOffset[(offsetof(LocalPassengerSyncData, position) == 12) ? 1 : -1];
typedef char UnoccupiedPositionOffset[(offsetof(UnoccupiedSyncData, position) == 27) ? 1 : -1];
typedef char UnoccupiedHealthOffset[(offsetof(UnoccupiedSyncData, health) == 63) ? 1 : -1];
typedef char BulletTargetOffset[(offsetof(BulletSyncData, targetId) == 1) ? 1 : -1];
typedef char BulletOriginOffset[(offsetof(BulletSyncData, origin) == 3) ? 1 : -1];
typedef char BulletWeaponOffset[(offsetof(BulletSyncData, weapon) == 39) ? 1 : -1];

class CPed;
class CEntity;
class CVehicle;
struct CVector;
struct PedBulletData;
namespace Scripting
{
struct OpcodeInfo;
}
#pragma pack(push, 1)
// Native 50-byte spawn record. The byte at09 remains semantically unknown.
// These packed records have no established standalone native constructors.
struct LocalSpawnInfo
{
    BYTE team;
    int model, customModel;
    BYTE unknown09;
    CVector position;
    float rotation;
    int weapons[3], ammo[3];
};
struct LocalPlayerState
{
    CPed* ped;
    LocalTrailerSyncData trailer;
    LocalOnfootSyncData onfoot;
    LocalPassengerSyncData passenger;
    LocalIncarSyncData incar;
    LocalAimSyncData aim;
    DWORD active, wasted;
    WORD currentVehicle, lastVehicle;
    DWORD animation, animationSent;
    WORD cameraTargets[4];
    DWORD cameraTargetTick;
    CVector headDirection;
    DWORD headUpdateTick, headTaskTick, lastChangedDataTick;
    DWORD spectating;
    BYTE team;
    WORD unknown131;
    DWORD lastSendTick, lastSpectatorSendTick, lastAimSendTick, lastStatsSendTick;
    DWORD spawnPermission, classSelectionTick, initialSelectionTick;
    LocalSpawnInfo spawnInfo;
    DWORD hasSpawnInfo;
    DWORD weaponsUpdateTick;
    WORD aimedPlayer, aimedActor;
    BYTE currentWeapon, lastWeapons[13];
    DWORD lastAmmo[13];
    DWORD passengerDriveby;
    BYTE interior;
    DWORD rcMode;
    BYTE unknown1d8[0x100];
    WORD surfingId;
    DWORD surfingTick;
    CEntity* surfingEntity;
    DWORD surfingLocked, surfingMode;
    CVector surfingOffset;
    DWORD unknown2f6, rawSurfState2fa;
    DWORD wantsAnotherClass;
    int selectedClass;
    DWORD waitingForSpawnReply, rawFlag30a, zoneDisplayTick;
    BYTE spectateCameraMode, spectateType;
    DWORD spectateId, spectateProcessed;
    WORD damageVehicle;
    DWORD panelsDamage, doorsDamage;
    BYTE lightsDamage, tiresDamage;
};
class CLocalPlayer
{
public:
    // 0x000136a0 scalar deleting destructor
    ~CLocalPlayer() {}
    // Requests next class selection; does not spawn or change active state.
    // 0x00017770
    void ReturnToClassSelection() { m_state.wantsAnotherClass = 1; }
    // Raw DWORD flag used while the local ped is removed for RC driving.
    // 0x0009e940
    DWORD GetRCModeState() { return m_state.rcMode; }
    // Returns the raw DWORD, without bool normalization.
    // 0x00008170
    DWORD GetActiveState() { return m_state.active; }
    // 0x0000e2a0
    CEntity* GetSurfingEntity() { return m_state.surfingEntity; }
    // Clears only the entity and mode, retaining lock and offset state.
    // 0x00017760
    void ClearSurfingEntityAndMode();
    // 0x00017780
    void SetTeam(BYTE team);
    // 0x000a21d0
    BYTE GetTeam() { return m_state.team; }
    BYTE GetAimTargetOffset(WORD* id, CVector* offset);

    // 0x00002db0
    DWORD GetSpawnPermission() { return m_state.spawnPermission; }
    // 0x000135c0
    DWORD IsSpectating() { return m_state.spectating; }

    union
    {
        LocalPlayerState m_state;
        BYTE nativeState[0x328];
    };
    BOOL Process();
    void ProcessHead();
    void ProcessWorldBoundaries();
    void ProcessVehicleWorldBoundaries();
    void PrepareForClassSelection();
    void ProcessVehicleDamage(WORD vehicle);
    void ProcessPassengerEntry();
    WORD GetAimedPlayer();
    WORD GetAimedActor();
    void ProcessClassSelection();
    void UpdateWeapons();
    void ProcessSpectating();
    // Native returns true in AL; this pointer is unused.
    bool GetCameraTarget(WORD* targets);
    void UpdateCameraTarget();
    void DrawCameraTargetLabels();
    BYTE GetSpecialAction();
    void SendOnfootData();
    void SendIncarData();
    DWORD NeedsToSendOnfootData(WORD keys, WORD upDown, WORD leftRight);
    DWORD NeedsToSendIncarData(WORD keys, WORD upDown, WORD leftRight);
    void SendAimData();
    void SendTrailerData(WORD vehicle);
    void SendPassengerData();
    void WastedNotification();
    void SendStats();
    void SendUnoccupiedData(WORD vehicle, BYTE seat);
    // Native bool result in AL; deliberately retains player0 selection behavior.
    bool ProcessUnoccupiedSync(WORD id, CVehicle* vehicle);
    // 0x0000e2b0
    void ClearSurfingState()
    {
        m_state.surfingMode = 0;
        SetSurfingEntity(0, 0);
    }
    void PrepareForClassSelection_Outcome(BOOL outcome);
    // Copies the raw50-byte spawn record forward and marks it available.
    void SetSpawnInfo(const void* info);
    CLocalPlayer();
    void ResetData();
    void SetSpecialAction(BYTE action);
    BOOL Spawn();
    // The raw DWORD state is retained; this is not normalized to bool.
    void ToggleSpectating(BOOL enabled);
    void SpectateVehicle(WORD vehicle);
    void SpectatePlayer(WORD player);
    void SetColor(DWORD color);
    DWORD GetColorAsRGBA();
    // Raw DWORD result: returns1 after500ms or when any byte differs.
    DWORD HasDataChanged(const void* previous, const void* current, DWORD length);
    void SendSpawnRequest();
    void RequestClass(int selection);
    void SendInteriorChange(BYTE interior);
    DWORD GetColorAsARGB();
    DWORD GetInCarSendRate();
    DWORD GetOnFootSendRate();
    DWORD GetSendRate();
    // Descriptive native surfing helpers; complete local-player layout is open.
    void ApplySurfingPhysics();
    void SetSurfingEntity(CEntity* entity, DWORD locked);
    // May transform data->offset in place for an unclassified backend target.
    void SendBullet(PedBulletData* data);
    // 0x00002da0
    CPed* GetPed() { return m_state.ped; }
    // Damage amount is a native float; take/give apply scaling before serialization.
    void EnterVehicle(WORD vehicle, BOOL passenger);
    void SendTakeDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart);
    void SendGiveDamage(WORD player, float damage, DWORD weapon, DWORD bodyPart);
    void SendActorDamage(WORD actor, float damage, DWORD weapon, DWORD bodyPart);
    void ExitVehicle(WORD vehicle);
    // Network/pool dependency used only when Move finds a player pool.
    void ProcessSurfing();
    void Chat(char* text);
    void RequestSpawn();
    void NextClass();
    void PrevClass();
};
#pragma pack(pop)
typedef char LocalSpawnInfoExtent[(sizeof(LocalSpawnInfo) == 50) ? 1 : -1];
typedef char LocalSpawnPositionOffset[(offsetof(LocalSpawnInfo, position) == 10) ? 1 : -1];
typedef char LocalSpawnWeaponsOffset[(offsetof(LocalSpawnInfo, weapons) == 26) ? 1 : -1];
typedef char LocalSpawnAmmoOffset[(offsetof(LocalSpawnInfo, ammo) == 38) ? 1 : -1];
typedef char LocalState_ped_Offset[(offsetof(LocalPlayerState, ped) == 0x0) ? 1 : -1];
typedef char LocalState_trailer_Offset[(offsetof(LocalPlayerState, trailer) == 0x4) ? 1 : -1];
typedef char LocalState_onfoot_Offset[(offsetof(LocalPlayerState, onfoot) == 0x3a) ? 1 : -1];
typedef char LocalState_passenger_Offset[(offsetof(LocalPlayerState, passenger) == 0x7e) ? 1 : -1];
typedef char LocalState_incar_Offset[(offsetof(LocalPlayerState, incar) == 0x96) ? 1 : -1];
typedef char LocalState_aim_Offset[(offsetof(LocalPlayerState, aim) == 0xd5) ? 1 : -1];
typedef char LocalState_active_Offset[(offsetof(LocalPlayerState, active) == 0xf4) ? 1 : -1];
typedef char LocalState_wasted_Offset[(offsetof(LocalPlayerState, wasted) == 0xf8) ? 1 : -1];
typedef char LocalState_currentVehicle_Offset[(offsetof(LocalPlayerState, currentVehicle) == 0xfc) ? 1 : -1];
typedef char LocalState_cameraTargets_Offset[(offsetof(LocalPlayerState, cameraTargets) == 0x108) ? 1 : -1];
typedef char LocalState_headDirection_Offset[(offsetof(LocalPlayerState, headDirection) == 0x114) ? 1 : -1];
typedef char LocalState_headUpdateTick_Offset[(offsetof(LocalPlayerState, headUpdateTick) == 0x120) ? 1 : -1];
typedef char LocalState_spectating_Offset[(offsetof(LocalPlayerState, spectating) == 0x12c) ? 1 : -1];
typedef char LocalState_team_Offset[(offsetof(LocalPlayerState, team) == 0x130) ? 1 : -1];
typedef char LocalState_unknown131_Offset[(offsetof(LocalPlayerState, unknown131) == 0x131) ? 1 : -1];
typedef char LocalState_lastSendTick_Offset[(offsetof(LocalPlayerState, lastSendTick) == 0x133) ? 1 : -1];
typedef char LocalState_spawnPermission_Offset[(offsetof(LocalPlayerState, spawnPermission) == 0x143) ? 1 : -1];
typedef char LocalState_classSelectionTick_Offset[(offsetof(LocalPlayerState, classSelectionTick) == 0x147) ? 1 : -1];
typedef char LocalState_initialSelectionTick_Offset[(offsetof(LocalPlayerState, initialSelectionTick) == 0x14b) ? 1 : -1];
typedef char LocalState_spawnInfo_Offset[(offsetof(LocalPlayerState, spawnInfo) == 0x14f) ? 1 : -1];
typedef char LocalState_hasSpawnInfo_Offset[(offsetof(LocalPlayerState, hasSpawnInfo) == 0x181) ? 1 : -1];
typedef char LocalState_weaponsUpdateTick_Offset[(offsetof(LocalPlayerState, weaponsUpdateTick) == 0x185) ? 1 : -1];
typedef char LocalState_aimedPlayer_Offset[(offsetof(LocalPlayerState, aimedPlayer) == 0x189) ? 1 : -1];
typedef char LocalState_lastWeapons_Offset[(offsetof(LocalPlayerState, lastWeapons) == 0x18e) ? 1 : -1];
typedef char LocalState_lastAmmo_Offset[(offsetof(LocalPlayerState, lastAmmo) == 0x19b) ? 1 : -1];
typedef char LocalState_passengerDriveby_Offset[(offsetof(LocalPlayerState, passengerDriveby) == 0x1cf) ? 1 : -1];
typedef char LocalState_interior_Offset[(offsetof(LocalPlayerState, interior) == 0x1d3) ? 1 : -1];
typedef char LocalState_rcMode_Offset[(offsetof(LocalPlayerState, rcMode) == 0x1d4) ? 1 : -1];
typedef char LocalState_unknown1d8_Offset[(offsetof(LocalPlayerState, unknown1d8) == 0x1d8) ? 1 : -1];
typedef char LocalState_surfingId_Offset[(offsetof(LocalPlayerState, surfingId) == 0x2d8) ? 1 : -1];
typedef char LocalState_surfingTick_Offset[(offsetof(LocalPlayerState, surfingTick) == 0x2da) ? 1 : -1];
typedef char LocalState_surfingEntity_Offset[(offsetof(LocalPlayerState, surfingEntity) == 0x2de) ? 1 : -1];
typedef char LocalState_surfingLocked_Offset[(offsetof(LocalPlayerState, surfingLocked) == 0x2e2) ? 1 : -1];
typedef char LocalState_surfingMode_Offset[(offsetof(LocalPlayerState, surfingMode) == 0x2e6) ? 1 : -1];
typedef char LocalState_surfingOffset_Offset[(offsetof(LocalPlayerState, surfingOffset) == 0x2ea) ? 1 : -1];
typedef char LocalState_unknown2f6_Offset[(offsetof(LocalPlayerState, unknown2f6) == 0x2f6) ? 1 : -1];
typedef char LocalState_rawSurfState2fa_Offset[(offsetof(LocalPlayerState, rawSurfState2fa) == 0x2fa) ? 1 : -1];
typedef char LocalState_wantsAnotherClass_Offset[(offsetof(LocalPlayerState, wantsAnotherClass) == 0x2fe) ? 1 : -1];
typedef char LocalState_selectedClass_Offset[(offsetof(LocalPlayerState, selectedClass) == 0x302) ? 1 : -1];
typedef char LocalState_waitingForSpawnReply_Offset[(offsetof(LocalPlayerState, waitingForSpawnReply) == 0x306) ? 1 : -1];
typedef char LocalState_rawFlag30a_Offset[(offsetof(LocalPlayerState, rawFlag30a) == 0x30a) ? 1 : -1];
typedef char LocalState_zoneDisplayTick_Offset[(offsetof(LocalPlayerState, zoneDisplayTick) == 0x30e) ? 1 : -1];
typedef char LocalState_spectateCameraMode_Offset[(offsetof(LocalPlayerState, spectateCameraMode) == 0x312) ? 1 : -1];
typedef char LocalState_spectateType_Offset[(offsetof(LocalPlayerState, spectateType) == 0x313) ? 1 : -1];
typedef char LocalState_spectateId_Offset[(offsetof(LocalPlayerState, spectateId) == 0x314) ? 1 : -1];
typedef char LocalState_spectateProcessed_Offset[(offsetof(LocalPlayerState, spectateProcessed) == 0x318) ? 1 : -1];
typedef char LocalState_damageVehicle_Offset[(offsetof(LocalPlayerState, damageVehicle) == 0x31c) ? 1 : -1];
typedef char LocalState_panelsDamage_Offset[(offsetof(LocalPlayerState, panelsDamage) == 0x31e) ? 1 : -1];
typedef char LocalState_doorsDamage_Offset[(offsetof(LocalPlayerState, doorsDamage) == 0x322) ? 1 : -1];
typedef char LocalState_lightsDamage_Offset[(offsetof(LocalPlayerState, lightsDamage) == 0x326) ? 1 : -1];
typedef char LocalState_tiresDamage_Offset[(offsetof(LocalPlayerState, tiresDamage) == 0x327) ? 1 : -1];
typedef char LocalStateExtent[(sizeof(LocalPlayerState) == 0x328) ? 1 : -1];
typedef char LocalPlayerExtent[(sizeof(CLocalPlayer) == 0x328) ? 1 : -1];
extern const float g_localUnoccupiedRange;
extern const float g_localAimZoomScale;
extern const float g_localAimAspectScale;
extern const int g_localWastedRpc;
extern const int g_localVehicleDamageRpc;
extern const char g_localWorldBoundaryText[];
extern const Scripting::OpcodeInfo g_localPedCameraCommand;
extern const float g_localCameraRayLength;
extern const int g_localCameraTargetRpc;
extern const char g_localCameraTargetObjectText[];
extern const char g_localCameraTargetVehicleText[];
extern const char g_localCameraTargetPlayerText[];
extern const char g_localCameraTargetActorText[];
// 0x0013c0b0
extern DWORD g_localAimSendRate;
extern const char g_localClassSelectionMessage[];
extern const float g_localQuaternionSyncThreshold;
extern const int g_localSpawnRequestRpc;
extern const int g_localSpawnRpc;
// Skip one SetInitialState call when nonzero; broader startup meaning unresolved.
extern DWORD g_localSkipInitialState;
extern const int g_localRequestClassRpc;
extern const int g_localInteriorChangeRpc;
extern const int g_localChatRpc;
extern const int g_localEnterVehicleRpc;
extern const int g_localExitVehicleRpc;
extern const int g_localPlayerDamageRpc;
extern const int g_localActorDamageRpc;
extern const float g_localDamageScale;
extern const Scripting::OpcodeInfo g_localTrainCameraCommand;
extern DWORD g_localTrainCameraTick;

struct CVector;
class CMatrix;
extern CVector g_localSurfPedTurnSpeed;
extern CMatrix g_localSurfPedMatrix;
extern CVector g_localSurfEntitySpeed;
extern CMatrix g_localSurfInverseMatrix;
extern CVector g_localSurfPedSpeed;
extern CMatrix g_localSurfEntityMatrix;
extern CVector g_localSurfEntityTurnSpeed;

// 0x0013c0a8
extern DWORD g_localOnFootSendRate;
// 0x0013c0ac
extern DWORD g_localInCarSendRate;
#endif
