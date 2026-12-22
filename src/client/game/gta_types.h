#ifndef SAMP_GAME_GTA_TYPES_H
#define SAMP_GAME_GTA_TYPES_H
#include <stddef.h>
#include <windows.h>
struct CVector
{
    float x, y, z;
};
class CMatrix
{
public:
    CVector right;
    DWORD flags;
    CVector up;
    DWORD pad1;
    CVector at;
    DWORD pad2;
    CVector position;
    DWORD pad3;
};
// GTA SA 1.0 objects as the game lays them out in memory. Only the fields the
// client uses are named; unknownXXX covers the bytes at offset 0xXXX.
#pragma pack(push, 1)
struct GtaPed;
struct GtaVehicle;

// Base-class vtable the destructor leaves behind: the ped or vehicle was deleted.
const DWORD GTA_VTABLE_DELETED = 0x863c40;
const DWORD GTA_VTABLE_PED_MODEL_INFO = 0x85bdc0;
const DWORD GTA_VTABLE_TASK_JETPACK = 0x8705c4;
const DWORD GTA_VTABLE_TASK_HANDS_UP = 0x85a29c;

struct GtaEntity
{
    DWORD vtable;
    CVector position;  // used while matrix is null
    float heading;
    CMatrix* matrix;
    DWORD* rwObject;
    DWORD entityFlags;
    WORD randomSeed;
    short model;
    void* references;
    void* lastRenderedObject;
    WORD scanCode;
    BYTE iplIndex;
    BYTE areaCode;
    GtaEntity* lod;
    BYTE unknown034[2];
    BYTE status;
    BYTE unknown037;
};

enum GtaEntityFlag
{
    GTA_ENTITY_USES_COLLISION = 1,
    GTA_ENTITY_COLLISION_PROCESSED = 2,
    GTA_ENTITY_LIGHT_OBJECT = 0x10000000
};

struct GtaPhysical : GtaEntity
{
    BYTE unknown038[8];
    DWORD physicalFlags;
    CVector moveSpeed;
    CVector turnSpeed;
    BYTE unknown05c[0x58];
    void* movingListNode;  // set while the entity is in the world
    BYTE unknown0b8[0x80];
};

enum GtaPedFlag
{
    GTA_PED_IN_VEHICLE = 0x100,
    GTA_PED_DUCKING = 0x4000000
};

enum GtaPedState
{
    GTA_PED_STATE_DRIVING = 50
};

struct GtaWeaponSlot
{
    DWORD type;
    DWORD state;
    DWORD ammoInClip;
    DWORD totalAmmo;
    BYTE unknown10[12];
};

struct GtaTask
{
    DWORD vtable;
};

enum GtaPrimaryTask
{
    GTA_TASK_PHYSICAL_RESPONSE,
    GTA_TASK_EVENT_RESPONSE_TEMP,
    GTA_TASK_EVENT_RESPONSE_NONTEMP,
    GTA_TASK_PRIMARY,
    GTA_TASK_DEFAULT
};

enum GtaSecondaryTask
{
    GTA_TASK_ATTACK,
    GTA_TASK_DUCK,
    GTA_TASK_SAY,
    GTA_TASK_FACIAL,
    GTA_TASK_PARTIAL_ANIM,
    GTA_TASK_IK
};

// CTaskSimpleRunNamedAnim.
struct GtaNamedAnimationTask : GtaTask
{
    BYTE unknown04[12];
    char animation[24];
    char library[16];
    float blendSpeed;
    BYTE unknown3c[4];
    int time;
    BYTE unknown44[24];
    DWORD flags;
};

// CPedIntelligence: the owner, then its CTaskManager.
struct GtaPedIntelligence
{
    GtaPed* ped;
    GtaTask* primaryTasks[5];
    GtaTask* secondaryTasks[6];
};

struct GtaBoneFrame
{
    BYTE unknown00[0x14];
    int boneId;
};

