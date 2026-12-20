#ifndef SAMP_RECOVERED_ENTITY_H
#define SAMP_RECOVERED_ENTITY_H
#include <stddef.h>
#include <string.h>
#include <windows.h>
// Five raw DWORDs consumed by the native collision adapter; semantic fields unresolved.
struct GameEntityCollisionShape
{
    DWORD words[5];
};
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
// Observed GTA backend prefix only; unknown ranges are not reconstructed fields.
#pragma pack(push, 1)
struct EntityBackendPrefix
{
    // Raw address and RW word view follow the supplied 0.2x backend representation.
    DWORD vtable;
    BYTE unknown04[16];
    CMatrix* matrix;
    DWORD* rwObject;
    DWORD flags;
    BYTE unknown20[2];
    short model;
    BYTE unknown24[28];
    DWORD rawFlags40;
    CVector speed;
    CVector turnSpeed;
};
#pragma pack(pop)
typedef char EntityBackendMatrixOffset[(offsetof(EntityBackendPrefix, matrix) == 0x14) ? 1 : -1];
typedef char EntityBackendSpeedOffset[(offsetof(EntityBackendPrefix, speed) == 0x44) ? 1 : -1];
typedef char EntityBackendTurnSpeedOffset[(offsetof(EntityBackendPrefix, turnSpeed) == 0x50) ? 1 : -1];
typedef char EntityBackendPrefixExtent[(sizeof(EntityBackendPrefix) == 0x5c) ? 1 : -1];
void GameChangeBackendEntityModel(void* entity, DWORD model);
// Raw helper; no full object type or vtable meaning established.
DWORD __stdcall GameReadBackendDword(const void* backend);
#pragma pack(push, 1)
// samp.dll vtable RVA: 0x0011e30c
class CEntity
{
public:
    // Five history vectors occupy existing bytes04..3F; in-place shift order retained.
    void SetAveragedSpeed(CVector speed);
    // Native x87 sine/cosine; writes nine coefficients, preserving matrix padding/position.
    void SetEulerRotation(float x, float y, float z);

    // Descriptive raw flag names; invalid GTA backend vtable is excluded.
    // Clearing bit40000 invokes virtual Add afterwards.
    void SetBackendFlag40000(BOOL enabled);
    void SetBackendFlags80400();
    // Nonzero argument clears bit2000; zero sets it.
    void SetBackendFlag2000(BOOL clear);
    DWORD GetRwObjectWord38();
    void GetRwMatrixAngles(float* x, float* y, float* z);
    int GetModelAtomicCount();

