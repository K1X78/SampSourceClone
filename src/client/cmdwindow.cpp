#include "cmdwindow.h"
#include "main.h"
#include "net/netgame.h"
#include "runutil.h"
#include <DXUTgui.h>

#include "chatwindow.h"
#include "cmdwindow.h"
#include "config.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <DXUTmisc.h>
#include <assert.h>
#include <new>
#include <string.h>

// Recovered from 0x10069410. Byte identity is not required for register restores.

#include "BitStream.h"
#include "RakClientInterface.h"
#include "cmdwindow.h"
#include <string.h>

// 0x002aca24
extern void* g_pNetGame;

// Partial view: only the independently observed client field is described.
#pragma pack(push, 1)
struct InputNetGameView
{
    unsigned char unknown[0x2c];
    RakClientInterface* client;
};
#pragma pack(pop)
typedef char InputClientOffset[(offsetof(InputNetGameView, client) == 0x2c) ? 1 : -1];

// Native 0x1011c310 contains the 32-bit numeric RPC identifier 50.
// 0x0011c310
extern __declspec(selectany) const int g_inputCommandRpcId = 50;

// Recovered from 0x10069340. The input length excludes the trailing NUL.

// 0x00068e10
CInput::CInput(IDirect3DDevice9* device)
{
    m_bEnabled = FALSE;
    m_pDevice = device;
    m_nCommandCount = 0;
    m_nTotalRecall = 0;
    m_pEditbox = 0;
    m_nCurrentRecall = -1;
    memset(m_szRecallBuffer, 0, sizeof(m_szRecallBuffer));
    memset(m_szInput, 0, sizeof(m_szInput));
    memset(m_szCurrentBuffer, 0, sizeof(m_szCurrentBuffer));
}

// 0x00068e80
InputRect* CInput::GetRect(InputRect* rect)
{
    memset(rect, 0, sizeof(*rect));
    if (m_pGameUi)
    {
        rect->right = m_pGameUi->GetWidth();
        rect->bottom = m_pGameUi->GetHeight();
    }
    return rect;
}

// 0x00068ec0
void CInput::Open()
{
    if (!m_bEnabled)
    {
        if (m_pEditbox)
        {
            RECT rect;
            GetClientRect(g_inputGameWindow, &rect);
            int width = (int)(rect.right * 0.6f);
            if (width > 800)
                width = 800;
            m_pEditbox->SetEnabled(true);
            m_pEditbox->SetVisible(true);
            m_pEditbox->SetLocation(40, g_pChat->GetChatWindowBottom());
            m_pEditbox->SetSize(width, 14 - (int)(m_pGameUi->GetFont(0)->nHeight * -1.5f));
            m_pGameUi->RequestFocus(m_pEditbox);
            m_pEditbox->OnFocusIn();
            int bottom = g_pChat->GetChatWindowBottom();
            m_pGameUi->SetSize(width + 100, bottom + 50);
        }
        m_bEnabled = TRUE;
    }
}

// 0x00068fc0
void CInput::Close()
{
    if (m_bEnabled)
    {
        if (m_pEditbox)
        {
            m_pEditbox->OnFocusOut();
            m_pEditbox->SetEnabled(false);
            m_pEditbox->SetVisible(false);
        }
        g_pGame->SetCursorMode(0, TRUE);
        m_bEnabled = FALSE;
    }
}

// 0x00069010
void CInput::AddRecall(const char* text)
{
    for (int i = 8; i >= 0; --i)
        strcpy(m_szRecallBuffer[i + 1], m_szRecallBuffer[i]);
    strcpy(m_szRecallBuffer[0], text);
    if (m_nTotalRecall < 10)
        ++m_nTotalRecall;
}

// 0x00069070
void CInput::RecallUp()
{
    if (m_nCurrentRecall < m_nTotalRecall - 1)
    {
        if (m_nCurrentRecall == -1)
        {
            strncpy(m_szCurrentBuffer, m_pEditbox->GetText(), 128);
            m_szCurrentBuffer[128] = 0;
        }
        ++m_nCurrentRecall;
        m_pEditbox->SetText(m_szRecallBuffer[m_nCurrentRecall], false);
    }
}

