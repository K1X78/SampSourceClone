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
// 0x000ea62c
extern __declspec(selectany) const float g_previewPedDistanceScale = -2.25f;
// 0x000ea630
extern __declspec(selectany) const float g_previewBoatDistance = -5.5f;
// 0x000ea634
extern __declspec(selectany) const float g_previewBoatRadiusScale = 2.5f;
// 0x000ea638
extern __declspec(selectany) const float g_previewVehicleDistance = -1.0f;
// 0x000ea63c
extern __declspec(selectany) const float g_previewHeight = 50.0f;
// 0x000ea640
extern __declspec(selectany) const float g_previewObjectDistance = -0.1f;
// 0x000ea644
extern __declspec(selectany) const float g_previewObjectRadiusScale = 2.25f;

// 0x0006bdf0
// Not called.
// The parent frame of the scene camera.
DWORD GameSceneCameraFrame()
{
    DWORD frame = 0;
    DWORD camera = *(DWORD*)0xc1703c;
    if (!camera)
        return 0;
    // clang-format off
    __asm {
        mov eax, camera
        mov ebx, [eax+0x60]
        mov eax, [ebx+0x14]
        mov frame, eax
    }
    // clang-format on
    return frame;
}

// 0x0006be30
// Not called.
void ModelPreviewUnused06b870()
{
}

// 0x0006be40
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

// 0x0006bf90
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
    object->RenderNow();
    delete object;
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
}

// 0x0006c140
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
    ped->RenderNow();
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    ped->Remove();
    delete ped;
    if (!GameGetModelReferenceCount(model))
        g_pGame->ReleaseModel(model, 0);
    return result;
}

// 0x0006c3c0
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
    vehicle->RenderNow();
    g_hookDisableFog = 0;
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    delete vehicle;
    return result;
}

// 0x0006c670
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
        object->RenderNow();
    GameGetModelInfo(model);
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    delete object;
    if (changed && !GameGetModelReferenceCount(model))
        g_pGame->ReleaseModel(model, 0);
    return result;
}

// 0x0006c9b0
void* CModelPreview::RenderObject(int model, DWORD background, const CVector* rotation, float zoom)
{
    void* raster = GameRwCreateRaster(256, 256, 0, 0x505);
    void* result = GameRwCreateTexture(raster);
    if (!raster || !result)
        return 0;
    if (model == 1373 || model == 3118)
        model = 18631;
    else if (model == 3552 || model == 3553)
        model = 18631;
    BOOL requested = FALSE;
    if (!g_pGame->IsModelAvailable(model))
    {
        requested = TRUE;
        g_pGame->RequestModel(model, 2);
        g_pGame->LoadRequestedModels();
        while (!g_pGame->IsModelAvailable(model))
            Sleep(1);
    }
    void* object = (void*)GameQueryModelVirtual2c(model);
    if (!object)
        return result;
    float distance = GameGetModelCollisionRadius(model) * g_previewObjectRadiusScale;
    distance = (g_previewObjectDistance - distance) * zoom;
    CVector centre = {0, 0, 0};
    GameGetModelCollisionCentre(model, &centre);
    void* objectFrame = *(void**)((BYTE*)object + 4);  // RwObject::parent
    if (objectFrame)
    {
        CVector position = {-centre.x, distance, g_previewHeight - centre.z};
        GameRwTranslateFrame(objectFrame, &position, 1);
        if (model == 18631)
            GameRwRotateFrame(objectFrame, 2, 180.0f);
        else
        {
            if (rotation->x != 0.0f)
                GameRwRotateFrame(objectFrame, 0, rotation->x);
            if (rotation->y != 0.0f)
                GameRwRotateFrame(objectFrame, 1, rotation->y);
            if (rotation->z != 0.0f)
                GameRwRotateFrame(objectFrame, 2, rotation->z);
        }
    }
    GameRwSetCameraRasters(camera, raster, depthRaster);
    GameRwSetVisibilityCamera(camera);
    GameRwClearCamera(camera, &background, 3);
    GameRwBeginCameraUpdate(camera);
    GameRwWorldAddLight(light);
    ClientSetRenderState(6, 1);
    ClientSetRenderState(8, 1);
    ClientSetRenderState(7, 2);
    ClientSetRenderState(30, 0);
    ClientSetRenderState(20, 0);
    ClientSetRenderState(14, 0);
    GameRwRenderObject(object);
    GameReadBackendDword(GameGetModelInfo(model));
    GameRwEndCameraUpdate(camera);
    GameRwWorldRemoveLight(light);
    GameRwDestroyObject(object);
    if (requested)
        g_pGame->ReleaseModel(model, 0);
    return result;
}

// 0x0006cc70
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

// 0x0006ccc0
CModelPreview::CModelPreview()
{
    camera = 0;
    frame = 0;
    texture = 0;
    unknown18 = 0;
    light = 0;
    Reset();
}
