#include "game/debug.h"
#include "game/keystuff.h"
#include "game/playerped.h"
#include "game/vehicle.h"
#include "main.h"
#include "NetworkTypes.h"
#include "chatwindow.h"
#include "game/hooks.h"
// 0x001518d0
DWORD g_debugHeightmapTileEnd = 0x384;
// 0x001518d4
DWORD g_debugSelectedVehicleModel = 0x190;
// 0x0018dd48
__declspec(selectany) KeyPad* g_debugVehicleKeys;
// 0x0018dd4c
__declspec(selectany) CCamera* g_debugVehicleCamera;
// 0x0018de30
__declspec(selectany) DWORD g_debugVehicleSelectionActive;
// 0x0018de34
__declspec(selectany) CVehicle* g_debugSelectedVehicle;
// 0x0018ddec
__declspec(selectany) DWORD g_debugSelectionFlagA;
// 0x0018ddf0
__declspec(selectany) DWORD g_debugSelectionFlagB;
// 0x0011e530
extern __declspec(selectany) const char g_debugVehicleSelectText[15] = "Vehicle Select";
// 0x0011c198
extern __declspec(selectany) const char g_debugVehicleTypeFormat[8] = "TYPE_%d";
// 0x0018dc20
__declspec(selectany) BYTE g_nativeDebugFlag18DC20;
// 0x0018dd50
__declspec(selectany) float g_debugHeightmapStartX;
// 0x0018dde4
__declspec(selectany) float g_debugHeightmapStartY;
// 0x0018de18
__declspec(selectany) DWORD g_debugHeightmapStage;
// 0x0018de28
__declspec(selectany) DWORD g_debugHeightmapFlagCopy;
// 0x0018de2c
__declspec(selectany) FILE* g_debugHeightmapFile;
// 0x0011e50c
extern __declspec(selectany) const char g_debugHeightmapFilename[] = "c:\\blocks\\SA2_bos.hmap";
// 0x0018de1c
__declspec(selectany) DWORD g_debugHeightmapFinished;
// 0x0018de20
__declspec(selectany) DWORD g_debugHeightmapTilePrepared;
// 0x0018de24
__declspec(selectany) DWORD g_debugHeightmapWaitFrames;
// 0x0011e4d8
extern __declspec(selectany) const char g_debugHeightmapBlockFormat[] = "HM Setup Block: %d Row/Col: %d,%d XY: %.2f,%.2f";
// 0x0011e524
extern __declspec(selectany) const char g_debugHeightmapFinishedText[] = "Finished HM";
// 0x0018dde8
__declspec(selectany) DWORD g_gameDebugStage;

// 0x0009d3a0
void __stdcall GameSetNativeDebugFlag18DC20(BYTE value)
{
    g_nativeDebugFlag18DC20 = value;
}

// 0x0009dba0
void GameDebugSelectHeightmapBlock(int index)
{
    int row = 0;
    if (index > 29) row = index / 30;
    int column = index - row * 30;
    g_debugHeightmapStartX = (float)(column * 200) - g_hookCollisionBoundHigh;
    g_debugHeightmapStartY = g_hookCollisionBoundHigh - (float)(row * 200);
    g_pChat->AddDebugMessage(g_debugHeightmapBlockFormat, index, row, column, g_debugHeightmapStartX, g_debugHeightmapStartY);
}

// 0x0009dc30
void GameDebugMoveToHeightmapBlock()
{
    GameDebugSelectHeightmapBlock((int)g_debugHeightmapFlagCopy);
    CPed* ped = g_pGame->GetPlayerPed();
    ped->Teleport(g_debugHeightmapStartX + g_vehicleTrainSpeedMaximum, g_debugHeightmapStartY - g_vehicleTrainSpeedMaximum, 540.0f);
}

// Ignores GTA result and returns raw collision-position Z, even on failure.
// 0x0009dc80
extern "C" void asm_f_51c1764c2e();
#pragma comment(linker, "/alternatename:_asm_f_51c1764c2e=?GameProcessLineOfSightRaw@@YAEPBUCVector@@0PAXPAPAXKKKKKKKK@Z")
__declspec(naked) float GameDebugGroundHeight(const CVector* position)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x40  ; sub esp, 0x40
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; mov eax, dword ptr [esp + 0x44]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x04  ; mov edx, dword ptr [eax + 4]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xc8 __asm _emit 0xc2  ; mov dword ptr [esp + 0x38], 0xc2c80000
    __asm call asm_f_51c1764c2e
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; fld dword ptr [esp + 0x44]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x70  ; add esp, 0x70
    __asm _emit 0xc3  ; ret 
}

// 0x0009dcd0
void GameDebugWriteHeightmap()
{
    float firstX = g_debugHeightmapStartX;
    if (!g_debugHeightmapFile)
        return;
    CVector start;
    start.y = g_debugHeightmapStartY;
    start.z = 530.0f;
    for (int row = 0; row < 200; ++row)
    {
        start.x = firstX;
        for (int column = 0; column < 200; ++column)
        {
            CVector end;
            end.x = start.x;
            end.y = start.y;
            end.z = -100.0f;
            BYTE collision[52];
            void* entity;
            GameProcessLineOfSightRaw(&start, &end, collision, &entity, 1, 0, 0, 1, 1, 1, 0, 0);
            float height = *(float*)(collision + 8);
            fwrite(&height, 1, 4, g_debugHeightmapFile);
            start.x += 1.0f;
        }
        start.y -= 1.0f;
    }
}

// 0x0009dda0
void GameDebugOpenHeightmap()
{
    g_debugHeightmapFile = fopen(g_debugHeightmapFilename, g_customDownloadWriteMode);
    g_debugHeightmapFlagCopy = g_debugSelectionFlagA;
    g_debugHeightmapStage = 1;
}

