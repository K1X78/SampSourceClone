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

// Hidden entities are moved to an unused interior far below the map.
const BYTE HIDDEN_ENTITY_AREA = 1;

// 0x0009ca80
void GameHideObjectEntity(void* hidden)
{
    GtaEntity* entity = (GtaEntity*)hidden;
    entity->areaCode = HIDDEN_ENTITY_AREA;
    entity->position.z -= g_buildingRemovalDrop;
    if (entity->matrix)
        entity->matrix->position.z -= g_buildingRemovalDrop;
}

// 0x0009cab0
void GameHideBuildingEntity(void* hidden)
{
    GtaEntity* entity = (GtaEntity*)hidden;
    if (entity)
    {
        entity->areaCode = HIDDEN_ENTITY_AREA;
        entity->position.z -= g_buildingRemovalDrop;
        if (entity->matrix)
            entity->matrix->position.z -= g_buildingRemovalDrop;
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

const int GTA_BUILDING_COUNT = 20000;
const int GTA_DUMMY_COUNT = 16000;
const int GTA_OBJECT_COUNT = 3100;
const int GTA_OBJECT_SIZE = 412;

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
    GtaEntity* buildings = (GtaEntity*)GamePoolBuildingGetArray();
    GameRemoveLodBuildings(x, y, z, 500.0f);
    for (i = 0; i < GTA_BUILDING_COUNT; i++)
    {
        GtaEntity* entity = &buildings[i];
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED && (entity->model == model || model == -1))
        {
            CMatrix* matrix = entity->matrix;
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(matrix->position.x, matrix->position.y, matrix->position.z, x, y, z);
            else
                distance = GameDistanceBetweenPoints(entity->position.x, entity->position.y, entity->position.z, x, y, z);
            if (distance <= radius)
                GameHideBuildingEntity(entity);
        }
    }
    GtaEntity* dummies = (GtaEntity*)GamePoolDummyGetArray();
    for (i = 0; i < GTA_DUMMY_COUNT; i++)
    {
        GtaEntity* entity = &dummies[i];
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED && (entity->model == model || model == -1))
        {
            CMatrix* matrix = entity->matrix;
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(matrix->position.x, matrix->position.y, matrix->position.z, x, y, z);
            else
                distance = GameDistanceBetweenPoints(entity->position.x, entity->position.y, entity->position.z, x, y, z);
            if (distance <= radius)
                GameHideBuildingEntity(entity);
        }
    }
    BYTE* objects = (BYTE*)GamePoolObjectGetArray();
    for (i = 0; i < GTA_OBJECT_COUNT; i++)
    {
        GtaEntity* entity = (GtaEntity*)(objects + i * GTA_OBJECT_SIZE);
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED && (entity->model == model || model == -1))
        {
            CMatrix* matrix = entity->matrix;
            float distance;
            if (matrix)
                distance = GameDistanceBetweenPoints(matrix->position.x, matrix->position.y, matrix->position.z, x, y, z);
            else
                distance = GameDistanceBetweenPoints(entity->position.x, entity->position.y, entity->position.z, x, y, z);
            if (distance <= radius)
                GameHideObjectEntity(entity);
        }
    }
}

// 0x0009cdd0
void GameHideAllWorldEntities()
{
    GtaEntity* entity = (GtaEntity*)GamePoolBuildingGetArray();
    for (int count = GTA_BUILDING_COUNT; count; --count, ++entity)
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameHideBuildingEntity(entity);
    entity = (GtaEntity*)GamePoolDummyGetArray();
    for (int count = GTA_DUMMY_COUNT; count; --count, ++entity)
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameHideBuildingEntity(entity);
    entity = (GtaEntity*)GamePoolObjectGetArray();
    for (int count = GTA_OBJECT_COUNT; count; --count, entity = (GtaEntity*)((BYTE*)entity + GTA_OBJECT_SIZE))
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameHideObjectEntity(entity);
    g_hookSuppressAllMarkers = 1;
}

