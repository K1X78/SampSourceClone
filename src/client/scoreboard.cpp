#include "scoreboard.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "fontrender.h"
#include "game/game.h"
#include "game/gta_globals.h"
#include "game/util.h"
#include "gui.h"
#include "main.h"
#include "net/localplayer.h"
#include "net/netgame.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" __int64 __cdecl _ftol2();
// 0x0011c6d0
extern __declspec(selectany) const int g_scoreboardNotificationRpc = 23;
// 0x0011c6d4
extern __declspec(selectany) const char g_scoreboardSignedFormat[] = "%d";
// 0x0011b3d4
extern __declspec(selectany) const char g_scoreboardUnsignedFormat[] = "%u";
// 0x0011c6d8
extern __declspec(selectany) const char g_scoreboardPingTitle[] = "ping";
// 0x0011c6e0
extern __declspec(selectany) const char g_scoreboardScoreTitle[] = "score";
// 0x0011c6e8
extern __declspec(selectany) const char g_scoreboardNameTitle[] = "name";
// 0x0011c6f0
extern __declspec(selectany) const char g_scoreboardIdTitle[] = "id";
// 0x0011c6f4
extern __declspec(selectany) const float g_scoreboardIdRight = 56.0f;
// 0x0011c6f8
extern __declspec(selectany) const char g_scoreboardCountProbe[] = "Players: 10000";
// 0x0011c708
extern __declspec(selectany) const char g_scoreboardCountFormat[] = "Players: %d";
// 0x0011c194
extern __declspec(selectany) const float g_scoreboardHeaderInset = 5.0f;

// 0x0006e300
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_0006e300(const BYTE* object)
{
    return *(const DWORD*)(object + 0x24);
}

// 0x0006e310
void ScoreboardSwapRows(ScoreboardRow* first, ScoreboardRow* second)
{
    ScoreboardRow temporary;
    memcpy(&temporary, first, 45);
    memcpy(first, second, 45);
    memcpy(second, &temporary, 45);
}

// 0x0006e350
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void OfficialUnused_0006e350()
{
}

// 0x0006e360
void CScoreboard::Recalc()
{
    RECT rect;
    GetClientRect(g_inputGameWindow, &rect);
    *(float*)(nativeState + 0x10) = 1.0f;
    *(float*)(nativeState + 8) = (float)rect.right * 0.5f - *(float*)(nativeState + 0x14) * 0.5f;
    *(float*)(nativeState + 12) = (float)rect.bottom * 0.5f - *(float*)(nativeState + 0x18) * 0.5f;
}

// 0x0006e3c0
void CScoreboard::GetRect(RECT* rect)
{
    int left = (int)*(float*)(nativeState + 8);
    rect->left = left;
    rect->right = left + (int)*(float*)(nativeState + 0x14);
    int top = (int)*(float*)(nativeState + 12);
    rect->top = top;
    rect->bottom = top + (int)*(float*)(nativeState + 0x18);
}

// 0x0006e410
void CScoreboard::Close(bool restoreCursor)
{
    if (*(DWORD*)nativeState && *(CDXUTDialog**)(nativeState + 0x34))
    {
        (*(CDXUTDialog**)(nativeState + 0x34))->SetVisible(false);
        (*(CDXUTListBox**)(nativeState + 0x38))->SetEnabled(false);
        (*(CDXUTListBox**)(nativeState + 0x38))->SetVisible(false);
        if (restoreCursor)
            g_pGame->SetCursorMode(0, FALSE);
        *(DWORD*)nativeState = 0;
    }
}

// 0x0006e460
CScoreboard::CScoreboard(IDirect3DDevice9* device)
{
    DWORD* state = (DWORD*)nativeState;
    state[12] = (DWORD)device;
    state[13] = 0;
    state[14] = 0;
    state[15] = 0;
    state[16] = 0;
    state[1] = 0;
    if (!g_pGame || g_chatScreenWidth <= 800)
    {
        state[5] = 0x44200000;
        state[6] = 0x43f00000;
    }
    else
    {
        state[5] = 0x44480000;
        state[6] = 0x44160000;
    }
    state[7] = 0x42700000;
    state[8] = 0;
    state[9] = 0x3dae147b;
    state[10] = 0x3e880000;
    state[11] = 0x3ee00000;
    Recalc();
    state[0] = 0;
}

