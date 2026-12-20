#include "playertags.h"
#include "chatbubble.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "deathwindow.h"
#include "fontrender.h"
#include "game/aimstuff.h"
#include "game/game.h"
#include "game/playerped.h"
#include "game/quaternion.h"
#include "game/util.h"
#include "game/vehicle.h"
#include "gui.h"
#include "main.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include <new>
#include <stdio.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x0017e988
__declspec(selectany) CMatrix g_nametagVehicleMatrix;
// 0x0017eb08
__declspec(selectany) char g_nametagName[128];
// 0x0017eb88
__declspec(selectany) CMatrix g_nametagLocalMatrix;
// 0x0017ebcc
__declspec(selectany) CVector g_nametagBone;
// 0x0017ebf4
__declspec(selectany) CVector g_nametagDrawPosition;
// 0x0011c7a4
extern __declspec(selectany) const Scripting::OpcodeInfo g_nametagLineOfSightCommand = {0x6bd, "ffffffiiiii"};
// 0x0011c7b8
extern __declspec(selectany) const char g_nametagNameFormat[8] = "%s (%d)";
// 0x00140878
extern PlayerTagVertex g_playerTagVertices[12];
// 0x0011c674
extern __declspec(selectany) const float g_playerTagFillScale = 0.38461539149284363f;
// 0x0011c678
extern __declspec(selectany) const float g_playerTagInnerBottom = 23.0f;
// 0x0011c67c
extern __declspec(selectany) const float g_playerTagHalfWidth = 19.0f;
// 0x0011c680
extern __declspec(selectany) const float g_playerTagOuterRight = 21.0f;
// 0x0011c684
extern __declspec(selectany) const float g_playerTagOuterBottom = 24.0f;
// 0x0011c688
extern __declspec(selectany) const float g_playerTagOuterTop = 18.0f;
// 0x00117874
extern __declspec(selectany) const float g_playerTagOuterLeft = 20.0f;
// 0x0011797c
extern __declspec(selectany) const float g_playerTagArmourOffset = 8.0f;
// 0x0011c670
extern __declspec(selectany) const float g_playerTagDistanceHeight = 0.0475f;
// 0x00118388
extern __declspec(selectany) const char g_playerTagStatusBack[2] = "C";
// 0x00118370
extern __declspec(selectany) const char g_playerTagStatusFront[2] = "E";
// 0x0006d090
void CPlayerTags::OnLostDevice()
{
    if (state)
    {
        state->Release();
        state = 0;
    }
    if (sprite)
        sprite->OnLostDevice();
}
// 0x0006d0c0
void CPlayerTags::OnResetDevice()
{
    if (sprite)
        sprite->OnResetDevice();
    if (!state)
        device->CreateStateBlock(D3DSBT_ALL, &state);
}

// 0x0006c730
CPlayerTags::CPlayerTags(IDirect3DDevice9* value)
{
    device = value;
    state = 0;
    sprite = 0;
    D3DXCreateSprite(device, &sprite);
}

// 0x0006c760
CPlayerTags::~CPlayerTags()
{
    if (state)
        state->Release();
    // Original uses scalar delete storage release, not COM Release.
    if (sprite)
    {
        ::operator delete(sprite);
        sprite = 0;
    }
}
// 0x0006c790
void CPlayerTags::EndHealthBar()
{
    if (sprite)
        sprite->End();
    if (state)
        state->Apply();
}
// 0x0006c7c0
void CPlayerTags::BeginLabel()
{
    if (sprite)
        sprite->Begin(0x10);
}
// 0x0006c7d0
void CPlayerTags::EndLabel()
{
    if (sprite)
        sprite->End();
}
// 0x0006d0f0
void CPlayerTags::BeginHealthBar()
{
    if (!state)
        OnResetDevice();
    if (state)
        state->Capture();
    if (sprite)
        sprite->Begin(1);
    device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    device->SetVertexShader(0);
    device->SetPixelShader(0);
    device->SetRenderState(D3DRS_ZENABLE, FALSE);
}

