#ifndef SAMP_REMOTE_PLAYER_ADDRESS_INTERFACE_H
#define SAMP_REMOTE_PLAYER_ADDRESS_INTERFACE_H
#include "net/localplayer.h"
#include <stddef.h>
#include <windows.h>
struct CVector;
class CMatrix;
#pragma pack(push, 1)
class CPed;
class CVehicle;
// Packed observed storage, not a separately constructed native object.
// Unused cache regions retain offset names rather than inferred meanings.
struct RemotePlayerState
{
    WORD id, vehicleId;
    CPed* ped;
    CVehicle* vehicle;
    DWORD unknown0c, showNameTag, jetpackState;
    BYTE specialAction, team, playerState, seat;
    DWORD rawFlag1c, passengerDriveby;
    LocalPassengerSyncData passenger;
    LocalOnfootSyncData onfoot;
    LocalIncarSyncData incar;
    BYTE unknownbf[54];
    BYTE unknownf5[31];
    BYTE unknown114[12];
    CVector onfootTargetPosition, onfootTargetSpeed;
    CVector incarTargetPosition, incarTargetSpeed;
    BYTE unknown150[0x40];
    CVector positionInaccuracy;
    GameQuaternion incarTargetRotation;
    float reportedArmour, reportedHealth;
    BYTE unknown1b4[12];
    DWORD appliedAnimation;
    BYTE updateType;
    DWORD lastUpdateTick, lastNetworkTimestamp;
    // Script ApplyAnimation/ClearAnimations RPC flag, stored even without a ped.
    DWORD scriptedAnimation;
    DWORD status;
    CVector headDirection;
    DWORD lastHeadUpdateTick, lastHeadTaskTick;
    DWORD markerEnabled;
    int markerX, markerY, markerZ;
    DWORD marker;
};
class CRemotePlayer
{
public:
    // Any nonzero input byte becomes DWORD1; this is not a raw BOOL copy.
    // 0x00017790
    void ShowNameTag(BYTE show) { m_state.showNameTag = show != 0; }
    // Synchronization caches, not queries to the GTA ped backend.
    // 0x000739c0
    float GetReportedHealth() { return m_state.reportedHealth; }
    // 0x000739d0
    float GetReportedArmour() { return m_state.reportedArmour; }
    // 0x00008180
    void SetTeam(BYTE team) { m_state.team = team; }
    // 0x000a21e0
    BYTE GetTeam() { return m_state.team; }
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001070
    CPed* GetPed()
    {
        return m_state.ped;
    }
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x000010a0
    CVehicle* GetVehicle()
    {
        return m_state.vehicle;
    }

    // 0x00002dc0
    BYTE GetState() { return m_state.playerState; }
    // 0x000135d0
    void SetId(WORD id) { m_state.id = id; }
    // 0x000135e0
    WORD GetId() { return m_state.id; }
    // 0x00014230
    DWORD GetRawFlag1C() { return m_state.rawFlag1c; }
    // 0x000135f0
    void SetRawFlag1C(DWORD value) { m_state.rawFlag1c = value; }
    void ResetStateAndLabels();
    BYTE GetSpecialAction();