    union
    {
        CVector m_aSpeedHistory[5];
        // Raw view retained for historical native fixtures.
        BYTE unknown04[60];
    };
    union
    {
        void* m_pGameEntity;
        EntityBackendPrefix* m_pEntity;
    };
    DWORD m_nHandle;
    // 0x0009bce0
    CEntity()
    {
        memset(m_aSpeedHistory, 0, sizeof(m_aSpeedHistory));
    }
    // Native only resets the vptr; backend/history storage is untouched.
    // 0x0009bd00
    virtual ~CEntity() {}
    virtual void Add();
    virtual void Remove();
    // Broader flag meaning is not established; clears backend DWORD +40 mask 0x00000008.
    void ClearBackendFlag8();
    void GetMatrix(CMatrix* matrix);
    void ApplyMatrix(CMatrix matrix);
    float GetDistanceToPoint(float x, float y, float z);
    void SetMatrix(CMatrix matrix);
    void GetSpeed(CVector* speed);
    void SetSpeed(CVector speed);
    void GetTurnSpeed(CVector* speed);
    void SetTurnSpeed(CVector speed);
    void ApplyTurnSpeed();
    float GetDistanceFromCentreOfMassToBaseOfModel();
    void GetBoundCentre(CVector* centre);
    int GetModelIndex();
    // Uses camera position for the two observed local-player mode flags.
    float GetDistanceToLocalPlayer();
    float GetDistanceToCamera();
    float GetDistanceToLocalPlayerNoHeight();
    void SetBackendHighFlag();
    void ProcessControl();
    // Additional native wrappers; original names/semantic argument types are unresolved.
    void Native009ed60(DWORD argument);
    void Native009f5d0(DWORD argument);
    void Native009f810(DWORD a1, DWORD a2, DWORD a3, DWORD a4, DWORD a5, DWORD a6);
    void Native009f840(DWORD argument);
    void Native009f960();
    void ApplyLinearSpeed();
    bool TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, BYTE mode);
    // Returns TRUE only when this call requested/loaded the model, not merely
    // when the entity's model was successfully changed.
    BOOL SetModelIndex(int model);
    BOOL DoesExist();
    BOOL EnforceWorldBoundries(float positiveX, float negativeX, float positiveY, float negativeY);
    BOOL HasExceededWorldBoundries(float positiveX, float negativeX, float positiveY, float negativeY);
    // Native returns the complete masked EAX word (0 or 1).
    DWORD GetCollisionFlag();
    void SetCollisionFlag(BOOL enabled);
    void SetCollisionProcessed(BOOL processed);
    void GetEulerInverted(float* x, float* y, float* z);
    DWORD* GetRwObject();
    void DeleteRwObject();
    bool IsIgnored();
    BOOL IsStationary();
    void UpdateRwFrame();
    void Teleport(float x, float y, float z);
    // Source adapter only; no established separate native entry.
};
#pragma pack(pop)
typedef char EntityExtent[(sizeof(CEntity) == 72) ? 1 : -1];
typedef char EntitySpeedHistoryOffset[(offsetof(CEntity, m_aSpeedHistory) == 4) ? 1 : -1];
typedef char EntityBackendOffset[(offsetof(CEntity, m_pGameEntity) == 0x40) ? 1 : -1];
void __stdcall GameWorldAdd(void* entity);
void __stdcall GameWorldRemove(void* entity);
extern const float g_entityRadiansToDegrees;
extern const float g_entityEulerSign;
extern const float g_entityBoundaryLift;
extern const float g_entityUnavailableDistance;
#endif

#ifndef SAMP_ENTITY_COLLISION_H
#define SAMP_ENTITY_COLLISION_H
#include "game/util.h"
typedef bool(__cdecl* GameEntityCollisionBackend)(const GameEntityCollisionShape*, const GameEntityCollisionShape*, void*);
// Opaque native scratch span ends at saved-context RVA 002ABE5C.
// No typed collision-object layout or broader initialization completeness is claimed.
extern GameEntityCollisionShape g_entityCollisionShapeA;
extern GameEntityCollisionShape g_entityCollisionShapeB;
extern void* g_entityCollisionEntity;
extern GameEntityCollisionBackend g_entityCollisionBackend;
extern void** g_entityCollisionContextSlot;
extern void* g_entityCollisionSavedContext;
extern BYTE g_entityCollisionResult;
float __cdecl GameGetModelCollisionRadius(int model);
bool __stdcall GameEntityCollisionQueryDirect(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity);
bool __stdcall GameEntityCollisionQueryScoped(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity);
// Only the four-float sphere prefix is read by this GTA query.
struct GameCollisionSphere
{
    CVector centre;
    float radius;
};
BOOL GameTestCollisionSpheres(const GameCollisionSphere* first, const GameCollisionSphere* second);
// Semantics unresolved; this is the observed pointer/zero backend adapter.
BYTE GameQueryBackend410ce0(const void* data);
// Raw native flag words are forwarded without bool normalization; result is AL.
BYTE GameProcessLineOfSightRaw(const CVector* origin, const CVector* target, void* colPoint, void** entity, DWORD buildings, DWORD vehicles, DWORD peds, DWORD objects,
                               DWORD dummies, DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough);
#endif

#ifndef SAMP_ENTITY_DETACH_H
#define SAMP_ENTITY_DETACH_H
// Shared original constants; definitions already maintained by chatbubble/object.
extern const float g_chatBubbleHeightLift;
extern const float g_objectDegreesToRadians;
extern const char g_entityDetachExceptionLabel[5];
// Original owner/name unknown; ECX unused, two cdecl stack arguments.
void __cdecl GameDetachBackendRwObject(void* entity, void* object);
#endif
