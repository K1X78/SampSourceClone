#include "spawnscreen.h"
#include "ArchiveFS.h"
#include "chatwindow.h"
#include "d3dhook/ID3DXFontHook.h"
#include "game/entity.h"
#include "game/textdraw.h"
#include "gui.h"
#include "main.h"
#include <new>
#include <string.h>
#include "NetworkTypes.h"
// 0x0011c74c
extern __declspec(selectany) const char g_spawnVersionText[] = "SA-MP 0.3.DL-R1";

// 0x000705c0
SpawnScreenVertex::SpawnScreenVertex() {}

// 0x000705d0
SpawnScreenVertex::SpawnScreenVertex(const D3DXVECTOR3& position, float w, DWORD color, float tu, float tv)
{
    x = position.x;
    y = position.y;
    z = position.z;
    rhw = w;
    this->color = color;
    u = tu;
    v = tv;
}

// 0x00070630
void CSpawnScreen::SetText(const char* value)
{
    char*& text = *(char**)(unknown00 + 4);
    if (text)
        ::operator delete(text);
    text = 0;
    if (value)
    {
        text = new char[strlen(value) + 1];
        strcpy(text, value);
    }
}

// 0x00070690
void CSpawnScreen::OnResetDevice()
{
    if (device)
    {
        if (texture)
            texture->Release();
        DWORD index = g_pArchive->GetFileIndex(0xbaddea6b);
        if (index != 0xffffffff)
        {
            BYTE* data = g_pArchive->GetFileData(index);
            DWORD size = g_pArchive->GetFileSize(index);
            D3DXCreateTextureFromFileInMemory(device, data, size, &texture);
        }
        for (int i = 0; i < 2; i++)
        {
            device->BeginStateBlock();
            device->SetTexture(0, texture);
            device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
            device->SetRenderState(D3DRS_ALPHAREF, 8);
            device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
            device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
            device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
            device->SetRenderState(D3DRS_STENCILENABLE, FALSE);
            device->SetRenderState(D3DRS_CLIPPING, TRUE);
            device->SetRenderState(D3DRS_CLIPPLANEENABLE, FALSE);
            device->SetRenderState(D3DRS_VERTEXBLEND, D3DVBF_DISABLE);
            device->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE);
            device->SetRenderState(D3DRS_FOGENABLE, FALSE);
            device->SetRenderState(D3DRS_COLORWRITEENABLE, 0xf);
            device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
            device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
            device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
            device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
            device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
            device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
            device->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0);
            device->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
            device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
            device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
            device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
            device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
            if (i == 0)
                device->EndStateBlock(&states[0]);
            else
                device->EndStateBlock(&states[1]);
        }
    }
    if (fonts && fonts != g_deviceFonts)
        fonts->OnResetDevice();
}

// 0x00070940
void CSpawnScreen::OnLostDevice()
{
    if (texture)
        texture->Release();
    if (states[0])
        states[0]->Release();
    if (states[1])
        states[1]->Release();
    texture = 0;
    states[0] = 0;
    states[1] = 0;
    if (fonts && fonts != g_deviceFonts)
    {
        fonts->OnLostDevice();
        fonts = 0;
    }
}

// 0x00070990
CSpawnScreen::CSpawnScreen(IDirect3DDevice9* value)
{
    device = value;
    *(DWORD*)(unknown00 + 4) = 0;
    texture = 0;
    states[1] = 0;
    states[0] = 0;
    if (device)
        fonts = g_deviceFonts;
    OnResetDevice();
}

// 0x000709d0
CSpawnScreen::~CSpawnScreen()
{
    char* text = *(char**)(unknown00 + 4);
    if (text)
        ::operator delete(text);
    if (texture || states[1] || states[0])
        OnLostDevice();
    CFonts* ownedFonts = fonts;
    if (ownedFonts != g_deviceFonts && ownedFonts)
    {
        delete ownedFonts;
        fonts = 0;
    }
}