struct GtaPed : GtaPhysical
{
    BYTE unknown138[0x334];
    DWORD pedFlags;
    BYTE unknown470[12];
    GtaPedIntelligence* intelligence;
    BYTE* playerData;
    BYTE unknown484[12];
    GtaBoneFrame* bones[19];
    BYTE unknown4dc[0x24];
    DWORD gogglesState;
    BYTE unknown504[0x2c];
    DWORD state;
    BYTE unknown534[12];
    float health;
    float maxHealth;
    float armour;
    BYTE unknown54c[12];
    float currentRotation;
    float targetRotation;
    BYTE unknown560[8];
    GtaPhysical* contactEntity;
    BYTE unknown56c[0x18];
    GtaPhysical* standingOnEntity;
    BYTE unknown588[4];
    GtaVehicle* vehicle;
    BYTE unknown590[8];
    DWORD pedType;
    BYTE unknown59c[4];
    GtaWeaponSlot weapons[13];
    BYTE unknown70c[12];
    BYTE currentWeaponSlot;
    BYTE unknown719[0x14];
    BYTE fightingStyle;
    BYTE unknown72e[2];
    void* fire;
    BYTE unknown734[0x2c];
    DWORD lastDamageWeapon;
    GtaEntity* lastDamageEntity;
    BYTE unknown768[0x34];
    void* aimedPed;
};

struct GtaVehicle : GtaPhysical
{
    BYTE unknown138[0x2f0];
    BYTE vehicleFlags[8];
    BYTE unknown430[4];
    BYTE primaryColor, secondaryColor;
    BYTE unknown436[0x26];
    WORD extendedRemovalRange;
    BYTE unknown45e[2];
    GtaPed* driver;
    GtaPed* passengers[8];
    BYTE passengerCount;
    BYTE unknown485[3];
    BYTE maxPassengers;
    BYTE unknown489[7];
    void* fire;
    BYTE unknown494[0x14];
    BYTE lightFlags;
    BYTE unknown4a9[7];
    DWORD bombOwner;
    BYTE unknown4b4[12];
    float health;
    GtaVehicle* tractor;
    GtaVehicle* trailer;
    BYTE unknown4cc[0x2c];
    DWORD doorLock;
    BYTE unknown4fc[0x18];
    BYTE hornState;
    BYTE unknown515[0x8b];
};

// The damage manager starts at 0x5a0.
struct GtaAutomobile : GtaVehicle
{
    BYTE unknown5a0[5];
    BYTE tireStatus[4];
    DWORD doorStatus;
    BYTE unknown5ad[3];
    DWORD lightStatus;
    DWORD panelStatus;
    BYTE unknown5b8[0x2b4];
    DWORD thrusterAngle;
    BYTE unknown870[0xdc];
    float turretVertical;
    float turretHorizontal;
};

struct GtaBike : GtaVehicle
{
    BYTE unknown5a0[0xa8];
    float leanAngle;
    float desiredLeanAngle;
    BYTE unknown650[12];
    BYTE tireStatus[2];
};

struct GtaTrain : GtaVehicle
{
    BYTE unknown5a0[4];
    float speed;
    BYTE unknown5a8[0x2c];
    GtaTrain* nextCarriage;
};

struct GtaCollisionModel
{
    CVector boxMin, boxMax;
    CVector sphereCentre;
    float sphereRadius;
    BYTE unknown28[4];
    void* data; // the mesh; 0 when the model has only the sphere and the box
};

// A pickup or marker the game is about to create.
struct GtaMarker
{
    float x, y, z;
    BYTE unknown0c[0x10];
    DWORD model;
};

// One result of the game's line-of-sight query.
struct GtaCollisionPoint
{
    CVector position;
    BYTE unknown0c[40];
};

struct GtaModelInfo
{
    DWORD vtable;
    DWORD nameHash;
    short refCount;
    short txdIndex;
    BYTE alpha;
    BYTE effectCount;
    short firstEffect;
    short objectInfoIndex;
    WORD flags;
    GtaCollisionModel* collision;
    float drawDistance;
    void* renderObject;
};
#pragma pack(pop)

