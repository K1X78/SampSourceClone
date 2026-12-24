#include "dialog.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "chatwindow.h"
#include "cmdwindow.h"
#include "config.h"
#include "game/game.h"
#include "game/hooks.h"
#include "game/scripting.h"
#include "gui.h"
#include "main.h"
#include "text_util.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <DXUTmisc.h>
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

// 0x0006f480
CDialog::CDialog(IDirect3DDevice9* device)
{
    this->device = device;
    dialog = 0;
    active = FALSE;
    text = 0;
    id = 0;
    type = 0;
    width = 600;
    height = 300;
    buttonWidth = 100;
    buttonHeight = 30;
    DWORD* titles = (DWORD*)columnTitles;
    for (int i = 0; i < sizeof(columnTitles) / 4; i++)
        titles[i] = 0;
}

// 0x0006f4d0
bool CDialog::MsgProc(UINT message, WPARAM wparam, LPARAM lparam)
{
    return CDXUTIMEEditBox::StaticMsgProc(message, wparam, lparam) != false;
}

// 0x0006f4f0
bool CDialog::IsInputHidden()
{
    if (input)
        return ChatImeActive();
    return false;
}

// 0x000ea2dc
extern __declspec(selectany) const float g_dialogNegativeLineScale = -1.5f;
// 0x000e6400
extern __declspec(selectany) const float g_dialogLineScale = 1.5f;

// 0x0006f6b0
RECT* CDialog::GetRect(RECT* rect)
{
    int left = x;
    rect->left = left;
    rect->right = width + left;
    int top = y;
    rect->top = top;
    rect->bottom = height + top;
    return rect;
}

// 0x0006f6e0
int CDialog::GetTextWidth(const char* value)
{
    ID3DXFont* font = dialog->GetFont(1)->pFont;
    RECT rect = {0, 0, 0, 0};
    char buffer[257];
    if (value && strlen(value) && font)
    {
        memset(buffer, 0, sizeof(buffer));
        strncpy(buffer, value, 256);
        ChatStripColorTags(buffer);
        font->DrawTextA(0, buffer, -1, &rect, 0x540, 0xffffffff);
        return rect.right - rect.left;
    }
    return -1;
}

// 0x0006f7a0
int CDialog::GetFontHeight()
{
    return dialog->GetFont(1)->nHeight;
}

// Descriptive recovery name; the delimiter is returned without consumption.
// 0x0006f7c0
const char* CDialog::CopyColumn(const char* value, char* output, int limit)
{
    while (*value == '\t')
        ++value;
    int copied = 0;
    while (*value && copied < limit && *value != '\n' && *value != '\t')
    {
        output[copied] = *value;
        ++copied;
        ++value;
    }
    output[copied] = 0;
    if (!*value || *value == '\n')
        return 0;
    return value;
}

// Descriptive recovery name; a newline is returned without consumption.
// 0x0006f820
const char* CDialog::CopyLine(const char* value, char* output, int limit)
{
    int copied = 0;
    while (*value && copied < limit && *value != '\n')
    {
        output[copied] = *value;
        ++copied;
        ++value;
    }
    output[copied] = 0;
    return *value ? value : 0;
}

// 0x0006f860
void CDialog::Hide()
{
    g_pGame->SetCursorMode(0, FALSE);
    dialog->SetVisible(false);
    active = FALSE;
}

// 0x0006f500
void CDialog::Recalc()
{
    if (width < buttonWidth * 2 + 30)
        width = buttonWidth * 2 + 30;
    dialog->SetSize(width, height);
    RECT client;
    GetClientRect(g_inputGameWindow, &client);
    x = client.right / 2 - width / 2;
    y = client.bottom / 2 - height / 2;
    dialog->SetLocation(x, y);
    int contentHeight = height - dialog->GetCaptionHeight();
    CDXUTControl* button;
    if (((CDXUTDialogDL*)dialog)->GetButton(21)->GetVisible())
    {
        button = ((CDXUTDialogDL*)dialog)->GetButton(20);
        button->SetLocation(width / 2 - buttonWidth - 10, contentHeight - buttonHeight - 5);
        button = ((CDXUTDialogDL*)dialog)->GetButton(21);
        button->SetLocation(width / 2 + 10, contentHeight - buttonHeight - 5);
    }
    else
    {
        button = ((CDXUTDialogDL*)dialog)->GetButton(20);
        button->SetLocation(width / 2 - buttonWidth / 2, contentHeight - buttonHeight - 5);
    }
    int editHeight = 14 - (int)(dialog->GetFont(0)->nHeight * g_dialogNegativeLineScale);
    input->SetSize(width - 10, editHeight);
    int editFontOffset = (int)(dialog->GetFont(0)->nHeight * g_dialogLineScale);
    input->SetLocation(5, contentHeight - editFontOffset - buttonHeight - 24);
}

