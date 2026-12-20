#include "game/textdraw.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/font.h"
#include "NetworkTypes.h"
#include "game/custommodels.h"
#include "game/game.h"
#include "game/model_preview.h"
#include "game/util.h"
#include "runutil.h"
DWORD GameTxdLoad(int index, const char* path);
int GameTxdAdd(const char* name);
// 0x002a9400
__declspec(selectany) void* g_textDrawTextures[200];
// 0x002a9720
__declspec(selectany) DWORD g_textDrawTextureUsed[200];
// 0x000b26d0
float CGame::GetHudVertScale()
{
    return *(const float*)0x859524;
}

// 0x000b26e0
float CGame::GetHudHorizScale()
{
    return *(const float*)0x859520;
}

// Native clears usage flags first, then texture words, without releasing them.
// 0x000b26f0
BOOL GameInitializeTextDrawTextures()
{
    memset(g_textDrawTextureUsed, 0, sizeof(g_textDrawTextureUsed));
    memset(g_textDrawTextures, 0, sizeof(g_textDrawTextures));
    return TRUE;
}

// 0x000b2720
int GameAllocateTextDrawTexture()
{
    for (int i = 0; i != 200; i++)
        if (!g_textDrawTextureUsed[i])
        {
            g_textDrawTextureUsed[i] = 1;
            return i;
        }
    return -1;
}

// 0x000b2750
void GameReleaseTextDrawTexture(int slot)
{
    if (slot >= 0 && slot < 200)
    {
        g_textDrawTextureUsed[slot] = 0;
        if (g_textDrawTextures[slot])
            GameDestroyTextDrawTexture(g_textDrawTextures[slot]);
        g_textDrawTextures[slot] = 0;
    }
}

// 0x000b2790
BOOL GameLoadTextureDictionary(const char* name, const char* filename, BYTE fromSamp)
{
    char directory[65], path[129];
    if (fromSamp)
        strcpy(directory, "SAMP\\");
    else
        strcpy(directory, "models\\txd");
    int index = GameTxdFind(name);
    if (index != -1)
        return TRUE;
    index = GameTxdAdd(name);
    sprintf(path, "%s\\%s.txd", directory, filename);
    if (GameFileExists(path))
    {
        GameTxdLoad(index, path);
        GameTxdAddRef(index);
        return TRUE;
    }
    return FALSE;
}

// 0x000b2860
void* GameLoadDictionaryTexture(const char* dictionary, const char* name)
{
    int index = GameTxdFind(dictionary);
    if (index == -1)
        return 0;
    GameTxdPush();
    GameTxdSetCurrent(index);
    void* texture = GameTxdReadTexture(name);
    GameTxdPop();
    return texture;
}

// 0x000b28a0
void GameDrawTextDrawTexture(void* texture, TextDrawRect* rect, DWORD* color)
{
    if (texture)
    {
        ClientSetRenderState(9, 2);
        // GTA SA virtual address; raw handle is the this argument.
        _asm push color
        _asm push rect
        _asm mov ecx, texture
        _asm mov edx, 0x728350
        _asm call edx
    }
}

extern "C"
{
    // MSVC CRT helper, supplied by the selected static runtime, not recovered here.
    // 0x000f9324
    __int64 __cdecl _ftol2();
}
// 0x00117884
extern __declspec(selectany) const float g_textDrawHalf = 0.5f;
// 0x0011f564
extern __declspec(selectany) const float g_textDrawVirtualWidth = 640.0f;
// 0x0011f568
extern __declspec(selectany) const float g_textDrawVirtualHeight = 448.0f;
// 0x0011f54c
extern __declspec(selectany) const char g_textDrawUnmatchedTilde[23] = "Error: unmatched tilde";
// 0x0011f524
extern __declspec(selectany) const char g_textDrawLongKeyString[40] = "Error: can't use k-codes in long string";

