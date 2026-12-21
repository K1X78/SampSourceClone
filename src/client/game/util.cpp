#include "game/modelfile.h"
#include "main.h"
#include "chatwindow.h"
#include "NetworkTypes.h"
#include "game/quaternion.h"
#include "game/hooks.h"
GameRwPointTransformBackend g_rwPointTransformBackend = (GameRwPointTransformBackend)0x007EDD90;
// 0x001553d8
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
// 0x0011e3a0
extern __declspec(selectany) const double g_aimVectorHalfPi = 1.5707963705062866;
// 0x001181ac
extern __declspec(selectany) const float g_objectMutationStep = 0.1f;
// 0x001181c4
extern __declspec(selectany) const float g_objectRotationFactor = 10.0f;
// 0x0011f578
extern __declspec(selectany) const float g_angleUpperBound = 180.0f;
// 0x0011f574
extern __declspec(selectany) const float g_angleLowerBound = -180.0f;
// 0x001181b4
extern __declspec(selectany) const float g_anglePeriod = 360.0f;
// 0x001179b0
extern __declspec(selectany) const float g_objectScaleLowerBound = 0.0f;
// 0x002aae14
__declspec(selectany) float g_rwQueryAngle;
// 0x0011f58c
extern __declspec(selectany) const float g_headingInverseHalfTurn = 0.0055555556900799274f;
// 0x0011f590
extern __declspec(selectany) const float g_headingPi = 3.1415927410125732f;
// 0x002a9d98
__declspec(selectany) int g_rwImageDepth;
// 0x002a9d9c
__declspec(selectany) int g_rwImageWidth;
// 0x002a9a40
__declspec(selectany) int g_rwImageHeight;
// 0x002aae10
__declspec(selectany) void* g_rwImageScratch;
// Shared scratch views only; no independent global storage is introduced.
// RVAs 2ABE40, 2ABE48 and 2ABE4C.
#define SCENE_SOURCE_RASTER (*(void**)(g_entityCollisionScratch + 0x1028))
#define SCENE_COLOR_RASTER (*(void**)(g_entityCollisionScratch + 0x1030))
#define SCENE_DEPTH_RASTER (*(void**)(g_entityCollisionScratch + 0x1034))
// 0x002aae18
// Official size; the raster pointers read at +0x1028..+0x103c are the
// globals that follow it (g_debugRasterSource at 0x2abe40 and on).
__declspec(selectany) BYTE g_entityCollisionScratch[0x1028];
// CRT helper consumes and returns ST0, not a C stack argument.
// 0x000fce60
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
// 0x0011f56c
extern __declspec(selectany) const char g_taskNoneName[5] = "None";
// The raster snapshot (image, width, height, depth) is the scene raster
// state of game/util.cpp: g_rwImageScratch, g_rwImageWidth, g_rwImageHeight,
// g_rwImageDepth.
// 0x002abe40
__declspec(selectany) void* g_debugRasterSource;
// 0x002abe44
__declspec(selectany) void* g_debugRasterResult;
// 0x002abe48
__declspec(selectany) void* g_debugRasterAlternate;
// 0x0011f5cc
extern __declspec(selectany) const char g_debugRasterFirstFilename[] = "Raster1.bmp";
// 0x0011f5a0
extern __declspec(selectany) const char g_debugRasterSecondFilename[] = "Raster2.bmp";
// 0x0011f5ac
extern __declspec(selectany) const char g_debugRasterDimensionsFormat[] = "Width %u Height: %u Depth: %u";
// 0x002abe5c
__declspec(selectany) void* g_entityCollisionSavedContext;
// 0x002abe60
__declspec(selectany) BYTE g_entityCollisionResult;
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
// 0x0011f5dc
extern __declspec(selectany) const float g_gameStreamingDistanceSquared = 40000.0f;
// 0x002a9a50
__declspec(selectany) DWORD g_gamePlayerFlags[210];
// 0x002a9da8
__declspec(selectany) void* g_gamePlayerPeds[210];
// 0x002aa0f0
__declspec(selectany) BYTE g_gamePlayerControllerState[210][16];
// 0x001181a8
extern __declspec(selectany) const float g_quaternionMatrixTwo = 2.0f;
// 0x0011d7c8
extern __declspec(selectany) const float g_quaternionEulerNegativeTwo = -2.0f;
// Selected static CRT helper, not a recovered SA-MP implementation.
// 0x000fd048
extern "C" double __cdecl _copysign(double magnitude, double sign);
// 0x0011f588
extern __declspec(selectany) const float g_quaternionOppositeThreshold = 0.0001f;
#include "chat_colour.cpp"


// 0x000b3480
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

// 0x000b34a0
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

// 0x000b34c0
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
// 0x000b34f0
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

// 0x000b3500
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

// 0x000b3510
void GameTxdPush()
{
    // clang-format off
    __asm {
        mov edx,0x7316a0
        call edx
    }
    // clang-format on
}

// 0x000b3520
void GameTxdPop()
{
    // clang-format off
    __asm {
        mov edx,0x7316b0
        call edx
    }
    // clang-format on
}

// 0x000b3530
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

// 0x000b3540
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

// 0x000b3560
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
// 0x000b3580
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

// 0x000b35b0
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

// 0x000b35d0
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

// 0x000b35f0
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

// 0x000b3620
float GameAsin(float value)
{
    float r = (float)asin((double)value);
    return r;
}

// GTA SA virtual address: 0x0056BA00. Native is a transparent tail bridge:
// preserve caller argument copies and the am_backend's raw AL return.
// 0x000b3710
__declspec(naked) BYTE GameProcessLineOfSightRaw(const CVector* origin, const CVector* target, void* colPoint, void** entity, DWORD buildings, DWORD vehicles, DWORD peds,
                                                 DWORD objects, DWORD dummies, DWORD seeThrough, DWORD cameraIgnore, DWORD shootThrough)
{
    // clang-format off
    __asm {
        mov eax,0x56ba00
        jmp eax
    }
    // clang-format on
}

// 0x000b3720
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

// 0x000b3740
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

// 0x000b3760
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void OfficialUnused_000b3760()
{
}

// 0x000b3770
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
// 0x000b37a0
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

// 0x000b37d0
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
// 0x000b3800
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

// 0x000b3830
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

// 0x000b3860
void* __stdcall GameFindLocalPed()
{
    return *(void**)0xb7cd98;
}

// GTA SA virtual pool-pointer address: 0x00B74498.
// 0x000b3870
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
// 0x000b3890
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
// 0x000b38b0
void* GamePoolObjectGetArray()
{
    void* objects;
    _asm mov eax, 0xb7449c
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov objects, eax
    return objects;
}

// 0x000b38d0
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

// 0x000b3900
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

// Native scans exactly 3100 records of 412 bytes, independent of pool metadata.
// Preserve the signed model-word comparison and the 863C40 vtable exclusion.
// GTA SA virtual address: object-pool pointer B7449C.
// 0x000b3930
bool GamePoolHasObjectModel(int model)
{
    DWORD address;
    _asm mov eax, 0xb7449c
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov address, eax
    BYTE* cursor = (BYTE*)address;
    for (int index = 0; index != 3100; ++index, cursor += 0x19c)
    {
        if (cursor && *(DWORD*)cursor && *(DWORD*)cursor != 0x863c40 && *(short*)(cursor + 0x22) == model)
            return true;
    }
    return false;
}

// GTA SA virtual address: 0x00403EC0; ECX is the opaque GTA entity.
// Native forwards the complete argument word; am_backend reads its low model WORD.
// 0x000b3990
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

// 0x000b39b0
BOOL __stdcall GameHasModelInfo(int model)
{
    return GameGetModelInfo(model) != 0;
}

// 0x000b39d0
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

// 0x000b3a00
DWORD __stdcall GameCountUnusedModelSlots()
{
    DWORD count = 0;
    // GTA SA virtual addresses: native model slots1000..19999.
    for (DWORD address = 0xa9c068; address != 0xaae948; address += 4)
        if (!*(DWORD*)address)
            ++count;
    return count;
}

// 0x000b3a20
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

// 0x000b3c50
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

// 0x000b3ca0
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
// 0x000b3cf0
const char* GameGetTaskName(void* task)
{
    (void)task;
    return g_taskNoneName;
}

// 0x000b3d00
DWORD __cdecl GameReadPedModelTable28(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    // GTA SA virtual address: observed model-info first-word identity0x0085bdc0.
    if (!info)
        return 0;
    if (*(DWORD*)info != 0x85bdc0)
        return 0;
    // Keep the second lookup and native extra pointer indirection unchecked.
    BYTE* table = *(BYTE**)GameGetModelInfo(model);
    return *(DWORD*)(table + 0x28);
}

// 0x000b3d40
DWORD __cdecl GameReadPedModelTable2c(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    // GTA SA virtual address: observed model-info first-word identity0x0085bdc0.
    if (!info)
        return 0;
    if (*(DWORD*)info != 0x85bdc0)
        return 0;
    // Keep the second lookup and native extra pointer indirection unchecked.
    BYTE* table = *(BYTE**)GameGetModelInfo(model);
    return *(DWORD*)(table + 0x2c);
}

