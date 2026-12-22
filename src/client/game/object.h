#ifndef SAMP_OBJECT_WRAPPER_H
#define SAMP_OBJECT_WRAPPER_H
#include "game/entity.h"
#include "game/quaternion.h"
// Native allocation extent is established; observed pool flags are named below.
// Remaining storage and its untouched bytes stay explicitly unknown.
class CVehicle;
struct IDirect3DTexture9;
#pragma pack(push, 1)
// Observed contiguous native records; unknown bytes retain their original storage.
struct ObjectMaterialTextInfo
{
    BYTE unknown00, index;
    BYTE unknown02[0x88];
    BYTE size;
    char font[65];
    BYTE fontSize, bold;
    DWORD fontColor, backgroundColor;
    BYTE alignment;
};
// Descriptive grouping of the verified render/material table region.
struct ObjectMaterialState
{
    DWORD frameObjectsProcessed, snapshotValid, texturesChanged, colorsChanged;
    void* rwObject;
    void* savedTextures[16];
    void* textures[16];
    DWORD colors[16], savedColors[16], savedGeometryFlags;
    int types[16];
    DWORD textProcessed[16];
    ObjectMaterialTextInfo textInfo[16];
    char* text[16];
    // Device textures of the replaced rasters; the device hook swaps these for renderedText.
    IDirect3DTexture9* rasterTextures[16];
    IDirect3DTexture9* renderedText[16];
};
class CObject : public CEntity
{
    friend class CObjectPool;
    friend class IDirect3DDevice9Hook;
    friend void GameAddEntityToRenderListHook();
    friend void* __cdecl ObjectApplyMaterials(void* atomic, void* object);
    friend void* __cdecl ObjectSaveMaterials(void* atomic, void* object);
    friend void* __cdecl ObjectRestoreMaterials(void* atomic, void* object);
    // Set after successful backend lookup; IsAdded tests this raw byte.
    BYTE backendCreationMarker;
    BYTE renderReady;
    DWORD streamingHideCount;
    int modelIndex;
    BYTE usesModelDrawDistance;
    BYTE cameraCollisionDisabled;
    float streamingDistance, collisionRadius;
    CVector worldCentre;
    float cameraDistance;
    BYTE drawLast;
    BYTE unknown6d[0x40];
    CVector eulerRotation;
    BYTE unknownb9;
    DWORD unknownba;
    WORD attachedVehicle, attachedObject;
    CVector attachmentOffset, attachmentRotation;
    BYTE attachmentRotationSync;
    CMatrix targetMatrix, baseMatrix;
    float moveDistance;
    DWORD moveStartTick, lastMoveTick;
    GameQuaternion targetQuaternion, interpolatedQuaternion, startQuaternion;
    // Native GetEulerInverted ordering: normalized input y, x, z.
    CVector targetEuler, angleDelta;
    BYTE motionFlags;
    float moveSpeed;
    BYTE unknown1b4, rotationEnabled;
    BYTE unknown1b6[0x0d];
    ObjectMaterialState materials;
    // Native raw DWORD gate shared by ordinary and text materials.
    BOOL hasMaterials;
    DWORD materialPassState;
    // Raw lighting request and call-entry marker; original names remain unknown.
    BYTE lightingPassRequested, lightingPassEntered;
    DWORD unknown1195;
    BYTE timeVisibilityEnabled, visibilityStartHour, visibilityEndHour;

public:
    // Direct pointer to the internal Euler vector; no copy or backend query.
    // 0x000715c0
    CVector* GetRotation() { return &eulerRotation; }
    // 0x00017750
    void DisableCameraCollision();
    // Native eleven-word entry; lightingRequest retains its raw byte.
    CObject(int model, float x, float y, float z, CVector rotation, float drawDistance, BYTE lightingRequest, BYTE firstHour, BYTE lastHour);
    virtual ~CObject();
    virtual void Add();
    virtual void Remove();
    void AttachToBackend(void* target, const CVector* offset, const CVector* rotation);
    void ProcessFrameObjectsOnce();
    // Render/Draw names follow the DL API map; original SA-MP spelling unconfirmed.
    void Render();
    void Draw();
    void UpdateAttachedObjectRotation();
    void SetAttachedVehicle(WORD id, const CVector* offset, const CVector* rotation);
    void SetAttachedObject(WORD id, const CVector* offset, const CVector* rotation, BYTE flag);
    BOOL IsMoving();
    BOOL IsAdded();
    // Descriptive recovered lighting operation; original SA-MP spelling unconfirmed.
    void SetupLighting();
    // Descriptive recovered lighting operation; original SA-MP spelling unconfirmed.
    void RemoveLighting();
    bool HasRwFrameFlag8();
    void UpdateCachedCentre();
    bool IsTimeVisible();
    void ClearModelFlag0();
    void ProcessStreaming();
    float GetDistanceToTarget(const CMatrix* matrix);
    void AttachToVehicle(CVehicle* vehicle);
    void AttachToObject(CObject* object);
    // Downstream motion dependency of the recovered pool coordinator.
    void Process(float elapsedSeconds);
    void SetMaterial(int model, int index, const char* dictionary, const char* texture, DWORD color);
    void SetMaterialText(int index, const char* text, BYTE size, const char* font, BYTE fontSize, BYTE bold, DWORD fontColor, DWORD backgroundColor, BYTE alignment);
    void BeforeMaterialRender();
    void AfterMaterialRender();
    void ProcessMaterials();
    bool GetMaterialSize(int code, int* width, int* height);
    void ConstructMaterialText();
    void ShutdownMaterialText();
    void SetRotation(const CVector* rotation);
    void Stop();
    // Native angle helper ignores this but consumes two float words.
    float GetAngleDifference(float from, float to);
    // Rotation matrix builder dependency; not a production stand-in.
    void Rotate(float x, float y, float z);
    // Original consumes seven float words.
    void Move(float x, float y, float z, float speed, float rotationX, float rotationY, float rotationZ);
};
#pragma pack(pop)
typedef char ObjectTextInfoExtent[(sizeof(ObjectMaterialTextInfo) == 0xd7) ? 1 : -1];
typedef char ObjectTextInfoSize[(offsetof(ObjectMaterialTextInfo, size) == 0x8a) ? 1 : -1];
typedef char ObjectTextInfoFont[(offsetof(ObjectMaterialTextInfo, font) == 0x8b) ? 1 : -1];
typedef char ObjectTextInfoColor[(offsetof(ObjectMaterialTextInfo, fontColor) == 0xce) ? 1 : -1];
typedef char ObjectTextInfoAlignment[(offsetof(ObjectMaterialTextInfo, alignment) == 0xd6) ? 1 : -1];
typedef char ObjectMaterialStateExtent[(sizeof(ObjectMaterialState) == 0xfc8) ? 1 : -1];
typedef char ObjectMaterialTextures[(offsetof(ObjectMaterialState, textures) == 0x54) ? 1 : -1];
typedef char ObjectMaterialColors[(offsetof(ObjectMaterialState, colors) == 0x94) ? 1 : -1];
typedef char ObjectMaterialTypes[(offsetof(ObjectMaterialState, types) == 0x118) ? 1 : -1];
typedef char ObjectMaterialRecords[(offsetof(ObjectMaterialState, textInfo) == 0x198) ? 1 : -1];
typedef char ObjectMaterialText[(offsetof(ObjectMaterialState, text) == 0xf08) ? 1 : -1];
typedef char ObjectMaterialRaster[(offsetof(ObjectMaterialState, rasterTextures) == 0xf48) ? 1 : -1];
typedef char ObjectMaterialRendered[(offsetof(ObjectMaterialState, renderedText) == 0xf88) ? 1 : -1];
typedef char NativeObjectAllocationExtent[(sizeof(CObject) == 0x119c) ? 1 : -1];
extern const float g_objectRenderDistanceThreshold;
extern const float g_objectStreamingNearDistance;
extern const float g_objectStreamingVehicleMargin;
// Shared native0.01 constant, also used by remote movement gates.
extern const float g_objectTurnVelocityScale;
extern BYTE g_objectRenderFlag;
extern CMatrix g_objectAttachmentMatrix;
extern CVector g_objectAttachmentZeroSpeed;
extern void* g_objectSharedMaterialTexture;
void* __stdcall GamePoolObjectGetAt(int handle);
void* __cdecl ObjectFrameIdentity(void* object, void* data);
// Raw render traversal callbacks return the input atomic pointer.
void* __cdecl ObjectApplyMaterials(void* atomic, void* object);
void* __cdecl ObjectSaveMaterials(void* atomic, void* object);
void* __cdecl ObjectRestoreMaterials(void* atomic, void* object);
#endif