// 0x0006f890
void CDialog::Draw()
{
    if (!active || g_pInput->GetEnabledState() || g_deviceScoreboard->enabled)
        return;
    g_pGame->SetCursorMode(2, FALSE);
    if (!dialog)
        return;
    dialog->OnRender(10.0f);
    RECT rect;
    GetRect(&rect);
    if (text && (type == 1 || type == 0 || type == 3))
    {
        rect.left += 20;
        rect.top += dialog->GetCaptionHeight() + 5;
        g_deviceFonts->DrawLittleText(0, text, rect, 0x140, 0xffa9c4e4, TRUE);
        return;
    }
    if (type == 5)
    {
        rect.top += dialog->GetCaptionHeight() + 3;
        int left = rect.left + 16;
        for (int i = 0; i < columnCount; ++i)
        {
            rect.left = left;
            g_deviceFonts->DrawLittleText(0, columnTitles[i], rect, 0x120, 0xffa9c4e4, TRUE);
            left += columnWidths[i];
        }
    }
}

// 0x0006fa20
void CDialog::ResetDialogControls(CDXUTDialog* parent)
{
    dialog = parent;
    if (!parent)
        return;
    list = new CDXUTListBoxDL(dialog);
    dialog->AddControl((CDXUTControl*)list);
    ((CDXUTControl*)list)->SetLocation(10, 10);
    ((CDXUTControl*)list)->SetSize(width, height - 100);
    ((CDXUTControl*)list)->OnInit();
    ((CDXUTControl*)list)->GetElement(0)->TextureColor.Init(0xc8ffffff, 0xc8808080, 0);
    list->SetColumnCount(0);
    ((CDXUTControl*)list)->SetEnabled(false);
    ((CDXUTControl*)list)->SetVisible(false);
    ((CDXUTDialogDL*)dialog)->AddButton(20, "BUTTON1", 10, 5, buttonWidth, buttonHeight, 0, false, 0);
    ((CDXUTDialogDL*)dialog)->AddButton(21, "BUTTON2", 110, 5, buttonWidth, buttonHeight, 0, false, 0);
    dialog->AddIMEEditBox(19, g_pedEmptyDanceAnimation, 10, 175, 570, 40, true, &input);
    if (g_pConfig->GetIntValue("ime"))
    {
        CDXUTIMEEditBox::EnableImeSystem(true);
        CDXUTIMEEditBox::StaticOnCreateDevice();
    }
    input->GetElement(0)->TextureColor.Init(0xf0050505, 0xc8808080, 0);
    input->SetTextColor(0xffffffff);
    input->SetCaretColor(0xff969696);
    input->SetSelectedBackColor(0xffb92228);
    input->SetSelectedTextColor(0xff0a0a0f);
    input->SetEnabled(false);
    input->SetVisible(false);
}

// The line and the cell that PopulateList and PopulateTable are reading.
__declspec(selectany) char g_dialogLine[257];
__declspec(selectany) char g_dialogCell[129];

// 0x0006fbf0
BOOL CDialog::PopulateList(const char* value, SIZE* size)
{
    list->RemoveAllItems();
    list->SetColumnCount(0);
    const char* cursor = value;
    int row = 0, widest = 0, totalHeight = 0;
    while (cursor && *cursor)
    {
        memset(g_dialogLine, 0, sizeof(g_dialogLine));
        cursor = CopyLine(cursor, g_dialogLine, 256);
        if (strlen(g_dialogLine))
        {
            int measured = GetTextWidth(g_dialogLine);
            if (measured > widest)
                widest = measured;
            totalHeight += GetFontHeight();
            list->AddItem(g_dialogLine, (void*)row, -1);
            ++row;
        }
        if (!cursor)
            break;
        if (*cursor == '\n')
            ++cursor;
    }
    if (size)
    {
        size->cx = widest + 20;
        size->cy = totalHeight;
    }
    return TRUE;
}