// 0x000b3d80
DWORD __cdecl GameReadPedModelTable24(int model)
{
    if (model < 0)
        return 0;
    if (model > 30000)
        return 0;
    void* info = GameGetModelInfo(model);
    // GTA SA virtual address: observed model-info first-word identity0x0085bdc0.
    if (!info)
        return 0;
    if (*(DWORD*)info != 0x85bdc0)
        return 0;
    // Keep the second lookup and native extra pointer indirection unchecked.
    BYTE* table = *(BYTE**)GameGetModelInfo(model);
    return *(DWORD*)(table + 0x24);
}

// 0x000b3dc0
BOOL __stdcall GameIsBackendOnScreen(void* backend)
{
    int result = 0;
    _asm mov ecx, backend
    _asm mov edx, 0x534540
    _asm call edx
    _asm mov result, eax
    return result != 0;
}

// 0x000b3df0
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

// 0x000b3e40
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
// 0x000b3eb0
void __stdcall GameRemoveDriverByState598(void* vehicle)
{
    if (!vehicle)
        return;
    void* driver = *(void**)((BYTE*)vehicle + 0x460);
    if (!driver)
        return;
    DWORD state = *(DWORD*)((BYTE*)driver + 0x598);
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
    *(void**)((BYTE*)vehicle + 0x460) = 0;
}

// 0x000b3f00
void GameInitializePlayerPedTables()
{
    memset(g_gamePlayerPeds, 0, sizeof(g_gamePlayerPeds));
    memset(g_gamePlayerControllerState, 0, sizeof(g_gamePlayerControllerState));
}

// 0x000b3f20
void __stdcall GameAssignPlayerPed(BYTE player, void* ped)
{
    g_gamePlayerPeds[player] = ped;
    memset(g_gamePlayerControllerState[player], 0, 16);
}

// Native byte index is unchecked;210..255 reaches the adjacent controller state.
// 0x000b3f50
void* __stdcall GameGetPlayerPedUnchecked(BYTE player)
{
    return g_gamePlayerPeds[player];
}

// 0x000b3f60
BYTE __stdcall GameFindPlayerPedIndex(void* ped)
{
    for (BYTE player = 0; player != 210; ++player)
        if (g_gamePlayerPeds[player] == ped)
            return player;
    return 0;
}

// 0x000b3f90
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

// 0x000b3fd0
BYTE* __stdcall GameGetPlayerControlFlags(BYTE player)
{
    return player < 210 ? g_gamePlayerControllerState[player] : 0;
}

// 0x000b3ff0
BYTE __stdcall GameFindPlayerIndexByClump(void* clump)
{
    BYTE player = 0;
    do
    {
        void* ped = g_gamePlayerPeds[player];
        if (ped)
        {
            void* object = *(void**)((BYTE*)ped + 0x18);
            if (object && object == clump)
                return player;
        }
        ++player;
    }
    while (player != 210);
    return 0;
}

// 0x000b4030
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

// 0x000b4080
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
// 0x000b40b0
DWORD __stdcall GameGetPlayerFlagsUnchecked(BYTE player)
{
    return g_gamePlayerFlags[player];
}

// 0x000b40c0
void __stdcall GameSetPlayerFlag(BYTE player, DWORD value)
{
    g_gamePlayerFlags[player] = value;
}

// 0x000b40e0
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
// 0x000b4120
DWORD __stdcall GameReadBackendDword(const void* am_backend)
{
    return *(const DWORD*)am_backend;
}

// 0x000b4130
void __stdcall GameReplaceBackendVtable85BBF0(void* entity)
{
    // GTA SA virtual addresses: source and replacement vtables.
    if (entity && *(DWORD*)entity == 0x85bbf0)
        *(DWORD*)entity = 0x85bd30;
}

// These helpers receive an existing backend model-info pointer, not a model ID.
// 0x000b4150
void __stdcall GameSetModelDrawDistance(void* info, float distance)
{
    *(float*)((BYTE*)info + 0x18) = distance;
}

// 0x000b4160
float __stdcall GameGetModelDrawDistance(const void* info)
{
    return *(const float*)((const BYTE*)info + 0x18);
}

// 0x000b4170
BOOL __stdcall GameModelQueryB4170(int model)
{
    void* info = GameGetModelInfo(model);
    return info && (*(DWORD*)info + 0x14u) != 0;
}

// 0x000b41a0
DWORD __stdcall GameGetModelData1c(int model)
{
    void* info = GameGetModelInfo(model);
    DWORD clump = 0;
    _asm mov eax, info
    _asm mov edx, [eax + 0x1c]
    _asm mov clump, edx
    return clump;
}

// 0x000b41d0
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
// 0x000b4200
void __stdcall GameSetModelRenderObjectCall3c(int model, void* object)
{
    BYTE* info = (BYTE*)GameGetModelInfo(model);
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
// 0x000b4230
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

// 0x000b4260
void __stdcall GameSetModelTxd(int model, int index)
{
    void* info = GameGetModelInfo(model);
    _asm mov edx, info
    _asm mov eax, index
    _asm mov [edx + 0x0a], ax
}

// Native zero-extends the WORD, including FFFF -> 65535; lookup failure -> -1.
// 0x000b4280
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

// 0x000b42c0
void GameWriteGlobal9689E0(DWORD value)
{
    // GTA SA virtual address; semantic meaning of this raw DWORD is unresolved.
    *(DWORD*)0x9689e0 = value;
}

// No null check is present in either of the following native entries.
// 0x000b42d0
void* __stdcall GameGetModelCollision(int model)
{
    void* info = GameGetModelInfo(model);
    void* collision = 0;
    _asm mov eax, info
    _asm mov edx, [eax + 0x14]
    _asm mov collision, edx
    return collision;
}

// 0x000b4300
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

// 0x000b4330
void __stdcall GameSetModelField8(int model, WORD value)
{
    void* info = GameGetModelInfo(model);
    if (!info)
        return;
    _asm mov edx, info
    _asm mov bx, value
    _asm mov [edx + 8], bx
}

// 0x000b4360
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
        if (entity && model == *(short*)(entity + 0x22))
        {
            temporary.m_pGameEntity = (void*)entity;
            temporary.Remove();
            temporary.SetModelIndex(replacement);
        }
    }
}

// GTA SA virtual address: 0x00410CE0; exact query semantics remain unresolved.
// Native forwards the input pointer plus a literal zero and returns raw AL.
// 0x000b43f0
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

// 0x000b4410
BOOL __stdcall GameIsTrainVehicle(void* vehicle)
{
    if (vehicle)
    {
        g_gameVehicleModel = *(short*)((BYTE*)vehicle + 0x22);
        if (g_gameVehicleModel == 0x21a || g_gameVehicleModel == 0x23a || g_gameVehicleModel == 0x219 || g_gameVehicleModel == 0x239 || g_gameVehicleModel == 0x1c1)
            return TRUE;
    }
    return FALSE;
}

// 0x000b4460
BOOL __stdcall GameHasOccupiedLinkedVehicle(void* vehicle)
{
    if (!vehicle)
        return FALSE;
    BYTE* linked = *(BYTE**)((BYTE*)vehicle + 0x4c4);
    if (!linked)
        return FALSE;
    g_gameLinkedVehicle = (DWORD)linked;
    BYTE* driver = *(BYTE**)(linked + 0x460);
    return driver && (*(DWORD*)(driver + 0x46c) & 0x100) ? TRUE : FALSE;
}

// Returns the unspilled extended difference.
// 0x000b44a0
float GameSubtractFloats(float first, float second)
{
    return first - second;
}

// Native 0.2x name retained; result stays extended in x87 ST0.
// 0x000b44b0
float FloatOffset(float first, float second)
{
    if (first >= second)
        return first - second;
    return second - first;
}

// 0x000b44e0
__declspec(naked) float __cdecl GameNormalizeAngle(float angle)
{
    // clang-format off
    // Explicit x87 preserves the native extended ST0 result and unordered comparisons.
    __asm {
        fld dword ptr [esp+4]
        fcom g_angleUpperBound
        fnstsw ax
        test ah,41h
        jnz lower
        fsub g_anglePeriod
    lower:
        fcom g_angleLowerBound
        fnstsw ax
        test ah,5
        jp done
        fadd g_anglePeriod
    done:
        ret
    }
    // clang-format on
}

// dy squared plus dx squared, no intermediate float spill.
// 0x000b4510
float __stdcall GameSquaredDistance2D(float x, float y, float otherX, float otherY)
{
    return (y - otherY) * (y - otherY) + (x - otherX) * (x - otherX);
}

// Square root of dy squared plus dx squared.
// 0x000b4540
float __stdcall GameDistance2D(float x, float y, float otherX, float otherY)
{
    return (float)sqrt((y - otherY) * (y - otherY) + (x - otherX) * (x - otherX));
}

