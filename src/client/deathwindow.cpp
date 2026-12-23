#include "deathwindow.h"

#include "fontrender.h"
#include "playertags.h"
#include <string.h>
#include "NetworkTypes.h"
#include "objectedit.h"
extern "C" __int64 __cdecl _ftol2();
// 0x000ea308
extern __declspec(selectany) const char g_deathAuxFontFace[9] = "SAMPAUX3";
// 0x000ea324
extern __declspec(selectany) const char g_deathWeaponFontFace[11] = "GTAWEAPON3";
// 0x000ea330
extern __declspec(selectany) const char g_deathLongestNick[25] = "LONGESTNICKNICK_NICKNICK";
// 0x000e62d0
extern __declspec(selectany) const char g_deathWeaponBackgroundGlyph[2] = "G";
// 0x000ea34c
extern __declspec(selectany) const float g_deathWindowHorizontalFactor = 0.75f;
// 0x000ea350
extern __declspec(selectany) const float g_deathWindowVerticalFactor = 0.3f;

// 0x00069b40
CDeathWindow::~CDeathWindow()
{
    if (font)
    {
        font->Release();
        font = 0;
    }
    if (weaponFont)
    {
        weaponFont->Release();
        weaponFont = 0;
    }
    if (weaponBackgroundFont)
    {
        weaponBackgroundFont->Release();
        weaponBackgroundFont = 0;
    }
    if (sprite)
    {
        sprite->Release();
        sprite = 0;
    }
    // Auxiliary fonts are deliberately untouched by the native destructor.
}

// 0x00069bb0
void CDeathWindow::CreateAuxiliaryFonts()
{
    D3DXCreateFontA(device, 20, 0, 400, 1, FALSE, 2, 0, 0, 0, g_deathAuxFontFace, &auxiliaryFont);
    D3DXCreateFontA(device, 22, 0, 400, 1, FALSE, 2, 0, 0, 0, g_deathAuxFontFace, &auxiliaryBackgroundFont);
    auxiliaryFontsInitialized = TRUE;
}

// 0x00069c20
void CDeathWindow::PushBack()
{
    for (int i = 0; i < 236; i++)
        ((char*)entries)[i] = ((char*)(entries + 1))[i];
}

// 0x00069c40
void CDeathWindow::DrawText(const char* text, RECT rect, DWORD color, int format)
{
    rect.top--;
    font->DrawTextA(sprite, text, -1, &rect, format | 0x100, 0xff000000);
    rect.top += 2;
    font->DrawTextA(sprite, text, -1, &rect, format | 0x100, 0xff000000);
    rect.top--;
    rect.left--;
    font->DrawTextA(sprite, text, -1, &rect, format | 0x100, 0xff000000);
    rect.left += 2;
    font->DrawTextA(sprite, text, -1, &rect, format | 0x100, 0xff000000);
    rect.left--;
    font->DrawTextA(sprite, text, -1, &rect, format | 0x100, color);
}

// 0x00069d40
void CDeathWindow::DrawWeaponSprite(const char* glyph, RECT rect, DWORD color)
{
    rect.top -= 5;
    weaponBackgroundFont->DrawTextA(sprite, g_deathWeaponBackgroundGlyph, -1, &rect, 0x100, 0xff000000);
    weaponBackgroundFont->DrawTextA(sprite, g_deathWeaponBackgroundGlyph, -1, &rect, 0x500, 0xff000000);
    weaponFont->DrawTextA(sprite, glyph, -1, &rect, 0x105, color);
}

// 0x00069dd0
SIZE* CDeathWindow::GetWeaponSpriteRectSize(SIZE* size)
{
    RECT rect;
    rect.top = 0;
    rect.bottom = 100;
    rect.left = 0;
    rect.right = 100;
    if (weaponBackgroundFont)
        weaponBackgroundFont->DrawTextA(0, g_deathWeaponBackgroundGlyph, -1, &rect, 0x504, 0xff000000);
    SIZE result;
    result.cx = rect.right - rect.left;
    result.cy = rect.bottom - rect.top;
    *size = result;
    return size;
}

