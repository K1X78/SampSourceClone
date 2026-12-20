#include "net/labelpool.h"
#include "cmdwindow.h"
#include "game/game.h"
#include "game/playerped.h"
#include "game/util.h"
#include "gui.h"
#include "label.h"
#include "main.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include "runutil.h"
#include <DXUTgui.h>
#include <stdlib.h>
// Native label text uses the CRT calloc/free entries.
#include <string.h>
#include "NetworkTypes.h"

// 0x00001000
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void* __fastcall OfficialUnused_00001000(void* object)
{
    return object;
}

// 0x00001190
CLabelPool::CLabelPool()
{
    for (int id = 0; id < 2048; id++)
    {
        memset(&labels[id], 0, sizeof(TextLabel));
        active[id] = 0;
    }
}

// 0x000011d0
void CLabelPool::Create(WORD id, const char* text, DWORD color, float x, float y, float z, float drawDistance, BYTE behindWalls, WORD player, WORD vehicle)
{
    if (id >= 2048)
        return;
    if (active[id])
    {
        if (labels[id].text)
            free(labels[id].text);
        memset(&labels[id], 0, sizeof(TextLabel));
    }
    color = (color << 24) | (color >> 8);
    labels[id].text = (char*)calloc(1, strlen(text) + 1);
    strcpy(labels[id].text, text);
    if (strlen(labels[id].text) < 400)
        ChatPrepareMessage(labels[id].text, 399);
    labels[id].color = color;
    labels[id].position.x = x;
    labels[id].position.y = y;
    labels[id].position.z = z;
    labels[id].drawDistance = drawDistance;
    labels[id].behindWalls = behindWalls;
    labels[id].attachedPlayer = player;
    labels[id].attachedVehicle = vehicle;
    active[id] = 1;
}

// 0x000012e0
BOOL CLabelPool::Delete(WORD id)
{
    if (id >= 2048)
        return FALSE;
    if (!active[id])
        return FALSE;
    if (labels[id].text)
        free(labels[id].text);
    memset(&labels[id], 0, sizeof(TextLabel));
    active[id] = 0;
    return TRUE;
}

// 0x00001350
void CLabelPool::Draw()
{
    CPed* local = g_pGame->GetPlayerPed();
    if (!local || !g_pNetGame)
        return;
    BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
    CPlayerPool* players = *(CPlayerPool**)(pools + 8);
    CVehiclePool* vehicles = *(CVehiclePool**)(pools + 0xc);
    if (g_deviceLabel)
        g_deviceLabel->Begin();
    for (int id = 0; id < 2048; id++)
    {
        if (!active[id])
            continue;
        TextLabel* entry = &labels[id];
        BOOL shadow = (entry->color & 0xff000000) == 0xff000000;
        if (!entry->text || !*entry->text)
            continue;
        CVector position;
        if (entry->attachedPlayer != 0xffff)
        {
            if (entry->attachedPlayer >= 1004 || !*(DWORD*)((BYTE*)players + 0xfd6 + entry->attachedPlayer * 4))
                continue;
            WORD player = entry->attachedPlayer;
            CRemotePlayer* remote = players->GetPlayer(player);
            // Native calls the predicate before a separate live lookup.
            if (!remote->IsActive())
                continue;
            remote = players->GetPlayer(player);
            CPed* ped = *(CPed**)((BYTE*)remote + 4);
            if (!ped)
                continue;
            if (ped->GetDistanceToLocalPlayer() <= entry->drawDistance)
            {
                CVector bone;
                ped->GetBonePosition(8, &bone);
                position.x = bone.x + entry->position.x;
                position.y = bone.y + entry->position.y;
                position.z = bone.z;
                position.z = ped->GetDistanceToCamera() * g_pedDrunkSpeedThreshold + entry->position.z + position.z;
            }
            else
                continue;
        }
        else if (entry->attachedVehicle != 0xffff)
        {
            WORD vehicle = entry->attachedVehicle;
            if (!vehicles->DoesExist(vehicle))
                continue;
            CVehicle* object = vehicles->Get(vehicle);
            if (!object)
                continue;
            if (object->GetDistanceToLocalPlayer() <= entry->drawDistance)
            {
                CMatrix matrix;
                object->GetMatrix(&matrix);
                CVector offset;
                offset.x = entry->position.x;
                offset.y = entry->position.y;
                offset.z = entry->position.z;
                CVector out;
                GameTransformPoint(&out, &matrix, &offset);
                position = out;
                g_deviceLabel->Draw(&position, entry->text, entry->color, shadow, entry->behindWalls);
            }
            continue;
        }
        else
        {
            if (local->GetDistanceToPoint(entry->position.x, entry->position.y, entry->position.z) <= entry->drawDistance)
            {
                position = entry->position;
                g_deviceLabel->Draw(&position, entry->text, entry->color, shadow, entry->behindWalls);
            }
            continue;
        }
        // Per-label Draw remains unconditional even when Begin was skipped.
        g_deviceLabel->Draw(&position, entry->text, entry->color, shadow, entry->behindWalls);
    }
    if (g_deviceLabel)
        g_deviceLabel->End();
}

// 0x000015e0
// 0x00008510 scalar deleting destructor
CLabelPool::~CLabelPool()
{
    for (WORD id = 0; id < 2048; id++)
        if (active[id])
            Delete(id);
}