// 0x0006e4e0
void CScoreboard::ResetDialogControls(CDXUTDialog* parent)
{
    dialog = parent;
    if (!parent)
        return;
    parent->SetSize((int)width, (int)height);
    list = new CDXUTListBoxDL(dialog);
    dialog->AddControl(list);
    list->SetLocation(0, (int)headerHeight);
    list->SetSize((int)width, (int)(height - headerHeight));
    list->OnInit();
    list->GetElement(0)->TextureColor.Init(0xc8ffffff, 0xc8808080, 0);
    list->columnCount = 3;
    list->columnWidths[0] = (int)(idWidthRatio * width);
    list->columnWidths[2] = (int)(scoreWidthRatio * width);
    list->columnWidths[1] = (int)(nameWidthRatio * width);
    list->SetEnabled(false);
    list->SetVisible(false);
    Recalc();
}

// 0x0006e640
void CScoreboard::SendNotification()
{
    if (!enabled || !dialog)
        return;
    DXUTListBoxItemDL* item = list->GetSelectedItem();
    if (item)
    {
        WORD player = (WORD)atoi(item->text);
        RakNet::BitStream stream;
        stream.Write(player);
        BYTE action = 0;
        stream.Write(action);
        ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_scoreboardNotificationRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    }
    Close(true);
}

// 0x0006e760
void CScoreboard::UpdateList()
{
    if (!g_pNetGame)
        return;
    CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (!players || !enabled || !dialog)
        return;
    int selected = list->GetSelectedIndex(-1);
    CDXUTScrollBar* scroll = list->GetScrollBar();
    int position = scroll->GetTrackPos();
    list->RemoveAllItems();
    players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    int count = players->GetCount(FALSE) + 1;
    int localId = players->GetLocalId();
    ScoreboardRow* rows = (ScoreboardRow*)calloc(count, sizeof(ScoreboardRow));
    // Native has no allocation failure branch and copies names without a bound.
    strcpy(rows[0].name, players->GetLocalPlayerName());
    rows[0].color = players->GetLocalPlayer()->GetColorAsARGB();
    rows[0].score = players->GetLocalScore();
    rows[0].ping = players->GetLocalPing();
    rows[0].id = players->GetLocalId();
    int row = 1;
    for (int id = 0; id < 1004; id++)
    {
        if (players->IsConnected(id) != 1)
            continue;
        if (id == localId || players->GetPlayerInfoFlag(id))
            continue;
        rows[row].ping = players->GetPing(id);
        strcpy(rows[row].name, players->GetName(id));
        rows[row].score = players->GetScore(id);
        rows[row].color = players->GetPlayer(id)->GetColorAsARGB();
        rows[row].id = id;
        row++;
    }
    if (sortMode == 1)
    {
        for (int i = 0; i < count - 1; i++)
            for (int j = 0; j < count - 1 - i; j++)
                if (strcmp(rows[j + 1].name, rows[j].name) < 0)
                    ScoreboardSwapRows(&rows[j], &rows[j + 1]);
    }
    else if (sortMode == 2)
    {
        for (int i = 0; i < count - 1; i++)
            for (int j = 0; j < count - 1 - i; j++)
                if (rows[j + 1].score > rows[j].score)
                    ScoreboardSwapRows(&rows[j], &rows[j + 1]);
    }
    char text[260];
    for (int i = 0; i < count; i++)
    {
        sprintf(text, g_scoreboardUnsignedFormat, rows[i].id);
        list->AddItem(text, (void*)rows[i].id, rows[i].color);
        if (list->GetItem(i) && rows[i].name[0])
        {
            list->SetSubItemText(i, 0, rows[i].name);
            sprintf(text, g_scoreboardSignedFormat, rows[i].score);
            list->SetSubItemText(i, 1, text);
            sprintf(text, g_scoreboardUnsignedFormat, rows[i].ping);
            list->SetSubItemText(i, 2, text);
        }
    }
    if (selected >= 0)
        list->SelectItem(selected);
    else
        list->SelectItem(-1);
    free(rows);
    scroll->SetTrackPos(position);
}

