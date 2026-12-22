#include "objectedit.h"
#include "main.h"
#include "net/netgame.h"
#include "filehooks.h"
#include "game/entity.h"
#include "gui.h"
#include "game/object.h"
#include "game/playerped.h"
#include "game/util.h"
#include <string.h>
#include <math.h>
#include "objectedit.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/quaternion.h"
// 0x0011a7ac
extern __declspec(selectany) const float g_cursorRayUnsignedBias = 4294967296.0f;
// 0x00118388
extern __declspec(selectany) const char g_objectEditGlyphMax[4] = "C";
// 0x0011c340
extern __declspec(selectany) const char g_objectEditGlyphXPosition[4] = "6";
// 0x0011c33c
extern __declspec(selectany) const char g_objectEditGlyphXRotation[4] = "3";
// 0x00118394
extern __declspec(selectany) const char g_objectEditGlyphXScale[4] = "9";
// 0x00118304
extern __declspec(selectany) const char g_objectEditGlyphYPosition[4] = "7";
// 0x00117880
extern __declspec(selectany) const char g_objectEditGlyphYRotation[4] = "4";
// 0x00118308
extern __declspec(selectany) const char g_objectEditGlyphYScale[4] = "A";
// 0x001183e0
extern __declspec(selectany) const char g_objectEditGlyphZPosition[4] = "8";
// 0x00117950
extern __declspec(selectany) const char g_objectEditGlyphZRotation[4] = "5";
// 0x001184c0
extern __declspec(selectany) const char g_objectEditGlyphZScale[4] = "B";
// 0x001182d8
extern __declspec(selectany) const char g_objectEditGlyphDefault[4] = "0";
// Also used as the string "2" by the native editor; share the existing RPC storage.
// 0x0011c310
extern const int g_inputCommandRpcId;
// 0x0011c344
extern __declspec(selectany) const char g_objectEditGlyphScale[4] = "1";
// 0x00118350
extern __declspec(selectany) const char g_objectEditGlyphSave[4] = "H";
// 0x0011c768
extern __declspec(selectany) const float g_objectEditDistanceScale = 0.125f;
#include "BitStream.h"
#include "RakClientInterface.h"
#include "cmdwindow.h"
// 0x00117f2c
extern __declspec(selectany) const int g_objectEditRpc = 117;
// 0x00117f30
extern __declspec(selectany) const int g_objectEditAttachedRpc = 116;

// 0x00071600
CObjectEdit::CObjectEdit(IDirect3DDevice9* value)
{
    device = value;
    mode = OBJECT_EDIT_MODE_POSITION;
    hoveredButton = OBJECT_EDIT_BUTTON_NONE;
    enabled = FALSE;
    controlsVisible = FALSE;
    target = OBJECT_EDIT_TARGET_NONE;
    dragging = false;
    axisReversed[0] = 0;
    axisReversed[1] = 0;
    axisReversed[2] = 0;
    attached = false;
    objectId = 0xffff;
    lastTick = GetTickCount();
    D3DXCreateLine(value, &line);
    D3DXCreateFontA(value, 22, 0, 400, 1, FALSE, SYMBOL_CHARSET, 0, 0, 0, "SAMPAUX3", &smallFont);
    D3DXCreateFontA(value, 28, 0, 400, 1, FALSE, SYMBOL_CHARSET, 0, 0, 0, "SAMPAUX3", &largeFont);
}

// 0x000716c0
float CObjectEdit::WorldToScreen(const CVector* position, float* screen)
{
    CVector point;
    memcpy(&point, position, 12);
    D3DVIEWPORT9 viewport;
    device->GetViewport(&viewport);
    D3DXMATRIX identity;
    D3DXMatrixIdentity(&identity);
    D3DXVECTOR3 projected;
    D3DXVec3Project(&projected, (const D3DXVECTOR3*)&point, &viewport, (const D3DXMATRIX*)&g_deviceProjectionMatrix, (const D3DXMATRIX*)&g_deviceViewMatrix, &identity);
    screen[0] = projected.x;
    screen[1] = projected.y;
    return projected.z;
}

