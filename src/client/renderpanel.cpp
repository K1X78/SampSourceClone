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
// 0x000ea734
extern __declspec(selectany) const char g_renderPanelTitle[10] = "Transform";
// 0x00071660
CRenderPanel::CRenderPanel(IDirect3DDevice9* device)
{
    this->device = device;
    dialog = 0;
    visible = FALSE;
    width = 280;
    height = 150;
    sliderWidth = 210;
    sliderHeight = 30;
    sliderSpacing = 38;
}

// 0x000716a0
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
// 0x00071810
// Not called.
BOOL CRenderPanel::MsgProc(UINT message, WPARAM wparam, LPARAM lparam)
{
    return FALSE;
}

// 0x00071820
void CRenderPanel::UpdateLayout()
{
    int panelHeight = height;
    dialog->SetSize(width, panelHeight);
    RECT rect;
    GetClientRect(g_inputGameWindow, &rect);
    x = rect.right - width - 5;
    y = rect.bottom - height - 10;
    dialog->SetLocation(x, y);
}
// 0x00071880
void CRenderPanel::GetRect(RECT* out)
{
    out->left = x;
    out->right = width + out->left;
    out->top = y;
    out->bottom = height + out->top;
}
// 0x000718b0
void CRenderPanel::Show()
{
    FontSize measured = g_deviceFonts->GetTextScreenSize(g_fontMeasureProbe, 0);
    dialog->SetCaptionText(g_renderPanelTitle);
    dialog->EnableCaption(true);
    dialog->SetCaptionHeight(measured.cy + 4);
    dialog->SetVisible(true);
    UpdateLayout();
    visible = TRUE;
}
// 0x00071920
void CRenderPanel::Hide()
{
    dialog->SetVisible(false);
    visible = FALSE;
}
// 0x00071930
void CRenderPanel::ProcessControls()
{
    if (!dialog)
        return;
    int value = dialog->GetSlider(30)->GetValue();
    if (value)
        g_deviceObjectEdit->ApplyChanges(0, value * g_objectPoolSecondsPerTick);
    value = dialog->GetSlider(32)->GetValue();
    if (value)
        g_deviceObjectEdit->ApplyChanges(1, value * g_objectPoolSecondsPerTick);
    value = dialog->GetSlider(34)->GetValue();
    if (value)
        g_deviceObjectEdit->ApplyChanges(2, value * g_objectPoolSecondsPerTick);
}
// 0x000719e0
void CRenderPanel::DrawLabels()
{
    CObjectEdit* editor = g_deviceObjectEdit;
    ID3DXFont* font = editor->smallFont;
    if (!font)
        return;
    RECT rect;
    rect.left = x + 25;
    rect.top = y + dialog->GetCaptionHeight() + 30;
    rect.right = rect.left + 1;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, editor->GetRenderChar(0), 1, &rect, 0x105, 0xff9999cc);
    rect.top += sliderSpacing;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, g_deviceObjectEdit->GetRenderChar(1), 1, &rect, 0x105, 0xffcc9999);
    rect.top += sliderSpacing;
    rect.bottom = rect.top + 1;
    font->DrawTextA(0, g_deviceObjectEdit->GetRenderChar(2), 1, &rect, 0x105, 0xff99cc99);
}
// 0x00071ac0
void CRenderPanel::Draw()
{
    if (!visible)
        return;
    ProcessControls();
    if (dialog)
        dialog->OnRender(10.0f);
    DrawLabels();
}
