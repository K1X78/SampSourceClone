#ifndef SAMP_SKINNED_MESH_H
#define SAMP_SKINNED_MESH_H
#include <d3dx9.h>
#include <stddef.h>

// Native hierarchy extensions; names are descriptive, not original identifiers.
struct SkinFrame : D3DXFRAME
{
    D3DXMATRIX combined;
};
struct SkinMeshContainer : D3DXMESHCONTAINER
{
    IDirect3DTexture9** textures;
    D3DMATERIAL9* materialStorage;
    ID3DXMesh* workingMesh;
    D3DXMATRIX* boneOffsets;
    D3DXMATRIX** boneFrames;
    void* unknown38;
    DWORD unknown3c;
};

// samp.dll vtable RVA: 0x0011f8c8
class CSkinHierarchyAllocator : public ID3DXAllocateHierarchy
{
public:
    CSkinHierarchyAllocator();
    HRESULT __stdcall CreateFrame(LPCSTR name, D3DXFRAME** out);
    // Native does not validate mesh type, allocation or mesh/skin API results.
    HRESULT __stdcall CreateMeshContainer(LPCSTR name, const D3DXMESHDATA* mesh, const D3DXMATERIAL* materials, const D3DXEFFECTINSTANCE* effects, DWORD materialCount,
                                          const DWORD* adjacency, ID3DXSkinInfo* skin, D3DXMESHCONTAINER** out);
    HRESULT __stdcall DestroyFrame(D3DXFRAME* frame);
    HRESULT __stdcall DestroyMeshContainer(D3DXMESHCONTAINER* container);
};

class CMatrix;
// Descriptive class name. Native has only a virtual scalar destructor slot.
// samp.dll vtable RVA: 0x0011f8a0
class CSkinnedMesh
{
public:
    IDirect3DDevice9* device;
    SkinMeshContainer* mesh;
    SkinFrame* root;
    D3DXMATRIX* boneMatrices;
    D3DXVECTOR3 center;
    float radius;
    DWORD maximumBones, currentAnimation, animationCapacity;
    ID3DXAnimationController* controller;
    CSkinnedMesh(IDirect3DDevice9* device);
    virtual ~CSkinnedMesh();
    // Stores pointers even when FrameFind returns null (native result becomes50).
    void SetupBonePointers(SkinFrame* frame, const D3DXMATRIX* parent);
    // Guard uses controller capacity, not actual registered animation-set count.
    void SetAnimation(DWORD index);
    // Returns1 without device,2 without mesh,0 after drawing.
    int Render(const CMatrix* matrix);
    void DrawFrame(SkinFrame* frame);
    // Actual native RET12; original parameter meanings/identifier not established.
    void NativeNoOp3Words(DWORD first, DWORD second, DWORD third);
    void DumpBones();
    void UpdateFrameMatrices(SkinFrame* frame, const D3DXMATRIX* parent);
    // Failure1/success0. Existing hierarchy/storage is not cleaned before loading.
    int Load(const char* filename);
    // Native ignores its one stack word; it does not advance animation time.
    void UpdateSkin(DWORD unused);
};

typedef char SkinnedMeshExtent[(sizeof(CSkinnedMesh) == 0x34) ? 1 : -1];
typedef char SkinnedMeshRootOffset[(offsetof(CSkinnedMesh, root) == 0xc) ? 1 : -1];
typedef char SkinnedMeshBonesOffset[(offsetof(CSkinnedMesh, boneMatrices) == 0x10) ? 1 : -1];
typedef char SkinnedMeshControllerOffset[(offsetof(CSkinnedMesh, controller) == 0x30) ? 1 : -1];
typedef char SkinFrameExtent[(sizeof(SkinFrame) == 0x90) ? 1 : -1];
typedef char SkinFrameCombinedOffset[(offsetof(SkinFrame, combined) == 0x50) ? 1 : -1];
typedef char SkinContainerExtent[(sizeof(SkinMeshContainer) == 0x40) ? 1 : -1];
typedef char SkinContainerTexturesOffset[(offsetof(SkinMeshContainer, textures) == 0x24) ? 1 : -1];
typedef char SkinContainerWorkingOffset[(offsetof(SkinMeshContainer, workingMesh) == 0x2c) ? 1 : -1];
typedef char SkinContainerBonesOffset[(offsetof(SkinMeshContainer, boneOffsets) == 0x30) ? 1 : -1];
typedef char SkinMaterialExtent[(sizeof(D3DMATERIAL9) == 68) ? 1 : -1];
typedef char SkinAllocatorExtent[(sizeof(CSkinHierarchyAllocator) == 4) ? 1 : -1];

// Original development path is retained; no alternate texture search is invented.
extern const char g_skinTextureDirectory[];
extern const char g_skinTextureFailed[];
extern const char g_skinTextureLoaded[];
extern const char g_skinTexturePathFormat[];
extern const char g_skinBoneNameFormat[];
extern const char g_skinBoneCountFormat[];
#endif