// 0x000717c0
int CObjectEdit::RenderAxes(const CMatrix* matrix, float axisSize)
{
    if (!line)
        return 0;
    line->SetAntialias(TRUE);
    CVector delta, point;
    D3DXVECTOR2 vertices[2];
    // Native permits unordered depth here and rejects only depth > 1.
    delta.x = axisSize;
    delta.y = 0;
    delta.z = 0;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return 0;
    float negativeSize = -axisSize;
    delta.x = negativeSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return 0;
    line->Begin();
    line->Draw(vertices, 2, 0xffcc9999);
    line->End();
    delta.x = 0;
    delta.y = axisSize;
    delta.z = 0;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return 0;
    delta.y = negativeSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return 0;
    line->Begin();
    line->Draw(vertices, 2, 0xffcc9999);
    line->End();
    delta.x = 0;
    delta.y = 0;
    delta.z = axisSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return 0;
    delta.z = negativeSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return 0;
    line->Begin();
    line->Draw(vertices, 2, 0xffcc9999);
    line->End();
    return 1;
}

// 0x00071a30
const char* CObjectEdit::GetMaxSizeChar()
{
    return g_objectEditGlyphMax;
}

// 0x00071a40
const char* CObjectEdit::GetRenderChar(int axis)
{
    if (axis == 0)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            return g_objectEditGlyphXPosition;
        if (mode == OBJECT_EDIT_MODE_ROTATION)
            return g_objectEditGlyphXRotation;
        if (mode == OBJECT_EDIT_MODE_SCALE)
            return g_objectEditGlyphXScale;
    }
    else if (axis == 1)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            return g_objectEditGlyphYPosition;
        if (mode == OBJECT_EDIT_MODE_ROTATION)
            return g_objectEditGlyphYRotation;
        if (mode == OBJECT_EDIT_MODE_SCALE)
            return g_objectEditGlyphYScale;
    }
    else if (axis == 2)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            return g_objectEditGlyphZPosition;
        if (mode == OBJECT_EDIT_MODE_ROTATION)
            return g_objectEditGlyphZRotation;
        if (mode == OBJECT_EDIT_MODE_SCALE)
            return g_objectEditGlyphZScale;
    }
    return g_objectEditGlyphDefault;
}

// 0x00071ae0
void CObjectEdit::CenterButtonRect(RECT* out, const POINT* center)
{
    SIZE* size = &buttonSize;
    out->left = center->x - size->cx / 2;
    out->right = size->cx + out->left;
    out->top = center->y - size->cy / 2;
    out->bottom = size->cy + out->top;
}

// 0x00071b20
void CObjectEdit::ClearButtonRect(RECT* out)
{
    out->left = 0;
    out->right = 0;
    out->top = 0;
    out->bottom = 0;
}

