#include "net/objectpool.h"
#include "main.h"
#include "game/vehicle.h"
#include <GetTime.h>
#include <string.h>
void DrawObjectPoolCollisionDebug();

// 0x00118a54
__declspec(selectany) DWORD g_objectPoolLastTick;
// 0x000e60a4
extern __declspec(selectany) const float g_objectPoolSecondsPerTick = 0.001f;

#include "game/custommodels.h"

// 0x00118a3c
__declspec(selectany) GameEntityCollisionShape g_objectPoolRayOrigin;
// 0x00118a28
__declspec(selectany) GameEntityCollisionShape g_objectPoolRayEnd;
// 0x00118a50
__declspec(selectany) CObject* g_objectPoolRayDebugObject;

#include "gui.h"
#include "label.h"
// 0x000e60b0
extern __declspec(selectany) const char g_objectPoolRayOriginText[8] = "Sphere1";
// 0x000e60a8
extern __declspec(selectany) const char g_objectPoolRayEndText[8] = "Sphere2";

// 0x000127a0
void CObjectPool::UpdateLargestId()
{
    int largest = 0;
    for (int i = 0; i < 1000; ++i)
        if (active[i])
            largest = i;
    largestId = largest;
}

// 0x00012800
CObjectPool::CObjectPool()
{
    for (int i = 0; i < 1000; ++i)
    {
        active[i] = 0;
        objects[i] = 0;
    }
    largestId = 0;
}

// 0x00012830
int CObjectPool::GetCount()
{
    int count = 0;
    for (int i = 0; i != 1000; i++)
        if (active[i])
            count++;
    return count;
}

// 0x00012850
BOOL CObjectPool::Delete(WORD id)
{
    if (id > 1000 || !active[id] || !objects[id])
        return FALSE;
    CObject* object = objects[id];
    CCamera* camera = g_pGame->GetCamera();
    if (camera->m_pAttachedTo == object)
        camera->Attach(0);
    object = objects[id];
    active[id] = 0;
    delete object;
    objects[id] = 0;
    UpdateLargestId();
    return TRUE;
}

// 0x000128d0
BOOL CObjectPool::Create(WORD id, int model, CVector position, CVector rotation, float drawDistance)
{
    if (objects[id])
        Delete(id);
    BYTE firstHour = 0, lastHour = 0;
    if (model < 0 && g_customModels && g_customModels->IsObjectEntry(model))
    {
        firstHour = g_customModels->GetObjectFirstHour(model);
        lastHour = g_customModels->GetObjectLastHour(model);
        if (!g_customModels->GetLoadedFlag(model) && !g_customModels->LoadObjectEntry(model))
            model = 18631;
    }
    CObject* object = g_pGame->NewObject(model, position.x, position.y, position.z, rotation, drawDistance, firstHour, lastHour);
    objects[id] = object;
    if (object)
    {
    active[id] = 1;
    UpdateLargestId();
    return TRUE;
    }
    return FALSE;
}

// 0x000129d0
CObject* CObjectPool::Find(void* backend)
{
    int largest = GetLargestId();
    for (int i = 1; i <= largest; ++i)
        if (objects[i] && backend == objects[i]->m_pGameEntity)
            return objects[i];
    return 0;
}

// 0x00012a10
int CObjectPool::GetId(void* backend)
{
    int largest = largestId;
    for (int i = 1; i <= largest; ++i)
        if (objects[i] && backend == objects[i]->m_pGameEntity)
            return i;
    return 0xffff;
}

// 0x00012a50
void CObjectPool::Process()
{
    if (!g_objectPoolLastTick)
        g_objectPoolLastTick = RakNet::GetTime();
    DWORD now = RakNet::GetTime();
    float seconds = (float)(int)(now - g_objectPoolLastTick) * g_objectPoolSecondsPerTick;
    for (int i = 0; i <= largestId; i++)
        if (active[i])
            objects[i]->Process(seconds);
    g_objectPoolLastTick = now;
}

// 0x00012ad0
void CObjectPool::UpdateAttachedObjectRotations()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
            objects[i]->UpdateAttachedObjectRotation();
}

// 0x00012b10
void CObjectPool::ConstructMaterials()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->hasMaterials)
                object->ConstructMaterialText();
        }
}

// 0x00012b50
void CObjectPool::ShutdownMaterials()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->hasMaterials)
                object->ShutdownMaterialText();
        }
}

