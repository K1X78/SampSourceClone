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
    unknown7c = 0;
    unknown113 = 0xffffffff;
    unknown80 = 0;
    unknown84 = 0;
    unknown78 = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    flags[4] = 0;
    flags[0] = 0;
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
        if (unknown7c == 0)
            return g_objectEditGlyphXPosition;
        if (unknown7c == 1)
            return g_objectEditGlyphXRotation;
        if (unknown7c == 2)
            return g_objectEditGlyphXScale;
    }
    else if (axis == 1)
    {
        if (unknown7c == 0)
            return g_objectEditGlyphYPosition;
        if (unknown7c == 1)
            return g_objectEditGlyphYRotation;
        if (unknown7c == 2)
            return g_objectEditGlyphYScale;
    }
    else if (axis == 2)
    {
        if (unknown7c == 0)
            return g_objectEditGlyphZPosition;
        if (unknown7c == 1)
            return g_objectEditGlyphZRotation;
        if (unknown7c == 2)
            return g_objectEditGlyphZScale;
    }
    return g_objectEditGlyphDefault;
}

// 0x00071ae0
void CObjectEdit::CenterButtonRect(RECT* out, const POINT* center)
{
    SIZE* size = (SIZE*)unknown00;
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
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
__declspec(naked) void CObjectEdit::TryChangeProcessType()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm call dword ptr [GetCursorPos]  ; ff15ec731110
    __asm _emit 0x8b __asm _emit 0x15 __asm _emit 0x1c __asm _emit 0x7c __asm _emit 0xc9 __asm _emit 0x00  ; mov edx, dword ptr [0xc97c1c]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call dword ptr [ScreenToClient]  ; ff15e8731110
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x84]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x10071b7c
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esi + 0x113], 0xffffffff
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x61  ; mov ecx, dword ptr [eax + 0x61]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0xe5  ; je 0x10071b6d
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x57  ; push edi
    __asm mov edi, dword ptr [PtInRect]  ; 8b3de4731110
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x08  ; lea eax, [esi + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071bb3
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 0
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x18  ; lea eax, [esi + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071bd7
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 1
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x28  ; lea eax, [esi + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071bfb
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 2
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x38  ; lea eax, [esi + 0x38]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071c1f
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 3
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x48  ; lea eax, [esi + 0x48]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071c43
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 4
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x58  ; lea eax, [esi + 0x58]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10071c67
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], 5
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x68  ; lea eax, [esi + 0x68]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0xf7 __asm _emit 0xd8  ; neg eax
    __asm _emit 0x1b __asm _emit 0xc0  ; sbb eax, eax
    __asm _emit 0x83 __asm _emit 0xe0 __asm _emit 0x0b  ; and eax, 0xb
    __asm _emit 0x48  ; dec eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x13 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x113], eax
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
}

// 0x00071c90
void CObjectEdit::SetEditMode(int mode)
{
    if (unknown78 == 1 && mode == 2)
        mode = 0;
    unknown7c = mode;
}

