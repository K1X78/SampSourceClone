#ifndef SAMP_GAME_DEBUG_H
#define SAMP_GAME_DEBUG_H
#include <stdio.h>
#include <windows.h>
// Names follow the 0.2x task helper family; DL name lookup is disabled natively.
// The unused task parameter follows that reference; DL consumes no argument.
const char* GameGetTaskName(void* task);
extern const char g_taskNoneName[5];
DWORD GameGetTaskType(void* task);
// Validates the raw GTA vtable range before calling virtual slot +8.
void* GameGetTaskChild(void* task);
struct CVector;
struct KeyPad;
class CCamera;
class CVehicle;
// Descriptive recovery names for the native debug-state setters.
void GameSetDebugState(DWORD first, DWORD second, DWORD stage);
void GameClearDebugState();
extern DWORD g_debugSelectedVehicleModel;
extern KeyPad* g_debugVehicleKeys;
extern CCamera* g_debugVehicleCamera;
extern DWORD g_debugVehicleSelectionActive;
extern CVehicle* g_debugSelectedVehicle;
extern DWORD g_debugSelectionFlagA;
extern DWORD g_debugSelectionFlagB;
extern const char g_debugVehicleSelectText[15];
extern const char g_debugVehicleTypeFormat[8];
void GameRebuildDebugVehicle();
// Historical public name; the body is the native vehicle selector.
void GameDrawDebugEntities();
DWORD __stdcall GameCountUnusedModelSlots();
#endif

// Raw original debug export state; broader flag semantics remain unresolved.
extern BYTE g_debugFlag;
extern float g_debugHeightmapStartX;
extern float g_debugHeightmapStartY;
extern DWORD g_debugHeightmapStage;
extern DWORD g_debugHeightmapFlagCopy;
extern FILE* g_debugHeightmapFile;
extern const char g_debugHeightmapFilename[];
// Existing shared mode storage in custommodels.cpp.
extern const char g_customDownloadWriteMode[];
float GameDebugGroundHeight(const CVector* position);
void GameDebugWriteHeightmap();
void GameDebugOpenHeightmap();
void __stdcall GameSetDebugFlag(BYTE value);

#ifndef SAMP_GAME_DEBUG_PLACEMENT_H
#define SAMP_GAME_DEBUG_PLACEMENT_H
#pragma pack(push, 1)
struct GameDebugPlacementRecord
{
    float x, y, z, qx, qy, qz, qw;
    int model;
    DWORD unknown20;
    int raw24;
};
#pragma pack(pop)
extern FILE* g_debugPlacementFile;
extern const char g_debugPlacementFilename[];
extern const char g_debugPlacementFormat[];
extern const char g_debugEntityPlacementFormat[];
extern const double g_debugEulerNegativeOne;
extern const float g_debugPlacementMaxDrawDistance;
extern const float g_debugPlacementMaxZ;
// Raw GTA backend entity; not a SA-MP CEntity wrapper pointer.
void GameDebugWriteEntityPlacement(void* entity, FILE* file);
int GameDebugWritePlacementRecord(const GameDebugPlacementRecord* record);

#endif

extern DWORD g_debugHeightmapTileEnd;
extern DWORD g_debugHeightmapFinished;
extern DWORD g_debugHeightmapTilePrepared;
extern DWORD g_debugHeightmapWaitFrames;
extern const char g_debugHeightmapBlockFormat[];
extern const char g_debugHeightmapFinishedText[];
void GameDebugSelectHeightmapBlock(int index);
void GameDebugMoveToHeightmapBlock();
void GameDebugProcessHeightmap();

extern void* g_debugRasterSource;
extern void* g_debugRasterResult;
extern void* g_sceneColorRaster;
extern void* g_sceneDepthRaster;
extern void* g_sceneSavedColorRaster;
extern void* g_sceneSavedDepthRaster;
extern const char g_debugAllBuildingsFilename[];
extern const char g_debugRasterFirstFilename[];
extern const char g_debugRasterSecondFilename[];
extern const char g_debugRasterDimensionsFormat[];
void GameDebugExportWorldPlacements();
void GameDebugBindRasterResult();
void GameDebugWriteRasterImage(void* raster, const char* filename);
void GameDebugDumpRasterImages();
