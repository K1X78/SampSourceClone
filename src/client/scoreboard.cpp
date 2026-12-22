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
// 0x0011c6f8
extern __declspec(selectany) const char g_scoreboardCountProbe[] = "Players: 10000";
// 0x0011c708
extern __declspec(selectany) const char g_scoreboardCountFormat[] = "Players: %d";
// 0x0011c194
extern __declspec(selectany) const float g_scoreboardHeaderInset = 5.0f;

// 0x0006e310
void ScoreboardSwapRows(ScoreboardRow* first, ScoreboardRow* second)
{
    ScoreboardRow temporary;
    memcpy(&temporary, first, 45);
    memcpy(first, second, 45);
    memcpy(second, &temporary, 45);
}

// 0x0006e350
// Not called.
void CScoreboard::UnusedStub()
{
}

// 0x0006e360
void CScoreboard::Recalc()
{
    RECT rect;
    GetClientRect(g_inputGameWindow, &rect);
    scale = 1.0f;
    x = (float)rect.right * 0.5f - width * 0.5f;
    y = (float)rect.bottom * 0.5f - height * 0.5f;
}

// 0x0006e3c0
void CScoreboard::GetRect(RECT* rect)
{
    int left = (int)x;
    rect->left = left;
    rect->right = left + (int)width;
    int top = (int)y;
    rect->top = top;
    rect->bottom = top + (int)height;
}

// 0x0006e410
void CScoreboard::Close(bool restoreCursor)
{
    if (enabled && dialog)
    {
        dialog->SetVisible(false);
        list->SetEnabled(false);
        list->SetVisible(false);
        if (restoreCursor)
            g_pGame->SetCursorMode(0, FALSE);
        enabled = FALSE;
    }
}

// 0x0006e460
CScoreboard::CScoreboard(IDirect3DDevice9* device)
{
    this->device = device;
    dialog = 0;
    list = 0;
    unknown3c = 0;
    sortMode = 0;
    playerCount = 0;
    if (!g_pGame || g_chatScreenWidth <= 800)
    {
        width = 640.0f;
        height = 480.0f;
    }
    else
    {
        width = 800.0f;
        height = 600.0f;
    }
    headerHeight = 60.0f;
    unknown20 = 0;
    idWidthRatio = 0.085f;
    scoreWidthRatio = 0.265625f;
    nameWidthRatio = 0.4375f;
    Recalc();
    enabled = FALSE;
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
        g_pNetGame->GetRakClient()->RPC(const_cast<int*>(&g_scoreboardNotificationRpc), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
    }
    Close(true);
}

// 0x0006e760
void CScoreboard::UpdateList()
{
    if (!g_pNetGame)
        return;
    CPlayerPool* players = g_pNetGame->GetPlayerPool();
    if (!players || !enabled || !dialog)
        return;
    int selected = list->GetSelectedIndex(-1);
    CDXUTScrollBar* scroll = list->GetScrollBar();
    int position = scroll->GetTrackPos();
    list->RemoveAllItems();
    players = g_pNetGame->GetPlayerPool();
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
void CScoreboard::Draw()
{
    if (!enabled)
        return;
    if (g_pNetGame)
    {
        CPlayerPool* players = g_pNetGame->GetPlayerPool();
        int count = players->GetCount(FALSE) + 1;
        if (count != playerCount)
        {
            playerCount = count;
            UpdateList();
        }
        g_pNetGame->UpdatePlayersInfo();
    }
    if (dialog)
    {
        if (g_pGame->GetScreenWidth() > 0 && g_pGame->GetScreenHeight() > 0)
            dialog->SetLocation(g_pGame->GetScreenWidth() / 2 - (int)width / 2, g_pGame->GetScreenHeight() / 2 - (int)height / 2);
        dialog->OnRender(10.0f);
    }
    int count = 0;
    if (g_pNetGame)
    {
        if (g_pNetGame->GetPlayerPool())
            count = g_pNetGame->GetPlayerPool()->GetCount(FALSE) + 1;
    }
    char counter[64];
    sprintf(counter, g_scoreboardCountFormat, count);
    RECT rect;
    rect.left = (int)(x + 5.0f);
    rect.top = (int)(y + 5.0f);
    rect.right = (int)(x + width);
    rect.bottom = (int)(y + headerHeight);
    g_deviceFonts->DrawLittleText(0, g_pNetGame->hostName, rect, 0x120, 0xffbebebe, TRUE);
    FontSize size = g_deviceFonts->GetLittleTextScreenSize(g_scoreboardCountProbe, 0);
    float countWidth = (float)size.cx;
    rect.left = (int)(x + (width - countWidth));
    rect.right = (int)(x + width);
    g_deviceFonts->DrawLittleText(0, counter, rect, 0x120, 0xffbebebe, TRUE);
    rect.left = (int)(scale * 10.0f + x);
    rect.right = (int)(scale * 56.0f + x);
    int header = (int)headerHeight;
    rect.top = (int)(header - g_deviceFonts->GetLittleFontHeight() - 3 + y);
    rect.bottom = (int)(header + y);
    g_deviceFonts->DrawLittleText(0, g_scoreboardIdTitle, rect, 0x120, 0xff95b0d0, TRUE);
    rect.left += (int)(idWidthRatio * width);
    rect.right += (int)(idWidthRatio * width);
    g_deviceFonts->DrawLittleText(0, g_scoreboardNameTitle, rect, 0x120, 0xff95b0d0, TRUE);
    rect.left += (int)(nameWidthRatio * width);
    rect.right += (int)(nameWidthRatio * width);
    g_deviceFonts->DrawLittleText(0, g_scoreboardScoreTitle, rect, 0x120, 0xff95b0d0, TRUE);
    rect.left += (int)(scoreWidthRatio * width);
    rect.right += (int)(scoreWidthRatio * width);
    g_deviceFonts->DrawLittleText(0, g_scoreboardPingTitle, rect, 0x120, 0xff95b0d0, TRUE);
}

// 0x0006ee10
void CScoreboard::Enable()
{
    if (!enabled && dialog)
    {
        dialog->SetVisible(true);
        list->SetEnabled(true);
        list->UpdateRects();
        list->SetVisible(true);
        UpdateList();
        g_pGame->SetCursorMode(3, FALSE);
        enabled = TRUE;
    }
}
