#ifndef SAMP_SCOREBOARD_H
#define SAMP_SCOREBOARD_H
#include <DXUTgui.h>
#include <d3dx9.h>
#pragma pack(push, 1)
struct ScoreboardRow
{
    DWORD color;
    char name[29];
    DWORD id;
    int score;
    DWORD ping;
};
class CScoreboard
{
public:
    BOOL enabled;
    int playerCount;
    float x, y, scale, width, height, headerHeight;
    DWORD unknown20;
    float idWidthRatio, scoreWidthRatio, nameWidthRatio;
    IDirect3DDevice9* device;
    CDXUTDialog* dialog;
    CDXUTListBoxDL* list;
    DWORD unknown3c;
    int sortMode;
    CScoreboard(IDirect3DDevice9* device);
    // 0x0001e250
    BOOL IsEnabled() { return enabled; }
    void Recalc();
    void GetRect(RECT* rect);
    void UnusedStub();
    void Close(bool restoreCursor);
    void Enable();
    void ResetDialogControls(CDXUTDialog* parent);
    void SendNotification();
    void UpdateList();
    void Draw();
};
#pragma pack(pop)
typedef char ScoreboardExtent[(sizeof(CScoreboard) == 0x44) ? 1 : -1];
typedef char ScoreboardRowExtent[(sizeof(ScoreboardRow) == 45) ? 1 : -1];
void ScoreboardSwapRows(ScoreboardRow* first, ScoreboardRow* second);
extern const int g_scoreboardNotificationRpc;
extern const char g_scoreboardSignedFormat[];
extern const char g_scoreboardUnsignedFormat[];
extern const char g_scoreboardPingTitle[];
extern const char g_scoreboardScoreTitle[];
extern const char g_scoreboardNameTitle[];
extern const char g_scoreboardIdTitle[];
extern const char g_scoreboardCountProbe[];
extern const char g_scoreboardCountFormat[];
extern const float g_scoreboardHeaderInset;
#endif
