#include "net/vehiclepool.h"
#include "main.h"

#include "BitStream.h"
#include "RakClientInterface.h"
#include "chatwindow.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/util.h"
#include "gui.h"
#include "net/localplayer.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include <string.h>
#include "game/game.h"
// 0x000e6468
extern __declspec(selectany) const char g_vehiclePoolNotDeletedMessage[] = "Warning: vehicle %u was not deleted";
// 0x000e648c
extern __declspec(selectany) const int g_vehiclePoolDestroyRpc = 136;

// 0x000e6434
extern __declspec(selectany) const char g_vehiclePoolQueueFullMessage[] = "All vehicle waiting slots are consumed!";

// Native returns the raw state DWORD; do not normalize it to bool.

#include "game/object.h"

// 0x0001e9b0
void CVehiclePool::UpdateLargestId()
{
    int largest = 0;
    for (int i = 0; i < 2000; i++)
        if (m_bNotEmpty[i])
            largest = i;
    m_nLargestId = largest;
}

// 0x0001ea10
CVehiclePool::CVehiclePool()
{
    DWORD(WINAPI * tick)() = GetTickCount;
    for (int i = 0; i < 2000; i++)
    {
        m_bNotEmpty[i] = FALSE;
        m_pObjects[i] = 0;
        m_pGameObjects[i] = 0;
        lastTick[i] = tick();
    }
    memset(queueActive, 0, sizeof(queueActive));
    m_nLargestId = 0;
    licensePlatesReady = 1;
}

// 0x0001ea80
BOOL CVehiclePool::Delete(WORD id)
{
    if (id >= 2000 || !m_bNotEmpty[id] || !m_pObjects[id])
        return FALSE;
    m_pObjects[id]->ShutdownLicensePlate();
    CVehicle* vehicle = m_pObjects[id];
    m_bNotEmpty[id] = FALSE;
    delete vehicle;
    m_pObjects[id] = 0;
    m_pGameObjects[id] = 0;
    UpdateLargestId();
    return TRUE;
}

// 0x0001eb00
void CVehiclePool::ChangeInterior(WORD id, int interior)
{
    if (m_bNotEmpty[id])
        m_pObjects[id]->ChangeInterior(interior);
}

// 0x0001eb30
void CVehiclePool::AssignSpecialParams(WORD id, BYTE objective, BYTE locked)
{
    if (id >= 2000 || !m_bNotEmpty[id])
        return;
    CVehicle* vehicle = m_pObjects[id];
    if (!vehicle || !stateBD14[id])
        return;
    if (objective)
    {
        vehicle->SetObjective(1);
        vehicle->m_dwObjectiveMarker = 0;
    }
    vehicle->Lock(locked);
}

// 0x0001eb90
WORD CVehiclePool::Find(void* gameObject)
{
    for (int i = 1; i <= m_nLargestId; i++)
        if (gameObject == m_pGameObjects[i])
            return (WORD)i;
    return 0xffff;
}

// 0x0001ebc0
DWORD CVehiclePool::GetRef(int id)
{
    return m_pGameObjects[id] ? GamePoolVehicleGetIndex(m_pGameObjects[id]) : 0xffff;
}

// 0x0001ebe0
DWORD CVehiclePool::GetRef(void* backend)
{
    return backend ? GamePoolVehicleGetIndex(backend) : 0xffff;
}

// 0x0001ec00
int CVehiclePool::FindNearestToLocalPlayer()
{
    float best = 10000.0f;
    WORD selected = 0xffff;
    for (WORD id = 0; id <= m_nLargestId; id++)
    {
        if (id < 2000 && m_bNotEmpty[id] && stateBD14[id])
        {
            float distance = m_pObjects[id]->GetDistanceToLocalPlayer();
            if (distance < best)
            {
                best = distance;
                selected = id;
            }
        }
    }
    return selected;
}

// 0x0001ec70
int CVehiclePool::FindNearestToPoint(float x, float y, float z)
{
    float best = 20000.0f;
    WORD selected = 0xffff;
    for (WORD id = 0; id <= m_nLargestId; id++)
    {
        if (m_bNotEmpty[id] && stateBD14[id])
        {
            float distance = m_pObjects[id]->GetDistanceToPoint(x, y, z);
            if (distance < best)
            {
                best = distance;
                selected = id;
            }
        }
    }
    return selected;
}

// 0x0001ed10
void CVehiclePool::Queue(const VehiclePoolQueueEntry* entry)
{
    int slot = 0;
    while (slot != 100)
    {
        if (!queueActive[slot])
            break;
        slot++;
    }
    if (slot == 100)
    {
        g_pChat->AddDebugMessage(g_vehiclePoolQueueFullMessage);
        return;
    }
    queueActive[slot] = 1;
    memcpy(queue + slot, entry, sizeof(*entry));
}