// 0x0009ce60
void GameDebugWriteEntityPlacement(void* placed, FILE* file)
{
    if (!placed)
        return;
    GtaEntity* entity = (GtaEntity*)placed;
    float heading;
    CVector position;
    if (entity->matrix)
    {
        heading = (float)atan2(-entity->matrix->up.x, entity->matrix->up.y) * 57.2957763671875f;
        if (heading < 0.0f)
            heading += 360.0f;
        else if (heading >= 360.0f)
            heading -= 360.0f;
        position.x = entity->matrix->position.x;
        position.y = entity->matrix->position.y;
        position.z = entity->matrix->position.z;
    }
    else
    {
        heading = entity->heading * 57.2957763671875f;
        position.x = entity->position.x;
        position.y = entity->position.y;
        position.z = entity->position.z;
    }
    float distance = GameGetModelDrawDistance(GameGetModelInfo(entity->model));
    if (distance <= g_debugPlacementMaxDrawDistance && position.z < g_debugPlacementMaxZ)
        fprintf(file, g_debugEntityPlacementFormat, (DWORD)entity->model, (double)position.x, (double)position.y, (double)position.z,
                (double)heading, (double)distance);
}

// 0x0009cf80
void GameDebugExportWorldPlacements()
{
    FILE* file = fopen(g_debugAllBuildingsFilename, (const char*)&g_renderMapClickRpc);
    if (!file)
        return;
    GtaEntity* entity = (GtaEntity*)GamePoolBuildingGetArray();
    for (int count = GTA_BUILDING_COUNT; count; --count, ++entity)
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameDebugWriteEntityPlacement(entity, file);
    entity = (GtaEntity*)GamePoolDummyGetArray();
    for (int count = GTA_DUMMY_COUNT; count; --count, ++entity)
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameDebugWriteEntityPlacement(entity, file);
    entity = (GtaEntity*)GamePoolObjectGetArray();
    for (int count = GTA_OBJECT_COUNT; count; --count, entity = (GtaEntity*)((BYTE*)entity + GTA_OBJECT_SIZE))
        if (entity->vtable && entity->vtable != GTA_VTABLE_DELETED)
            GameDebugWriteEntityPlacement(entity, file);
    fclose(file);
}

// Native scalar x,y,z,w inputs; double output order and x87 spill boundaries matter.
// 0x0009d040
void GameQuaternionDoubleToEuler(double x, double y, double z, double w, double* roll, double* pitch, double* yaw)
{
    double yy = y * y;
    *roll = atan2(2.0 * (y * z + x * w), 1.0 - 2.0 * (x * x + yy));
    double sine = 2.0 * (y * w - x * z);
    if (abs(sine) >= 1.0)
        *pitch = sin(sine) * g_aimVectorHalfPi;
    else
        *pitch = asin(sine);
    *yaw = atan2(2.0 * (x * y + z * w), 1.0 - 2.0 * (z * z + yy));
}

struct GameDebugQuaternion
{
    double x, y, z, w;
};

// Appends one "object" line to the placement file.
// 0x0009d100
int GameDebugWritePlacementRecord(const GameDebugPlacementRecord* record)
{
    if (!g_debugPlacementFile)
    {
        // Text mode "w": samp.dll uses the bytes of the RPC id 119 for it.
        g_debugPlacementFile = fopen(g_debugPlacementFilename, (const char*)&g_renderMapClickRpc);
        if (!g_debugPlacementFile)
            return 0;
    }
    GameDebugQuaternion quaternion;
    quaternion.x = record->qx;
    quaternion.y = record->qy;
    quaternion.z = record->qz;
    quaternion.w = record->qw;
    double roll, pitch, yaw;
    GameQuaternionDoubleToEuler(quaternion.x, quaternion.y, quaternion.z, quaternion.w, &roll, &pitch, &yaw);
    CVector rotation;
    rotation.z = (float)(yaw * g_debugEulerNegativeOne);
    float distance = GameGetModelDrawDistance(GameGetModelInfo(record->model));
    WORD flags = GameGetModelFlagsWord(record->model);
    DWORD nonnegative = 0;
    if (record->raw24 >= 0)
        nonnegative = 1;
    fprintf(g_debugPlacementFile, g_debugPlacementFormat, record->model, (double)record->x, (double)record->y, (double)record->z, g_pedParachuteZero, g_pedParachuteZero,
            (double)(rotation.z * 57.2957763671875f), (double)distance, nonnegative, (DWORD)flags);
    return 0;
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
