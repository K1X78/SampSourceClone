#ifndef SAMP_MENU_H
#define SAMP_MENU_H
#include <stddef.h>
#include <windows.h>
#pragma pack(push, 1)
// Sixteen native DWORDs copied verbatim; only the first thirteen have known uses.
struct CMenuInteraction
{
    DWORD enabled;
    DWORD rows[12];
    DWORD unknown[3];
};
// Native layout; unknown00 and unknown3b2 remain untouched by construction.
class CMenu
{
public:
    BYTE unknown00;
    char title[32];
    char items[12][2][32];
    char columnTitles[2][32];
    float x, y, widths[2];
    BYTE columns;
    CMenuInteraction interaction;
    BYTE unknown3b2[2];
    DWORD handle;
    // 0x00007b30
    // 0x00007b70 scalar deleting destructor
    ~CMenu() {}
    void Hide();
    const char* MS(BYTE row, BYTE column);
    BYTE GetActiveRow();
    void Show();
    CMenu(const char* title, float x, float y, BYTE columns, float width1, float width2, const void* interaction);
    void AddItem(BYTE column, BYTE row, const char* text);
    void SetColumnTitle(BYTE column, const char* text);
    char* GetItem(BYTE column, BYTE row);
    char* GetTitle();
    char* GetColumnTitle(BYTE column);
};
#pragma pack(pop)
typedef char NativeMenuInteractionExtent[(sizeof(CMenuInteraction) == 64) ? 1 : -1];
typedef char NativeMenuExtent[(sizeof(CMenu) == 0x3b8) ? 1 : -1];
typedef char NativeMenuTitleOffset[(offsetof(CMenu, title) == 1) ? 1 : -1];
typedef char NativeMenuItemsOffset[(offsetof(CMenu, items) == 0x21) ? 1 : -1];
typedef char NativeMenuColumnsOffset[(offsetof(CMenu, columnTitles) == 0x321) ? 1 : -1];
typedef char NativeMenuXOffset[(offsetof(CMenu, x) == 0x361) ? 1 : -1];
typedef char NativeMenuWidthsOffset[(offsetof(CMenu, widths) == 0x369) ? 1 : -1];
typedef char NativeMenuColumnCountOffset[(offsetof(CMenu, columns) == 0x371) ? 1 : -1];
typedef char NativeMenuInteractionOffset[(offsetof(CMenu, interaction) == 0x372) ? 1 : -1];
typedef char NativeMenuHandleOffset[(offsetof(CMenu, handle) == 0x3b4) ? 1 : -1];
extern char g_menuItemKeys[24][32];
extern const char g_menuDummy[6];
#endif
