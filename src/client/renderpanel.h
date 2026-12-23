#ifndef SAMP_RENDER_PANEL_H
#define SAMP_RENDER_PANEL_H
#include <windows.h>
struct IDirect3DDevice9;
class CDXUTDialog;
#pragma pack(push, 1)
class CRenderPanel
{
public:
    IDirect3DDevice9* device;
    int x;
    int y;
    int width;
    int height;
    int sliderWidth;
    int sliderHeight;
    int sliderSpacing;
    CDXUTDialog* dialog;
    BOOL visible;
    CRenderPanel(IDirect3DDevice9* device);
    // 0x00061300
    BOOL IsVisible() { return visible; }
    void ResetDialogControls(CDXUTDialog* pDialog);
    BOOL MsgProc(UINT message, WPARAM wparam, LPARAM lparam);
    // Descriptive helper names established from native behavior.
    void UpdateLayout();
    void GetRect(RECT* out);
    void Show();
    void Hide();
    void ProcessControls();
    void DrawLabels();
    void Draw();
};
#pragma pack(pop)
typedef char NativeRenderPanelExtent[(sizeof(CRenderPanel) == 0x28) ? 1 : -1];
extern const char g_renderPanelTitle[10];
#endif