// 0x000b28d0
void CTextDraw::LoadTexture()
{
    char dictionary[65];
    char texture[65];
    char selected[65];
    memset(dictionary, 0, sizeof(dictionary));
    memset(texture, 0, sizeof(texture));
    memset(selected, 0, sizeof(selected));
    const char* text = data.text;
    const char* colon = strchr(text, ':');
    if (!colon || strlen(text) >= 64 || strchr(text, '\\') || strchr(text, '/'))
        return;
    strncpy(dictionary, text, colon - text);
    strcpy(texture, colon + 1);
    if (data.format.textureSlot == -1)
        return;
    if (!strcmp(dictionary, "hud"))
        strcpy(selected, "hud");
    else if (!strcmp(dictionary, "samaps"))
    {
        strcpy(selected, "samaps");
        if (!GameLoadTextureDictionary(selected, "samaps", 1))
            return;
    }
    else if (!strcmp(dictionary, "vehicleprev"))
    {
        strcpy(selected, "vehicleprev");
        if (!GameLoadTextureDictionary(selected, "vehicles128", 1))
            return;
    }
    else if (g_customModels && strlen(dictionary) < 10 && !strncmp(dictionary, "mdl", 3))
    {
        int model = atoi(dictionary + 3);
        if (!g_customModels->IsObjectEntry(model))
            return;
        if (!g_customModels->GetLoadedFlag(model) && !g_customModels->LoadObjectEntry(model))
            return;
        DWORD hash = g_customModels->GetObjectTextureHash(model);
        if (!hash)
            return;
        sprintf(selected, "%X", hash);
    }
    else
    {
        strncpy(selected, dictionary, 10);
        if (!GameLoadTextureDictionary(selected, dictionary, 0))
            return;
    }
    void* loaded = GameLoadDictionaryTexture(selected, texture);
    g_textDrawTextures[data.format.textureSlot] = loaded;
}

// 0x000b2b50
// 0x0001e290 scalar deleting destructor
CTextDraw::~CTextDraw()
{
    GameReleaseTextDrawTexture(data.format.textureSlot);
}

// 0x000b2b60
void CTextDraw::SetText(const char* text)
{
    BYTE* state = (BYTE*)this;
    // Clear precedes input length lookup, including aliased input.
    memset(state, 0, 800);
    if (strlen(text) >= 800)
        return;
    strncpy((char*)state, text, 800);
    state[800] = 0;
    data.hasKeyCodes = 0;
    bool inside = false;
    int length = 0;
    char* p = (char*)state;
    bool valid = true;
    for (; *p; ++p)
    {
        if (*p == '~')
        {
            if (!inside)
            {
                inside = true;
                if (p[1] == 'k' || p[1] == 'K')
                    data.hasKeyCodes = 1;
            }
            else
            {
                length = 0;
                inside = false;
                continue;
            }
        }
        if (inside && ++length > 24)
            valid = false;
    }
    if (!valid || inside)
    {
        memcpy(state, g_textDrawUnmatchedTilde, 23);
        data.hasKeyCodes = 0;
    }
    if (data.hasKeyCodes && strlen((char*)state) > 255)
    {
        memcpy(state, g_textDrawLongKeyString, 40);
        data.hasKeyCodes = 0;
    }
    if (data.format.style == 4 && data.format.textureSlot != -1)
    {
        GameReleaseTextDrawTexture(data.format.textureSlot);
        data.format.textureSlot = GameAllocateTextDrawTexture();
        LoadTexture();
    }
}

