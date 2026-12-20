#ifndef SAMP_MODEL_PREVIEW_H
#define SAMP_MODEL_PREVIEW_H
#include "game/entity.h"
#pragma pack(push, 1)
// Descriptive recovered class name; original identity is not established.
class CModelPreview
{
public:
    void *camera, *frame, *light, *texture, *colorRaster, *depthRaster;
    DWORD unknown18;
    CModelPreview();
    bool Reset();
    // Descriptive native test-scene entry; uses the preview's existing render target.
    void RenderTestScene(int model);
    void* RenderPed(int model, DWORD background, const CVector* rotation, float zoom);
    void* RenderVehicle(int model, DWORD background, const CVector* rotation, float zoom, int primary, int secondary);
    // Descriptive name: constructs a CObject; the later renderer uses a raw RW object.
    void* RenderObjectEntity(int model, DWORD background, const CVector* rotation, float zoom);
    void* RenderObject(int model, DWORD background, const CVector* rotation, float zoom);
    void Draw();
};
#pragma pack(pop)
typedef char ModelPreviewExtent[(sizeof(CModelPreview) == 28) ? 1 : -1];
extern CModelPreview* g_modelPreview;
extern const float g_previewPedDistanceScale;
extern const float g_previewBoatDistance;
extern const float g_previewBoatRadiusScale;
extern const float g_previewVehicleDistance;
extern const float g_previewHeight;
extern const float g_previewObjectDistance;
extern const float g_previewObjectRadiusScale;
#endif
