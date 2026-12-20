#include "game/model_preview.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/game.h"
#include "game/hooks.h"
#include "game/object.h"
#include "game/playerped.h"
#include "game/textdraw.h"
#include "game/util.h"
#include "game/vehicle.h"
#include "main.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x002aca38
__declspec(selectany) CModelPreview* g_modelPreview;
// 0x0011c654
extern __declspec(selectany) const float g_previewPedDistanceScale = -2.25f;
// 0x0011c658
extern __declspec(selectany) const float g_previewBoatDistance = -5.5f;
// 0x0011c65c
extern __declspec(selectany) const float g_previewBoatRadiusScale = 2.5f;
// 0x0011c660
extern __declspec(selectany) const float g_previewVehicleDistance = -1.0f;
// 0x0011c664
extern __declspec(selectany) const float g_previewHeight = 50.0f;
// 0x0011c668
extern __declspec(selectany) const float g_previewObjectDistance = -0.1f;
// 0x0011c66c
extern __declspec(selectany) const float g_previewObjectRadiusScale = 2.25f;

// GTA SA virtual address: 0x00C1703C, the RenderWare scene camera.
// 0x0006b830
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD OfficialUnused_0006b830()
{
    DWORD result = 0;
    DWORD camera = *(DWORD*)0xc1703c;
    if (!camera)
        return 0;
    // clang-format off
    __asm {
        mov eax,camera
        mov ebx,[eax+0x60]
        mov eax,[ebx+0x14]
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x0006b870
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void OfficialUnused_0006b870()
{
}

// 0x0006b880
bool CModelPreview::Reset()
{
    light = GameRwCreateLight(2);
    if (light)
    {
        const float rgba[4] = {1, 1, 1, 1};
        GameRwSetLightColor(light, rgba);
        colorRaster = GameRwCreateRaster(256, 256, 0, 0x505);
        depthRaster = GameRwCreateRaster(256, 256, 0, 1);
        camera = GameRwCreateCamera();
        frame = GameRwCreateFrame();
        const CVector position = {0, 0, 50};
        GameRwTranslateFrame(frame, &position, 1);
        GameRwRotateFrame(frame, 0, 90.0f);
        if (camera && frame && colorRaster && depthRaster)
        {
            GameRwSetCameraRasters(camera, colorRaster, depthRaster);
            GameRwSetObjectFrame(camera, frame);
            GameRwSetClipDistances(camera, 300.0f, 0.01f);
            const float window[2] = {0.5f, 0.5f};
            GameRwSetViewWindow(camera, window);
            GameRwSetProjection(camera, 1);
            GameRwWorldAddCamera(camera);
            texture = GameRwCreateTexture(colorRaster);
            return true;
        }
    }
    return false;
}

// 0x0006b9d0
void CModelPreview::RenderTestScene(int model)
{
    CVector zero = {0.0f, 0.0f, 0.0f};
    if (!g_pGame->IsStarted() || !camera)
        return;
    DWORD background = 0xff330033;
    GameRwSetVisibilityCamera(camera);
    GameRwClearCamera(camera, &background, 3);
    GameRwBeginCameraUpdate(camera);
    GameRwWorldAddLight(light);
    ClientSetRenderState(6, 1);
    ClientSetRenderState(8, 1);
    ClientSetRenderState(7, 2);
    CObject* object = new CObject(model, 0.0f, 0.0f, 70.0f, zero, 200.0f, 0, 0, 0);
    object->Add();
    object->Teleport(0.0f, 0.0f, 40.0f);
    // GetMatrix deliberately leaves the four padding/flag words untouched.
    CMatrix matrix;
    object->GetMatrix(&matrix);
    GameRotateRwMatrixOnAxis(&matrix, 0, 50.0f);
    GameRotateRwMatrixOnAxis(&matrix, 2, -40.0f);
    object->ApplyMatrix(matrix);
    object->SetModelIndex(model);
    object->Native009f960();
    delete object;
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
}

// 0x0006bb80
void* CModelPreview::RenderPed(int model, DWORD background, const CVector* rotation, float zoom)
{
    void* raster = GameRwCreateRaster(256, 256, 0, 0x505);
    void* result = GameRwCreateTexture(raster);
    CPed* ped = new CPed(208, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    if (!raster || !result || !ped)
        return 0;
    // Native special height is DWORD 0x42489999 (the lower neighbour of 50.15f).
    float height = 50.05f;
    if (model == 162)
        height = 50.149997711181640625f;
    ped->Teleport(0.0f, zoom * g_previewPedDistanceScale, height);
    ped->SetModelIndex(model);
    ped->SetCollisionProcessed(FALSE);
    ped->SetCollisionFlag(FALSE);
    CMatrix matrix;
    memset(&matrix, 0, sizeof(matrix));
    ped->GetMatrix(&matrix);
    if (rotation->x != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 0, rotation->x);
    if (rotation->y != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 1, rotation->y);
    if (rotation->z != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 2, rotation->z);
    ped->ApplyMatrix(matrix);
    GameRwSetCameraRasters(camera, raster, depthRaster);
    GameRwSetVisibilityCamera(camera);
    GameRwClearCamera(camera, &background, 3);
    GameRwBeginCameraUpdate(camera);
    GameRwWorldAddLight(light);
    ClientSetRenderState(6, 1);
    ClientSetRenderState(8, 1);
    ClientSetRenderState(7, 2);
    ClientSetRenderState(14, 0);
    ped->Add();
    ped->UpdateClumpAnimations(100.0f, 1);
    ped->Native009f960();
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    ped->Remove();
    delete ped;
    if (!GameGetModelReferenceCount(model))
        g_pGame->ReleaseModel(model, 0);
    return result;
}

// 0x0006be00
void* CModelPreview::RenderVehicle(int model, DWORD background, const CVector* rotation, float zoom, int primary, int secondary)
{
    void* raster = GameRwCreateRaster(256, 256, 0, 0x505);
    void* result = GameRwCreateTexture(raster);
    if (model == 570)
        model = 538;
    else if (model == 569)
        model = 537;
    CVehicle* vehicle = new CVehicle(model, 0, 0, 50.0f, 0, 0, FALSE);
    if (!raster || !result || !vehicle)
        return 0;
    vehicle->SetCollisionProcessed(FALSE);
    vehicle->SetCollisionFlag(FALSE);
    float distance = (g_previewVehicleDistance - GameGetModelCollisionRadius(model) * 2.0f) * zoom;
    if (vehicle->GetSubtype() == 4)
        distance = g_previewBoatDistance - GameGetModelCollisionRadius(model) * g_previewBoatRadiusScale;
    vehicle->Teleport(0.0f, distance, 50.0f);
    if (primary != -1 && secondary != -1)
        vehicle->SetColor(primary, secondary);
    CMatrix matrix;
    memset(&matrix, 0, sizeof(matrix));
    vehicle->GetMatrix(&matrix);
    if (rotation->x != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 0, rotation->x);
    if (rotation->y != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 1, rotation->y);
    if (rotation->z != 0.0f)
        GameRotateRwMatrixOnAxis(&matrix, 2, rotation->z);
    vehicle->ApplyMatrix(matrix);
    GameRwSetCameraRasters(camera, raster, depthRaster);
    GameRwSetVisibilityCamera(camera);
    GameRwClearCamera(camera, &background, 3);
    GameRwBeginCameraUpdate(camera);
    GameRwWorldAddLight(light);
    ClientSetRenderState(6, 1);
    ClientSetRenderState(8, 1);
    ClientSetRenderState(7, 2);
    ClientSetRenderState(14, 0);
    vehicle->Add();
    g_hookDisableFog = 1;
    vehicle->Native009f960();
    g_hookDisableFog = 0;
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    delete vehicle;
    return result;
}

// 0x0006c0b0
void* CModelPreview::RenderObjectEntity(int model, DWORD background, const CVector* rotation, float zoom)
{
    CVector zero = {0.0f, 0.0f, 0.0f};
    void* raster = GameRwCreateRaster(256, 256, 0, 0x505);
    void* result = GameRwCreateTexture(raster);
    if (!raster || !result)
        return 0;
    if (model == 1373 || model == 3118 || model == 3552 || model == 3553)
        model = 18631;
    CObject* object = new CObject(model, 0.0f, 0.0f, 50.0f, zero, 0, 0, 0, 0);
    if (!object || !object->m_pGameEntity)
        return result;
    float distance = (g_previewObjectDistance - GameGetModelCollisionRadius(model) * g_previewObjectRadiusScale) * zoom;
    CMatrix matrix;
    memset(&matrix, 0, sizeof(matrix));
    object->GetMatrix(&matrix);
    if (model == 18631)
        GameRotateRwMatrixOnAxis(&matrix, 2, 180.0f);
    else
    {
        if (rotation->x != 0.0f)
            GameRotateRwMatrixOnAxis(&matrix, 0, rotation->x);
        if (rotation->y != 0.0f)
            GameRotateRwMatrixOnAxis(&matrix, 1, rotation->y);
        if (rotation->z != 0.0f)
            GameRotateRwMatrixOnAxis(&matrix, 2, rotation->z);
    }
    object->ApplyMatrix(matrix);
    CVector centre;
    object->GetBoundCentre(&centre);
    object->Teleport(-centre.x, distance, g_previewHeight - (centre.z - g_previewHeight));
    BOOL changed = FALSE;
    if (!object->GetRwObject())
        changed = object->SetModelIndex(model);
    GameRwSetCameraRasters(camera, raster, depthRaster);
    GameRwSetVisibilityCamera(camera);
    GameRwClearCamera(camera, &background, 3);
    GameRwBeginCameraUpdate(camera);
    GameRwWorldAddLight(light);
    ClientSetRenderState(6, 1);
    ClientSetRenderState(8, 1);
    ClientSetRenderState(7, 2);
    ClientSetRenderState(14, 0);
    if (object->GetRwObject())
        object->Native009f960();
    GameGetModelInfo(model);
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    delete object;
    if (changed && !GameGetModelReferenceCount(model))
        g_pGame->ReleaseModel(model, 0);
    return result;
}

// 0x0006c3f0
extern "C" char asm_d_12d37f9b6a[];
#pragma comment(linker, "/alternatename:_asm_d_12d37f9b6a=__real@00000000") // @0x101179b0
extern "C" char asm_d_5221846e7f[];
#pragma comment(linker, "/alternatename:_asm_d_5221846e7f=__real@42480000") // @0x1011c664
extern "C" char asm_d_a8f7c9466f[];
#pragma comment(linker, "/alternatename:_asm_d_a8f7c9466f=__real@bdcccccd") // @0x1011c668
extern "C" char asm_d_caef94254f[];
#pragma comment(linker, "/alternatename:_asm_d_caef94254f=?g_previewObjectRadiusScale@@3MB") // @0x1011c66c
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0099a2fd98();
#pragma comment(linker, "/alternatename:_asm_f_0099a2fd98=?ReleaseModel@CGame@@QAEXHE@Z")
extern "C" void asm_f_00c9b3dc20();
#pragma comment(linker, "/alternatename:_asm_f_00c9b3dc20=?GameGetModelCollisionRadius@@YAMH@Z")
extern "C" void asm_f_1219fb49fa();
#pragma comment(linker, "/alternatename:_asm_f_1219fb49fa=?IsModelAvailable@CGame@@QAEHH@Z")
extern "C" void asm_f_1431ba90db();
#pragma comment(linker, "/alternatename:_asm_f_1431ba90db=?GameRwWorldAddLight@@YAXPAX@Z")
extern "C" void asm_f_2025b20d25();
#pragma comment(linker, "/alternatename:_asm_f_2025b20d25=?GameRwClearCamera@@YAXPAXPBXK@Z")
extern "C" void asm_f_283df14238();
#pragma comment(linker, "/alternatename:_asm_f_283df14238=?GameRwEndCameraUpdate@@YAXPAX@Z")
extern "C" void asm_f_3fc508c012();
#pragma comment(linker, "/alternatename:_asm_f_3fc508c012=?GameRwDestroyObject@@YAXPAX@Z")
extern "C" void asm_f_454951e1f3();
#pragma comment(linker, "/alternatename:_asm_f_454951e1f3=?GameRwRotateFrame@@YAXPAXHM@Z")
extern "C" void asm_f_4664b1740d();
#pragma comment(linker, "/alternatename:_asm_f_4664b1740d=?GameRwRenderObject@@YGXPAX@Z")
extern "C" void asm_f_5497af7bb1();
#pragma comment(linker, "/alternatename:_asm_f_5497af7bb1=?GameRwCreateRaster@@YAPAXHHHH@Z")
extern "C" void asm_f_6067526d55();
#pragma comment(linker, "/alternatename:_asm_f_6067526d55=?GameReadBackendDword@@YGKPBX@Z")
extern "C" void asm_f_635e207d3f();
#pragma comment(linker, "/alternatename:_asm_f_635e207d3f=?GameRwBeginCameraUpdate@@YAXPAX@Z")
extern "C" void asm_f_6b172fa3c2();
#pragma comment(linker, "/alternatename:_asm_f_6b172fa3c2=?RequestModel@CGame@@QAEXHH@Z")
extern "C" void asm_f_7465e3949f();
#pragma comment(linker, "/alternatename:_asm_f_7465e3949f=?GameRwCreateTexture@@YAPAXPAX@Z")
extern "C" void asm_f_81b19e0bfa();
#pragma comment(linker, "/alternatename:_asm_f_81b19e0bfa=?GameRwWorldRemoveLight@@YAXPAX@Z")
extern "C" void asm_f_81cac3ab16();
#pragma comment(linker, "/alternatename:_asm_f_81cac3ab16=?LoadRequestedModels@CGame@@QAEXXZ")
extern "C" void asm_f_88b0b12778();
#pragma comment(linker, "/alternatename:_asm_f_88b0b12778=?GameRwSetCameraRasters@@YAXPAX00@Z")
extern "C" void asm_f_96e7b22a13();
#pragma comment(linker, "/alternatename:_asm_f_96e7b22a13=?GameGetModelInfo@@YGPAXH@Z")
extern "C" void asm_f_9f2da34fb9();
#pragma comment(linker, "/alternatename:_asm_f_9f2da34fb9=?GameQueryModelVirtual2c@@YAKH@Z")
extern "C" void asm_f_ac5b09e5b3();
#pragma comment(linker, "/alternatename:_asm_f_ac5b09e5b3=?GameGetModelCollisionCentre@@YAHHPAUCVector@@@Z")
extern "C" void asm_f_d1f45c60ba();
#pragma comment(linker, "/alternatename:_asm_f_d1f45c60ba=?GameRwTranslateFrame@@YAXPAXPBUCVector@@H@Z")
extern "C" void asm_f_d6365a92b0();
#pragma comment(linker, "/alternatename:_asm_f_d6365a92b0=?ClientSetRenderState@@YAXKK@Z")
extern "C" void asm_f_e41011e51c();
#pragma comment(linker, "/alternatename:_asm_f_e41011e51c=?GameRwSetVisibilityCamera@@YAXPAX@Z")
__declspec(naked) void* CModelPreview::RenderObject(int model, DWORD background, const CVector* rotation, float zoom)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x20  ; sub esp, 0x20
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x68 __asm _emit 0x05 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; push 0x505
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x100
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm call asm_f_5497af7bb1
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], esi
    __asm call asm_f_7465e3949f
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x70 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006c69b
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x68 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006c69b
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x30  ; mov esi, dword ptr [esp + 0x30]
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x5d __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x55d
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1006c457
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x2e __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xc2e
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x1006c457
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xe0 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xde0
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x1006c457
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xe1 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0xde1
    __asm _emit 0x75 __asm _emit 0x05  ; jne 0x1006c45c
    __asm _emit 0xbe __asm _emit 0xc7 __asm _emit 0x48 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, 0x48c7
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x38], 0
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x4f  ; jne 0x1006c4c4
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x3c], 1
    __asm call asm_f_6b172fa3c2
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_81cac3ab16
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x1e  ; jne 0x1006c4c4
    __asm mov ebp, dword ptr [Sleep]  ; 8b2d68721110
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0xd5  ; call ebp
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0xec  ; je 0x1006c4b0
    __asm _emit 0x56  ; push esi
    __asm call asm_f_9f2da34fb9
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x85 __asm _emit 0xed  ; test ebp, ebp
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x1006c4df
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xc3  ; mov eax, ebx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x20  ; add esp, 0x20
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
    __asm _emit 0x56  ; push esi
    __asm call asm_f_00c9b3dc20
    __asm fmul dword ptr [asm_d_caef94254f]  ; d80d6cc61110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm fsubr dword ptr [asm_d_a8f7c9466f]  ; d82d68c61110
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0xd8 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; fmul dword ptr [esp + 0x4c]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x28], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x2c], 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x4c  ; fstp dword ptr [esp + 0x4c]
    __asm call asm_f_ac5b09e5b3
    __asm _emit 0x8b __asm _emit 0x5d __asm _emit 0x04  ; mov ebx, dword ptr [ebp + 4]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xac __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006c5d6
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fld dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov ecx, dword ptr [esp + 0x40]
    __asm _emit 0xd9 __asm _emit 0xe0  ; fchs 
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; fstp dword ptr [esp + 0x28]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm fld dword ptr [asm_d_5221846e7f]  ; d90564c61110
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x28  ; fsub dword ptr [esp + 0x28]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], ecx
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm call asm_f_d1f45c60ba
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xc7 __asm _emit 0x48 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x48c7
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1006c569
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x34 __asm _emit 0x43  ; push 0x43340000
    __asm _emit 0xeb __asm _emit 0x62  ; jmp 0x1006c5cb
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; mov ecx, dword ptr [esp + 0x3c]
    __asm _emit 0xd9 __asm _emit 0x01  ; fld dword ptr [ecx]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7b __asm _emit 0x12  ; jnp 0x1006c590
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_454951e1f3
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; mov ecx, dword ptr [esp + 0x48]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x41 __asm _emit 0x04  ; fld dword ptr [ecx + 4]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7b __asm _emit 0x13  ; jnp 0x1006c5b5
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x04  ; mov ecx, dword ptr [ecx + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_454951e1f3
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; mov ecx, dword ptr [esp + 0x48]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm fld dword ptr [asm_d_12d37f9b6a]  ; d905b0791110
    __asm _emit 0xd9 __asm _emit 0x41 __asm _emit 0x08  ; fld dword ptr [ecx + 8]
    __asm _emit 0xda __asm _emit 0xe9  ; fucompp 
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x44  ; test ah, 0x44
    __asm _emit 0x7b __asm _emit 0x0f  ; jnp 0x1006c5d6
    __asm _emit 0x8b __asm _emit 0x51 __asm _emit 0x08  ; mov edx, dword ptr [ecx + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_454951e1f3
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x14  ; mov eax, dword ptr [edi + 0x14]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x17  ; mov edx, dword ptr [edi]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call asm_f_88b0b12778
    __asm _emit 0x8b __asm _emit 0x07  ; mov eax, dword ptr [edi]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_e41011e51c
    __asm _emit 0x8b __asm _emit 0x17  ; mov edx, dword ptr [edi]
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call asm_f_2025b20d25
    __asm _emit 0x8b __asm _emit 0x07  ; mov eax, dword ptr [edi]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_635e207d3f
    __asm _emit 0x8b __asm _emit 0x4f __asm _emit 0x08  ; mov ecx, dword ptr [edi + 8]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_1431ba90db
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
    __asm _emit 0x6a __asm _emit 0x1e  ; push 0x1e
    __asm call asm_f_d6365a92b0
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x44  ; add esp, 0x44
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm call asm_f_d6365a92b0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x0e  ; push 0xe
    __asm call asm_f_d6365a92b0
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_4664b1740d
    __asm _emit 0x56  ; push esi
    __asm call asm_f_96e7b22a13
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6067526d55
    __asm _emit 0x8b __asm _emit 0x17  ; mov edx, dword ptr [edi]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_283df14238
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_81b19e0bfa
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_3fc508c012
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov eax, dword ptr [esp + 0x40]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1006c68d
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x56  ; push esi
    __asm call asm_f_0099a2fd98
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x20  ; add esp, 0x20
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x20  ; add esp, 0x20
    __asm _emit 0xc2 __asm _emit 0x10 __asm _emit 0x00  ; ret 0x10
}

// 0x0006c6b0
void CModelPreview::Draw()
{
    if (texture)
    {
        DWORD color = 0xffffffff;
        TextDrawRect rect;
        rect.left = 0.0f;
        rect.top = 0.0f;
        rect.right = 512.0f;
        rect.bottom = 512.0f;
        GameDrawTextDrawTexture(texture, &rect, &color);
    }
}

// 0x0006c700
CModelPreview::CModelPreview()
{
    camera = 0;
    frame = 0;
    texture = 0;
    unknown18 = 0;
    light = 0;
    Reset();
}
