#ifndef SAMP_RECOVERED_GAME_PATCHES_H
#define SAMP_RECOVERED_GAME_PATCHES_H
#include <windows.h>
void GameInstallVehicleDamageFilter();
void GameInstallShotHooks();
extern DWORD g_gameVehicleControlPatched;
extern DWORD g_gameManualVehicleControl;
// Descriptive name: native settings +0x2B selects this patch set.
void GameApplyManualVehicleControlPatches();
extern BYTE g_gamePatchStreamBytes[7];
extern DWORD g_gameBulletBoundMax;
extern DWORD g_gameBulletBoundMin;
extern DWORD g_gameTimeScaleFactor;
extern DWORD g_gameExtendedRange;
extern DWORD g_gameVersionAddressA;
extern DWORD g_gameVersionAddressB;
void GameApplyInGamePatches();
void GameInstallEventOpcodes();
// Native opcode callbacks; the driver path also constructs the local CPed lazily.
void GameSetEventOpcode();
void GamePlayerDriverOpcode();

#pragma pack(push, 1)
struct GamePedModelRecord
{
    DWORD vtable;
    BYTE data[64];
};
struct GameModelRecord32
{
    DWORD vtable;
    BYTE data[28];
};
#pragma pack(pop)
extern DWORD g_gameScanList[40000];
extern GamePedModelRecord g_gamePedModels[319];
extern GameModelRecord32 g_gameModelRecords[20000];
extern BYTE g_gameModelFlags[1024];
void GameRelocateScanList();
void GameRelocatePedModels();
void GameRelocateModelRecords();
void GameRelocateModelFlags();
void GameIncreasePoolLimits();
extern BYTE g_gamePoolPatchOne[7];
extern BYTE g_gamePoolPatchTwo[5];
extern DWORD g_gameModelReferenceSites[14];
extern DWORD g_gameScanDirectUSA[14];
extern DWORD g_gameScanDirectEU[14];
extern DWORD g_gameScanOperandUSA[56];
extern DWORD g_gameScanOperandEU[56];
extern DWORD g_gameScanSecondSites[11];
extern DWORD g_gamePedReferenceSites[4];
extern BYTE g_gameDefaultModelFlags[1024];

// Limit adjusters: they move fixed tables of the game to larger blocks and patch the code that uses them.
void GameWriteCode(DWORD address, const void* data, int size);
void GameRelocateIplTable(int tableSize, int gameVersion);
void GameRelocateTimedObjects(int recordCount);

// Mutable native operand address table; seven entries.
extern DWORD g_gameCount44OperandSites[7];
void GamePatchCount44(DWORD count);
void GameSetFontPatchBytes3();
void GameApplyDebugInitializationPatches();
#endif