// 0x00071cb0
void CObjectEdit::ApplyAttachedChanges(int axis, float difference)
{
    int slot = *(int*)((BYTE*)this + 0x8a);
    CPed* ped = g_pGame->GetPlayerPed();
    if (slot < 0 || slot >= 10 || !ped->m_accessoryOccupied[slot])
        return;
    PedAccessoryState* info = &ped->m_accessoryInfo[slot];
    if (!info)
        return;
    if (axis == 0)
    {
        if (unknown7c == 0)
            info->offset.x = difference * 0.1f + info->offset.x;
        else if (unknown7c == 1)
            info->rotation.x = GameNormalizeAngle(difference * 10.0f + info->rotation.x);
        else if (unknown7c == 2)
        {
            // The unrounded x87 sum is compared, including its unordered behavior.
            if ((info->scale.x = difference * 0.1f + info->scale.x) < 0.0f)
                info->scale.x = 0;
        }
    }
    else if (axis == 1)
    {
        if (unknown7c == 0)
            info->offset.y = difference * 0.1f + info->offset.y;
        else if (unknown7c == 1)
            info->rotation.y = GameNormalizeAngle(difference * 10.0f + info->rotation.y);
        else if (unknown7c == 2)
        {
            // The unrounded x87 sum is compared, including its unordered behavior.
            if ((info->scale.y = difference * 0.1f + info->scale.y) < 0.0f)
                info->scale.y = 0;
        }
    }
    else if (axis == 2)
    {
        if (unknown7c == 0)
            info->offset.z = difference * 0.1f + info->offset.z;
        else if (unknown7c == 1)
            info->rotation.z = GameNormalizeAngle(difference * 10.0f + info->rotation.z);
        else if (unknown7c == 2)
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
    BYTE* state = (BYTE*)this;
    *(int*)(state + 0xa7) = x;
    *(int*)(state + 0xab) = y;
    SetCursorPos(x, y);
}

// 0x00071ec0
void CObjectEdit::EnterEditObject(WORD id, BOOL playerObject)
{
    unknown80 = 1;
    unknown78 = 1;
    SetEditMode(0);
    objectId = id;
    *(BOOL*)((BYTE*)this + 0x8e) = playerObject;
    flags[0] = 0;
    g_pGame->SetCursorMode(0, TRUE);
    g_pGame->ResetInputEnableWait();
    g_pGame->ProcessInputEnabling();
    if (!g_pNetGame)
        return;
    BYTE* pool = *(BYTE**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x14);
    // Native permits ID2100, including its unproven adjacent storage access.
    if (id > 2100 || !*(DWORD*)(pool + 4 + id * 4))
        return;
    BYTE* object = *(BYTE**)(pool + 0x20d4 + id * 4);
    if (!object)
        return;
    CVector* rotation = ((CObject*)object)->GetRotation();
    *(DWORD*)((BYTE*)this + 0x92) = *(DWORD*)&rotation->x;
    *(DWORD*)((BYTE*)this + 0x96) = *(DWORD*)&rotation->y;
    *(DWORD*)((BYTE*)this + 0x9a) = *(DWORD*)&rotation->z;
}

// 0x00071f80
void CObjectEdit::EnterEditAttachedObject(int index)
{
    unknown80 = 1;
    unknown78 = 2;
    SetEditMode(0);
    *(int*)((BYTE*)this + 0x8a) = index;
    objectId = 0xffff;
    flags[0] = 1;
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
        if (unknown113 == 0)
            background = flags[1] ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(0), 1, &rect, 0x105, 0xff9999cc);
        CenterButtonRect((RECT*)((BYTE*)this + 0x8), (const POINT*)&rect);
    }
    else if (processType == 1)
    {
        if (unknown113 == 1)
            background = flags[1] ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(1), 1, &rect, 0x105, 0xffcc9999);
        CenterButtonRect((RECT*)((BYTE*)this + 0x18), (const POINT*)&rect);
    }
    else if (processType == 2)
    {
        if (unknown113 == 2)
            background = flags[1] ? 0xff774444 : 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, GetRenderChar(2), 1, &rect, 0x105, 0xff99cc99);
        CenterButtonRect((RECT*)((BYTE*)this + 0x28), (const POINT*)&rect);
    }
    else if (processType == 3)
    {
        if (unknown113 == 3)
            background = 0xffaaaaaa;
        if (unknown7c == 0)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, (const char*)&g_inputCommandRpcId, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect((RECT*)((BYTE*)this + 0x38), (const POINT*)&rect);
    }
    else if (processType == 4)
    {
        if (unknown113 == 4)
            background = 0xffaaaaaa;
        if (unknown7c == 1)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphDefault, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect((RECT*)((BYTE*)this + 0x48), (const POINT*)&rect);
    }
    else if (processType == 5)
    {
        if (unknown113 == 5)
            background = 0xffaaaaaa;
        if (unknown7c == 2)
            background = 0xff774444;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphScale, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect((RECT*)((BYTE*)this + 0x58), (const POINT*)&rect);
    }
    else if (processType == 10)
    {
        if (unknown113 == 10)
            background = 0xffaaaaaa;
        largeFont->DrawTextA(0, g_objectEditGlyphMax, 1, &rect, 0x105, background);
        smallFont->DrawTextA(0, g_objectEditGlyphSave, 1, &rect, 0x105, 0xff999999);
        CenterButtonRect((RECT*)((BYTE*)this + 0x68), (const POINT*)&rect);
    }
}

