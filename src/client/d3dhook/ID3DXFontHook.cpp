#include "d3dhook/ID3DXFontHook.h"
#include "cmdwindow.h"
#include "text_util.h"
#include "../include/samp/client/render/colour_tags.hpp"
#include <DXUTgui.h>
#include <string.h>
#include "NetworkTypes.h"
#include "d3dhook/fontcolorsprite.h"
extern CFontColorSprite g_fontColorSprite;
#include <stdlib.h>
#include <wchar.h>
// 0x00140aec
__declspec(selectany) char* g_fontOriginalText;
// 0x00140af0
__declspec(selectany) char* g_fontStrippedText;
// 0x00136ea8
__declspec(selectany) wchar_t g_fontWideText[20000];
// 0x00136ea0
__declspec(selectany) ID3DXSprite* g_fontRealSprite;
// 0x00136e90
__declspec(selectany) D3DCOLOR g_fontGlyphColor;
// 0x00136ea4
__declspec(selectany) int g_fontGlyphCursor;
typedef char FontColorSpriteSize[(sizeof(CFontColorSprite) == 4) ? 1 : -1];
// 0x00102bf0
CFontColorSprite g_fontColorSprite;

// 0x000739a0
void FontAnsiToWide(const char* text, wchar_t* output, int capacity)
{
    memset(output, 0, capacity * sizeof(wchar_t));
    int length = MultiByteToWideChar(CP_ACP, 0, text, (int)strlen(text), 0, 0);
    if (length < capacity)
        MultiByteToWideChar(CP_ACP, 0, text, (int)strlen(text), output, length);
}