// Native ST0 returns an unspilled x87 result. Order is dz^2 + dy^2 + dx^2;
// reassociation or a float temporary changes radius-boundary comparisons.
// 0x000b4570
__declspec(naked) float __stdcall GameDistanceBetweenPoints(float x, float y, float z, float otherX, float otherY, float otherZ)
{
    // clang-format off
    __asm {
        fld dword ptr [esp+4]
        fsub dword ptr [esp+16]
        fld dword ptr [esp+8]
        fsub dword ptr [esp+20]
        fld dword ptr [esp+12]
        fsub dword ptr [esp+24]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st(0)
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        ret 24
    }
    // clang-format on
}

// dz squared plus dy squared then dx squared.
// 0x000b45b0
__declspec(naked) float __stdcall GameSquaredDistance3D(float x, float y, float z, float otherX, float otherY, float otherZ)
{
    // clang-format off
    __asm {
        fld dword ptr [esp + 4]
        fsub dword ptr [esp + 0x10]
        fld dword ptr [esp + 8]
        fsub dword ptr [esp + 0x14]
        fld dword ptr [esp + 0xc]
        fsub dword ptr [esp + 0x18]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st
        fstp st(3)
        fstp st(0)
        fstp st(0)
        ret 0x18
    }
    // clang-format on
}

// dx squared plus dy squared then dz squared; RET8.
// 0x000b45f0
__declspec(naked) float __stdcall GameSquaredDistanceVectors(const CVector* first, const CVector* second)
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [esp + 8]
        fld dword ptr [eax + 8]
        fsub dword ptr [ecx + 8]
        fld dword ptr [eax + 4]
        fsub dword ptr [ecx + 4]
        fld dword ptr [eax]
        fsub dword ptr [ecx]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st
        fstp st(3)
        fstp st(0)
        fstp st(0)
        ret 8
    }
    // clang-format on
}

// GTA SA virtual address: 0x0059C910, ECX receives the vector.
// 0x000b4630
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
// 0x000b4640
float GameVectorLengthSquared(const CVector* vector)
{
    return D3DXVec3LengthSq((const D3DXVECTOR3*)vector);
}

// Inclusive signed unit bounds for all components; unordered values rejected.
// 0x000b4670
bool GameIsVectorWithinUnitBounds(const CVector* vector)
{
    if (vector->x <= 1.0f && vector->x >= -1.0f && vector->y <= 1.0f && vector->y >= -1.0f && vector->z <= 1.0f && vector->z >= -1.0f)
        return true;
    return false;
}

// Strict bounds, ordered comparisons. Native returns AL, not a WORD or BOOL.
// 0x000b46e0
BYTE __cdecl GameIsCameraPointValid(const CVector* point)
{
    return point->x < 20000.0f && point->x > -20000.0f && point->y < 20000.0f && point->y > -20000.0f && point->z < 100000.0f && point->z > -10000.0f;
}

// GTA SA virtual address: 0x0059C730, cdecl out/left/right, returns out in EAX.
// 0x000b4750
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
// 0x000b4770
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
// 0x000b4790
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
// 0x000b47b0
__declspec(naked) void GameVectorCrossProductLocal(CVector* out, const CVector* left, const CVector* right)
{
    // clang-format off
    __asm {
        mov ecx, dword ptr [esp + 0xc]
        mov eax, dword ptr [esp + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 4]
        mov edx, dword ptr [esp + 4]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 8]
        fsubp st(1),st
        fstp dword ptr [edx]
        fld dword ptr [ecx]
        fmul dword ptr [eax + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax]
        fsubp st(1),st
        fstp dword ptr [edx + 4]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax]
        fld dword ptr [ecx]
        fmul dword ptr [eax + 4]
        fsubp st(1),st
        fstp dword ptr [edx + 8]
        ret
    }
    // clang-format on
}

// Square root of x squared plus y squared then z squared.
// 0x000b47f0
float GameVectorLength(const CVector* vector)
{
    return D3DXVec3Length((const D3DXVECTOR3*)vector);
}

// Separate native entry, same arithmetic as RVA000B4640; original name unknown.
// 0x000b4820
float GameVectorLengthSquared4820(const CVector* vector)
{
    return D3DXVec3LengthSq((const D3DXVECTOR3*)vector);
}

// 0x000b4850
void GameTransformPoint(CVector* out, const CMatrix* matrix, const CVector* delta)
{
    out->x = ((matrix->at.x * delta->z + matrix->up.x * delta->y) + matrix->right.x * delta->x) + matrix->position.x;
    out->y = ((matrix->at.y * delta->z + matrix->up.y * delta->y) + matrix->right.y * delta->x) + matrix->position.y;
    out->z = ((matrix->at.z * delta->z + matrix->up.z * delta->y) + matrix->right.z * delta->x) + matrix->position.z;
}

// Native register/spill boundaries and unordered comparisons are observable.
// Square-root terms are clamped with the original x87 status tests, then signs
// are copied from the three antisymmetric differences by the selected CRT.
// 0x000b48b0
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
// 0x000b4a50

__declspec(naked) void GameQuaternionComponentsToMatrix(float w, float x, float y, float z, float* m00, float* m01, float* m02, float* m10, float* m11, float* m12, float* m20, float* m21,
                                      float* m22)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; fmul dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; fmul dword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; fmul dword ptr [esp + 0xc]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; fmul dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0xc2  ; fld st(2)
    __asm _emit 0xd8 __asm _emit 0xe2  ; fsub st(2)
    __asm _emit 0xd8 __asm _emit 0xe1  ; fsub st(1)
    __asm _emit 0xd8 __asm _emit 0xc4  ; fadd st(4)
    __asm _emit 0xd9 __asm _emit 0x18  ; fstp dword ptr [eax]
    __asm _emit 0xd9 __asm _emit 0xc1  ; fld st(1)
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov eax, dword ptr [esp + 0x20]
    __asm _emit 0xd8 __asm _emit 0xe3  ; fsub st(3)
    __asm _emit 0xd8 __asm _emit 0xe1  ; fsub st(1)
    __asm _emit 0xd8 __asm _emit 0xc4  ; fadd st(4)
    __asm _emit 0xd9 __asm _emit 0x19  ; fstp dword ptr [ecx]
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0xd8 __asm _emit 0xc2  ; fadd st(2)
    __asm _emit 0xd8 __asm _emit 0xe9  ; fsubr st(1)
    __asm _emit 0xd8 __asm _emit 0xc3  ; fadd st(3)
    __asm _emit 0xd9 __asm _emit 0x1a  ; fstp dword ptr [edx]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov edx, dword ptr [esp + 0x2c]
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; fmul dword ptr [esp + 0xc]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; fmul dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0xc0  ; fld st(0)
    __asm _emit 0xd8 __asm _emit 0xc2  ; fadd st(2)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0xd9 __asm _emit 0x18  ; fstp dword ptr [eax]
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0xd8 __asm _emit 0xe1  ; fsub st(1)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0xd9 __asm _emit 0x19  ; fstp dword ptr [ecx]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov ecx, dword ptr [esp + 0x30]
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; fmul dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; fmul dword ptr [esp + 0xc]
    __asm _emit 0xd9 __asm _emit 0xc1  ; fld st(1)
    __asm _emit 0xd8 __asm _emit 0xe1  ; fsub st(1)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0xd9 __asm _emit 0x1a  ; fstp dword ptr [edx]
    __asm _emit 0xd8 __asm _emit 0xc1  ; fadd st(1)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0xd9 __asm _emit 0x18  ; fstp dword ptr [eax]
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; fmul dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; fmul dword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0xc0  ; fld st(0)
    __asm _emit 0xd8 __asm _emit 0xc2  ; fadd st(2)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0xd9 __asm _emit 0x19  ; fstp dword ptr [ecx]
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xd8 __asm _emit 0xe1  ; fsub st(1)
    __asm _emit 0xdc __asm _emit 0xc0  ; fadd st(0), st(0)
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0xd9 __asm _emit 0x1a  ; fstp dword ptr [edx]
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm _emit 0xc3  ; ret 
}

// x squared plus y squared then z squared; cdecl.
// 0x000b4b20
float GameLengthSquared3D(float x, float y, float z)
{
    return (x * x + y * y) + z * z;
}

// z products plus y products then x products.
// 0x000b4b40
float GameVectorDotProduct(const CVector* first, const CVector* second)
{
    return D3DXVec3Dot((const D3DXVECTOR3*)first, (const D3DXVECTOR3*)second);
}

// Inputs are snapshotted before output. Preserve the original near-opposite
// fallback (-from.z,from.y,from.x), float spills, and final x,y,z,w store order.
// There is no additional zero-length guard.
// 0x000b4b60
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
    // Native rounds the length through an addressable stack slot.
    if (0) sprintf(0, "%p", &length);
    float scale = 1.0f / length;
    out->x = scale * x;
    out->y = scale * y;
    out->z = scale * z;
    out->w = scale * w;
}

// x squared plus y squared plus z squared then w squared.
// 0x000b4cc0
float GameQuaternionLengthSquared(const GameQuaternion* quaternion)
{
    float z = quaternion->z, y = quaternion->y, x = quaternion->x, w = quaternion->w;
    return w * w + (z * z + (y * y + x * x));
}

