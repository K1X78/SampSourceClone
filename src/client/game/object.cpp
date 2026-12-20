#include "game/object.h"
#include "main.h"
#include <math.h>
#include <stddef.h>
#include <string.h>
// Only the observed RenderWare prefixes used by these callbacks are described.
// The complete backend layouts and ownership remain outside these views.
enum ObjectRwObservedFlags
{
    ObjectRwAtomicType = 1,
    ObjectRwGeometryPrelit = 0x08,
    ObjectRwGeometryModulateMaterialColor = 0x40
};
struct ObjectRwObjectPrefix
{
    BYTE type, subType, flags, privateFlags;
    void* parent;
};
typedef char ObjectRwObjectExtent[(sizeof(ObjectRwObjectPrefix) == 8) ? 1 : -1];
typedef char ObjectRwObjectParentOffset[(offsetof(ObjectRwObjectPrefix, parent) == 4) ? 1 : -1];
struct ObjectRwTexturePrefix
{
    void* raster;
    BYTE unknown04[0x4c];
    // Whole raw filtering/addressing word; native increments all32 bits.
    DWORD filterAddressing;
};
typedef char ObjectRwTextureRasterOffset[(offsetof(ObjectRwTexturePrefix, raster) == 0) ? 1 : -1];
typedef char ObjectRwTextureFilterOffset[(offsetof(ObjectRwTexturePrefix, filterAddressing) == 0x50) ? 1 : -1];
struct ObjectRwColor
{
    BYTE red, green, blue, alpha;
};
struct ObjectRwSurface
{
    float ambient, specular, diffuse;
};
struct ObjectRwMaterialPrefix
{
    void* texture;
    ObjectRwColor color;
    void* pipeline;
    ObjectRwSurface surface;
};
struct ObjectRwMaterialListPrefix
{
    ObjectRwMaterialPrefix** materials;
    int count;
};
struct ObjectRwGeometryPrefix
{
    BYTE unknown00[8];
    DWORD flags;
    BYTE unknown0c[20];
    ObjectRwMaterialListPrefix materialList;
};
struct ObjectRwAtomicPrefix
{
    ObjectRwObjectPrefix object;
    BYTE unknown08[0x10];
    ObjectRwGeometryPrefix* geometry;
};
typedef char ObjectRwColorSize[(sizeof(ObjectRwColor) == 4) ? 1 : -1];
typedef char ObjectRwSurfaceSize[(sizeof(ObjectRwSurface) == 12) ? 1 : -1];
typedef char ObjectRwMaterialTextureOffset[(offsetof(ObjectRwMaterialPrefix, texture) == 0) ? 1 : -1];
typedef char ObjectRwMaterialColorOffset[(offsetof(ObjectRwMaterialPrefix, color) == 4) ? 1 : -1];
typedef char ObjectRwMaterialSurfaceOffsets[(offsetof(ObjectRwMaterialPrefix, surface.ambient) == 0xc && offsetof(ObjectRwMaterialPrefix, surface.specular) == 0x10 &&
                                             offsetof(ObjectRwMaterialPrefix, surface.diffuse) == 0x14)
                                                ? 1
                                                : -1];
typedef char ObjectRwGeometryOffsets[(offsetof(ObjectRwGeometryPrefix, flags) == 8 && offsetof(ObjectRwGeometryPrefix, materialList.materials) == 0x20 &&
                                      offsetof(ObjectRwGeometryPrefix, materialList.count) == 0x24)
                                         ? 1
                                         : -1];
typedef char ObjectRwAtomicGeometryOffset[(offsetof(ObjectRwAtomicPrefix, geometry) == 0x18) ? 1 : -1];
#include "game/scripting.h"
// 0x0011edfc
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectSetRotationCommand = {0x453, "ifff"}
;
#include "game/quaternion.h"
#include "game/util.h"
#include "net/localplayer.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include "net/vehiclepool.h"
#include <GetTime.h>
#include <string.h>
// 0x0011ee7c
extern __declspec(selectany) const float g_objectMotionRotationSentinel = -999.0f;
// 0x0011e648
extern __declspec(selectany) const float g_objectDegreesToRadians = 0.01745329238474369f;
// 0x0011ee24
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectIsAttachedCommand = {0x685, "i"}
;
// 0x0011ee10
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectAttachVehicleCommand = {0x681, "iiffffff"}
;
// 0x0011ee38
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectAttachObjectCommand = {0x69a, "iiffffff"}
;
#include "gui.h"
#include "game/game.h"
#include "game/playerped.h"
#include "net/objectpool.h"
// 0x00118200
extern __declspec(selectany) const float g_objectStreamingNearDistance = 300.0f;
// 0x00117878
extern __declspec(selectany) const float g_objectStreamingVehicleMargin = 30.0f;
// 0x001181b0
extern __declspec(selectany) const float g_objectTurnVelocityScale = 0.01f;
// 0x0011ee78
extern __declspec(selectany) const float g_objectNegativeTurnVelocityLimit = -0.001f;
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/textdraw.h"
#include <stdlib.h>
// 0x001e0498
__declspec(selectany) void* g_objectSharedMaterialTexture;
// 0x0011ee4c
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectDestroyCommand = {0x108, "i"}
;
#include "game/custommodels.h"
// 0x0011ede8
extern __declspec(selectany) const Scripting::OpcodeInfo g_objectCreateCommand = {0x107, "ifffv"}
;
#include "game/util.h"
#include "game/util.h"
// 0x001e0450
__declspec(selectany) CMatrix g_objectAttachmentMatrix;
// 0x001e049c
__declspec(selectany) CVector g_objectAttachmentZeroSpeed;
#include "game/camera.h"
#include "game/hooks.h"
// 0x0011ee80
extern __declspec(selectany) const float g_objectRenderDistanceThreshold = 600.0f;
// 0x001e04a8
__declspec(selectany) BYTE g_objectRenderFlag;
extern DWORD g_commandObjectLighting = 0x1;

// 0x000a79a0
void CObject::Add()
{
    // GTA SA virtual address: excluded backend vtable 0x00863c40.
    if (m_pGameEntity && *(DWORD*)m_pGameEntity != 0x863c40)
        GameWorldAdd(m_pGameEntity);
}

// 0x000a79c0
BOOL CObject::IsAdded()
{
    // GTA SA virtual address: excluded backend vtable 0x00863c40.
    return m_pGameEntity && *(DWORD*)m_pGameEntity != 0x863c40 && *(DWORD*)((BYTE*)m_pGameEntity + 0x18) && backendCreationMarker ? TRUE : FALSE;
}

// 0x000a79f0
void CObject::Remove()
{
    // GTA SA virtual address: excluded backend vtable 0x00863c40.
    if (m_pGameEntity && *(DWORD*)m_pGameEntity != 0x863c40)
        GameWorldRemove(m_pGameEntity);
}

