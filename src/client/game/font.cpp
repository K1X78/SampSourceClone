#include "game/font.h"

// 0x0009fe40
void Font_PrintString(float x, float y, char* text)
{
    _asm push text
    _asm push y
    _asm push x
    _asm mov eax, 0x71a700
    _asm call eax
    _asm pop eax
    _asm pop eax
    _asm pop eax
}

// 0x0009fe60
__declspec(naked) void Font_SetColor(DWORD color)
{
    // clang-format off
    __asm mov eax,0x719430 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fe70
__declspec(naked) void Font_SetDropColor(DWORD color)
{
    // clang-format off
    __asm mov eax,0x719510 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fe80
__declspec(naked) void Font_SetOutline(int outline)
{
    // clang-format off
    __asm mov eax,0x719590 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fe90
__declspec(naked) void Font_Unk12(int value)
{
    // clang-format off
    __asm mov eax,0x719600 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fea0
__declspec(naked) void Font_SetScale(float x, float y)
{
    // clang-format off
    __asm mov eax,0x719380 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009feb0
__declspec(naked) void Font_SetJustify(int justify)
{
    // clang-format off
    __asm mov eax,0x719610 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fec0
__declspec(naked) void Font_SetFontStyle(int style)
{
    // clang-format off
    __asm mov eax,0x719490 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fed0
__declspec(naked) void Font_SetProportional(int proportional)
{
    // clang-format off
    __asm mov eax,0x7195b0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fee0
__declspec(naked) void Font_SetRightJustifyWrap(float wrap)
{
    // clang-format off
    __asm mov eax,0x7194f0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009fef0
__declspec(naked) void Font_UseBox(int use, int unknown)
{
    // clang-format off
    __asm mov eax,0x7195c0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009ff00
__declspec(naked) void Font_UseBoxColor(DWORD color)
{
    // clang-format off
    __asm mov eax,0x7195e0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009ff10
__declspec(naked) void Font_SetLineWidth(float width)
{
    // clang-format off
    __asm mov eax,0x7194d0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009ff20
__declspec(naked) void Font_SetLineHeight(float height)
{
    // clang-format off
    __asm mov eax,0x7194e0 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

// 0x0009ff30
__declspec(naked) void Font_SetShadow(int shadow)
{
    // clang-format off
    __asm mov eax,0x719570 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}

 // Native returns this GTA address without calling it.
// 0x0009ff40
DWORD Font_UnkConv(char* text, int a, int b, int c, int d, int e, int f, char* output)
{
    return 0x69de90;
}

// 0x0009ff50
__declspec(naked) void Font_UnkConv2(char* text){
    // clang-format off
    __asm mov eax,0x69e160 // GTA SA virtual address.
    __asm jmp eax
    // clang-format on
}