// 0x0006cae0
void CPlayerTags::DrawHealthBar(const CVector* position, float health, float armour, float distance)
{
    CVector point;
    memcpy(&point, position, 12);
    float lift = distance * 0.0475f;
    point.z = lift + point.z + 0.2f;
    D3DVIEWPORT9 viewport;
    device->GetViewport(&viewport);
    D3DXMATRIX identity;
    D3DXMatrixIdentity(&identity);
    D3DXVECTOR3 projected;
    D3DXVec3Project(&projected, (D3DXVECTOR3*)&point, &viewport, (D3DXMATRIX*)&g_deviceProjectionMatrix, (D3DXMATRIX*)&g_deviceViewMatrix, &identity);
    if (projected.z > 1.0f) return;
    if (health < g_objectScaleLowerBound) return;
    projected.x = (float)(int)projected.x;
    projected.y = (float)(int)projected.y;
    float& x = projected.x;
    float& y = projected.y;
    PlayerTagVertex *border = g_playerTagVertices, *background = border + 4, *fill = border + 8;
    fill[0].color = fill[1].color = fill[2].color = fill[3].color = 0xffb92228;
    background[0].color = background[1].color = background[2].color = background[3].color = 0xff4b0b14;
    border[0].x = x - g_playerTagOuterLeft;
    border[0].y = y + g_playerTagOuterTop;
    border[1].x = x - g_playerTagOuterLeft;
    border[1].y = y + g_playerTagOuterBottom;
    border[2].x = x + g_playerTagOuterRight;
    border[2].y = y + g_playerTagOuterBottom;
    border[3].x = x + g_playerTagOuterRight;
    border[3].y = y + g_playerTagOuterTop;
    background[0].x = fill[0].x = x - g_playerTagHalfWidth;
    background[0].y = fill[0].y = y + g_playerTagHalfWidth;
    background[1].x = fill[1].x = x - g_playerTagHalfWidth;
    background[1].y = fill[1].y = y + g_playerTagInnerBottom;
    background[2].x = x + g_playerTagHalfWidth;
    background[2].y = fill[2].y = y + g_playerTagInnerBottom;
    background[3].x = x + g_playerTagHalfWidth;
    background[3].y = fill[3].y = y + g_playerTagHalfWidth;
    if (health > 100.0f)
        health = 100.0f;
    fill[3].x = fill[2].x = health * g_playerTagFillScale - g_playerTagHalfWidth + x;
    if (armour > g_objectScaleLowerBound)
    {
        for (int i = 0; i < 4; i++)
        {
            border[i].y += g_playerTagArmourOffset;
            background[i].y = fill[i].y + g_playerTagArmourOffset;
            fill[i].y += g_playerTagArmourOffset;
        }
    }
    device->SetFVF(0x44);
    device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, border, sizeof(PlayerTagVertex));
    device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, background, sizeof(PlayerTagVertex));
    device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, fill, sizeof(PlayerTagVertex));
    if (armour > g_objectScaleLowerBound)
    {
        fill[0].color = fill[1].color = fill[2].color = fill[3].color = 0xffc8c8c8;
        background[0].color = background[1].color = background[2].color = background[3].color = 0xff282828;
        for (int i = 0; i < 4; i++)
        {
            border[i].y -= g_playerTagArmourOffset;
            background[i].y -= g_playerTagArmourOffset;
            fill[i].y -= g_playerTagArmourOffset;
        }
        if (armour > 100.0f)
            armour = 100.0f;
        fill[3].x = fill[2].x = armour * g_playerTagFillScale - g_playerTagHalfWidth + x;
        device->SetFVF(0x44);
        device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, border, sizeof(PlayerTagVertex));
        device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, background, sizeof(PlayerTagVertex));
        device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, fill, sizeof(PlayerTagVertex));
    }
}
// 0x0006c7e0
extern "C" char asm_d_3b5afd21bc[];
#pragma comment(linker, "/alternatename:_asm_d_3b5afd21bc=__real@3d428f5c") // @0x1011c670
extern "C" char asm_d_6ff1aa6ee5[];
#pragma comment(linker, "/alternatename:_asm_d_6ff1aa6ee5=??_C@_01GFHCPBMG@C?$AA@") // @0x10118388
extern "C" char asm_d_79b3a3b581[];
#pragma comment(linker, "/alternatename:_asm_d_79b3a3b581=?g_deviceProjectionMatrix@@3U_D3DMATRIX@@A") // @0x1017ec40
extern "C" char asm_d_8287d65744[];
#pragma comment(linker, "/alternatename:_asm_d_8287d65744=__real@3e4ccccd") // @0x1011bcc8
extern "C" char asm_d_90e96a6137[];
#pragma comment(linker, "/alternatename:_asm_d_90e96a6137=__real@3f800000") // @0x10117b9c
extern "C" char asm_d_91f93b7fdc[];
#pragma comment(linker, "/alternatename:_asm_d_91f93b7fdc=?g_deviceFonts@@3PAVCFonts@@A") // @0x102aca2c
extern "C" char asm_d_b4c55ef9da[];
#pragma comment(linker, "/alternatename:_asm_d_b4c55ef9da=?g_rpcScrSetPlayerTeam@@3HB") // @0x10118370
extern "C" char asm_d_d903194c5c[];
#pragma comment(linker, "/alternatename:_asm_d_d903194c5c=?g_deviceDeathWindow@@3PAEA") // @0x102aca18
extern "C" char asm_d_da65924751[];
#pragma comment(linker, "/alternatename:_asm_d_da65924751=?g_deviceViewMatrix@@3U_D3DMATRIX@@A") // @0x1017ec00
extern "C" void asm_f_4f1cae8f85();
#pragma comment(linker, "/alternatename:_asm_f_4f1cae8f85=?CreateAuxiliaryFonts@CDeathWindow@@QAEXXZ")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_6e4068600f();
#pragma comment(linker, "/alternatename:_asm_f_6e4068600f=_D3DXVec3Project@24")
extern "C" void asm_f_d910c0c9be();
#pragma comment(linker, "/alternatename:_asm_f_d910c0c9be=?GetLittleTextScreenSize@CFonts@@QAE?AUFontSize@@PBDH@Z")
extern "C" void asm_f_e4c32947e1();
#pragma comment(linker, "/alternatename:_asm_f_e4c32947e1=?DrawLittleText@CFonts@@QAEXPAUID3DXSprite@@PBDUtagRECT@@HKH@Z")
__declspec(naked) void CPlayerTags::DrawLabel(const CVector* position, const char* text, DWORD color, float distance, BYTE drawStatus, int status)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x9c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xa0]
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0xac]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm fmul dword ptr [asm_d_3b5afd21bc]  ; d80d70c61110
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x04  ; mov edx, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; fadd dword ptr [esp + 0x30]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], edx
    __asm fadd dword ptr [asm_d_8287d65744]  ; d805c8bc1110
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x94]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3c  ; fstp dword ptr [esp + 0x3c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], ecx
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0xc0]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; lea eax, [esp + 0x54]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_da65924751  ; 6800ec1710
    __asm push offset asm_d_79b3a3b581  ; 6840ec1710
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xa0]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; lea edx, [esp + 0x40]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5c  ; lea eax, [esp + 0x5c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa4], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa0], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x9c], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x98], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x90], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x8c], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x88], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x84], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x7c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x78], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x74], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x70], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xa8], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x94], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x80], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x6c], 0x3f800000
    __asm call asm_f_6e4068600f
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; fld dword ptr [esp + 0x50]
    __asm fcomp dword ptr [asm_d_90e96a6137]  ; d81d9c7b1110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb3 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006cac6
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; fld dword ptr [esp + 0x48]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; fld dword ptr [esp + 0x4c]
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edi
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xb4]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x48  ; lea edx, [esp + 0x48]
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ebp
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], esi
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], eax
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm call asm_f_d910c0c9be
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov eax, dword ptr [esp + 0x40]
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xb8]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov edx, dword ptr [esp + 0x44]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; mov ecx, dword ptr [esp + 0x44]
    __asm _emit 0xd1 __asm _emit 0xf8  ; sar eax, 1
    __asm _emit 0x2b __asm _emit 0xf8  ; sub edi, eax
    __asm _emit 0x03 __asm _emit 0xf0  ; add esi, eax
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0xb8 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x11
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x3a  ; mov dword ptr [edx], edi
    __asm _emit 0x03 __asm _emit 0xe8  ; add ebp, eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xd0]
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x04  ; mov dword ptr [edx + 4], ebp
    __asm _emit 0x89 __asm _emit 0x72 __asm _emit 0x08  ; mov dword ptr [edx + 8], esi
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], ebx
    __asm _emit 0x8b __asm _emit 0x51 __asm _emit 0x08  ; mov edx, dword ptr [ecx + 8]
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_e4c32947e1
    __asm _emit 0x8a __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esp + 0xc0]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x0c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006cac6
    __asm mov ecx, dword ptr [asm_d_d903194c5c]  ; 8b0d18ca2a10
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xfc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006cac6
    __asm _emit 0x39 __asm _emit 0x99 __asm _emit 0x4b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ecx + 0x14b], ebx
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x1006c9dd
    __asm call asm_f_4f1cae8f85
    __asm mov ecx, dword ptr [asm_d_d903194c5c]  ; 8b0d18ca2a10
    __asm _emit 0x8b __asm _emit 0xb9 __asm _emit 0x4f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [ecx + 0x14f]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x8b __asm _emit 0xb1 __asm _emit 0x53 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [ecx + 0x153]
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xd5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006cac6
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xcd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006cac6
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; push 0x505
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm push offset asm_d_6ff1aa6ee5  ; 6888831110
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x38  ; call dword ptr [eax + 0x38]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0xd1 __asm _emit 0xf8  ; sar eax, 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x11  ; lea eax, [edx + eax + 0x11]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x02  ; add eax, 2
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0xd1 __asm _emit 0xf8  ; sar eax, 1
    __asm _emit 0xb9 __asm _emit 0xea __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov ecx, 0xffffffea
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0xc4]
    __asm _emit 0xbd __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 2
    __asm _emit 0x3b __asm _emit 0xc5  ; cmp eax, ebp
    __asm _emit 0x75 __asm _emit 0x4d  ; jne 0x1006cac6
    __asm _emit 0x8b __asm _emit 0x16  ; mov edx, dword ptr [esi]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff  ; push 0xff000000
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x105
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm push offset asm_d_6ff1aa6ee5  ; 6888831110
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x68 __asm _emit 0xe3 __asm _emit 0xe1 __asm _emit 0xe3 __asm _emit 0xff  ; push 0xffe3e1e3
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x105
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x2b __asm _emit 0xc5  ; sub eax, ebp
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x1c  ; mov ebp, dword ptr [esp + 0x1c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm push offset asm_d_b4c55ef9da  ; 6870831110
    __asm _emit 0x4d  ; dec ebp
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ebp
    __asm _emit 0x8b __asm _emit 0x0f  ; mov ecx, dword ptr [edi]
    __asm _emit 0x57  ; push edi
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x38  ; call dword ptr [ecx + 0x38]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x9c
    __asm _emit 0xc2 __asm _emit 0x18 __asm _emit 0x00  ; ret 0x18
}