// Three sequential component stores; native input/output alias behavior.
// 0x000b4cf0
void GameScaleVector(CVector* out, const CVector* vector, float scale)
{
    out->x = scale * vector->x;
    out->y = scale * vector->y;
    out->z = scale * vector->z;
}

// Backend quaternion layout is deliberately opaque, as in the other RW adapters.
// GTA SA virtual addresses: USA 0x007EB5C0; all other values use 0x007EB600.
// 0x000b4d20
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

// 0x000b4d50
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
// 0x000b4da0
void GameMatrixToQuaternionComponents(const CMatrix* matrix, GameQuaternion* out)
{
    GameMatrixComponentsToQuaternion(matrix->right.x, matrix->right.y, matrix->right.z, matrix->up.x, matrix->up.y, matrix->up.z, matrix->at.x, matrix->at.y, matrix->at.z, &out->w,
                                     &out->x, &out->y, &out->z);
}

// Inputs are passed by value before the conversion publishes w,x,y,z.
// 0x000b4df0
void GameQuaternionFromMatrixComponents(const CMatrix* matrix, GameQuaternion* out)
{
    GameMatrixComponentsToQuaternion(matrix->right.x, matrix->right.y, matrix->right.z, matrix->up.x, matrix->up.y, matrix->up.z, matrix->at.x, matrix->at.y, matrix->at.z, &out->w,
                                     &out->x, &out->y, &out->z);
}

// The original keeps sx, sz, xz and xy in x87 registers but spills other
// products to float. VC7 C++ reschedules/spills these differently; explicit x87
// preserves the native rounding boundaries and caller precision control.
// Flags, padding and translation are untouched; zero input is not special-cased.
// Native reads the shared 1.0f literal; bind it from asm through the compiler's constant.
extern "C" const float g_quaternionMatrixOne;
#pragma comment(linker, "/alternatename:_g_quaternionMatrixOne=__real@3f800000")
// 0x000b4e40
__declspec(naked) void GameQuaternionToMatrixBody(const GameQuaternion* quaternion, CMatrix* matrix)
{
    // clang-format off
    __asm {
        // Raw cdecl frame; x,y,z are retained while scale is computed.
        sub esp,0x30
        mov eax,dword ptr [esp + 0x34]
        fld float ptr [eax + 0x4]
        mov ecx,dword ptr [eax]
        fld float ptr [eax + 0x8]
        mov dword ptr [esp + 0x34],ecx
        fld float ptr [eax + 0xc]
        fld float ptr [eax + 0xc]
        fld float ptr [eax + 0x8]
        fld float ptr [eax + 0x4]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st(0)
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st(0)
        fld float ptr [esp + 0x34]
        fmul float ptr [esp + 0x34]
        // scale = float(2 / (((x*x+y*y)+z*z)+w*w)).
        faddp st(1),st(0)
        fdivr float ptr g_quaternionMatrixTwo
        fstp float ptr [esp + 0x34]
        fstp st(0)
        fstp st(0)
        fstp st(0)
        // sx and sz remain extended; only sy is rounded to float here.
        fld float ptr [esp + 0x34]
        fmul st(0),st(3)
        fld float ptr [esp + 0x34]
        fmul st(0),st(3)
        fstp float ptr [esp + 0x1c]
        fld float ptr [esp + 0x34]
        fmul st(0),st(2)
        fld float ptr [eax]
        mov eax,dword ptr [esp + 0x38]
        fld st(0)
        // wx,wy,wz,xx,yy,zz,yz have native float-store boundaries.
        fmul st(0),st(3)
        fstp float ptr [esp]
        fld float ptr [esp + 0x1c]
        fmul st(0),st(1)
        fstp float ptr [esp + 0x4]
        fmul st(0),st(1)
        fstp float ptr [esp + 0x8]
        fld st(1)
        fmul st(0),st(5)
        fstp float ptr [esp + 0xc]
        fld float ptr [esp + 0x1c]
        fmul st(0),st(4)
        fstp float ptr [esp + 0x10]
        fld st(0)
        fmul st(0),st(3)
        fstp float ptr [esp + 0x14]
        fmul st(0),st(3)
        fstp float ptr [esp + 0x24]
        fmul st(0),st(1)
        fstp st(2)
        fstp st(0)
        fld float ptr [esp + 0x1c]
        fmul st(0),st(2)
        fld float ptr [esp + 0x14]
        fadd float ptr [esp + 0x10]
        fsubr float ptr g_quaternionMatrixOne
        // Publish nine basis components in native order; xz and xy stay extended.
        fstp float ptr [eax]
        fld float ptr [esp + 0x8]
        fadd st(0),st(1)
        fstp float ptr [eax + 0x4]
        fld st(1)
        fsub float ptr [esp + 0x4]
        fstp float ptr [eax + 0x8]
        fsub float ptr [esp + 0x8]
        fstp float ptr [eax + 0x10]
        fld float ptr [esp + 0x14]
        fadd float ptr [esp + 0xc]
        fsubr float ptr g_quaternionMatrixOne
        fstp float ptr [eax + 0x14]
        fld float ptr [esp]
        fadd float ptr [esp + 0x24]
        fstp float ptr [eax + 0x18]
        fld float ptr [esp + 0x4]
        fadd st(0),st(1)
        fstp float ptr [eax + 0x20]
        fstp st(0)
        fstp st(0)
        fld float ptr [esp + 0x24]
        fsub float ptr [esp]
        fstp float ptr [eax + 0x24]
        fld float ptr [esp + 0x10]
        fadd float ptr [esp + 0xc]
        fsubr float ptr g_quaternionMatrixOne
        fstp float ptr [eax + 0x28]
        add esp,0x30
        ret
    }
    // clang-format on
}

// Same body as GameQuaternionToMatrixComponents: samp.dll has both copies.
// 0x000b4f60
void GameQuaternionToMatrixBasis(const GameQuaternion* quaternion, CMatrix* matrix)
{
    GameQuaternionComponentsToMatrix(quaternion->w, quaternion->x, quaternion->y, quaternion->z, &matrix->right.x, &matrix->right.y, &matrix->right.z, &matrix->up.x,
                                     &matrix->up.y, &matrix->up.z, &matrix->at.x, &matrix->at.y, &matrix->at.z);
}

// Native forwarding entry shares the cdecl argument frame with the body.
// 0x000b4fb0
__declspec(naked) void GameQuaternionToMatrix(const GameQuaternion* quaternion, CMatrix* matrix)
{
    // clang-format off
    __asm { jmp GameQuaternionToMatrixBody }
    // clang-format on
}

// Snapshot both inputs in D3DX x,y,z,w order before publishing the result.
// 0x000b4fc0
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

// 0x000b5040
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
// 0x000b50a0
__declspec(naked) void GameQuaternionFromEuler(const CVector* angles, GameQuaternion* quaternion)
{
    // clang-format off
    __asm {
        sub esp,0x10
        mov eax,dword ptr [esp + 0x14]
        fld float ptr [eax + 0x8]
        fmul float ptr g_textDrawHalf
        fld st(0)
        fcos
        fld float ptr [eax + 0x4]
        fmul float ptr g_textDrawHalf
        fld st(0)
        fcos
        fstp float ptr [esp + 0x4]
        fld float ptr [eax]
        mov eax,dword ptr [esp + 0x18]
        fmul float ptr g_textDrawHalf
        fld st(0)
        fcos
        fstp float ptr [esp]
        fxch st(3)
        fsin
        fstp float ptr [esp + 0x14]
        fsin
        fstp float ptr [esp + 0x8]
        fxch st(1)
        fsin
        fxch st(1)
        fld float ptr [esp + 0x8]
        fmul st(0),st(2)
        fstp float ptr [esp + 0xc]
        fld float ptr [esp]
        fmul float ptr [esp + 0x4]
        fmul st(0),st(1)
        fld float ptr [esp + 0xc]
        fmul float ptr [esp + 0x14]
        faddp st(1),st(0)
        fstp float ptr [eax]
        fld float ptr [esp + 0x4]
        fmul st(0),st(2)
        fmul st(0),st(1)
        fld float ptr [esp + 0x8]
        fmul float ptr [esp + 0x14]
        fmul float ptr [esp]
        fsubp st(1),st(0)
        fstp float ptr [eax + 0x4]
        fxch st(1)
        fmul float ptr [esp + 0x14]
        fmul float ptr [esp + 0x4]
        fld float ptr [esp + 0x8]
        fmul float ptr [esp]
        fmul st(0),st(2)
        faddp st(1),st(0)
        fstp float ptr [eax + 0x8]
        fld float ptr [esp + 0x14]
        fmul float ptr [esp]
        fmul float ptr [esp + 0x4]
        fld float ptr [esp + 0xc]
        fmul st(0),st(2)
        fsubp st(1),st(0)
        fstp float ptr [eax + 0xc]
        fstp st(0)
        add esp,0x10
        ret
    }
    // clang-format on
}

