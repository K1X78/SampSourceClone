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
#include "runutil.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <DXUTmisc.h>
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

// Reconstruction-only access facade for the established control vtable slot4C.
// It adds no fields, virtual methods or standalone native entries.
struct DialogControlAccess : CDXUTControl
{
    using CDXUTControl::UpdateRects;
    using CDXUTControl::m_x;
    using CDXUTControl::m_y;
    using CDXUTControl::m_width;
    using CDXUTControl::m_height;
};

// 0x0006eec0
CDialog::CDialog(IDirect3DDevice9* device)
{
    DWORD* state = (DWORD*)nativeState;
    state[0] = (DWORD)device;
    state[7] = 0;
    state[10] = 0;
    state[13] = 0;
    state[12] = 0;
    state[11] = 0;
    state[3] = 600;
    state[4] = 300;
    state[5] = 100;
    state[6] = 30;
    DWORD* items = (DWORD*)(nativeState + 0x89);
    for (int i = 0; i < 0x81; i++)
        items[i] = 0;
}

// 0x0006ef10
bool CDialog::MsgProc(UINT message, WPARAM wparam, LPARAM lparam)
{
    return CDXUTIMEEditBox::StaticMsgProc(message, wparam, lparam) != false;
}

// 0x0006ef30
bool CDialog::IsInputHidden()
{
    if (*(DWORD*)(nativeState + 0x24))
        return ChatImeActive();
    return false;
}

// 0x0011c304
extern __declspec(selectany) const float g_dialogNegativeLineScale = -1.5f;
// 0x00118490
extern __declspec(selectany) const float g_dialogLineScale = 1.5f;

// 0x0006f0f0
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

// 0x0006f120
int CDialog::GetTextWidth(const char* value)
{
    ID3DXFont* font = dialog->GetFont(1)->pFont;
    RECT rect = {0, 0, 0, 0};
    char buffer[129];
    if (value && strlen(value) && font)
    {
        strcpy(buffer, value);
        ChatStripColorTags(buffer);
        font->DrawTextA(0, buffer, -1, &rect, 0x540, 0xffffffff);
        return rect.right - rect.left;
    }
    return -1;
}

// 0x0006f1e0
int CDialog::GetFontHeight()
{
    return dialog->GetFont(1)->nHeight;
}

// Descriptive recovery name; the delimiter is returned without consumption.
// 0x0006f200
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
// 0x0006f260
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

// 0x0006f2a0
void CDialog::Hide()
{
    g_pGame->SetCursorMode(0, FALSE);
    dialog->SetVisible(false);
    active = FALSE;
}

// 0x0006ef40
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

