#ifndef SAMP_OBJECTMATERIALTEXT_H
#define SAMP_OBJECTMATERIALTEXT_H
#include "fontrender.h"
#include <d3dx9.h>
struct CVector;
#pragma pack(push, 1)
class CObjectMaterialText
{
public:
    IDirect3DTexture9* Create(const char* text, const char* font, unsigned fontSize, int width, int height, D3DCOLOR color, D3DCOLOR background, BOOL bold, BYTE alignment);
    CObjectMaterialText(IDirect3DDevice9* device);
    ~CObjectMaterialText();
    IDirect3DDevice9* device;
    ID3DXSprite *first, *second;
    void OnLostDevice();
    void OnResetDevice();
};
#pragma pack(pop)
#endif