// 0x00071b40
void CObjectEdit::TryChangeProcessType()
{
    POINT point;
    GetCursorPos(&point);
    ScreenToClient(g_inputGameWindow, &point);
    // Which edit button the cursor is over: 0-5 and 10, or -1 for none.
    if (!controlsVisible)
    {
        hoveredButton = OBJECT_EDIT_BUTTON_NONE;
        return;
    }
    if (!g_pGame->GetCursorMode())
        hoveredButton = OBJECT_EDIT_BUTTON_NONE;
    else if (PtInRect(&xAxisButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_X_AXIS;
    else if (PtInRect(&yAxisButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_Y_AXIS;
    else if (PtInRect(&zAxisButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_Z_AXIS;
    else if (PtInRect(&positionButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_POSITION;
    else if (PtInRect(&rotationButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_ROTATION;
    else if (PtInRect(&scaleButton, point))
        hoveredButton = OBJECT_EDIT_BUTTON_SCALE;
    else
        hoveredButton = PtInRect(&saveButton, point) ? OBJECT_EDIT_BUTTON_SAVE : OBJECT_EDIT_BUTTON_NONE;
}

// 0x00071c90
void CObjectEdit::SetEditMode(int newMode)
{
    if (target == OBJECT_EDIT_TARGET_OBJECT && newMode == OBJECT_EDIT_MODE_SCALE)
        newMode = OBJECT_EDIT_MODE_POSITION;
    mode = newMode;
}

// 0x00071cb0
void CObjectEdit::ApplyAttachedChanges(int axis, float difference)
{
    int slot = attachedIndex;
    CPed* ped = g_pGame->GetPlayerPed();
    if (slot < 0 || slot >= 10 || !ped->m_accessoryOccupied[slot])
        return;
    PedAccessoryState* info = &ped->m_accessoryInfo[slot];
    if (!info)
        return;
    if (axis == 0)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            info->offset.x = difference * 0.1f + info->offset.x;
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
            info->rotation.x = GameNormalizeAngle(difference * 10.0f + info->rotation.x);
        else if (mode == OBJECT_EDIT_MODE_SCALE)
        {
            // The unrounded x87 sum is compared, including its unordered behavior.
            if ((info->scale.x = difference * 0.1f + info->scale.x) < 0.0f)
                info->scale.x = 0;
        }
    }
    else if (axis == 1)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            info->offset.y = difference * 0.1f + info->offset.y;
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
            info->rotation.y = GameNormalizeAngle(difference * 10.0f + info->rotation.y);
        else if (mode == OBJECT_EDIT_MODE_SCALE)
        {
            // The unrounded x87 sum is compared, including its unordered behavior.
            if ((info->scale.y = difference * 0.1f + info->scale.y) < 0.0f)
                info->scale.y = 0;
        }
    }
    else if (axis == 2)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
            info->offset.z = difference * 0.1f + info->offset.z;
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
            info->rotation.z = GameNormalizeAngle(difference * 10.0f + info->rotation.z);
        else if (mode == OBJECT_EDIT_MODE_SCALE)
        {
            // The unrounded x87 sum is compared, including its unordered behavior.
            if ((info->scale.z = difference * 0.1f + info->scale.z) < 0.0f)
                info->scale.z = 0;
        }
    }
}

// 0x00071e60
void CObjectEdit::ResetMousePos()
{
    RECT rect;
    GetClientRect(g_inputGameWindow, &rect);
    int x = (LONG)((DWORD)rect.right - (DWORD)rect.left) / 2, y = (LONG)((DWORD)rect.bottom - (DWORD)rect.top) / 2;
    mouse.x = x;
    mouse.y = y;
    SetCursorPos(x, y);
}

// 0x00071ec0
void CObjectEdit::EnterEditObject(WORD id, BOOL playerObject)
{
    enabled = TRUE;
    target = OBJECT_EDIT_TARGET_OBJECT;
    SetEditMode(OBJECT_EDIT_MODE_POSITION);
    objectId = id;
    isPlayerObject = playerObject;
    attached = false;
    g_pGame->SetCursorMode(0, TRUE);
    g_pGame->ResetInputEnableWait();
    g_pGame->ProcessInputEnabling();
    if (!g_pNetGame)
        return;
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    CObject* object = (CObject*)pool->Get(id);
    if (!object)
        return;
    CVector* rotation = object->GetRotation();
    this->rotation.x = rotation->x;
    this->rotation.y = rotation->y;
    this->rotation.z = rotation->z;
}

// 0x00071f80
void CObjectEdit::EnterEditAttachedObject(int index)
{
    enabled = TRUE;
    target = OBJECT_EDIT_TARGET_ATTACHED;
    SetEditMode(OBJECT_EDIT_MODE_POSITION);
    attachedIndex = index;
    objectId = 0xffff;
    attached = true;
    g_pGame->SetCursorMode(0, TRUE);
    g_pGame->ResetInputEnableWait();
    g_pGame->ProcessInputEnabling();
}

// 0x00071fe0
void CObjectEdit::DrawButton(int processType, RECT rect)
{
    DWORD background = 0x99222222;
    if (processType == 0)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_X_AXIS)
            background = dragging ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(0), 1, &rect, 0x105, 0xff9999cc);
        CenterButtonRect(&xAxisButton, (const POINT*)&rect);
    }
    else if (processType == 1)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_Y_AXIS)
            background = dragging ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(1), 1, &rect, 0x105, 0xffcc9999);
        CenterButtonRect(&yAxisButton, (const POINT*)&rect);
    }
    else if (processType == 2)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_Z_AXIS)
            background = dragging ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(2), 1, &rect, 0x105, 0xff99cc99);
        CenterButtonRect(&zAxisButton, (const POINT*)&rect);
    }
    else if (processType == 3)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_POSITION)
            background = 0xffaaaaaa;
        if (mode == OBJECT_EDIT_MODE_POSITION)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, (const char*)&g_inputCommandRpcId, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect(&positionButton, (const POINT*)&rect);
    }
    else if (processType == 4)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_ROTATION)
            background = 0xffaaaaaa;
        if (mode == OBJECT_EDIT_MODE_ROTATION)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphDefault, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect(&rotationButton, (const POINT*)&rect);
    }
    else if (processType == 5)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_SCALE)
            background = 0xffaaaaaa;
        if (mode == OBJECT_EDIT_MODE_SCALE)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphScale, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect(&scaleButton, (const POINT*)&rect);
    }
    else if (processType == 10)
    {
        if (hoveredButton == OBJECT_EDIT_BUTTON_SAVE)
            background = 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphSave, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect(&saveButton, (const POINT*)&rect);
    }
}