// 0x0006f2d0
void CDialog::Draw()
{
    if (!active || g_pInput->GetEnabledState() || *(DWORD*)g_deviceScoreboard->nativeState)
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

// 0x0006f460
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

// 0x0006f630
BOOL CDialog::PopulateList(const char* value, SIZE* size)
{
    list->RemoveAllItems();
    list->SetColumnCount(0);
    int row = 0, widest = 0, totalHeight = 0;
    while (value && *value)
    {
        char line[264];
        memset(line, 0, 256);
        value = CopyLine(value, line, 256);
        if (strlen(line))
        {
            int measured = GetTextWidth(line);
            if (measured > widest)
                widest = measured;
            totalHeight += GetFontHeight();
            list->AddItem(line, (void*)row, -1);
            ++row;
        }
        if (!value)
            break;
        if (*value == '\n')
            ++value;
    }
    if (size)
    {
        size->cx = widest + 20;
        size->cy = totalHeight;
    }
    return TRUE;
}

// 0x0006f730
int CDialog::PopulateTable(const char* value, SIZE* size, BOOL header)
{
    list->RemoveAllItems();
    list->SetColumnCount(0);
    int widths[4];
    char cell[129];
    char line[264];
    int columns = 0;
    int totalHeight = 0;
    widths[3] = 0; widths[0] = 0; widths[1] = 0; widths[2] = 0;
    const char* cursor = value;
    memset(line, 0, 256);
    if ((BYTE)header)
        cursor = CopyLine(value, line, 256);
    else
        CopyLine(value, line, 256);
    if (strlen(line))
    {
        const char* column = line;
        do
        {
            if (columns >= 4)
                break;
            memset(cell, 0, sizeof(cell));
            column = CopyColumn(column, cell, 128);
            memset(columnTitles[columns], 0, 129);
            if ((BYTE)header)
            {
                strncpy(columnTitles[columns], cell, 128);
                int measured = GetTextWidth(cell);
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
            memset(line, 0, 256);
            cursor = CopyLine(cursor, line, 256);
            bool added = false;
            if (strlen(line))
            {
                int col = 0;
                column = line;
                do
                {
                    if (col > columnCount)
                        break;
                    memset(cell, 0, sizeof(cell));
                    column = CopyColumn(column, cell, 128);
                    int measured = GetTextWidth(cell);
                    // col can reach columnCount (4): as in samp.dll, widths[4] then
                    // reads the first bytes of cell.
                    if (measured > widths[col])
                        widths[col] = measured;
                    if (col == 0)
                    {
                        list->AddItem(cell, (void*)row, -1);
                        added = true;
                        totalHeight += GetFontHeight();
                    }
                    else
                        list->SetSubItemText(row, col - 1, cell);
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

// 0x0011c724
extern __declspec(selectany) const float g_dialogEditPadding = 14.0f;

// 0x0006fa50
extern "C" char asm_d_5e2ca3dbd0[];
#pragma comment(linker, "/alternatename:_asm_d_5e2ca3dbd0=??_C@_01NFFPALBN@Y?$AA@") // @0x10118400
extern "C" char asm_d_714c7c2b74[];
#pragma comment(linker, "/alternatename:_asm_d_714c7c2b74=?g_pInput@@3PAVCInput@@A") // @0x102aca14
extern "C" char asm_d_91f93b7fdc[];
#pragma comment(linker, "/alternatename:_asm_d_91f93b7fdc=?g_deviceFonts@@3PAVCFonts@@A") // @0x102aca2c
extern "C" char asm_d_94a433cf85[];
#pragma comment(linker, "/alternatename:_asm_d_94a433cf85=?g_hookHudAspectThreshold@@3MB") // @0x1011c728
extern "C" char asm_d_b6ae2d8195[];
#pragma comment(linker, "/alternatename:_asm_d_b6ae2d8195=??_C@_00CNPNBAHC@?$AA@") // @0x10117a39
extern "C" char asm_d_ec5114f1f2[];
#pragma comment(linker, "/alternatename:_asm_d_ec5114f1f2=?g_dialogEditPadding@@3MB") // @0x1011c724
extern "C" void asm_f_354e5c9515();
#pragma comment(linker, "/alternatename:_asm_f_354e5c9515=?GetTextScreenSize@CFonts@@QAE?AUFontSize@@PBDH@Z")
extern "C" void asm_f_38cddbb28d();
#pragma comment(linker, "/alternatename:_asm_f_38cddbb28d=_strncpy")
extern "C" void asm_f_3cc786e5aa();
#pragma comment(linker, "/alternatename:_asm_f_3cc786e5aa=?SelectItem@CDXUTListBoxDL@@QAEXH@Z")
extern "C" void asm_f_4a3852da4f();
#pragma comment(linker, "/alternatename:_asm_f_4a3852da4f=?Recalc@CDialog@@QAEXXZ")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_6f9d6c65d9();
#pragma comment(linker, "/alternatename:_asm_f_6f9d6c65d9=_free")
extern "C" void asm_f_9d9202d1a9();
#pragma comment(linker, "/alternatename:_asm_f_9d9202d1a9=?RequestFocus@CDXUTDialog@@QAEXPAVCDXUTControl@@@Z")
extern "C" void asm_f_b9e98eb0ff();
#pragma comment(linker, "/alternatename:_asm_f_b9e98eb0ff=?GetFont@CDXUTDialog@@QAEPAUDXUTFontNode@@I@Z")
extern "C" void asm_f_c960cff6e6();
#pragma comment(linker, "/alternatename:_asm_f_c960cff6e6=?PopulateTable@CDialog@@QAEHPBDPAUtagSIZE@@H@Z")
extern "C" void asm_f_ca8fa95085();
#pragma comment(linker, "/alternatename:_asm_f_ca8fa95085=?Close@CInput@@QAEXXZ")
extern "C" void asm_f_d910c0c9be();
#pragma comment(linker, "/alternatename:_asm_f_d910c0c9be=?GetLittleTextScreenSize@CFonts@@QAE?AUFontSize@@PBDH@Z")
extern "C" void asm_f_de52b0e980();
#pragma comment(linker, "/alternatename:_asm_f_de52b0e980=?SetText@CDXUTEditBox@@QAEXPBD_N@Z")
extern "C" void asm_f_e1fc65f59f();
#pragma comment(linker, "/alternatename:_asm_f_e1fc65f59f=?Hide@CDialog@@QAEXXZ")
extern "C" void asm_f_f0601a856a();
#pragma comment(linker, "/alternatename:_asm_f_f0601a856a=_calloc")
extern "C" void asm_f_f7c8d46401();
#pragma comment(linker, "/alternatename:_asm_f_f7c8d46401=?SetText@CDXUTStaticDL@@QAEJPBD@Z")
extern "C" void asm_f_fb74dd213b();
#pragma comment(linker, "/alternatename:_asm_f_fb74dd213b=?GetControl@CDXUTDialog@@QAEPAVCDXUTControl@@HI@Z")
extern "C" void asm_f_fefe895938();
#pragma comment(linker, "/alternatename:_asm_f_fefe895938=?PopulateList@CDialog@@QAEHPBDPAUtagSIZE@@@Z")
extern "C" char asm_s_06fa50[];
#pragma comment(linker, "/alternatename:_asm_s_06fa50=?Show@CDialog@@QAEXHHPBD000H@Z")
struct asm_jt_06fa50_t { const char* p0[6]; };
#pragma const_seg(".text")
// The switch tables that follow the function in .text (ordered in samp.order).
extern __declspec(selectany) const asm_jt_06fa50_t asm_jt_06fa50 = {{asm_s_06fa50 + 0x150, asm_s_06fa50 + 0x188, asm_s_06fa50 + 0x296, asm_s_06fa50 + 0x20e, asm_s_06fa50 + 0x36f, asm_s_06fa50 + 0x441}};
#pragma const_seg()
__declspec(naked) void CDialog::Show(int requestId, int style, const char* caption, const char* value, const char* firstButton, const char* secondButton, BOOL remote)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x20  ; mov edi, dword ptr [esp + 0x20]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x7d __asm _emit 0x17  ; jge 0x1006fa79
    __asm _emit 0x39 __asm _emit 0x5e __asm _emit 0x28  ; cmp dword ptr [esi + 0x28], ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x41 __asm _emit 0x06 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100700ac
    __asm call asm_f_e1fc65f59f
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0xc2 __asm _emit 0x1c __asm _emit 0x00  ; ret 0x1c
    __asm mov ecx, dword ptr [asm_d_714c7c2b74]  ; 8b0d14ca2a10
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x74 __asm _emit 0x0d  ; je 0x1006fa90
    __asm _emit 0x39 __asm _emit 0x99 __asm _emit 0xe0 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ecx + 0x14e0], ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1006fa90
    __asm call asm_f_ca8fa95085
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov ecx, dword ptr [esp + 0x38]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x30  ; mov dword ptr [esi + 0x30], edi
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x2c  ; mov dword ptr [esi + 0x2c], eax
    __asm _emit 0x89 __asm _emit 0x8e __asm _emit 0x81 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x81], ecx
    __asm _emit 0x8d __asm _emit 0x56 __asm _emit 0x40  ; lea edx, [esi + 0x40]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x2c  ; mov ebp, dword ptr [esp + 0x2c]
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0xb9 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x10
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x40  ; push 0x40
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x52  ; push edx
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm call asm_f_38cddbb28d
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x34  ; mov eax, dword ptr [esi + 0x34]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1006fad4
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x30  ; mov edi, dword ptr [esp + 0x30]
    __asm _emit 0x8b __asm _emit 0xc7  ; mov eax, edi
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1006fae0
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x40  ; add eax, 0x40
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_f0601a856a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x34  ; mov dword ptr [esi + 0x34], eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8a __asm _emit 0x11  ; mov dl, byte ptr [ecx]
    __asm _emit 0x41  ; inc ecx
    __asm _emit 0x88 __asm _emit 0x10  ; mov byte ptr [eax], dl
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xd3  ; cmp dl, bl
    __asm _emit 0x75 __asm _emit 0xf6  ; jne 0x1006fb00
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x34  ; mov edx, dword ptr [esi + 0x34]
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x40  ; push 0x40
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d910c0c9be
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x38  ; mov dword ptr [esi + 0x38], ecx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x04  ; mov edx, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0xc5  ; mov eax, ebp
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x3c  ; mov dword ptr [esi + 0x3c], edx
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1006fb30
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x74 __asm _emit 0x42  ; je 0x1006fb81
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x53  ; push ebx
    __asm push offset asm_d_5e2ca3dbd0  ; 6800841110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_354e5c9515
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0xd5  ; mov edx, ebp
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x16  ; add eax, 0x16
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x0a  ; mov cl, byte ptr [edx]
    __asm _emit 0x42  ; inc edx
    __asm _emit 0x88 __asm _emit 0x08  ; mov byte ptr [eax], cl
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0xf6  ; jne 0x1006fb60
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0xc6 __asm _emit 0x41 __asm _emit 0x14 __asm _emit 0x01  ; mov byte ptr [ecx + 0x14], 1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x04  ; add edx, 4
    __asm _emit 0x89 __asm _emit 0x90 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x126], edx
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x2c  ; mov eax, dword ptr [esi + 0x2c]
    __asm _emit 0xbd __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 5
    __asm _emit 0x3b __asm _emit 0xc5  ; cmp eax, ebp
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], ebx
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0x2f __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x1006ffc8
    __asm jmp dword ptr [eax*4 + asm_jt_06fa50]  ; ff2485b8000710
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x38  ; mov ecx, dword ptr [esi + 0x38]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x1c  ; mov edx, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x3c  ; mov edi, dword ptr [esi + 0x3c]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x28  ; add ecx, 0x28
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ecx
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x126]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x18  ; mov ecx, dword ptr [esi + 0x18]
    __asm _emit 0x03 __asm _emit 0xc7  ; add eax, edi
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x08 __asm _emit 0x19  ; lea edx, [eax + ecx + 0x19]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x10  ; mov dword ptr [esi + 0x10], edx
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x40  ; call dword ptr [eax + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0xe9 __asm _emit 0xf7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1006fccf
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x38  ; mov eax, dword ptr [esi + 0x38]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x28  ; add eax, 0x28
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x8b __asm _emit 0xb9 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [ecx + 0x126]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_b9e98eb0ff
    __asm _emit 0xdb __asm _emit 0x80 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fild dword ptr [eax + 0x108]
    __asm fmul dword ptr [asm_d_94a433cf85]  ; d80d28c71110
    __asm fadd dword ptr [asm_d_ec5114f1f2]  ; d80524c71110
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x3c  ; mov edx, dword ptr [esi + 0x3c]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x18  ; mov ecx, dword ptr [esi + 0x18]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x38 __asm _emit 0x19  ; lea ecx, [eax + edi + 0x19]
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x40  ; call dword ptr [edx + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x38  ; call dword ptr [eax + 0x38]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x24  ; mov eax, dword ptr [esi + 0x24]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x88 __asm _emit 0x98 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [eax + 0x126], bl
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x5f  ; mov byte ptr [eax + 0x5f], bl
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm call asm_f_de52b0e980
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x40  ; call dword ptr [edx + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x38  ; call dword ptr [eax + 0x38]
    __asm _emit 0xe9 __asm _emit 0x6a __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1006ffc8
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x38  ; mov ecx, dword ptr [esi + 0x38]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x28  ; add ecx, 0x28
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0xb9 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [ecx + 0x126]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_b9e98eb0ff
    __asm _emit 0xdb __asm _emit 0x80 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; fild dword ptr [eax + 0x108]
    __asm fmul dword ptr [asm_d_94a433cf85]  ; d80d28c71110
    __asm fadd dword ptr [asm_d_ec5114f1f2]  ; d80524c71110
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x3c  ; mov edx, dword ptr [esi + 0x3c]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x18  ; mov ecx, dword ptr [esi + 0x18]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x38 __asm _emit 0x19  ; lea edx, [eax + edi + 0x19]
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x10  ; mov dword ptr [esi + 0x10], edx
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x40  ; call dword ptr [eax + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x24  ; mov eax, dword ptr [esi + 0x24]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xc6 __asm _emit 0x80 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [eax + 0x126], 1
    __asm _emit 0xc6 __asm _emit 0x40 __asm _emit 0x5f __asm _emit 0x01  ; mov byte ptr [eax + 0x5f], 1
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm call asm_f_de52b0e980
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x40  ; call dword ptr [eax + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0xe9 __asm _emit 0xe2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1006ffc8
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x34  ; mov ecx, dword ptr [esi + 0x34]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_fefe895938
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x28  ; add eax, 0x28
    __asm _emit 0x3d __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x190
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x7d __asm _emit 0x07  ; jge 0x1006fd0e
    __asm _emit 0xc7 __asm _emit 0x46 __asm _emit 0x0c __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xc], 0x190
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x0c  ; mov ecx, dword ptr [esi + 0xc]
    __asm _emit 0xb8 __asm _emit 0x20 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x320
    __asm _emit 0x3b __asm _emit 0xc8  ; cmp ecx, eax
    __asm _emit 0x7e __asm _emit 0x03  ; jle 0x1006fd1d
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x14  ; mov eax, dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x0c  ; mov ecx, dword ptr [esi + 0xc]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x00 __asm _emit 0x1e  ; lea eax, [eax + eax + 0x1e]
    __asm _emit 0x3b __asm _emit 0xc8  ; cmp ecx, eax
    __asm _emit 0x7d __asm _emit 0x03  ; jge 0x1006fd2e
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0x33 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x133]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x3c __asm _emit 0x50  ; lea edi, [eax + edx*2]
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0xc8
    __asm _emit 0x7d __asm _emit 0x07  ; jge 0x1006fd4d
    __asm _emit 0xbf __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xc8
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x1006fd5a
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0x190
    __asm _emit 0x7e __asm _emit 0x05  ; jle 0x1006fd5a
    __asm _emit 0xbf __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0x190
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x1c  ; mov edx, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x126]
    __asm _emit 0x03 __asm _emit 0x46 __asm _emit 0x18  ; add eax, dword ptr [esi + 0x18]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x38 __asm _emit 0x0f  ; lea edx, [eax + edi + 0xf]
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x10  ; mov dword ptr [esi + 0x10], edx
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x08  ; mov dword ptr [ecx + 8], ebp
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], ebp
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x4c  ; call dword ptr [eax + 0x4c]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x0c  ; mov edx, dword ptr [esi + 0xc]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x83 __asm _emit 0xea __asm _emit 0x0a  ; sub edx, 0xa
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x10  ; mov dword ptr [ecx + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x14  ; mov dword ptr [ecx + 0x14], edi
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x4c  ; call dword ptr [eax + 0x4c]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x40  ; call dword ptr [edx + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x38  ; call dword ptr [eax + 0x38]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x40  ; call dword ptr [edx + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x38  ; call dword ptr [eax + 0x38]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x4c  ; call dword ptr [edx + 0x4c]
    __asm _emit 0xe9 __asm _emit 0x09 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1006ffc8
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x34  ; mov ecx, dword ptr [esi + 0x34]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_c960cff6e6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x42 __asm _emit 0x28  ; lea eax, [edx + 0x28]
    __asm _emit 0x3d __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x190
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x7d __asm _emit 0x58  ; jge 0x1006fe39
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x20  ; mov eax, dword ptr [esi + 0x20]
    __asm _emit 0xc7 __asm _emit 0x46 __asm _emit 0x0c __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xc], 0x190
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x4d  ; mov edi, dword ptr [eax + 0x4d]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x7e __asm _emit 0x47  ; jle 0x1006fe39
    __asm _emit 0xb8 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x168
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0xf7 __asm _emit 0xff  ; idiv edi
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x37  ; je 0x1006fe39
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0x8d __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esi + 0x28d]
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x1006fe10
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8b __asm _emit 0x2f  ; mov ebp, dword ptr [edi]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x8a __asm _emit 0x51  ; mov edx, dword ptr [edx + ecx*4 + 0x51]
    __asm _emit 0x03 __asm _emit 0xe8  ; add ebp, eax
    __asm _emit 0x89 __asm _emit 0x2f  ; mov dword ptr [edi], ebp
    __asm _emit 0x8b __asm _emit 0x6e __asm _emit 0x20  ; mov ebp, dword ptr [esi + 0x20]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x8d __asm _emit 0x51  ; mov dword ptr [ebp + ecx*4 + 0x51], edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x6a __asm _emit 0x4d  ; mov ebp, dword ptr [edx + 0x4d]
    __asm _emit 0x41  ; inc ecx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x04  ; add edi, 4
    __asm _emit 0x3b __asm _emit 0xcd  ; cmp ecx, ebp
    __asm _emit 0x75 __asm _emit 0xdc  ; jne 0x1006fe10
    __asm _emit 0xbd __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 5
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x14  ; mov eax, dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x0c  ; mov ecx, dword ptr [esi + 0xc]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x00 __asm _emit 0x1e  ; lea eax, [eax + eax + 0x1e]
    __asm _emit 0x3b __asm _emit 0xc8  ; cmp ecx, eax
    __asm _emit 0x7d __asm _emit 0x03  ; jge 0x1006fe4a
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x33 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x133]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x3c __asm _emit 0x42  ; lea edi, [edx + eax*2]
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0xc8
    __asm _emit 0x7d __asm _emit 0x07  ; jge 0x1006fe69
    __asm _emit 0xbf __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xc8
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x1006fe76
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0x190
    __asm _emit 0x7e __asm _emit 0x05  ; jle 0x1006fe76
    __asm _emit 0xbf __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0x190
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0x90 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + 0x126]
    __asm _emit 0x03 __asm _emit 0x56 __asm _emit 0x18  ; add edx, dword ptr [esi + 0x18]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x3a __asm _emit 0x0f  ; lea eax, [edx + edi + 0xf]
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x10  ; mov dword ptr [esi + 0x10], eax
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], ebp
    __asm _emit 0xe9 __asm _emit 0xed __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1006ff7e
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x34  ; mov edx, dword ptr [esi + 0x34]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_c960cff6e6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x42 __asm _emit 0x28  ; lea eax, [edx + 0x28]
    __asm _emit 0x3d __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x190
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x7d __asm _emit 0x55  ; jge 0x1006ff09
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x20  ; mov eax, dword ptr [esi + 0x20]
    __asm _emit 0xc7 __asm _emit 0x46 __asm _emit 0x0c __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0xc], 0x190
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x4d  ; mov edi, dword ptr [eax + 0x4d]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x7e __asm _emit 0x44  ; jle 0x1006ff09
    __asm _emit 0xb8 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x168
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0xf7 __asm _emit 0xff  ; idiv edi
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x34  ; je 0x1006ff09
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0x8d __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esi + 0x28d]
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x1006fee0
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8b __asm _emit 0x2f  ; mov ebp, dword ptr [edi]
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x8a __asm _emit 0x51  ; mov edx, dword ptr [edx + ecx*4 + 0x51]
    __asm _emit 0x03 __asm _emit 0xe8  ; add ebp, eax
    __asm _emit 0x89 __asm _emit 0x2f  ; mov dword ptr [edi], ebp
    __asm _emit 0x8b __asm _emit 0x6e __asm _emit 0x20  ; mov ebp, dword ptr [esi + 0x20]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x8d __asm _emit 0x51  ; mov dword ptr [ebp + ecx*4 + 0x51], edx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x6a __asm _emit 0x4d  ; mov ebp, dword ptr [edx + 0x4d]
    __asm _emit 0x41  ; inc ecx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x04  ; add edi, 4
    __asm _emit 0x3b __asm _emit 0xcd  ; cmp ecx, ebp
    __asm _emit 0x75 __asm _emit 0xdc  ; jne 0x1006fee0
    __asm _emit 0xbd __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, 5
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x14  ; mov eax, dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x0c  ; mov ecx, dword ptr [esi + 0xc]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x00 __asm _emit 0x1e  ; lea eax, [eax + eax + 0x1e]
    __asm _emit 0x3b __asm _emit 0xc8  ; cmp ecx, eax
    __asm _emit 0x7d __asm _emit 0x03  ; jge 0x1006ff1a
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], eax
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x20  ; mov eax, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0x33 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x133]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x3c __asm _emit 0x4a  ; lea edi, [edx + ecx*2]
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0xc8
    __asm _emit 0x7d __asm _emit 0x07  ; jge 0x1006ff39
    __asm _emit 0xbf __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xc8
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x1006ff46
    __asm _emit 0x81 __asm _emit 0xff __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, 0x190
    __asm _emit 0x7e __asm _emit 0x05  ; jle 0x1006ff46
    __asm _emit 0xbf __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0x190
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x53  ; push ebx
    __asm push offset asm_d_5e2ca3dbd0  ; 6800841110
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d910c0c9be
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x126]
    __asm _emit 0x03 __asm _emit 0x56 __asm _emit 0x18  ; add edx, dword ptr [esi + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x3a __asm _emit 0x0f  ; lea ecx, [edx + edi + 0xf]
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x05  ; add eax, 5
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], eax
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x08  ; mov dword ptr [ecx + 8], ebp
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x4c  ; call dword ptr [edx + 0x4c]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x0c  ; mov eax, dword ptr [esi + 0xc]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x0a  ; sub eax, 0xa
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x14  ; mov dword ptr [ecx + 0x14], edi
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x10  ; mov dword ptr [ecx + 0x10], eax
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x4c  ; call dword ptr [edx + 0x4c]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x40  ; call dword ptr [eax + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x40  ; call dword ptr [eax + 0x40]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x38  ; call dword ptr [edx + 0x38]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x4c  ; call dword ptr [eax + 0x4c]
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x38  ; mov edi, dword ptr [esp + 0x38]
    __asm _emit 0x8b __asm _emit 0xc7  ; mov eax, edi
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1006ffd1
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x74 __asm _emit 0x36  ; je 0x10070019
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm call asm_f_fb74dd213b
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f7c8d46401
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x15  ; push 0x15
    __asm call asm_f_fb74dd213b
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f7c8d46401
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x15  ; push 0x15
    __asm call asm_f_fb74dd213b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xeb __asm _emit 0x37  ; jmp 0x10070050
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov eax, dword ptr [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm call asm_f_fb74dd213b
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f7c8d46401
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x15  ; push 0x15
    __asm call asm_f_fb74dd213b
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f7c8d46401
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x15  ; push 0x15
    __asm call asm_f_fb74dd213b
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x40  ; call dword ptr [edx + 0x40]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0xc6 __asm _emit 0x40 __asm _emit 0x13 __asm _emit 0x01  ; mov byte ptr [eax + 0x13], 1
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x2c  ; mov eax, dword ptr [esi + 0x2c]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1007006b
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x03  ; cmp eax, 3
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10070077
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x24  ; mov ecx, dword ptr [esi + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm call asm_f_9d9202d1a9
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x2c  ; mov eax, dword ptr [esi + 0x2c]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10070088
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x04  ; cmp eax, 4
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x10070088
    __asm _emit 0x3b __asm _emit 0xc5  ; cmp eax, ebp
    __asm _emit 0x75 __asm _emit 0x15  ; jne 0x1007009d
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x20  ; mov edx, dword ptr [esi + 0x20]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1c  ; mov ecx, dword ptr [esi + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_9d9202d1a9
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x20  ; mov ecx, dword ptr [esi + 0x20]
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_3cc786e5aa
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_4a3852da4f
    __asm _emit 0xc7 __asm _emit 0x46 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x28], 1
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0xc2 __asm _emit 0x1c __asm _emit 0x00  ; ret 0x1c
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
}

// 0x0011c348
extern __declspec(selectany) const int g_dialogResponseRpcId = 62;

// 0x000700d0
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
        (*(RakClientInterface**)((BYTE*)g_pNetGame + 0x2c))->RPC(const_cast<int*>(&g_dialogResponseRpcId), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    }
    Hide();
}

typedef char DialogRpcEnums[(HIGH_PRIORITY == 1 && RELIABLE_ORDERED == 9) ? 1 : -1];

__declspec(align(4)) BYTE g_legacyPlayerTagStorage[448] = {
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

// Out-of-line accessors the original keeps (nothing calls them); transcribed (see tools: asmgen.py).
// 0x0006ee70
__declspec(naked) int CDXUTListBoxDL::GetBorder()
{
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x33 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x133]
    __asm _emit 0xc3  ; ret
}
// 0x0006ee80
__declspec(naked) int CDXUTListBoxDL::GetColumnCount()
{
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x4d  ; mov eax, dword ptr [ecx + 0x4d]
    __asm _emit 0xc3  ; ret
}
// 0x0006ee90
__declspec(naked) int CDXUTListBoxDL::GetColumnWidth(int)
{
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x81 __asm _emit 0x51  ; mov eax, dword ptr [ecx + eax*4 + 0x51]
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x0006eea0
__declspec(naked) void CUniBuffer::SetMaskText(bool)
{
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x88 __asm _emit 0x41 __asm _emit 0x12  ; mov byte ptr [ecx + 0x12], al
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x0006eeb0
__declspec(naked) void CDXUTEditBox::SetPasswordMode(bool)
{
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x88 __asm _emit 0x81 __asm _emit 0x26 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x126], al
    __asm _emit 0x88 __asm _emit 0x41 __asm _emit 0x5f  ; mov byte ptr [ecx + 0x5f], al
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
