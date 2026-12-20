#include "game/building_removal.h"
#include "game/hooks.h"
#include "NetworkTypes.h"
#include "game/game.h"
#include "gui.h"
#include <math.h>
// 0x0011e338
extern __declspec(selectany) const float g_buildingRemovalDrop = 2000.0f;
// 0x0011e33c
extern __declspec(selectany) const float g_buildingLodCoordinateScale = 0.25f;
// 0x00188df8
__declspec(selectany) BuildingRemovalRecord g_buildingRemovalRecords[1000];
// 0x0018dc18
__declspec(selectany) int g_buildingRemovalCount;
// 0x0018dc1c
__declspec(selectany) FILE* g_debugPlacementFile;
// 0x0011e3d8
extern __declspec(selectany) const char g_debugPlacementFilename[] = "c:\\0\\lc2sa_LoadObjectInstance_1_noipllods_Zonly_Q2E.txt";
// 0x0011e3a8
extern __declspec(selectany) const char g_debugPlacementFormat[] = "%d,%.7f,%.7f,%.7f,%.5f,%.5f,%.5f,%.2f,%u,%X\n";
// 0x0011e340
extern __declspec(selectany) const char g_debugEntityPlacementFormat[] = "%u,%.5f,%.5f,%.5f,0.0,0.0,%.5f,%.5f\n";
// 0x0011d7c0
extern __declspec(selectany) const double g_debugEulerNegativeOne = -1.0;
// 0x0011e36c
extern __declspec(selectany) const float g_debugPlacementMaxDrawDistance = 299.0f;
// 0x0011e368
extern __declspec(selectany) const float g_debugPlacementMaxZ = 500.0f;
// CRT helper uses x87 ST0 for its argument/result, rather than a C stack argument.
extern "C" void __cdecl _CIasin();
// 0x0011e370
extern __declspec(selectany) const char g_debugAllBuildingsFilename[] = "c:\\0\\AllBuildingsLC2SA_1_raw_nolod_noint.txt";

// 0x0009ca80
void GameHideObjectEntity(void* entity)
{
    // Native keeps the C++ abs(double) helper this unit references.
    if (0)
        abs(0.0);
    BYTE* object = (BYTE*)entity;
    object[0x2f] = 1;
    *(float*)(object + 0xc) -= g_buildingRemovalDrop;
    BYTE* matrix = *(BYTE**)(object + 0x14);
    if (matrix)
        *(float*)(matrix + 0x38) -= g_buildingRemovalDrop;
}

// 0x0009cab0
void GameHideBuildingEntity(void* entity)
{
    BYTE* building = (BYTE*)entity;
    if (building)
    {
        building[0x2f] = 1;
        *(float*)(building + 0xc) -= g_buildingRemovalDrop;
        BYTE* matrix = *(BYTE**)(building + 0x14);
        if (matrix)
            *(float*)(matrix + 0x38) -= g_buildingRemovalDrop;
    }
}

// 0x0009cae0
BOOL GameShouldSuppressMarker(int model, float x, float y, float z)
{
    int index = 0;
    if (g_buildingRemovalCount)
    {
        do
        {
            if (g_buildingRemovalRecords[index].model == -1 || model == g_buildingRemovalRecords[index].model)
            {
                if (GameDistanceBetweenPoints(x, y, z, g_buildingRemovalRecords[index].x, g_buildingRemovalRecords[index].y, g_buildingRemovalRecords[index].z) <= g_buildingRemovalRecords[index].radius)
                    return TRUE;
            }
            ++index;
        }
        while (index != g_buildingRemovalCount);
    }
    return FALSE;
}

// 0x0009cb50
void GameRemoveLodBuildings(float x, float y, float z, float radius)
{
    // GTA SA virtual addresses: count 0x00c73f98, inline 18-byte records 0x00c73fa0.
    struct LodRecord
    {
        short x, y, z;
        short unknown[3];
        BYTE tail[6];
    };
    int count = *(int*)0xc73f98;
    LodRecord* records = (LodRecord*)0xc73fa0;
    for (int i = 0; i < count; i++)
    {
        LodRecord* record = &records[i];
        if (GameDistanceBetweenPoints(record->x * g_buildingLodCoordinateScale, record->y * g_buildingLodCoordinateScale, record->z * g_buildingLodCoordinateScale, x, y, z) < radius)
        {
            record->x = 0;
            record->y = 0;
            record->z = 0;
            record->unknown[0] = 0;
            record->unknown[1] = 0;
            record->unknown[2] = 0;
        }
    }
}