// 0x00072350
void CObjectEdit::SendEditEndNotification(int status)
{
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    CEntity* object = pool->Get(objectId);
    if (!object)
        return;
    if (status == 2 && (LONG)(GetTickCount() - lastTick) < 250)
        return;
    lastTick = GetTickCount();
    float rx, ry, rz;
    rx = rotation.x;
    ry = rotation.y;
    rz = rotation.z;
    CMatrix matrix;
    object->GetMatrix(&matrix);
    RakNet::BitStream stream;
    if (isPlayerObject)
        stream.Write1();
    else
        stream.Write0();
    stream.Write(objectId);
    stream.Write(status);
    stream.Write(matrix.position.x);
    stream.Write(matrix.position.y);
    stream.Write(matrix.position.z);
    stream.Write(rx);
    stream.Write(ry);
    stream.Write(rz);
    g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_objectEditRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00072560
void CObjectEdit::SendAttachedEditEndNotification(int status)
{
    RakNet::BitStream stream;
    int index = attachedIndex;
    CPed* ped = g_pGame->GetPlayerPed();
    // Inline native occupancy/bounds lookup; the 52-byte record remains live.
    PedAccessoryState* info = index >= 0 && index < 10 && ped->m_accessoryOccupied[index] ? &ped->m_accessoryInfo[index] : 0;
    DWORD value = status;
    stream.Write(value);
    value = attachedIndex;
    stream.Write(value);
    stream.Write((const char*)info, 52);
    g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_objectEditAttachedRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00072660
void CObjectEdit::Disable(BOOL send)
{
    BOOL notify = FALSE;
    if (send)
        notify = TRUE;
    enabled = FALSE;
    g_pGame->SetCursorMode(0, TRUE);
    if (g_pInput->GetEnabledState())
    {
        g_pInput->Close();
        g_pInput->Open();
    }
    if (target == OBJECT_EDIT_TARGET_ATTACHED)
        SendAttachedEditEndNotification(notify);
    if (target == OBJECT_EDIT_TARGET_OBJECT)
        SendEditEndNotification(notify);
}

// 0x000726d0
BOOL CObjectEdit::RenderControlsForObject(const CMatrix* matrix, float axisSize)
{
    if (!line)
        return FALSE;
    RECT measured; // Native does not initialize this, including the null-font path.
    if (largeFont)
        largeFont->DrawTextA(0, GetMaxSizeChar(), -1, &measured, 0x505, 0xff000000);
    buttonSize.cx = measured.right - measured.left;
    buttonSize.cy = measured.bottom - measured.top;
    line->SetAntialias(TRUE);
    D3DXVECTOR2 vertices[2];
    CVector delta, point;
    RECT rect;
    delta.x = axisSize;
    delta.y = 0;
    delta.z = 0;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return FALSE;
    delta.x = -axisSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return FALSE;
    line->Begin();
    line->Draw(vertices, 2, 0xff9999cc);
    line->End();
    if (!dragging)
    {
        if (abs(vertices[0].x - vertices[1].x) > abs(vertices[0].y - vertices[1].y))
        {
            if (vertices[0].x < vertices[1].x)
                axisReversed[0] = 1;
            else
                axisReversed[0] = 0;
            axisVertical[0] = 0;
        }
        else
        {
            if (vertices[0].y < vertices[1].y)
            {
                axisReversed[0] = 1;
            }
            else
            {
                axisReversed[0] = 0;
            }
            axisVertical[0] = 1;
        }
    }
    rect.left = (LONG)vertices[0].x;
    rect.top = (LONG)vertices[0].y;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    DrawButton(OBJECT_EDIT_BUTTON_X_AXIS, rect);
    delta.x = 0;
    delta.y = axisSize;
    delta.z = 0;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return FALSE;
    delta.y = -axisSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return FALSE;
    line->Begin();
    line->Draw(vertices, 2, 0xffcc9999);
    line->End();
    if (!dragging)
    {
        if (abs(vertices[0].x - vertices[1].x) > abs(vertices[0].y - vertices[1].y))
        {
            if (vertices[0].x < vertices[1].x)
                axisReversed[1] = 1;
            else
                axisReversed[1] = 0;
            axisVertical[1] = 0;
        }
        else
        {
            if (vertices[0].y < vertices[1].y)
                axisReversed[1] = 1;
            else
                axisReversed[1] = 0;
            axisVertical[1] = 1;
        }
    }
    rect.left = (LONG)vertices[0].x;
    rect.top = (LONG)vertices[0].y;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    DrawButton(OBJECT_EDIT_BUTTON_Y_AXIS, rect);
    delta.x = 0;
    delta.y = 0;
    delta.z = axisSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[0]) > 1.0f)
        return FALSE;
    delta.z = -axisSize;
    GameTransformPoint(&point, matrix, &delta);
    if (WorldToScreen(&point, (float*)&vertices[1]) > 1.0f)
        return FALSE;
    line->Begin();
    line->Draw(vertices, 2, 0xff99cc99);
    line->End();
    if (!dragging)
    {
        if (abs(vertices[0].x - vertices[1].x) > abs(vertices[0].y - vertices[1].y))
        {
            if (vertices[0].x < vertices[1].x)
                axisReversed[2] = 1;
            else
                axisReversed[2] = 0;
            axisVertical[2] = 0;
        }
        else
        {
            if (vertices[0].y < vertices[1].y)
                axisReversed[2] = 1;
            else
                axisReversed[2] = 0;
            axisVertical[2] = 1;
        }
    }
    rect.left = (LONG)vertices[0].x;
    rect.top = (LONG)vertices[0].y;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    DrawButton(OBJECT_EDIT_BUTTON_Z_AXIS, rect);
    rect.left = (LONG)vertices[1].x;
    rect.top = (LONG)vertices[1].y;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    DrawButton(OBJECT_EDIT_BUTTON_SAVE, rect);
    if (attached)
    {
        rect.left -= buttonSize.cx + 2;
        rect.right -= buttonSize.cx + 2;
        DrawButton(OBJECT_EDIT_BUTTON_SCALE, rect);
    }
    else
        ClearButtonRect(&scaleButton);
    rect.left -= buttonSize.cx + 2;
    rect.right -= buttonSize.cx + 2;
    DrawButton(OBJECT_EDIT_BUTTON_ROTATION, rect);
    rect.left -= buttonSize.cx + 2;
    rect.right -= buttonSize.cx + 2;
    DrawButton(OBJECT_EDIT_BUTTON_POSITION, rect);
    return TRUE;
}

