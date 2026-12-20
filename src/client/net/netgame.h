#ifndef SAMP_NETGAME_H
#define SAMP_NETGAME_H
#include "game/scripting.h"
#include <stddef.h>
#include <windows.h>
// Observed coordinator fields; the unused prefix remains opaque.
class CVehiclePool;
class CPlayerPool;
class CMenuPool;
class CObjectPool;
class CActorPool;
class CPickupPool;
class CGangZonePool;
class CLabelPool;
class CTextDrawPool;
class RakClientInterface;
struct Packet;
struct CVector;
#pragma pack(push, 1)
// Native settings allocation is 0x3a bytes. Names describe established users;
// fields without established semantics retain their native offsets explicitly.
struct CNetGameSettings
{
    BYTE useCJWalk;
    DWORD unknown01;
    float worldBounds[4];
    BYTE unknown15;
    float gravity;
    BYTE disableEnterExits;
    DWORD vehicleDamageFilter;
    BYTE holdWorldTime;
    BYTE instantKill;
    BYTE zoneNames;
    BYTE unknown22;
    DWORD spawnsAvailable;
    float nameTagDrawDistance;
    BYTE manualVehicleControl;
    BYTE worldHour, worldMinute, weather;
    BYTE nameTagLineOfSight;
    DWORD playerMarkersMode;
    DWORD unknown34;
    BYTE showNameTags;
    BYTE unknown39;
};
typedef char NetGameSettingsExtent[(sizeof(CNetGameSettings) == 0x3a) ? 1 : -1];
typedef char NetGameSettingsBoundsOffset[(offsetof(CNetGameSettings, worldBounds) == 5) ? 1 : -1];
typedef char NetGameSettingsGravityOffset[(offsetof(CNetGameSettings, gravity) == 0x16) ? 1 : -1];
typedef char NetGameSettingsDamageOffset[(offsetof(CNetGameSettings, vehicleDamageFilter) == 0x1b) ? 1 : -1];
typedef char NetGameSettingsClockOffset[(offsetof(CNetGameSettings, holdWorldTime) == 0x1f) ? 1 : -1];
typedef char NetGameSettingsSpawnsOffset[(offsetof(CNetGameSettings, spawnsAvailable) == 0x23) ? 1 : -1];
typedef char NetGameSettingsTagDistanceOffset[(offsetof(CNetGameSettings, nameTagDrawDistance) == 0x27) ? 1 : -1];
typedef char NetGameSettingsHourOffset[(offsetof(CNetGameSettings, worldHour) == 0x2c) ? 1 : -1];
typedef char NetGameSettingsMarkersOffset[(offsetof(CNetGameSettings, playerMarkersMode) == 0x30) ? 1 : -1];
typedef char NetGameSettingsTagsOffset[(offsetof(CNetGameSettings, showNameTags) == 0x38) ? 1 : -1];
typedef char NetGameSettingsTailOffset[(offsetof(CNetGameSettings, unknown39) == 0x39) ? 1 : -1];
struct CNetGamePools
{
    CMenuPool* menus;
    CActorPool* actors;
    CPlayerPool* players;
    CVehiclePool* vehicles;
    CPickupPool* pickups;
    CObjectPool* objects;
    CGangZonePool* gangZones;
    CLabelPool* labels;
    CTextDrawPool* textDraws;
};
class CNetGame
{
public:
    // Observed state values; the raw DWORD also retains unrecognized values.
    enum
    {
        StateWaitingToConnect = 1,
        StateConnecting = 2,
        StateConnected = 5,
        StateAwaitingInit = 6,
        StateRestarting = 11
    };
    // Raw selected client pointer; no initialization or connection-state gate.
    // 0x00001a90
    RakClientInterface* GetRakClient() { return rakClient; }
    // 0x00017800
    CTextDrawPool* GetTextDrawPool() { return pools->textDraws; }
    // 0x00017810
    CGangZonePool* GetGangZonePool();
    // Raw first settings byte, zero-extended; no settings pointer guard.
    // 0x000a21f0
    DWORD GetSettingsByte0() { return settings->useCJWalk; }

    // 0x0000e3e0
    CLabelPool* GetLabelPool() { return pools->labels; }
    // 0x0000e3f0
    void SetLanMode(DWORD value) { lanMode = value; }