// 0x0009ddd0
void GameDebugProcessHeightmap()
{
    if (!g_debugHeightmapStage)
    {
        GameDebugOpenHeightmap();
        return;
    }
    if (g_debugHeightmapFinished)
    {
        // Native leaves stage, completion flag and the closed FILE pointer intact.
        g_pChat->AddDebugMessage(g_debugHeightmapFinishedText);
        fclose(g_debugHeightmapFile);
        CPed* ped = g_pGame->GetPlayerPed();
        ped->SetCollisionProcessed(TRUE);
        ped->SetCollisionFlag(TRUE);
        return;
    }
    CPed* ped = g_pGame->GetPlayerPed();
    ped->SetCollisionProcessed(FALSE);
    ped->SetCollisionFlag(FALSE);
    if (!g_debugHeightmapTilePrepared)
    {
        GameDebugMoveToHeightmapBlock();
        g_debugHeightmapTilePrepared = 1;
        g_debugHeightmapWaitFrames = 110;
        return;
    }
    if (!g_debugHeightmapWaitFrames)
    {
        GameDebugWriteHeightmap();
        DWORD next = g_debugHeightmapFlagCopy + 1;
        g_debugHeightmapTilePrepared = 0;
        g_debugHeightmapFlagCopy = next;
        if (next == g_debugHeightmapTileEnd)
            g_debugHeightmapFinished = 1;
        return;
    }
    --g_debugHeightmapWaitFrames;
}

// 0x0009dee0
void GameSetDebugState(DWORD first, DWORD second, DWORD stage)
{
    g_gameDebugStage = stage;
    g_debugSelectionFlagA = first;
    g_debugSelectionFlagB = second;
}

// 0x0009df00
void GameClearDebugState()
{
    g_gameDebugStage = 0;
}

// 0x0009df10
void GameRebuildDebugVehicle()
{
    if (g_debugSelectedVehicle)
        delete g_debugSelectedVehicle;
    g_debugSelectedVehicle = g_pGame->CreateVehicle(g_debugSelectedVehicleModel, 5, 5, 500, 0, FALSE);
}

// 0x0009df50
void GameDrawDebugEntities()
{
    if (!g_debugVehicleSelectionActive)
    {
        g_debugVehicleKeys = KeyStuff::GetInternalKeys();
        g_debugVehicleCamera = g_pGame->GetCamera();
        g_debugVehicleCamera->Set(-4, -4, 502, 0, 0, 0);
        g_debugVehicleCamera->PointAt(5, 5, 500, 1);
        g_pGame->GetPlayerPed()->SetControllable(FALSE);
        g_pGame->DisplayGameText(g_debugVehicleSelectText, 4000, 6);
        GameRebuildDebugVehicle();
        g_debugVehicleSelectionActive = 1;
    }
    g_pGame->EnableHUD(FALSE);
    CVehicle* preview = g_debugSelectedVehicle;
    if (preview && preview->m_pGameEntity)
    {
        CVector turn = {0, 0, 0.03f}, speed = {0, 0, 0};
        preview->SetTurnSpeed(turn);
        g_debugSelectedVehicle->SetSpeed(speed);
        CMatrix matrix;
        g_debugSelectedVehicle->GetMatrix(&matrix);
        matrix.position.x = 5.0f;
        matrix.position.y = 5.0f;
        matrix.position.z = 500.0f;
        g_debugSelectedVehicle->SetMatrix(matrix);
        preview = g_debugSelectedVehicle;
    }
    WORD* keys = (WORD*)g_debugVehicleKeys;
    if (keys[0x1c / 2] && !keys[0x4c / 2])
    {
        --g_debugSelectedVehicleModel;
        if (g_debugSelectedVehicleModel == 538)
            g_debugSelectedVehicleModel = 536;
        else if (g_debugSelectedVehicleModel == 399)
            g_debugSelectedVehicleModel = 611;
        GameRebuildDebugVehicle();
        return;
    }
    if (keys[0x20 / 2] && !keys[0x50 / 2])
    {
        ++g_debugSelectedVehicleModel;
        if (g_debugSelectedVehicleModel == 537)
            g_debugSelectedVehicleModel = 539;
        else if (g_debugSelectedVehicleModel == 612)
            g_debugSelectedVehicleModel = 400;
        GameRebuildDebugVehicle();
        return;
    }
    if (keys[0x1e / 2] && !keys[0x4e / 2])
    {
        if (preview)
            delete preview;
        g_debugSelectedVehicle = 0;
        g_debugVehicleCamera->Restore();
        g_gameDebugStage = 0;
        g_debugSelectionFlagA = 0;
        g_debugSelectionFlagB = 0;
        CPed* ped = g_pGame->GetPlayerPed();
        if (ped)
        {
            CMatrix matrix;
            ped->GetMatrix(&matrix);
            // Native still formats this unused temporary model label.
            char type[9] = {0};
            sprintf(type, g_debugVehicleTypeFormat, g_debugSelectedVehicleModel);
            CVehicle* created = g_pGame->CreateVehicle(g_debugSelectedVehicleModel, matrix.position.x - 5.0f, matrix.position.y - 5.0f, matrix.position.z + 1.0f, 0, FALSE);
            if (created)
                ped->PutIntoVehicle(created->m_nHandle, 0);
        }
        g_debugVehicleCamera->Detach();
        g_debugVehicleCamera->Restore();
        g_pGame->GetPlayerPed()->SetControllable(TRUE);
        g_pGame->EnableHUD(TRUE);
        g_debugVehicleSelectionActive = 0;
    }
}

// 0x0009e2d0
void GameDebugDraw()
{
    if (g_gameDebugStage && g_gameDebugStage == 10)
        GameDrawDebugEntities();
}