// 0x000b2c90
extern "C" char asm_d_762a848c3c[];
#pragma comment(linker, "/alternatename:_asm_d_762a848c3c=?g_textDrawTextures@@3PAPAXA") // @0x102a9400
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_b53e1daefb();
#pragma comment(linker, "/alternatename:_asm_f_b53e1daefb=?GameDrawTextDrawTexture@@YAXPAXPAUTextDrawRect@@PAK@Z")
__declspec(naked) void CTextDraw::Native0B2C90()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x1c  ; sub esp, 0x1c
    __asm _emit 0xdb __asm _emit 0x05 __asm _emit 0x44 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; fild dword ptr [0xc17044]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xd1 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x9d1]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0xd8 __asm _emit 0x0d __asm _emit 0x20 __asm _emit 0x95 __asm _emit 0x85 __asm _emit 0x00  ; fmul dword ptr [0x859520]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x04  ; fstp dword ptr [esp + 4]
    __asm _emit 0xdb __asm _emit 0x05 __asm _emit 0x48 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; fild dword ptr [0xc17048]
    __asm _emit 0xd8 __asm _emit 0x0d __asm _emit 0x24 __asm _emit 0x95 __asm _emit 0x85 __asm _emit 0x00  ; fmul dword ptr [0x859524]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp dword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x86 __asm _emit 0x8b __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esi + 0x98b]
    __asm _emit 0xd9 __asm _emit 0x86 __asm _emit 0x8f __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esi + 0x98f]
    __asm _emit 0xd9 __asm _emit 0xc1  ; fld st(1)
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; fmul dword ptr [esp + 4]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0xc9  ; fmul st(1)
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; fstp dword ptr [esp + 0x1c]
    __asm _emit 0xd9 __asm _emit 0xc9  ; fxch st(1)
    __asm _emit 0xd8 __asm _emit 0x86 __asm _emit 0x72 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fadd dword ptr [esi + 0x972]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; fmul dword ptr [esp + 4]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp dword ptr [esp + 0x18]
    __asm _emit 0xd8 __asm _emit 0x86 __asm _emit 0x76 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fadd dword ptr [esi + 0x976]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; fmul dword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x74 __asm _emit 0x1c  ; je 0x100b2d1a
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0xa3 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x9a3]
    __asm _emit 0x8d __asm _emit 0x86 __asm _emit 0xd2 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esi + 0x9d2]
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [edx*4 + asm_d_762a848c3c]  ; 8b049500942a10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xeb __asm _emit 0x1a  ; jmp 0x100b2d34
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xa3 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x9a3]
    __asm _emit 0x8d __asm _emit 0x8e __asm _emit 0x6b __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esi + 0x96b]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [eax*4 + asm_d_762a848c3c]  ; 8b0c8500942a10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_b53e1daefb
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; fld dword ptr [esp + 0x1c]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; fld dword ptr [esp + 4]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x72 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x972]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0xda __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fiadd dword ptr [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc1 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c1], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; fld dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc9 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c9], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x76 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x976]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0xda __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fiadd dword ptr [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc5 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c5], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xcd __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9cd], eax
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xbf __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0x9bf], 1
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x1c  ; add esp, 0x1c
    __asm _emit 0xc3  ; ret 
}