    // 0x00002e50
    CActorPool* GetActorPool() { return pools->actors; }
    // 0x00002e60
    DWORD GetState() { return gameState; }
    // Returns the raw DWORD at239, without bool normalization.
    // 0x00002e70
    BOOL LanMode() { return (BOOL)lanMode; }
    void UpdateNetwork();
    void Packet_AuthKey(Packet* packet);
    void Packet_ConnectionSucceeded(Packet* packet);
    void Packet_ConnectionLost(Packet* packet);
    void Packet_OnfootSync(Packet* packet);
    void Packet_IncarSync(Packet* packet);
    void Packet_UnoccupiedSync(Packet* packet);
    void Packet_TrailerSync(Packet* packet);
    void Packet_BulletSync(Packet* packet);
    void Packet_AimSync(Packet* packet);
    void Packet_PassengerSync(Packet* packet);
    void Packet_MarkersSync(Packet* packet);
    void ShutdownForRestart();
    // Descriptive native pool/frame pass with three separate SEH regions.
    void ProcessPools();
    void ProcessCustomModelWait();
    void InitialNotification();
    void InitializeGameLogic();
    void Packet_RSAPublicKeyMismatch(Packet* packet);
    void Packet_ConnectionBanned(Packet* packet);
    void Packet_NoFreeIncomingConnections(Packet* packet);
    void Packet_DisconnectionNotification(Packet* packet);
    void Packet_InvalidPassword(Packet* packet);
    void Packet_ConnectionAttemptFailed(Packet* packet);
    void ResetMapIcons();
    void CreateMapIcon(BYTE index, float x, float y, float z, BYTE icon, DWORD color, int type);
    // Native excludes the player pool from this reset sequence.
    void ResetPools();
    void Connect();
    void SpawnScreen();
    void Packet_ConnectionRequestAccepted(Packet* packet);
    void InitializePools();
    void ResetPlayerPool();
    void ResetVehiclePool();
    void ResetTextDrawPool();
    void ResetObjectPool();
    void ResetGangZonePool();
    void ResetPickupPool();
    void ResetMenuPool();
    void ResetLabelPool();
    void ResetActorPool();
    void RemoveMapIcon(BYTE index);
    // 0x000081f0
    void SetGameState(DWORD state) { gameState = state; }
    // 0x000081d0
    CPickupPool* GetPickupPool() { return pools->pickups; }
    // Native tail adapter exposes the complete EDX:EAX counter result.
    __int64 GetCounter();
    void UpdatePlayersInfo();
    // 0x000081e0
    CMenuPool* GetMenuPool() { return pools->menus; }
    // 0x00002e40
    CObjectPool* GetObjectPool() { return pools->objects; }
    // Native coordinator allocation extent. Both strings have an extra byte;
    // construction clears only 256 bytes, while InitGame clears 257 hostname bytes.
    union
    {
        BYTE nativeState[0x3e2];
        struct
        {
            BYTE unknown00[0x2c];
            RakClientInterface* rakClient;
            char hostOrIp[257];
            char hostName[257];
            BYTE disableVehicleCollisions;
            BYTE updateCameraTarget;
            BYTE showNameTagStatus;
            int serverPort;
            DWORD lanMode;
            DWORD mapIcons[100];
            DWORD gameState;
            DWORD lastConnectAttempt;
            CNetGameSettings* settings;
            BYTE modelWaitActive;
            DWORD modelWaitTick;
            CNetGamePools* pools;
        };
    };
    CNetGame(const char* host, int port, const char* nickname, const char* password);
    // Address-only command dependency.
    void ToggleNameTagStatus();
    void Process();
    // The full networking lifecycle remains open.
    ~CNetGame();
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001180
    CVehiclePool* GetVehiclePool()
    {
        return pools->vehicles;
    }
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001170
    CPlayerPool* GetPlayerPool()
    {
        return pools->players;
    }
};
#pragma pack(pop)
typedef char NetGamePoolSetExtent[(sizeof(CNetGamePools) == 0x24) ? 1 : -1];
typedef char NetGamePoolsOffset[(offsetof(CNetGame, pools) == 0x3de) ? 1 : -1];
typedef char NetGameClientOffset[(offsetof(CNetGame, rakClient) == 0x2c) ? 1 : -1];
typedef char NetGameHostOffset[(offsetof(CNetGame, hostOrIp) == 0x30) ? 1 : -1];
typedef char NetGameHostNameOffset[(offsetof(CNetGame, hostName) == 0x131) ? 1 : -1];
typedef char NetGameCollisionOffset[(offsetof(CNetGame, disableVehicleCollisions) == 0x232) ? 1 : -1];
typedef char NetGameCameraTargetOffset[(offsetof(CNetGame, updateCameraTarget) == 0x233) ? 1 : -1];
typedef char NetGameTagStatusOffset[(offsetof(CNetGame, showNameTagStatus) == 0x234) ? 1 : -1];
typedef char NetGamePortOffset[(offsetof(CNetGame, serverPort) == 0x235) ? 1 : -1];
typedef char NetGameLanOffset[(offsetof(CNetGame, lanMode) == 0x239) ? 1 : -1];
typedef char NetGameMapIconsOffset[(offsetof(CNetGame, mapIcons) == 0x23d) ? 1 : -1];
typedef char NetGameStateOffset[(offsetof(CNetGame, gameState) == 0x3cd) ? 1 : -1];
typedef char NetGameConnectTickOffset[(offsetof(CNetGame, lastConnectAttempt) == 0x3d1) ? 1 : -1];
typedef char NetGameSettingsOffset[(offsetof(CNetGame, settings) == 0x3d5) ? 1 : -1];
typedef char NetGameModelWaitOffset[(offsetof(CNetGame, modelWaitActive) == 0x3d9) ? 1 : -1];
typedef char NetGameModelTickOffset[(offsetof(CNetGame, modelWaitTick) == 0x3da) ? 1 : -1];
typedef char NetGameExtent[(sizeof(CNetGame) == 0x3e2) ? 1 : -1];
extern DWORD g_netPlayersInfoTick;
extern const Scripting::OpcodeInfo g_netRemoveMapIconCommand;
extern DWORD g_netVehicleProcessCounter;
extern DWORD g_netPickupProcessCounter;
extern const char g_netEmptyShoppingSubsection[];
int __cdecl NetHexDigit(int value);
void __cdecl NetDigestToHex(char* output, const BYTE* digest);
void __cdecl NetGenerateAuthKey(char* output, const char* challenge);
void __cdecl NetGenerateGpci(char* output, const char* seed, DWORD factor);
#endif