// 0x000a7a10
void CObject::UpdateAttachedObjectRotation()
{
    if (attachedObject == 0xffff || attachmentRotationSync)
        return;
    GetMatrix(&g_objectAttachmentMatrix);
    g_objectAttachmentMatrix.right = baseMatrix.right;
    g_objectAttachmentMatrix.up = baseMatrix.up;
    g_objectAttachmentMatrix.at = baseMatrix.at;
    GameRotateRwMatrixOnAxis(&g_objectAttachmentMatrix, 0, attachmentRotation.x);
    GameRotateRwMatrixOnAxis(&g_objectAttachmentMatrix, 1, attachmentRotation.y);
    GameRotateRwMatrixOnAxis(&g_objectAttachmentMatrix, 2, attachmentRotation.z);
    SetMatrix(g_objectAttachmentMatrix);
    SetTurnSpeed(g_objectAttachmentZeroSpeed);
    SetSpeed(g_objectAttachmentZeroSpeed);
}

// 0x000a7b40
bool CObject::IsTimeVisible()
{
    BYTE hour = 0, minute = 0;
    if (timeVisibilityEnabled)
    {
        if (g_pGame)
            g_pGame->GetWorldTime(&hour, &minute);
        if (visibilityEndHour > visibilityStartHour)
        {
            if (hour >= visibilityStartHour && hour < visibilityEndHour)
                return true;
        }
        else if (visibilityEndHour < visibilityStartHour)
        {
            if (hour >= visibilityStartHour || hour < visibilityEndHour)
                return true;
        }
    }
    return false;
}

// Keep differences/products in x87 registers through sqrt, returning ST0.
// 0x000a7bb0
float CObject::GetDistanceToTarget(const CMatrix* matrix)
{
    float z = matrix->position.z - targetMatrix.position.z;
    float y = matrix->position.y - targetMatrix.position.y;
    float x = matrix->position.x - targetMatrix.position.x;
    return (float)sqrt(x * x + y * y + z * z);
}

// 0x000a7bf0
float CObject::GetAngleDifference(float from, float to)
{
    to = GameNormalizeAngle(to);
    to -= from;
    return GameNormalizeAngle(to);
}

// 0x000a7c20
void CObject::Stop()
{
    CVector zero = {0, 0, 0};
    SetSpeed(zero);
    SetTurnSpeed(zero);
    motionFlags &= 0xfe;
}

// 0x000a7c90
void CObject::SetRotation(const CVector* rotation)
{
    if (m_pGameEntity && GamePoolObjectGetAt(m_nHandle))
    {
        Scripting::ProcessCommand(&g_objectSetRotationCommand, m_nHandle, (double)rotation->x, (double)rotation->y, (double)rotation->z);
        memcpy(&eulerRotation.x, &rotation->x, 4);
        memcpy(&eulerRotation.y, &rotation->y, 4);
        memcpy(&eulerRotation.z, &rotation->z, 4);
    }
}

// 0x000a7d00
void CObject::SetAttachedVehicle(WORD id, const CVector* offset, const CVector* rotation)
{
    if (id == 0xffff)
    {
        attachedVehicle = id;
        for (int i = 0; i < 6; ++i)
            ((DWORD*)&attachmentOffset)[i] = 0;
        return;
    }
    attachedVehicle = id;
    for (int i = 0; i < 3; ++i)
        ((DWORD*)&attachmentOffset)[i] = *(const DWORD*)((const BYTE*)offset + i * 4);
    for (int i = 0; i < 3; ++i)
        ((DWORD*)&attachmentRotation)[i] = *(const DWORD*)((const BYTE*)rotation + i * 4);
}

// 0x000a7d90
void CObject::SetAttachedObject(WORD id, const CVector* offset, const CVector* rotation, BYTE flag)
{
    if (id == 0xffff)
    {
        attachedObject = id;
        for (int i = 0; i < 5; ++i)
            ((DWORD*)&attachmentOffset)[i] = 0;
        attachmentRotationSync = 1;
        *(DWORD*)&attachmentRotation.z = 0;
        return;
    }
    attachedObject = id;
    for (int i = 0; i < 3; ++i)
        ((DWORD*)&attachmentOffset)[i] = *(const DWORD*)((const BYTE*)offset + i * 4);
    for (int i = 0; i < 2; ++i)
        ((DWORD*)&attachmentRotation)[i] = *(const DWORD*)((const BYTE*)rotation + i * 4);
    DWORD last = *(const DWORD*)((const BYTE*)rotation + 8);
    attachmentRotationSync = flag;
    *(DWORD*)&attachmentRotation.z = last;
}

// 0x000a7e30
void CObject::AttachToVehicle(CVehicle* vehicle)
{
    if (!Scripting::ProcessCommand(&g_objectIsAttachedCommand, m_nHandle))
    {
        Scripting::ProcessCommand(&g_objectAttachVehicleCommand, m_nHandle, ((CEntity*)vehicle)->m_nHandle, (double)attachmentOffset.x, (double)attachmentOffset.y,
                                  (double)attachmentOffset.z, (double)attachmentRotation.x, (double)attachmentRotation.y, (double)attachmentRotation.z);
    }
}

// 0x000a7eb0
void CObject::AttachToObject(CObject* object)
{
    if (!Scripting::ProcessCommand(&g_objectIsAttachedCommand, m_nHandle))
    {
        Scripting::ProcessCommand(&g_objectAttachObjectCommand, m_nHandle, object->m_nHandle, (double)attachmentOffset.x, (double)attachmentOffset.y, (double)attachmentOffset.z,
                                  (double)attachmentRotation.x, (double)attachmentRotation.y, (double)attachmentRotation.z);
    }
}

// 0x000a7f30
void CObject::AttachToBackend(void* target, const CVector* offset, const CVector* rotation)
{
    DWORD entity = (DWORD)m_pGameEntity;
    DWORD other = (DWORD)target;
    if (!entity || !other)
        return;
    float rx = rotation->x * g_objectDegreesToRadians;
    float ry = rotation->y * g_objectDegreesToRadians;
    float rz = rotation->z * g_objectDegreesToRadians;
    float x = offset->x, y = offset->y, z = offset->z;
    // GTA SA virtual address54D570: ECX receiver, seven callee-popped words.
    // clang-format off
    __asm {
        push rz
        push ry
        push rx
        push z
        push y
        push x
        push other
        mov ecx,entity
        mov edx,0x54d570
        call edx
    }
    // clang-format on
}

// Keep the native x87 trigonometry and float spill boundaries. Only the nine
// rotation coefficients are written; matrix padding and position are untouched.
// 0x000a7fb0
void CObject::Rotate(float x, float y, float z)
{
    eulerRotation.x = x;
    eulerRotation.y = y;
    eulerRotation.z = z;
    x *= g_objectDegreesToRadians;
    y *= g_objectDegreesToRadians;
    z *= g_objectDegreesToRadians;
    float cx = (float)cos(x), sx = (float)sin(x);
    float cy = (float)cos(y), sy = (float)sin(y);
    float cz = (float)cos(z), sz = (float)sin(z);
    float sxsz = sx * sz, sxcz = sx * cz;
    targetMatrix.right.x = cz * cy - sxsz * sy;
    targetMatrix.right.y = sxcz * sy + sz * cy;
    targetMatrix.right.z = -sy * cx;
    targetMatrix.up.x = -sz * cx;
    targetMatrix.up.y = cz * cx;
    targetMatrix.up.z = sx;
    targetMatrix.at.x = sxsz * cy + cz * sy;
    targetMatrix.at.y = sz * sy - sxcz * cy;
    targetMatrix.at.z = cy * cx;
}