// 0x0006fce0
int CDialog::PopulateTable(const char* value, SIZE* size, BOOL header)
{
    list->RemoveAllItems();
    list->SetColumnCount(0);
    int widths[4];
    int columns = 0;
    int totalHeight = 0;
    widths[3] = 0; widths[0] = 0; widths[1] = 0; widths[2] = 0;
    const char* cursor = value;
    memset(g_dialogLine, 0, sizeof(g_dialogLine));
    if ((BYTE)header)
        cursor = CopyLine(value, g_dialogLine, 256);
    else
        CopyLine(value, g_dialogLine, 256);
    if (strlen(g_dialogLine))
    {
        const char* column = g_dialogLine;
        do
        {
            if (columns >= 4)
                break;
            memset(g_dialogCell, 0, sizeof(g_dialogCell));
            column = CopyColumn(column, g_dialogCell, 128);
            memset(columnTitles[columns], 0, 129);
            if ((BYTE)header)
            {
                strncpy(columnTitles[columns], g_dialogCell, 128);
                int measured = GetTextWidth(g_dialogCell);
                if (measured > widths[columns])
                    widths[columns] = measured;
            }
            ++columns;
        }
        while (column);
        columnCount = columns;
        list->SetColumnCount(columns - 1);
        int row = 0;
        while (cursor && *cursor)
        {
            memset(g_dialogLine, 0, 256);
            cursor = CopyLine(cursor, g_dialogLine, 256);
            bool added = false;
            if (strlen(g_dialogLine))
            {
                int col = 0;
                column = g_dialogLine;
                do
                {
                    if (col > columnCount)
                        break;
                    memset(g_dialogCell, 0, sizeof(g_dialogCell));
                    column = CopyColumn(column, g_dialogCell, 128);
                    int measured = GetTextWidth(g_dialogCell);
                    // col can reach columnCount (4): as in samp.dll, widths[4] then
                    // reads past the array.
                    if (measured > widths[col])
                        widths[col] = measured;
                    if (col == 0)
                    {
                        list->AddItem(g_dialogCell, (void*)row, -1);
                        added = true;
                        totalHeight += GetFontHeight();
                    }
                    else
                        list->SetSubItemText(row, col - 1, g_dialogCell);
                    ++col;
                }
                while (column);
            }
            if (added)
                ++row;
            if (!cursor)
                break;
            if (*cursor == '\n')
                ++cursor;
        }
        for (int i = 0; i < 3; i++)
        {
            list->SetColumnWidth(i, widths[i] + 20);
            columnWidths[i] = widths[i] + 20;
        }
        SIZE result;
        result.cx = widths[0] + widths[1] + widths[2] + widths[3] + 80;
        result.cy = totalHeight;
        if (size)
            *size = result;
        return 1;
    }
    return -1;
}