// 0x00072ca0
BOOL CObjectEdit::RenderControls(const CMatrix* matrix, float axisSize)
{
    return RenderControlsForObject(matrix, axisSize);
}

// 0x00072cb0
void CObjectEdit::ApplyObjectChanges(int axis, float difference)
{
    CVector position = {0, 0, 0}, delta = {0, 0, 0};
    CObject* object = (CObject*)g_pNetGame->GetObjectPool()->Get(objectId);
    if (!object)
        return;
    float x, y, z;
    object->GetEulerInverted(&x, &y, &z);
    object->ClearBackendFlag8();
    CMatrix matrix;
    matrix = dragMatrix;
    position = matrix.position;
    if (axis == 0)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
        {
            delta.x = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
        {
            rotation.x = GameNormalizeAngle(difference * 10.0f + rotation.x);
            object->SetRotation(&rotation);
        }
    }
    else if (axis == 1)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
        {
            delta.y = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
        {
            rotation.y = GameNormalizeAngle(difference * 10.0f + rotation.y);
            object->SetRotation(&rotation);
        }
    }
    else if (axis == 2)
    {
        if (mode == OBJECT_EDIT_MODE_POSITION)
        {
            delta.z = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (mode == OBJECT_EDIT_MODE_ROTATION)
        {
            rotation.z = GameNormalizeAngle(difference * 10.0f + rotation.z);
            object->SetRotation(&rotation);
        }
    }
    SendEditEndNotification(2);
    dragMatrix = matrix;
}

// 0x00072f00
void CObjectEdit::ApplyChanges(int axis, float difference)
{
    if (target == OBJECT_EDIT_TARGET_OBJECT)
        ApplyObjectChanges(axis, difference);
    else if (target == OBJECT_EDIT_TARGET_ATTACHED)
        ApplyAttachedChanges(axis, difference);
}

// 0x00072f20
void CObjectEdit::ProcessMouseMove()
{
    POINT point;
    DWORD vertical = 0;
    GetCursorPos(&point);
    int axis = (int)hoveredButton;
    BYTE reverse = 0;
    if (axis == 0)
    {
        reverse = axisReversed[0];
        vertical = axisVertical[0];
    }
    else if (axis == 1)
    {
        reverse = axisReversed[1];
        vertical = axisVertical[1];
    }
    else if (axis == 2)
    {
        reverse = axisReversed[2];
        vertical = axisVertical[2];
    }
    int delta;
    if (mode == OBJECT_EDIT_MODE_ROTATION)
    {
        if (!vertical)
            delta = reverse ? mouse.y - point.y : point.y - mouse.y;
        else
            delta = reverse ? mouse.x - point.x : point.x - mouse.x;
    }
    else
    {
        if (!vertical)
            delta = reverse ? mouse.x - point.x : point.x - mouse.x;
        else
            delta = reverse ? mouse.y - point.y : point.y - mouse.y;
    }
    if (delta)
    {
        ApplyChanges(axis, (float)delta * 0.01f);
        ResetMousePos();
    }
}

// 0x00072ff0
#pragma inline_depth(0)
BOOL CObjectEdit::MsgProc(UINT message, WPARAM, LPARAM)
{
    if (!enabled)
        return FALSE;
    if (message == WM_LBUTTONDOWN)
    {
        if (!dragging && hoveredButton != (DWORD)OBJECT_EDIT_BUTTON_NONE && (hoveredButton == OBJECT_EDIT_BUTTON_X_AXIS || hoveredButton == OBJECT_EDIT_BUTTON_Y_AXIS || hoveredButton == OBJECT_EDIT_BUTTON_Z_AXIS))
        {
            dragging = true;
            GetCursorPos(&mouse);
            GetCursorPos(&dragStart);
            ScreenToClient(g_inputGameWindow, &dragStart);
            SetCapture(g_inputGameWindow);
            ((int(WINAPI*)(BOOL))g_archiveRealShowCursor)(FALSE);
            ClipCursor(0);
            CObjectPool* pool = g_pNetGame->pools->objects;
            CEntity* object = pool->Get(objectId);
            if (object)
                object->GetMatrix(&dragMatrix);
            return TRUE;
        }
    }
    else if (message == WM_LBUTTONUP)
    {
        if (dragging)
        {
            dragging = false;
            ReleaseCapture();
            ((int(WINAPI*)(BOOL))g_archiveRealShowCursor)(TRUE);
            POINT point;
            if (hoveredButton == OBJECT_EDIT_BUTTON_X_AXIS)
                point = *(POINT*)&xAxisButton;
            else if (hoveredButton == OBJECT_EDIT_BUTTON_Y_AXIS)
                point = *(POINT*)&yAxisButton;
            else if (hoveredButton == OBJECT_EDIT_BUTTON_Z_AXIS)
                point = *(POINT*)&zAxisButton;
            else
                point = dragStart;
            ClientToScreen(g_inputGameWindow, &point);
            SetCursorPos(point.x, point.y);
            TryChangeProcessType();
            return TRUE;
        }
        if (hoveredButton == OBJECT_EDIT_BUTTON_POSITION)
        {
            SetEditMode(OBJECT_EDIT_MODE_POSITION);
            return TRUE;
        }
        if (hoveredButton == OBJECT_EDIT_BUTTON_ROTATION)
        {
            SetEditMode(OBJECT_EDIT_MODE_ROTATION);
            return TRUE;
        }
        if (hoveredButton == OBJECT_EDIT_BUTTON_SCALE)
        {
            SetEditMode(OBJECT_EDIT_MODE_SCALE);
            return TRUE;
        }
        if (hoveredButton == OBJECT_EDIT_BUTTON_SAVE)
        {
            Disable(TRUE);
            return TRUE;
        }
    }
    else if (message == WM_MOUSEMOVE && dragging)
    {
        ProcessMouseMove();
        return TRUE;
    }
    return FALSE;
}
#pragma inline_depth()

// 0x00073220
void CObjectEdit::Render()
{
    CMatrix matrix;
    controlsVisible = FALSE;
    if (!enabled)
        return;
    WORD leftRight, upDown;
    WORD keys = g_pGame->GetPlayerPed()->GetKeys(&leftRight, &upDown);
    if (dragging)
        g_gameD3DDevice->ShowCursor(FALSE);
    else if (keys & 8)
        g_pGame->SetCursorMode(0, TRUE);
    else
    {
        g_gameD3DDevice->ShowCursor(TRUE);
        g_pGame->SetCursorMode(3, TRUE);
    }
    if (!g_pNetGame)
        return;
    if (target == OBJECT_EDIT_TARGET_OBJECT)
    {
        WORD id = objectId;
        CObjectPool* pool = g_pNetGame->GetObjectPool();
        CEntity* object = pool->Get(id);
        if (object)
        {
            object->GetMatrix(&matrix);
            if (RenderControls(&matrix, object->GetDistanceToCamera() * g_objectEditDistanceScale))
                controlsVisible = TRUE;
        }
    }
    else if (target == OBJECT_EDIT_TARGET_ATTACHED)
    {
        CEntity* object = (CEntity*)g_pGame->GetPlayerPed()->GetAccessory(attachedIndex);
        // Reload the index and player after the first call, even when object is null.
        PedAccessoryState* info = g_pGame->GetPlayerPed()->GetAccessoryInfo(attachedIndex);
        if (object)
        {
            object->GetMatrix(&matrix);
            float distance = object->GetDistanceToCamera();
            if (mode == OBJECT_EDIT_MODE_POSITION)
            {
                CMatrix boneMatrix;
                g_pGame->GetPlayerPed()->GetBoneMatrix(&boneMatrix, info->bone);
                // Preserve matrix position and all three untouched padding DWORDs.
                matrix.up = boneMatrix.up;
                matrix.right = boneMatrix.right;
                matrix.at = boneMatrix.at;
            }
            if (RenderControls(&matrix, distance * g_objectEditDistanceScale))
                controlsVisible = TRUE;
        }
    }
    if (!dragging)
        TryChangeProcessType();
}