// 0x00069e50
const char* CDeathWindow::GetWeaponSpriteId(BYTE weapon)
{
    switch (weapon)
    {
        case 0:
            // Native glyph literal RVA: 0x000e5edc
            return "%";
        case 1:
            // Native glyph literal RVA: 0x000e6430
            return "B";
        case 2:
            // Native glyph literal RVA: 0x000ea320
            return ">";
        case 3:
            // Native glyph literal RVA: 0x000e5ecc
            return "(";
        case 4:
            // Native glyph literal RVA: 0x000e6304
            return g_playerTagStatusBack;
        case 5:
            // Native glyph literal RVA: 0x000e5eb8
            return "?";
        case 6:
            // Native glyph literal RVA: 0x000e5ed8
            return "&";
        case 7:
            // Native glyph literal RVA: 0x000e5f00
            return "\"";
        case 8:
            // Native glyph literal RVA: 0x000e630c
            return "!";
        case 9:
            // Native glyph literal RVA: 0x000ea31c
            return "1";
        case 10:
        case 11:
        case 12:
        case 13:
            // Native glyph literal RVA: 0x000e62ec
            return g_playerTagStatusFront;
        case 14:
            // Native glyph literal RVA: 0x000e5efc
            return "$";
        case 15:
            // Native glyph literal RVA: 0x000e6308
            return "#";
        case 16:
            // Native glyph literal RVA: 0x000e6288
            return "@";
        case 17:
            // Native glyph literal RVA: 0x000e62f0
            return "D";
        case 22:
            // Native glyph literal RVA: 0x000ea318
            return "6";
        case 23:
            // Native glyph literal RVA: 0x000ea2e8
            return "2";
        case 24:
            // Native glyph literal RVA: 0x000ea314, pooled with the object edit glyph.
            return g_objectEditGlyphXRotation;
        case 25:
            // Native glyph literal RVA: 0x000e5ef0
            return "=";
        case 26:
            // Native glyph literal RVA: 0x000e6254
            return "0";
        case 27:
            // Native glyph literal RVA: 0x000e62f4
            return "+";
        case 28:
            // Native glyph literal RVA: 0x000e62c8
            return "I";
        case 29:
            // Native glyph literal RVA: 0x000e635c
            return "8";
        case 30:
            // Native glyph literal RVA: 0x000e62cc
            return "H";
        case 31:
            // Native glyph literal RVA: 0x000e58e0
            return "5";
        case 32:
            // Native glyph literal RVA: 0x000e6280
            return "7";
        case 33:
            // Native glyph literal RVA: 0x000e6338
            return ".";
        case 34:
            // Native glyph literal RVA: 0x000e6284
            return "A";
        case 35:
            // Native glyph literal RVA: 0x000e5810
            return "4";
        case 36:
            // Native glyph literal RVA: 0x000e62fc
            return ")";
        case 37:
            // Native glyph literal RVA: 0x000e6330
            return "P";
        case 38:
            // Native glyph literal RVA: 0x000e62d4
            return "F";
        case 39:
            // Native glyph literal RVA: 0x000e5f1c
            return "<";
        case 40:
            // Native glyph literal RVA: 0x000e5ef4
            return ";";
        case 41:
            // Native glyph literal RVA: 0x000e5624
            return "/";
        case 42:
            // Native glyph literal RVA: 0x000e6340
            return ",";
        case 46:
            // Native glyph literal RVA: 0x000e5ef8
            return ":";
        case 49:
            // Native glyph literal RVA: 0x000e6250
            return "L";
        case 50:
            // Native glyph literal RVA: 0x000e6278
            return "R";
        case 51:
            // Native glyph literal RVA: 0x000e627c
            return "Q";
        case 53:
            return "J";
        case 54:
            // Native glyph literal RVA: 0x000e63b0
            return "K";
        case 200:
        case 201:
            // Native glyph literal RVA: 0x000e6248
            return "N";
        // Native default glyph literal RVA: 0x000e63b4
        default:
            return "J";
    }
}

// 0x0006a150
void CDeathWindow::ResetFonts()
{
    if (!device)
        return;
    RECT longest = {0, 0, 0, 0};
    if (font)
    {
        font->Release();
        font = 0;
    }
    if (weaponFont)
    {
        weaponFont->Release();
        weaponFont = 0;
    }
    if (weaponBackgroundFont)
    {
        weaponBackgroundFont->Release();
        weaponBackgroundFont = 0;
    }
    if (sprite)
    {
        sprite->Release();
        sprite = 0;
    }
    int height = FontGetDeathWindowHeight();
    D3DXCreateSprite(device, &sprite);
    D3DXCreateFontA(device, height, 0, FontGetWeight(), 1, FALSE, 1, 0, 0, 0, FontGetFace(), &font);
    if (font)
        font->DrawTextA(0, g_deathLongestNick, -1, &longest, 0x400, 0xff000000);
    longestNickWidth = longest.right - longest.left;
    D3DXCreateFontA(device, height + 8, 0, 400, 1, FALSE, 2, 0, 0, 0, g_deathWeaponFontFace, &weaponFont);
    D3DXCreateFontA(device, height + 12, 0, 400, 1, FALSE, 2, 0, 0, 0, g_deathWeaponFontFace, &weaponBackgroundFont);
    SIZE first, second;
    weaponWidth = GetWeaponSpriteRectSize(&first)->cx;
    weaponHeight = GetWeaponSpriteRectSize(&second)->cy;
}