// 0x0006ffb0
void CDialog::Show(int requestId, int style, const char* caption, const char* value, const char* firstButton, const char* secondButton, BOOL remote)
{
    if (requestId < 0)
    {
        if (active)
            Hide();
        return;
    }
    if (g_pInput && g_pInput->GetEnabledState())
        g_pInput->Close();
    id = requestId;
    type = style;
    serverSide = remote;
    memset(title, 0, sizeof(title));
    strncpy(title, caption, 64);
    if (text)
        free(text);
    text = (char*)calloc(1, strlen(value) + 64);
    strcpy(text, value);
    textSize = g_deviceFonts->GetLittleTextScreenSize(text, 0x40);
    if (strlen(caption))
    {
        FontSize titleSize = g_deviceFonts->GetTextScreenSize(g_fontMeasureProbe, 0);
        dialog->SetCaptionText(caption);
        dialog->EnableCaption(true);
        dialog->SetCaptionHeight(titleSize.cy + 4);
    }
    SIZE size = {0, 0};
    switch (type)
    {
        case 0:
            width = textWidth + 40;
            height = dialog->GetCaptionHeight() + textHeight + buttonHeight + 25;
            input->SetVisible(false);
            input->SetEnabled(false);
            list->SetVisible(false);
            list->SetEnabled(false);
            break;
        case 1:
        {
            width = textWidth + 40;
            int captionHeight = dialog->GetCaptionHeight();
            height = (int)(dialog->GetFont(1)->nHeight * 1.6f + 14.0f) + textHeight + buttonHeight + captionHeight + 25;
            input->SetVisible(true);
            input->SetEnabled(true);
            input->SetPasswordMode(false);
            input->SetText("", false);
            list->SetVisible(false);
            list->SetEnabled(false);
            break;
        }
        case 3:
        {
            width = textWidth + 40;
            int captionHeight = dialog->GetCaptionHeight();
            height = (int)(dialog->GetFont(1)->nHeight * 1.6f + 14.0f) + textHeight + buttonHeight + captionHeight + 25;
            input->SetVisible(true);
            input->SetEnabled(true);
            input->SetPasswordMode(true);
            input->SetText("", false);
            list->SetVisible(false);
            list->SetEnabled(false);
            break;
        }
        case 2:
        {
            PopulateList(text, &size);
            width = size.cx + 40;
            if (width < 400)
                width = 400;
            if (width > 800)
                width = 800;
            if (width < buttonWidth * 2 + 30)
                width = buttonWidth * 2 + 30;
            int listHeight = size.cy + list->GetBorder() * 2;
            if (listHeight < 200)
                listHeight = 200;
            else if (listHeight > 400)
                listHeight = 400;
            height = dialog->GetCaptionHeight() + buttonHeight + listHeight + 15;
            list->SetLocation(5, 5);
            list->SetSize(width - 10, listHeight);
            input->SetVisible(false);
            input->SetEnabled(false);
            list->SetVisible(true);
            list->SetEnabled(true);
            list->UpdateRects();
            break;
        }
        case 4:
        {
            PopulateTable(text, &size, false);
            width = size.cx + 40;
            if (width < 400)
            {
                width = 400;
                int columns = list->GetColumnCount();
                if (columns > 0)
                {
                    int i = 0;
                    int extra = (width - 40 - size.cx) / columns;
                    for (; i != list->GetColumnCount(); i++)
                    {
                        int columnWidth = list->GetColumnWidth(i);
                        columnWidth += extra;
                        columnWidths[i] += extra;
                        list->SetColumnWidth(i, columnWidth);
                    }
                }
            }
            if (width < buttonWidth * 2 + 30)
                width = buttonWidth * 2 + 30;
            int listHeight = size.cy + list->GetBorder() * 2;
            if (listHeight < 200)
                listHeight = 200;
            else if (listHeight > 400)
                listHeight = 400;
            height = dialog->GetCaptionHeight() + buttonHeight + listHeight + 15;
            list->SetLocation(5, 5);
            list->SetSize(width - 10, listHeight);
            input->SetVisible(false);
            input->SetEnabled(false);
            list->SetVisible(true);
            list->SetEnabled(true);
            list->UpdateRects();
            break;
        }
        case 5:
        {
            PopulateTable(text, &size, true);
            width = size.cx + 40;
            if (width < 400)
            {
                width = 400;
                int columns = list->GetColumnCount();
                if (columns > 0)
                {
                    int i = 0;
                    int extra = (width - 40 - size.cx) / columns;
                    for (; i != list->GetColumnCount(); i++)
                    {
                        int columnWidth = list->GetColumnWidth(i);
                        columnWidth += extra;
                        columnWidths[i] += extra;
                        list->SetColumnWidth(i, columnWidth);
                    }
                }
            }
            if (width < buttonWidth * 2 + 30)
                width = buttonWidth * 2 + 30;
            int listHeight = size.cy + list->GetBorder() * 2;
            if (listHeight < 200)
                listHeight = 200;
            else if (listHeight > 400)
                listHeight = 400;
            FontSize headerSize = g_deviceFonts->GetLittleTextScreenSize(g_fontMeasureProbe, 0);
            height = dialog->GetCaptionHeight() + buttonHeight + headerSize.cy + listHeight + 15;
            list->SetLocation(5, headerSize.cy + 5);
            list->SetSize(width - 10, listHeight);
            input->SetVisible(false);
            input->SetEnabled(false);
            list->SetVisible(true);
            list->SetEnabled(true);
            list->UpdateRects();
            break;
        }
    }
    if (strlen(secondButton))
    {
        ((CDXUTStaticDL*)((CDXUTDialogDL*)dialog)->GetButton(20))->SetText(firstButton);
        ((CDXUTStaticDL*)((CDXUTDialogDL*)dialog)->GetButton(21))->SetText(secondButton);
        ((CDXUTDialogDL*)dialog)->GetButton(21)->SetVisible(true);
    }
    else
    {
        ((CDXUTStaticDL*)((CDXUTDialogDL*)dialog)->GetButton(20))->SetText(firstButton);
        ((CDXUTStaticDL*)((CDXUTDialogDL*)dialog)->GetButton(21))->SetText("");
        ((CDXUTDialogDL*)dialog)->GetButton(21)->SetVisible(false);
    }
    dialog->SetVisible(true);
    if (type == 1 || type == 3)
        dialog->RequestFocus(input);
    if (type == 2 || type == 4 || type == 5)
    {
        dialog->RequestFocus(list);
        list->SelectItem(0);
    }
    Recalc();
    active = TRUE;
}