// Native FPATAN and CRT asin return radians, without clamping or normalization.
// Inputs are re-read after each output store; overlapping buffers follow that order.
// 0x000b5160
__declspec(naked) void GameQuaternionToEuler(const GameQuaternion* quaternion, CVector* angles)
{
    // clang-format off
    __asm {
        sub esp,0xc
        push esi
        mov esi,dword ptr [esp + 0x14]
        fld float ptr [esi]
        push edi
        fld st(0)
        mov edi,dword ptr [esp + 0x1c]
        fmul st(0),st(1)
        fstp float ptr [esp + 0x10]
        fstp st(0)
        fld float ptr [esi + 0x4]
        fld st(0)
        fmul st(0),st(1)
        fstp float ptr [esp + 0x8]
        fstp st(0)
        fld float ptr [esi + 0x8]
        fld st(0)
        fmul st(0),st(1)
        fstp float ptr [esp + 0x18]
        fstp st(0)
        fld float ptr [esi + 0xc]
        fld st(0)
        fmul st(0),st(1)
        fstp float ptr [esp + 0xc]
        fstp st(0)
        fld float ptr [esi + 0x8]
        fmul float ptr [esi + 0x4]
        fld float ptr [esi + 0xc]
        fmul float ptr [esi]
        faddp st(1),st(0)
        fadd st(0),st(0)
        fld float ptr [esp + 0x8]
        fsub float ptr [esp + 0x18]
        fsub float ptr [esp + 0xc]
        fadd float ptr [esp + 0x10]
        fpatan
        fstp float ptr [edi]
        fld float ptr [esi + 0xc]
        fmul float ptr [esi + 0x4]
        fld float ptr [esi + 0x8]
        fmul float ptr [esi]
        fsubp st(1),st(0)
        fmul float ptr g_quaternionEulerNegativeTwo
        call _CIasin
        fstp float ptr [edi + 0x4]
        fld float ptr [esi + 0xc]
        fmul float ptr [esi + 0x8]
        fld float ptr [esi + 0x4]
        fmul float ptr [esi]
        faddp st(1),st(0)
        fadd st(0),st(0)
        fld float ptr [esp + 0x18]
        fadd float ptr [esp + 0x8]
        fsubr float ptr [esp + 0xc]
        fadd float ptr [esp + 0x10]
        fpatan
        fstp float ptr [edi + 0x8]
        pop edi
        pop esi
        add esp,0xc
        ret
    }
    // clang-format on
}

// GTA SA virtual address: 0x007EDDC0, fixed vector transform (no translation).
// 0x000b5210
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
// 0x000b5230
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

// Raw register-preserving native ABI; shared fields are existing arena views.
// Input +1000, output +1004, target +1008 (native RVAs 2ABE18/1C/20).
// 0x000b5260
__declspec(naked) void GameRepeatRwMatrixInvert()
{
    // clang-format off
    __asm {
        push ebx
        push esi
        push edi
        pushad
        push dword ptr [g_entityCollisionScratch + 0x1000]
        push dword ptr [g_entityCollisionScratch + 0x1004]
        mov edx,dword ptr [g_entityCollisionScratch + 0x1008]
        call edx
        pop edx
        pop edx
        popad
        pop edi
        pop esi
        pop ebx
        ret
    }
    // clang-format on
}

// Raw register-preserving native ABI; shared fields are existing arena views.
// Input +1000, output +1004, target +1008 (native RVAs 2ABE18/1C/20).
// 0x000b5280
__declspec(naked) void GameInvertRwMatrix(CMatrix* out, const CMatrix* matrix)
{
    // clang-format off
    __asm {
        push ebp
        mov ebp,esp
        mov eax,g_gameVersion
        mov ecx,dword ptr [ebp + 0xc]
        mov edx,dword ptr [ebp + 0x8]
        dec eax
        neg eax
        sbb eax,eax
        push ebx
        and eax,0x40
        push esi
        add eax,0x7f2070
        push edi
        mov dword ptr [g_entityCollisionScratch + 0x1008],eax
        mov dword ptr [g_entityCollisionScratch + 0x1000],ecx
        mov dword ptr [g_entityCollisionScratch + 0x1004],edx
        pushad
        push dword ptr [g_entityCollisionScratch + 0x1000]
        push dword ptr [g_entityCollisionScratch + 0x1004]
        mov edx,dword ptr [g_entityCollisionScratch + 0x1008]
        call edx
        pop edx
        pop edx
        popad
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
    // clang-format on
}

// Native unbounded axis lookup; target publication occurs before the call.
// GTA SA virtual addresses: USA 0x007F1FD0, fallback 0x007F2010.
// 0x000b52d0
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
// 0x000b5320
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

// Shared fields are views into the existing native backing span, not new globals.
// GTA SA virtual addresses: USA 7F2720; all other version values use 7F2760.
// 0x000b5370
void __cdecl GameQueryRwMatrixAngle(const CMatrix* matrix, int axis, float* angle)
{
    CVector* queryAxis = (CVector*)(g_entityCollisionScratch + 0x101c);
    *queryAxis = g_rwRotationAxes[axis];
    DWORD target = g_gameVersion == 1 ? 0x7f2720 : 0x7f2760;
    // Shared axis/centre/result storage and native x87 publication are retained.
    // clang-format off
    __asm {
        lea eax,[g_entityCollisionScratch + 0x1010]
        push eax
        lea eax,g_rwQueryAngle
        push eax
        lea eax,[g_entityCollisionScratch + 0x101c]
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
// 0x000b53e0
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
// 0x000b5410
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
// 0x000b5450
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
// 0x000b5480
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
// 0x000b54b0
__declspec(naked) float GameHeadingToRadians(float heading)
{
    // clang-format off
    __asm {
        fld float ptr [esp + 0x4]
        fcomp float ptr g_anglePeriod
        fnstsw ax
        test ah,0x41
        jz rw_100b550f
        fld float ptr [esp + 0x4]
        fcomp float ptr g_objectScaleLowerBound
        fnstsw ax
        test ah,0x5
        jnp rw_100b550f
        fld float ptr [esp + 0x4]
        fcomp float ptr g_angleUpperBound
        fld float ptr [esp + 0x4]
        fnstsw ax
        test ah,0x41
        jnz rw_100b5502
        fsub float ptr g_angleUpperBound
        fmul float ptr g_headingPi
        fmul float ptr g_headingInverseHalfTurn
        fsubr float ptr g_headingPi
        fchs
        ret
rw_100b5502:
        fmul float ptr g_headingPi
        fmul float ptr g_headingInverseHalfTurn
        ret
rw_100b550f:
        fld float ptr g_objectScaleLowerBound
        ret
    }
    // clang-format on
}

// Native inclusive0..360 gate accepts NaN; preserves branch arithmetic.
// 0x000b5520
__declspec(naked) float GameHeadingToRadiansBounded(float heading)
{
    // clang-format off
    __asm {
        fld dword ptr [esp + 4]
        fcomp g_anglePeriod
        fnstsw ax
        test ah, 0x41
        je math_b558b
        fld dword ptr [esp + 4]
        fcomp g_objectScaleLowerBound
        fnstsw ax
        test ah, 5
        jnp math_b558b
        fld dword ptr [esp + 4]
        fcomp g_angleUpperBound
        fld dword ptr [esp + 4]
        fnstsw ax
        test ah, 0x41
        jne math_b5578
        fsub g_angleUpperBound
        fmul g_headingPi
        fmul g_headingInverseHalfTurn
        fsubr g_headingPi
        fchs
        fmul g_entityEulerSign
        ret
    math_b5578:
        fmul g_headingPi
        fmul g_headingInverseHalfTurn
        fmul g_entityEulerSign
        ret
    math_b558b:
        fld g_objectScaleLowerBound
        ret
    }
    // clang-format on
}

// Native x87 intermediate precision, spill locations and input bit pattern matter.
// 0x000b55a0
__declspec(naked) float GameApproximateSqrt(float value)
{
    // clang-format off
    __asm {
        fld dword ptr [esp+4]
        mov eax,dword ptr [esp+4]
        fld dword ptr [esp+4]
        sar eax,1
        fmul g_textDrawHalf
        mov ecx,0x5f3759d5
        sub ecx,eax
        mov dword ptr [esp+4],ecx
        fmul dword ptr [esp+4]
        fmul dword ptr [esp+4]
        fsubr g_dialogLineScale
        fmul dword ptr [esp+4]
        fmulp st(1),st
        ret
    }
    // clang-format on
}

// 0x000b55e0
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

// 0x000b5610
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

// 0x000b5690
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

// 0x000b5700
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
    if (g_debugRasterAlternate)
    {
        _asm mov esi, g_debugRasterAlternate
        _asm mov eax, [esi + 0x14]
        _asm mov g_rwImageDepth, eax
        _asm mov eax, [esi + 0x10]
        _asm mov g_rwImageHeight, eax
        _asm mov eax, [esi + 0x0c]
        _asm mov g_rwImageWidth, eax
        if (g_debugRasterAlternate)
        {
            GameDebugWriteRasterImage(g_debugRasterAlternate, g_debugRasterSecondFilename);
            g_pChat->AddDebugMessage(g_debugRasterDimensionsFormat, g_rwImageWidth, g_rwImageHeight, g_rwImageDepth);
        }
    }
}

// Allocate only when both raster slots are null. A partial success is retained.
// GTA SA virtual addresses: source raster slot C402D8; RwRasterCreate 7FB230.
// 0x000b57d0
void GameCreateSceneRasters()
{
    if (SCENE_COLOR_RASTER || SCENE_DEPTH_RASTER)
        return;
    // clang-format off
    __asm {
        mov eax,0xc402d8
        mov ebx,[eax]
        mov dword ptr [g_entityCollisionScratch+0x1028],ebx
        mov esi,dword ptr [g_entityCollisionScratch+0x1028]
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
        mov dword ptr [g_entityCollisionScratch+0x1030],eax
        add esp,0x10
        push 1
        push g_rwImageDepth
        push 1024
        push 2048
        mov edx,0x7fb230
        call edx
        mov dword ptr [g_entityCollisionScratch+0x1034],eax
        add esp,0x10
    }
    // clang-format on
}

// Preserve all PUSHAD registers, camera publication, call order and saved-slot
// reloads. Shared saved slots at RVAs 2ABE50/54 make this path non-reentrant.
// GTA SA virtual address C9BCC0 is written but not restored by the native body.
// 0x000b5860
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
        mov dword ptr [g_entityCollisionScratch+0x1038],edx
        mov edx,[ebx+0x64]
        mov dword ptr [g_entityCollisionScratch+0x103c],edx
        mov edx,dword ptr [g_entityCollisionScratch+0x1030]
        mov [ebx+0x60],edx
        mov edx,dword ptr [g_entityCollisionScratch+0x1034]
        mov [ebx+0x64],edx
        mov edx,0x734650
        call edx
        mov edx,0x53df40
        call edx
        mov edx,0x732f30
        call edx
        mov ebx,camera
        mov edx,dword ptr [g_entityCollisionScratch+0x1038]
        mov [ebx+0x60],edx
        mov edx,dword ptr [g_entityCollisionScratch+0x103c]
        mov [ebx+0x64],edx
        popad
    }
    // clang-format on
}