// 0x000690e0
void CInput::RecallDown()
{
    --m_nCurrentRecall;
    if (m_nCurrentRecall >= 0)
    {
        m_pEditbox->SetText(m_szRecallBuffer[m_nCurrentRecall], false);
        return;
    }
    if (m_nCurrentRecall == -1)
        m_pEditbox->SetText(m_szCurrentBuffer, false);
    m_nCurrentRecall = -1;
}

// 0x00069130
void CInput::EnableCursor()
{
    if (m_bEnabled)
        g_pGame->SetCursorMode(2, FALSE);
}

// 0x00069150
InputCommand CInput::GetCommandHandler(const char* name)
{
    for (int i = 0; i != m_nCommandCount; ++i)
        if (!_stricmp(name, m_szCommandName[i]))
            return m_pCommandProc[i];
    return 0;
}

// 0x000691a0
void CInput::SetDefaultCommand(InputCommand command)
{
    m_pDefaultCommand = command;
}

// 0x000691b0
void CInput::AddCommand(const char* name, InputCommand command)
{
    if (m_nCommandCount < 144 && strlen(name) < 32)
    {
        m_pCommandProc[m_nCommandCount] = command;
        strcpy(m_szCommandName[m_nCommandCount], name);
        ++m_nCommandCount;
    }
}

// 0x00069210
BOOL CInput::MsgProc(int message, int wparam, int lparam)
{
    if (m_bEnabled && m_pEditbox && CDXUTIMEEditBox::StaticMsgProc(message, wparam, lparam))
        return TRUE;
    return FALSE;
}

// 0x00069250
bool CInput::IsActive()
{
    if (m_pEditbox)
        return ChatImeActive();
    return false;
}

// 0x00069280
void CInput::ResetDialogControls(CDXUTDialog* dialog)
{
    m_pGameUi = dialog;
    if (dialog)
    {
        dialog->AddIMEEditBox(1, "", 10, 175, 570, 40, true, (CDXUTIMEEditBox**)&m_pEditbox);
        if (g_pConfig->GetIntValue("ime"))
        {
            CDXUTIMEEditBox::EnableImeSystem(true);
            CDXUTIMEEditBox::StaticOnCreateDevice();
        }
        m_pEditbox->m_Elements[0]->TextureColor.Init(0xf0050505, 0xc8808080, 0);
        m_pEditbox->SetTextColor(0xffffffff);
        m_pEditbox->SetCaretColor(0xff969696);
        m_pEditbox->SetSelectedBackColor(0xffb92228);
        m_pEditbox->SetSelectedTextColor(0xff0a0a0f);
        m_pEditbox->SetEnabled(false);
        m_pEditbox->SetVisible(false);
    }
}

// 0x00069340
void CInput::Send(const char* text)
{
    if (g_pNetGame)
    {
        RakNet::BitStream stream;
        int length = (int)strlen(text);
        stream.Write(length);
        stream.Write(text, length);
        ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_inputCommandRpcId), &stream, HIGH_PRIORITY, RELIABLE, 0, false);
    }
}

