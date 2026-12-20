#include "game/skinnedmesh.h"
#include "chatwindow.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/util.h"
#include "main.h"
#include <math.h>
#include <new>
#include <stdio.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x0011f860
extern __declspec(selectany) const char g_skinTextureDirectory[] = "C:\\Users\\New\\Desktop\\SAMP_037_Desktop\\Matite2014\\newskins\\ponz\\";
// 0x0011f84c
extern __declspec(selectany) const char g_skinTextureFailed[] = "FAILED texture: %s";
// 0x0011f838
extern __declspec(selectany) const char g_skinTextureLoaded[] = "LOADED texture: %s";
// 0x0011c92c
extern __declspec(selectany) const char g_skinTexturePathFormat[] = "%s%s";
// 0x0011f8a4
extern __declspec(selectany) const char g_skinBoneNameFormat[] = "Bone(%u) name: %s";
// 0x0011f8b8
extern __declspec(selectany) const char g_skinBoneCountFormat[] = "Num bones: %u";

// 0x000b8bc0
CSkinnedMesh::CSkinnedMesh(IDirect3DDevice9* inputDevice)
{
    device = inputDevice;
    root = 0;
    boneMatrices = 0;
    center = D3DXVECTOR3(0, 0, 0);
    radius = 0;
    currentAnimation = 0xffffffff;
    animationCapacity = 0;
    maximumBones = 0;
    controller = 0;
    mesh = 0;
}

// 0x000b8c20
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void* __fastcall OfficialUnused_000b8c20(void* object)
{
    return object;
}

// 0x000b8c30
void CSkinnedMesh::SetupBonePointers(SkinFrame* frame, const D3DXMATRIX* parent)
{
    do
    {
        SkinMeshContainer* container = (SkinMeshContainer*)frame->pMeshContainer;
        if (container)
        {
            if (!mesh)
                mesh = container;
            if (container->pSkinInfo)
            {
                container->MeshData.pMesh->CloneMeshFVF(0x220, container->MeshData.pMesh->GetFVF(), device, &container->workingMesh);
                if (maximumBones < container->pSkinInfo->GetNumBones())
                    maximumBones = container->pSkinInfo->GetNumBones();
                for (DWORD i = 0; i < container->pSkinInfo->GetNumBones(); ++i)
                {
                    const char* name = container->pSkinInfo->GetBoneName(i);
                    D3DXFRAME* found = D3DXFrameFind(root, name);
                    container->boneFrames[i] = (D3DXMATRIX*)((DWORD)found + 0x50);
                }
            }
        }
        if (frame->pFrameSibling)
            SetupBonePointers((SkinFrame*)frame->pFrameSibling, parent);
        if (!frame->pFrameFirstChild)
            break;
        parent = &frame->combined;
        frame = (SkinFrame*)frame->pFrameFirstChild;
    }
    while (true);
}

// 0x000b8d10
void CSkinnedMesh::SetAnimation(DWORD index)
{
    if (index == currentAnimation || index >= animationCapacity)
        return;
    currentAnimation = index;
    ID3DXAnimationSet* set = 0;
    controller->GetAnimationSet(index, &set);
    controller->SetTrackAnimationSet(0, set);
    if (set)
        set->Release();
}