// 0x000b2da0
extern "C" char asm_d_0df051e952[];
#pragma comment(linker, "/alternatename:_asm_d_0df051e952=?g_textDrawVirtualWidth@@3MB") // @0x1011f564
extern "C" char asm_d_5e1798b102[];
#pragma comment(linker, "/alternatename:_asm_d_5e1798b102=__real@3f000000") // @0x10117884
extern "C" char asm_d_715abdbe25[];
#pragma comment(linker, "/alternatename:_asm_d_715abdbe25=?g_textDrawVirtualHeight@@3MB") // @0x1011f568
extern "C" void asm_f_025531f443();
#pragma comment(linker, "/alternatename:_asm_f_025531f443=?Font_UnkConv2@@YAXPAD@Z")
extern "C" void asm_f_1392232517();
#pragma comment(linker, "/alternatename:_asm_f_1392232517=?Font_SetProportional@@YAXH@Z")
extern "C" void asm_f_185d8bed73();
#pragma comment(linker, "/alternatename:_asm_f_185d8bed73=?Font_Unk12@@YAXH@Z")
extern "C" void asm_f_30c39576bf();
#pragma comment(linker, "/alternatename:_asm_f_30c39576bf=?Font_SetFontStyle@@YAXH@Z")
extern "C" void asm_f_3ec5371c36();
#pragma comment(linker, "/alternatename:_asm_f_3ec5371c36=?Font_SetLineHeight@@YAXM@Z")
extern "C" void asm_f_46062bd664();
#pragma comment(linker, "/alternatename:_asm_f_46062bd664=?Font_PrintString@@YAXMMPAD@Z")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_64e6783e7d();
#pragma comment(linker, "/alternatename:_asm_f_64e6783e7d=?Font_UseBoxColor@@YAXK@Z")
extern "C" void asm_f_6bb4bc9c91();
#pragma comment(linker, "/alternatename:_asm_f_6bb4bc9c91=?Font_SetJustify@@YAXH@Z")
extern "C" void asm_f_791c706bec();
#pragma comment(linker, "/alternatename:_asm_f_791c706bec=?Font_SetOutline@@YAXH@Z")
extern "C" void asm_f_7ff401eac0();
#pragma comment(linker, "/alternatename:_asm_f_7ff401eac0=?Font_UseBox@@YAXHH@Z")
extern "C" void asm_f_aaa9838005();
#pragma comment(linker, "/alternatename:_asm_f_aaa9838005=?Font_SetShadow@@YAXH@Z")
extern "C" void asm_f_b2b393baef();
#pragma comment(linker, "/alternatename:_asm_f_b2b393baef=?Font_SetLineWidth@@YAXM@Z")
extern "C" void asm_f_b671ceea3f();
#pragma comment(linker, "/alternatename:_asm_f_b671ceea3f=?Font_SetDropColor@@YAXK@Z")
extern "C" void asm_f_b9282b52ed();
#pragma comment(linker, "/alternatename:_asm_f_b9282b52ed=?Font_UnkConv@@YAKPADHHHHHH0@Z")
extern "C" void asm_f_d175147566();
#pragma comment(linker, "/alternatename:_asm_f_d175147566=?Font_SetColor@@YAXK@Z")
extern "C" void asm_f_dadae3e43c();
#pragma comment(linker, "/alternatename:_asm_f_dadae3e43c=?Font_SetScale@@YAXMM@Z")
__declspec(naked) void CTextDraw::Native0B2DA0()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x18  ; sub esp, 0x18
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xc4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b3072
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x100b2db3
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xac __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100b3072
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0x21 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esi + 0x321]
    __asm _emit 0x90  ; nop 
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x88 __asm _emit 0x88 __asm _emit 0x21 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [eax + 0x321], cl
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf3  ; jne 0x100b2dd0
    __asm _emit 0x8b __asm _emit 0x0d __asm _emit 0x48 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; mov ecx, dword ptr [0xc17048]
    __asm _emit 0xa1 __asm _emit 0x44 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; mov eax, dword ptr [0xc17044]
    __asm _emit 0x8b __asm _emit 0x15 __asm _emit 0x24 __asm _emit 0x95 __asm _emit 0x85 __asm _emit 0x00  ; mov edx, dword ptr [0x859524]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ecx
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fild dword ptr [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0xa1 __asm _emit 0x20 __asm _emit 0x95 __asm _emit 0x85 __asm _emit 0x00  ; mov eax, dword ptr [0x859520]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; fstp dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fild dword ptr [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; fld dword ptr [esp + 0x14]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x67 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x967]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; fmul dword ptr [esp + 0x24]
    __asm fmul dword ptr [asm_d_5e1798b102]  ; d80d84781110
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x04  ; fstp dword ptr [esp + 4]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x63 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x963]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; fmul dword ptr [esp + 0x1c]
    __asm _emit 0xd9 __asm _emit 0x1c __asm _emit 0x24  ; fstp dword ptr [esp]
    __asm call asm_f_dadae3e43c
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xd1 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x9d1]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100b2e5a
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xd2 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x9d2]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100b2e61
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x6b __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x96b]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_d175147566
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_185d8bed73
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x86 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x986]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x100b2e81
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0xeb __asm _emit 0x10  ; jmp 0x100b2e91
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x70 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x970]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x100b2e8f
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100b2e91
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_6bb4bc9c91
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x72 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x972]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; fmul dword ptr [esp + 0x14]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_b2b393baef
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x8e __asm _emit 0x76 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fmul dword ptr [esi + 0x976]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; fmul dword ptr [esp + 0x18]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_3ec5371c36
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x96 __asm _emit 0x71 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; movzx edx, byte ptr [esi + 0x971]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x52  ; push edx
    __asm call asm_f_7ff401eac0
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x7a __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x97a]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_64e6783e7d
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x8e __asm _emit 0x7e __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; movzx ecx, byte ptr [esi + 0x97e]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_1392232517
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x7f __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x97f]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_b671ceea3f
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x84 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x984]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x1c  ; add esp, 0x1c
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x100b2f1d
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc0  ; movzx eax, al
    __asm _emit 0x50  ; push eax
    __asm call asm_f_791c706bec
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x100b2f2a
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x8e __asm _emit 0x83 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; movzx ecx, byte ptr [esi + 0x983]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_aaa9838005
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x87 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x987]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x52  ; push edx
    __asm call asm_f_30c39576bf
    __asm _emit 0x57  ; push edi
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x57  ; push edi
    __asm call asm_f_b9282b52ed
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0xc0 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x9c0]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x24  ; add esp, 0x24
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100b2f62
    __asm _emit 0x57  ; push edi
    __asm call asm_f_025531f443
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm fld dword ptr [asm_d_715abdbe25]  ; d90568f51110
    __asm _emit 0x57  ; push edi
    __asm _emit 0xd8 __asm _emit 0xa6 __asm _emit 0x8f __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fsub dword ptr [esi + 0x98f]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; fmul dword ptr [esp + 0x20]
    __asm _emit 0xde __asm _emit 0xc9  ; fmulp st(1)
    __asm _emit 0xd8 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x10  ; fsubr dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm fld dword ptr [asm_d_0df051e952]  ; d90564f51110
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0xa6 __asm _emit 0x8b __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; fsub dword ptr [esi + 0x98b]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; fmul dword ptr [esp + 0x1c]
    __asm _emit 0xde __asm _emit 0xc9  ; fmulp st(1)
    __asm _emit 0xd8 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x10  ; fsubr dword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_46062bd664
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_791c706bec
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x86 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x986]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x17  ; je 0x100b2fd9
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fld dword ptr [esp + 0x18]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x08  ; fsub dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x08  ; fsubr dword ptr [esp + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm _emit 0xeb __asm _emit 0x5e  ; jmp 0x100b3037
    __asm _emit 0x8a __asm _emit 0x86 __asm _emit 0x70 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esi + 0x970]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x100b3022
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm fmul dword ptr [asm_d_5e1798b102]  ; d80d84781110
    __asm _emit 0xd8 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x08  ; fsubr dword ptr [esp + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x89 __asm _emit 0xbe __asm _emit 0xc1 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c1], edi
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0x03 __asm _emit 0xc7  ; add eax, edi
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc9 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c9], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fadd dword ptr [esp + 0x18]
    __asm _emit 0xeb __asm _emit 0x37  ; jmp 0x100b3059
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fld dword ptr [esp + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fld dword ptr [esp + 0x18]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x08  ; fsub dword ptr [esp + 8]
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; fadd dword ptr [esp + 8]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc1 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c1], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc9 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c9], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fadd dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xc5 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9c5], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0xcd __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x9cd], eax
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0xbf __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esi + 0x9bf], 1
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x18  ; add esp, 0x18
    __asm _emit 0xc3  ; ret 
}

