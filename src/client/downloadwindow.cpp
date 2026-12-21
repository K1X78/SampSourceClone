#include "downloadwindow.h"
#include "GetTime.h"
#include <DXUTgui.h>
#include "fontrender.h"
#include "game/gta_globals.h"
#include "gui.h"
#include <string.h>
// 0x0011c37c
extern __declspec(selectany) const char g_downloadWindowTitle[18] = "Updating models..";
#include "game/vehicle.h"
#include "objectedit.h"
#include <stdio.h>
#include <stdlib.h>
// 0x0011c414
extern __declspec(selectany) const char g_downloadModel[6] = "Model";
// 0x0011c40c
extern __declspec(selectany) const char g_downloadTexture[8] = "Texture";
// 0x0011c404
extern __declspec(selectany) const char g_downloadIdFormat[5] = "0x%X";
// 0x0011c400
extern __declspec(selectany) const char g_downloadZeroFormat[4] = "0%%";
// 0x0011c3f8
extern __declspec(selectany) const char g_downloadPercentFormat[7] = "%.0f%%";
// 0x0011c3e0
extern __declspec(selectany) const char g_downloadDetailFormat[21] = "{CC8888}(%d) %.16s..";
// 0x0011c3c8
extern __declspec(selectany) const char g_downloadErrorFormat[24] = "{CC8888}Error(%d) %d/%d";
// 0x0011c3b8
extern __declspec(selectany) const char g_downloadCompleteFormat[15] = "{77AA77}%.0f%%";
// 0x0011c390
extern __declspec(selectany) const char g_downloadCaptionFormat[38] = "Updating models.. [%d/%d] (%.2f KB/s)";
// 0x0011b918
extern __declspec(selectany) const float g_downloadKilobytesPerByte = 0.0009765625f;

// 0x0006a190
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int __stdcall OfficialUnused_0006a190(int, int, int)
{
    return 0;
}

// 0x0006a1a0
void CDownloadWindow::ResetFonts()
{
    DWORD* state = (DWORD*)((BYTE*)this);
    ((CDXUTDialog*)state[10])->SetSize(state[5], state[6]);
    RECT client;
    GetClientRect(g_inputGameWindow, &client);
    int x = client.right / 2 - (int)state[5] / 2;
    int y = client.bottom / 2 - (int)state[6] / 2;
    state[3] = x;
    state[4] = y;
    ((CDXUTDialog*)state[10])->SetLocation(x, y);
    state[9] = state[6] - ((CDXUTDialog*)state[10])->GetCaptionHeight();
    FontSize measured = g_deviceFonts->GetLittleTextScreenSize(g_fontMeasureProbe, 0);
    // The list box fills the dialog below the header row.
    DWORD* layout = state;
    ((CDXUTControl*)layout[11])->SetLocation(2, measured.cy + 2);
    ((CDXUTControl*)layout[11])->SetSize(layout[5] - 4, layout[9] - measured.cy - 4);
}

// 0x0006a280
void CDownloadWindow::GetRect(RECT* out)
{
    DWORD* state = (DWORD*)((BYTE*)this);
    out->left = state[3];
    out->right = (LONG)(state[5] + (DWORD)out->left);
    out->top = state[4];
    out->bottom = (LONG)(state[6] + (DWORD)out->top);
}

// 0x0006a2b0
void CDownloadWindow::Show(DWORD mode)
{
    DWORD* state = (DWORD*)((BYTE*)this);
    state[0x94] = mode;
    FontSize measured = g_deviceFonts->GetTextScreenSize(g_fontMeasureProbe, 0);
    ((CDXUTDialog*)state[10])->SetCaptionText(g_downloadWindowTitle);
    ((CDXUTDialog*)state[10])->EnableCaption(true);
    ((CDXUTDialog*)state[10])->SetCaptionHeight(measured.cy + 4);
    ((CDXUTDialog*)state[10])->EnableKeyboardInput(false);
    ((CDXUTDialog*)state[10])->EnableMouseInput(false);
    ((CDXUTDialog*)state[10])->SetVisible(true);
    if (state[11])
    {
        ((CDXUTControl*)state[11])->SetVisible(true);
        ((CDXUTControl*)state[11])->SetEnabled(true);
    }
    ResetFonts();
    state[12] = 1;
}

// 0x0006a350
void CDownloadWindow::Draw()
{
    DWORD* state = (DWORD*)((BYTE*)this);
    if (!state[12])
        return;
    CDXUTDialog* dialog = (CDXUTDialog*)state[10];
    if (dialog)
        dialog->OnRender(10.0f);
    RECT rect;
    GetRect(&rect);
    rect.top = (LONG)((DWORD)rect.top + ((CDXUTDialog*)state[10])->GetCaptionHeight() + 3);
    rect.left = (LONG)((DWORD)rect.left + 16);
    // Native signed count is live and unbounded; three columns are initialized by construction.
    for (int column = 0; column < (LONG)state[13]; column++)
    {
        g_deviceFonts->DrawLittleText(0, (const char*)((BYTE*)this) + 0x38 + column * 129, rect, 0x120, 0xffa9c4e4, TRUE);
        rect.left = (LONG)((DWORD)rect.left + *(DWORD*)(((BYTE*)this) + 0x23c + column * 4));
    }
}

