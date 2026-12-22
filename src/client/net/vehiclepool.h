#ifndef SAMP_RECOVERED_VEHICLEPOOL_H
#define SAMP_RECOVERED_VEHICLEPOOL_H
#include "game/vehicle.h"
#pragma pack(push, 1)
// Native40-byte record; raw words retained for existing callers.
struct VehiclePoolQueueEntry
{
    union
    {
        DWORD words[10];
        struct
        {
            WORD id;
            int model;
            CVector position;
            float rotation;
            signed char primaryColor, secondaryColor;
            float health;
            BYTE interior;
            DWORD doors, panels;
            BYTE lights, tires, siren;
        };
    };
};
// Allocation extent established; unreviewed tail fields remain opaque.
class CVehiclePool
{
public:
    // Unchecked WORD index into the native unoccupied-sync owner table.
    // 0x00002df0
    void SetUnoccupiedSyncOwner(WORD vehicle, WORD player) { unoccupiedSyncOwner[vehicle] = player; }
    // First native stack word unused; endpoints are the second and third words.
    WORD FindInLine(DWORD unused, const CVector* origin, const CVector* end);

    // Fourth raw word is copied into both native ray records.
    WORD FindInRay(float maxCameraDistance, const CVector* origin, const CVector* end, float rayValue);
    void Process();
    // Native Create indexes the WORD ID without a bounds guard.
    BOOL Create(const VehiclePoolQueueEntry* entry);
    // Mutates queued train IDs/models in place and clears active even on failure.
    void ProcessWaitingList();
    // Does not consume this; original stack argument is a WORD vehicle ID.
    void SendDestroyNotification(WORD id);
    void UpdateLargestId();
    CVehiclePool();
    ~CVehiclePool();
    BOOL Delete(WORD id);
    // Native unchecked WORD index.
    void ChangeInterior(WORD id, int interior);
    void AssignSpecialParams(WORD id, BYTE objective, BYTE locked);
    int FindNearestToLocalPlayer();
    int FindNearestToPoint(float x, float y, float z);
    void Queue(const VehiclePoolQueueEntry* entry);
    // Native ID overload has no bounds check.
    DWORD GetRef(int id);
    // No this data is consumed by the backend overload.
    DWORD GetRef(void* backend);
    // Native unbounded live-largest-ID scan; returns bool in AL.
    bool TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second);
    int m_nLargestId;
    VehiclePoolQueueEntry queue[100];
    DWORD queueActive[100];
    CVehicle* m_pObjects[2000];
    BOOL m_bNotEmpty[2000];
    void* m_pGameObjects[2000];
    BYTE unknown6ef4[0x1f40];
    WORD unoccupiedSyncOwner[2000];
    DWORD lastTick[2000];
    DWORD stateBD14[2000];
    BOOL m_bDestroyed[2000];
    DWORD m_dwDestroyedTick[2000];
    CVector m_vecSpawnPosition[2000];
    DWORD licensePlatesReady;
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001150
    BOOL DoesExist(WORD id)
    {
        if (id >= 2000)
            return FALSE;
        return m_bNotEmpty[id];
    }
    WORD Find(void* gameObject);
    // samp.dll inlines it, and keeps the body its first unit emits
    // 0x00001120
    CVehicle* Get(WORD id)
    {
        if (DoesExist(id))
            return m_pObjects[id];
        return 0;
    }
    // Native unbounded largest-ID loop; complete pool extent remains open.
    void ShutdownLicensePlates();
    // Native readiness gate and largest-ID loop.
    void ConstructLicensePlates();
};
#pragma pack(pop)
// Native callers expand the lookup in place; there is no standalone copy.
#define VEHICLE_POOL_GET_AT(pool, id)     ((WORD)(id) < 2000 && (pool)->m_bNotEmpty[(WORD)(id)] ? (pool)->m_pObjects[(WORD)(id)] : (CVehicle*)0)
typedef char VehiclePoolObjectOffset[(offsetof(CVehiclePool, m_pObjects) == 0x1134) ? 1 : -1];
typedef char VehiclePoolStateOffset[(offsetof(CVehiclePool, m_bNotEmpty) == 0x3074) ? 1 : -1];
typedef char VehiclePoolGtaOffset[(offsetof(CVehiclePool, m_pGameObjects) == 0x4fb4) ? 1 : -1];
typedef char VehiclePoolQueueFlagsOffset[(offsetof(CVehiclePool, queueActive) == 0xfa4) ? 1 : -1];
typedef char VehiclePoolTickOffset[(offsetof(CVehiclePool, lastTick) == 0x9dd4) ? 1 : -1];
typedef char VehiclePoolStateBD14Offset[(offsetof(CVehiclePool, stateBD14) == 0xbd14) ? 1 : -1];
typedef char VehiclePoolPlateReadyOffset[(offsetof(CVehiclePool, licensePlatesReady) == 0x17894) ? 1 : -1];
typedef char VehiclePoolExtent[(sizeof(CVehiclePool) == 0x17898) ? 1 : -1];
typedef char VehiclePoolQueueExtent[(sizeof(VehiclePoolQueueEntry) == 40) ? 1 : -1];
typedef char VehiclePoolQueueModelOffset[(offsetof(VehiclePoolQueueEntry, model) == 2) ? 1 : -1];
typedef char VehiclePoolQueueHealthOffset[(offsetof(VehiclePoolQueueEntry, health) == 0x18) ? 1 : -1];
typedef char VehiclePoolQueueSirenOffset[(offsetof(VehiclePoolQueueEntry, siren) == 0x27) ? 1 : -1];
extern const char g_vehiclePoolNotDeletedMessage[];
extern const int g_vehiclePoolDestroyRpc;
extern const char g_vehiclePoolQueueFullMessage[];
#endif