// 0x00070a30
extern "C" char asm_d_29957034ee[];
#pragma comment(linker, "/alternatename:_asm_d_29957034ee=?g_spawnVersionText@@3QBDB") // @0x1011c74c
extern "C" char asm_d_5e1798b102[];
#pragma comment(linker, "/alternatename:_asm_d_5e1798b102=__real@3f000000") // @0x10117884
extern "C" char asm_d_bbc110c8e8[];
#pragma comment(linker, "/alternatename:_asm_d_bbc110c8e8=??0SpawnScreenVertex@@QAE@XZ") // @0x100705c0
extern "C" void asm_f_2161db0a21();
#pragma comment(linker, "/alternatename:_asm_f_2161db0a21=?DrawTextA@CFonts@@QAEXPAUID3DXSprite@@PBDUtagRECT@@KH@Z")
extern "C" void asm_f_354e5c9515();
#pragma comment(linker, "/alternatename:_asm_f_354e5c9515=?GetTextScreenSize@CFonts@@QAE?AUFontSize@@PBDH@Z")
extern "C" void asm_f_da8472d3db();
#pragma comment(linker, "/alternatename:_asm_f_da8472d3db=??_H@YGXPAXIHP6EPAX0@Z@Z")
__declspec(naked) void CSpawnScreen::Draw()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x94
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xd9  ; mov ebx, ecx
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x08  ; mov ecx, dword ptr [ebx + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x6e __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10070cb5
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x04  ; mov eax, dword ptr [ebx + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x63 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10070cb5
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_354e5c9515
    __asm _emit 0xa1 __asm _emit 0x48 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; mov eax, dword ptr [0xc17048]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov ecx, dword ptr [esp + 0x30]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov edx, dword ptr [esp + 0x2c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x1e  ; sub eax, 0x1e
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x2b __asm _emit 0xf1  ; sub esi, ecx
    __asm _emit 0x8b __asm _emit 0xfc  ; mov edi, esp
    __asm _emit 0xb9 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x14
    __asm _emit 0x89 __asm _emit 0x0f  ; mov dword ptr [edi], ecx
    __asm _emit 0x03 __asm _emit 0xd1  ; add edx, ecx
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x04  ; mov ecx, dword ptr [ebx + 4]
    __asm _emit 0x89 __asm _emit 0x77 __asm _emit 0x04  ; mov dword ptr [edi + 4], esi
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x08  ; mov ecx, dword ptr [ebx + 8]
    __asm _emit 0x89 __asm _emit 0x57 __asm _emit 0x08  ; mov dword ptr [edi + 8], edx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x0c  ; mov dword ptr [edi + 0xc], eax
    __asm call asm_f_2161db0a21
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x10  ; mov eax, dword ptr [ebx + 0x10]
    __asm _emit 0x83 __asm _emit 0xee __asm _emit 0x67  ; sub esi, 0x67
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x8d __asm _emit 0x6e __asm _emit 0x49  ; lea ebp, [esi + 0x49]
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], esi
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ebp
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10070c59
    __asm push offset asm_d_bbc110c8e8  ; 68c0050710
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x6a __asm _emit 0x1c  ; push 0x1c
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; lea edx, [esp + 0x40]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_da8472d3db
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; fild dword ptr [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x9c __asm _emit 0x41  ; mov dword ptr [esp + 0x10], 0x419c0000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0xcd __asm _emit 0xcc __asm _emit 0xcc __asm _emit 0x3d  ; mov dword ptr [esp + 0x18], 0x3dcccccd
    __asm fsub dword ptr [asm_d_5e1798b102]  ; d82584781110
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x20], 0xffffffff
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; fild dword ptr [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x1c], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x28], 0x3f800000
    __asm fadd dword ptr [asm_d_5e1798b102]  ; d80584781110
    __asm _emit 0x83 __asm _emit 0xc8 __asm _emit 0xff  ; or eax, 0xffffffff
    __asm _emit 0xb9 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 7
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; lea esi, [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; fst dword ptr [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x34  ; lea edi, [esp + 0x34]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0xd9 __asm _emit 0xc1  ; fld st(1)
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x9c __asm _emit 0x41  ; mov dword ptr [esp + 0x10], 0x419c0000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0xcd __asm _emit 0xcc __asm _emit 0xcc __asm _emit 0x3d  ; mov dword ptr [esp + 0x18], 0x3dcccccd
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x1c], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x28], 0
    __asm _emit 0xb9 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 7
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; lea esi, [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x50  ; lea edi, [esp + 0x50]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x4d __asm _emit 0x43  ; mov dword ptr [esp + 0x10], 0x434d8000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0xcd __asm _emit 0xcc __asm _emit 0xcc __asm _emit 0x3d  ; mov dword ptr [esp + 0x18], 0x3dcccccd
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x1c], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x24], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x28], 0x3f800000
    __asm _emit 0xb9 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 7
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; lea esi, [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x6c  ; lea edi, [esp + 0x6c]
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x14  ; mov eax, dword ptr [ebx + 0x14]
    __asm _emit 0xb9 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 7
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; lea esi, [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x88]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x4d __asm _emit 0x43  ; mov dword ptr [esp + 0x10], 0x434d8000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0xcd __asm _emit 0xcc __asm _emit 0xcc __asm _emit 0x3d  ; mov dword ptr [esp + 0x18], 0x3dcccccd
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x1c], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x24], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x28], 0
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x10  ; call dword ptr [ecx + 0x10]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x18  ; mov eax, dword ptr [ebx + 0x18]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x14  ; call dword ptr [edx + 0x14]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x0c  ; mov eax, dword ptr [ebx + 0xc]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x6a __asm _emit 0x06  ; push 6
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0x114]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x0c  ; mov eax, dword ptr [ebx + 0xc]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x6a __asm _emit 0x05  ; push 5
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x92 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [edx + 0x114]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x0c  ; mov eax, dword ptr [ebx + 0xc]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x68 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x144
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0x164]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x0c  ; mov eax, dword ptr [ebx + 0xc]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x92 __asm _emit 0xac __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [edx + 0x1ac]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x0c  ; mov eax, dword ptr [ebx + 0xc]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x6a __asm _emit 0x1c  ; push 0x1c
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; lea edx, [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x6a __asm _emit 0x05  ; push 5
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0x14c]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x14  ; mov eax, dword ptr [ebx + 0x14]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x14  ; call dword ptr [ecx + 0x14]
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x08  ; mov ecx, dword ptr [ebx + 8]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm push offset asm_d_29957034ee  ; 684cc71110
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_354e5c9515
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], ecx
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], eax
    __asm _emit 0x8b __asm _emit 0xf5  ; mov esi, ebp
    __asm _emit 0x03 __asm _emit 0xe8  ; add ebp, eax
    __asm _emit 0xb8 __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xb9
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xfa __asm _emit 0xab __asm _emit 0x27 __asm _emit 0xff  ; push 0xff27abfa
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0xd1 __asm _emit 0xf8  ; sar eax, 1
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x14  ; add eax, 0x14
    __asm _emit 0x89 __asm _emit 0x02  ; mov dword ptr [edx], eax
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x89 __asm _emit 0x72 __asm _emit 0x04  ; mov dword ptr [edx + 4], esi
    __asm _emit 0x89 __asm _emit 0x4a __asm _emit 0x08  ; mov dword ptr [edx + 8], ecx
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x08  ; mov ecx, dword ptr [ebx + 8]
    __asm push offset asm_d_29957034ee  ; 684cc71110
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], ebp
    __asm call asm_f_2161db0a21
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x94
    __asm _emit 0xc3  ; ret 
}