// GTA SA virtual addresses: GetPad 0x0053FB70; Clear 0x00541A70.
// VC7 ABI bridge: GetPad(0), then ECX=pad and two unmodified argument words.
// 0x000b58e0
__declspec(naked) void GameClearLocalPad(DWORD first, DWORD second)
{
    // clang-format off
    __asm {
        push ebp
        mov ebp,esp
        push 0x0
        mov edx,0x53fb70
        call edx
        mov ecx,eax
        pop edx
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 0x8]
        mov edx,0x541a70
        call edx
        pop ebp
        ret
    }
    // clang-format on
}

// 0x000b5920
void Util_SanitizeAscii(char* text)
{
    while (*text)
    {
        if ((BYTE)*text > 0x7f || (BYTE)*text < 0x20)
            *text = ' ';
        ++text;
    }
}

// 0x000b5c40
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
// 0x000b5d10
void GameSetVideoMode(DWORD mode)
{
    _asm mov eax, 0x745c70
    _asm push mode
    _asm call eax
    _asm pop edx
}

// 0x000b5d20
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
// 0x000b5d90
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
// 0x000b5df0
void GameRwDestroyObject(void* object)
{
    if (!object)
        return;
    BYTE type = *(BYTE*)object;
    if (type == 1)
    {
        void* frame = *(void**)((BYTE*)object + 4);
        GameRwDestroyAtomic(object);
        if (frame)
            GameRwDestroyFrame(frame);
    }
    else if (type == 2)
        GameRwDestroyClump(object);
}

// Native callback is cdecl, unchecked, and its return value is ignored.
// 0x000b5e30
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
// 0x000b5e70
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

// 0x000b5ea0
__declspec(naked) float __cdecl GameGetModelCollisionRadius(int model)
{
    // clang-format off
    __asm {
        sub esp,0x8
        push esi
        mov esi,dword ptr [esp + 0x10]
        push esi
        call GameGetModelInfo
        test eax,eax
        jz branch_100b5ed7
        push esi
        call GameGetModelInfo
        mov dword ptr [esp + 0x8],eax
        mov dword ptr [esp + 0x4],0x0
        mov eax,dword ptr [esp + 0x8]
        mov edx,dword ptr [eax + 0x14]
        mov dword ptr [esp + 0x4],edx
        mov eax,dword ptr [esp + 0x4]
        test eax,eax
        jnz branch_100b5ee2
    branch_100b5ed7:
        fld float ptr g_objectScaleLowerBound
        pop esi
        add esp,0x8
        ret
    branch_100b5ee2:
        fld float ptr [eax + 0x24]
        pop esi
        add esp,0x8
        ret
    }
    // clang-format on
}

// Preserve the second lookup: its result is deliberately not null-checked again.
// 0x000b5ef0
float __cdecl GameSetModelCollisionRadius(int model, float radius)
{
    if (!GameGetModelInfo(model))
        return 0.0f;
    BYTE* collision = (BYTE*)GameGetModelCollision(model);
    if (!collision)
        return 0.0f;
    *(float*)(collision + 0x24) = radius;
    return radius;
}

// Publish one raw DWORD at a time, preserving alias order and NaN payload bits.
// 0x000b5f50
BOOL __cdecl GameGetModelCollisionCentre(int model, CVector* centre)
{
    if (!GameGetModelInfo(model))
        return FALSE;
    BYTE* collision = (BYTE*)GameGetModelCollision(model);
    if (!collision)
        return FALSE;
    centre->x = *(float*)(collision + 0x18);
    centre->y = *(float*)(collision + 0x1c);
    centre->z = *(float*)(collision + 0x20);
    return TRUE;
}

// 0x000b5fb0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.

__declspec(naked) WORD OfficialUnused_000b5fb0(void* info)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x05  ; jne 0x100b5fbe
    __asm _emit 0x66 __asm _emit 0x33 __asm _emit 0xc0  ; xor ax, ax
    __asm _emit 0x59  ; pop ecx
    __asm _emit 0xc3  ; ret 
    __asm _emit 0xc7 __asm _emit 0x04 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp], 0
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x12  ; mov ax, word ptr [edx + 0x12]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x04 __asm _emit 0x24  ; mov word ptr [esp], ax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0x24  ; mov ax, word ptr [esp]
    __asm _emit 0x59  ; pop ecx
    __asm _emit 0xc3  ; ret 
}

// Native exposes only AL; no meaning is assigned to individual flag bits.
// 0x000b5fe0
BYTE __stdcall GameGetModelFlagsByte(int model)
{
    BYTE* info = (BYTE*)GameGetModelInfo(model);
    BYTE flags = 0;
    if (info)
        flags = *(BYTE*)(info + 0x12);
    return flags;
}

// Native exposes AX; this reads the full overlapping two-byte field.
// 0x000b6000
WORD __stdcall GameGetModelFlagsWord(int model)
{
    BYTE* info = (BYTE*)GameGetModelInfo(model);
    WORD flags = 0;
    if (info)
        flags = *(WORD*)(info + 0x12);
    return flags;
}

// VC7 cannot express a free-function __thiscall pointer. These thin native
// adapters set ECX and keep the backend callee-pop and raw AL return intact.

// GTA SA virtual address: 0x0073FB10.
// 0x000b6020
__declspec(naked) bool __stdcall GameWeaponFireInstantHit(void* weapon, void* shooter, const CVector* origin, const CVector* muzzle, void* victim, const CVector* target,
                                                          const CVector* driveBy, DWORD crossHair, DWORD effects)
{
    // clang-format off
    __asm {
        push ebp
        mov ebp,esp
        push dword ptr [ebp + 0x28]
        push dword ptr [ebp + 0x24]
        push dword ptr [ebp + 0x20]
        push dword ptr [ebp + 0x1c]
        push dword ptr [ebp + 0x18]
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0xc]
        mov ecx,dword ptr [ebp + 0x8]
        mov edx,0x73fb10
        call edx
        pop ebp
        ret 0x24
    }
    // clang-format on
}

// GTA SA virtual address: 0x0073AAC0.
// 0x000b6050
__declspec(naked) bool __stdcall GameWeaponFireSniper(void* weapon, void* shooter)
{
    // clang-format off
    __asm {
        push ebp
        mov ebp,esp
        push 0x0
        push 0x0
        push dword ptr [ebp + 0xc]
        mov ecx,dword ptr [ebp + 0x8]
        mov edx,0x73aac0
        call edx
        pop ebp
        ret 0x8
    }
    // clang-format on
}

// 0x000b6070
__declspec(naked) bool __stdcall GameEntityCollisionQueryDirect(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity)
{
    // clang-format off
    __asm {
        mov eax,dword ptr [esp + 0xc]
        mov ecx,dword ptr [esp + 0x8]
        mov edx,dword ptr [esp + 0x4]
        push eax
        push ecx
        push edx
        call dword ptr g_entityCollisionBackend
        add esp,0xc
        ret 0xc
    }
    // clang-format on
}