// 0x000a80b0
BOOL CObject::IsMoving()
{
    WORD object = attachedObject;
    if (object != 0xffff)
    {
        if (g_pNetGame)
        {
            CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
            BYTE* pool = (BYTE*)pools->objects;
            // Native accepts id2100 as well; the adjacent-state layout is unproven.
            if (pool && object <= 2100 && *(DWORD*)(pool + 4 + object * 4))
            {
                CObject* attached = *(CObject**)(pool + 0x20d4 + object * 4);
                if (attached && (attached->motionFlags & 1))
                    return TRUE;
            }
        }
        return FALSE;
    }
    if (attachedVehicle != 0xffff)
        return TRUE;
    if (motionFlags & 1)
        return TRUE;
    return FALSE;
}

// 0x000a8120
extern "C" char asm_d_2f4253bc7f[];
#pragma comment(linker, "/alternatename:_asm_d_2f4253bc7f=?g_objectSharedMaterialTexture@@3PAXA") // @0x101e0498
// 0x0011ee60
extern __declspec(selectany) const char asm_d_e71a3f46a4[9] = "blanktex";
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0099a2fd98();
#pragma comment(linker, "/alternatename:_asm_f_0099a2fd98=?ReleaseModel@CGame@@QAEXHE@Z")
extern "C" void asm_f_1219fb49fa();
#pragma comment(linker, "/alternatename:_asm_f_1219fb49fa=?IsModelAvailable@CGame@@QAEHH@Z")
extern "C" void asm_f_1e20b226e4();
#pragma comment(linker, "/alternatename:_asm_f_1e20b226e4=?GameLoadDictionaryTexture@@YAPAXPBD0@Z")
extern "C" void asm_f_65487ebd00();
#pragma comment(linker, "/alternatename:_asm_f_65487ebd00=?GameDestroyTextDrawTexture@@YAXPAX@Z")
extern "C" void asm_f_6b172fa3c2();
#pragma comment(linker, "/alternatename:_asm_f_6b172fa3c2=?RequestModel@CGame@@QAEXHH@Z")
extern "C" void asm_f_81cac3ab16();
#pragma comment(linker, "/alternatename:_asm_f_81cac3ab16=?LoadRequestedModels@CGame@@QAEXXZ")
extern "C" void asm_f_a045c9b37d();
#pragma comment(linker, "/alternatename:_asm_f_a045c9b37d=?GameGetModelReferenceCount@@YGGH@Z")
extern "C" void asm_f_c6685f3b97();
#pragma comment(linker, "/alternatename:_asm_f_c6685f3b97=?GameModelQueryB4170@@YGHH@Z")
extern "C" void asm_f_fa302a2a81();
#pragma comment(linker, "/alternatename:_asm_f_fa302a2a81=?GameLoadTextureDictionary@@YAHPBD0E@Z")
__declspec(naked) void CObject::SetMaterial(int model, int index, const char* dictionary, const char* texture, DWORD color)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; mov ebx, dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xfb __asm _emit 0x10  ; cmp ebx, 0x10
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x0f __asm _emit 0x8f __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jg 0x100a8291
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov esi, dword ptr [esp + 0x10]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x3b __asm _emit 0xf7  ; cmp esi, edi
    __asm _emit 0x7e __asm _emit 0x0e  ; jle 0x100a814b
    __asm _emit 0x56  ; push esi
    __asm call asm_f_c6685f3b97
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100a828f
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + ebx*4 + 0x217]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x22  ; je 0x100a8178
    __asm _emit 0x50  ; push eax
    __asm call asm_f_65487ebd00
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0x0b __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + ebx*4 + 0x110b]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x89 __asm _emit 0xbc __asm _emit 0x9d __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x217], edi
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100a8178
    __asm _emit 0x89 __asm _emit 0xbc __asm _emit 0x9d __asm _emit 0x0b __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x110b], edi
    __asm _emit 0x3b __asm _emit 0xf7  ; cmp esi, edi
    __asm _emit 0x0f __asm _emit 0x8e __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jle 0x100a8238
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x51  ; jne 0x100a81e1
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x56  ; push esi
    __asm call asm_f_6b172fa3c2
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_81cac3ab16
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x28  ; jne 0x100a81e1
    __asm mov ebx, dword ptr [Sleep]  ; 8b1d68721110
    __asm _emit 0x90  ; nop 
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xfa __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0xfa
    __asm _emit 0x7f __asm _emit 0x5c  ; jg 0x100a8225
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0xff __asm _emit 0xd3  ; call ebx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0xe3  ; je 0x100a81c0
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov ebx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov eax, dword ptr [esp + 0x20]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_1e20b226e4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x89 __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x217], eax
    __asm _emit 0x56  ; push esi
    __asm call asm_f_a045c9b37d
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm _emit 0x75 __asm _emit 0x6d  ; jne 0x100a8272
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x5d  ; je 0x100a8272
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x56  ; push esi
    __asm call asm_f_0099a2fd98
    __asm _emit 0xeb __asm _emit 0x4d  ; jmp 0x100a8272
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x95 __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + edx*4 + 0x217], 0
    __asm _emit 0x8b __asm _emit 0xda  ; mov ebx, edx
    __asm _emit 0xeb __asm _emit 0xc2  ; jmp 0x100a81fa
    __asm _emit 0x75 __asm _emit 0x38  ; jne 0x100a8272
    __asm mov eax, dword ptr [asm_d_2f4253bc7f]  ; a198041e10
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x75 __asm _emit 0x28  ; jne 0x100a826b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm push offset asm_d_e71a3f46a4  ; 6860ee1110
    __asm push offset asm_d_e71a3f46a4  ; 6860ee1110
    __asm call asm_f_fa302a2a81
    __asm push offset asm_d_e71a3f46a4  ; 6860ee1110
    __asm push offset asm_d_e71a3f46a4  ; 6860ee1110
    __asm call asm_f_1e20b226e4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm mov dword ptr [asm_d_2f4253bc7f], eax  ; a398041e10
    __asm _emit 0x89 __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x217], eax
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x89 __asm _emit 0x94 __asm _emit 0x9d __asm _emit 0x57 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x257], edx
    __asm _emit 0x89 __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0xdb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + ebx*4 + 0x2db], eax
    __asm _emit 0x89 __asm _emit 0x85 __asm _emit 0x8b __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 0x118b], eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x14 __asm _emit 0x00  ; ret 0x14
}

