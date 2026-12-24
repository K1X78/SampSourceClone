#ifndef NAMETAG3D_H
#define NAMETAG3D_H

#include <d3dx9.h>

// One corner of a character quad (D3DFVF_XYZ | D3DFVF_TEX1).
struct GlyphVertex
{
	float x, y, z;
	float u, v;

	void set(float newX, float newY, float newU, float newV);
};

// Draws a name and a health bar as flat geometry in world space.
class NameTag3D
{
public:
	NameTag3D(IDirect3DDevice9* d3dDevice);
	~NameTag3D();

	void buildGlyph(char character, float left, float bottom, GlyphVertex* vertices);
	void releaseDeviceObjects();
	void createDeviceObjects();
	void begin();
	void end();
	void draw(const D3DMATRIX* world, const char* text, D3DCOLOR colour, float health);

private:
	IDirect3DDevice9* device;             // 0x00
	IDirect3DTexture9* fontTexture;       // 0x04, 16 x 16 character cells
	IDirect3DVertexBuffer9* glyphBuffer;  // 0x08
	IDirect3DStateBlock9* savedState;     // 0x0C, the caller's state
	IDirect3DStateBlock9* drawState;      // 0x10
	float cellWidth;                      // 0x14, texels
	float cellHeight;                     // 0x18, texels
	float unitsPerTexel;                  // 0x1C
};

#endif