// 0x00073a10
void FontNextAnsiGlyphColor()
{
    char ch = g_fontOriginalText[g_fontGlyphCursor];
    while (ch && (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'))
        ch = g_fontOriginalText[++g_fontGlyphCursor];
    unsigned long color = ChatParseColorTag(g_fontOriginalText + g_fontGlyphCursor);
    while (color != 0xffffffff)
    {
        g_fontGlyphColor = color | 0xff000000;
        g_fontGlyphCursor += 8;
        ch = g_fontOriginalText[g_fontGlyphCursor];
        while (ch && (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'))
            ch = g_fontOriginalText[++g_fontGlyphCursor];
        color = ChatParseColorTag(g_fontOriginalText + g_fontGlyphCursor);
    }
    if (g_fontOriginalText[g_fontGlyphCursor])
    {
        int length = mblen(g_fontOriginalText + g_fontGlyphCursor, MB_CUR_MAX);
        if (length < 0)
            ++g_fontGlyphCursor;
        else
            g_fontGlyphCursor += length;
    }
}

// 0x00073ae0
void FontNextGlyphColor()
{
    wchar_t ch = g_fontWideText[g_fontGlyphCursor];
    while (ch && (ch == L' ' || ch == L'\t' || ch == L'\n' || ch == L'\r'))
        ch = g_fontWideText[++g_fontGlyphCursor];
    unsigned long color = samp::client::render::parse_colour_tag(
        g_fontWideText + g_fontGlyphCursor);
    while (color != 0xffffffff)
    {
        g_fontGlyphColor = color | 0xff000000;
        g_fontGlyphCursor += 8;
        ch = g_fontWideText[g_fontGlyphCursor];
        while (ch && (ch == L' ' || ch == L'\t' || ch == L'\n' || ch == L'\r'))
            ch = g_fontWideText[++g_fontGlyphCursor];
        color = samp::client::render::parse_colour_tag(
            g_fontWideText + g_fontGlyphCursor);
    }
    // Native code checks the ANSI buffer with the same index used for UTF-16.
    if (g_fontOriginalText[g_fontGlyphCursor])
        ++g_fontGlyphCursor;
}

// 0x00073bc0
HRESULT STDMETHODCALLTYPE CFontColorSprite::Draw(IDirect3DTexture9* texture, const RECT* rect, const D3DXVECTOR3* center, const D3DXVECTOR3* position, D3DCOLOR color)
{
    FontNextGlyphColor();
    return g_fontRealSprite->Draw(texture, rect, center, position, g_fontGlyphColor);
}

// 0x00073be0
INT STDMETHODCALLTYPE CFontWrapper::DrawTextA(ID3DXSprite* sprite, const char* text, INT count, RECT* rect, DWORD format, D3DCOLOR color)
{
    if (sprite)
    {
        g_fontRealSprite = sprite;
        g_fontGlyphColor = color;
        g_fontGlyphCursor = 0;
        if (strlen(text) > 100000)
            return 0;
        strcpy(g_fontOriginalText, text);
        strcpy(g_fontStrippedText, text);
        FontAnsiToWide(g_fontOriginalText, g_fontWideText, 20000);
        ChatStripColorTags(g_fontStrippedText);
        return font->DrawTextA(&g_fontColorSprite, g_fontStrippedText, (INT)strlen(g_fontStrippedText), rect, format, color);
    }
    return font->DrawTextA(0, text, count, rect, format, color);
}

// 0x00073cd0
HRESULT STDMETHODCALLTYPE CFontWrapper::QueryInterface(REFIID iid, void** output)
{
    return font->QueryInterface(iid, output);
}

// 0x00073ce0
ULONG STDMETHODCALLTYPE CFontWrapper::AddRef()
{
    return font->AddRef();
}

// 0x00073cf0
ULONG STDMETHODCALLTYPE CFontWrapper::Release()
{
    return font->Release();
}

// 0x00073d00
HRESULT STDMETHODCALLTYPE CFontWrapper::GetDevice(IDirect3DDevice9** device)
{
    return font->GetDevice(device);
}

// 0x00073d10
HRESULT STDMETHODCALLTYPE CFontWrapper::GetDescA(D3DXFONT_DESCA* desc)
{
    return font->GetDescA(desc);
}

// 0x00073d20
HRESULT STDMETHODCALLTYPE CFontWrapper::GetDescW(D3DXFONT_DESCW* desc)
{
    return font->GetDescW(desc);
}

// 0x00073d30
BOOL STDMETHODCALLTYPE CFontWrapper::GetTextMetricsA(TEXTMETRICA* metrics)
{
    return font->GetTextMetricsA(metrics);
}

// 0x00073d40
BOOL STDMETHODCALLTYPE CFontWrapper::GetTextMetricsW(TEXTMETRICW* metrics)
{
    return font->GetTextMetricsW(metrics);
}

// 0x00073d50
HDC STDMETHODCALLTYPE CFontWrapper::GetDC()
{
    return font->GetDC();
}

// 0x00073d60
HRESULT STDMETHODCALLTYPE CFontWrapper::GetGlyphData(UINT glyph, IDirect3DTexture9** texture, RECT* box, POINT* increment)
{
    return font->GetGlyphData(glyph, texture, box, increment);
}

// 0x00073d70
HRESULT STDMETHODCALLTYPE CFontWrapper::PreloadCharacters(UINT first, UINT last)
{
    return font->PreloadCharacters(first, last);
}

// 0x00073d80
HRESULT STDMETHODCALLTYPE CFontWrapper::PreloadGlyphs(UINT first, UINT last)
{
    return font->PreloadGlyphs(first, last);
}

// 0x00073d90
HRESULT STDMETHODCALLTYPE CFontWrapper::PreloadTextA(const char* text, INT count)
{
    return font->PreloadTextA(text, count);
}

// 0x00073da0
HRESULT STDMETHODCALLTYPE CFontWrapper::PreloadTextW(const wchar_t* text, INT count)
{
    return font->PreloadTextW(text, count);
}

// 0x00073db0
INT STDMETHODCALLTYPE CFontWrapper::DrawTextW(ID3DXSprite* sprite, const wchar_t* text, INT count, RECT* rect, DWORD format, D3DCOLOR color)
{
    return font->DrawTextW(sprite, text, count, rect, format, color);
}

// 0x00073dc0
HRESULT STDMETHODCALLTYPE CFontWrapper::OnLostDevice()
{
    return font->OnLostDevice();
}

// 0x00073dd0
HRESULT STDMETHODCALLTYPE CFontWrapper::OnResetDevice()
{
    return font->OnResetDevice();
}

// 0x00073de0
HRESULT STDMETHODCALLTYPE CFontColorSprite::QueryInterface(REFIID iid, void** output)
{
    return g_fontRealSprite->QueryInterface(iid, output);
}

// 0x00073df0
ULONG STDMETHODCALLTYPE CFontColorSprite::AddRef()
{
    return g_fontRealSprite->AddRef();
}

// 0x00073e00
ULONG STDMETHODCALLTYPE CFontColorSprite::Release()
{
    return g_fontRealSprite->Release();
}

// 0x00073e10
HRESULT STDMETHODCALLTYPE CFontColorSprite::GetDevice(IDirect3DDevice9** device)
{
    return g_fontRealSprite->GetDevice(device);
}

// 0x00073e20
HRESULT STDMETHODCALLTYPE CFontColorSprite::GetTransform(D3DXMATRIX* transform)
{
    return g_fontRealSprite->GetTransform(transform);
}

// 0x00073e30
HRESULT STDMETHODCALLTYPE CFontColorSprite::SetTransform(const D3DXMATRIX* transform)
{
    return g_fontRealSprite->SetTransform(transform);
}

// 0x00073e40
HRESULT STDMETHODCALLTYPE CFontColorSprite::SetWorldViewRH(const D3DXMATRIX* world, const D3DXMATRIX* view)
{
    return g_fontRealSprite->SetWorldViewRH(world, view);
}

// 0x00073e50
HRESULT STDMETHODCALLTYPE CFontColorSprite::SetWorldViewLH(const D3DXMATRIX* world, const D3DXMATRIX* view)
{
    return g_fontRealSprite->SetWorldViewLH(world, view);
}

// 0x00073e60
HRESULT STDMETHODCALLTYPE CFontColorSprite::Begin(DWORD flags)
{
    return g_fontRealSprite->Begin(flags);
}

// 0x00073e70
HRESULT STDMETHODCALLTYPE CFontColorSprite::Flush()
{
    return g_fontRealSprite->Flush();
}

// 0x00073e80
HRESULT STDMETHODCALLTYPE CFontColorSprite::End()
{
    return g_fontRealSprite->End();
}

// 0x00073e90
HRESULT STDMETHODCALLTYPE CFontColorSprite::OnLostDevice()
{
    return g_fontRealSprite->OnLostDevice();
}

// 0x00073ea0
HRESULT STDMETHODCALLTYPE CFontColorSprite::OnResetDevice()
{
    return g_fontRealSprite->OnResetDevice();
}
