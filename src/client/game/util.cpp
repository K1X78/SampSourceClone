#include "game/modelfile.h"
#include "main.h"
#include "chatwindow.h"
#include "NetworkTypes.h"
#include "game/quaternion.h"
#include "game/gta_types.h"
#include "game/rw_types.h"
#include "game/hooks.h"
GameRwPointTransformBackend g_rwPointTransformBackend = (GameRwPointTransformBackend)0x007EDD90;
// 0x00117400
CVector g_rwRotationAxes[3] = {
    { 1.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f }
};
GameRwAxisRotateBackend g_rwAxisRotateBackend = (GameRwAxisRotateBackend)0x007F1FD0;
void** g_rwSceneCameraSlot = (void**)0x00C1703C;
GameEntityCollisionBackend g_entityCollisionBackend = (GameEntityCollisionBackend)0x00419F00;
void** g_entityCollisionContextSlot = (void**)0x009655CC;
typedef char VectorD3dxExtent[(sizeof(CVector) == sizeof(D3DXVECTOR3)) ? 1 : -1];
typedef char VectorD3dxX[(offsetof(CVector, x) == offsetof(D3DXVECTOR3, x)) ? 1 : -1];
typedef char VectorD3dxY[(offsetof(CVector, y) == offsetof(D3DXVECTOR3, y)) ? 1 : -1];
typedef char VectorD3dxZ[(offsetof(CVector, z) == offsetof(D3DXVECTOR3, z)) ? 1 : -1];
// 0x000ed4d0
extern __declspec(selectany) const double g_aimVectorHalfPi = 1.5707963705062866;
// 0x000e611c
extern __declspec(selectany) const float g_objectMutationStep = 0.1f;
// 0x000e6134
extern __declspec(selectany) const float g_objectRotationFactor = 10.0f;
// 0x000ed468
extern __declspec(selectany) const float g_angleUpperBound = 180.0f;
// 0x000ed464
extern __declspec(selectany) const float g_angleLowerBound = -180.0f;
// 0x000e6124
extern __declspec(selectany) const float g_anglePeriod = 360.0f;
// 0x000e5940
extern __declspec(selectany) const float g_objectScaleLowerBound = 0.0f;
// 0x002aae14
__declspec(selectany) float g_rwQueryAngle;
// 0x002a9d98
__declspec(selectany) int g_rwImageDepth;
// 0x002a9d9c
__declspec(selectany) int g_rwImageWidth;
// 0x002a9a40
__declspec(selectany) int g_rwImageHeight;
// 0x002aae10
__declspec(selectany) void* g_rwImageScratch;
// 0x002aae18
// Buffer that receives the contact points of a scoped collision query.
__declspec(selectany) BYTE g_entityCollisionScratch[0x1000];
// 0x002abe18
__declspec(selectany) const CMatrix* g_rwInvertSource;
// 0x002abe1c
__declspec(selectany) CMatrix* g_rwInvertResult;
// 0x002abe20
__declspec(selectany) DWORD g_rwInvertFunction;
// 0x002abe28
__declspec(selectany) CVector g_rwQueryCenter;
// 0x002abe34
__declspec(selectany) CVector g_rwQueryAxis;
// CRT helper consumes and returns ST0, not a C stack argument.
// 0x000cb570
extern "C" void __cdecl _CIasin();
struct StreamVector
{
    float x, y, z;
};
bool Util_IsDecimal(const char* text);
void Util_SanitizeAscii(char* text);
int ChatPrepareMessage(char* text, int maximumLength);
int GameTxdAdd(const char* name);
DWORD GameTxdLoad(int index, const char* path);
BOOL __stdcall GameIsObjectModelInfo(void* info);
void __stdcall GamePublishPedClump(int model, void* clump);
void __stdcall GameSetModelTxd(int model, int index);
void __stdcall GameSetModelField8(int model, WORD value);
void* __cdecl GameCreateCollisionModel();
BOOL __cdecl GameLoadCollisionData(const void* data, DWORD available, void* collision);
// 0x000ed45c
extern __declspec(selectany) const char g_taskNoneName[5] = "None";
// The raster snapshot (image, width, height, depth) is the scene raster
// state of game/util.cpp: g_rwImageScratch, g_rwImageWidth, g_rwImageHeight,
// g_rwImageDepth.
// 0x002abe40
__declspec(selectany) void* g_debugRasterSource;
// 0x002abe44
__declspec(selectany) void* g_debugRasterResult;
// 0x002abe48
__declspec(selectany) void* g_sceneColorRaster;
// 0x002abe4c
__declspec(selectany) void* g_sceneDepthRaster;
// 0x002abe50
__declspec(selectany) void* g_sceneSavedColorRaster;
// 0x002abe54
__declspec(selectany) void* g_sceneSavedDepthRaster;
// 0x000ed4bc
extern __declspec(selectany) const char g_debugRasterFirstFilename[] = "Raster1.bmp";
// 0x000ed490
extern __declspec(selectany) const char g_debugRasterSecondFilename[] = "Raster2.bmp";
// 0x000ed49c
extern __declspec(selectany) const char g_debugRasterDimensionsFormat[] = "Width %u Height: %u Depth: %u";
// 0x002abe5c
__declspec(selectany) void* g_entityCollisionSavedContext;
// 0x002abe60
__declspec(selectany) bool g_entityCollisionResult;
// 0x002ac9b8
__declspec(selectany) int g_gameVersion;
// 0x002abe58
__declspec(selectany) BYTE g_gameLineSphereResult;
// 0x002a9a44
__declspec(selectany) int g_gameVehicleModel;
// 0x002a9a48
__declspec(selectany) DWORD g_gameLinkedVehicle;
// 0x002a9a4c
__declspec(selectany) float g_gameVehicleDistanceSquared;
// 0x000ed4d8
extern __declspec(selectany) const float g_gameStreamingDistanceSquared = 40000.0f;
// 0x002a9a50
__declspec(selectany) DWORD g_gamePlayerFlags[210];
// 0x002a9da8
__declspec(selectany) void* g_gamePlayerPeds[210];
// 0x002aa0f0
__declspec(selectany) BYTE g_gamePlayerControllerState[210][16];
// 0x000eb7a0
extern __declspec(selectany) const float g_quaternionEulerNegativeTwo = -2.0f;
// Selected static CRT helper, not a recovered SA-MP implementation.
// 0x000cb098
extern "C" double __cdecl _copysign(double magnitude, double sign);
// 0x000ed478
extern __declspec(selectany) const float g_quaternionOppositeThreshold = 0.0001f;
#include "chat_colour.cpp"