// Legacy0.2x renderer retained in DL alongside the newer screen-space tags.
// 0x00140998
extern __declspec(align(4)) BYTE g_legacyPlayerTagStorage[448];
// 0x0011c6b4
extern __declspec(selectany) const float g_legacyPlayerTagInv256 = 0.00390625f;
// 0x0011c6b8
extern __declspec(selectany) const float g_legacyPlayerTagInv16 = 0.0625f;
// 0x0011c6bc
extern __declspec(selectany) const char g_legacyPlayerTagTextureName[] = "bland.png";
struct LegacyHealthBarVertex
{
    float x, y, z;
    DWORD color;
};
#define HealthBarBDRVertices ((LegacyHealthBarVertex*)(g_legacyPlayerTagStorage))
#define HealthBarBGVertices ((LegacyHealthBarVertex*)(g_legacyPlayerTagStorage + 64))
#define HealthBarVertices ((LegacyHealthBarVertex*)(g_legacyPlayerTagStorage + 128))
#define HealthBarVertices_s LegacyHealthBarVertex
// 0x0006d8b0
void CLegacyPlayerTags::NameTextVertex_s::Initialise(float fX, float fY, float fTu, float fTv)
{
    memcpy(&x, &fX, 4);
    memcpy(&y, &fY, 4);
    z = 0;
    memcpy(&tu, &fTu, 4);
    memcpy(&tv, &fTv, 4);
}
// 0x0006d8e0
CLegacyPlayerTags::CLegacyPlayerTags(IDirect3DDevice9* pDevice)
{
    m_pDevice = pDevice;
    m_pTexture = NULL;
    m_pVB = NULL;
    m_pOldStates = NULL;
    m_pNewStates = NULL;

    m_fCharWidth = 0.0f;
    m_fCharHeight = 0.0f;
    m_fScale = 0.0075f;
}

