#include "game/debug.h"
#include "game/keystuff.h"
#include "game/playerped.h"
#include "game/vehicle.h"
#include "main.h"
#include "NetworkTypes.h"
#include "chatwindow.h"
#include "game/hooks.h"
// 0x001138e8
DWORD g_debugHeightmapTileEnd = 0x384;
// 0x001138ec
DWORD g_debugSelectedVehicleModel = 0x190;
// 0x0014feb0
__declspec(selectany) KeyPad* g_debugVehicleKeys;
// 0x0014feb4
__declspec(selectany) CCamera* g_debugVehicleCamera;
// 0x0014ff98
__declspec(selectany) DWORD g_debugVehicleSelectionActive;
// 0x0014ff9c
__declspec(selectany) CVehicle* g_debugSelectedVehicle;
// 0x0014ff54
__declspec(selectany) DWORD g_debugSelectionFlagA;
// 0x0014ff58
__declspec(selectany) DWORD g_debugSelectionFlagB;
// 0x000ec438
extern __declspec(selectany) const char g_debugVehicleSelectText[15] = "Vehicle Select";
// 0x000ea170
extern __declspec(selectany) const char g_debugVehicleTypeFormat[8] = "TYPE_%d";
// 0x0014fd8c
__declspec(selectany) BYTE g_debugFlag;
// 0x0014feb8
__declspec(selectany) float g_debugHeightmapStartX;
// 0x0014ff4c
__declspec(selectany) float g_debugHeightmapStartY;
// 0x0014ff80
__declspec(selectany) DWORD g_debugHeightmapStage;
// 0x0014ff90
__declspec(selectany) DWORD g_debugHeightmapFlagCopy;
// 0x0014ff94
__declspec(selectany) FILE* g_debugHeightmapFile;
// 0x000ec414
extern __declspec(selectany) const char g_debugHeightmapFilename[] = "c:\\blocks\\SA2_bos.hmap";
// 0x0014ff84
__declspec(selectany) DWORD g_debugHeightmapFinished;
// 0x0014ff88
__declspec(selectany) DWORD g_debugHeightmapTilePrepared;
// 0x0014ff8c
__declspec(selectany) DWORD g_debugHeightmapWaitFrames;
// 0x000ec3e0
extern __declspec(selectany) const char g_debugHeightmapBlockFormat[] = "HM Setup Block: %d Row/Col: %d,%d XY: %.2f,%.2f";
// 0x000ec42c
extern __declspec(selectany) const char g_debugHeightmapFinishedText[] = "Finished HM";
// 0x0014ff50
__declspec(selectany) DWORD g_gameDebugStage;

// 0x0009d560
void __stdcall GameSetDebugFlag(BYTE value)
{
    g_debugFlag = value;
}

// 0x0009dd60
void GameDebugSelectHeightmapBlock(int index)
{
    int row = 0;
    if (index > 29) row = index / 30;
    int column = index - row * 30;
    g_debugHeightmapStartX = (float)(column * 200) - g_hookCollisionBoundHigh;
    g_debugHeightmapStartY = g_hookCollisionBoundHigh - (float)(row * 200);
    g_pChat->AddDebugMessage(g_debugHeightmapBlockFormat, index, row, column, g_debugHeightmapStartX, g_debugHeightmapStartY);
}

// 0x0009ddf0
void GameDebugMoveToHeightmapBlock()
{
    GameDebugSelectHeightmapBlock((int)g_debugHeightmapFlagCopy);
    CPed* ped = g_pGame->GetPlayerPed();
    ped->Teleport(g_debugHeightmapStartX + g_vehicleTrainSpeedMaximum, g_debugHeightmapStartY - g_vehicleTrainSpeedMaximum, 540.0f);
}

// Ignores GTA result and returns raw collision-position Z, even on failure.
// 0x0009de40
float GameDebugGroundHeight(const CVector* position)
{
    // Cast a ray from the point straight down to z = -100. (x and y are
    // copied as raw 32-bit words; the original does the same.)
    DWORD x = *(const DWORD*)&position->x, y = *(const DWORD*)&position->y;
    CVector end;
    end.z = -100.0f;
    *(DWORD*)&end.x = x;
    *(DWORD*)&end.y = y;
    GtaCollisionPoint collision;
    // Native reuses the parameter slot as the hit-entity output.
    GameProcessLineOfSightRaw(position, &end, &collision, (void**)&position, 1, 0, 0, 1, 1, 1, 0, 0);
    return collision.position.z;
}

// 0x0009de90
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
            GtaCollisionPoint collision;
            void* entity;
            GameProcessLineOfSightRaw(&start, &end, &collision, &entity, 1, 0, 0, 1, 1, 1, 0, 0);
            float height = collision.position.z;
            fwrite(&height, 1, 4, g_debugHeightmapFile);
            start.x += 1.0f;
        }
        start.y -= 1.0f;
    }
}

// 0x0009df60
void GameDebugOpenHeightmap()
{
    g_debugHeightmapFile = fopen(g_debugHeightmapFilename, g_customDownloadWriteMode);
    g_debugHeightmapFlagCopy = g_debugSelectionFlagA;
    g_debugHeightmapStage = 1;
}

// 0x0009df90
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

// 0x0009e0a0
void GameSetDebugState(DWORD first, DWORD second, DWORD stage)
{
    g_gameDebugStage = stage;
    g_debugSelectionFlagA = first;
    g_debugSelectionFlagB = second;
}

// 0x0009e0c0
void GameClearDebugState()
{
    g_gameDebugStage = 0;
}

// 0x0009e0d0
void GameRebuildDebugVehicle()
{
    if (g_debugSelectedVehicle)
        delete g_debugSelectedVehicle;
    g_debugSelectedVehicle = g_pGame->CreateVehicle(g_debugSelectedVehicleModel, 5, 5, 500, 0, FALSE);
}

// 0x0009e110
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

// 0x0009e490
void GameDebugDraw()
{
    if (g_gameDebugStage && g_gameDebugStage == 10)
        GameDrawDebugEntities();
}