// 0x000ea320
extern __declspec(selectany) const int g_dialogResponseRpcId = 62;

// 0x00070630
void CDialog::Close(char response)
{
    if (!active)
        return;
    WORD dialogId = (WORD)id;
    int selection = -1;
    char reply[129];
    memset(reply, 0, sizeof(reply));
    BYTE length = 0;
    if (type == 2 || type == 4 || type == 5)
    {
        selection = list->GetSelectedIndex(-1);
        DXUTListBoxItemDL* item = list->GetSelectedItem();
        if (item)
            strncpy(reply, item->text, 128);
        ChatStripColorTags(reply);
        length = (BYTE)strlen(reply);
    }
    else if (type == 1 || type == 3)
    {
        strncpy(reply, input->GetText(), 128);
        length = (BYTE)strlen(reply);
    }
    if (serverSide)
    {
        RakNet::BitStream stream;
        stream.Write(dialogId);
        BYTE button = (BYTE)response;
        stream.Write(button);
        stream.Write((short)selection);
        stream.Write(length);
        if (length)
            stream.Write(reply, length);
        g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_dialogResponseRpcId), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    }
    Hide();
}

typedef char DialogRpcEnums[(HIGH_PRIORITY == 1 && RELIABLE_ORDERED == 9) ? 1 : -1];

