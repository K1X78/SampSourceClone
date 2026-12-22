#ifndef SAMP_SPAWNSCREEN_H
#define SAMP_SPAWNSCREEN_H
#include "fontrender.h"
#include <d3dx9.h>
struct CVector;
#pragma pack(push, 1)
struct SpawnScreenVertex
{
    float x, y, z, rhw;
    DWORD color;
    float u, v;
    // Native deliberately leaves all vertex bytes untouched.
    SpawnScreenVertex();
    // Copies raw float words, including NaN payloads.
    SpawnScreenVertex(const D3DXVECTOR3& position, float w, DWORD color, float tu, float tv);
};
class CSpawnScreen
{
public:
    void SetText(const char* text);
    CSpawnScreen(IDirect3DDevice9* device);
    ~CSpawnScreen();
    void Draw();
    DWORD unknown00;
    char* text;
    CFonts* fonts;
    IDirect3DDevice9* device;
    IDirect3DTexture9* texture;
    IDirect3DStateBlock9* states[2];
    DWORD unknown1c;
    void OnLostDevice();
    void OnResetDevice();
};
#pragma pack(pop)
extern const char g_spawnVersionText[];
typedef char NativeSpawnVertexExtent[(sizeof(SpawnScreenVertex) == 28) ? 1 : -1];
#endif