// 0x000a82a0
void CObject::SetMaterialText(int index, const char* text, BYTE size, const char* font, BYTE fontSize, BYTE bold, DWORD fontColor, DWORD backgroundColor, BYTE alignment)
{
    if (index > 16)
        return;
    void** texture = &materials.textures[index];
    if (*texture)
    {
        GameDestroyTextDrawTexture(*texture);
        IDirect3DTexture9* raster = materials.rasterField34[index];
        *texture = 0;
        if (raster)
            materials.rasterField34[index] = 0;
    }
    IDirect3DTexture9** rendered = &materials.renderedText[index];
    if (*rendered)
    {
        (*rendered)->Release();
        *rendered = 0;
        materials.textProcessed[index] = 0;
    }
    char** stored = &materials.text[index];
    if (*stored)
    {
        free(*stored);
        *stored = 0;
    }
    *texture = GameRwCreateTexture(GameRwCreateRaster(2, 2, 0, 0));
    if (!*texture)
        return;
    ++((ObjectRwTexturePrefix*)*texture)->filterAddressing;
    *stored = (char*)calloc(1, strlen(text) + 1);
    strcpy(*stored, text);
    materials.textInfo[index].index = (BYTE)index;
    materials.textInfo[index].size = size;
    strcpy(materials.textInfo[index].font, font);
    materials.textInfo[index].fontSize = fontSize;
    materials.textInfo[index].bold = bold != 0;
    materials.textInfo[index].fontColor = fontColor;
    materials.textInfo[index].backgroundColor = backgroundColor;
    materials.textInfo[index].alignment = alignment;
    void* materialTexture = *texture;
    materials.colors[index] = 0;
    materials.types[index] = 2;
    void* raster = ((ObjectRwTexturePrefix*)materialTexture)->raster;
    if (raster)
        materials.rasterField34[index] = (IDirect3DTexture9*)GameRwReadField34(raster);
    hasMaterials = 1;
}

// 0x000a8430

__declspec(naked) void* __cdecl ObjectApplyMaterials(void* atomic, void* object)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x80 __asm _emit 0xf9 __asm _emit 0x01  ; cmp cl, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x70 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100a86b2
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x18  ; mov ecx, dword ptr [eax + 0x18]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x61 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100a86b1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x3b __asm _emit 0xd3  ; cmp edx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x55 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100a86b1
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x24  ; mov esi, dword ptr [ecx + 0x24]
    __asm _emit 0x83 __asm _emit 0xfe __asm _emit 0x10  ; cmp esi, 0x10
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], esi
    __asm _emit 0x7e __asm _emit 0x0c  ; jle 0x100a8475
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0x10
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x20  ; mov esi, dword ptr [esp + 0x20]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x83 __asm _emit 0xfe __asm _emit 0x04  ; cmp esi, 4
    __asm _emit 0x57  ; push edi
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0xbd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov ebp, 0x3f800000
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0x9f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x100a862a
    __asm _emit 0xbf __asm _emit 0xb1 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; mov edi, 0xfffffdb1
    __asm _emit 0x2b __asm _emit 0xfa  ; sub edi, edx
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edi
    __asm _emit 0xbf __asm _emit 0xb5 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; mov edi, 0xfffffdb5
    __asm _emit 0x2b __asm _emit 0xfa  ; sub edi, edx
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0xfc  ; add esi, -4
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edi
    __asm _emit 0xbf __asm _emit 0xa9 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; mov edi, 0xfffffda9
    __asm _emit 0x2b __asm _emit 0xfa  ; sub edi, edx
    __asm _emit 0xc1 __asm _emit 0xee __asm _emit 0x02  ; shr esi, 2
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], esi
    __asm _emit 0xc1 __asm _emit 0xe6 __asm _emit 0x02  ; shl esi, 2
    __asm _emit 0x8d __asm _emit 0x8a __asm _emit 0x57 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [edx + 0x257]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], esi
    __asm _emit 0xeb __asm _emit 0x0a  ; jmp 0x100a84d0
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; mov edi, dword ptr [esp + 0x24]
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8d __asm _emit 0x34 __asm _emit 0x0f  ; lea esi, [edi + ecx]
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x7f __asm _emit 0x20  ; mov edi, dword ptr [edi + 0x20]
    __asm _emit 0x8b __asm _emit 0x34 __asm _emit 0x3e  ; mov esi, dword ptr [esi + edi]
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x3d  ; je 0x100a851d
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0xc0  ; mov edi, dword ptr [ecx - 0x40]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100a84f3
    __asm _emit 0x89 __asm _emit 0x3e  ; mov dword ptr [esi], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cb], 1
    __asm _emit 0x39 __asm _emit 0x19  ; cmp dword ptr [ecx], ebx
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x100a851d
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x4f __asm _emit 0x08 __asm _emit 0x40  ; or dword ptr [edi + 8], 0x40
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x67 __asm _emit 0x08 __asm _emit 0xf7  ; and dword ptr [edi + 8], 0xfffffff7
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ebp
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x14  ; mov dword ptr [esi + 0x14], ebp
    __asm _emit 0x8b __asm _emit 0x39  ; mov edi, dword ptr [ecx]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x04  ; mov dword ptr [esi + 4], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cf], 1
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x18  ; mov esi, dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x20  ; mov edi, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x24  ; mov esi, dword ptr [esp + 0x24]
    __asm _emit 0x03 __asm _emit 0xf1  ; add esi, ecx
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x37 __asm _emit 0x04  ; mov esi, dword ptr [edi + esi + 4]
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x100a8570
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0xc4  ; mov edi, dword ptr [ecx - 0x3c]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100a8544
    __asm _emit 0x89 __asm _emit 0x3e  ; mov dword ptr [esi], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cb], 1
    __asm _emit 0x39 __asm _emit 0x59 __asm _emit 0x04  ; cmp dword ptr [ecx + 4], ebx
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x100a8570
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x4f __asm _emit 0x08 __asm _emit 0x40  ; or dword ptr [edi + 8], 0x40
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x67 __asm _emit 0x08 __asm _emit 0xf7  ; and dword ptr [edi + 8], 0xfffffff7
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ebp
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x14  ; mov dword ptr [esi + 0x14], ebp
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0x04  ; mov edi, dword ptr [ecx + 4]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x04  ; mov dword ptr [esi + 4], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cf], 1
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x18  ; mov esi, dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x20  ; mov esi, dword ptr [esi + 0x20]
    __asm _emit 0x03 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; add esi, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x34 __asm _emit 0x0e  ; mov esi, dword ptr [esi + ecx]
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x100a85c0
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0xc8  ; mov edi, dword ptr [ecx - 0x38]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100a8594
    __asm _emit 0x89 __asm _emit 0x3e  ; mov dword ptr [esi], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cb], 1
    __asm _emit 0x39 __asm _emit 0x59 __asm _emit 0x08  ; cmp dword ptr [ecx + 8], ebx
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x100a85c0
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x4f __asm _emit 0x08 __asm _emit 0x40  ; or dword ptr [edi + 8], 0x40
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x67 __asm _emit 0x08 __asm _emit 0xf7  ; and dword ptr [edi + 8], 0xfffffff7
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ebp
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x14  ; mov dword ptr [esi + 0x14], ebp
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0x08  ; mov edi, dword ptr [ecx + 8]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x04  ; mov dword ptr [esi + 4], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cf], 1
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x18  ; mov esi, dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x20  ; mov esi, dword ptr [esi + 0x20]
    __asm _emit 0x03 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; add esi, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0x34 __asm _emit 0x0e  ; mov esi, dword ptr [esi + ecx]
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x100a8610
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0xcc  ; mov edi, dword ptr [ecx - 0x34]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100a85e4
    __asm _emit 0x89 __asm _emit 0x3e  ; mov dword ptr [esi], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cb], 1
    __asm _emit 0x39 __asm _emit 0x59 __asm _emit 0x0c  ; cmp dword ptr [ecx + 0xc], ebx
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x100a8610
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x4f __asm _emit 0x08 __asm _emit 0x40  ; or dword ptr [edi + 8], 0x40
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x18  ; mov edi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x67 __asm _emit 0x08 __asm _emit 0xf7  ; and dword ptr [edi + 8], 0xfffffff7
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ebp
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x14  ; mov dword ptr [esi + 0x14], ebp
    __asm _emit 0x8b __asm _emit 0x79 __asm _emit 0x0c  ; mov edi, dword ptr [ecx + 0xc]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x04  ; mov dword ptr [esi + 4], edi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cf], 1
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov esi, dword ptr [esp + 0x14]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x10  ; add ecx, 0x10
    __asm _emit 0x4e  ; dec esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], esi
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xa4 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jne 0x100a84c6
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x28  ; mov esi, dword ptr [esp + 0x28]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x3b __asm _emit 0xce  ; cmp ecx, esi
    __asm _emit 0x0f __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jge 0x100a86ae
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x8a __asm _emit 0x57 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [edx + ecx*4 + 0x257]
    __asm _emit 0xb9 __asm _emit 0xa9 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; mov ecx, 0xfffffda9
    __asm _emit 0x2b __asm _emit 0xca  ; sub ecx, edx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ecx
    __asm _emit 0x2b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; sub esi, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], esi
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x18  ; mov ecx, dword ptr [eax + 0x18]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x20  ; mov ecx, dword ptr [ecx + 0x20]
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x24  ; mov esi, dword ptr [esp + 0x24]
    __asm _emit 0x03 __asm _emit 0xcf  ; add ecx, edi
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x31  ; mov ecx, dword ptr [ecx + esi]
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x74 __asm _emit 0x3d  ; je 0x100a86a0
    __asm _emit 0x8b __asm _emit 0x77 __asm _emit 0xc0  ; mov esi, dword ptr [edi - 0x40]
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100a8676
    __asm _emit 0x89 __asm _emit 0x31  ; mov dword ptr [ecx], esi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cb], 1
    __asm _emit 0x39 __asm _emit 0x1f  ; cmp dword ptr [edi], ebx
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x100a86a0
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x18  ; mov esi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x4e __asm _emit 0x08 __asm _emit 0x40  ; or dword ptr [esi + 8], 0x40
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x18  ; mov esi, dword ptr [eax + 0x18]
    __asm _emit 0x83 __asm _emit 0x66 __asm _emit 0x08 __asm _emit 0xf7  ; and dword ptr [esi + 8], 0xfffffff7
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], ebp
    __asm _emit 0x89 __asm _emit 0x59 __asm _emit 0x10  ; mov dword ptr [ecx + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x14  ; mov dword ptr [ecx + 0x14], ebp
    __asm _emit 0x8b __asm _emit 0x37  ; mov esi, dword ptr [edi]
    __asm _emit 0x89 __asm _emit 0x71 __asm _emit 0x04  ; mov dword ptr [ecx + 4], esi
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x1cf], 1
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov ecx, dword ptr [esp + 0x28]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x04  ; add edi, 4
    __asm _emit 0x49  ; dec ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ecx
    __asm _emit 0x75 __asm _emit 0xa2  ; jne 0x100a8650
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0xc3  ; ret 
}

