#include <windows.h>
#include <string.h>
#include "nametag3d.h"

// Bar corners (three groups of four 16-byte vertices), then the width in texels of each of the 256 characters.
extern BYTE nameTag3dData[448];

extern __declspec(selectany) const char nameTagFontFile[] = "bland.png";

struct BarVertex
{
	float x, y, z;
	D3DCOLOR colour;
};

enum
{
	MAX_CHARACTERS = 80,
	VERTICES_PER_GLYPH = 6,
	GLYPH_FORMAT = D3DFVF_XYZ | D3DFVF_TEX1,
	BAR_FORMAT = D3DFVF_XYZ | D3DFVF_DIFFUSE
};

#define barFrame ((BarVertex*)&nameTag3dData[0])
#define barMissing ((BarVertex*)&nameTag3dData[64])
#define barFull ((BarVertex*)&nameTag3dData[128])
#define characterWidths (&nameTag3dData[192])

// 0x0006DE70
void GlyphVertex::set(float newX, float newY, float newU, float newV)
{
	x = newX;
	y = newY;
	z = 0.0f;
	u = newU;
	v = newV;
}

// 0x0006DEA0
NameTag3D::NameTag3D(IDirect3DDevice9* d3dDevice)
{
	device = d3dDevice;
	fontTexture = NULL;
	glyphBuffer = NULL;
	savedState = NULL;
	drawState = NULL;
	cellWidth = 0.0f;
	cellHeight = 0.0f;
	unitsPerTexel = 0.0075f;
}

// 0x0006DED0
NameTag3D::~NameTag3D()
{
	if (fontTexture)
		fontTexture->Release();
	if (glyphBuffer)
		glyphBuffer->Release();
	if (savedState)
		savedState->Release();
	if (drawState)
		drawState->Release();
}

// 0x0006DF10
void NameTag3D::buildGlyph(char character, float left, float bottom, GlyphVertex* vertices)
{
	float width = characterWidths[character];
	float right = width * unitsPerTexel + left;
	float top = cellHeight * unitsPerTexel + bottom;

	// The texture holds 16 x 16 cells, so one cell is 1/16 of it.
	int column = character % 16;
	float u1 = column / 16.0f;
	float u2 = width / cellWidth / 16.0f + u1;
	float v1 = (character - column) / 256.0f;
	float v2 = v1 + 1.0f / 16.0f;

	vertices[0].set(left, bottom, u1, v2);
	vertices[1].set(left, top, u1, v1);
	vertices[2].set(right, top, u2, v1);
	vertices[3] = vertices[0];
	vertices[4] = vertices[2];
	vertices[5].set(right, bottom, u2, v2);
}

// 0x0006E040
void NameTag3D::releaseDeviceObjects()
{
	if (glyphBuffer)
	{
		glyphBuffer->Release();
		glyphBuffer = NULL;
	}
	if (savedState)
	{
		savedState->Release();
		savedState = NULL;
	}
	if (drawState)
	{
		drawState->Release();
		drawState = NULL;
	}
}