// 0x000b3880
__declspec(noinline) int GameTxdFind(const char* name)
{
    int result;
    // Native GTA adapter: preserve the EDX call target and caller cleanup.
    // clang-format off
    __asm {
        push name
        mov edx,0x731850
        call edx
        pop edx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000b38a0
int GameTxdAdd(const char* name)
{
    int result;
    // clang-format off
    __asm {
        push name
        mov edx,0x731c80
        call edx
        pop edx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000b38c0
DWORD GameTxdLoad(int index, const char* path)
{
    BYTE result = 0;
    // Native supplies EAX=0 and takes only the backend AL result.
    // clang-format off
    __asm {
        xor eax,eax
        push path
        push index
        mov edx,0x7320b0
        call edx
        mov result,al
        pop edx
        pop edx
    }
    // clang-format on
    return result;
}

// Texture dictionary reference/slot adapters. Only the native -1 gates are
// applied; other indices pass through unchanged to their GTA backends.
// 0x000b38f0
void GameTxdAddRef(int index)
{
    // clang-format off
    __asm {
        push index
        mov edx,0x731a00
        call edx
        pop edx
    }
    // clang-format on
}

// 0x000b3900
void GameTxdRemoveRef(int index)
{
    // clang-format off
    __asm {
        push index
        mov edx,0x731a30
        call edx
        pop edx
    }
    // clang-format on
}

// 0x000b3910
void GameTxdPush()
{
    // clang-format off
    __asm {
        mov edx,0x7316a0
        call edx
    }
    // clang-format on
}

// 0x000b3920
void GameTxdPop()
{
    // clang-format off
    __asm {
        mov edx,0x7316b0
        call edx
    }
    // clang-format on
}

// 0x000b3930
void GameTxdSetCurrent(int index)
{
    // clang-format off
    __asm {
        push index
        mov edx,0x7319c0
        call edx
        pop edx
    }
    // clang-format on
}

// 0x000b3940
void* GameTxdReadTexture(const char* name)
{
    // Native constructs a one-pointer CSprite2d on the stack; this is an out-object, not the EAX result.
    void* texture = 0;
    // clang-format off
    __asm push name
    __asm lea ecx,texture
    __asm mov edx,0x727270
    __asm call edx
        // clang-format on
        return texture;
}

// 0x000b3960
void GameDestroyTextDrawTexture(void* texture)
{
    void* spriteTexture = texture;
    // GTA CSprite2d deletion receives the address of a one-pointer local.
    // clang-format off
    __asm {
        lea ecx,spriteTexture
        mov edx,0x7281e0
        call edx
    }
    // clang-format on
}

// Native performs name lookup, then removes the slot only when it is not -1.
// 0x000b3980
void GameTxdRemoveSlotByName(const char* name)
{
    int index = GameTxdFind(name);
    if (index != -1)
    {
        _asm push index
        _asm mov edx, 0x731cd0
        _asm call edx
        _asm pop edx
    }
}

// 0x000b39b0
void GameTxdRemove(int index)
{
    if (index != -1)
    {
        _asm push index
        _asm mov edx, 0x731e90
        _asm call edx
        _asm pop edx
    }
}

// 0x000b39d0
void GameTxdRemoveSlot(int index)
{
    if (index != -1)
    {
        _asm push index
        _asm mov edx, 0x731cd0
        _asm call edx
        _asm pop edx
    }
}

// 0x000b39f0
DWORD GameTxdGetReferenceCount(int index)
{
    DWORD count = 0xffffffff;
    if (index != -1)
    {
        _asm push index
        _asm mov edx, 0x731aa0
        _asm call edx
        _asm mov count, eax
        _asm pop edx
    }
    return count;
}

// 0x000b3a20
float GameAsin(float value)
{
    float r = (float)asin((double)value);
    return r;
}

// GTA SA virtual address: 0x0056BA00. Native is a transparent tail bridge:
// preserve caller argument copies and GTA's raw AL return.
// 0x000b3b10
__declspec(naked) DWORD GameProcessLineOfSightRaw(const CVector* origin, const CVector* target, void* colPoint, void** entity, DWORD buildings, DWORD vehicles, DWORD peds,
                                                 DWORD objects, DWORD dummies, DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough)
{
    // clang-format off
    __asm {
        mov eax,0x56ba00
        jmp eax
    }
    // clang-format on
}

// 0x000b3b20
void __stdcall GameWorldAdd(void* entity)
{
    // GTA SA cdecl backend, one caller-popped pointer.
    // clang-format off
    __asm {
        push entity
        mov ebx,0x563220
        call ebx
        pop ebx
    }
    // clang-format on
}

// 0x000b3b40
void __stdcall GameWorldRemove(void* entity)
{
    // GTA SA cdecl backend, one caller-popped pointer.
    // clang-format off
    __asm {
        push entity
        mov ebx,0x563280
        call ebx
        pop ebx
    }
    // clang-format on
}

// 0x000b3b60
// Not called.
void GameUnused0b3760()
{
}

// 0x000b3b70
void* __stdcall GamePoolPedGetAt(int handle)
{
    // GTA SA pool pointer and thiscall backend.
    void* ped;
    _asm mov ebx, 0xb74490
    _asm mov ecx, [ebx]
    _asm push handle
    _asm mov ebx, 0x404910
    _asm call ebx
    _asm mov ped, eax
    return ped;
}

// GTA SA virtual addresses: pool slot B74490, thiscall backend 4442D0.
// 0x000b3ba0
int __stdcall GamePoolPedGetIndex(void* ped)
{
    int result;
    // clang-format off
    __asm {
        mov ebx,0xb74490
        mov ecx,dword ptr [ebx]
        push ped
        mov ebx,0x4442d0
        call ebx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000b3bd0
void* __stdcall GamePoolVehicleGetAt(int handle)
{
    void* vehicle;
    _asm mov ebx, 0xb74494
    _asm mov ecx, [ebx]
    _asm push handle
    _asm mov ebx, 0x4048e0
    _asm call ebx
    _asm mov vehicle, eax
    return vehicle;
}

// GTA SA virtual addresses: pool slot B74494, thiscall backend 424160.
// 0x000b3c00
DWORD __stdcall GamePoolVehicleGetIndex(void* vehicle)
{
    DWORD result = 0;
    // clang-format off
    __asm {
        mov eax,0xb74494
        mov ecx,dword ptr [eax]
        push vehicle
        mov edx,0x424160
        call edx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000b3c30
void* __stdcall GamePoolObjectGetAt(int handle)
{
    void* result;
    // GTA SA object pool B7449C and lookup465040, native thiscall bridge.
    // clang-format off
    __asm {
        mov ebx,0xb7449c
        mov ecx,[ebx]
        push handle
        mov ebx,0x465040
        call ebx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000b3c60
void* __stdcall GameFindLocalPed()
{
    return *(void**)0xb7cd98;
}

// GTA SA virtual pool-pointer address: 0x00B74498.
// 0x000b3c70
void* GamePoolBuildingGetArray()
{
    void* buildings;
    _asm mov eax, 0xb74498
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov buildings, eax
    return buildings;
}

// GTA SA virtual pool-pointer address: 0x00B744A0.
// 0x000b3c90
void* GamePoolDummyGetArray()
{
    void* dummies;
    _asm mov eax, 0xb744a0
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov dummies, eax
    return dummies;
}

// GTA SA virtual pool-pointer address: 0x00B7449C.
// 0x000b3cb0
void* GamePoolObjectGetArray()
{
    void* objects;
    _asm mov eax, 0xb7449c
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov objects, eax
    return objects;
}

// 0x000b3cd0
DWORD GameCountNonzeroPoolBytesB7449C()
{
    // GTA SA virtual address: pool global. Bytes are inline at +4, not indirect.
    BYTE** pool = (BYTE**)0xb7449c;
    DWORD count = 0;
    int size = *(int*)(*pool + 8);
    for (int index = 0; index < size; ++index)
        if ((*pool)[index + 4] > 0)
            ++count;
    return count;
}

// 0x000b3d00
DWORD GameCountNonzeroPoolBytesC8800C()
{
    // GTA SA virtual address: pool global. Preserve the same raw inline-byte scan.
    BYTE** pool = (BYTE**)0xc8800c;
    DWORD count = 0;
    int size = *(int*)(*pool + 8);
    for (int index = 0; index < size; ++index)
        if ((*pool)[index + 4] > 0)
            ++count;
    return count;
}

// Native scans exactly 3000 records of 412 bytes, independent of pool metadata.
// Preserve the signed model-word comparison and the 863C40 vtable exclusion.
// GTA SA virtual address: object-pool pointer B7449C.
// 0x000b3d30
bool GamePoolHasObjectModel(int model)
{
    DWORD address;
    _asm mov eax, 0xb7449c
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov address, eax
    BYTE* cursor = (BYTE*)address;
    for (int index = 0; index != 3000; ++index, cursor += 0x19c)
    {
        if (cursor && ((GtaEntity*)cursor)->vtable && ((GtaEntity*)cursor)->vtable != GTA_VTABLE_DELETED && ((GtaEntity*)cursor)->model == model)
            return true;
    }
    return false;
}

// GTA SA virtual address: 0x00403EC0; ECX is the opaque GTA entity.
// Native forwards the complete argument word; GTA reads its low model WORD.
// 0x000b3d90
void GameChangeBackendEntityModel(void* entity, DWORD model)
{
    // clang-format off
    __asm {
        push model
        mov ecx,entity
        mov edx,0x403ec0
        call edx
    }
    // clang-format on
}

// 0x000b3db0
BOOL __stdcall GameHasModelInfo(int model)
{
    return GameGetModelInfo(model) != 0;
}

// 0x000b3dd0
BOOL __stdcall GameIsPedModel(int model)
{
    if (model >= 0 && model <= 30000)
    {
        void* info = GameGetModelInfo(model);
        // GTA SA virtual vtable address, not a samp.dll RVA.
        if (info && *(DWORD*)info == 0x85bdc0)
            return TRUE;
    }
    return FALSE;
}

// 0x000b3e00
DWORD __stdcall GameCountUnusedModelSlots()
{
    DWORD count = 0;
    // GTA SA virtual addresses: native model slots1000..19999.
    for (DWORD address = 0xa9c068; address != 0xaae948; address += 4)
        if (!*(DWORD*)address)
            ++count;
    return count;
}

// 0x000b3e20
int __stdcall GameGetWeaponModel(int weapon)
{
    switch (weapon)
    {
    case 1:
        return 331;
    case 2:
        return 333;
    case 3:
        return 334;
    case 4:
        return 335;
    case 5:
        return 336;
    case 6:
        return 337;
    case 7:
        return 338;
    case 8:
        return 339;
    case 9:
        return 341;
    case 10:
        return 321;
    case 11:
        return 322;
    case 12:
        return 323;
    case 13:
        return 324;
    case 14:
        return 325;
    case 15:
        return 326;
    case 16:
        return 342;
    case 17:
        return 343;
    case 18:
        return 344;
    case 22:
        return 346;
    case 23:
        return 347;
    case 24:
        return 348;
    case 25:
        return 349;
    case 26:
        return 350;
    case 27:
        return 351;
    case 28:
        return 352;
    case 29:
        return 353;
    case 30:
        return 355;
    case 31:
        return 356;
    case 32:
        return 372;
    case 33:
        return 357;
    case 34:
        return 358;
    case 35:
        return 359;
    case 36:
        return 360;
    case 37:
        return 361;
    case 38:
        return 362;
    case 39:
        return 363;
    case 40:
        return 364;
    case 41:
        return 365;
    case 42:
        return 366;
    case 43:
        return 367;
    case 44:
        return 368;
    case 45:
        return 369;
    case 46:
        return 371;
    }
    return -1;
}

// 0x000b4050
void* GameGetTaskChild(void* task)
{
    void* result = 0;
    if (!task || *(DWORD*)task < 0x800000 || *(DWORD*)task > 0x900000)
        return 0;
    // GTA SA virtual interface: preserve caller registers across the call.
    _asm pushad
    _asm mov edx, task
    _asm mov ebx, [edx]
    _asm mov edx, [ebx + 8]
    _asm mov ecx, task
    _asm call edx
    _asm mov result, eax
    _asm popad
    return result;
}

// 0x000b40a0
DWORD GameGetTaskType(void* task)
{
    DWORD result = 0;
    if (!task)
        return 0;
    if (*(DWORD*)task < 0x800000 || *(DWORD*)task > 0x900000)
        return 0;
    // clang-format off
    __asm {
        pushad
        mov edx,task
        mov ebx,[edx]
        mov edx,[ebx+0x10]
        mov ecx,task
        call edx
        mov result,eax
        popad
    }
    // clang-format on
    return result;
}

// Native returns this constant even for a null task; no task dereference.
// 0x000b40f0
const char* GameGetTaskName(void* task)
{
    (void)task;
    return g_taskNoneName;
}

// 0x000b4100
DWORD __cdecl GameReadPedModelTable28(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    if (!info)
        return 0;
    if (((GtaModelInfo*)info)->vtable != GTA_VTABLE_PED_MODEL_INFO)
        return 0;
    DWORD* vtable = *(DWORD**)GameGetModelInfo(model);
    return vtable[10];
}

// 0x000b4140
DWORD __cdecl GameReadPedModelTable2c(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    if (!info)
        return 0;
    if (((GtaModelInfo*)info)->vtable != GTA_VTABLE_PED_MODEL_INFO)
        return 0;
    DWORD* vtable = *(DWORD**)GameGetModelInfo(model);
    return vtable[11];
}

// 0x000b4180
DWORD __cdecl GameReadPedModelTable24(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    if (!info)
        return 0;
    if (((GtaModelInfo*)info)->vtable != GTA_VTABLE_PED_MODEL_INFO)
        return 0;
    DWORD* vtable = *(DWORD**)GameGetModelInfo(model);
    return vtable[9];
}

// 0x000b41c0
BOOL __stdcall GameIsBackendOnScreen(void* backend)
{
    int result = 0;
    _asm mov ecx, backend
    _asm mov edx, 0x534540
    _asm call edx
    _asm mov result, eax
    return result != 0;
}

// 0x000b41f0
int __cdecl GameCameraSphereQuery(const void* sphere)
{
    int result = 0;
    void* camera = *(void**)0xc1703c;
    if (!camera)
        return 0;
    DWORD query = g_gameVersion == 1 ? 0x7ee2d0 : 0x7ee310;
    _asm push sphere
    _asm push camera
    _asm mov edx, query
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm mov result, eax
    return result;
}

// 0x000b4240
DWORD __stdcall GameTestCameraSphere(const CVector* centre, float radius)
{
    struct
    {
        CVector centre;
        float radius;
    } sphere;
    sphere.centre = *centre;
    sphere.radius = radius;
    void* shape = &sphere;
    DWORD result = 0;
    // GTA SA virtual address: current RenderWare camera pointer.
    void* camera = *(void**)0xc1703c;
    if (!camera)
        return 0;
    DWORD query = g_gameVersion == 1 ? 0x7ee2d0 : 0x7ee310;
    _asm push shape
    _asm push camera
    _asm mov edx, query
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm mov result, eax
    return result;
}

// Raw GTA driver interface, no complete ped/vtable allocation is inferred.
// 0x000b42b0
void __stdcall GameRemoveNonPlayerDriver(void* vehicle)
{
    if (!vehicle)
        return;
    void* driver = ((GtaVehicle*)vehicle)->driver;
    if (!driver)
        return;
    DWORD state = ((GtaPed*)driver)->pedType;
    if (!state || state == 1)
        return;
    void* ped = driver;
    // clang-format off
    __asm {
        mov ecx,ped
        mov ebx,dword ptr [ecx]
        push 1
        call dword ptr [ebx]
    }
    // clang-format on
    ((GtaVehicle*)vehicle)->driver = 0;
}

// 0x000b4300
void GameInitializePlayerPedTables()
{
    memset(g_gamePlayerPeds, 0, sizeof(g_gamePlayerPeds));
    memset(g_gamePlayerControllerState, 0, sizeof(g_gamePlayerControllerState));
}

// 0x000b4320
void __stdcall GameAssignPlayerPed(BYTE player, void* ped)
{
    g_gamePlayerPeds[player] = ped;
    memset(g_gamePlayerControllerState[player], 0, 16);
}

// Native byte index is unchecked;210..255 reaches the adjacent controller state.
// 0x000b4350
void* __stdcall GameGetPlayerPedUnchecked(BYTE player)
{
    return g_gamePlayerPeds[player];
}

// 0x000b4360
BYTE __stdcall GameFindPlayerPedIndex(void* ped)
{
    for (BYTE player = 0; player != 210; ++player)
        if (g_gamePlayerPeds[player] == ped)
            return player;
    return 0;
}

// 0x000b4390
void __stdcall GameSetPlayerControllerWords(BYTE player, DWORD first, DWORD second, DWORD third, DWORD fourth)
{
    if (player < 210)
    {
        DWORD* words = (DWORD*)g_gamePlayerControllerState[player];
        words[0] = first;
        words[1] = second;
        ((DWORD*)g_gamePlayerControllerState[player])[2] = third;
        words[3] = fourth;
    }
}

// 0x000b43d0
BYTE* __stdcall GameGetPlayerControlFlags(BYTE player)
{
    return player < 210 ? g_gamePlayerControllerState[player] : 0;
}

// 0x000b43f0
BYTE __stdcall GameFindPlayerIndexByClump(void* clump)
{
    BYTE player = 0;
    do
    {
        void* ped = g_gamePlayerPeds[player];
        if (ped)
        {
            void* object = ((GtaPed*)ped)->rwObject;
            if (object && object == clump)
                return player;
        }
        ++player;
    }
    while (player != 210);
    return 0;
}

// 0x000b4430
DWORD __stdcall GameGetAnimationGroupKey(int group, int animation)
{
    // GTA SA virtual address: lookup returns an opaque association descriptor.
    BYTE* entry = 0;
    DWORD key = 0;
    _asm push animation
    _asm push group
    _asm mov edx, 0x4d3a60
    _asm call edx
    _asm mov entry, eax
    _asm pop edx
    _asm pop edx
    if (entry)
    {
        _asm mov edx, [eax+0x10]
        _asm mov eax, [edx]
        _asm mov key, eax
    }
    return key;
}

// 0x000b4480
DWORD __stdcall GameAnimationKey(const char* name)
{
    DWORD key = 0;
    _asm push name
    _asm mov edx, 0x53cf30
    _asm call edx
    _asm mov key, eax
    _asm pop edx
    return key;
}

// Native byte index is unchecked, unlike the existing bounded flags getter.
// 0x000b44b0
DWORD __stdcall GameGetPlayerFlagsUnchecked(BYTE player)
{
    return g_gamePlayerFlags[player];
}

// 0x000b44c0
void __stdcall GameSetPlayerFlag(BYTE player, DWORD value)
{
    g_gamePlayerFlags[player] = value;
}

// 0x000b44e0
BOOL __stdcall GameIsObjectModelInfo(void* info)
{
    if (info)
    {
        // GTA SA vtable virtual addresses.
        DWORD table = *(DWORD*)info;
        if (table == 0x85bbf0 || table == 0x85bc30 || table == 0x85bc70 || table == 0x85bcb0 || table == 0x85bcf0)
            return TRUE;
    }
    return FALSE;
}

// Caller context/semantic object type is not established; raw first DWORD only.
// 0x000b4520
DWORD __stdcall GameReadBackendDword(const void* am_backend)
{
    return *(const DWORD*)am_backend;
}

// 0x000b4530
void __stdcall GameReplaceBackendVtable85BBF0(void* entity)
{
    // GTA SA virtual addresses: source and replacement vtables.
    if (entity && *(DWORD*)entity == 0x85bbf0)
        *(DWORD*)entity = 0x85bd30;
}

// These helpers receive an existing backend model-info pointer, not a model ID.
// 0x000b4550
void __stdcall GameSetModelDrawDistance(void* info, float distance)
{
    ((GtaModelInfo*)info)->drawDistance = distance;
}

// 0x000b4560
float __stdcall GameGetModelDrawDistance(const void* info)
{
    return ((const GtaModelInfo*)info)->drawDistance;
}

// 0x000b4570
BOOL __stdcall GameIsModelAvailable(int model)
{
    void* info = GameGetModelInfo(model);
    return info && (*(DWORD*)info + 0x14u) != 0;
}

// 0x000b45a0
DWORD __stdcall GameGetModelData1c(int model)
{
    void* info = GameGetModelInfo(model);
    DWORD clump = 0;
    _asm mov eax, info
    _asm mov edx, [eax + 0x1c]
    _asm mov clump, edx
    return clump;
}

// 0x000b45d0
void __stdcall GamePublishPedClump(int model, void* clump)
{
    void* info = GameGetModelInfo(model);
    _asm mov ecx, info
    _asm mov edx, clump
    _asm mov [ecx + 0x1c], edx
    _asm push clump
    _asm mov edx, [ecx]
    _asm call [edx + 0x40]
}

// Native writes +1C before invoking the backend virtual slot. Its meaning
// remains unresolved; preserve the unchecked model lookup and callee-pop call.
// 0x000b4600
void __stdcall GameSetModelRenderObjectCall3c(int model, void* object)
{
    GtaModelInfo* info = (GtaModelInfo*)GameGetModelInfo(model);
    // clang-format off
    __asm {
        mov ecx,info
        mov edx,object
        mov [ecx+0x1c],edx
        push object
        mov edx,dword ptr [ecx]
        call dword ptr [edx+0x3c]
    }
    // clang-format on
}

// GTA SA virtual address: 0x004C4BC0; ECX=model info, initPairedModel=0.
// 0x000b4630
void __stdcall GameSetModelCollision(int model, void* collision)
{
    void* info = GameGetModelInfo(model);
    // clang-format off
    __asm {
        mov ecx,info
        push 0
        push collision
        mov edx,0x4c4bc0
        call edx
    }
    // clang-format on
}

// 0x000b4660
void __stdcall GameSetModelTxd(int model, int index)
{
    void* info = GameGetModelInfo(model);
    _asm mov edx, info
    _asm mov eax, index
    _asm mov [edx + 0x0a], ax
}

// Native zero-extends the WORD, including FFFF -> 65535; lookup failure -> -1.
// 0x000b4680
DWORD __stdcall GameGetModelTxdIndex(int model)
{
    DWORD index = 0xffffffff;
    void* info = GameGetModelInfo(model);
    if (info)
    {
        _asm mov edx, info
        _asm xor eax, eax
        _asm mov ax, [edx + 0x0a]
        _asm mov index, eax
    }
    return index;
}

// 0x000b46c0
void GameWriteGlobal9689E0(DWORD value)
{
    // GTA SA virtual address; semantic meaning of this raw DWORD is unresolved.
    *(DWORD*)0x9689e0 = value;
}

// No null check is present in either of the following native entries.
// 0x000b46d0
void* __stdcall GameGetModelCollision(int model)
{
    void* info = GameGetModelInfo(model);
    void* collision = 0;
    _asm mov eax, info
    _asm mov edx, [eax + 0x14]
    _asm mov collision, edx
    return collision;
}

// 0x000b4700
WORD __stdcall GameGetModelReferenceCount(int model)
{
    const void* info = GameGetModelInfo(model);
    DWORD result = 0;
    // Native reads the backend WORD without a null guard and returns raw AX.
    // clang-format off
    __asm {
        mov edx,info
        mov bx,word ptr [edx+8]
        mov word ptr result,bx
    }
    // clang-format on
    return (WORD)result;
}

// 0x000b4730
void __stdcall GameSetModelField8(int model, WORD value)
{
    void* info = GameGetModelInfo(model);
    if (!info)
        return;
    _asm mov edx, info
    _asm mov bx, value
    _asm mov [edx + 8], bx
}

// 0x000b4760
void GameReplaceBuildingPoolModels(int model, int replacement)
{
    CEntity temporary;
    // GTA SA virtual address: the building pool; its array is at pool+4.
    DWORD cursor;
    _asm mov ebx, 0xb74498
    _asm mov eax, [ebx]
    _asm mov ebx, [eax + 4]
    _asm mov cursor, ebx
    DWORD entity = cursor;
    for (int remaining = 0x36b0; remaining; --remaining, entity += 0x38)
    {
        if (entity && model == ((GtaEntity*)entity)->model)
        {
            temporary.m_pGameEntity = (GtaPhysical*)entity;
            temporary.Remove();
            temporary.SetModelIndex(replacement);
        }
    }
}

// GTA SA virtual address: 0x00410CE0; exact query semantics remain unresolved.
// Native forwards the input pointer plus a literal zero and returns raw AL.
// 0x000b47f0
BYTE GameQueryBackend410ce0(const void* data)
{
    BYTE result = 0;
    _asm push 0
    _asm push data
    _asm mov edx, 0x410ce0
    _asm call edx
    _asm mov result, al
    _asm pop edx
    _asm pop edx
    return result;
}

// 0x000b4810
BOOL __stdcall GameIsTrainVehicle(void* vehicle)
{
    if (vehicle)
    {
        g_gameVehicleModel = ((GtaVehicle*)vehicle)->model;
        if (g_gameVehicleModel == 0x21a || g_gameVehicleModel == 0x23a || g_gameVehicleModel == 0x219 || g_gameVehicleModel == 0x239 || g_gameVehicleModel == 0x1c1)
            return TRUE;
    }
    return FALSE;
}

// 0x000b4860
BOOL __stdcall GameHasOccupiedLinkedVehicle(void* vehicle)
{
    if (!vehicle)
        return FALSE;
    GtaVehicle* linked = ((GtaVehicle*)vehicle)->tractor;
    if (!linked)
        return FALSE;
    g_gameLinkedVehicle = (DWORD)linked;
    GtaPed* driver = linked->driver;
    return driver && (driver->pedFlags & GTA_PED_IN_VEHICLE) ? TRUE : FALSE;
}

// Returns the unspilled extended difference.
// 0x000b48a0
float GameSubtractFloats(float first, float second)
{
    return first - second;
}

// Native 0.2x name retained; result stays extended in x87 ST0.
// 0x000b48b0
float FloatOffset(float first, float second)
{
    if (first >= second)
        return first - second;
    return second - first;
}

// 0x000b48e0
float __cdecl GameNormalizeAngle(float angle)
{
    if (angle > g_angleUpperBound)
        angle -= g_anglePeriod;
    if (angle < g_angleLowerBound)
        angle += g_anglePeriod;
    return angle;
}

// dy squared plus dx squared, no intermediate float spill.
// 0x000b4910
float __stdcall GameSquaredDistance2D(float x, float y, float otherX, float otherY)
{
    return (y - otherY) * (y - otherY) + (x - otherX) * (x - otherX);
}

// Square root of dy squared plus dx squared.
// 0x000b4940
float __stdcall GameDistance2D(float x, float y, float otherX, float otherY)
{
    return (float)sqrt((y - otherY) * (y - otherY) + (x - otherX) * (x - otherX));
}

// Native ST0 returns an unspilled x87 result. Order is dz^2 + dy^2 + dx^2;
// reassociation or a float temporary changes radius-boundary comparisons.
// 0x000b4970
float __stdcall GameDistanceBetweenPoints(float x, float y, float z, float otherX, float otherY, float otherZ)
{
    float dx = x - otherX, dy = y - otherY, dz = z - otherZ;
    return (float)sqrt(dz * dz + dy * dy + dx * dx);
}

// dz squared plus dy squared then dx squared.
// 0x000b49b0
float __stdcall GameSquaredDistance3D(float x, float y, float z, float otherX, float otherY, float otherZ)
{
    float dx = x - otherX, dy = y - otherY, dz = z - otherZ;
    return dz * dz + dy * dy + dx * dx;
}

// dx squared plus dy squared then dz squared; RET8.
// 0x000b49f0
float __stdcall GameSquaredDistanceVectors(const CVector* first, const CVector* second)
{
    float dz = first->z - second->z, dy = first->y - second->y, dx = first->x - second->x;
    return dx * dx + dy * dy + dz * dz;
}

// GTA SA virtual address: 0x0059C910, ECX receives the vector.
// 0x000b4a30
void GameNormalizeVector(CVector* vector)
{
    // clang-format off
    __asm {
        mov ecx,vector
        mov edx,0x59c910
        call edx
    }
    // clang-format on
}

// x squared plus y squared then z squared.
// 0x000b4a40
float GameVectorLengthSquared(const CVector* vector)
{
    return D3DXVec3LengthSq((const D3DXVECTOR3*)vector);
}

// Inclusive signed unit bounds for all components; unordered values rejected.
// 0x000b4a70
bool GameIsVectorWithinUnitBounds(const CVector* vector)
{
    if (vector->x <= 1.0f && vector->x >= -1.0f && vector->y <= 1.0f && vector->y >= -1.0f && vector->z <= 1.0f && vector->z >= -1.0f)
        return true;
    return false;
}

// Strict bounds of a move or turn speed; unordered values rejected.
bool GameIsSpeedVectorValid(const CVector* vector)
{
    if (vector->x < 100.0f && vector->x > -100.0f && vector->y < 100.0f && vector->y > -100.0f && vector->z < 100.0f && vector->z > -100.0f)
        return true;
    return false;
}

// Strict bounds, ordered comparisons. Native returns AL, not a WORD or BOOL.
// 0x000b4b50
BYTE __cdecl GameIsCameraPointValid(const CVector* point)
{
    return point->x < 20000.0f && point->x > -20000.0f && point->y < 20000.0f && point->y > -20000.0f && point->z < 100000.0f && point->z > -10000.0f;
}

// GTA SA virtual address: 0x0059C730, cdecl out/left/right, returns out in EAX.
// 0x000b4bc0
CVector* GameVectorCrossProduct(CVector* out, const CVector* left, const CVector* right)
{
    // the result stays in eax
    _asm push right
    _asm push left
    _asm push out
    _asm mov edx, 0x59c730
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm pop edx
}

// Backend consumes three stack DWORDs (RET12); semantic types are unknown.
// GTA SA virtual address: 0x0059C790.
// 0x000b4be0
DWORD GameCall59C790(DWORD first, DWORD second, DWORD third)
{
    // __stdcall; the result stays in eax
    _asm push third
    _asm push second
    _asm push first
    _asm mov edx, 0x59c790
    _asm call edx
}

// GTA SA virtual address: 0x0059C810, cdecl out/vector/matrix.
// 0x000b4c00
CVector* GameTransformVectorByTranspose(CVector* out, const CVector* vector, const CMatrix* matrix)
{
    // the result stays in eax
    _asm push matrix
    _asm push vector
    _asm push out
    _asm mov edx, 0x59c810
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm pop edx
}

// Sequential stores and input reloads preserve native alias behavior.
// 0x000b4c20
void GameVectorCrossProductLocal(CVector* out, const CVector* left, const CVector* right)
{
    out->x = (left->y * right->z) - (left->z * right->y);
    out->y = (left->z * right->x) - (left->x * right->z);
    out->z = (left->x * right->y) - (left->y * right->x);
}

// Square root of x squared plus y squared then z squared.
// 0x000b4c60
float GameVectorLength(const CVector* vector)
{
    return D3DXVec3Length((const D3DXVECTOR3*)vector);
}

// Separate native entry, same arithmetic as RVA000B4640; original name unknown.
// 0x000b4c90
float GameVectorLengthSquared4820(const CVector* vector)
{
    return D3DXVec3LengthSq((const D3DXVECTOR3*)vector);
}

// Stores the input vector scaled to length one; a zero vector is not checked.
void GameNormalizeVectorLocal(CVector* out, const CVector* vector)
{
    float scale = 1.0f / (float)sqrt(vector->x * vector->x + vector->y * vector->y + vector->z * vector->z);
    out->x = scale * vector->x;
    out->y = scale * vector->y;
    out->z = scale * vector->z;
}

// 0x000b4d10
void GameTransformPoint(CVector* out, const CMatrix* matrix, const CVector* delta)
{
    out->x = ((matrix->at.x * delta->z + matrix->up.x * delta->y) + matrix->right.x * delta->x) + matrix->position.x;
    out->y = ((matrix->at.y * delta->z + matrix->up.y * delta->y) + matrix->right.y * delta->x) + matrix->position.y;
    out->z = ((matrix->at.z * delta->z + matrix->up.z * delta->y) + matrix->right.z * delta->x) + matrix->position.z;
}

// Native register/spill boundaries and unordered comparisons are observable.
// Square-root terms are clamped with the original x87 status tests, then signs
// are copied from the three antisymmetric differences by the selected CRT.
// 0x000b4d70
void GameMatrixComponentsToQuaternion(float m00, float m01, float m02, float m10, float m11, float m12, float m20, float m21, float m22, float* w, float* x, float* y, float* z)
{
    float term = m00 + m11 + m22 + 1.0f;
    if (term < 0.0f)
        term = 0.0f;
    float qw = (float)(sqrt(term) * 0.5f);
    term = m00 + 1.0f - m11 - m22;
    if (term < 0.0f)
        term = 0.0f;
    float qx = (float)(sqrt(term) * 0.5f);
    term = 1.0f - m00 + m11 - m22;
    if (term < 0.0f)
        term = 0.0f;
    float qy = (float)(sqrt(term) * 0.5f);
    term = 1.0f - m00 - m11 + m22;
    if (term < 0.0f)
        term = 0.0f;
    float qz = (float)(sqrt(term) * 0.5f);
    if (qw < 0.0f)
        qw = 0.0f;
    if (qx < 0.0f)
        qx = 0.0f;
    if (qy < 0.0f)
        qy = 0.0f;
    if (qz < 0.0f)
        qz = 0.0f;
    float sx = (float)_copysign(qx, (double)(m21 - m12));
    float sy = (float)_copysign(qy, (double)(m02 - m20));
    float sz = (float)_copysign(qz, (double)(m10 - m01));
    *w = qw;
    *x = sx;
    *y = sy;
    *z = sz;
}

// The four input components are passed by value, without normalization.
// Keep products in x87 registers until the native output stores. Output order
// is 00,11,22,10,01,20,02,21,12; output pointers may alias.
// 0x000b4f10

void GameQuaternionComponentsToMatrix(float w, float x, float y, float z, float* m00, float* m01, float* m02, float* m10, float* m11, float* m12, float* m20, float* m21, float* m22)
{
    float sqw = w * w;
    float sqx = x * x;
    float sqy = y * y;
    float sqz = z * z;
    *m00 = (float)(sqx - sqy - sqz + sqw);
    *m11 = (float)(-sqx + sqy - sqz + sqw);
    *m22 = -sqx - sqy + sqz + sqw;
    float tmp1 = x * y;
    float tmp2 = z * w;
    *m10 = (float)(2.0f * (tmp1 + tmp2));
    *m01 = 2.0f * (tmp1 - tmp2);
    tmp1 = x * z;
    tmp2 = y * w;
    *m20 = 2.0f * (tmp1 - tmp2);
    *m02 = 2.0f * (tmp1 + tmp2);
    tmp1 = y * z;
    tmp2 = x * w;
    *m21 = (float)(2.0f * (tmp1 + tmp2));
    *m12 = (float)(2.0f * (tmp1 - tmp2));
}

// x squared plus y squared then z squared; cdecl.
// 0x000b4fe0
float GameLengthSquared3D(float x, float y, float z)
{
    return (x * x + y * y) + z * z;
}

// z products plus y products then x products.
// 0x000b5000
float GameVectorDotProduct(const CVector* first, const CVector* second)
{
    return D3DXVec3Dot((const D3DXVECTOR3*)first, (const D3DXVECTOR3*)second);
}

// Inputs are snapshotted before output. Preserve the original near-opposite
// fallback (-from.z,from.y,from.x), float spills, and final x,y,z,w store order.
// There is no additional zero-length guard.
// 0x000b5020
void GameQuaternionFromVectors(GameQuaternion* out, const CVector* from, const CVector* to)
{
    float fx = from->x, fy = from->y, fz = from->z;
    float tx = to->x, ty = to->y, tz = to->z;
    float x = tz * fy - ty * fz;
    float y = tx * fz - tz * fx;
    float z = ty * fx - tx * fy;
    float w = (float)sqrt((tz * tz + ty * ty + tx * tx) * (fz * fz + fy * fy + fx * fx)) + (tz * fz + ty * fy + tx * fx);
    if (w < 0.0001f)
    {
        x = -fz;
        y = fy;
        z = fx;
        w = 0.0f;
    }
    float length = (float)sqrt(w * w + z * z + y * y + x * x);
    out->x = x / length;
    out->y = y / length;
    out->z = z / length;
    out->w = w / length;
}

// x squared plus y squared plus z squared then w squared.
// 0x000b5180
float GameQuaternionLengthSquared(const GameQuaternion* quaternion)
{
    float z = quaternion->z, y = quaternion->y, x = quaternion->x, w = quaternion->w;
    return w * w + (z * z + (y * y + x * x));
}

// Three sequential component stores; native input/output alias behavior.
// 0x000b51b0
void GameScaleVector(CVector* out, const CVector* vector, float scale)
{
    out->x = scale * vector->x;
    out->y = scale * vector->y;
    out->z = scale * vector->z;
}

// Backend quaternion layout is deliberately opaque, as in the other RW adapters.
// GTA SA virtual addresses: USA 0x007EB5C0; all other values use 0x007EB600.
// 0x000b51e0
void GameRwQuaternionFromMatrix(void* quaternion, const CMatrix* matrix)
{
    DWORD target = g_gameVersion == 1 ? 0x7eb5c0 : 0x7eb600;
    // clang-format off
    __asm {
        push matrix
        push quaternion
        mov eax,target
        call eax
        pop edx
        pop edx
    }
    // clang-format on
}

// 0x000b5210
void GameQuaternionFromMatrix(const CMatrix* matrix, GameQuaternion* out)
{
    D3DXQUATERNION quaternion;
    D3DXQUATERNION* pointer = &quaternion;
    // GTA SA virtual addresses: USA 7EB5C0; all other version values use EU 7EB600.
    DWORD target = g_gameVersion == 1 ? 0x7eb5c0 : 0x7eb600;
    // clang-format off
    __asm {
        push matrix
        push pointer
        mov eax,target
        call eax
        pop edx
        pop edx
    }
    // clang-format on
    out->w = quaternion.w;
    out->x = quaternion.x;
    out->y = quaternion.y;
    out->z = quaternion.z;
}

// Same body as GameQuaternionFromMatrixComponents: samp.dll has both copies.
// 0x000b5260
void GameMatrixToQuaternionComponents(const CMatrix* matrix, GameQuaternion* out)
{
    GameMatrixComponentsToQuaternion(matrix->right.x, matrix->right.y, matrix->right.z, matrix->up.x, matrix->up.y, matrix->up.z, matrix->at.x, matrix->at.y, matrix->at.z, &out->w,
                                     &out->x, &out->y, &out->z);
}

// Inputs are passed by value before the conversion publishes w,x,y,z.
// 0x000b52b0
void GameQuaternionFromMatrixComponents(const CMatrix* matrix, GameQuaternion* out)
{
    GameMatrixComponentsToQuaternion(matrix->right.x, matrix->right.y, matrix->right.z, matrix->up.x, matrix->up.y, matrix->up.z, matrix->at.x, matrix->at.y, matrix->at.z, &out->w,
                                     &out->x, &out->y, &out->z);
}

// 0x000b5300
void GameQuaternionToMatrixBody(const GameQuaternion* quaternion, CMatrix* matrix)
{
    float x = quaternion->x;
    float y = quaternion->y;
    float z = quaternion->z;
    float scale = 2.0f / GameQuaternionLengthSquared(quaternion);
    CVector scaled, real, square, cross;
    scaled.x = x * scale;
    scaled.y = y * scale;
    scaled.z = z * scale;
    GameScaleVector(&real, &scaled, quaternion->w);
    square.x = scaled.x * x;
    square.y = scaled.y * y;
    square.z = scaled.z * z;
    cross.x = scaled.z * y;
    cross.y = scaled.x * z;
    cross.z = scaled.y * x;
    matrix->right.x = 1.0f - (square.z + square.y);
    matrix->right.y = real.z + cross.z;
    matrix->right.z = cross.y - real.y;
    matrix->up.x = cross.z - real.z;
    matrix->up.y = 1.0f - (square.z + square.x);
    matrix->up.z = real.x + cross.x;
    matrix->at.x = real.y + cross.y;
    matrix->at.y = cross.x - real.x;
    matrix->at.z = 1.0f - (square.y + square.x);
}

// Same body as GameQuaternionToMatrixComponents: samp.dll has both copies.
// 0x000b5420
void GameQuaternionToMatrixBasis(const GameQuaternion* quaternion, CMatrix* matrix)
{
    GameQuaternionComponentsToMatrix(quaternion->w, quaternion->x, quaternion->y, quaternion->z, &matrix->right.x, &matrix->right.y, &matrix->right.z, &matrix->up.x,
                                     &matrix->up.y, &matrix->up.z, &matrix->at.x, &matrix->at.y, &matrix->at.z);
}

// 0x000b5470
void GameQuaternionToMatrix(const GameQuaternion* quaternion, CMatrix* matrix)
{
    GameQuaternionToMatrixBody(quaternion, matrix);
}

// Snapshot both inputs in D3DX x,y,z,w order before publishing the result.
// 0x000b5480
void GameQuaternionSlerp(GameQuaternion* out, const GameQuaternion* from, const GameQuaternion* to, float amount)
{
    D3DXQUATERNION first, second, result;
    first.w = from->w;
    first.x = from->x;
    first.y = from->y;
    first.z = from->z;
    second.w = to->w;
    second.x = to->x;
    second.y = to->y;
    second.z = to->z;
    D3DXQuaternionSlerp(&result, &first, &second, amount);
    out->w = result.w;
    out->x = result.x;
    out->y = result.y;
    out->z = result.z;
}

// 0x000b5500
void GameQuaternionNormalize(GameQuaternion* quaternion)
{
    D3DXQUATERNION input, output;
    input.w = quaternion->w;
    input.x = quaternion->x;
    input.y = quaternion->y;
    input.z = quaternion->z;
    D3DXQuaternionNormalize(&output, &input);
    quaternion->w = output.w;
    quaternion->x = output.x;
    quaternion->y = output.y;
    quaternion->z = output.z;
}

// Euler inputs are radians. Native FSIN/FCOS and mixed float/x87 intermediates
// implement the half-angle rotation; all inputs are consumed before output stores.
// 0x000b5560
void GameQuaternionFromEuler(const CVector* angles, GameQuaternion* quaternion)
{
    float cz = (float)cos(angles->z * 0.5f);
    float cy = (float)cos(angles->y * 0.5f);
    float cx = (float)cos(angles->x * 0.5f);
    float sz = (float)sin(angles->z * 0.5f);
    float sy = (float)sin(angles->y * 0.5f);
    float sx = (float)sin(angles->x * 0.5f);
    quaternion->w = cx * cy * cz + sx * sy * sz;
    quaternion->x = sx * cy * cz - cx * sy * sz;
    quaternion->y = cx * sy * cz + sx * cy * sz;
    quaternion->z = cx * cy * sz - sx * sy * cz;
}

// Native FPATAN and CRT asin return radians, without clamping or normalization.
// Inputs are re-read after each output store; overlapping buffers follow that order.
// 0x000b5620
void GameQuaternionToEuler(const GameQuaternion* quaternion, CVector* angles)
{
    float ww = quaternion->w * quaternion->w;
    float xx = quaternion->x * quaternion->x;
    float yy = quaternion->y * quaternion->y;
    float zz = quaternion->z * quaternion->z;
    angles->x = (float)atan2(2.0f * (quaternion->x * quaternion->y + quaternion->z * quaternion->w), xx - yy - zz + ww);
    angles->y = (float)asin((double)(-2.0f * (quaternion->x * quaternion->z - quaternion->y * quaternion->w)));
    angles->z = (float)atan2(2.0f * (quaternion->y * quaternion->z + quaternion->x * quaternion->w), -xx - yy + zz + ww);
}

// GTA SA virtual address: 0x007EDDC0, fixed vector transform (no translation).
// 0x000b56d0
CVector* GameTransformRwVector(CVector* out, const CVector* vector, const CMatrix* matrix)
{
    // the result stays in eax
    _asm push matrix
    _asm push vector
    _asm push out
    _asm mov edx, 0x7eddc0
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm pop edx
}

// The version-2 switch is sticky: other versions do not reset this pointer.
// GTA SA virtual addresses: initial 0x007EDD90, version-2 target 0x007EDDD0.
// 0x000b56f0
CVector* GameTransformRwPoint(CVector* out, const CVector* point, const CMatrix* matrix)
{
    if (g_gameVersion == 2)
        g_rwPointTransformBackend = (GameRwPointTransformBackend)0x7eddd0;
    // clang-format off
    __asm {
        push matrix
        push 1
        push point
        push out
        mov edx,g_rwPointTransformBackend
        call edx
        pop edx
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
}

// RenderWare changes registers the caller still needs, so all are saved.
// 0x000b5720
void GameRepeatRwMatrixInvert()
{
    // clang-format off
    __asm {
        pushad
        push g_rwInvertSource
        push g_rwInvertResult
        mov edx,g_rwInvertFunction
        call edx
        pop edx
        pop edx
        popad
    }
    // clang-format on
}

// RenderWare changes registers the caller still needs, so all are saved.
// 0x000b5740
void GameInvertRwMatrix(CMatrix* out, const CMatrix* matrix)
{
    g_rwInvertFunction = g_gameVersion == 1 ? 0x7f2070 : 0x7f20b0;
    g_rwInvertSource = matrix;
    g_rwInvertResult = out;
    // clang-format off
    __asm {
        pushad
        push g_rwInvertSource
        push g_rwInvertResult
        mov edx,g_rwInvertFunction
        call edx
        pop edx
        pop edx
        popad
    }
    // clang-format on
}

// Native unbounded axis lookup; target publication occurs before the call.
// GTA SA virtual addresses: USA 0x007F1FD0, fallback 0x007F2010.
// 0x000b5790
void GameRotateRwMatrixOnAxis(CMatrix* matrix, int axis, float angle)
{
    const CVector* direction = &g_rwRotationAxes[axis];
    g_rwAxisRotateBackend = (GameRwAxisRotateBackend)(g_gameVersion == 1 ? 0x7f1fd0 : 0x7f2010);
    // Native reloads the published target into saved EBX after pushing arguments.
    // clang-format off
    __asm {
        push 1
        push angle
        push direction
        push matrix
        mov ebx,g_rwAxisRotateBackend
        call ebx
        pop ebx
        pop ebx
        pop ebx
        pop ebx
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7EB7C0; all other version values use 7EB800.
// 0x000b57e0
void __cdecl GameRotateRwQuaternion(void* quaternion, int axis, float angle, int combine)
{
    const CVector* direction = &g_rwRotationAxes[axis];
    DWORD target = g_gameVersion == 1 ? 0x7eb7c0 : 0x7eb800;
    // Native cdecl GTA bridge keeps the four argument words and EDX call target.
    // clang-format off
    __asm {
        push combine
        push angle
        push direction
        push quaternion
        mov edx,target
        call edx
        pop edx
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7F2720; all other version values use 7F2760.
// 0x000b5830
void __cdecl GameQueryRwMatrixAngle(const CMatrix* matrix, int axis, float* angle)
{
    g_rwQueryAxis = g_rwRotationAxes[axis];
    DWORD target = g_gameVersion == 1 ? 0x7f2720 : 0x7f2760;
    // Shared axis/centre/result storage and native x87 publication are retained.
    // clang-format off
    __asm {
        lea eax,g_rwQueryCenter
        push eax
        lea eax,g_rwQueryAngle
        push eax
        lea eax,g_rwQueryAxis
        push eax
        push matrix
        mov edx,target
        call edx
        pop edx
        pop edx
        pop edx
        pop edx
        fld g_rwQueryAngle
        mov eax,angle
        fstp dword ptr [eax]
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7EBA80; all other version values use 7EBAC0.
// 0x000b58a0
void __cdecl GameQueryRwQuaternionAngle(const void* quaternion, CVector* axis, float* angle)
{
    DWORD target = g_gameVersion == 1 ? 0x7eba80 : 0x7ebac0;
    // Recovered cdecl GTA call and caller word cleanup.
    // clang-format off
    __asm {
        push angle
        push axis
        push quaternion
        mov edx,target
        call edx
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7F1FD0; all other version values use 7F2010.
// 0x000b58d0
void __cdecl GameRotateRwMatrix(CMatrix* matrix, const CVector* axis, float angle)
{
    const CVector* direction = axis;
    DWORD target = g_gameVersion == 1 ? 0x7f1fd0 : 0x7f2010;
    // Native captures the axis before reusing its argument home for the target.
    // clang-format off
    __asm {
        push 1
        push angle
        push direction
        push matrix
        mov edx,target
        call edx
        pop edx
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7F1920; all other version values use 7F1960.
// 0x000b5910
void __cdecl GameOrthoNormalizeRwMatrix(CMatrix* out, const CMatrix* matrix)
{
    DWORD target = g_gameVersion == 1 ? 0x7f1920 : 0x7f1960;
    // Recovered cdecl GTA call and caller word cleanup.
    // clang-format off
    __asm {
        push matrix
        push out
        mov edx,target
        call edx
        pop edx
        pop edx
    }
    // clang-format on
}

// GTA SA virtual addresses: USA 7F22C0; all other version values use 7F2300.
// 0x000b5940
void __cdecl GameScaleRwMatrix(CMatrix* matrix, const CVector* scale)
{
    DWORD target = g_gameVersion == 1 ? 0x7f22c0 : 0x7f2300;
    // Recovered cdecl GTA call and caller word cleanup.
    // clang-format off
    __asm {
        push 1
        push scale
        push matrix
        mov edx,target
        call edx
        pop edx
        pop edx
        pop edx
    }
    // clang-format on
}

// Native x87 comparisons, arithmetic order and extended ST0 return retained.
// 0x000b5970
float GameHeadingToRadians(float heading)
{
    if (!(heading > 360.0f || heading < 0.0f))
    {
        if (heading > 180.0f)
            return -(3.1415927f - ((heading - 180.0f) * 3.1415927f) / 180.0f);
        return (heading * 3.1415927f) / 180.0f;
    }
    return 0.0f;
}

// Native inclusive0..360 gate accepts NaN; preserves branch arithmetic.
// 0x000b59e0
float GameHeadingToRadiansBounded(float heading)
{
    if (!(heading > 360.0f || heading < 0.0f))
    {
        if (heading > 180.0f)
            return (-(3.1415927f - ((heading - 180.0f) * 3.1415927f) / 180.0f)) * -1.0f;
        return ((heading * 3.1415927f) / 180.0f) * -1.0f;
    }
    return 0.0f;
}

// Native x87 intermediate precision, spill locations and input bit pattern matter.
// 0x000b5a60
float GameApproximateSqrt(float value)
{
    float x = value;
    float half = value * 0.5f;
    *(int*)&value = 0x5f3759d5 - (*(int*)&value >> 1);
    value = value * (1.5f - half * value * value);
    return x * value;
}

// 0x000b5aa0
bool Util_IsDecimal(const char* text)
{
    while (*text)
    {
        if (*text < '0' || *text > '9')
            return false;
        ++text;
    }
    return true;
}

// 0x000b5ad0
void GameDebugBindRasterResult()
{
    _asm mov eax, 0xc402d8
    _asm mov ebx, [eax]
    _asm mov g_debugRasterSource, ebx
    _asm push g_debugRasterSource
    _asm mov edx, 0x7f37c0
    _asm call edx
    _asm pop edx
    _asm mov g_debugRasterResult, eax
    if (!g_debugRasterResult)
        g_pChat->AddDebugMessage("No texture!");
    // Native live result reloads: raw GTA globals, including publication of NULL.
    *(void**)0xb4e690 = g_debugRasterResult;
    *(void**)0xb4e68c = g_debugRasterResult;
    *(void**)0xb4e47c = g_debugRasterResult;
    *(void**)0xb4e3ec = g_debugRasterResult;
    *(DWORD*)0x8a7780 = 0x40000000;
}

// 0x000b5b50
void GameDebugWriteRasterImage(void* raster, const char* filename)
{
    _asm push g_rwImageDepth
    _asm push g_rwImageHeight
    _asm push g_rwImageWidth
    _asm mov edx, 0x8026e0
    _asm call edx
    _asm mov g_rwImageScratch, eax
    _asm pop edx
    _asm pop edx
    _asm pop edx
    _asm push g_rwImageScratch
    _asm mov edx, 0x8027a0
    _asm call edx
    _asm pop edx
    _asm push raster
    _asm push g_rwImageScratch
    _asm mov edx, 0x804250
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm push filename
    _asm push g_rwImageScratch
    _asm mov edx, 0x7ce990
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm push g_rwImageScratch
    _asm mov edx, 0x802740
    _asm call edx
    _asm pop edx
}

// 0x000b5bc0
void GameDebugDumpRasterImages()
{
    _asm mov eax, 0xc402d8
    _asm mov ebx, [eax]
    _asm mov g_debugRasterSource, ebx
    // Native dereferences the first pointer BEFORE checking it for null.
    _asm mov esi, g_debugRasterSource
    _asm mov eax, [esi + 0x14]
    _asm mov g_rwImageDepth, eax
    _asm mov eax, [esi + 0x10]
    _asm mov g_rwImageHeight, eax
    _asm mov eax, [esi + 0x0c]
    _asm mov g_rwImageWidth, eax
    if (g_debugRasterSource)
    {
        GameDebugWriteRasterImage(g_debugRasterSource, g_debugRasterFirstFilename);
        g_pChat->AddDebugMessage(g_debugRasterDimensionsFormat, g_rwImageWidth, g_rwImageHeight, g_rwImageDepth);
    }
    if (g_sceneColorRaster)
    {
        _asm mov esi, g_sceneColorRaster
        _asm mov eax, [esi + 0x14]
        _asm mov g_rwImageDepth, eax
        _asm mov eax, [esi + 0x10]
        _asm mov g_rwImageHeight, eax
        _asm mov eax, [esi + 0x0c]
        _asm mov g_rwImageWidth, eax
        if (g_sceneColorRaster)
        {
            GameDebugWriteRasterImage(g_sceneColorRaster, g_debugRasterSecondFilename);
            g_pChat->AddDebugMessage(g_debugRasterDimensionsFormat, g_rwImageWidth, g_rwImageHeight, g_rwImageDepth);
        }
    }
}

// Allocate only when both raster slots are null. A partial success is retained.
// GTA SA virtual addresses: source raster slot C402D8; RwRasterCreate 7FB230.
// 0x000b5c90
void GameCreateSceneRasters()
{
    if (g_sceneColorRaster || g_sceneDepthRaster)
        return;
    // clang-format off
    __asm {
        mov eax,0xc402d8
        mov ebx,[eax]
        mov g_debugRasterSource,ebx
        mov esi,g_debugRasterSource
        mov eax,[esi+0x14]
        mov g_rwImageDepth,eax
        mov eax,[esi+0x10]
        mov g_rwImageHeight,eax
        mov eax,[esi+0xc]
        mov g_rwImageWidth,eax
        push 5
        push g_rwImageDepth
        push 1024
        push 2048
        mov edx,0x7fb230
        call edx
        mov g_sceneColorRaster,eax
        add esp,0x10
        push 1
        push g_rwImageDepth
        push 1024
        push 2048
        mov edx,0x7fb230
        call edx
        mov g_sceneDepthRaster,eax
        add esp,0x10
    }
    // clang-format on
}

// Preserve all PUSHAD registers, camera publication, call order and saved-slot
// reloads. Shared saved slots at RVAs 2ABE50/54 make this path non-reentrant.
// GTA SA virtual address C9BCC0 is written but not restored by the native body.
// 0x000b5d20
void GameRenderWithSceneRasters()
{
    void* camera;
    // clang-format off
    __asm {
        pushad
    }
    GameCreateSceneRasters();
    camera = *(void**)g_rwSceneCameraSlot;
    *(void**)0xc9bcc0 = camera;
    __asm {
        mov ebx,camera
        mov edx,[ebx+0x60]
        mov g_sceneSavedColorRaster,edx
        mov edx,[ebx+0x64]
        mov g_sceneSavedDepthRaster,edx
        mov edx,g_sceneColorRaster
        mov [ebx+0x60],edx
        mov edx,g_sceneDepthRaster
        mov [ebx+0x64],edx
        mov edx,0x734650
        call edx
        mov edx,0x53df40
        call edx
        mov edx,0x732f30
        call edx
        mov ebx,camera
        mov edx,g_sceneSavedColorRaster
        mov [ebx+0x60],edx
        mov edx,g_sceneSavedDepthRaster
        mov [ebx+0x64],edx
        popad
    }
    // clang-format on
}

// GTA SA virtual addresses: GetPad 0x0053FB70; Clear 0x00541A70.
// VC7 ABI bridge: GetPad(0), then ECX=pad and two unmodified argument words.
// 0x000b5da0
void GameClearLocalPad(DWORD first, DWORD second)
{
    // clang-format off
    __asm {
        push 0
        mov edx,0x53fb70
        call edx
        mov ecx,eax
        pop edx
        push second
        push first
        mov edx,0x541a70
        call edx
    }
    // clang-format on
}

// 0x000b5de0
void Util_SanitizeAscii(char* text)
{
    while (*text)
    {
        if ((BYTE)*text > 0x7f || (BYTE)*text < 0x20)
            *text = ' ';
        ++text;
    }
}

// 0x000b6100
int ChatPrepareMessage(char* text, int maximumLength)
{
    char buffer[2049];
    memset(buffer, 0, sizeof(buffer));
    if (text && strlen(text) < 400 && strstr(text, "~k~"))
    {
        strcpy(buffer, text);
        // clang-format off
        // GTA SA's key-token expansion routine, outside samp.dll.
        // Native GTA bridge preserves the target's register/stack convention.
        __asm lea edx, buffer
        __asm push edx
        __asm mov edx, 0x69e160
        __asm call edx
        __asm pop edx
            // clang-format on
            if ((int)strlen(buffer) <= maximumLength)
        {
            strcpy(text, buffer);
            return (int)strlen(buffer);
        }
    }
    return 0;
}

// GTA SA virtual address: 0x00745C70; no additional validation is native.
// 0x000b61d0
void GameSetVideoMode(DWORD mode)
{
    _asm mov eax, 0x745c70
    _asm push mode
    _asm call eax
    _asm pop edx
}

// 0x000b61e0
int GameGetVehicleSubtype(void* vehicle)
{
    if (!vehicle)
        return 0;
    // GTA SA vtable virtual addresses, not samp.dll addresses.
    if (*(DWORD*)vehicle == 0x871120)
        return 1;
    else if (*(DWORD*)vehicle == 0x8721a0)
        return 4;
    else if (*(DWORD*)vehicle == 0x871360)
        return 2;
    else if (*(DWORD*)vehicle == 0x871948)
        return 5;
    else if (*(DWORD*)vehicle == 0x871680)
        return 3;
    else if (*(DWORD*)vehicle == 0x871528)
        return 6;
    else if (*(DWORD*)vehicle == 0x872370)
        return 7;
    return 0;
}

// Vtable slot semantics remain unknown; do not relabel this as model type.
// Both successful lookup checks are native, including the second null guard.
// 0x000b6250
DWORD __cdecl GameQueryModelVirtual2c(int model)
{
    DWORD result = 0;
    if (!g_pGame)
        return 0;
    if (!GameGetModelInfo(model))
        return 0;
    void* info = GameGetModelInfo(model);
    if (!info)
        return 0;
    DWORD table = *(DWORD*)info;
    _asm mov edx, table
    _asm mov ecx, info
    _asm call [edx + 0x2c]
    _asm mov result, eax
    return result;
}

// Snapshot frame before atomic destruction; clump path has no frame teardown.
// 0x000b62b0
void GameRwDestroyObject(void* object)
{
    if (!object)
        return;
    BYTE type = *(BYTE*)object;
    if (type == 1)
    {
        void* frame = ((RwObject*)object)->parent;
        GameRwDestroyAtomic(object);
        if (frame)
            GameRwDestroyFrame(frame);
    }
    else if (type == 2)
        GameRwDestroyClump(object);
}

// Native callback is cdecl, unchecked, and its return value is ignored.
// 0x000b62f0
BOOL __stdcall GameRwRenderAtomic(void* object)
{
    if (!object || *(BYTE*)object != 1)
        return FALSE;
    void* callback = GameRwQueryAtomic48(object);
    // clang-format off
    __asm {
        push object
        mov ebx,callback
        call ebx
        pop ebx
    }
    // clang-format on
    return TRUE;
}

// Dispatch opaque backend tags1/2 only; native entry pops its one argument.
// 0x000b6330
void __stdcall GameRwRenderObject(void* object)
{
    if (!object)
        return;
    BYTE type = *(BYTE*)object;
    if (type == 1)
        GameRwRenderAtomic(object);
    else if (type == 2)
        GameRwRenderClump(object);
}

// 0x000b6360
float __cdecl GameGetModelCollisionRadius(int model)
{
    if (!GameGetModelInfo(model))
        return 0.0f;
    GtaCollisionModel* collision = (GtaCollisionModel*)GameGetModelCollision(model);
    if (!collision)
        return 0.0f;
    return collision->sphereRadius;
}

// Preserve the second lookup: its result is deliberately not null-checked again.
// 0x000b63b0
float __cdecl GameSetModelCollisionRadius(int model, float radius)
{
    if (!GameGetModelInfo(model))
        return 0.0f;
    GtaCollisionModel* collision = (GtaCollisionModel*)GameGetModelCollision(model);
    if (!collision)
        return 0.0f;
    collision->sphereRadius = radius;
    return radius;
}

// Publish one raw DWORD at a time, preserving alias order and NaN payload bits.
// 0x000b6410
BOOL __cdecl GameGetModelCollisionCentre(int model, CVector* centre)
{
    if (!GameGetModelInfo(model))
        return FALSE;
    GtaCollisionModel* collision = (GtaCollisionModel*)GameGetModelCollision(model);
    if (!collision)
        return FALSE;
    centre->x = collision->sphereCentre.x;
    centre->y = collision->sphereCentre.y;
    centre->z = collision->sphereCentre.z;
    return TRUE;
}

// Native exposes only AL; no meaning is assigned to individual flag bits.
// 0x000b6470
// Not called.
// Reads past the "info" parameter itself, not the model info it points to.
WORD GameGetModelInfoFlags(void* info)
{
    if (!info)
        return 0;
    WORD flags = 0;
    // clang-format off
    __asm {
        lea edx, info
        xor eax, eax
        mov ax, [edx+0x12]
        mov flags, ax
    }
    // clang-format on
    return flags;
}

// 0x000b64a0
BYTE __stdcall GameGetModelFlagsByte(int model)
{
    GtaModelInfo* info = (GtaModelInfo*)GameGetModelInfo(model);
    BYTE flags = 0;
    if (info)
        flags = *(BYTE*)&info->flags;
    return flags;
}

// Native exposes AX; this reads the full overlapping two-byte field.
// 0x000b64c0
WORD __stdcall GameGetModelFlagsWord(int model)
{
    GtaModelInfo* info = (GtaModelInfo*)GameGetModelInfo(model);
    WORD flags = 0;
    if (info)
        flags = info->flags;
    return flags;
}

// VC7 cannot express a free-function __thiscall pointer. These thin native
// adapters set ECX and keep the backend callee-pop and raw AL return intact.

// GTA SA virtual address: 0x0073FB10.
// 0x000b64e0
bool __stdcall GameWeaponFireInstantHit(void* weapon, void* shooter, const CVector* origin, const CVector* muzzle, void* victim, const CVector* target,
                                        const CVector* driveBy, DWORD crossHair, DWORD effects)
{
    // clang-format off
    __asm {
        push effects
        push crossHair
        push driveBy
        push target
        push victim
        push muzzle
        push origin
        push shooter
        mov ecx,weapon
        mov edx,0x73fb10
        call edx
    }
    // clang-format on
}

// GTA SA virtual address: 0x0073AAC0.
// 0x000b6510
bool __stdcall GameWeaponFireSniper(void* weapon, void* shooter)
{
    // clang-format off
    __asm {
        push 0
        push 0
        push shooter
        mov ecx,weapon
        mov edx,0x73aac0
        call edx
    }
    // clang-format on
}

// 0x000b6530
bool __stdcall GameEntityCollisionQueryDirect(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity)
{
    return g_entityCollisionBackend(first, second, entity);
}

// 0x000b6550
bool __stdcall GameEntityCollisionQueryScoped(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity)
{
    g_entityCollisionSavedContext = *g_entityCollisionContextSlot;
    *g_entityCollisionContextSlot = g_entityCollisionScratch;
    g_entityCollisionResult = g_entityCollisionBackend(first, second, entity);
    *g_entityCollisionContextSlot = g_entityCollisionSavedContext;
    return g_entityCollisionResult;
}

// GTA SA virtual address: 0x00411E70; exactly two cdecl arguments.
// 0x000b65a0
BOOL GameTestCollisionSpheres(const GameCollisionSphere* first, const GameCollisionSphere* second)
{
    BOOL result = FALSE;
    _asm push second
    _asm push first
    _asm mov edx, 0x411e70
    _asm call edx
    _asm mov result, eax
    _asm pop edx
    _asm pop edx
    return result;
}

// 0x000b65d0
BYTE __stdcall GameTestEntityLineSphere(const CVector* origin, const CVector* end, void* backend, const CVector* centre, float scale, BYTE cameraCheck)
{
    if (!backend || !((GtaEntity*)backend)->matrix)
        return false;
    struct Sphere
    {
        CVector centre;
        float radius;
    };
    // Collision sphere with its surface bytes (0x14).
    struct ColSphere
    {
        CVector centre;
        float radius;
        BYTE surface[4];
    };
    float line[8];
    float* linePointer = line;
    memset(line, 0, sizeof(line));
    int index = ((GtaEntity*)backend)->model;
    void* model = GameGetModelInfo(index);
    GtaCollisionModel* collision = 0;
    // clang-format off
    __asm {
        mov eax,model
        mov edx,[eax+0x14]
        mov collision,edx
    }
    // clang-format on
    if (!collision)
        return false;
    if (cameraCheck)
    {
        float radius = collision->sphereRadius;
        {
            Sphere cameraSphere;
            cameraSphere.centre.x = centre->x;
            cameraSphere.centre.y = centre->y;
            cameraSphere.centre.z = centre->z;
            cameraSphere.radius = radius;
            if (!GameCameraSphereQuery(&cameraSphere))
                return false;
        }
    }
    line[0] = origin->x - centre->x;
    ColSphere sphere;
    sphere.centre.x = 0;
    sphere.centre.y = 0;
    sphere.centre.z = 0;
    ColSphere* spherePointer = &sphere;
    line[1] = origin->y - centre->y;
    line[2] = origin->z - centre->z;
    line[4] = end->x - centre->x;
    line[5] = end->y - centre->y;
    line[6] = end->z - centre->z;
    float radius = collision->sphereRadius;
    if (radius < 0.5f)
        radius = 0.5f;
    if (radius < 1.0f)
        radius *= 1.5f;
    sphere.radius = radius * scale;
    // clang-format off
    __asm {
        push spherePointer
        push linePointer
        mov edx,0x417470
        call edx
        pop edx
        pop edx
        mov g_gameLineSphereResult,al
    }
    // clang-format on
    return g_gameLineSphereResult;
}

// Raw GTA backend, sequential position publication and live matrix reloads.
// 0x000b6720
void GameGetBackendPositionAndHeading(void* entity, CVector* position, float* heading)
{
    GtaEntity* object = (GtaEntity*)entity;
    if (object->matrix)
    {
        position->x = object->matrix->position.x;
        position->y = object->matrix->position.y;
        position->z = object->matrix->position.z;
        float angle = (float)atan2(-object->matrix->up.x, object->matrix->up.y) * g_entityRadiansToDegrees;
        if (angle < 0.0f)
            angle += g_anglePeriod;
        else if (angle >= g_anglePeriod)
            angle -= g_anglePeriod;
        *heading = angle;
    }
    else
    {
        position->x = object->position.x;
        position->y = object->position.y;
        position->z = object->position.z;
        *heading = object->heading;
    }
}

// 0x000b67b0
BOOL GameCopyBackendBoneMatrix(void* entity, CMatrix* out, int bone)
{
    if (!entity)
        return FALSE;
    if (*(DWORD*)entity == 0x863c40)
        return FALSE;
    if (!((GtaEntity*)entity)->rwObject)
        return FALSE;
    DWORD* clump = ((GtaEntity*)entity)->rwObject;
    DWORD hierarchy = 0;
    CMatrix* matrices;
    int index;
    // GTA SA virtual addresses: the hierarchy of a clump, the index of a bone.
    DWORD getHierarchy, getIndex;
    if (g_gameVersion == 1)
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51a0;
    }
    else
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51e0;
    }
    _asm push clump
    _asm mov edx, getHierarchy
    _asm call edx
    _asm pop edx
    _asm mov hierarchy, eax
    _asm push bone
    _asm push hierarchy
    _asm mov edx, getIndex
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm mov index, eax
    _asm mov eax, hierarchy
    _asm mov edx, [eax + 8]
    _asm mov matrices, edx
    matrices = &matrices[index];
    memcpy(out, matrices, sizeof(CMatrix));
    return TRUE;
}

// 0x000b6850
void* __cdecl GameCreateCollisionModel()
{
    void* collision = 0;
    // GTA SA virtual addresses: the allocator and the CColModel constructor.
    _asm push 0x30
    _asm mov edx, 0x40fc30
    _asm call edx
    _asm mov collision, eax
    _asm pop edx
    _asm mov ecx, eax
    _asm mov edx, 0x40fb60
    _asm call edx
    return collision;
}

// 0x000b6880
BOOL __cdecl GameLoadCollisionData(const void* data, DWORD available, void* collision)
{
    // The block starts with a 0x20-byte header: a tag, the size after the first 8 bytes, a name and a model id.
    DWORD size = *((const DWORD*)data + 1);
    if (size > available)
        return FALSE;
    size -= 0x18;
    if (size)
        available = size;
    else
        available = 0;
    data = (const BYTE*)data + 0x20;
    // GTA SA's cdecl collision loader; its result is ignored.
    _asm push 0
    _asm push collision
    _asm push available
    _asm push data
    _asm mov edx, 0x537ce0
    _asm call edx
    _asm pop edx
    _asm pop edx
    _asm pop edx
    _asm pop edx
    return TRUE;
}

// 0x000b6900
CVector* __stdcall GameBuildAimUpVector(const CVector* direction, CVector* up)
{
    double angle = atan2(direction->x, direction->y) - g_aimVectorHalfPi;
    CVector side;
    side.x = (float)sin(angle);
    side.y = (float)cos(angle);
    side.z = 0.0f;
    GameVectorCrossProductLocal(up, direction, &side);
    return up;
}

// Retain the unrounded x87 threshold test and native argument cleanup.
// 0x000b6950
BOOL __stdcall GameIsVehicleInStreamingArea(void* vehicle)
{
    g_gameLocalPedMatrix = (*(GtaPed**)0xb7cd98)->matrix;
    g_gameVehicleMatrix = ((GtaVehicle*)vehicle)->matrix;
    if (!g_gameLocalPedMatrix || !g_gameVehicleMatrix)
        return FALSE;
    g_gameVehicleDistanceSquared = GameSquaredDistance2D(g_gameLocalPedMatrix->position.x, g_gameLocalPedMatrix->position.y, g_gameVehicleMatrix->position.x, g_gameVehicleMatrix->position.y);
    if (g_gameVehicleDistanceSquared <= g_gameStreamingDistanceSquared)
    {
        CVector* position = &g_gameVehicleMatrix->position;
        BYTE result = 0;
        // clang-format off
        __asm {
            push 0
            push position
            mov edx,0x410ce0
            call edx
            mov result,al
            pop edx
            pop edx
        }
        // clang-format on
        if (result)
            return TRUE;
    }
    return FALSE;
}

// Half cross-product and half(1+dot), then normalization; no opposite fallback.
// 0x000b69f0
void GameQuaternionFromVectorsHalf(GameQuaternion* out, const CVector* from, const CVector* to)
{
    CVector cross;
    cross.x = (from->y * to->z) - (from->z * to->y);
    cross.y = (from->z * to->x) - (from->x * to->z);
    cross.z = (from->x * to->y) - (from->y * to->x);
    float dot = from->x * to->x + from->y * to->y + from->z * to->z;
    out->x = cross.x * 0.5f;
    out->y = cross.y * 0.5f;
    out->z = cross.z * 0.5f;
    out->w = (dot + 1.0f) * 0.5f;
    GameQuaternionNormalize(out);
}

// 0x000b6a80
void GameQuaternionToMatrixComponents(const GameQuaternion* quaternion, CMatrix* matrix)
{
    GameQuaternionComponentsToMatrix(quaternion->w, quaternion->x, quaternion->y, quaternion->z, &matrix->right.x, &matrix->right.y, &matrix->right.z, &matrix->up.x, &matrix->up.y,
                                     &matrix->up.z, &matrix->at.x, &matrix->at.y, &matrix->at.z);
}

// The 2d effects a model file can carry: lamps, and the ends of an escalator.
enum GtaEffectType
{
    GTA_EFFECT_LIGHT = 0,
    GTA_EFFECT_ESCALATOR = 10
};
#pragma pack(push, 1)
struct GtaLightEffect
{
    StreamVector position;
    DWORD type;
    DWORD color;
    float coronaFarClip;
    float pointLightRange;
    float coronaSize;
    float shadowSize;
    WORD flags;
    BYTE coronaFlashType;
    BYTE coronaReflection;
    BYTE coronaFlareType;
    BYTE shadowColorMultiplier;
    BYTE shadowDistance;
    BYTE offsetX, offsetY, offsetZ;
    BYTE unknown2e[2];
    void* coronaTexture;
    void* shadowTexture;
};
struct GtaEscalatorEffect
{
    StreamVector position;
    DWORD type;
    StreamVector bottom, top, end;
    BYTE direction;
};
#pragma pack(pop)

// 0x000b6ad0
void GameParseStreamData(const void* data, DWORD length, void* destination)
{
    CModelFileStream* reader = new CModelFileStream((BYTE*)data, length);
    DWORD selected = 0;
    DWORD count = reader->ReadInt();
    if (count == 0 || count > 128)
    {
        delete reader;
        return;
    }
    for (DWORD i = count; i; i--)
    {
        if (reader->HasEnded())
            break;
        BYTE position[12];
        reader->Read(position, 12);
        DWORD type = reader->ReadInt();
        DWORD size = reader->ReadInt();
        if (type == GTA_EFFECT_LIGHT)
        {
            if (size == 80 || size == 76)
                ++selected;
        }
        else if (type == GTA_EFFECT_ESCALATOR && size == 40)
            ++selected;
        reader->Skip(size);
    }
    if (!selected)
        return; // Native leaks the reader on this path; preserve it.
    BYTE* result = (BYTE*)calloc(1, selected * 64 + 4);
    *(DWORD*)result = selected;
    BYTE* start = result + 4;
    DWORD written = 0;
    reader->Reset();
    reader->ReadInt();
    do
    {
        if (reader->HasEnded())
            break;
        StreamVector position;
        reader->Read(&position, 12);
        DWORD type = reader->ReadInt();
        DWORD size = reader->ReadInt();
        if (type == GTA_EFFECT_LIGHT && (size == 80 || size == 76))
        {
            GtaLightEffect effect;
            memset(&effect, 0, sizeof(effect));
            effect.position = position;
            effect.type = GTA_EFFECT_LIGHT;
            effect.color = reader->ReadInt();
            effect.coronaFarClip = reader->ReadFloat();
            effect.pointLightRange = reader->ReadFloat();
            effect.coronaSize = reader->ReadFloat();
            effect.shadowSize = reader->ReadFloat();
            effect.coronaFlashType = reader->ReadByte();
            effect.coronaReflection = reader->ReadByte();
            effect.coronaFlareType = reader->ReadByte();
            effect.shadowColorMultiplier = reader->ReadByte();
            BYTE low = reader->ReadByte();
            char first[65];
            memset(first, 0, sizeof(first));
            char second[65];
            memset(second, 0, sizeof(second));
            reader->Read(first, 24);
            reader->Read(second, 24);
            effect.shadowDistance = reader->ReadByte();
            BYTE high = reader->ReadByte();
            effect.flags = (high << 8) + low;
            if (size == 80)
            {
                effect.offsetX = reader->ReadByte();
                effect.offsetY = reader->ReadByte();
                effect.offsetZ = reader->ReadByte();
                reader->ReadByte();
                reader->ReadByte();
            }
            else
            {
                effect.offsetX = 0;
                effect.offsetY = 0;
                effect.offsetZ = 100;
                reader->ReadByte();
            }
            if (strlen(first))
                effect.coronaTexture = GameLoadDictionaryTexture("particle", first);
            if (strlen(second))
                effect.shadowTexture = GameLoadDictionaryTexture("particle", second);
            memcpy(start + written * 64, &effect, sizeof(effect));
            ++written;
        }
        else if (type == GTA_EFFECT_ESCALATOR && size == 40)
        {
            GtaEscalatorEffect effect;
            memset(&effect, 0, sizeof(effect));
            effect.position = position;
            effect.type = GTA_EFFECT_ESCALATOR;
            reader->Read(&effect.bottom, 12);
            reader->Read(&effect.top, 12);
            reader->Read(&effect.end, 12);
            effect.direction = (BYTE)reader->ReadInt();
            memcpy(start + written * 64, &effect, sizeof(effect));
            ++written;
        }
        else
            reader->Skip(size);
    }
    while (written != selected);
    if (written > 0)
    {
        *(DWORD*)result = written;
        *(void**)((BYTE*)destination + 0x78) = result;
    }
    else
        free(result);
    delete reader;
}
