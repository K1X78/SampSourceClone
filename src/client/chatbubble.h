#ifndef SAMP_CHATBUBBLE_H
#define SAMP_CHATBUBBLE_H
#include <stddef.h>
#include <windows.h>
#pragma pack(push, 1)
struct ChatBubbleEntry
{
    BOOL active;
    char text[256];
    DWORD created, lifespan, color;
    float drawDistance;
    int rows;
};
class CChatBubble
{
public:
    ChatBubbleEntry entries[1004];
    CChatBubble();
    void UnusedStub();
    // Clearing precedes length validation; color input is RGBA.
    void Add(WORD player, const char* text, DWORD color, float drawDistance, int lifespan);
    void Draw();
};
#pragma pack(pop)
typedef char ChatBubbleEntryExtent[(sizeof(ChatBubbleEntry) == 280) ? 1 : -1];
typedef char ChatBubbleCreatedOffset[(offsetof(ChatBubbleEntry, created) == 0x104) ? 1 : -1];
typedef char ChatBubbleExtent[(sizeof(CChatBubble) == 0x44a20) ? 1 : -1];
// Mutates the caller buffer; valid length<=512 does not bound resulting length.
int FormatChatBubbleText(char* text, int width, int tolerance);
extern const float g_chatBubbleLineDistanceScale;
extern const float g_chatBubbleDistanceBase;
extern const float g_chatBubbleHeightLift;
#endif