// 0x0009cc10
void GameRemoveBuildingsInRange(int model, float x, float y, float z, float radius)
{
    int i;
    BYTE* pool = (BYTE*)GamePoolBuildingGetArray();
    GameRemoveLodBuildings(x, y, z, 500.0f);
    for (i = 0; i < 20000; i++)
    {
        BYTE* entity = pool + i * 56;
        // GTA SA virtual address 0x00863c40 identifies the skipped backend type.
        if (*(DWORD*)entity && *(DWORD*)entity != 0x863c40 && ((int)*(short*)(entity + 0x22) == model || model == -1))
        {
            BYTE* matrix = *(BYTE**)(entity + 0x14);
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(*(float*)(matrix + 0x30), *(float*)(matrix + 0x34), *(float*)(matrix + 0x38), x, y, z);
            else
                distance = GameDistanceBetweenPoints(*(float*)(entity + 4), *(float*)(entity + 8), *(float*)(entity + 0xc), x, y, z);
            if (distance <= radius)
                GameHideBuildingEntity(entity);
        }
    }
    pool = (BYTE*)GamePoolDummyGetArray();
    for (i = 0; i < 16000; i++)
    {
        BYTE* entity = pool + i * 56;
        // GTA SA virtual address 0x00863c40 identifies the skipped backend type.
        if (*(DWORD*)entity && *(DWORD*)entity != 0x863c40 && ((int)*(short*)(entity + 0x22) == model || model == -1))
        {
            BYTE* matrix = *(BYTE**)(entity + 0x14);
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(*(float*)(matrix + 0x30), *(float*)(matrix + 0x34), *(float*)(matrix + 0x38), x, y, z);
            else
                distance = GameDistanceBetweenPoints(*(float*)(entity + 4), *(float*)(entity + 8), *(float*)(entity + 0xc), x, y, z);
            if (distance <= radius)
                GameHideBuildingEntity(entity);
        }
    }
    pool = (BYTE*)GamePoolObjectGetArray();
    for (i = 0; i < 3100; i++)
    {
        BYTE* entity = pool + i * 412;
        // GTA SA virtual address 0x00863c40 identifies the skipped backend type.
        if (*(DWORD*)entity && *(DWORD*)entity != 0x863c40 && ((int)*(short*)(entity + 0x22) == model || model == -1))
        {
            BYTE* matrix = *(BYTE**)(entity + 0x14);
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(*(float*)(matrix + 0x30), *(float*)(matrix + 0x34), *(float*)(matrix + 0x38), x, y, z);
            else
                distance = GameDistanceBetweenPoints(*(float*)(entity + 4), *(float*)(entity + 8), *(float*)(entity + 0xc), x, y, z);
            if (distance <= radius)
                GameHideObjectEntity(entity);
        }
    }
}

// 0x0009cdd0
void GameHideAllWorldEntities()
{
    BYTE* cursor = (BYTE*)GamePoolBuildingGetArray();
    for (int count = 20000; count; --count, cursor += 56)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameHideBuildingEntity(cursor);
    cursor = (BYTE*)GamePoolDummyGetArray();
    for (int count = 16000; count; --count, cursor += 56)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameHideBuildingEntity(cursor);
    cursor = (BYTE*)GamePoolObjectGetArray();
    for (int count = 3100; count; --count, cursor += 412)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameHideObjectEntity(cursor);
    g_hookSuppressAllMarkers = 1;
}

// 0x0009ce60
void GameDebugWriteEntityPlacement(void* entity, FILE* file)
{
    if (!entity)
        return;
    BYTE* backend = (BYTE*)entity;
    float heading;
    CVector position;
    if (*(CMatrix**)(backend + 0x14))
    {
        heading = (float)atan2(-(*(CMatrix**)(backend + 0x14))->up.x, (*(CMatrix**)(backend + 0x14))->up.y) * 57.2957763671875f;
        if (heading < 0.0f)
            heading += 360.0f;
        else if (heading >= 360.0f)
            heading -= 360.0f;
        position.x = (*(CMatrix**)(backend + 0x14))->position.x;
        position.y = (*(CMatrix**)(backend + 0x14))->position.y;
        position.z = (*(CMatrix**)(backend + 0x14))->position.z;
    }
    else
    {
        heading = *(float*)(backend + 0x10) * 57.2957763671875f;
        position.x = *(float*)(backend + 4);
        position.y = *(float*)(backend + 8);
        position.z = *(float*)(backend + 12);
    }
    float distance = GameGetModelDrawDistance(GameGetModelInfo(*(short*)(backend + 0x22)));
    if (distance <= g_debugPlacementMaxDrawDistance && position.z < g_debugPlacementMaxZ)
        fprintf(file, g_debugEntityPlacementFormat, (DWORD)(int)*(short*)(backend + 0x22), (double)position.x, (double)position.y, (double)position.z,
                (double)heading, (double)distance);
}