// 0x000b3080
void CTextDraw::Draw()
{
    if (data.format.textureSlot != -1)
        Native0B2C90();
    else
        Native0B2DA0();
}

// 0x000b30a0
void CTextDraw::Native0B30A0()
{
    if (data.format.style != 5 || data.format.textureSlot != -1)
        return;
    short* model = &data.format.model;
    if (g_customModels)
    {
        if (g_customModels->IsPedEntry(*model))
        {
            if (!GameIsPedModel(*model) && !g_customModels->DoesExist(*model))
                *model = 0;
        }
        else if (g_customModels->IsObjectEntry(*model) && !g_customModels->GetLoadedFlag(*model) && !g_customModels->LoadObjectEntry(*model))
        {
            *model = 0x48c7;
        }
    }
    void* created;
    if (GameIsPedModel(*model))
    {
        if (!GameHasModelInfo(*model))
            *model = 0;
        created = g_modelPreview->RenderPed(*model, data.format.backgroundColor, (CVector*)data.format.rotation, data.format.zoom);
    }
    else if (*model >= 400 && *model <= 611)
    {
        created = g_modelPreview->RenderVehicle(*model, data.format.backgroundColor, (CVector*)data.format.rotation, data.format.zoom, data.format.vehicleColor1,
                                                data.format.vehicleColor2);
    }
    else if ((*model > 320 && *model <= 373) || *model >= 615)
    {
        if (!GameHasModelInfo(*model))
            *model = 0x48c7;
        created = g_modelPreview->RenderObject(*model, data.format.backgroundColor, (CVector*)data.format.rotation, data.format.zoom);
    }
    else
    {
        if (*model >= 0)
            return;
        if (!GameModelQueryB4170(*model))
            *model = 0x48c7;
        created = g_modelPreview->RenderObject(*model, data.format.backgroundColor, (CVector*)data.format.rotation, data.format.zoom);
    }
    if (created)
    {
        int slot = GameAllocateTextDrawTexture();
        data.format.textureSlot = slot;
        // Native publishes even slot=-1, into the padding before the bank.
        g_textDrawTextures[slot] = created;
    }
}