// 0x000b6090
__declspec(naked) bool __stdcall GameEntityCollisionQueryScoped(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second, void* entity)
{
    // clang-format off
    __asm {
        mov eax,g_entityCollisionContextSlot
        mov ecx,dword ptr [eax]
        mov edx,dword ptr [esp + 0xc]
        mov dword ptr g_entityCollisionSavedContext,ecx
        mov ecx,dword ptr [esp + 0x4]
        mov dword ptr [eax],offset g_entityCollisionScratch
        mov eax,dword ptr [esp + 0x8]
        push edx
        push eax
        push ecx
        call dword ptr g_entityCollisionBackend
        mov edx,dword ptr g_entityCollisionSavedContext
        mov g_entityCollisionResult,al
        mov eax,g_entityCollisionContextSlot
        mov dword ptr [eax],edx
        mov al,g_entityCollisionResult
        add esp,0xc
        ret 0xc
    }
    // clang-format on
}

// GTA SA virtual address: 0x00411E70; exactly two cdecl arguments.
// 0x000b60e0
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

// 0x000b6110
extern "C" char asm_d_4115e98341[];
#pragma comment(linker, "/alternatename:_asm_d_4115e98341=?g_gameLineSphereResult@@3EA") // @0x102abe58
extern "C" char asm_d_5e1798b102[];
#pragma comment(linker, "/alternatename:_asm_d_5e1798b102=__real@3f000000") // @0x10117884
extern "C" char asm_d_86e4783a30[];
#pragma comment(linker, "/alternatename:_asm_d_86e4783a30=__real@3fc00000") // @0x10118490
extern "C" char asm_d_90e96a6137[];
#pragma comment(linker, "/alternatename:_asm_d_90e96a6137=__real@3f800000") // @0x10117b9c
extern "C" void asm_f_96e7b22a13();
#pragma comment(linker, "/alternatename:_asm_f_96e7b22a13=?GameGetModelInfo@@YGPAXH@Z")
extern "C" void asm_f_a06996b42d();
#pragma comment(linker, "/alternatename:_asm_f_a06996b42d=?GameCameraSphereQuery@@YAHPBX@Z")
__declspec(naked) BYTE __stdcall GameTestEntityLineSphere(const CVector* origin, const CVector* end, void* backend, const CVector* centre, float scale, BYTE cameraCheck)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x4c  ; sub esp, 0x4c
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x10  ; mov eax, dword ptr [ebp + 0x10]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x2f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b6252
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x14  ; mov ecx, dword ptr [eax + 0x14]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b6252
    __asm _emit 0x0f __asm _emit 0xbf __asm _emit 0x40 __asm _emit 0x22  ; movsx eax, word ptr [eax + 0x22]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xb4  ; mov dword ptr [ebp - 0x4c], edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xb8  ; mov dword ptr [ebp - 0x48], edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xbc  ; mov dword ptr [ebp - 0x44], edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xc0  ; mov dword ptr [ebp - 0x40], edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xc4  ; mov dword ptr [ebp - 0x3c], edx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xc8  ; mov dword ptr [ebp - 0x38], edx
    __asm _emit 0x8d __asm _emit 0x4d __asm _emit 0xb4  ; lea ecx, [ebp - 0x4c]
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xcc  ; mov dword ptr [ebp - 0x34], edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0xf8  ; mov dword ptr [ebp - 8], ecx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xd0  ; mov dword ptr [ebp - 0x30], edx
    __asm call asm_f_96e7b22a13
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xfc  ; mov dword ptr [ebp - 4], eax
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x10], 0
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0xfc  ; mov eax, dword ptr [ebp - 4]
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x14  ; mov edx, dword ptr [eax + 0x14]
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0x10  ; mov dword ptr [ebp + 0x10], edx
    __asm _emit 0x8b __asm _emit 0x7d __asm _emit 0x10  ; mov edi, dword ptr [ebp + 0x10]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b6252
    __asm _emit 0x8a __asm _emit 0x45 __asm _emit 0x1c  ; mov al, byte ptr [ebp + 0x1c]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x8b __asm _emit 0x75 __asm _emit 0x14  ; mov esi, dword ptr [ebp + 0x14]
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x100b61ab
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x08  ; mov edx, dword ptr [esi + 8]
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0xec  ; mov dword ptr [ebp - 0x14], ecx
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xe8  ; mov dword ptr [ebp - 0x18], eax
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x24  ; mov eax, dword ptr [edi + 0x24]
    __asm _emit 0x8d __asm _emit 0x4d __asm _emit 0xe8  ; lea ecx, [ebp - 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xf0  ; mov dword ptr [ebp - 0x10], edx
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xf4  ; mov dword ptr [ebp - 0xc], eax
    __asm call asm_f_a06996b42d
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b6252
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0xd9 __asm _emit 0x00  ; fld dword ptr [eax]
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0xd4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp - 0x2c], 0
    __asm _emit 0xd8 __asm _emit 0x26  ; fsub dword ptr [esi]
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp - 0x28], 0
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0xdc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp - 0x24], 0
    __asm _emit 0x8d __asm _emit 0x55 __asm _emit 0xd4  ; lea edx, [ebp - 0x2c]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xb4  ; fstp dword ptr [ebp - 0x4c]
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0x1c  ; mov dword ptr [ebp + 0x1c], edx
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x04  ; fld dword ptr [eax + 4]
    __asm _emit 0xd8 __asm _emit 0x66 __asm _emit 0x04  ; fsub dword ptr [esi + 4]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xb8  ; fstp dword ptr [ebp - 0x48]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x08  ; fld dword ptr [eax + 8]
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x0c  ; mov eax, dword ptr [ebp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x66 __asm _emit 0x08  ; fsub dword ptr [esi + 8]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xbc  ; fstp dword ptr [ebp - 0x44]
    __asm _emit 0xd9 __asm _emit 0x00  ; fld dword ptr [eax]
    __asm _emit 0xd8 __asm _emit 0x26  ; fsub dword ptr [esi]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xc4  ; fstp dword ptr [ebp - 0x3c]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x04  ; fld dword ptr [eax + 4]
    __asm _emit 0xd8 __asm _emit 0x66 __asm _emit 0x04  ; fsub dword ptr [esi + 4]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xc8  ; fstp dword ptr [ebp - 0x38]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x08  ; fld dword ptr [eax + 8]
    __asm _emit 0xd8 __asm _emit 0x66 __asm _emit 0x08  ; fsub dword ptr [esi + 8]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xcc  ; fstp dword ptr [ebp - 0x34]
    __asm _emit 0xd9 __asm _emit 0x47 __asm _emit 0x24  ; fld dword ptr [edi + 0x24]
    __asm fcom dword ptr [asm_d_5e1798b102]  ; d81584781110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x0a  ; jp 0x100b6218
    __asm _emit 0xdd __asm _emit 0xd8  ; fstp st(0)
    __asm fld dword ptr [asm_d_5e1798b102]  ; d90584781110
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x100b6225
    __asm fcom dword ptr [asm_d_90e96a6137]  ; d8159c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x06  ; jp 0x100b622b
    __asm fmul dword ptr [asm_d_86e4783a30]  ; d80d90841110
    __asm _emit 0xd8 __asm _emit 0x4d __asm _emit 0x18  ; fmul dword ptr [ebp + 0x18]
    __asm _emit 0xd9 __asm _emit 0x5d __asm _emit 0xe0  ; fstp dword ptr [ebp - 0x20]
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0x1c  ; push dword ptr [ebp + 0x1c]
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0xf8  ; push dword ptr [ebp - 8]
    __asm _emit 0xba __asm _emit 0x70 __asm _emit 0x74 __asm _emit 0x41 __asm _emit 0x00  ; mov edx, 0x417470
    __asm _emit 0xff __asm _emit 0xd2  ; call edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0x5a  ; pop edx
    __asm mov byte ptr [asm_d_4115e98341], al  ; a258be2a10
    __asm mov al, byte ptr [asm_d_4115e98341]  ; a058be2a10
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc2 __asm _emit 0x18 __asm _emit 0x00  ; ret 0x18
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc2 __asm _emit 0x18 __asm _emit 0x00  ; ret 0x18
}