#define GTA_CHECK_OFFSET(type, field, offset) typedef char type##_##field[(offsetof(type, field) == offset) ? 1 : -1]
GTA_CHECK_OFFSET(GtaNamedAnimationTask, flags, 0x5c);
GTA_CHECK_OFFSET(GtaEntity, model, 0x22);
GTA_CHECK_OFFSET(GtaEntity, areaCode, 0x2f);
GTA_CHECK_OFFSET(GtaPhysical, moveSpeed, 0x44);
GTA_CHECK_OFFSET(GtaPhysical, movingListNode, 0xb4);
GTA_CHECK_OFFSET(GtaModelInfo, collision, 0x14);
GTA_CHECK_OFFSET(GtaCollisionModel, sphereRadius, 0x24);
GTA_CHECK_OFFSET(GtaPed, pedFlags, 0x46c);
GTA_CHECK_OFFSET(GtaPed, intelligence, 0x47c);
GTA_CHECK_OFFSET(GtaPed, bones, 0x490);
GTA_CHECK_OFFSET(GtaPed, gogglesState, 0x500);
GTA_CHECK_OFFSET(GtaPed, state, 0x530);
GTA_CHECK_OFFSET(GtaPed, health, 0x540);
GTA_CHECK_OFFSET(GtaPed, currentRotation, 0x558);
GTA_CHECK_OFFSET(GtaPed, contactEntity, 0x568);
GTA_CHECK_OFFSET(GtaPed, standingOnEntity, 0x584);
GTA_CHECK_OFFSET(GtaPed, vehicle, 0x58c);
GTA_CHECK_OFFSET(GtaPed, pedType, 0x598);
GTA_CHECK_OFFSET(GtaPed, weapons, 0x5a0);
GTA_CHECK_OFFSET(GtaPed, currentWeaponSlot, 0x718);
GTA_CHECK_OFFSET(GtaPed, fightingStyle, 0x72d);
GTA_CHECK_OFFSET(GtaPed, fire, 0x730);
GTA_CHECK_OFFSET(GtaPed, lastDamageEntity, 0x764);
GTA_CHECK_OFFSET(GtaPed, aimedPed, 0x79c);
GTA_CHECK_OFFSET(GtaVehicle, vehicleFlags, 0x428);
GTA_CHECK_OFFSET(GtaVehicle, extendedRemovalRange, 0x45c);
GTA_CHECK_OFFSET(GtaVehicle, driver, 0x460);
GTA_CHECK_OFFSET(GtaVehicle, maxPassengers, 0x488);
GTA_CHECK_OFFSET(GtaVehicle, fire, 0x490);
GTA_CHECK_OFFSET(GtaVehicle, bombOwner, 0x4b0);
GTA_CHECK_OFFSET(GtaVehicle, health, 0x4c0);
GTA_CHECK_OFFSET(GtaVehicle, trailer, 0x4c8);
GTA_CHECK_OFFSET(GtaVehicle, doorLock, 0x4f8);
GTA_CHECK_OFFSET(GtaVehicle, hornState, 0x514);
GTA_CHECK_OFFSET(GtaVehicle, primaryColor, 0x434);
GTA_CHECK_OFFSET(GtaVehicle, lightFlags, 0x4a8);
GTA_CHECK_OFFSET(GtaAutomobile, tireStatus, 0x5a5);
GTA_CHECK_OFFSET(GtaAutomobile, panelStatus, 0x5b4);
GTA_CHECK_OFFSET(GtaAutomobile, thrusterAngle, 0x86c);
GTA_CHECK_OFFSET(GtaAutomobile, turretVertical, 0x94c);
GTA_CHECK_OFFSET(GtaBike, leanAngle, 0x648);
GTA_CHECK_OFFSET(GtaBike, tireStatus, 0x65c);
GTA_CHECK_OFFSET(GtaTrain, speed, 0x5a4);
GTA_CHECK_OFFSET(GtaTrain, nextCarriage, 0x5d4);
#endif