// 0x000b32b0
void CTextDraw::OnLostDevice()
{
    if (data.format.style == 5 && data.format.textureSlot != -1)
    {
        GameReleaseTextDrawTexture(data.format.textureSlot);
        data.format.textureSlot = -1;
    }
}

// 0x000b32e0
CTextDraw::CTextDraw(const TextDrawTransmit* info, const char* text)
{
    memset(&data.format, 0, sizeof(data.format));
    *(DWORD*)&data.format.letterWidth = *(const DWORD*)&info->letterWidth;
    *(DWORD*)&data.format.letterHeight = *(const DWORD*)&info->letterHeight;
    data.format.letterColor = info->letterColor;
    data.format.unknown0c = 0;
    data.format.centered = (info->flags >> 3) & 1;
    data.format.box = info->flags & 1;
    *(DWORD*)&data.format.lineWidth = *(const DWORD*)&info->lineWidth;
    *(DWORD*)&data.format.lineHeight = *(const DWORD*)&info->lineHeight;
    data.format.boxColor = info->boxColor;
    data.format.proportional = (info->flags >> 4) & 1;
    data.format.backgroundColor = info->backgroundColor;
    data.format.shadow = info->shadow;
    data.format.outline = info->outline;
    data.format.alignLeft = (info->flags >> 1) & 1;
    data.format.alignRight = (info->flags >> 2) & 1;
    data.format.style = info->style;
    *(DWORD*)&data.format.x = *(const DWORD*)&info->x;
    *(DWORD*)&data.format.y = *(const DWORD*)&info->y;
    data.format.parameter1 = 0xffffffff;
    data.format.parameter2 = 0xffffffff;
    data.format.selectable = info->selectable;
    data.format.model = info->model;
    *(DWORD*)&data.format.rotation[0] = *(const DWORD*)&info->rotation[0];
    *(DWORD*)&data.format.rotation[1] = *(const DWORD*)&info->rotation[1];
    *(DWORD*)&data.format.rotation[2] = *(const DWORD*)&info->rotation[2];
    *(DWORD*)&data.format.zoom = *(const DWORD*)&info->zoom;
    data.format.vehicleColor1 = info->vehicleColor1;
    data.format.vehicleColor2 = info->vehicleColor2;
    data.hasKeyCodes = 0;
    data.format.textureSlot = -1;
    SetText(text);
    if (data.format.style == 4)
    {
        data.format.textureSlot = GameAllocateTextDrawTexture();
        LoadTexture();
    }
    data.hasSelectableRect = 0;
    data.selectableRect.left = 0;
    data.selectableRect.right = 0;
    data.selectableRect.top = 0;
    data.selectableRect.bottom = 0;
    data.hovered = 0;
    data.hoverColor = 0;
}
