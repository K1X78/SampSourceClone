#ifndef SAMP_RECOVERED_VEHICLE_H
#define SAMP_RECOVERED_VEHICLE_H
#include "game/entity.h"
#include "game/gta_types.h"
#include "game/scripting.h"
#include <stddef.h>
struct IDirect3DTexture9;
// Native allocation extent B8 and CEntity prefix/three-slot virtual interface.
// Opaque bytes retain unknown meaning; lifecycle follows the recovered DL bodies.
#pragma pack(push, 1)
class CVehicle : public CEntity
{
public:
    // Stores the raw byte; does not reset/create the objective blip.
    // 0x0000e400
    void SetObjective(BYTE objective) { m_byteObjective = objective; }
    void SetBackendFloat94CAnd950(float first, float second);

    // Raw native flag; no unverified higher-level flag name assigned.
    void SetBackendFlag428Bit5(BOOL enabled);
    // Native backend pointer is unchecked; result is returned in ST0.
    float GetBackendFloat94C();
    // Native backend pointer is unchecked; result is returned in ST0.
    float GetBackendFloat950();
    void SetLocked(BOOL locked);
    BOOL IsWrecked();

    CVehicle* m_pTrailer;
    GtaVehicle* m_pGameVehicle;
    DWORD m_dwEngineState, m_dwLightsState;
    DWORD m_dwInvulnerable, m_dwUnknown5c, m_dwLocked;
    BYTE m_byteObjective;
    DWORD m_dwObjectiveMarker, m_dwLastDrivenTime, m_dwHasBeenDriven;
    BOOL m_bInModShop;
    DWORD m_dwEngineOverride75;
    BYTE m_nPrimaryColor;
    BYTE m_nSecondaryColor;
    BOOL m_bColorChanged;
    DWORD m_dwLocalUnoccupiedSync, m_dwRemoteUnoccupiedSync;
    DWORD m_dwKeepLoaded, m_dwSiren;
    IDirect3DTexture9* m_pLicensePlateTexture;
    char m_szLicensePlateText[33];
    DWORD m_dwMarker;
    // Native constructor with ordinary, train and carriage paths.
    CVehicle(int model, float x, float y, float z, float rotation, DWORD keepLoaded, BOOL siren);
    virtual ~CVehicle();
    virtual void Add();
    virtual void Remove();
    void EnableEngine(BOOL enabled);
    void ProcessMarkers();
    CVehicle* GetTrailer();
    CVehicle* GetTractor();
    void RemovePassengers();
    BOOL AddComponent(WORD component);
    void SetInvulnerable(BOOL enabled);
    void SetLandingGearState(int state);
    BOOL GetLandingGearState();
    void SetTires(BYTE tires);
    BYTE GetTires();
    void UpdateDamage(DWORD panels, DWORD doors, BYTE lights);
    BOOL IsTrailer();
    void OpenDoor(DWORD first, DWORD second, DWORD third);
    void SetTrainSpeed(float speed);
    void SetBackendFloat64c(float speed);
    void ChangeInterior(int interior);
    void UpdateColor();
    DWORD IsSunk();
    BOOL HasTurret();
    void SetBackendBytes1f6And514(BYTE value);
    void Lock(BOOL locked);
    BOOL UpdateLastDrivenTime();
    void AttachTrailer();
    void DetachTrailer();
    void EnableLights(BYTE enabled);
    BYTE GetBackendLightsDisabledFlag();
    BOOL RemoveComponent(WORD component);
    void SetPaintjob(BYTE paintjob);
    void SetLicensePlateText(const char* text);
    void SetRotation(float angle);
    float GetBackendFloat648();
    void SetWindowOpenFlag(BYTE window);
    void ClearWindowOpenFlag(BYTE window);
    void ResetPointers();
    BOOL HasDriver();
    BOOL IsOccupied();
    void SetHealth(float health);
    BOOL DriverIsPlayerPed();
    BOOL HasPlayerPed();
    void EnableSiren(int enabled);
    BOOL SirenEnabled();
    void SetBackendWord45c(WORD value);
    void SetHydraThrusters(DWORD value);
    BOOL UnusedQuery();
    DWORD GetHydraThrusters();
    float GetTrainSpeed();
    DWORD GetPanelsDamage();
    DWORD GetDoorsDamage();
    BYTE GetLightsDamage();
    void SetTrailer(CVehicle* trailer);
    BOOL IsTowtruck();
    BOOL DoesExist();
    void SetEngineState(DWORD value);
    DWORD GetEngineState();
    void SetLightsState(DWORD value);
    DWORD GetLightsState();
    void SetColor(int primary, int secondary);
    BOOL IsTrainPart();
    BOOL IsRC();
    // Raw wrapper DWORD at +8B, normalized by the native query.
    BOOL HasSiren();
    // Additional stage 2 wrapper dependencies; no complete allocation claim.
    BYTE GetMaxPassengers();
    float GetHealth();
    int GetSubtype();
    void ConstructLicensePlate();
    void ShutdownLicensePlate();
};
#pragma pack(pop)
typedef char VehicleExtent[(sizeof(CVehicle) == 0xb8) ? 1 : -1];
typedef char VehicleHandleOffset[(offsetof(CVehicle, m_nHandle) == 0x44) ? 1 : -1];
typedef char VehicleTrailerOffset[(offsetof(CVehicle, m_pTrailer) == 0x48) ? 1 : -1];
typedef char VehicleBackendOffset[(offsetof(CVehicle, m_pGameVehicle) == 0x4c) ? 1 : -1];
typedef char VehicleColorOffset[(offsetof(CVehicle, m_bColorChanged) == 0x7b) ? 1 : -1];
typedef char VehicleField50Offset[(offsetof(CVehicle, m_dwEngineState) == 0x50) ? 1 : -1];
typedef char VehicleInvulnerableOffset[(offsetof(CVehicle, m_dwInvulnerable) == 0x58) ? 1 : -1];
typedef char VehicleLockOffset[(offsetof(CVehicle, m_dwLocked) == 0x60) ? 1 : -1];
typedef char VehicleObjectiveOffset[(offsetof(CVehicle, m_byteObjective) == 0x64) ? 1 : -1];
typedef char VehicleObjectiveMarkerOffset[(offsetof(CVehicle, m_dwObjectiveMarker) == 0x65) ? 1 : -1];
typedef char VehicleDrivenTickOffset[(offsetof(CVehicle, m_dwLastDrivenTime) == 0x69) ? 1 : -1];
typedef char VehicleModShopOffset[(offsetof(CVehicle, m_bInModShop) == 0x71) ? 1 : -1];
typedef char VehicleEngineOverrideOffset[(offsetof(CVehicle, m_dwEngineOverride75) == 0x75) ? 1 : -1];
typedef char VehicleLocalUnoccupiedOffset[(offsetof(CVehicle, m_dwLocalUnoccupiedSync) == 0x7f) ? 1 : -1];
typedef char VehicleRemoteUnoccupiedOffset[(offsetof(CVehicle, m_dwRemoteUnoccupiedSync) == 0x83) ? 1 : -1];
typedef char VehicleKeepLoadedOffset[(offsetof(CVehicle, m_dwKeepLoaded) == 0x87) ? 1 : -1];
typedef char VehicleSirenOffset[(offsetof(CVehicle, m_dwSiren) == 0x8b) ? 1 : -1];
typedef char VehiclePlateTextureOffset[(offsetof(CVehicle, m_pLicensePlateTexture) == 0x8f) ? 1 : -1];
typedef char VehiclePlateTextOffset[(offsetof(CVehicle, m_szLicensePlateText) == 0x93) ? 1 : -1];
typedef char VehicleMarkerOffset[(offsetof(CVehicle, m_dwMarker) == 0xb4) ? 1 : -1];
void* __stdcall GamePoolVehicleGetAt(int handle);
// GTA SA vtable classification helper; values are native 0..7 tags.
int GameGetVehicleSubtype(void* vehicle);
extern DWORD g_vehicleDetachingTrailer;
extern const float g_vehicleTrainSpeedMinimum;
extern const float g_vehicleTrainSpeedMaximum;
// 0x000e60a0
// The native 200.0f shared by the enter/exit-vehicle RPCs,
// CVehiclePool::Process, CVehicle::ProcessMarkers and the object camera
// check; stored data, read on every use.
extern const float g_vehicleMarkerDistance;
void __stdcall GameRemoveNonPlayerDriver(void* vehicle);
extern void* g_vehicleTrainCursor;
extern DWORD g_vehicleLastCreatedHandle;
// The component AddComponent asked for last; the script exception message names it.
extern WORD g_vehicleLastComponent;
extern const float g_vehicleCreationLift;
extern const char g_vehicleBadCarriageWarning[29];
extern const char g_vehicleCreationWarning[42];
#endif

extern const Scripting::OpcodeInfo g_vehicleLockedCommand;
extern const Scripting::OpcodeInfo g_vehicleWreckedCommand;