// 0x0001ed70
void CVehiclePool::ConstructLicensePlates()
{
    if (!licensePlatesReady)
        return;
    if (g_devicePlateManager && !g_devicePlateManager->defaultTexture)
    {
        IDirect3DTexture9* created = g_devicePlateManager->Create("XYZSR998");
        g_devicePlateManager->defaultTexture = created;
    }
    for (WORD id = 0; id <= m_nLargestId; id++)
        if (m_bNotEmpty[id])
            m_pObjects[id]->ConstructLicensePlate();
}

// 0x0001ede0
void CVehiclePool::ShutdownLicensePlates()
{
    for (WORD id = 0; id <= m_nLargestId; id++)
        if (m_bNotEmpty[id])
            m_pObjects[id]->ShutdownLicensePlate();
}

// 0x0001ee20
bool CVehiclePool::TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second)
{
    for (int index = 0; index <= m_nLargestId; index++)
    {
        if (!m_bNotEmpty[index])
            continue;
        CVehicle* vehicle = m_pObjects[index];
        if (vehicle && vehicle->CEntity::DoesExist() && vehicle->GetDistanceToCamera() < g_objectStreamingNearDistance && !vehicle->IsIgnored())
            if (vehicle->TestCollisionShapes(first, second, 1))
                return true;
    }
    return false;
}

// 0x0001eeb0
WORD CVehiclePool::FindInLine(DWORD unused, const CVector* origin, const CVector* end)
{
    BYTE collision[52];
    void* entity = 0;
    GameProcessLineOfSightRaw(origin, end, collision, &entity, 0, 1, 0, 0, 0, 0, 0, 0);
    if (!entity)
        return 0xffff;
    return Find(entity);
}

// 0x0001ef30
WORD CVehiclePool::FindInRay(float maxCameraDistance, const CVector* origin, const CVector* end, float rayValue)
{
    struct RayPoint
    {
        CVector point;
        float value;
        DWORD unknown10;
    };
    RayPoint from, to;
    from.point.x = origin->x;
    from.point.y = origin->y;
    from.point.z = origin->z;
    from.value = rayValue;
    to.point.x = end->x;
    to.point.y = end->y;
    to.point.z = end->z;
    to.value = rayValue;
    float closest = 100000.0f;
    DWORD selected = 0xffff;
    for (int i = 0; i <= m_nLargestId; ++i)
    {
        if (!m_bNotEmpty[i])
            continue;
        CVehicle* vehicle = m_pObjects[i];
        if (!vehicle || !vehicle->CEntity::DoesExist())
            continue;
        if (!(vehicle->GetDistanceToCamera() < maxCameraDistance) || vehicle->HasPlayerPed())
            continue;
        CVector centre;
        vehicle->GetBoundCentre(&centre);
        if (!GameTestEntityLineSphere(&from.point, &to.point, vehicle->m_pGameEntity, &centre, 1.0f, 1))
            continue;
        float distance = vehicle->GetDistanceToPoint(origin->x, origin->y, origin->z);
        if (distance < closest)
        {
            closest = distance;
            selected = i;
        }
    }
    return selected;
}

// 0x0001f060
// 0x000087a0 scalar deleting destructor
CVehiclePool::~CVehiclePool()
{
    for (WORD id = 0; id < 2000; id++)
        Delete(id);
}

// 0x0001f080
BOOL CVehiclePool::Create(const VehiclePoolQueueEntry* entry)
{
    if (m_pObjects[entry->id])
    {
        g_pChat->AddDebugMessage(g_vehiclePoolNotDeletedMessage, (unsigned)entry->id);
        Delete(entry->id);
    }
    m_pObjects[entry->id] = g_pGame->CreateVehicle(entry->model, entry->position.x, entry->position.y, entry->position.z, entry->rotation, entry->siren);
    if (m_pObjects[entry->id])
    {
    if (entry->primaryColor != -1 || entry->secondaryColor != -1)
        m_pObjects[entry->id]->SetColor(entry->primaryColor, entry->secondaryColor);
    m_pObjects[entry->id]->SetHealth(entry->health);
    m_pGameObjects[entry->id] = m_pObjects[entry->id]->m_pGameVehicle;
    m_bNotEmpty[entry->id] = TRUE;
    m_vecSpawnPosition[entry->id].x = entry->position.x;
    m_vecSpawnPosition[entry->id].y = entry->position.y;
    m_vecSpawnPosition[entry->id].z = entry->position.z;
    if (entry->interior > 0 && m_bNotEmpty[entry->id])
        m_pObjects[entry->id]->ChangeInterior(entry->interior);
    if (entry->panels || entry->doors || entry->lights)
        m_pObjects[entry->id]->UpdateDamage(entry->panels, entry->doors, entry->lights);
    m_pObjects[entry->id]->SetTires(entry->tires);
    stateBD14[entry->id] = 1;
    m_bDestroyed[entry->id] = 0;
    m_dwDestroyedTick[entry->id] = 0;
    UpdateLargestId();
    return TRUE;
    }
    return FALSE;
}

