#include "renderpanel.h"
#include "fontrender.h"
#include "game/gta_globals.h"
#include "gui.h"
#include "net/objectpool.h"
#include "objectedit.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x0011c75c
extern __declspec(selectany) const char g_renderPanelTitle[10] = "Transform";
// 0x00071100
CRenderPanel::CRenderPanel(IDirect3DDevice9* device)
{
    this->device = device;
    dialog = 0;
    visible = 0;
    width = 280;
    height = 150;
    sliderWidth = 210;
    sliderHeight = 30;
    sliderSpacing = 38;
}

// 0x00071140
void CRenderPanel::ResetDialogControls(CDXUTDialog* pDialog)
{
    dialog = pDialog;
    if (!pDialog)
        return;
    pDialog->AddSlider(30, 50, 10, sliderWidth, sliderHeight, -100, 100, 0, false, 0);
    dialog->GetSlider(30)->SetButtonColor(D3DXCOLOR(0xff9999cc));
    int secondY = sliderSpacing + 10;
    dialog->AddSlider(32, 50, secondY, sliderWidth, sliderHeight, -100, 100, 0, false, 0);
    dialog->GetSlider(32)->SetButtonColor(D3DXCOLOR(0xffcc9999));
    dialog->AddSlider(34, 50, sliderSpacing + secondY, sliderWidth, sliderHeight, -100, 100, 0, false, 0);
    dialog->GetSlider(34)->SetButtonColor(D3DXCOLOR(0xff99cc99));
}
// 0x000712b0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int __stdcall OfficialUnused_000712b0(int, int, int)
{
    return 0;
}

// 0x000712c0
void CRenderPanel::UpdateLayout()
{
    int panelHeight = height;
    BYTE* target = (BYTE*)dialog;
    *(int*)(target + 0x11e) = width;
    *(int*)(target + 0x122) = panelHeight;
    RECT rect;
    GetClientRect(g_inputGameWindow, &rect);
    x = rect.right - width - 5;
    y = rect.bottom - height - 10;
    ((CDXUTDialog*)dialog)->SetLocation(x, y);
}
// 0x00071320
void CRenderPanel::GetRect(RECT* out)
{
    out->left = x;
    out->right = width + out->left;
    out->top = y;
    out->bottom = height + out->top;
}
// 0x00071350
void CRenderPanel::Show()
{
    FontSize measured = g_deviceFonts->GetTextScreenSize(g_fontMeasureProbe, 0);
    BYTE* target = (BYTE*)dialog;
    strcpy((char*)target + 0x16, g_renderPanelTitle);
    ((BYTE*)dialog)[0x14] = 1;
    *(DWORD*)((BYTE*)dialog + 0x126) = (DWORD)measured.cy + 4;
    ((BYTE*)dialog)[0x13] = 1;
    UpdateLayout();
    visible = 1;
}
// 0x000713c0
void CRenderPanel::Hide()
{
    ((BYTE*)dialog)[0x13] = 0;
    visible = 0;
}
// 0x000713d0
void CRenderPanel::ProcessControls()
{
    if (!dialog)
        return;
    int value = dialog->GetSlider(30)->GetValue();
    if (value)
        ((CObjectEdit*)g_deviceObjectEdit)->ApplyChanges(0, value * g_objectPoolSecondsPerTick);
    value = dialog->GetSlider(32)->GetValue();
    if (value)
        ((CObjectEdit*)g_deviceObjectEdit)->ApplyChanges(1, value * g_objectPoolSecondsPerTick);
    value = dialog->GetSlider(34)->GetValue();
    if (value)
        ((CObjectEdit*)g_deviceObjectEdit)->ApplyChanges(2, value * g_objectPoolSecondsPerTick);
}
// 0x00071480
void CRenderPanel::DrawLabels()
{
    CObjectEdit* editor = (CObjectEdit*)g_deviceObjectEdit;
    ID3DXFont* font = editor->smallFont;
    if (!font)
        return;
    RECT rect;
    rect.left = x + 25;
    rect.top = y + *(int*)((BYTE*)dialog + 0x126) + 30;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, editor->GetRenderChar(0), 1, &rect, 0x105, 0xff9999cc);
    rect.top += sliderSpacing;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, ((CObjectEdit*)g_deviceObjectEdit)->GetRenderChar(1), 1, &rect, 0x105, 0xffcc9999);
    rect.top += sliderSpacing;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, ((CObjectEdit*)g_deviceObjectEdit)->GetRenderChar(2), 1, &rect, 0x105, 0xff99cc99);
}
// 0x00071560
void CRenderPanel::Draw()
{
    if (!visible)
        return;
    ProcessControls();
    if (dialog)
        dialog->OnRender(10.0f);
    DrawLabels();
}