// Raw GTA backend, sequential position publication and live matrix reloads.
// 0x000b6260
__declspec(naked) void GameGetBackendPositionAndHeading(void* entity, CVector* position, float* heading)
{
    // clang-format off
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [eax + 0x14]
        test ecx, ecx
        je placement_b62cd
        mov edx, dword ptr [ecx + 0x30]
        mov ecx, dword ptr [esp + 8]
        mov dword ptr [ecx], edx
        mov edx, dword ptr [eax + 0x14]
        mov edx, dword ptr [edx + 0x34]
        mov dword ptr [ecx + 4], edx
        mov edx, dword ptr [eax + 0x14]
        mov edx, dword ptr [edx + 0x38]
        mov dword ptr [ecx + 8], edx
        mov eax, dword ptr [eax + 0x14]
        fld dword ptr [eax + 0x10]
        fchs
        fld dword ptr [eax + 0x14]
        fpatan
        fmul g_entityRadiansToDegrees
        fcom g_objectScaleLowerBound
        fnstsw ax
        test ah, 5
        jp placement_b62b3
        fadd g_anglePeriod
        mov eax, dword ptr [esp + 0xc]
        fstp dword ptr [eax]
        ret
    placement_b62b3:
        fcom g_anglePeriod
        fnstsw ax
        test ah, 1
        jne placement_b62c6
        fsub g_anglePeriod
    placement_b62c6:
        mov eax, dword ptr [esp + 0xc]
        fstp dword ptr [eax]
        ret
    placement_b62cd:
        mov edx, dword ptr [eax + 4]
        mov ecx, dword ptr [esp + 8]
        mov dword ptr [ecx], edx
        mov edx, dword ptr [eax + 8]
        mov dword ptr [ecx + 4], edx
        mov edx, dword ptr [eax + 0xc]
        mov dword ptr [ecx + 8], edx
        mov eax, dword ptr [eax + 0x10]
        mov ecx, dword ptr [esp + 0xc]
        mov dword ptr [ecx], eax
        ret
    }
    // clang-format on
}

// 0x000b62f0
BOOL GameCopyBackendBoneMatrix(void* entity, CMatrix* out, int bone)
{
    if (!entity)
        return FALSE;
    if (*(DWORD*)entity == 0x863c40)
        return FALSE;
    if (!*(DWORD*)((BYTE*)entity + 0x18))
        return FALSE;
    DWORD clump = *(DWORD*)((BYTE*)entity + 0x18);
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

// 0x000b6390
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

// 0x000b63c0

__declspec(naked) BOOL __cdecl GameLoadCollisionData(const void* data, DWORD available, void* collision)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x3b __asm _emit 0x45 __asm _emit 0x0c  ; cmp eax, dword ptr [ebp + 0xc]
    __asm _emit 0x76 __asm _emit 0x04  ; jbe 0x100b63d2
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x18  ; sub eax, 0x18
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x0c  ; mov dword ptr [ebp + 0xc], eax
    __asm _emit 0x83 __asm _emit 0x45 __asm _emit 0x08 __asm _emit 0x20  ; add dword ptr [ebp + 8], 0x20
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0x10  ; push dword ptr [ebp + 0x10]
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0x0c  ; push dword ptr [ebp + 0xc]
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0x08  ; push dword ptr [ebp + 8]
    __asm _emit 0xba __asm _emit 0xe0 __asm _emit 0x7c __asm _emit 0x53 __asm _emit 0x00  ; mov edx, 0x537ce0
    __asm _emit 0xff __asm _emit 0xd2  ; call edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x000b6440
__declspec(naked) void __stdcall GameBuildAimUpVector(const CVector* direction, CVector* up)
{
    // clang-format off
    __asm {
        mov ecx,[esp+4]
        fld dword ptr [ecx]
        mov eax,[esp+8]
        fld dword ptr [ecx+4]
        fpatan
        fsub qword ptr [g_aimVectorHalfPi]
        fld st(0)
        fsin
        fxch st(1)
        fcos
        fld dword ptr [ecx+4]
        fmul dword ptr [g_objectScaleLowerBound]
        fld st(1)
        fmul dword ptr [ecx+8]
        fsubp st(1),st(0)
        fstp dword ptr [eax]
        fld st(1)
        fmul dword ptr [ecx+8]
        fld dword ptr [ecx]
        fmul dword ptr [g_objectScaleLowerBound]
        fsubp st(1),st(0)
        fstp dword ptr [eax+4]
        fmul dword ptr [ecx]
        fxch st(1)
        fmul dword ptr [ecx+4]
        fsubp st(1),st(0)
        fstp dword ptr [eax+8]
        ret 8
    }
    // clang-format on
}

// Retain the unrounded x87 threshold test and native argument cleanup.
// 0x000b6490
BOOL __stdcall GameIsVehicleInStreamingArea(void* vehicle)
{
    g_gameLocalPedMatrix = *(DWORD*)(*(BYTE**)0xb7cd98 + 0x14);
    g_gameVehicleMatrix = *(DWORD*)((BYTE*)vehicle + 0x14);
    if (!g_gameLocalPedMatrix || !g_gameVehicleMatrix)
        return FALSE;
    g_gameVehicleDistanceSquared = GameSquaredDistance2D(*(float*)(g_gameLocalPedMatrix + 0x30), *(float*)(g_gameLocalPedMatrix + 0x34), *(float*)(g_gameVehicleMatrix + 0x30), *(float*)(g_gameVehicleMatrix + 0x34));
    if (g_gameVehicleDistanceSquared <= g_gameStreamingDistanceSquared)
    {
        DWORD position = g_gameVehicleMatrix + 0x30;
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
// 0x000b6530
__declspec(naked) void GameQuaternionFromVectorsHalf(GameQuaternion* out, const CVector* from, const CVector* to)
{
    // clang-format off
    __asm {
        sub esp, 0xc
        mov ecx, dword ptr [esp + 0x18]
        mov eax, dword ptr [esp + 0x14]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 4]
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 8]
        fsubp st(1),st
        fld dword ptr [ecx]
        fmul dword ptr [eax + 8]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax]
        fsubp st(1),st
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax]
        fld dword ptr [ecx]
        fmul dword ptr [eax + 4]
        fsubp st(1),st
        fstp dword ptr [esp + 8]
        fld dword ptr [eax]
        fmul dword ptr [ecx]
        fld dword ptr [ecx + 8]
        fmul dword ptr [eax + 8]
        faddp st(1),st
        fld dword ptr [ecx + 4]
        fmul dword ptr [eax + 4]
        mov eax, dword ptr [esp + 0x10]
        push eax
        faddp st(1),st
        fstp dword ptr [esp + 0x18]
        fxch st(1)
        fmul g_textDrawHalf
        fstp dword ptr [eax + 4]
        fmul g_textDrawHalf
        fstp dword ptr [eax + 8]
        fld dword ptr [esp + 0xc]
        fmul g_textDrawHalf
        fstp dword ptr [eax + 0xc]
        fld dword ptr [esp + 0x18]
        fadd dword ptr [g_quaternionMatrixOne]
        fmul g_textDrawHalf
        fstp dword ptr [eax]
        call GameQuaternionNormalize
        add esp, 0x10
        ret
    }
    // clang-format on
}

// 0x000b65c0
void GameQuaternionToMatrixComponents(const GameQuaternion* quaternion, CMatrix* matrix)
{
    GameQuaternionComponentsToMatrix(quaternion->w, quaternion->x, quaternion->y, quaternion->z, &matrix->right.x, &matrix->right.y, &matrix->right.z, &matrix->up.x, &matrix->up.y,
                                     &matrix->up.z, &matrix->at.x, &matrix->at.y, &matrix->at.z);
}

// 0x000b6610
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
        if (type == 0)
        {
            if (size == 80 || size == 76)
                ++selected;
        }
        else if (type == 10 && size == 40)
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
        if (type == 0 && (size == 80 || size == 76))
        {
            BYTE effect[56];
            memset(effect, 0, sizeof(effect));
            *(StreamVector*)effect = position;
            *(DWORD*)(effect + 12) = 0;
            *(DWORD*)(effect + 16) = reader->ReadInt(); // Color.
            *(float*)(effect + 20) = reader->ReadFloat();
            *(float*)(effect + 24) = reader->ReadFloat();
            *(float*)(effect + 28) = reader->ReadFloat();
            *(float*)(effect + 32) = reader->ReadFloat();
            effect[38] = reader->ReadByte();
            effect[39] = reader->ReadByte();
            effect[40] = reader->ReadByte();
            effect[41] = reader->ReadByte();
            BYTE low = reader->ReadByte();
            char first[65];
            memset(first, 0, sizeof(first));
            char second[65];
            memset(second, 0, sizeof(second));
            reader->Read(first, 24);
            reader->Read(second, 24);
            effect[42] = reader->ReadByte();
            BYTE high = reader->ReadByte();
            *(WORD*)(effect + 36) = (high << 8) + low;
            if (size == 80)
            {
                effect[43] = reader->ReadByte();
                effect[44] = reader->ReadByte();
                effect[45] = reader->ReadByte();
                reader->ReadByte();
                reader->ReadByte();
            }
            else
            {
                effect[43] = 0;
                effect[44] = 0;
                effect[45] = 100;
                reader->ReadByte();
            }
            if (strlen(first))
                *(void**)(effect + 48) = GameLoadDictionaryTexture("particle", first);
            if (strlen(second))
                *(void**)(effect + 52) = GameLoadDictionaryTexture("particle", second);
            memcpy(start + written * 64, effect, 56);
            ++written;
        }
        else if (type == 10 && size == 40)
        {
            BYTE effect[53];
            memset(effect, 0, sizeof(effect));
            *(StreamVector*)effect = position;
            *(DWORD*)(effect + 12) = 10;
            reader->Read(effect + 16, 12);
            reader->Read(effect + 28, 12);
            reader->Read(effect + 40, 12);
            effect[52] = (BYTE)reader->ReadInt();
            memcpy(start + written * 64, effect, 53);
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
