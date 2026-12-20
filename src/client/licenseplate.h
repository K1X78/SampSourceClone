#ifndef SAMP_LICENSEPLATE_H
#define SAMP_LICENSEPLATE_H
#include "fontrender.h"
#include <d3dx9.h>
struct CVector;
#pragma pack(push, 1)
class CLicensePlate
{
public:
    CLicensePlate(IDirect3DDevice9* device);
    ~CLicensePlate();
    IDirect3DDevice9* device;
    ID3DXRenderToSurface* renderer;
    IDirect3DTexture9* texture;
    IDirect3DSurface9* surface;
    D3DDISPLAYMODE mode;
    IDirect3DTexture9* defaultTexture;
    void OnLostDevice();
    void OnResetDevice();
    IDirect3DTexture9* Create(const char* text);
};
#pragma pack(pop)
#endif