// 0x0009cf80
void GameDebugExportWorldPlacements()
{
    FILE* file = fopen(g_debugAllBuildingsFilename, (const char*)&g_renderMapClickRpc);
    if (!file)
        return;
    BYTE* cursor = (BYTE*)GamePoolBuildingGetArray();
    for (int count = 20000; count; --count, cursor += 56)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameDebugWriteEntityPlacement(cursor, file);
    cursor = (BYTE*)GamePoolDummyGetArray();
    for (int count = 16000; count; --count, cursor += 56)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameDebugWriteEntityPlacement(cursor, file);
    cursor = (BYTE*)GamePoolObjectGetArray();
    for (int count = 3100; count; --count, cursor += 412)
        if (*(DWORD*)cursor && *(DWORD*)cursor != 0x863c40)
            GameDebugWriteEntityPlacement(cursor, file);
    fclose(file);
}

// Native scalar x,y,z,w inputs; double output order and x87 spill boundaries matter.
// 0x0009d040
__declspec(naked) void GameQuaternionDoubleToEuler(double x, double y, double z, double w, double* roll, double* pitch, double* yaw)
{
    // clang-format off
    __asm {
        sub esp, 0x10
        fld qword ptr [esp + 0x1c]
        mov eax, dword ptr [esp + 0x34]
        fmul qword ptr [esp + 0x1c]
        fstp qword ptr [esp + 8]
        fld qword ptr [esp + 0x1c]
        fmul qword ptr [esp + 0x24]
        fld qword ptr [esp + 0x14]
        fmul qword ptr [esp + 0x2c]
        faddp st(1),st
        fadd st(0), st(0)
        fld qword ptr [esp + 0x14]
        fmul qword ptr [esp + 0x14]
        fadd qword ptr [esp + 8]
        fadd st(0), st(0)
        fsubr g_pedParachuteOne
        fpatan
        fstp qword ptr [eax]
        fld qword ptr [esp + 0x1c]
        fmul qword ptr [esp + 0x2c]
        fld qword ptr [esp + 0x14]
        fmul qword ptr [esp + 0x24]
        fsubp st(1),st
        fadd st(0), st(0)
        fst qword ptr [esp]
        fabs
        fcomp g_pedParachuteOne
        fld qword ptr [esp]
        fnstsw ax
        test ah, 1
        jne native_0009d0b8
        fsin
        mov ecx, dword ptr [esp + 0x38]
        fmul g_aimVectorHalfPi
        fstp qword ptr [ecx]
        jmp native_0009d0c3
    native_0009d0b8:
        call _CIasin
        mov edx, dword ptr [esp + 0x38]
        fstp qword ptr [edx]
    native_0009d0c3:
        fld qword ptr [esp + 0x14]
        mov eax, dword ptr [esp + 0x3c]
        fmul qword ptr [esp + 0x1c]
        fld qword ptr [esp + 0x24]
        fmul qword ptr [esp + 0x2c]
        faddp st(1),st
        fadd st(0), st(0)
        fld qword ptr [esp + 0x24]
        fmul qword ptr [esp + 0x24]
        fadd qword ptr [esp + 8]
        fadd st(0), st(0)
        fsubr g_pedParachuteOne
        fpatan
        fstp qword ptr [eax]
        add esp, 0x10
        ret
    }
    // clang-format on
}