// 0x000a86c0
void* __cdecl ObjectSaveMaterials(void* atomic, void* object)
{
    ObjectRwAtomicPrefix* a = (ObjectRwAtomicPrefix*)atomic;
    if (a->object.type != ObjectRwAtomicType || !a->geometry)
        return atomic;
    CObject* state = (CObject*)object;
    if (!state)
        return atomic;
    int count = a->geometry->materialList.count;
    if (count > 16)
        count = 16;
    state->materials.savedGeometryFlags = a->geometry->flags;
    for (int i = 0; i < count; ++i)
    {
        ObjectRwMaterialPrefix* material = a->geometry->materialList.materials[i];
        if (!material)
            continue;
        state->materials.savedTextures[i] = material->texture;
        memcpy(&state->materials.savedColors[i], &material->color, sizeof(material->color));
    }
    state->materials.snapshotValid = 1;
    return atomic;
}

// 0x000a8740
void* __cdecl ObjectRestoreMaterials(void* atomic, void* object)
{
    ObjectRwAtomicPrefix* a = (ObjectRwAtomicPrefix*)atomic;
    if (a->object.type != ObjectRwAtomicType || !a->geometry)
        return atomic;
    CObject* state = (CObject*)object;
    if (!state)
        return atomic;
    int count = a->geometry->materialList.count;
    if (count > 16)
        count = 16;
    for (int i = 0; i < count; ++i)
    {
        ObjectRwMaterialPrefix* material = a->geometry->materialList.materials[i];
        if (!material)
            continue;
        if (state->materials.textures[i] && material->texture != state->materials.savedTextures[i])
            material->texture = state->materials.savedTextures[i];
        if (state->materials.colorsChanged && state->materials.colors[i])
            memcpy(&material->color, &state->materials.savedColors[i], sizeof(material->color));
    }
    a->geometry->flags = state->materials.savedGeometryFlags;
    state->materials.colorsChanged = 0;
    state->materials.texturesChanged = 0;
    return atomic;
}

// 0x000a87f0
void CObject::ProcessMaterials()
{
    BYTE* state = (BYTE*)this;
    if (!hasMaterials)
        return;
    BYTE* rw = (BYTE*)GetRwObject();
    if (!rw)
        return;
    if (materials.rwObject != rw)
    {
        materials.snapshotValid = 0;
        void* frame = ((ObjectRwObjectPrefix*)rw)->parent;
        if (!frame)
            return;
        GameRwForAllFrameObjects(frame, ObjectSaveMaterials, this);
        materials.rwObject = rw;
        materialPassState = 0;
        return;
    }
    g_deviceMaterialOverrideEnabled = 1;
    g_deviceMaterialOverrides = state;
    void* frame = ((ObjectRwObjectPrefix*)rw)->parent;
    if (frame)
        GameRwForAllFrameObjects(frame, ObjectApplyMaterials, this);
}

// 0x000a8870
bool CObject::GetMaterialSize(int code, int* width, int* height)
{
    switch (code)
    {
        case 10:
            *width = 32;
            *height = 32;
            return true;
        case 20:
            *width = 64;
            *height = 32;
            return true;
        case 30:
            *width = 64;
            *height = 64;
            return true;
        case 40:
            *width = 128;
            *height = 32;
            return true;
        case 50:
            *width = 128;
            *height = 64;
            return true;
        case 60:
            *width = 128;
            *height = 128;
            return true;
        case 70:
            *width = 256;
            *height = 32;
            return true;
        case 80:
            *width = 256;
            *height = 64;
            return true;
        case 90:
            *width = 256;
            *height = 128;
            return true;
        case 100:
            *width = 256;
            *height = 256;
            return true;
        case 110:
            *width = 512;
            *height = 64;
            return true;
        case 120:
            *width = 512;
            *height = 128;
            return true;
        case 130:
            *width = 512;
            *height = 256;
            return true;
        case 140:
            *width = 512;
            *height = 512;
            return true;
        default:
            return false;
    }
}

// 0x000a8ac0
void CObject::ShutdownMaterialText()
{
    for (int i = 0; i < 16; ++i)
    {
        IDirect3DTexture9*& texture = materials.renderedText[i];
        if (texture)
        {
            texture->Release();
            texture = 0;
            materials.textProcessed[i] = 0;
        }
    }
}

// 0x000a8b00
void* __cdecl ObjectFrameIdentity(void* object, void*)
{
    return object;
}