// 0x000b8d60
extern "C" char asm_d_12d37f9b6a[];
#pragma comment(linker, "/alternatename:_asm_d_12d37f9b6a=__real@00000000") // @0x101179b0
extern "C" char asm_d_1591450f97[];
#pragma comment(linker, "/alternatename:_asm_d_1591450f97=__real@42652ee0") // @0x101181b8
// 0x0011e648
extern __declspec(selectany) const DWORD asm_d_5e4c7ae6b4 = 0x3c8efa35;
extern "C" char asm_d_650c64aa8c[];
#pragma comment(linker, "/alternatename:_asm_d_650c64aa8c=__real@43b40000") // @0x101181b4
extern "C" void asm_f_2df372cabb();
#pragma comment(linker, "/alternatename:_asm_f_2df372cabb=_D3DXMatrixRotationZ@8")
extern "C" void asm_f_a612217df4();
#pragma comment(linker, "/alternatename:_asm_f_a612217df4=_D3DXMatrixTranslation@16")
extern "C" void asm_f_bf29b04c42();
#pragma comment(linker, "/alternatename:_asm_f_bf29b04c42=?GameRwInvokeEngineSlot24@@YAKKK@Z")
extern "C" void asm_f_cdeb793d73();
#pragma comment(linker, "/alternatename:_asm_f_cdeb793d73=_D3DXMatrixMultiply@12")
extern "C" void asm_f_d6365a92b0();
#pragma comment(linker, "/alternatename:_asm_f_d6365a92b0=?ClientSetRenderState@@YAXKK@Z")
__declspec(naked) int CSkinnedMesh::Render(const CMatrix* matrix)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x14c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x04  ; mov eax, dword ptr [ebp + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x8b __asm _emit 0x5d __asm _emit 0x08  ; mov ebx, dword ptr [ebp + 8]
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ebp
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x100b8d88
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x14c
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x100b8d9c
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb8 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 2
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x14c
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x1e  ; push 0x1e
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm call asm_f_bf29b04c42
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x06  ; push 6
    __asm call asm_f_d6365a92b0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm call asm_f_d6365a92b0
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x6a __asm _emit 0x07  ; push 7
    __asm call asm_f_d6365a92b0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm call asm_f_d6365a92b0
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x188]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x10  ; fld dword ptr [esi + 0x10]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x28  ; add esp, 0x28
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x14  ; fld dword ptr [esi + 0x14]
    __asm _emit 0xd9 __asm _emit 0xf3  ; fpatan 
    __asm fmul dword ptr [asm_d_1591450f97]  ; d80db8811110
    __asm fcom dword ptr [asm_d_12d37f9b6a]  ; d815b0791110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x08  ; jp 0x100b8e05
    __asm fadd dword ptr [asm_d_650c64aa8c]  ; d805b4811110
    __asm _emit 0xeb __asm _emit 0x13  ; jmp 0x100b8e18
    __asm fcom dword ptr [asm_d_650c64aa8c]  ; d815b4811110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x01  ; test ah, 1
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x100b8e18
    __asm fsub dword ptr [asm_d_650c64aa8c]  ; d825b4811110
    __asm fmul dword ptr [asm_d_5e4c7ae6b4]  ; d80d48e61110
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xa0]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd8], 0
    __asm _emit 0xd9 __asm _emit 0x1c __asm _emit 0x24  ; fstp dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd8], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd4], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xd0], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc8], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc4], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xc0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc0], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xbc], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xb4], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xb0], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xac], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa8], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xe0], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xcc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xcc], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xb8], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xa4], 0x3f800000
    __asm call asm_f_2df372cabb
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x38  ; mov edx, dword ptr [esi + 0x38]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x34  ; mov eax, dword ptr [esi + 0x34]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x30  ; mov ecx, dword ptr [esi + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x64], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x60], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x5c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x58], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x50], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x4c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x48], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x44], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x3c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x38], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x34], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x30], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x68], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x54], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x40], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x2c], 0x3f800000
    __asm call asm_f_a612217df4
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0xa0]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0xe4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa0], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x9c], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x98], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x94], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x8c], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x88], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x84], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x80], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x78], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x74], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x70], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x6c], 0
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0xa4], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x90], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x7c], 0x3f800000
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov dword ptr [esp + 0x68], 0x3f800000
    __asm call asm_f_cdeb793d73
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x04  ; mov eax, dword ptr [ebp + 4]
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x11c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xb9 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x10
    __asm _emit 0x8d __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0xe0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [esp + 0xe0]
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x60  ; lea edi, [esp + 0x60]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0xb4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0xb4]
    __asm _emit 0x8b __asm _emit 0x6d __asm _emit 0x04  ; mov ebp, dword ptr [ebp + 4]
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x00  ; mov eax, dword ptr [ebp]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0x55  ; push ebp
    __asm _emit 0xff __asm _emit 0x90 __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [eax + 0xb0]
    __asm _emit 0xbf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; mov edi, 0x3f800000
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x1c  ; mov eax, dword ptr [ebx + 0x1c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100b9084
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x2c  ; mov edx, dword ptr [ebx + 0x2c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100b908b
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x08  ; mov eax, dword ptr [ebx + 8]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x14  ; mov eax, dword ptr [ebx + 0x14]
    __asm _emit 0x33 __asm _emit 0xed  ; xor ebp, ebp
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jbe 0x100b913c
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x28  ; mov ecx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x0e __asm _emit 0x10  ; mov dword ptr [esi + ecx + 0x10], edi
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x28  ; mov edx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x16 __asm _emit 0x14  ; mov dword ptr [esi + edx + 0x14], edi
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x28  ; mov eax, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x06 __asm _emit 0x18  ; mov dword ptr [esi + eax + 0x18], edi
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x28  ; mov ecx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x0e __asm _emit 0x1c  ; mov dword ptr [esi + ecx + 0x1c], edi
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x28  ; mov edx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x3c __asm _emit 0x16  ; mov dword ptr [esi + edx], edi
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x28  ; mov eax, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x06 __asm _emit 0x04  ; mov dword ptr [esi + eax + 4], edi
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x28  ; mov ecx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x0e __asm _emit 0x08  ; mov dword ptr [esi + ecx + 8], edi
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x28  ; mov edx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x16 __asm _emit 0x0c  ; mov dword ptr [esi + edx + 0xc], edi
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x28  ; mov eax, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x06 __asm _emit 0x30  ; mov dword ptr [esi + eax + 0x30], edi
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x28  ; mov ecx, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x0e __asm _emit 0x34  ; mov dword ptr [esi + ecx + 0x34], edi
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x28  ; mov edx, dword ptr [ebx + 0x28]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x16 __asm _emit 0x38  ; mov dword ptr [esi + edx + 0x38], edi
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x28  ; mov eax, dword ptr [ebx + 0x28]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x06 __asm _emit 0x3c  ; mov dword ptr [esi + eax + 0x3c], edi
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x04  ; mov eax, dword ptr [ecx + 4]
    __asm _emit 0x8b __asm _emit 0x4b __asm _emit 0x28  ; mov ecx, dword ptr [ebx + 0x28]
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x03 __asm _emit 0xce  ; add ecx, esi
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x92 __asm _emit 0xc4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [edx + 0xc4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x04  ; mov eax, dword ptr [edx + 4]
    __asm _emit 0x8b __asm _emit 0x53 __asm _emit 0x24  ; mov edx, dword ptr [ebx + 0x24]
    __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0xaa  ; mov edx, dword ptr [edx + ebp*4]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0x104]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x0c  ; call dword ptr [ecx + 0xc]
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x14  ; mov eax, dword ptr [ebx + 0x14]
    __asm _emit 0x45  ; inc ebp
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x44  ; add esi, 0x44
    __asm _emit 0x3b __asm _emit 0xe8  ; cmp ebp, eax
    __asm _emit 0x0f __asm _emit 0x82 __asm _emit 0x64 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jb 0x100b90a0
    __asm _emit 0x8b __asm _emit 0x5b __asm _emit 0x20  ; mov ebx, dword ptr [ebx + 0x20]
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x2d __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jne 0x100b9074
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x04  ; mov eax, dword ptr [edx + 4]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x11c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0xb0]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x1e  ; push 0x1e
    __asm call asm_f_d6365a92b0
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x14c
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x000b9190
void CSkinnedMesh::DrawFrame(SkinFrame* frame)
{
    for (SkinMeshContainer* container = (SkinMeshContainer*)frame->pMeshContainer; container; container = (SkinMeshContainer*)container->pNextMeshContainer)
    {
        ID3DXMesh* draw = container->pSkinInfo ? container->workingMesh : container->MeshData.pMesh;
        for (DWORD i = 0; i < container->NumMaterials; ++i)
        {
            device->SetMaterial(container->materialStorage + i);
            device->SetTexture(0, container->textures[i]);
            draw->DrawSubset(i);
        }
    }
    if (frame->pFrameSibling)
        DrawFrame((SkinFrame*)frame->pFrameSibling);
    if (frame->pFrameFirstChild)
        DrawFrame((SkinFrame*)frame->pFrameFirstChild);
}

// 0x000b9250
void CSkinnedMesh::NativeNoOp3Words(DWORD, DWORD, DWORD) {}

// 0x000b9260
void CSkinnedMesh::DumpBones()
{
    if (!root || !mesh || !mesh->pSkinInfo)
        return;
    SkinMeshContainer* container = mesh;
    DWORD count = container->pSkinInfo->GetNumBones();
    if (g_pChat)
        g_pChat->AddDebugMessage(g_skinBoneCountFormat, count);
    for (DWORD i = 0; i < count; ++i)
        if (g_pChat)
        {
            const char* name = container->pSkinInfo->GetBoneName(i);
            g_pChat->AddDebugMessage(g_skinBoneNameFormat, i, name);
        }
}

// 0x000b92e0
void CSkinnedMesh::UpdateFrameMatrices(SkinFrame* frame, const D3DXMATRIX* parent)
{
    if (parent)
        D3DXMatrixMultiply(&frame->combined, &frame->TransformationMatrix, parent);
    else
        memcpy(&frame->combined, &frame->TransformationMatrix, 64);
    if (frame->pFrameSibling)
        UpdateFrameMatrices((SkinFrame*)frame->pFrameSibling, parent);
    if (frame->pFrameFirstChild)
        UpdateFrameMatrices((SkinFrame*)frame->pFrameFirstChild, &frame->combined);
}

// 0x000b9340
CSkinHierarchyAllocator::CSkinHierarchyAllocator() {}

// 0x000b9350
int CSkinnedMesh::Load(const char* filename)
{
    CSkinHierarchyAllocator allocator;
    if (FAILED(D3DXLoadMeshHierarchyFromXA(filename, 0x220, device, &allocator, 0, (D3DXFRAME**)&root, &controller)))
        return 1;
    if (controller)
        animationCapacity = controller->GetMaxNumAnimationSets();
    if (root)
    {
        SetupBonePointers(root, 0);
        boneMatrices = new D3DXMATRIX[maximumBones];
        memset(boneMatrices, 0, maximumBones * 64);
        D3DXFrameCalculateBoundingSphere(root, &center, &radius);
    }
    return 0;
}

// 0x000b9450
void CSkinnedMesh::UpdateSkin(DWORD)
{
    if (!root)
        return;
    UpdateFrameMatrices(root, 0);
    SkinMeshContainer* container = mesh;
    if (!container || !container->pSkinInfo)
        return;
    DWORD count = container->pSkinInfo->GetNumBones();
    for (DWORD i = 0; i < count; ++i)
        D3DXMatrixMultiply(boneMatrices + i, container->boneOffsets + i, container->boneFrames[i]);
    void *source, *destination;
    container->MeshData.pMesh->LockVertexBuffer(0x10, &source);
    container->workingMesh->LockVertexBuffer(0, &destination);
    container->pSkinInfo->UpdateSkinnedMesh(boneMatrices, 0, source, destination);
    container->workingMesh->UnlockVertexBuffer();
    container->MeshData.pMesh->UnlockVertexBuffer();
}

// 0x000b9510
// 0x000b9570 scalar deleting destructor
CSkinnedMesh::~CSkinnedMesh()
{
    if (controller)
    {
        controller->Release();
        controller = 0;
    }
    if (root)
    {
        CSkinHierarchyAllocator allocator;
        D3DXFrameDestroy(root, &allocator);
        root = 0;
    }
    if (boneMatrices)
    {
        ::operator delete[](boneMatrices);
        boneMatrices = 0;
    }
    device = 0;
}