// 0x0006d910
CLegacyPlayerTags::~CLegacyPlayerTags()
{
    if (m_pTexture)
        m_pTexture->Release();
    if (m_pVB)
        m_pVB->Release();
    if (m_pOldStates)
        m_pOldStates->Release();
    if (m_pNewStates)
        m_pNewStates->Release();
}

// 0x0006df10
void CLegacyPlayerTags::Begin()
{
    if ((!m_pOldStates) || (!m_pNewStates))
    {
        RestoreDeviceObjects();
        if ((!m_pOldStates) || (!m_pNewStates))
            return;
    }
    m_pOldStates->Capture();
    m_pNewStates->Apply();
}

// 0x0006df50
void CLegacyPlayerTags::End()
{
    if (!m_pOldStates)
    {
        RestoreDeviceObjects();
        if (!m_pOldStates)
            return;
    }
    m_pOldStates->Apply();
}

// 0x0006df80
void CLegacyPlayerTags::Draw(D3DXMATRIX* pWorldTransform, char* pNameText, DWORD dwColor, float fHealth)
{
    if ((!m_pVB) || (!m_pTexture))
    {
        RestoreDeviceObjects();
        if ((!m_pVB) || (!m_pTexture))
            return;
    }

    // Set the world transform.
    m_pDevice->SetTransform(D3DTS_WORLD, pWorldTransform);

    // --- begin: NameTag drawing... ---
    m_pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pDevice->SetRenderState(D3DRS_TEXTUREFACTOR, dwColor);
    m_pDevice->SetStreamSource(0, m_pVB, 0, sizeof(NameTextVertex_s));
    m_pDevice->SetTexture(0, m_pTexture);
    m_pDevice->SetFVF((D3DFVF_XYZ | D3DFVF_TEX1));

    int len = (int)strlen(pNameText);
    if (len > 80)
        len = 80;

    NameTextVertex_s* vert_ptr = 0;
    m_pVB->Lock(0, 0, (void**)&vert_ptr, D3DLOCK_DISCARD);

    float fX = 0.0f;
    for (int i = 0; i < len; i++)
    {
        fX += (float)g_legacyPlayerTagStorage[192 + (int)(signed char)pNameText[i]] * m_fScale;
    }
    fX = -(fX / 2);

    for (int i = 0; i < len; i++)
    {
        InitQuad(pNameText[i], fX, 0.05f, vert_ptr);
        fX += (float)g_legacyPlayerTagStorage[192 + (int)(signed char)pNameText[i]] * m_fScale;
        vert_ptr += 6;
    }

    m_pVB->Unlock();

    m_pDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, len * 2);
    // --- end: NameTag drawing ---

    // --- begin: HealthBar drawing... ---
    m_pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    m_pDevice->SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);
    m_pDevice->SetTexture(0, NULL);
    m_pDevice->SetFVF((D3DFVF_XYZ | D3DFVF_DIFFUSE));

    if (fHealth > 100.0f)
        fHealth = 100.0f;
    if (fHealth < 0.0f)
        fHealth = 0.0f;

    HealthBarBGVertices[0].x = HealthBarBGVertices[1].x = (0.0058f * fHealth) - 0.29f;

    m_pDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, HealthBarBDRVertices, sizeof(HealthBarVertices_s));
    m_pDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, HealthBarBGVertices, sizeof(HealthBarVertices_s));
    m_pDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, HealthBarVertices, sizeof(HealthBarVertices_s));
    // --- end: HealthBar drawing ---
}