    union
    {
        RemotePlayerState m_state;
        // Existing raw view is retained for installed hooks and x87 assembly.
        BYTE nativeState[0x1fd];
    };
    void UpdateUnoccupied(const void* data);
    void UpdateTrailer(const void* data);
    void UpdateBullet(const void* data);
    void SetState(BYTE state);
    void Process();
    void ProcessHead();
    // Raw DWORD state is retained, not normalized to bool.
    void SetMarkerState(BOOL enabled);
    void SetMarkerPosition(short x, short y, short z);
    // Descriptive name: includes encoded object IDs as well as vehicle IDs.
    BOOL HasSurfingTarget();
    BOOL SurfingOnObject();
    void ProcessSpecialAction();
    void UpdateOnfootSpeedAndPosition();
    // Descriptive name for native XY-only path.
    void UpdateOnfootXYSpeedAndPosition();
    void UpdateIncarSpeedAndPosition();
    void UpdateOnfootRotation();
    void UpdateIncarRotation();
    void UpdateTrain(const CMatrix* matrix, const CVector* speed, float trainSpeed);
    // Descriptive names for native target-storage methods; backend is unchecked.
    void SetOnfootTarget(const CVector* position, const CVector* speed);
    void SetIncarTarget(const CMatrix* matrix, const CVector* position, const CVector* speed);
    // Team argument is consumed by ABI but not read by this native body.
    BOOL Spawn(BYTE team, int model, int customModel, const CVector* position, float rotation, DWORD color, BYTE fightingStyle);
    // Descriptive overload names for native receive/cache entries.
    void UpdateOnfoot(const void* data, DWORD timestamp);
    void UpdateIncar(const void* data, DWORD timestamp);
    void UpdatePassenger(const void* data);
    void UpdateAim(const void* data);
    void OnEnterVehicle();
    void OnExitVehicle();
    void Chat(char* text);
    CRemotePlayer();
    ~CRemotePlayer();
    void ResetData();
    // Native distance returns extended ST0; the other ped has no extra null guard.
    float GetDistanceToPlayer(CRemotePlayer* other);
    float GetDistanceToLocalPlayer();
    void SetColor(DWORD color);
    DWORD GetColorAsRGBA();
    void EnterVehicle(WORD id, BOOL passenger);
    void ExitVehicle();
    void ChangeState(BYTE newState, BYTE oldState);
    void Kill();
    DWORD GetColorAsARGB();
    int GetStatus();
    // Requires a ped pointer and nonzero native state byte.
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001080
    BOOL IsActive()
    {
        return m_state.ped && m_state.playerState != 0;
    }
    // Native on-foot attachment/surfing matrix pass.
    void ApplySurfingMatrix();
    void Remove();
};
#pragma pack(pop)
typedef char RemotePedOffset[(offsetof(RemotePlayerState, ped) == 4) ? 1 : -1];
typedef char RemoteVehicleOffset[(offsetof(RemotePlayerState, vehicle) == 8) ? 1 : -1];
typedef char RemoteTagOffset[(offsetof(RemotePlayerState, showNameTag) == 0x10) ? 1 : -1];
typedef char RemoteSpecialActionOffset[(offsetof(RemotePlayerState, specialAction) == 0x18) ? 1 : -1];
typedef char RemoteStateOffset[(offsetof(RemotePlayerState, playerState) == 0x1a) ? 1 : -1];
typedef char RemoteRawFlagOffset[(offsetof(RemotePlayerState, rawFlag1c) == 0x1c) ? 1 : -1];
typedef char RemotePassengerOffset[(offsetof(RemotePlayerState, passenger) == 0x24) ? 1 : -1];
typedef char RemoteOnfootOffset[(offsetof(RemotePlayerState, onfoot) == 0x3c) ? 1 : -1];
typedef char RemoteIncarOffset[(offsetof(RemotePlayerState, incar) == 0x80) ? 1 : -1];
typedef char RemoteUnknownF5Offset[(offsetof(RemotePlayerState, unknownf5) == 0xf5) ? 1 : -1];
typedef char RemoteOnfootTargetOffset[(offsetof(RemotePlayerState, onfootTargetPosition) == 0x120) ? 1 : -1];
typedef char RemoteIncarTargetOffset[(offsetof(RemotePlayerState, incarTargetPosition) == 0x138) ? 1 : -1];
typedef char RemoteInaccuracyOffset[(offsetof(RemotePlayerState, positionInaccuracy) == 0x190) ? 1 : -1];
typedef char RemoteRotationOffset[(offsetof(RemotePlayerState, incarTargetRotation) == 0x19c) ? 1 : -1];
typedef char RemoteArmourOffset[(offsetof(RemotePlayerState, reportedArmour) == 0x1ac) ? 1 : -1];
typedef char RemoteHealthOffset[(offsetof(RemotePlayerState, reportedHealth) == 0x1b0) ? 1 : -1];
typedef char RemoteAnimationOffset[(offsetof(RemotePlayerState, appliedAnimation) == 0x1c0) ? 1 : -1];
typedef char RemoteUpdateTypeOffset[(offsetof(RemotePlayerState, updateType) == 0x1c4) ? 1 : -1];
typedef char RemoteUpdateTickOffset[(offsetof(RemotePlayerState, lastUpdateTick) == 0x1c5) ? 1 : -1];
typedef char RemoteTimestampOffset[(offsetof(RemotePlayerState, lastNetworkTimestamp) == 0x1c9) ? 1 : -1];
typedef char RemoteScriptedAnimationOffset[(offsetof(RemotePlayerState, scriptedAnimation) == 0x1cd) ? 1 : -1];
typedef char RemoteStatusOffset[(offsetof(RemotePlayerState, status) == 0x1d1) ? 1 : -1];
typedef char RemoteHeadDirectionOffset[(offsetof(RemotePlayerState, headDirection) == 0x1d5) ? 1 : -1];
typedef char RemoteHeadTickOffset[(offsetof(RemotePlayerState, lastHeadUpdateTick) == 0x1e1) ? 1 : -1];
typedef char RemoteHeadTaskTickOffset[(offsetof(RemotePlayerState, lastHeadTaskTick) == 0x1e5) ? 1 : -1];
typedef char RemoteMarkerFlagOffset[(offsetof(RemotePlayerState, markerEnabled) == 0x1e9) ? 1 : -1];
typedef char RemoteMarkerPositionOffset[(offsetof(RemotePlayerState, markerX) == 0x1ed) ? 1 : -1];
typedef char RemoteMarkerOffset[(offsetof(RemotePlayerState, marker) == 0x1f9) ? 1 : -1];
typedef char RemoteStateExtent[(sizeof(RemotePlayerState) == 0x1fd) ? 1 : -1];
typedef char RemotePlayerExtent[(sizeof(CRemotePlayer) == 0x1fd) ? 1 : -1];
extern const float g_remoteAbsentDistance;
// 0x001181e8
extern const char g_remoteCarJackedText[];
extern const float g_remoteAimZoomScale;
extern const float g_remoteAimAspectScale;
// Raw native switch, default1. Other native writers remain unreviewed.
extern DWORD g_remoteClampTurnSpeed;
// Raw correction coefficients; native default values, other writers unreviewed.
extern float g_remoteOnfootCorrection;
extern float g_remoteIncarCorrection;
extern const float g_remoteIncarTeleportDistance;
extern const char g_remoteHeadTask[];
extern const char g_remoteVendingAnimation[];
extern const char g_remoteVendingLibrary[];
extern const char g_remoteCarryAnimation[];
extern const char g_remoteCarryLibrary[];
extern const float g_remoteBulletOffsetMinimum;
extern const float g_remoteBulletOffsetMaximum;
extern const float g_remoteVehicleAxisTeleportDistance;
extern const double g_remoteUnoccupiedCorrectionThreshold;
extern const float g_remoteTrailerCorrection;
#endif