// 0x0006E090
void NameTag3D::createDeviceObjects()
{
	if (!fontTexture)
	{
		if (FAILED(D3DXCreateTextureFromFileExA(device, nameTagFontFile, D3DX_DEFAULT, D3DX_DEFAULT, 1, 0,
			D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, D3DX_DEFAULT, D3DX_DEFAULT, 0, NULL, NULL, &fontTexture)))
		{
			fontTexture = NULL;
		}
		else
		{
			D3DSURFACE_DESC description;
			fontTexture->GetLevelDesc(0, &description);
			cellWidth = description.Width / 16.0f;
			cellHeight = description.Height / 16.0f;
		}
	}

	if (!glyphBuffer)
	{
		if (FAILED(device->CreateVertexBuffer((MAX_CHARACTERS * VERTICES_PER_GLYPH + 1) * sizeof(GlyphVertex),
			D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, GLYPH_FORMAT, D3DPOOL_DEFAULT, &glyphBuffer, NULL)))
		{
			glyphBuffer = NULL;
		}
	}

	if (!savedState)
	{
		// The values are irrelevant here: the block only has to list every state that drawing changes,
		// so that capturing it saves the caller's settings.
		D3DXMATRIX identity;
		D3DXMatrixIdentity(&identity);

		device->BeginStateBlock();
		device->SetRenderState(D3DRS_LIGHTING, FALSE);
		device->SetRenderState(D3DRS_FOGENABLE, FALSE);
		device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
		device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
		device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		device->SetRenderState(D3DRS_CLIPPING, TRUE);
		device->SetRenderState(D3DRS_VERTEXBLEND, D3DVBF_DISABLE);
		device->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);
		device->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE);
		device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
		device->SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);
		device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
		device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
		device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		device->SetTransform(D3DTS_WORLD, &identity);
		device->SetStreamSource(0, NULL, 0, 0);
		device->SetTexture(0, NULL);
		device->SetFVF(0);
		device->EndStateBlock(&savedState);
	}

	if (!drawState)
	{
		device->BeginStateBlock();
		device->SetRenderState(D3DRS_LIGHTING, FALSE);
		device->SetRenderState(D3DRS_FOGENABLE, FALSE);
		device->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
		device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
		device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		device->SetRenderState(D3DRS_CLIPPING, TRUE);
		device->SetRenderState(D3DRS_VERTEXBLEND, D3DVBF_DISABLE);
		device->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);
		device->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, FALSE);
		device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
		device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
		device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
		device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
		device->EndStateBlock(&drawState);
	}
}

// 0x0006E4D0
void NameTag3D::begin()
{
	if (!savedState || !drawState)
	{
		createDeviceObjects();
		if (!savedState || !drawState)
			return;
	}
	savedState->Capture();
	drawState->Apply();
}

// 0x0006E510
void NameTag3D::end()
{
	if (!savedState)
	{
		createDeviceObjects();
		if (!savedState)
			return;
	}
	savedState->Apply();
}

// 0x0006E540
void NameTag3D::draw(const D3DMATRIX* world, const char* text, D3DCOLOR colour, float health)
{
	if (!glyphBuffer || !fontTexture)
	{
		createDeviceObjects();
		if (!glyphBuffer || !fontTexture)
			return;
	}

	device->SetTransform(D3DTS_WORLD, world);
	device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	device->SetRenderState(D3DRS_TEXTUREFACTOR, colour);
	device->SetStreamSource(0, glyphBuffer, 0, sizeof(GlyphVertex));
	device->SetTexture(0, fontTexture);
	device->SetFVF(GLYPH_FORMAT);

	int length = strlen(text);
	if (length > MAX_CHARACTERS)
		length = MAX_CHARACTERS;

	GlyphVertex* vertices = NULL;
	glyphBuffer->Lock(0, 0, (void**)&vertices, D3DLOCK_DISCARD);

	float textWidth = 0.0f;
	int i;
	for (i = 0; i < length; i++)
		textWidth += characterWidths[text[i]] * unitsPerTexel;

	// Centre the text on the tag's origin.
	float left = -(textWidth * 0.5f);
	for (i = 0; i < length; i++)
	{
		// buildGlyph takes a char again; the cast only affects how the argument is passed.
		buildGlyph((BYTE)text[i], left, 0.05f, vertices);
		vertices += VERTICES_PER_GLYPH;
		left += characterWidths[text[i]] * unitsPerTexel;
	}
	glyphBuffer->Unlock();
	device->DrawPrimitive(D3DPT_TRIANGLELIST, 0, length * 2);

	device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	device->SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);
	device->SetTexture(0, NULL);
	device->SetFVF(BAR_FORMAT);

	if (health > 100.0f)
		health = 100.0f;
	else if (health < 0.0f)
		health = 0.0f;

	// The dark part covers the full bar from the current health to the right end.
	barMissing[0].x = barMissing[1].x = health * 0.0058f - 0.29f;

	device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, barFrame, sizeof(BarVertex));
	device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, barMissing, sizeof(BarVertex));
	device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, barFull, sizeof(BarVertex));
}