// 0x00072350
void CObjectEdit::SendEditEndNotification(int status)
{
    CObjectPool* pool = ((CNetGame*)g_pNetGame)->GetObjectPool();
    CEntity* object = pool->Get(objectId);
    if (!object)
        return;
    if (status == 2 && (LONG)(GetTickCount() - lastTick) < 250)
        return;
    lastTick = GetTickCount();
    float rx, ry, rz;
    rx = *(float*)((BYTE*)this + 0x92);
    ry = *(float*)((BYTE*)this + 0x96);
    rz = *(float*)((BYTE*)this + 0x9a);
    CMatrix matrix;
    object->GetMatrix(&matrix);
    RakNet::BitStream stream;
    if (*(DWORD*)((BYTE*)this + 0x8e))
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
    (*(RakClientInterface**)((BYTE*)g_pNetGame + 0x2c))->RPC(const_cast<int*>(&g_objectEditRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00072560
void CObjectEdit::SendAttachedEditEndNotification(int status)
{
    RakNet::BitStream stream;
    int index = *(int*)((BYTE*)this + 0x8a);
    CPed* ped = g_pGame->GetPlayerPed();
    // Inline native occupancy/bounds lookup; the 52-byte record remains live.
    PedAccessoryState* info = index >= 0 && index < 10 && ped->m_accessoryOccupied[index] ? &ped->m_accessoryInfo[index] : 0;
    DWORD value = status;
    stream.Write(value);
    value = *(DWORD*)((BYTE*)this + 0x8a);
    stream.Write(value);
    stream.Write((const char*)info, 52);
    (*(RakClientInterface**)((BYTE*)g_pNetGame + 0x2c))->RPC(const_cast<int*>(&g_objectEditAttachedRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00072660
void CObjectEdit::Disable(BOOL send)
{
    BOOL notify = FALSE;
    if (send)
        notify = TRUE;
    unknown80 = 0;
    g_pGame->SetCursorMode(0, TRUE);
    if (g_pInput->GetEnabledState())
    {
        g_pInput->Close();
        g_pInput->Open();
    }
    if (unknown78 == 2)
        SendAttachedEditEndNotification(notify);
    if (unknown78 == 1)
        SendEditEndNotification(notify);
}

// 0x000726d0
extern "C" char asm_d_90e96a6137[];
#pragma comment(linker, "/alternatename:_asm_d_90e96a6137=__real@3f800000") // @0x10117b9c
extern "C" void asm_f_1a9ec321a5();
#pragma comment(linker, "/alternatename:_asm_f_1a9ec321a5=?GetMaxSizeChar@CObjectEdit@@QAEPBDXZ")
extern "C" void asm_f_3b566e3ef3();
#pragma comment(linker, "/alternatename:_asm_f_3b566e3ef3=?DrawButton@CObjectEdit@@QAEXHUtagRECT@@@Z")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_594baa92cc();
#pragma comment(linker, "/alternatename:_asm_f_594baa92cc=?GameTransformPoint@@YAXPAUCVector@@PBVCMatrix@@PBU1@@Z")
extern "C" void asm_f_64d3720dde();
#pragma comment(linker, "/alternatename:_asm_f_64d3720dde=?WorldToScreen@CObjectEdit@@QAEMPBUCVector@@PAM@Z")
extern "C" void asm_f_dbcaf2f7c0();
#pragma comment(linker, "/alternatename:_asm_f_dbcaf2f7c0=?ClearButtonRect@CObjectEdit@@QAEXPAUtagRECT@@@Z")
__declspec(naked) BOOL CObjectEdit::RenderControlsForObject(const CMatrix* matrix, float axisSize)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x48  ; sub esp, 0x48
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xca __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10072ab1
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x0f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x10f]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x1f  ; je 0x10072710
    __asm _emit 0x8b __asm _emit 0x3a  ; mov edi, dword ptr [edx]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff  ; push 0xff000000
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; push 0x505
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; lea eax, [esp + 0x40]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm call asm_f_1a9ec321a5
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x52  ; push edx
    __asm _emit 0xff __asm _emit 0x57 __asm _emit 0x38  ; call dword ptr [edi + 0x38]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov ecx, dword ptr [esp + 0x40]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov edx, dword ptr [esp + 0x44]
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x3c  ; mov ebp, dword ptr [esp + 0x3c]
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x2b __asm _emit 0xd5  ; sub edx, ebp
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x0e  ; mov dword ptr [esi], ecx
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x04  ; mov dword ptr [esi + 4], edx
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x34  ; call dword ptr [ecx + 0x34]
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; mov ebx, dword ptr [esp + 0x5c]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; mov edx, dword ptr [esp + 0x60]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x29 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10072ab1
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60  ; fld dword ptr [esp + 0x60]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0xd9 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; fst dword ptr [esp + 0x60]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10072ab1
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x10  ; call dword ptr [edx + 0x10]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x68 __asm _emit 0xcc __asm _emit 0x99 __asm _emit 0x99 __asm _emit 0xff  ; push 0xff9999cc
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x14  ; call dword ptr [ecx + 0x14]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x44  ; call dword ptr [ecx + 0x44]
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xa3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0xa3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x7f  ; jne 0x10072884
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x30  ; fsub dword ptr [esp + 0x30]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x34  ; fsub dword ptr [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xde __asm _emit 0xd9  ; fcompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x35  ; jp 0x1007285b
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; fcomp dword ptr [esp + 0x30]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x13  ; jp 0x10072848
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa4], 1
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xb7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xb7], 0
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x10072884
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa4], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xb7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xb7], 0
    __asm _emit 0xeb __asm _emit 0x29  ; jmp 0x10072884
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x34  ; fcomp dword ptr [esp + 0x34]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x09  ; jp 0x10072873
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa4], 1
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x1007287a
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa4], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xb7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xb7], 1
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x00  ; mov dword ptr [ebp], edi
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x04  ; mov dword ptr [ebp + 4], eax
    __asm _emit 0x8d __asm _emit 0x4f __asm _emit 0x01  ; lea ecx, [edi + 1]
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0x08  ; mov dword ptr [ebp + 8], ecx
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0x0c  ; mov dword ptr [ebp + 0xc], edx
    __asm call asm_f_3b566e3ef3
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; mov edx, dword ptr [esp + 0x60]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xac __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10072ab1
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; mov ecx, dword ptr [esp + 0x5c]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ecx
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x6f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10072ab1
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x10  ; call dword ptr [ecx + 0x10]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x68 __asm _emit 0x99 __asm _emit 0x99 __asm _emit 0xcc __asm _emit 0xff  ; push 0xffcc9999
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x14  ; call dword ptr [edx + 0x14]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x44  ; call dword ptr [edx + 0x44]
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xa3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0xa3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x7f  ; jne 0x100729fb
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x30  ; fsub dword ptr [esp + 0x30]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x34  ; fsub dword ptr [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xde __asm _emit 0xd9  ; fcompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x35  ; jp 0x100729d2
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; fcomp dword ptr [esp + 0x30]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x13  ; jp 0x100729bf
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa5], 1
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbb], 0
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x100729fb
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa5], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbb], 0
    __asm _emit 0xeb __asm _emit 0x29  ; jmp 0x100729fb
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x34  ; fcomp dword ptr [esp + 0x34]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x09  ; jp 0x100729ea
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa5], 1
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100729f1
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa5], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbb], 1
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x89 __asm _emit 0x7d __asm _emit 0x00  ; mov dword ptr [ebp], edi
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x04  ; mov dword ptr [ebp + 4], eax
    __asm _emit 0x8d __asm _emit 0x4f __asm _emit 0x01  ; lea ecx, [edi + 1]
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0x08  ; mov dword ptr [ebp + 8], ecx
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0x0c  ; mov dword ptr [ebp + 0xc], edx
    __asm call asm_f_3b566e3ef3
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60  ; mov eax, dword ptr [esp + 0x60]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x74 __asm _emit 0x39  ; je 0x10072ab1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x5c  ; mov edx, dword ptr [esp + 0x5c]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edx
    __asm call asm_f_594baa92cc
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_64d3720dde
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10072abd
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x48  ; add esp, 0x48
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x10  ; call dword ptr [ecx + 0x10]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x68 __asm _emit 0x99 __asm _emit 0xcc __asm _emit 0x99 __asm _emit 0xff  ; push 0xff99cc99
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x14  ; call dword ptr [edx + 0x14]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x07 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x107]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x44  ; call dword ptr [edx + 0x44]
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xa3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0xa3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x7f  ; jne 0x10072b76
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x30  ; fsub dword ptr [esp + 0x30]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x34  ; fsub dword ptr [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs 
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xde __asm _emit 0xd9  ; fcompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x35  ; jp 0x10072b4d
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; fcomp dword ptr [esp + 0x30]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x13  ; jp 0x10072b3a
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa6], 1
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbf], 0
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x10072b76
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa6], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbf], 0
    __asm _emit 0xeb __asm _emit 0x29  ; jmp 0x10072b76
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x34  ; fcomp dword ptr [esp + 0x34]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x09  ; jp 0x10072b65
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0xa6], 1
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x10072b6c
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xa6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0xa6], 0
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xbf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xbf], 1
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xdc  ; mov ebx, esp
    __asm _emit 0x89 __asm _emit 0x3b  ; mov dword ptr [ebx], edi
    __asm _emit 0x89 __asm _emit 0x43 __asm _emit 0x04  ; mov dword ptr [ebx + 4], eax
    __asm _emit 0x8d __asm _emit 0x4f __asm _emit 0x01  ; lea ecx, [edi + 1]
    __asm _emit 0x89 __asm _emit 0x4b __asm _emit 0x08  ; mov dword ptr [ebx + 8], ecx
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x53 __asm _emit 0x0c  ; mov dword ptr [ebx + 0xc], edx
    __asm call asm_f_3b566e3ef3
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; fld dword ptr [esp + 0x30]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; fld dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xcc  ; mov ecx, esp
    __asm _emit 0x89 __asm _emit 0x39  ; mov dword ptr [ecx], edi
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x89 __asm _emit 0x59 __asm _emit 0x04  ; mov dword ptr [ecx + 4], ebx
    __asm _emit 0x8d __asm _emit 0x6f __asm _emit 0x01  ; lea ebp, [edi + 1]
    __asm _emit 0x8d __asm _emit 0x43 __asm _emit 0x01  ; lea eax, [ebx + 1]
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x08  ; mov dword ptr [ecx + 8], ebp
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], eax
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; mov dword ptr [esp + 0x68], eax
    __asm call asm_f_3b566e3ef3
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xa2 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0xa2]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x33  ; je 0x10072c1f
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0xba __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov edx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xd0  ; sub edx, eax
    __asm _emit 0x03 __asm _emit 0xfa  ; add edi, edx
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x3a  ; mov dword ptr [edx], edi
    __asm _emit 0xb9 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov ecx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; mov eax, dword ptr [esp + 0x64]
    __asm _emit 0x03 __asm _emit 0xe9  ; add ebp, ecx
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x04  ; mov dword ptr [edx + 4], ebx
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x08  ; mov dword ptr [edx + 8], ebp
    __asm _emit 0x6a __asm _emit 0x05  ; push 5
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], eax
    __asm call asm_f_3b566e3ef3
    __asm _emit 0xeb __asm _emit 0x0b  ; jmp 0x10072c2a
    __asm _emit 0x8d __asm _emit 0x4e __asm _emit 0x58  ; lea ecx, [esi + 0x58]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dbcaf2f7c0
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0xba __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov edx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xd0  ; sub edx, eax
    __asm _emit 0x03 __asm _emit 0xfa  ; add edi, edx
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x3a  ; mov dword ptr [edx], edi
    __asm _emit 0xb9 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov ecx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; mov eax, dword ptr [esp + 0x64]
    __asm _emit 0x03 __asm _emit 0xe9  ; add ebp, ecx
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x04  ; mov dword ptr [edx + 4], ebx
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x08  ; mov dword ptr [edx + 8], ebp
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], eax
    __asm call asm_f_3b566e3ef3
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0xb9 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov ecx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x03 __asm _emit 0xf9  ; add edi, ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; mov ecx, dword ptr [esp + 0x64]
    __asm _emit 0xba __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov edx, 0xfffffffe
    __asm _emit 0x2b __asm _emit 0xd0  ; sub edx, eax
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x38  ; mov dword ptr [eax], edi
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x04  ; mov dword ptr [eax + 4], ebx
    __asm _emit 0x03 __asm _emit 0xea  ; add ebp, edx
    __asm _emit 0x89 __asm _emit 0x68 __asm _emit 0x08  ; mov dword ptr [eax + 8], ebp
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], ecx
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_3b566e3ef3
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x48  ; add esp, 0x48
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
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
    CObject* object = (CObject*)((CNetGame*)g_pNetGame)->GetObjectPool()->Get(objectId);
    if (!object)
        return;
    float x, y, z;
    object->GetEulerInverted(&x, &y, &z);
    object->ClearBackendFlag8();
    CMatrix matrix;
    memcpy(&matrix, (BYTE*)this + 0xc3, 64);
    position = matrix.position;
    if (axis == 0)
    {
        if (unknown7c == 0)
        {
            delta.x = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (unknown7c == 1)
        {
            float* rotation = (float*)((BYTE*)this + 0x92);
            rotation[0] = GameNormalizeAngle(difference * 10.0f + rotation[0]);
            object->SetRotation((CVector*)rotation);
        }
    }
    else if (axis == 1)
    {
        if (unknown7c == 0)
        {
            delta.y = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (unknown7c == 1)
        {
            *(float*)((BYTE*)this + 0x96) = GameNormalizeAngle(difference * 10.0f + *(float*)((BYTE*)this + 0x96));
            object->SetRotation((CVector*)((BYTE*)this + 0x92));
        }
    }
    else if (axis == 2)
    {
        if (unknown7c == 0)
        {
            delta.z = difference;
            GameTransformPoint(&position, &matrix, &delta);
            matrix.position = position;
            object->Move(position.x, position.y, position.z, 1.0f, -1000.0f, -1000.0f, -1000.0f);
        }
        else if (unknown7c == 1)
        {
            *(float*)((BYTE*)this + 0x9a) = GameNormalizeAngle(difference * 10.0f + *(float*)((BYTE*)this + 0x9a));
            object->SetRotation((CVector*)((BYTE*)this + 0x92));
        }
    }
    SendEditEndNotification(2);
    memcpy((BYTE*)this + 0xc3, &matrix, 64);
}

// 0x00072f00
void CObjectEdit::ApplyChanges(int axis, float difference)
{
    if (unknown78 == 1)
        ApplyObjectChanges(axis, difference);
    else if (unknown78 == 2)
        ApplyAttachedChanges(axis, difference);
}

// 0x00072f20
void CObjectEdit::ProcessMouseMove()
{
    POINT point;
    DWORD vertical = 0;
    GetCursorPos(&point);
    BYTE* state = (BYTE*)this;
    int axis = (int)unknown113;
    BYTE reverse = 0;
    if (axis == 0)
    {
        reverse = state[0xa4];
        vertical = *(DWORD*)(state + 0xb7);
    }
    else if (axis == 1)
    {
        reverse = state[0xa5];
        vertical = *(DWORD*)(state + 0xbb);
    }
    else if (axis == 2)
    {
        reverse = state[0xa6];
        vertical = *(DWORD*)(state + 0xbf);
    }
    int delta;
    if (unknown7c == 1)
    {
        if (!vertical)
            delta = reverse ? *(int*)(state + 0xab) - point.y : point.y - *(int*)(state + 0xab);
        else
            delta = reverse ? *(int*)(state + 0xa7) - point.x : point.x - *(int*)(state + 0xa7);
    }
    else
    {
        if (!vertical)
            delta = reverse ? *(int*)(state + 0xa7) - point.x : point.x - *(int*)(state + 0xa7);
        else
            delta = reverse ? *(int*)(state + 0xab) - point.y : point.y - *(int*)(state + 0xab);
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
    BYTE* state = (BYTE*)this;
    if (!unknown80)
        return FALSE;
    if (message == WM_LBUTTONDOWN)
    {
        if (!state[0xa3] && (DWORD)unknown113 != (DWORD)-1 && ((DWORD)unknown113 == 0 || (DWORD)unknown113 == 1 || (DWORD)unknown113 == 2))
        {
            state[0xa3] = 1;
            GetCursorPos((POINT*)(state + 0xa7));
            GetCursorPos((POINT*)(state + 0xaf));
            ScreenToClient(g_inputGameWindow, (POINT*)(state + 0xaf));
            SetCapture(g_inputGameWindow);
            ((int(WINAPI*)(BOOL))g_archiveRealShowCursor)(FALSE);
            ClipCursor(0);
            CObjectPool* pool = *(CObjectPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x14);
            CEntity* object = pool->Get(objectId);
            if (object)
                object->GetMatrix((CMatrix*)(state + 0xc3));
            return TRUE;
        }
    }
    else if (message == WM_LBUTTONUP)
    {
        if (state[0xa3])
        {
            state[0xa3] = 0;
            ReleaseCapture();
            ((int(WINAPI*)(BOOL))g_archiveRealShowCursor)(TRUE);
            POINT point;
            if (unknown113 == 0)
                point = *(POINT*)(state + 8);
            else if (unknown113 == 1)
                point = *(POINT*)(state + 0x18);
            else if (unknown113 == 2)
                point = *(POINT*)(state + 0x28);
            else
                point = *(POINT*)(state + 0xaf);
            ClientToScreen(g_inputGameWindow, &point);
            SetCursorPos(point.x, point.y);
            TryChangeProcessType();
            return TRUE;
        }
        if (unknown113 == 3)
        {
            SetEditMode(0);
            return TRUE;
        }
        if (unknown113 == 4)
        {
            SetEditMode(1);
            return TRUE;
        }
        if (unknown113 == 5)
        {
            SetEditMode(2);
            return TRUE;
        }
        if (unknown113 == 10)
        {
            Disable(TRUE);
            return TRUE;
        }
    }
    else if (message == WM_MOUSEMOVE && state[0xa3])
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
    unknown84 = 0;
    if (!unknown80)
        return;
    WORD leftRight, upDown;
    WORD keys = g_pGame->GetPlayerPed()->GetKeys(&leftRight, &upDown);
    if (flags[1])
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
    if (unknown78 == 1)
    {
        WORD id = objectId;
        BYTE* pool = *(BYTE**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0x14);
        if (id <= 2100 && *(DWORD*)(pool + 4 + id * 4))
        {
            CEntity* object = *(CEntity**)(pool + 0x20d4 + id * 4);
            if (object)
            {
                object->GetMatrix(&matrix);
                if (RenderControls(&matrix, object->GetDistanceToCamera() * g_objectEditDistanceScale))
                    unknown84 = 1;
            }
        }
    }
    else if (unknown78 == 2)
    {
        CEntity* object = (CEntity*)g_pGame->GetPlayerPed()->GetAccessory(*(int*)((BYTE*)this + 0x8a));
        // Reload the index and player after the first call, even when object is null.
        PedAccessoryState* info = g_pGame->GetPlayerPed()->GetAccessoryInfo(*(int*)((BYTE*)this + 0x8a));
        if (object)
        {
            object->GetMatrix(&matrix);
            float distance = object->GetDistanceToCamera();
            if (!unknown7c)
            {
                CMatrix boneMatrix;
                g_pGame->GetPlayerPed()->GetBoneMatrix(&boneMatrix, *(int*)((BYTE*)info + 4));
                // Preserve matrix position and all three untouched padding DWORDs.
                matrix.up = boneMatrix.up;
                matrix.right = boneMatrix.right;
                matrix.at = boneMatrix.at;
            }
            if (RenderControls(&matrix, distance * g_objectEditDistanceScale))
                unknown84 = 1;
        }
    }
    if (!flags[1])
        TryChangeProcessType();
}

// Out-of-line copies the original keeps (nothing calls them); transcribed (see tools: asmgen.py).
// 0x00017850
__declspec(naked) WORD CObjectEdit::GetObjectId()
{
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ax, word ptr [ecx + 0x88]
    __asm _emit 0xc3  ; ret
}
// 0x000715a0
__declspec(naked) float ObjectEditFabsCopy(float)
{
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0xd9 __asm _emit 0xe1  ; fabs
    __asm _emit 0xc3  ; ret
}