// 0x0006a2e0
void CDeathWindow::Draw()
{
    RECT rect;
    // GTA SA virtual addresses: screen height 0x00c17048, width 0x00c17044.
    rect.top = (int)(*(int*)0xc17048 * g_deathWindowVerticalFactor);
    int base = (int)(*(int*)0xc17044 * g_deathWindowHorizontalFactor);
    int totalWidth = weaponWidth + longestNickWidth * 2;
    if (base + totalWidth > *(int*)0xc17044)
        base = *(int*)0xc17044 - totalWidth;
    rect.left = base;
    rect.bottom = rect.top + 30;
    rect.right = rect.left + 60;
    if (!font || !weaponFont || !enabled)
        return;
    sprite->Begin(0x10);
    RECT measured; // Native leaves this metric scratch untouched before DrawTextA.
    for (int i = 0; i < 5; i++)
    {
        if (strlen(entries[i].killer) && strlen(entries[i].victim))
        {
            font->DrawTextA(0, entries[i].killer, -1, &measured, 0x400, 0xffffffff);
            RECT killer = {rect.left + longestNickWidth - (measured.right - measured.left), rect.top, rect.right, rect.bottom};
            DrawText(entries[i].killer, killer, entries[i].killerColor, 0);
            rect.left += longestNickWidth + 3;
            rect.right = rect.left + 35;
            DrawWeaponSprite(GetWeaponSpriteId(entries[i].weapon), rect, 0xffffffff);
            rect.right += weaponWidth;
            rect.left += weaponWidth;
            DrawText(entries[i].victim, rect, entries[i].victimColor, 0);
            rect.left = base;
        }
        else if (!strlen(entries[i].killer) && strlen(entries[i].victim))
        {
            DWORD color = 0xffffffff;
            font->DrawTextA(0, entries[i].victim, -1, &measured, 0x400, 0xff000000);
            RECT victim = {rect.left + longestNickWidth - (measured.right - measured.left), rect.top, rect.right, rect.bottom};
            DrawText(entries[i].victim, victim, entries[i].victimColor, 0);
            int left = rect.left + longestNickWidth + 3;
            rect.right = left + 35;
            if (entries[i].weapon == 200)
                color = 0xff1111aa;
            else if (entries[i].weapon == 201)
                color = 0xffaa1111;
            RECT icon = {left, rect.top, rect.right, rect.bottom};
            DrawWeaponSprite(GetWeaponSpriteId(entries[i].weapon), icon, color);
        }
        rect.top += weaponHeight + 5;
        rect.bottom += weaponHeight + 5;
        rect.left = base;
        rect.right = rect.left + 60;
    }
    sprite->End();
}

// 0x0006a5d0
void CDeathWindow::AddEntry(const char* killer, const char* victim, DWORD killerColor, DWORD victimColor, BYTE weapon)
{
    PushBack();
    entries[4].weapon = weapon;
    entries[4].victimColor = victimColor;
    entries[4].killerColor = killerColor;
    if (killer)
        strcpy(entries[4].killer, killer);
    else
        entries[4].killer[0] = 0;
    if (victim)
        strcpy(entries[4].victim, victim);
    else
        entries[4].victim[0] = 0;
}

// 0x0006a650
CDeathWindow::CDeathWindow(IDirect3DDevice9* device)
{
    font = 0;
    weaponFont = 0;
    weaponBackgroundFont = 0;
    sprite = 0;
    auxiliaryFontsInitialized = 0;
    auxiliaryFont = 0;
    auxiliaryBackgroundFont = 0;
    enabled = TRUE;
    this->device = device;
    ResetFonts();
    memset(entries, 0, sizeof(entries));
}

// 0x0006a6b0
void CDeathWindow::AddMessage(const char* killer, const char* victim, DWORD killerColor, DWORD victimColor, BYTE weapon)
{
    AddEntry(killer, victim, killerColor, victimColor, weapon);
}