// Bar corners and character widths for nametag3d.cpp.
__declspec(align(4)) BYTE nameTag3dData[448] = {
    0x9A, 0x99, 0x99, 0xBE, 0x8F, 0xC2, 0xF5, 0xBC, 0x6F, 0x12, 0x03, 0xBB, 0x00, 0x00, 0x00, 0xFF,
    0x9A, 0x99, 0x99, 0xBE, 0x8F, 0xC2, 0xF5, 0x3C, 0x6F, 0x12, 0x03, 0xBB, 0x00, 0x00, 0x00, 0xFF,
    0x9A, 0x99, 0x99, 0x3E, 0x8F, 0xC2, 0xF5, 0x3C, 0x6F, 0x12, 0x03, 0xBB, 0x00, 0x00, 0x00, 0xFF,
    0x9A, 0x99, 0x99, 0x3E, 0x8F, 0xC2, 0xF5, 0xBC, 0x6F, 0x12, 0x03, 0xBB, 0x00, 0x00, 0x00, 0xFF,
    0xE1, 0x7A, 0x94, 0xBE, 0x0A, 0xD7, 0xA3, 0xBC, 0x6F, 0x12, 0x83, 0xBA, 0x1E, 0x15, 0x7D, 0xFF,
    0xE1, 0x7A, 0x94, 0xBE, 0x0A, 0xD7, 0xA3, 0x3C, 0x6F, 0x12, 0x83, 0xBA, 0x1E, 0x15, 0x7D, 0xFF,
    0xE1, 0x7A, 0x94, 0x3E, 0x0A, 0xD7, 0xA3, 0x3C, 0x6F, 0x12, 0x83, 0xBA, 0x1E, 0x15, 0x7D, 0xFF,
    0xE1, 0x7A, 0x94, 0x3E, 0x0A, 0xD7, 0xA3, 0xBC, 0x6F, 0x12, 0x83, 0xBA, 0x1E, 0x15, 0x7D, 0xFF,
    0xE1, 0x7A, 0x94, 0xBE, 0x0A, 0xD7, 0xA3, 0xBC, 0x00, 0x00, 0x00, 0x00, 0x28, 0x22, 0xC3, 0xFF,
    0xE1, 0x7A, 0x94, 0xBE, 0x0A, 0xD7, 0xA3, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x28, 0x22, 0xC3, 0xFF,
    0xE1, 0x7A, 0x94, 0x3E, 0x0A, 0xD7, 0xA3, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x28, 0x22, 0xC3, 0xFF,
    0xE1, 0x7A, 0x94, 0x3E, 0x0A, 0xD7, 0xA3, 0xBC, 0x00, 0x00, 0x00, 0x00, 0x28, 0x22, 0xC3, 0xFF,
    0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x58, 0x00, 0x15, 0x15, 0x00, 0x15, 0x15,
    0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15, 0x15,
    0x07, 0x08, 0x0A, 0x11, 0x0D, 0x17, 0x0F, 0x06, 0x0A, 0x0A, 0x0D, 0x11, 0x08, 0x0A, 0x08, 0x0A,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0A, 0x0A, 0x11, 0x11, 0x11, 0x0B,
    0x15, 0x0E, 0x0E, 0x0F, 0x10, 0x0D, 0x0C, 0x10, 0x10, 0x08, 0x0A, 0x0F, 0x0C, 0x12, 0x10, 0x11,
    0x0D, 0x11, 0x0F, 0x0E, 0x0D, 0x0F, 0x0E, 0x15, 0x0E, 0x0D, 0x0E, 0x0A, 0x0A, 0x0A, 0x11, 0x0D,
    0x0D, 0x0D, 0x0D, 0x0B, 0x0D, 0x0D, 0x07, 0x0D, 0x0D, 0x06, 0x07, 0x0C, 0x06, 0x14, 0x0D, 0x0D,
    0x0D, 0x0D, 0x09, 0x0B, 0x08, 0x0D, 0x0C, 0x11, 0x0C, 0x0C, 0x0B, 0x0D, 0x0A, 0x0D, 0x11, 0x15,
    0x0D, 0x15, 0x06, 0x0D, 0x0A, 0x11, 0x0D, 0x0D, 0x0D, 0x20, 0x0E, 0x0A, 0x16, 0x15, 0x0E, 0x15,
    0x15, 0x06, 0x06, 0x0A, 0x0A, 0x0B, 0x0D, 0x15, 0x0D, 0x15, 0x0B, 0x0A, 0x15, 0x15, 0x0B, 0x0D,
    0x07, 0x08, 0x0D, 0x0D, 0x0D, 0x0D, 0x0A, 0x0D, 0x0D, 0x15, 0x0B, 0x0E, 0x11, 0x0A, 0x15, 0x0D,
    0x0B, 0x11, 0x0B, 0x0B, 0x0D, 0x0D, 0x0D, 0x08, 0x0D, 0x0B, 0x0B, 0x0E, 0x15, 0x15, 0x15, 0x0B,
    0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x0E, 0x14, 0x0F, 0x0D, 0x0D, 0x0D, 0x0D, 0x08, 0x08, 0x08, 0x08,
    0x10, 0x10, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0F, 0x0F, 0x0F, 0x0F, 0x0D, 0x0D, 0x0D,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x14, 0x0B, 0x0D, 0x0D, 0x0D, 0x0D, 0x06, 0x06, 0x06, 0x06,
    0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x11, 0x0D, 0x0D, 0x0D, 0x0D, 0x0D, 0x0C, 0x0D, 0x0C
};

