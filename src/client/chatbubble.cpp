#include "chatbubble.h"
#include "game/game.h"
#include "game/playerped.h"
#include "gui.h"
#include "label.h"
#include "main.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x0011bcd0
extern __declspec(selectany) const float g_chatBubbleLineDistanceScale = 0.0125f;
// 0x0011bccc
extern __declspec(selectany) const float g_chatBubbleDistanceBase = 0.065f;
// 0x0011bcc8
extern __declspec(selectany) const float g_chatBubbleHeightLift = 0.2f;

// 0x00066860
CChatBubble::CChatBubble()
{
    memset(entries, 0, sizeof(entries));
}

// 0x00066880
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void OfficialUnused_00066880()
{
}

// 0x00066890
void CChatBubble::Add(WORD player, const char* text, DWORD color, float drawDistance, int lifespan)
{
    if (player >= 1004)
        return;
    memset(&entries[player], 0, sizeof(entries[player]));
    if (strlen(text) > 144)
        return;
    DWORD converted = (color >> 8) | 0xff000000;
    strcpy(entries[player].text, text);
    entries[player].rows = FormatChatBubbleText(entries[player].text, 36, 12);
    entries[player].color = converted;
    entries[player].drawDistance = drawDistance;
    entries[player].lifespan = (DWORD)lifespan;
    entries[player].created = GetTickCount();
    entries[player].active = 1;
}

// 0x00066950
void CChatBubble::Draw()
{
    if (!g_pGame->GetPlayerPed())
        return;
    if (!g_pNetGame)
        return;
    CPlayerPool* players = *(CPlayerPool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 8);
    DWORD now = GetTickCount();
    if (g_deviceLabel)
        g_deviceLabel->Begin();
    for (int player = 0; player < 1004; player++)
    {
        ChatBubbleEntry* entry = &entries[player];
        if (!entry->active)
            continue;
        // Native compares unsigned absolute sums, including tick overflow.
        if (now > entry->created + entry->lifespan)
        {
            entry->active = 0;
            continue;
        }
        if ((WORD)player >= 1004 || !*(DWORD*)((BYTE*)players + 0xfd6 + (WORD)player * 4))
            continue;
        BYTE* slot = *(BYTE**)((BYTE*)players + 0x26 + (WORD)player * 4);
        CRemotePlayer* remote = slot ? *(CRemotePlayer**)(slot + 8) : 0;
        // Preserve inconsistent-record/null remote dereference before validation.
        CPed* ped = *(CPed**)((BYTE*)remote + 4);
        if (!ped || !((BYTE*)remote)[0x1a])
            continue;
        remote = players->GetPlayer((WORD)player);
        ped = *(CPed**)((BYTE*)remote + 4);
        if (!ped)
            continue;
        if (!(ped->GetDistanceToLocalPlayer() <= entry->drawDistance))
            continue;
        CVector bone;
        ped->GetBonePosition(8, &bone);
        CVector position = bone;
        float padding = (entry->rows - 1) * 0.02f;
        float factor = (entry->rows - 1) * g_chatBubbleLineDistanceScale;
        position.z = (ped->GetDistanceToCamera() * (factor + g_chatBubbleDistanceBase) + padding) + position.z + g_chatBubbleHeightLift;
        // Original per-entry draw is unconditional even if Begin was skipped.
        g_deviceLabel->Draw(&position, entry->text, entry->color, TRUE, FALSE);
    }
    if (g_deviceLabel)
        g_deviceLabel->End();
}