// 0x000a8b10
void CObject::ProcessFrameObjectsOnce()
{
    BYTE* rw = (BYTE*)GetRwObject();
    if (!rw || materials.frameObjectsProcessed)
        return;
    void* frame = ((ObjectRwObjectPrefix*)rw)->parent;
    if (!frame)
        return;
    GameRwForAllFrameObjects(frame, ObjectFrameIdentity, this);
    materials.frameObjectsProcessed = 1;
}

// Name follows the DL API map; original SA-MP spelling unconfirmed.
// 0x000a8b50
void CObject::Render()
{
    if (!m_pEntity)
        return;
    DWORD vtable = m_pEntity->vtable;
    if (vtable == 0x863c40)
        return;
    DWORD table = vtable;
    void* backend = m_pGameEntity;
    // GTA PreRender(slot17), then CRenderer::RenderOneNonRoad on the captured backend.
    // clang-format off
    __asm {
        mov eax,table
        mov ecx,backend
        call dword ptr [eax+0x44]
        push backend
        mov edx,0x553260
        call edx
        pop edx
    }
    // clang-format on
}

// 0x000a8b90
void CObject::ClearModelFlag0()
{
    if (m_pGameEntity && *(DWORD*)m_pGameEntity != 0x863c40)
    {
        BYTE* info = (BYTE*)GameGetModelInfo(modelIndex);
        if (info)
            *(DWORD*)(info + 0x12) &= 0xfffffffe;
    }
}

// 0x000a8bc0
void CObject::UpdateCachedCentre()
{
    // GTA SA virtual address: excluded backend vtable 0x00863c40.
    if (m_pGameEntity && *(DWORD*)m_pGameEntity != 0x863c40)
    {
        CMatrix matrix;
        GetMatrix(&matrix);
        CVector centre;
        if (GameGetModelCollisionCentre(modelIndex, &centre))
            GameTransformPoint(&worldCentre, &matrix, &centre);
        else
        {
            worldCentre.x = matrix.position.x;
            worldCentre.y = matrix.position.y;
            worldCentre.z = matrix.position.z;
        }
    }
}

// Descriptive recovered lighting operation; original SA-MP spelling unconfirmed.
// 0x000a8c30
void CObject::SetupLighting()
{
    if (m_pEntity && m_pEntity->vtable != 0x863c40)
    {
        *(DWORD*)((BYTE*)m_pGameEntity + 0x1c) |= 0x10000000;
        DWORD table = m_pEntity->vtable;
        void* backend = m_pGameEntity;
        // GTA SetupLighting(slot19); reload backend after publishing bLightObject.
        // clang-format off
        __asm {
            mov eax,table
            mov ecx,backend
            call dword ptr [eax+0x4c]
        }
        // clang-format on
        // This marks entering the call, regardless of the GTA boolean result.
        lightingPassEntered = 1;
    }
}

// Descriptive recovered lighting operation; original SA-MP spelling unconfirmed.
// 0x000a8c70
void CObject::RemoveLighting()
{
    if (m_pEntity && m_pEntity->vtable != 0x863c40 && lightingPassEntered)
    {
        DWORD table = m_pEntity->vtable;
        void* backend = m_pGameEntity;
        // GTA RemoveLighting(slot20), with native callee-popped reset word1.
        // clang-format off
        __asm {
            push 1
            mov eax,table
            mov ecx,backend
            call dword ptr [eax+0x50]
        }
        // clang-format on
        lightingPassEntered = 0;
    }
}

// 0x000a8cc0
bool CObject::HasRwFrameFlag8()
{
    if (!m_pGameEntity || *(DWORD*)m_pGameEntity == 0x863c40)
        return false;
    BYTE* rw = (BYTE*)GetRwObject();
    if (!rw)
        return false;
    // Native follows parent, then requires an atomic (type1), not a frame(type0).
    // Preserve that unusual path instead of treating the parent as a normal RwFrame.
    ObjectRwAtomicPrefix* parent = (ObjectRwAtomicPrefix*)((ObjectRwObjectPrefix*)rw)->parent;
    if (!parent || parent->object.type != ObjectRwAtomicType)
        return false;
    ObjectRwGeometryPrefix* geometry = parent->geometry;
    if (geometry && (geometry->flags & ObjectRwGeometryPrelit))
        return true;
    return false;
}

// 0x000a8d00
CObject::CObject(int model, float x, float y, float z, CVector rotation, float drawDistance, BYTE lightingRequest, BYTE firstHour, BYTE lastHour) : CEntity()
{
    DWORD handle = 0;
    attachedVehicle = 0xffff;
    attachedObject = 0xffff;
    lightingPassRequested = lightingRequest;
    m_pGameEntity = 0;
    m_nHandle = 0;
    attachmentOffset.x = 0;
    attachmentOffset.y = 0;
    attachmentOffset.z = 0;
    attachmentRotation.x = 0;
    attachmentRotation.y = 0;
    attachmentRotation.z = 0;
    attachmentRotationSync = 1;
    unknown1b4 = 0;
    lightingPassEntered = 0;
    unknownb9 = 0;
    unknownba = 0;
    cameraCollisionDisabled = 0;
    timeVisibilityEnabled = 0;
    visibilityStartHour = 0;
    visibilityEndHour = 0;
    if (firstHour || lastHour)
    {
        timeVisibilityEnabled = 1;
        visibilityStartHour = firstHour;
        visibilityEndHour = lastHour;
    }
    if (!GameModelQueryB4170(model))
        model = 18631;
    void* info = GameGetModelInfo(model);
    drawLast = (GameGetModelFlagsByte(model) >> 1) & 1;
    if (drawDistance != 0.0f && info && GameIsObjectModelInfo(info))
        GameSetModelDrawDistance(info, drawDistance);
    if (model < 0)
    {
        // GTA SA virtual address: native negative-model create patch.
        UnFuck((void*)0x46977f, 1);
        *(BYTE*)0x46977f = 0x75;
    }
    Scripting::ProcessCommand(&g_objectCreateCommand, model, (double)x, (double)y, (double)z, &handle);
    if (model < 0)
        *(BYTE*)0x46977f = 0x7d;
    if (handle && GamePoolObjectGetAt(handle))
    {
        m_pGameEntity = GamePoolObjectGetAt(handle);
        m_nHandle = handle;
        backendCreationMarker = 1;
        motionFlags = 0;
        moveSpeed = 0.0f;
        unknown1b6[0] = 0;
        lastMoveTick = 0;
        modelIndex = model;
        if (GameIsObjectModelInfo(info))
        {
            usesModelDrawDistance = 1;
            streamingDistance = GameGetModelDrawDistance(info);
        }
        else
        {
            usesModelDrawDistance = 0;
            memcpy(&streamingDistance, &drawDistance, 4);
        }
        GetMatrix(&baseMatrix);
        baseMatrix.position.x = x;
        baseMatrix.position.y = y;
        baseMatrix.position.z = z;
        SetMatrix(baseMatrix);
        SetRotation(&rotation);
        SetBackendHighFlag();
        renderReady = 0;
        streamingHideCount = 0;
        collisionRadius = GameGetModelCollisionRadius(model);
        UpdateCachedCentre();
    }
    materialPassState = 0;
    materials.frameObjectsProcessed = 0;
    hasMaterials = 0;
    materials.snapshotValid = 0;
    materials.rwObject = 0;
    materials.texturesChanged = 0;
    materials.colorsChanged = 0;
    materials.savedGeometryFlags = 0;
    unknown1195 = 0;
    for (int i = 0; i < 16; ++i)
    {
        materials.savedTextures[i] = 0;
        materials.textures[i] = 0;
        materials.colors[i] = 0;
        materials.savedColors[i] = 0;
        materials.types[i] = 0;
        materials.textProcessed[i] = 0;
        memset(&materials.textInfo[i], 0, sizeof(materials.textInfo[i]));
        materials.text[i] = 0;
        materials.rasterField34[i] = 0;
        materials.renderedText[i] = 0;
    }
}