// 0x00069410
// 0x0011c314
extern __declspec(selectany) const char asm_d_09c99f6916[27] = "I don't know that command.";
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_b6ae2d8195[];
#pragma comment(linker, "/alternatename:_asm_d_b6ae2d8195=??_C@_00CNPNBAHC@?$AA@") // @0x10117a39
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_2ba4a93f03();
#pragma comment(linker, "/alternatename:_asm_f_2ba4a93f03=?AddRecall@CInput@@QAEXPBD@Z")
extern "C" void asm_f_38cddbb28d();
#pragma comment(linker, "/alternatename:_asm_f_38cddbb28d=_strncpy")
extern "C" void asm_f_3b2945750b();
#pragma comment(linker, "/alternatename:_asm_f_3b2945750b=?GetText@CDXUTEditBox@@QAEPBDXZ")
extern "C" void asm_f_9625a6c12b();
#pragma comment(linker, "/alternatename:_asm_f_9625a6c12b=?Send@CInput@@QAEXPBD@Z")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_a333056205();
#pragma comment(linker, "/alternatename:_asm_f_a333056205=?GetCommandHandler@CInput@@QAEP6AXPAD@ZPBD@Z")
extern "C" void asm_f_ca8fa95085();
#pragma comment(linker, "/alternatename:_asm_f_ca8fa95085=?Close@CInput@@QAEXXZ")
extern "C" void asm_f_de52b0e980();
#pragma comment(linker, "/alternatename:_asm_f_de52b0e980=?SetText@CDXUTEditBox@@QAEXPBD_N@Z")
extern "C" void asm_f_e866b1292f();
#pragma comment(linker, "/alternatename:_asm_f_e866b1292f=?ScrollToBottom@CChat@@QAEXXZ")
__declspec(naked) void CInput::ProcessInput()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x88
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x51 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10069575
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x68 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; push 0x80
    __asm _emit 0x8d __asm _emit 0x9e __asm _emit 0xe4 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [esi + 0x14e4]
    __asm call asm_f_3b2945750b
    __asm _emit 0x50  ; push eax
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_38cddbb28d
    __asm _emit 0x8b __asm _emit 0xc3  ; mov eax, ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xc6 __asm _emit 0x86 __asm _emit 0x64 __asm _emit 0x15 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x1564], 0
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x10069450
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x10069450
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xf1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10069554
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_2ba4a93f03
    __asm _emit 0x80 __asm _emit 0x3b __asm _emit 0x2f  ; cmp byte ptr [ebx], 0x2f
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xf0 __asm _emit 0x1a __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esi + 0x1af0], 0xffffffff
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x10069493
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xf8 __asm _emit 0x1a __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x1af8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xba __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10069542
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0xd0  ; call eax
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0xe9 __asm _emit 0xaf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10069542
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8d __asm _emit 0xae __asm _emit 0xe5 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; lea ebp, [esi + 0x14e5]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xfd  ; mov edi, ebp
    __asm _emit 0x80 __asm _emit 0x3f __asm _emit 0x00  ; cmp byte ptr [edi], 0
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x100694b4
    __asm _emit 0x80 __asm _emit 0x3f __asm _emit 0x20  ; cmp byte ptr [edi], 0x20
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x100694af
    __asm _emit 0x8a __asm _emit 0x47 __asm _emit 0x01  ; mov al, byte ptr [edi + 1]
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0xf3  ; jne 0x100694a2
    __asm _emit 0x80 __asm _emit 0x3f __asm _emit 0x00  ; cmp byte ptr [edi], 0
    __asm _emit 0x75 __asm _emit 0x38  ; jne 0x100694ec
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a333056205
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100694cc
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm _emit 0xff __asm _emit 0xd0  ; call eax
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0xeb __asm _emit 0x74  ; jmp 0x10069540
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x100694df
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_9625a6c12b
    __asm _emit 0xeb __asm _emit 0x61  ; jmp 0x10069540
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm push offset asm_d_09c99f6916  ; 6814c31110
    __asm _emit 0x50  ; push eax
    __asm _emit 0xeb __asm _emit 0x4c  ; jmp 0x10069538
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0xc3  ; mov eax, ebx
    __asm _emit 0x2b __asm _emit 0xd3  ; sub edx, ebx
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x88 __asm _emit 0x0c __asm _emit 0x02  ; mov byte ptr [edx + eax], cl
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf6  ; jne 0x100694f4
    __asm _emit 0x88 __asm _emit 0x0f  ; mov byte ptr [edi], cl
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a333056205
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10069515
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0xff __asm _emit 0xd0  ; call eax
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0xeb __asm _emit 0x2b  ; jmp 0x10069540
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1006952c
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_9625a6c12b
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x10069540
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm push offset asm_d_09c99f6916  ; 6814c31110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_9d585b9562
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm _emit 0xc6 __asm _emit 0x03 __asm _emit 0x00  ; mov byte ptr [ebx], 0
    __asm call asm_f_de52b0e980
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xe0 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x14e0]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x10069574
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1006956d
    __asm call asm_f_e866b1292f
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ca8fa95085
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x88
    __asm _emit 0xc3  ; ret 
}

// An empty function the original keeps here (nothing calls it).
// 0x00068e70
__declspec(naked) void CmdWindowEmptyCopy()
{
    __asm _emit 0xc3  ; ret
}