// 0x0006eaf0
extern "C" char asm_d_0c506a4c32[];
#pragma comment(linker, "/alternatename:_asm_d_0c506a4c32=__real@40a00000") // @0x1011c194
// 0x0011c6f4
extern __declspec(selectany) const DWORD asm_d_1ccd9aff06 = 0x42600000;
extern "C" char asm_d_2cb54f6eb7[];
#pragma comment(linker, "/alternatename:_asm_d_2cb54f6eb7=?g_scoreboardCountProbe@@3QBDB") // @0x1011c6f8
extern "C" char asm_d_2e9598c962[];
#pragma comment(linker, "/alternatename:_asm_d_2e9598c962=?g_scoreboardCountFormat@@3QBDB") // @0x1011c708
extern "C" char asm_d_4e9e09f662[];
#pragma comment(linker, "/alternatename:_asm_d_4e9e09f662=?g_scoreboardScoreTitle@@3QBDB") // @0x1011c6e0
extern "C" char asm_d_5d1020070b[];
#pragma comment(linker, "/alternatename:_asm_d_5d1020070b=?g_scoreboardPingTitle@@3QBDB") // @0x1011c6d8
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_91f93b7fdc[];
#pragma comment(linker, "/alternatename:_asm_d_91f93b7fdc=?g_deviceFonts@@3PAVCFonts@@A") // @0x102aca2c
extern "C" char asm_d_a4b79bf61e[];
#pragma comment(linker, "/alternatename:_asm_d_a4b79bf61e=?g_scoreboardIdTitle@@3QBDB") // @0x1011c6f0
extern "C" char asm_d_c8dd59c726[];
#pragma comment(linker, "/alternatename:_asm_d_c8dd59c726=??_C@_04MEMAJGDJ@name?$AA@") // @0x1011c6e8
extern "C" char asm_d_f2ad7fcd17[];
#pragma comment(linker, "/alternatename:_asm_d_f2ad7fcd17=__real@41200000") // @0x101181c4
extern "C" void asm_f_1242abf3ea();
#pragma comment(linker, "/alternatename:_asm_f_1242abf3ea=?OnRender@CDXUTDialog@@QAEJM@Z")
extern "C" void asm_f_39109271e3();
#pragma comment(linker, "/alternatename:_asm_f_39109271e3=?UpdateList@CScoreboard@@QAEXXZ")
extern "C" void asm_f_51dca890c5();
#pragma comment(linker, "/alternatename:_asm_f_51dca890c5=__ftol2")
extern "C" void asm_f_88d60e8259();
#pragma comment(linker, "/alternatename:_asm_f_88d60e8259=_sprintf")
extern "C" void asm_f_c56885a614();
#pragma comment(linker, "/alternatename:_asm_f_c56885a614=?UpdatePlayersInfo@CNetGame@@QAEXXZ")
extern "C" void asm_f_d74ec0de3c();
#pragma comment(linker, "/alternatename:_asm_f_d74ec0de3c=?GetCount@CPlayerPool@@QAEHH@Z")
extern "C" void asm_f_d910c0c9be();
#pragma comment(linker, "/alternatename:_asm_f_d910c0c9be=?GetLittleTextScreenSize@CFonts@@QAE?AUFontSize@@PBDH@Z")
extern "C" void asm_f_e4c32947e1();
#pragma comment(linker, "/alternatename:_asm_f_e4c32947e1=?DrawLittleText@CFonts@@QAEXPAUID3DXSprite@@PBDUtagRECT@@HKH@Z")
__declspec(naked) void CScoreboard::Draw()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x60  ; sub esp, 0x60
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x83 __asm _emit 0x3e __asm _emit 0x00  ; cmp dword ptr [esi], 0
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xfc __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006edfe
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x33  ; je 0x1006eb3f
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_d74ec0de3c
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x04  ; mov ecx, dword ptr [esi + 4]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1006eb2e
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm call asm_f_39109271e3
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm call asm_f_c56885a614
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x5e __asm _emit 0x34  ; mov ebx, dword ptr [esi + 0x34]
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x74 __asm _emit 0x65  ; je 0x1006ebab
    __asm _emit 0x8b __asm _emit 0x2d __asm _emit 0x44 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; mov ebp, dword ptr [0xc17044]
    __asm _emit 0x85 __asm _emit 0xed  ; test ebp, ebp
    __asm _emit 0x7e __asm _emit 0x48  ; jle 0x1006eb98
    __asm _emit 0x8b __asm _emit 0x3d __asm _emit 0x48 __asm _emit 0x70 __asm _emit 0xc1 __asm _emit 0x00  ; mov edi, dword ptr [0xc17048]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x7e __asm _emit 0x3e  ; jle 0x1006eb98
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x18  ; fld dword ptr [esi + 0x18]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x14  ; fld dword ptr [esi + 0x14]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8b __asm _emit 0xc7  ; mov eax, edi
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0xd1 __asm _emit 0xf9  ; sar ecx, 1
    __asm _emit 0xd1 __asm _emit 0xff  ; sar edi, 1
    __asm _emit 0x2b __asm _emit 0xf9  ; sub edi, ecx
    __asm call asm_f_51dca890c5
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8b __asm _emit 0xc5  ; mov eax, ebp
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0xd1 __asm _emit 0xf9  ; sar ecx, 1
    __asm _emit 0xd1 __asm _emit 0xf8  ; sar eax, 1
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x89 __asm _emit 0x83 __asm _emit 0x16 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebx + 0x116], eax
    __asm _emit 0x89 __asm _emit 0xbb __asm _emit 0x1a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebx + 0x11a], edi
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x34  ; mov ecx, dword ptr [esi + 0x34]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x41  ; push 0x41200000
    __asm call asm_f_1242abf3ea
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x1006ebc5
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x08  ; mov ecx, dword ptr [edx + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1006ebc5
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d74ec0de3c
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm push offset asm_d_2e9598c962  ; 6808c71110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_88d60e8259
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm fadd dword ptr [asm_d_0c506a4c32]  ; d80594c11110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x0c  ; fld dword ptr [esi + 0xc]
    __asm fadd dword ptr [asm_d_0c506a4c32]  ; d80594c11110
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x1c  ; fld dword ptr [esi + 0x1c]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xbe __asm _emit 0xbe __asm _emit 0xbe __asm _emit 0xff  ; push 0xffbebebe
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xcc  ; mov ecx, esp
    __asm _emit 0x89 __asm _emit 0x29  ; mov dword ptr [ecx], ebp
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x89 __asm _emit 0x79 __asm _emit 0x04  ; mov dword ptr [ecx + 4], edi
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x08  ; mov dword ptr [ecx + 8], edx
    __asm _emit 0x05 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add eax, 0x131
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x59 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], ebx
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_e4c32947e1
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm push offset asm_d_2cb54f6eb7  ; 68f8c61110
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm call asm_f_d910c0c9be
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fild dword ptr [esp + 0x18]
    __asm _emit 0xd8 __asm _emit 0x6e __asm _emit 0x14  ; fsubr dword ptr [esi + 0x14]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x08  ; fadd dword ptr [esi + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x14  ; fadd dword ptr [esi + 0x14]
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm call asm_f_51dca890c5
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xbe __asm _emit 0xbe __asm _emit 0xbe __asm _emit 0xff  ; push 0xffbebebe
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x2a  ; mov dword ptr [edx], ebp
    __asm _emit 0x89 __asm _emit 0x7a __asm _emit 0x04  ; mov dword ptr [edx + 4], edi
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x08  ; mov dword ptr [edx + 8], eax
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; lea eax, [esp + 0x4c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], ebx
    __asm call asm_f_e4c32947e1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x10  ; fld dword ptr [esi + 0x10]
    __asm fmul dword ptr [asm_d_f2ad7fcd17]  ; d80dc4811110
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x08  ; fadd dword ptr [esi + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x10  ; fld dword ptr [esi + 0x10]
    __asm fmul dword ptr [asm_d_1ccd9aff06]  ; d80df4c61110
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x08  ; fadd dword ptr [esi + 8]
    __asm call asm_f_51dca890c5
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x1c  ; fld dword ptr [esi + 0x1c]
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm call asm_f_51dca890c5
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x2b __asm _emit 0x41 __asm _emit 0x24  ; sub eax, dword ptr [ecx + 0x24]
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x03  ; sub eax, 3
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fild dword ptr [esp + 0x10]
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm call asm_f_51dca890c5
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; fild dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0xd8 __asm _emit 0x46 __asm _emit 0x0c  ; fadd dword ptr [esi + 0xc]
    __asm call asm_f_51dca890c5
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xd0 __asm _emit 0xb0 __asm _emit 0x95 __asm _emit 0xff  ; push 0xff95b0d0
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x3a  ; mov dword ptr [edx], edi
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x04  ; mov dword ptr [edx + 4], ebp
    __asm push offset asm_d_a4b79bf61e  ; 68f0c61110
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x08  ; mov dword ptr [edx + 8], ebx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; mov dword ptr [esp + 0x50], eax
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], eax
    __asm call asm_f_e4c32947e1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x24  ; fld dword ptr [esi + 0x24]
    __asm _emit 0xd8 __asm _emit 0x4e __asm _emit 0x14  ; fmul dword ptr [esi + 0x14]
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; mov ecx, dword ptr [esp + 0x2c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xd0 __asm _emit 0xb0 __asm _emit 0x95 __asm _emit 0xff  ; push 0xff95b0d0
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x03 __asm _emit 0xf8  ; add edi, eax
    __asm _emit 0x03 __asm _emit 0xd8  ; add ebx, eax
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x38  ; mov dword ptr [eax], edi
    __asm _emit 0x89 __asm _emit 0x68 __asm _emit 0x04  ; mov dword ptr [eax + 4], ebp
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x08  ; mov dword ptr [eax + 8], ebx
    __asm push offset asm_d_c8dd59c726  ; 68e8c61110
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], ecx
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_e4c32947e1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x2c  ; fld dword ptr [esi + 0x2c]
    __asm _emit 0xd8 __asm _emit 0x4e __asm _emit 0x14  ; fmul dword ptr [esi + 0x14]
    __asm call asm_f_51dca890c5
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xd0 __asm _emit 0xb0 __asm _emit 0x95 __asm _emit 0xff  ; push 0xff95b0d0
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x03 __asm _emit 0xf8  ; add edi, eax
    __asm _emit 0x89 __asm _emit 0x3a  ; mov dword ptr [edx], edi
    __asm _emit 0x03 __asm _emit 0xd8  ; add ebx, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; mov eax, dword ptr [esp + 0x48]
    __asm _emit 0x89 __asm _emit 0x6a __asm _emit 0x04  ; mov dword ptr [edx + 4], ebp
    __asm push offset asm_d_4e9e09f662  ; 68e0c61110
    __asm _emit 0x89 __asm _emit 0x5a __asm _emit 0x08  ; mov dword ptr [edx + 8], ebx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x0c  ; mov dword ptr [edx + 0xc], eax
    __asm call asm_f_e4c32947e1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x28  ; fld dword ptr [esi + 0x28]
    __asm _emit 0xd8 __asm _emit 0x4e __asm _emit 0x14  ; fmul dword ptr [esi + 0x14]
    __asm call asm_f_51dca890c5
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov edx, dword ptr [esp + 0x2c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xd0 __asm _emit 0xb0 __asm _emit 0x95 __asm _emit 0xff  ; push 0xff95b0d0
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x120
    __asm _emit 0x03 __asm _emit 0xf8  ; add edi, eax
    __asm _emit 0x03 __asm _emit 0xd8  ; add ebx, eax
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x10  ; sub esp, 0x10
    __asm _emit 0x8b __asm _emit 0xcc  ; mov ecx, esp
    __asm _emit 0x89 __asm _emit 0x39  ; mov dword ptr [ecx], edi
    __asm _emit 0x89 __asm _emit 0x69 __asm _emit 0x04  ; mov dword ptr [ecx + 4], ebp
    __asm _emit 0x89 __asm _emit 0x59 __asm _emit 0x08  ; mov dword ptr [ecx + 8], ebx
    __asm push offset asm_d_5d1020070b  ; 68d8c61110
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], edx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm mov ecx, dword ptr [asm_d_91f93b7fdc]  ; 8b0d2cca2a10
    __asm call asm_f_e4c32947e1
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x60  ; add esp, 0x60
    __asm _emit 0xc3  ; ret 
}

// 0x0006ee10
void CScoreboard::Enable()
{
    if (!*(DWORD*)nativeState && *(CDXUTDialog**)(nativeState + 0x34))
    {
        (*(CDXUTDialog**)(nativeState + 0x34))->SetVisible(true);
        (*(CDXUTListBox**)(nativeState + 0x38))->SetEnabled(true);
        (*(CDXUTListBox**)(nativeState + 0x38))->UpdateRects();
        (*(CDXUTListBox**)(nativeState + 0x38))->SetVisible(true);
        UpdateList();
        g_pGame->SetCursorMode(3, FALSE);
        *(DWORD*)nativeState = 1;
    }
}