// 0x000a9020
// 0x000a9cf0 scalar deleting destructor
CObject::~CObject()
{
    BYTE* state = (BYTE*)this;
    m_pGameEntity = GamePoolObjectGetAt(m_nHandle);
    // Native deliberately skips resource cleanup with no valid backend or on quit.
    if (!m_pGameEntity || *(DWORD*)m_pGameEntity == 0x863c40 || g_clientQuitRequested)
        return;
    if (GetRwObject())
        DeleteRwObject();
    Scripting::ProcessCommand(&g_objectDestroyCommand, m_nHandle);
    int model = modelIndex;
    if (model < 0 || !GameGetModelReferenceCount(model))
        g_pGame->ReleaseModel(modelIndex, 0);
    if (hasMaterials)
    {
        ShutdownMaterialText();
        for (int i = 0; i < 16; ++i)
        {
            void** texture = &materials.textures[i];
            if (*texture && *texture != g_objectSharedMaterialTexture)
            {
                GameDestroyTextDrawTexture(*texture);
                IDirect3DTexture9* raster = materials.rasterField34[i];
                *texture = 0;
                if (raster)
                    materials.rasterField34[i] = 0;
            }
            char** text = &materials.text[i];
            if (*text)
            {
                free(*text);
                *text = 0;
            }
        }
        if (g_deviceMaterialOverrides == state)
        {
            g_deviceMaterialOverrides = 0;
            g_deviceMaterialOverrideEnabled = 0;
        }
    }
}

// 0x000a9150
void CObject::ProcessStreaming()
{
    renderReady = 0;
    bool timeHidden = false;
    if (timeVisibilityEnabled && !IsTimeVisible())
        timeHidden = true;
    cameraDistance = GetDistanceToCamera();
    if (!(cameraDistance > streamingDistance) && !timeHidden)
    {
        if (!GetRwObject())
        {
            if (!g_pGame->IsModelAvailable(modelIndex))
            {
                g_pGame->RequestModel(modelIndex, 2);
                return;
            }
            SetModelIndex(modelIndex);
        }
        if (GetRwObject())
        {
            renderReady = 1;
            streamingHideCount = 0;
            ClearModelFlag0();
        }
    }
    else if (GetRwObject())
    {
        DWORD count = ++streamingHideCount;
        if (count == 1000)
        {
            DeleteRwObject();
            streamingHideCount = 0;
            int model = modelIndex;
            if (model > 0 && !GameGetModelReferenceCount(model))
                g_pGame->ReleaseModel(modelIndex, 0);
        }
    }
}

// 0x000a9240
void CObject::Process(float elapsedSeconds)
{
    if (!hasMaterials && !(streamingDistance > g_objectStreamingNearDistance) && !timeVisibilityEnabled)
    {
        if (!GetRwObject() && g_pGame->GetPlayerPed()->IsInVehicle())
        {
            if (GetDistanceToCamera() < streamingDistance - g_objectStreamingVehicleMargin && !g_pGame->IsModelAvailable(modelIndex))
                g_pGame->RequestModel(modelIndex, 2);
        }
    }
    else
        ProcessStreaming();
    WORD vehicle = attachedVehicle;
    if (vehicle != 0xffff)
    {
        if (!g_pNetGame)
            return;
        CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
        CVehiclePool* pool = pools->vehicles;
        if (!pool || vehicle >= 2000 || !pool->m_bNotEmpty[vehicle])
            return;
        CVehicle* attached = pool->m_pObjects[vehicle];
        if (attached && ((CEntity*)attached)->DoesExist())
            AttachToVehicle(attached);
        return;
    }
    WORD object = attachedObject;
    if (object != 0xffff)
    {
        if (!g_pNetGame)
            return;
        CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
        CObjectPool* pool = pools->objects;
        if (!pool)
            return;
        CObject* attached = (CObject*)pool->Get(object);
        if (attached)
            AttachToObject(attached);
        return;
    }
    if (!(motionFlags & 1))
        return;
    CMatrix matrix;
    CVector old;
    float step, remaining, clockDistance, travelled;
    {
        CVector zero = {0, 0, 0};
        GetMatrix(&matrix);
        step = elapsedSeconds * moveSpeed;
        remaining = GetDistanceToTarget(&matrix);
        DWORD now = RakNet::GetTime();
        int elapsedTicks = (int)(now - moveStartTick);
        clockDistance = ((float)elapsedTicks * 0.001f) * moveSpeed;
        lastMoveTick = now;
        old = matrix.position;
        travelled = moveDistance - remaining;
        if (step >= remaining)
        {
            SetSpeed(zero);
            SetTurnSpeed(zero);
            matrix.position.x = targetMatrix.position.x;
            matrix.position.y = targetMatrix.position.y;
            matrix.position.z = targetMatrix.position.z;
            if (rotationEnabled)
                GameQuaternionToMatrix(&targetQuaternion, &matrix);
            ApplyMatrix(matrix);
            Stop();
            return;
        }
    }
    if (!(elapsedSeconds > 0.0))
        return;
    float reciprocal = 1.0f / (remaining / step);
    {
        CVector delta;
        delta.x = (targetMatrix.position.x - matrix.position.x) * reciprocal;
        delta.y = (targetMatrix.position.y - matrix.position.y) * reciprocal;
        delta.z = (targetMatrix.position.z - matrix.position.z) * reciprocal;
        delta.x += matrix.position.x;
        matrix.position.x = delta.x;
        delta.y += matrix.position.y;
        matrix.position.y = delta.y;
        delta.z += matrix.position.z;
        matrix.position.z = delta.z;
    }
    float progress = 1.0f - remaining / moveDistance;
    float remainingFraction = remaining / moveDistance;
    CVector speed;
    float inverseElapsed = 1.0f / elapsedSeconds;
    speed.x = (matrix.position.x - old.x) * inverseElapsed;
    speed.y = (matrix.position.y - old.y) * inverseElapsed;
    speed.z = (matrix.position.z - old.z) * inverseElapsed;
    speed.x *= 0.02f;
    speed.y *= 0.02f;
    speed.z *= 0.02f;
    if (FloatOffset(clockDistance, travelled) > 0.1f)
    {
        if (clockDistance > travelled)
        {
            float correction = (clockDistance - travelled) * 0.1f + 1.0f;
            speed.x *= correction;
            speed.y *= correction;
            speed.z *= correction;
        }
        else if (travelled > clockDistance)
        {
            float correction = 1.0f - (travelled - clockDistance) * 0.1f;
            speed.x *= correction;
            speed.y *= correction;
            speed.z *= correction;
        }
    }
    SetSpeed(speed);
    ApplyLinearSpeed();
    CMatrix current;
    if (rotationEnabled)
    {
        float x, y, z;
        GetEulerInverted(&x, &y, &z);
        float desired = targetEuler.z - remainingFraction * angleDelta.z;
        CVector turn;
        turn.z = GetAngleDifference(z, desired) * g_objectTurnVelocityScale;
        turn.x = 0;
        turn.y = 0;
        if (turn.z > 0.001f)
            turn.z = 0.001f;
        else if (turn.z < g_objectNegativeTurnVelocityLimit)
            turn.z = g_objectNegativeTurnVelocityLimit;
        SetTurnSpeed(turn);
        GetMatrix(&current);
        GameQuaternionSlerp(&interpolatedQuaternion, &startQuaternion, &targetQuaternion, progress);
        GameQuaternionNormalize(&interpolatedQuaternion);
        GameQuaternionToMatrix(&interpolatedQuaternion, &current);
        ApplyMatrix(current);
    }
    else
    {
        GetMatrix(&current);
        ApplyMatrix(current);
    }
}