// 0x0006d950
__declspec(naked) void CLegacyPlayerTags::InitQuad(char c, float x, float y2, NameTextVertex_s* pVB)
{
    // clang-format off
    __asm {
        sub esp, 8
        movsx eax, byte ptr [esp + 0xc]
        movzx edx, byte ptr g_legacyPlayerTagStorage[eax + 192]
        mov dword ptr [esp + 0xc], edx
        mov edx, eax
        and edx, 0x8000000f
        fild dword ptr [esp + 0xc]
        push esi
        push edi
        fst dword ptr [esp + 0x14]
        fmul dword ptr [ecx + 0x1c]
        fadd dword ptr [esp + 0x18]
        fld dword ptr [ecx + 0x18]
        fmul dword ptr [ecx + 0x1c]
        fadd dword ptr [esp + 0x1c]
        jns quad_6d98d
        dec edx
        or edx, 0xfffffff0
        inc edx
    quad_6d98d:
        mov dword ptr [esp + 8], edx
        fild dword ptr [esp + 8]
        sub eax, edx
        mov edx, dword ptr [esp + 0x18]
        fmul g_legacyPlayerTagInv16
        fld dword ptr [esp + 0x14]
        mov dword ptr [esp + 0x14], eax
        fdiv dword ptr [ecx + 0x14]
        mov eax, dword ptr [esp + 0x20]
        mov ecx, dword ptr [esp + 0x1c]
        mov dword ptr [eax + 4], ecx
        xor ecx, ecx
        mov dword ptr [eax + 8], ecx
        mov esi, eax
        fmul g_legacyPlayerTagInv16
        fadd st(0),st(1)
        fstp dword ptr [esp + 8]
        fild dword ptr [esp + 0x14]
        fmul g_legacyPlayerTagInv256
        fst dword ptr [esp + 0x14]
        fadd g_legacyPlayerTagInv16
        fst dword ptr [esp + 0xc]
        fld dword ptr [esp + 0x18]
        fstp dword ptr [eax]
        fld st(1)
        fstp dword ptr [eax + 0xc]
        fstp dword ptr [eax + 0x10]
        mov dword ptr [eax + 0x14], edx
        mov edx, dword ptr [esp + 0x14]
        fld st(1)
        mov dword ptr [eax + 0x24], edx
        fstp dword ptr [eax + 0x18]
        mov edx, dword ptr [esp + 8]
        fstp dword ptr [eax + 0x20]
        mov dword ptr [eax + 0x1c], ecx
        mov dword ptr [eax + 0x34], edx
        fld st(1)
        mov edx, dword ptr [esp + 0x14]
        fstp dword ptr [eax + 0x28]
        mov dword ptr [eax + 0x38], edx
        mov dword ptr [eax + 0x30], ecx
        fstp dword ptr [eax + 0x2c]
        mov edi, dword ptr [esi]
        lea edx, [eax + 0x3c]
        mov dword ptr [edx], edi
        mov edi, dword ptr [esi + 4]
        mov dword ptr [edx + 4], edi
        mov edi, dword ptr [esi + 8]
        mov dword ptr [edx + 8], edi
        mov edi, dword ptr [esi + 0xc]
        mov esi, dword ptr [esi + 0x10]
        mov dword ptr [edx + 0xc], edi
        mov dword ptr [edx + 0x10], esi
        mov esi, dword ptr [eax + 0x28]
        lea edx, [eax + 0x50]
        mov dword ptr [edx], esi
        mov esi, dword ptr [eax + 0x2c]
        mov dword ptr [edx + 4], esi
        mov esi, dword ptr [eax + 0x30]
        mov dword ptr [edx + 8], esi
        mov esi, dword ptr [eax + 0x34]
        mov dword ptr [edx + 0xc], esi
        mov esi, dword ptr [eax + 0x38]
        mov dword ptr [edx + 0x10], esi
        fstp dword ptr [eax + 0x64]
        mov edx, dword ptr [esp + 0x1c]
        mov dword ptr [eax + 0x68], edx
        mov edx, dword ptr [esp + 0xc]
        mov dword ptr [eax + 0x6c], ecx
        mov ecx, dword ptr [esp + 8]
        pop edi
        mov dword ptr [eax + 0x70], ecx
        mov dword ptr [eax + 0x74], edx
        pop esi
        add esp, 8
        ret 0x10
    }
    // clang-format on
}

