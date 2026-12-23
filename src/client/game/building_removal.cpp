#include "game/building_removal.h"
#include "game/hooks.h"
#include "NetworkTypes.h"
#include "game/game.h"
#include "gui.h"
#include <math.h>
// 0x000ec310
extern __declspec(selectany) const float g_buildingRemovalDrop = 2000.0f;
// 0x000ec314
extern __declspec(selectany) const float g_buildingLodCoordinateScale = 0.25f;
// 0x0014af68
__declspec(selectany) BuildingRemovalRecord g_buildingRemovalRecords[1000];
// 0x0014fd88
__declspec(selectany) int g_buildingRemovalCount;

// Hidden entities are moved to an unused interior far below the map.
const BYTE HIDDEN_ENTITY_AREA = 1;

// 0x0009cff0
void GameHideObjectEntity(void* hidden)
{
    GtaEntity* entity = (GtaEntity*)hidden;
    entity->areaCode = HIDDEN_ENTITY_AREA;
    entity->position.z -= g_buildingRemovalDrop;
    if (entity->matrix)
        entity->matrix->position.z -= g_buildingRemovalDrop;
}

// 0x0009d020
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

// 0x0009d050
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
const int GTA_DUMMY_COUNT = 4000;
const int GTA_OBJECT_COUNT = 3000;
const int GTA_OBJECT_SIZE = 412;

// 0x0009d0c0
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

// 0x0009d180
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

// 0x0009d340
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

// 0x0009d3d0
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
