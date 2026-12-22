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
// Not called.
BOOL CDownloadWindow::MsgProc(UINT message, WPARAM wparam, LPARAM lparam)
{
    return FALSE;
}

// 0x0006a1a0
void CDownloadWindow::ResetFonts()
{
    dialog->SetSize(width, height);
    RECT client;
    GetClientRect(g_inputGameWindow, &client);
    int x = client.right / 2 - width / 2;
    int y = client.bottom / 2 - height / 2;
    left = x;
    top = y;
    dialog->SetLocation(x, y);
    contentHeight = height - dialog->GetCaptionHeight();
    FontSize measured = g_deviceFonts->GetLittleTextScreenSize(g_fontMeasureProbe, 0);
    // The list box fills the dialog below the header row.
    list->SetLocation(2, measured.cy + 2);
    list->SetSize(width - 4, contentHeight - measured.cy - 4);
}

// 0x0006a280
void CDownloadWindow::GetRect(RECT* out)
{
    out->left = left;
    out->right = (LONG)(width + (DWORD)out->left);
    out->top = top;
    out->bottom = (LONG)(height + (DWORD)out->top);
}

// 0x0006a2b0
void CDownloadWindow::Show(DWORD fileCount)
{
    totalFiles = fileCount;
    FontSize measured = g_deviceFonts->GetTextScreenSize(g_fontMeasureProbe, 0);
    dialog->SetCaptionText(g_downloadWindowTitle);
    dialog->EnableCaption(true);
    dialog->SetCaptionHeight(measured.cy + 4);
    dialog->EnableKeyboardInput(false);
    dialog->EnableMouseInput(false);
    dialog->SetVisible(true);
    if (list)
    {
        list->SetVisible(true);
        list->SetEnabled(true);
    }
    ResetFonts();
    visible = TRUE;
}

// 0x0006a350
void CDownloadWindow::Draw()
{
    if (!visible)
        return;
    if (dialog)
        dialog->OnRender(10.0f);
    RECT rect;
    GetRect(&rect);
    rect.top = (LONG)((DWORD)rect.top + dialog->GetCaptionHeight() + 3);
    rect.left = (LONG)((DWORD)rect.left + 16);
    // Native signed count is live and unbounded; three columns are initialized by construction.
    for (int column = 0; column < columnCount; column++)
    {
        g_deviceFonts->DrawLittleText(0, columnNames[column], rect, 0x120, 0xffa9c4e4, TRUE);
        rect.left = (LONG)((DWORD)rect.left + (DWORD)columnWidths[column]);
    }
}

// 0x0006a500
void CDownloadWindow::ResetDialogControls(CDXUTDialog* newDialog)
{
    dialog = newDialog;
    if (!newDialog)
        return;
    CDXUTListBoxDL* created = new CDXUTListBoxDL(dialog);
    list = created;
    dialog->AddControl(created);
    list->SetLocation(2, 2);
    list->SetSize((LONG)(width - 4), (LONG)(height - 35));
    list->OnInit();
    list->GetElement(0)->TextureColor.Init(0xc8ffffff, 0xc8808080, 0);
    list->SetEnabled(false);
    list->SetVisible(false);
    created = list;
    created->SetColumnCount(2);
    created = list;
    created->SetColumnWidth(0, columnWidths[0]);
    created = list;
    created->SetColumnWidth(1, columnWidths[1]);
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
    int count = GetRecordCount();
    for (int i = 0; i < count; i++)
    {
        DownloadRecord* record = GetRecord(i);
        if (record)
        {
            free(record);
            RemoveRecord(i);
        }
    }
    list->RemoveAllItems();
}

// 0x0006a720
void CDownloadWindow::UpdateRecord(BYTE type, DWORD id, BYTE status, DWORD downloaded, DWORD total, int error, const char* detail)
{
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
        list->AddItem(text, (void*)0xffffffff, -1);
        record->row = GetRecordCount();
        AddRecord(record);
        _snprintf(text, 64, g_downloadIdFormat, id);
        list->SetSubItemText(record->row, 0, text);
        list->SelectItem(record->row);
        list->GetItem(record->row)->flag = true;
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
    bytesSinceUpdate += delta;
    if ((LONG)(RakNet::GetTime() - speedTime) > 1000)
    {
        speedTime = RakNet::GetTime();
        DWORD bytes = bytesSinceUpdate;
        kilobytesPerSecond = 0;
        if (bytes > 0)
        {
            kilobytesPerSecond = (float)bytes * 0.0009765625f;
        }
        bytesSinceUpdate = 0;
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
        completedFiles++;
        _snprintf(text, 64, g_downloadCompleteFormat, (double)percentage);
    }
    // Other native statuses leave the previous or untouched local text in place.
    list->SetSubItemText(record->row, 1, text);
    if (totalFiles > 0)
    {
        char title[65];
        _snprintf(title, 64, g_downloadCaptionFormat, completedFiles, totalFiles, (double)kilobytesPerSecond);
        dialog->SetCaptionText(title);
    }
}

// 0x0006aa10
CDownloadWindow::CDownloadWindow(IDirect3DDevice9* device)
{
    this->device = device;
    dialog = 0;
    visible = FALSE;
    width = 640;
    height = 300;
    unusedWidth = 210;
    unusedHeight = 30;
    columnCount = 3;
    strcpy(columnNames[0], "Type");
    strcpy(columnNames[1], "ID");
    strcpy(columnNames[2], "Progress");
    columnWidths[0] = 180;
    columnWidths[1] = 220;
    completedFiles = 0;
    totalFiles = -1;
    DWORD started = RakNet::GetTime();
    kilobytesPerSecond = 0;
    bytesSinceUpdate = 0;
    speedTime = started;
}

// 0x0006ab10
void CDownloadWindow::Hide()
{
    dialog->SetVisible(false);
    visible = FALSE;
    ClearRecords();
    completedFiles = 0;
    totalFiles = -1;
}