// 0x000a97c0
void CObject::Move(float positionX, float positionY, float positionZ, float speed, float rotationX, float rotationY, float rotationZ)
{
    CMatrix matrix;
    GetMatrix(&matrix);
    if (motionFlags & 1)
    {
        Stop();
        matrix.position.x = targetMatrix.position.x;
        matrix.position.y = targetMatrix.position.y;
        matrix.position.z = targetMatrix.position.z;
        if (rotationEnabled)
            GameQuaternionToMatrix(&targetQuaternion, &matrix);
        ApplyMatrix(matrix);
    }
    DWORD tick = RakNet::GetTime();
    moveStartTick = tick;
    targetMatrix.position.x = positionX;
    targetMatrix.position.y = positionY;
    targetMatrix.position.z = positionZ;
    moveSpeed = speed;
    motionFlags |= 1;
    if (rotationX > g_objectMotionRotationSentinel && rotationY > g_objectMotionRotationSentinel && rotationZ > g_objectMotionRotationSentinel)
    {
        rotationEnabled = 1;
        float x, y, z;
        GetEulerInverted(&x, &y, &z);
        targetEuler.x = GameNormalizeAngle(rotationY);
        targetEuler.y = GameNormalizeAngle(rotationX);
        targetEuler.z = GameNormalizeAngle(rotationZ);
        angleDelta.x = GetAngleDifference(x, targetEuler.x);
        angleDelta.y = GetAngleDifference(y, targetEuler.y);
        angleDelta.z = GetAngleDifference(z, targetEuler.z);
        Rotate(rotationX, rotationY, rotationZ);
        CMatrix rotated;
        GetMatrix(&rotated);
        GameQuaternionFromMatrix(&rotated, &startQuaternion);
        GameQuaternionFromMatrix(&targetMatrix, &targetQuaternion);
        GameQuaternionNormalize(&startQuaternion);
        GameQuaternionNormalize(&targetQuaternion);
    }
    else
        rotationEnabled = 0;
    moveDistance = GetDistanceToPoint(targetMatrix.position.x, targetMatrix.position.y, targetMatrix.position.z);
    if (g_pNetGame)
    {
        CNetGamePools* pools = ((CNetGame*)g_pNetGame)->pools;
        CPlayerPool* players = pools->players;
        if (players)
            players->GetLocalPlayer()->ProcessSurfing();
    }
    ClearBackendFlag8();
}

// 0x000a9a20
void CObject::BeforeMaterialRender()
{
    if (hasMaterials && materialPassState)
    {
        ProcessMaterials();
        if (lightingPassRequested)
            SetupLighting();
    }
    materialPassState = 1;
}

// 0x000a9a60
void CObject::AfterMaterialRender()
{
    if (!hasMaterials)
        return;
    if (lightingPassRequested)
        RemoveLighting();
    g_deviceMaterialOverrideEnabled = 0;
    g_deviceMaterialOverrides = 0;
    if (!materials.texturesChanged && !materials.colorsChanged)
        return;
    BYTE* rw = (BYTE*)GetRwObject();
    if (!rw || materials.rwObject != rw)
        return;
    void* frame = ((ObjectRwObjectPrefix*)rw)->parent;
    if (frame)
        GameRwForAllFrameObjects(frame, ObjectRestoreMaterials, this);
}

// 0x000a9ad0
void CObject::ConstructMaterialText()
{
    for (int i = 0; i < 16; ++i)
    {
        ObjectMaterialTextInfo& info = materials.textInfo[i];
        if (materials.textures[i] && materials.types[i] == 2 && !materials.textProcessed[i])
        {
            int width, height;
            if (GetMaterialSize(info.size, &width, &height))
            {
                materials.renderedText[i] =
                    g_deviceMaterialText->Create(materials.text[i], info.font, info.fontSize, width, height, info.fontColor, info.backgroundColor, info.bold, info.alignment);
                // Native records the attempt even if Create returned NULL.
                materials.textProcessed[i] = 1;
            }
        }
    }
}

// Name follows the DL API map; original SA-MP spelling unconfirmed.
// 0x000a9b80
void CObject::Draw()
{
    // GTA SA virtual address: excluded backend vtable.
    if (!m_pGameEntity || *(DWORD*)m_pGameEntity == 0x863c40 || !GetRwObject())
        return;
    UpdateCachedCentre();
    CCamera* camera = *(CCamera**)((BYTE*)g_pGame + 4);
    CVector* centre = &worldCentre;
    float* radius = &collisionRadius;
    if (!(camera->GetDistanceToPoint(centre) < *radius) && !GameTestCameraSphere(centre, *radius))
        return;
    if (drawLast)
    {
        // GTA SA virtual address: native weather/render state gate.
        if (*(DWORD*)0xb72914 || (GameGetModelFlagsByte(modelIndex) & 8))
            ClientSetRenderState(30, 0);
        else
            ClientSetRenderState(30, 100);
    }
    if (GameGetModelFlagsByte(modelIndex) & 0x40)
        ClientSetRenderState(20, 2);
    else
        ClientSetRenderState(20, 1);
    if (hasMaterials && materialPassState)
        ProcessMaterials();
    GameSetupD3DFog(1);
    if (hasMaterials && materials.colorsChanged)
    {
        if (cameraDistance < g_objectRenderDistanceThreshold)
        {
            SetupLighting();
            GameRwRenderObject(GetRwObject());
            RemoveLighting();
        }
        else
            GameRwRenderObject(GetRwObject());
    }
    else if (cameraDistance < g_objectRenderDistanceThreshold)
        Render();
    else
        GameRwRenderObject(GetRwObject());
    if (hasMaterials && materialPassState)
        AfterMaterialRender();
    g_objectRenderFlag = 0;
    materialPassState = 1;
}

// Out-of-line copies the original keeps (nothing calls them); transcribed (see tools: asmgen.py).
// 0x00017750
__declspec(naked) void CObject::DisableCameraCollision()
{
    __asm _emit 0xc6 __asm _emit 0x41 __asm _emit 0x53 __asm _emit 0x01  ; mov byte ptr [ecx + 0x53], 1
    __asm _emit 0xc3  ; ret
}