// 0x0006a500
void CDownloadWindow::ResetDialogControls(CDXUTDialog* dialog)
{
    DWORD* state = (DWORD*)((BYTE*)this);
    state[10] = (DWORD)dialog;
    if (!dialog)
        return;
    CDXUTListBoxDL* created = new CDXUTListBoxDL((CDXUTDialog*)state[10]);
    state[11] = (DWORD)created;
    ((CDXUTDialog*)state[10])->AddControl(created);
    ((CDXUTControl*)state[11])->SetLocation(2, 2);
    ((CDXUTControl*)state[11])->SetSize((LONG)(state[5] - 4), (LONG)(state[6] - 35));
    ((CDXUTControl*)state[11])->OnInit();
    ((CDXUTControl*)state[11])->GetElement(0)->TextureColor.Init(0xc8ffffff, 0xc8808080, 0);
    ((CDXUTControl*)state[11])->SetEnabled(false);
    ((CDXUTControl*)state[11])->SetVisible(false);
    created = (CDXUTListBoxDL*)state[11];
    created->SetColumnCount(2);
    created = (CDXUTListBoxDL*)state[11];
    created->SetColumnWidth(0, state[0x8f]);
    created = (CDXUTListBoxDL*)state[11];
    created->SetColumnWidth(1, state[0x90]);
}

// 0x0006a610
int CDownloadWindow::FindRecord(DWORD id)
{
    for (int i = 0; i != GetRecordCount(); i++)
        if (GetRecord(i)->id == id)
            return i;
    return -1;
}

// 0x0006a6e0
void CDownloadWindow::ClearRecords()
{
    DWORD* state = (DWORD*)((BYTE*)this);
    int count = (int)state[1];
    for (int i = 0; i < count; i++)
        if ((DWORD)i < state[1])
        {
            DownloadRecord* record = ((DownloadRecord**)state[0])[i];
            if (record)
            {
                free(record);
                RemoveRecord(i);
            }
        }
    ((CDXUTListBoxDL*)state[11])->RemoveAllItems();
}

// 0x0006a720
void CDownloadWindow::UpdateRecord(BYTE type, DWORD id, BYTE status, DWORD downloaded, DWORD total, int error, const char* detail)
{
    DWORD* state = (DWORD*)((BYTE*)this);
    int index = FindRecord(id);
    DownloadRecord* record;
    DWORD delta;
    BYTE currentStatus = status;
    char text[65];
    if (index == -1)
    {
        record = (DownloadRecord*)calloc(1, 18);
        record->type = type;
        record->id = id;
        record->status = status;
        record->downloaded = downloaded;
        delta = downloaded;
        record->total = total;
        if (type == 1)
            _snprintf(text, 64, g_downloadModel);
        else
            _snprintf(text, 64, g_downloadTexture);
        ((CDXUTListBoxDL*)state[11])->AddItem(text, (void*)0xffffffff, -1);
        record->row = GetRecordCount();
        AddRecord(record);
        _snprintf(text, 64, g_downloadIdFormat, id);
        ((CDXUTListBoxDL*)state[11])->SetSubItemText(record->row, 0, text);
        ((CDXUTListBoxDL*)state[11])->SelectItem(record->row);
        ((CDXUTListBoxDL*)state[11])->GetItem(record->row)->flag = true;
    }
    else
    {
        record = GetRecord(index);
        record->status = status;
        delta = downloaded - record->downloaded;
        record->downloaded = downloaded;
    }
    float percentage = 0.0f;
    if (downloaded > 0 && record->total > 0)
    {
        percentage = (float)downloaded * 100.0f / (float)record->total;
    }
    state[0x96] += delta;
    if ((LONG)(RakNet::GetTime() - state[0x95]) > 1000)
    {
        state[0x95] = RakNet::GetTime();
        DWORD bytes = state[0x96];
        state[0x97] = 0;
        if (bytes > 0)
        {
            *(float*)&state[0x97] = (float)bytes * 0.0009765625f;
        }
        state[0x96] = 0;
    }
    if (currentStatus == 0)
        _snprintf(text, 64, g_downloadZeroFormat);
    else if (currentStatus == 1)
        _snprintf(text, 64, g_downloadPercentFormat, (double)percentage);
    else if (currentStatus == 3)
    {
        if (detail)
            _snprintf(text, 64, g_downloadDetailFormat, error, detail);
        else
            _snprintf(text, 64, g_downloadErrorFormat, error, record->downloaded, record->total);
    }
    else if (currentStatus == 4)
    {
        state[0x93]++;
        _snprintf(text, 64, g_downloadCompleteFormat, (double)percentage);
    }
    // Other native statuses leave the previous or untouched local text in place.
    ((CDXUTListBoxDL*)state[11])->SetSubItemText(record->row, 1, text);
    if ((LONG)state[0x94] > 0)
    {
        char title[65];
        _snprintf(title, 64, g_downloadCaptionFormat, state[0x93], state[0x94], (double)*(float*)&state[0x97]);
        strcpy((char*)state[10] + 0x16, title);
    }
}

// 0x0006aa10
CDownloadWindow::CDownloadWindow(IDirect3DDevice9* device)
{
    DWORD* state = (DWORD*)((BYTE*)this);
    state[2] = (DWORD)device;
    state[10] = 0;
    state[12] = 0;
    state[5] = 640;
    state[6] = 300;
    state[7] = 210;
    state[8] = 30;
    state[13] = 3;
    memcpy(((BYTE*)this) + 0x38, "Type", 5);
    memcpy(((BYTE*)this) + 0xb9, "ID", 3);
    memcpy(((BYTE*)this) + 0x13a, "Progress", 9);
    state[0x8f] = 180;
    state[0x90] = 220;
    state[0x93] = 0;
    state[0x94] = 0xffffffff;
    DWORD started = RakNet::GetTime();
    state[0x97] = 0;
    state[0x96] = 0;
    state[0x95] = started;
}

// 0x0006ab10
void CDownloadWindow::Hide()
{
    DWORD* state = (DWORD*)((BYTE*)this);
    ((BYTE*)state[10])[0x13] = 0;
    state[12] = 0;
    ClearRecords();
    state[0x93] = 0;
    state[0x94] = 0xffffffff;
}
