#ifndef SAMP_PICKUPPOOL_H
#define SAMP_PICKUPPOOL_H
#include <windows.h>
#include <stddef.h>
#include <string.h>
#pragma pack(push, 1)
struct Pickup
{
    int model, type;
    float x, y, z;
};
struct WeaponPickupState
{
    BYTE enabled;
    WORD owner;
};
class CPickupPool
{
    enum
    {
        Capacity = 4096
    };
    int count;
    DWORD handles[Capacity];
    int indices[Capacity];
    DWORD cooldown[Capacity];
    WeaponPickupState weapons[Capacity];
    Pickup pickups[Capacity];

public:
    void CreateWeapon(int model, float x, float y, float z, int ammo, WORD owner);
    void SendNotification(int index);
    void Process();
    CPickupPool();
    ~CPickupPool();
    void Create(const Pickup* pickup, int id);
    void Delete(int id);
    void DeleteWeapon(WORD owner);
    int GetIndex(int index);
};
#pragma pack(pop)
typedef char NativePickupExtent[(sizeof(Pickup) == 20) ? 1 : -1];
typedef char NativeWeaponPickupExtent[(sizeof(WeaponPickupState) == 3) ? 1 : -1];
typedef char NativePickupPoolExtent[(sizeof(CPickupPool) == 0x23004) ? 1 : -1];
// 0x00008190 (header inline, emitted with netgame.cpp)
inline CPickupPool::CPickupPool()
{
    typedef char CountOffset[(offsetof(CPickupPool, count) == 0) ? 1 : -1];
    typedef char HandlesOffset[(offsetof(CPickupPool, handles) == 4) ? 1 : -1];
    typedef char IndicesOffset[(offsetof(CPickupPool, indices) == 0x4004) ? 1 : -1];
    typedef char CooldownOffset[(offsetof(CPickupPool, cooldown) == 0x8004) ? 1 : -1];
    typedef char WeaponsOffset[(offsetof(CPickupPool, weapons) == 0xc004) ? 1 : -1];
    typedef char PickupsOffset[(offsetof(CPickupPool, pickups) == 0xf004) ? 1 : -1];
    // Native deliberately leaves the weapon-owner records untouched.
    memset(pickups, 0, sizeof(pickups));
    count = 0;
    for (int i = 0; i < Capacity; ++i)
    {
        handles[i] = 0;
        cooldown[i] = 0;
        indices[i] = -1;
    }
}
extern const int g_pickupCollectedRpc;
extern const int g_weaponPickupCollectedRpc;
#endif