// 0x0009d100
extern "C" char asm_d_107dc3a30b[];
#pragma comment(linker, "/alternatename:_asm_d_107dc3a30b=?g_debugPlacementFile@@3PAU_iobuf@@A") // @0x1018dc1c
extern "C" char asm_d_1591450f97[];
#pragma comment(linker, "/alternatename:_asm_d_1591450f97=__real@42652ee0") // @0x101181b8
extern "C" char asm_d_334dcf1552[];
#pragma comment(linker, "/alternatename:_asm_d_334dcf1552=?g_debugPlacementFormat@@3QBDB") // @0x1011e3a8
extern "C" char asm_d_46bedcb708[];
#pragma comment(linker, "/alternatename:_asm_d_46bedcb708=__real@0000000000000000") // @0x1011ae68
extern "C" char asm_d_4ab3a2a7d7[];
#pragma comment(linker, "/alternatename:_asm_d_4ab3a2a7d7=__real@bff0000000000000") // @0x1011d7c0
extern "C" char asm_d_78749f71a7[];
#pragma comment(linker, "/alternatename:_asm_d_78749f71a7=?g_debugPlacementFilename@@3QBDB") // @0x1011e3d8
extern "C" char asm_d_8fd4fbcca7[];
#pragma comment(linker, "/alternatename:_asm_d_8fd4fbcca7=??_C@_01NOFIACDB@w?$AA@") // @0x1011bbd4
extern "C" void asm_f_018c2cf3dd();
#pragma comment(linker, "/alternatename:_asm_f_018c2cf3dd=?GameGetModelFlagsWord@@YGGH@Z")
extern "C" void asm_f_2e8d58df8a();
#pragma comment(linker, "/alternatename:_asm_f_2e8d58df8a=?GameGetModelDrawDistance@@YGMPBX@Z")
extern "C" void asm_f_96e7b22a13();
#pragma comment(linker, "/alternatename:_asm_f_96e7b22a13=?GameGetModelInfo@@YGPAXH@Z")
extern "C" void asm_f_a92806ff7d();
#pragma comment(linker, "/alternatename:_asm_f_a92806ff7d=_fopen")
extern "C" void asm_f_b9a516fe8a();
#pragma comment(linker, "/alternatename:_asm_f_b9a516fe8a=_fprintf")
extern "C" void asm_f_f0c943a327();
#pragma comment(linker, "/alternatename:_asm_f_f0c943a327=?GameQuaternionDoubleToEuler@@YAXNNNNPAN00@Z")
__declspec(naked) int GameDebugWritePlacementRecord(const GameDebugPlacementRecord* record)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x24  ; sub esp, 0x24
    __asm mov eax, dword ptr [asm_d_107dc3a30b]  ; a11cdc1810
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x75 __asm _emit 0x1f  ; jne 0x1009d132
    __asm push offset asm_d_8fd4fbcca7  ; 68d4bb1110
    __asm push offset asm_d_78749f71a7  ; 68d8e31110
    __asm call asm_f_a92806ff7d
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm mov dword ptr [asm_d_107dc3a30b], eax  ; a31cdc1810
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xcd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1009d1ff
    __asm _emit 0x8b __asm _emit 0x75 __asm _emit 0x08  ; mov esi, dword ptr [ebp + 8]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x0c  ; fld dword ptr [esi + 0xc]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x10  ; fld dword ptr [esi + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x14  ; fld dword ptr [esi + 0x14]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x18  ; fld dword ptr [esi + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x20  ; sub esp, 0x20
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm call asm_f_f0c943a327
    __asm _emit 0xdd __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; fld qword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm fmul qword ptr [asm_d_4ab3a2a7d7]  ; dc0dc0d71110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x2c  ; add esp, 0x2c
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; fstp dword ptr [esp + 0x24]
    __asm call asm_f_96e7b22a13
    __asm _emit 0x50  ; push eax
    __asm call asm_f_2e8d58df8a
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_018c2cf3dd
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x24  ; mov edx, dword ptr [esi + 0x24]
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x7c __asm _emit 0x05  ; jl 0x1009d1a2
    __asm _emit 0xb9 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 1
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd0  ; movzx edx, ax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x38  ; sub esp, 0x38
    __asm mov ecx, dword ptr [asm_d_107dc3a30b]  ; 8b0d1cdc1810
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; fstp qword ptr [esp + 0x30]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60  ; fld dword ptr [esp + 0x60]
    __asm fmul dword ptr [asm_d_1591450f97]  ; d80db8811110
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; fstp qword ptr [esp + 0x28]
    __asm fld qword ptr [asm_d_46bedcb708]  ; dd0568ae1110
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp qword ptr [esp + 0x20]
    __asm fld qword ptr [asm_d_46bedcb708]  ; dd0568ae1110
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_334dcf1552  ; 68a8e31110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_b9a516fe8a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x4c  ; add esp, 0x4c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0009d210
void GameRemoveBuilding(int model, float x, float y, float z, float radius)
{
    GameRemoveBuildingsInRange(model, x, y, z, radius);
    g_buildingRemovalRecords[g_buildingRemovalCount].model = model;
    g_buildingRemovalRecords[g_buildingRemovalCount].x = x;
    g_buildingRemovalRecords[g_buildingRemovalCount].y = y;
    g_buildingRemovalRecords[g_buildingRemovalCount].z = z;
    g_buildingRemovalRecords[g_buildingRemovalCount].radius = radius;
    g_buildingRemovalCount++;
}