// 0x0006da80
void CLegacyPlayerTags::DeleteDeviceObjects()
{
    if (m_pVB)
    {
        m_pVB->Release();
        m_pVB = NULL;
    }

    if (m_pOldStates)
    {
        m_pOldStates->Release();
        m_pOldStates = NULL;
    }

    if (m_pNewStates)
    {
        m_pNewStates->Release();
        m_pNewStates = NULL;
    }
}

// 0x0006dad0
void CLegacyPlayerTags::RestoreDeviceObjects()
{
    if (!m_pTexture)
    {
        if (FAILED(D3DXCreateTextureFromFileExA(m_pDevice, g_legacyPlayerTagTextureName, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, D3DX_DEFAULT,
                                                D3DX_DEFAULT, 0, NULL, NULL, &m_pTexture)))
        {
            m_pTexture = NULL;
        }
        else
        {
            D3DSURFACE_DESC desc;
            m_pTexture->GetLevelDesc(0, &desc);
            m_fCharWidth = desc.Width / 16.0f;
            m_fCharHeight = desc.Height / 16.0f;
        }
    }

    if (!m_pVB)
    {
        if (FAILED(m_pDevice->CreateVertexBuffer(((80 * 6) + 1) * sizeof(NameTextVertex_s), D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, (D3DFVF_XYZ | D3DFVF_TEX1), D3DPOOL_DEFAULT,
                                                 &m_pVB, NULL)))
        {
            m_pVB = NULL;
        }
    }

    if (!m_pOldStates)
    {
        D3DXMATRIX matTemp;
        D3DXMatrixIdentity(&matTemp);

        m_pDevice->BeginStateBlock();
        m_pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
        m_pDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
        m_pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
        m_pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        m_pDevice->SetRenderState(D3DRS_CLIPPING, TRUE);
        m_pDevice->SetRenderState(D3DRS_VERTEXBLEND, FALSE);
        m_pDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        m_pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        m_pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        m_pDevice->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
        m_pDevice->SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        m_pDevice->SetTransform(D3DTS_WORLD, &matTemp);
        m_pDevice->SetStreamSource(0, NULL, 0, 0);
        m_pDevice->SetTexture(0, NULL);
        m_pDevice->SetFVF(0);
        m_pDevice->EndStateBlock(&m_pOldStates);
    }

    if (!m_pNewStates)
    {
        m_pDevice->BeginStateBlock();
        m_pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
        m_pDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
        m_pDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
        m_pDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        m_pDevice->SetRenderState(D3DRS_CLIPPING, TRUE);
        m_pDevice->SetRenderState(D3DRS_VERTEXBLEND, FALSE);
        m_pDevice->SetRenderState(D3DRS_CLIPPLANEENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE);
        m_pDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        m_pDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        m_pDevice->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        m_pDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        m_pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        m_pDevice->EndStateBlock(&m_pNewStates);
    }
}

#undef HealthBarBDRVertices
#undef HealthBarBGVertices
#undef HealthBarVertices
#undef HealthBarVertices_s