// 0x0001f230
void CVehiclePool::SendDestroyNotification(WORD id)
{
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    if (local->m_state.lastVehicle == id)
    {
        RakNet::BitStream stream;
        stream.Write(id);
        g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_vehiclePoolDestroyRpc), &stream, HIGH_PRIORITY, RELIABLE_SEQUENCED, 0, false);
        local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
        local->m_state.lastVehicle = 0xffff;
    }
}

// 0x0001f300
void CVehiclePool::ProcessWaitingList()
{
    for (int i = 0; i < 100; ++i)
        if (queueActive[i] && g_pGame->IsModelAvailable(queue[i].model))
        {
            VehiclePoolQueueEntry* entry = queue + i;
            Create(entry);
            if (entry->model == 537)
            {
                ++entry->id;
                entry->model = 569;
                Create(entry);
                ++entry->id;
                Create(entry);
                ++entry->id;
                Create(entry);
            }
            if (entry->model == 538)
            {
                ++entry->id;
                entry->model = 570;
                Create(entry);
                ++entry->id;
                Create(entry);
                ++entry->id;
                Create(entry);
            }
            queueActive[i] = 0;
        }
}

// 0x0001f3c0
void CVehiclePool::Process()
{
    DWORD now = GetTickCount();
    int sent = 0;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    for (WORD id = 0; id <= m_nLargestId; id++)
    {
        if (id < 2000 && m_bNotEmpty[id] == 1)
        {
            CVehicle* vehicle = m_pObjects[id];
            if (stateBD14[id])
            {
                if (m_bDestroyed[id] && (int)(now - m_dwDestroyedTick[id]) > 15000)
                {
                    Delete(id);
                    goto next_vehicle;
                }
                if (vehicle->DriverIsPlayerPed())
                    vehicle->SetInvulnerable(FALSE);
                else
                    vehicle->SetInvulnerable(TRUE);
                if (vehicle->GetHealth() == 0.0f)
                {
                    SendDestroyNotification(id);
                    if (!m_bDestroyed[id])
                    {
                        m_bDestroyed[id] = 1;
                        m_dwDestroyedTick[id] = GetTickCount();
                    }
                    goto next_vehicle;
                }
                float distance = vehicle->GetDistanceToLocalPlayer();
                if (vehicle->GetSubtype() != 4 && distance < g_vehicleMarkerDistance && vehicle->IsSunk())
                {
                    SendDestroyNotification(id);
                    goto next_vehicle;
                }
                if (!vehicle->IsTrainPart() && (!vehicle->IsTrailer() || !vehicle->GetTractor()) && sent < 3 && (int)(now - lastTick[id]) > 100)
                {
                    if (local->ProcessUnoccupiedSync(id, vehicle))
                    {
                        lastTick[id] = GetTickCount();
                        ++sent;
                    }
                }
                if (!g_pNetGame->settings->manualVehicleControl)
                {
                    if (vehicle->GetEngineState() == 0xffffffff)
                    {
                        if (vehicle->HasDriver())
                            vehicle->EnableEngine(TRUE);
                        else
                            vehicle->EnableEngine(FALSE);
                    }
                    else if (vehicle->GetEngineState() == 0)
                        vehicle->EnableEngine(FALSE);
                    else if (vehicle->GetEngineState() == 1)
                        vehicle->EnableEngine(TRUE);
                    if (vehicle->GetLightsState() == 0)
                        vehicle->EnableLights(0);
                    else if (vehicle->GetLightsState() == 1)
                        vehicle->EnableLights(1);
                }
                else
                {
                    if ((int)vehicle->GetEngineState() <= 0)
                        vehicle->EnableEngine(FALSE);
                    else
                        vehicle->EnableEngine(TRUE);
                    if ((int)vehicle->GetLightsState() <= 0)
                        vehicle->EnableLights(0);
                    else
                        vehicle->EnableLights(1);
                }
                if (vehicle->m_pGameVehicle != m_pGameObjects[id])
                    m_pGameObjects[id] = vehicle->m_pGameVehicle;
                vehicle->UpdateColor();
                vehicle->ProcessMarkers();
            }
        }
    next_vehicle:;
    }
}