// 0x00012b90
void CObjectPool::Draw()
{
    for (int i = 0; i <= largestId; ++i)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->renderReady && !object->drawLast)
                object->Draw();
        }
}

// 0x00012bd0
void CObjectPool::DrawLast()
{
    float distances[1000];
    memset(distances, 0, sizeof(distances));
    CObject* ordered[1000];
    memset(ordered, 0, sizeof(ordered));
    int count = 0;
    for (int i = 0; i <= largestId; ++i)
        if (active[i] && count < 1000)
        {
            CObject* object = objects[i];
            if (object->renderReady && object->drawLast)
            {
                ordered[count] = object;
                distances[count] = object->GetDistanceToCamera();
                ++count;
            }
        }
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - 1 - i; j++)
            if (distances[j + 1] > distances[j])
            {
                float distance = distances[j];
                CObject* object = ordered[j];
                distances[j] = distances[j + 1];
                ordered[j] = ordered[j + 1];
                distances[j + 1] = distance;
                ordered[j + 1] = object;
            }
    for (int j = 0; j < count; ++j)
        if (ordered[j])
            ordered[j]->Draw();
}

// 0x00012de0
bool CObjectPool::TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second)
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object && object->IsAdded() && !object->cameraCollisionDisabled && object->GetDistanceToCamera() < g_vehicleMarkerDistance && !object->IsIgnored())
                if (object->CEntity::TestCollisionShapes(first, second, 1))
                    return true;
        }
    return false;
}

// Returns the closest object that the line from origin to end hits, or 0xffff.
// 0x00012e70
WORD CObjectPool::FindInRay(float maxDistance, const CVector* origin, const CVector* end)
{
    GameEntityCollisionShape from, to;
    from.centre.x = origin->x;
    from.centre.y = origin->y;
    from.centre.z = origin->z;
    to.centre.x = end->x;
    to.centre.y = end->y;
    to.centre.z = end->z;
    from.radius = 0.25f;
    g_objectPoolRayOrigin = from;
    to.radius = 0.25f;
    g_objectPoolRayEnd = to;
    DWORD selected = 0xffff;
    float closest = maxDistance;
    for (int i = 0; i <= largestId; i++)
    {
        if (!active[i])
            continue;
        CObject* object = objects[i];
        // The distance is read before the null check, as in samp.dll.
        float distance = object->GetDistanceToPoint(origin->x, origin->y, origin->z);
        if (!object || !object->IsAdded() || object->GetModelIndex() == 19300 || !(distance < closest))
            continue;
        GtaCollisionModel* collision = (GtaCollisionModel*)GameGetModelCollision(object->GetModelIndex());
        if (!collision)
            continue;
        if (object->GetCollisionFlag() && collision->data)
        {
            if (!object->CEntity::TestCollisionShapes(&from, &to, 0))
                continue;
        }
        else
        {
            CVector centre;
            object->GetBoundCentre(&centre);
            if (!GameTestEntityLineSphere(&from.centre, &to.centre, object->m_pGameEntity, &centre, 1.0f, 1))
                continue;
        }
        closest = distance;
        selected = i;
    }
    return (WORD)selected;
}

// 0x00013050
void DrawObjectPoolCollisionDebug()
{
    if (!g_deviceLabel)
        return;
    CVector origin, end;
    origin = g_objectPoolRayOrigin.centre;
    end = g_objectPoolRayEnd.centre;
    g_deviceLabel->Draw(&origin, g_objectPoolRayOriginText, 0xffffffff, TRUE, FALSE);
    g_deviceLabel->Draw(&end, g_objectPoolRayEndText, 0xffffffff, TRUE, FALSE);
    if (!g_objectPoolRayDebugObject)
    {
        CVector rotation = {0, 0, 0};
        g_objectPoolRayDebugObject = g_pGame->NewObject(3065, 0, 0, 0, rotation, 200.0f, 0, 0);
        g_objectPoolRayDebugObject->SetCollisionFlag(FALSE);
        g_objectPoolRayDebugObject->Add();
    }
    g_objectPoolRayDebugObject->Teleport(g_objectPoolRayEnd.centre.x, g_objectPoolRayEnd.centre.y, g_objectPoolRayEnd.centre.z);
}

// 0x00013160
// 0x00008860 scalar deleting destructor
CObjectPool::~CObjectPool()
{
    for (int i = 0; i < 1000; ++i)
        Delete(i);
}

