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

// 0x0006c720
// Defined here, ahead of the name tag code that calls it, as the original does.
BOOL CDeathWindow::AreAuxiliaryFontsInitialized()
{
    return auxiliaryFontsInitialized;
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
void CPlayerTags::DrawLabel(const CVector* position, const char* text, DWORD color, float distance, BYTE drawStatus, int status)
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
    RECT rect = {(int)projected.x, (int)projected.y, (int)projected.x, (int)projected.y};
    RECT label = rect;
    FontSize size = g_deviceFonts->GetLittleTextScreenSize(text, 0);
    label.left -= size.cx / 2;
    label.right += size.cx / 2;
    label.top += 17 - size.cy;
    g_deviceFonts->DrawLittleText(sprite, text, label, 0x100, color, TRUE);
    if (!drawStatus)
        return;
    CDeathWindow* window = g_deviceDeathWindow;
    if (!window)
        return;
    if (!window->AreAuxiliaryFontsInitialized())
    {
        window->CreateAuxiliaryFonts();
        window = g_deviceDeathWindow;
    }
    ID3DXFont* front = window->auxiliaryFont;
    ID3DXFont* back = window->auxiliaryBackgroundFont;
    // The status icon is drawn only when both auxiliary fonts exist.
    if (front && back)
    {
        // Measure the status glyph, then place it left of the label.
        RECT bounds = {0, 0, 0, 0};
        back->DrawTextA(0, g_playerTagStatusBack, 1, &bounds, 0x505, 0);
        rect.top += (bounds.bottom - bounds.top) / 2 + 17;
        rect.bottom = rect.top + 2;
        rect.left += -22 - (bounds.right - bounds.left) / 2;
        rect.right = rect.left + 1;
        if (status == 2)
        {
            // Black outline, then the light glyph one pixel up and left.
            back->DrawTextA(0, g_playerTagStatusBack, 1, &rect, 0x105, 0xff000000);
            rect.top -= 2;
            rect.left -= 1;
            front->DrawTextA(0, g_playerTagStatusFront, 1, &rect, 0x105, 0xffe3e1e3);
        }
    }
}
