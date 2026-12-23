#include "objectselection.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "cmdwindow.h"
#include "game/playerped.h"
#include "gui.h"
#include "main.h"
#include "net/objectpool.h"
#include "objectedit.h"
#include <stdio.h>
#include <string.h>

// 0x000ea688
extern __declspec(selectany) const float g_objectSelectionMaxDistance = 150.0f;
// 0x000ea664
extern __declspec(selectany) const char g_objectSelectionLabelFormat[36] = "[id: %d, type: %d]\nDistance: %.2fm\n";
// 0x000e5e9c
extern __declspec(selectany) const int g_objectSelectionRpc = 27;
typedef char ObjectSelectionRpcOptions[(HIGH_PRIORITY == 1 && RELIABLE_ORDERED == 9) ? 1 : -1];

// 0x0006da00
CObjectSelection::CObjectSelection()
{
    enabled = 0;
    objectId = 0xffff;
}

// 0x0006da10
WORD CObjectSelection::DefineObject()
{
    if (!g_pNetGame)
        return 0xffff;
    CVector origin, end;
    ObjectEditBuildCursorRay(150.0f, &origin, &end);
    // Reload the network/pool globals after the cursor-ray helper.
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    return pool->FindInRay(150.0f, &origin, &end);
}

// 0x0006da60
void CObjectSelection::DrawLabels()
{
    if (!g_pNetGame)
        return;
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    if (!pool->IsActive(objectId))
        return;
    CObject* object = (CObject*)pool->Get(objectId);
    if (!object)
        return;
    if (object->GetDistanceToCamera() <= g_objectSelectionMaxDistance)
    {
        CMatrix matrix;
        object->GetMatrix(&matrix);
        CVector position = matrix.position;
        g_deviceObjectEdit->RenderAxes(&matrix, 1.0f);
        char text[260];
        sprintf(text, g_objectSelectionLabelFormat, objectId, object->GetModelIndex(), object->GetDistanceToCamera());
        g_deviceLabel->Begin();
        g_deviceLabel->Draw(&position, text, 0xffd47b75, TRUE, FALSE);
        g_deviceLabel->End();
    }
}

// 0x0006db80
void CObjectSelection::Enable(BOOL on)
{
    if (enabled)
    {
        if (!on)
        {
            g_pGame->SetCursorMode(0, TRUE);
            if (g_pInput->GetEnabledState())
            {
                g_pInput->Close();
                g_pInput->Open();
            }
        }
        if (enabled)
        {
            enabled = on;
            return;
        }
    }
    if (on)
    {
        g_pGame->SetCursorMode(0, TRUE);
        g_pGame->ResetInputEnableWait();
        g_pGame->ProcessInputEnabling();
    }
    enabled = on;
}

// 0x0006dc00
void CObjectSelection::Draw()
{
    if (!enabled)
        return;
    WORD leftRight, upDown;
    WORD keys = g_pGame->GetPlayerPed()->GetKeys(&leftRight, &upDown);
    if (keys & 8)
        g_pGame->SetCursorMode(0, TRUE);
    else
    {
        g_gameD3DDevice->ShowCursor(TRUE);
        g_pGame->SetCursorMode(3, FALSE);
    }
    objectId = 0xffff;
    if (!g_pGame->GetCursorMode())
        return;
    WORD id = DefineObject();
    if (id == 0xffff)
        return;
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    if (id > 1000 || !pool->active[id])
        return;
    CEntity* object = pool->Get(id);
    if (!object)
        return;
    if (object->GetDistanceToCamera() <= g_objectSelectionMaxDistance)
    {
        objectId = id;
        DrawLabels();
    }
}

// 0x0006dcd0
void CObjectSelection::SendNotification()
{
    CObjectPool* pool = g_pNetGame->pools->objects;
    WORD id = objectId;
    if (id <= 1000 && pool->active[id])
    {
        CObject* object = pool->objects[id];
        if (object)
        {
            CMatrix matrix;
            object->GetMatrix(&matrix);
            RakNet::BitStream stream;
            stream.Write(0);
            stream.Write(objectId);
            stream.Write(object->GetModelIndex());
            stream.Write(matrix.position.x);
            stream.Write(matrix.position.y);
            stream.Write(matrix.position.z);
            g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_objectSelectionRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
        }
    }
}

// 0x0006de40
BOOL CObjectSelection::MsgProc(UINT message, WPARAM, LPARAM)
{
    if (enabled && message == WM_LBUTTONUP)
    {
        SendNotification();
        return TRUE;
    }
    return FALSE;
}

extern PlayerTagVertex g_playerTagVertices[12] = {
    { 0.0f, 0.0f, 0.0f, 1.0f, 0xFF000000 },
    { 0.0f, 25.0f, 0.0f, 1.0f, 0xFF000000 },
    { 1e+02f, 25.0f, 0.0f, 1.0f, 0xFF000000 },
    { 1e+02f, 0.0f, 0.0f, 1.0f, 0xFF000000 },
    { 2.0f, 2.0f, 0.0f, 1.0f, 0xFF4B0B14 },
    { 2.0f, 18.0f, 0.0f, 1.0f, 0xFF4B0B14 },
    { 96.0f, 18.0f, 0.0f, 1.0f, 0xFF4B0B14 },
    { 96.0f, 2.0f, 0.0f, 1.0f, 0xFF4B0B14 },
    { 2.0f, 2.0f, 0.0f, 1.0f, 0xFFB92228 },
    { 2.0f, 18.0f, 0.0f, 1.0f, 0xFFB92228 },
    { 96.0f, 18.0f, 0.0f, 1.0f, 0xFFB92228 },
    { 96.0f, 2.0f, 0.0f, 1.0f, 0xFFB92228 }
};
