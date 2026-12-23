#pragma once

#include <d3dx9.h>

// Native vtable RVA 0x000ea744. State is shared, as in the DLL.
class CFontColorSprite : public ID3DXSprite
{
public:
    // 0x00073ec0
    CFontColorSprite() {}
    // 0x00073de0
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** output);
    // 0x00073df0
    virtual ULONG STDMETHODCALLTYPE AddRef();
    // 0x00073e00
    virtual ULONG STDMETHODCALLTYPE Release();
    // 0x00073e10
    virtual HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** device);
    // 0x00073e20
    virtual HRESULT STDMETHODCALLTYPE GetTransform(D3DXMATRIX* transform);
    // 0x00073e30
    virtual HRESULT STDMETHODCALLTYPE SetTransform(const D3DXMATRIX* transform);
    // 0x00073e40
    virtual HRESULT STDMETHODCALLTYPE SetWorldViewRH(const D3DXMATRIX* world, const D3DXMATRIX* view);
    // 0x00073e50
    virtual HRESULT STDMETHODCALLTYPE SetWorldViewLH(const D3DXMATRIX* world, const D3DXMATRIX* view);
    // 0x00073e60
    virtual HRESULT STDMETHODCALLTYPE Begin(DWORD flags);
    // 0x00073bc0
    virtual HRESULT STDMETHODCALLTYPE Draw(IDirect3DTexture9* texture, const RECT* rect, const D3DXVECTOR3* center, const D3DXVECTOR3* position, D3DCOLOR color);
    // 0x00073e70
    virtual HRESULT STDMETHODCALLTYPE Flush();
    // 0x00073e80
    virtual HRESULT STDMETHODCALLTYPE End();
    // 0x00073e90
    virtual HRESULT STDMETHODCALLTYPE OnLostDevice();
    // 0x00073ea0
    virtual HRESULT STDMETHODCALLTYPE OnResetDevice();
};
