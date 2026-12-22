#ifndef SAMP_GUI_H
#define SAMP_GUI_H
#include "audiostream.h"
#include "chatbubble.h"
#include "deathwindow.h"
#include "dialog.h"
#include "downloadwindow.h"
#include "fontrender.h"
#include "game/debug.h"
#include "helpdialog.h"
#include "label.h"
#include "licenseplate.h"
#include "net/labelpool.h"
#include "net/netgame.h"
#include "net/objectpool.h"
#include "net/textdrawpool.h"
#include "netstats.h"
#include "objectedit.h"
#include "objectmaterialtext.h"
#include "objectselection.h"
#include "playertags.h"
#include "renderpanel.h"
#include "scoreboard.h"
#include "spawnscreen.h"
#include "svrnetstats.h"
#include "textdrawselection.h"
#include <d3dx9.h>
#include <unknwn.h>
#include <windows.h>
class CDXUTDialog;
class CDXUTControl;
extern CDXUTDialog* g_guiScoreboardDialog;
extern CDXUTDialog* g_guiServerDialog;
extern CDXUTDialog* g_guiPanelDialog;
extern CDXUTDialog* g_guiDownloadDialog;
void ClientRefreshGuiFonts();
void ClientInitializeGui();
void CALLBACK ClientGuiScoreboardEvent(UINT event, int id, CDXUTControl* control, void* context);
void CALLBACK ClientGuiInputEvent(UINT event, int id, CDXUTControl* control, void* context);
void CALLBACK ClientGuiSpawnEvent(UINT event, int id, CDXUTControl* control, void* context);
void CALLBACK ClientGuiDialogEvent(UINT event, int id, CDXUTControl* control, void* context);
void CALLBACK ClientGuiPanelEvent(UINT event, int id, CDXUTControl* control, void* context);
void CALLBACK ClientGuiDownloadEvent(UINT event, int id, CDXUTControl* control, void* context);

class CDXUTDialogResourceManager;
extern CPlayerTags* g_devicePlayerTags;
extern CSpawnScreen* g_deviceSpawnScreen;
extern CLabel* g_deviceLabel;
extern CObjectMaterialText* g_deviceMaterialText;
// These unresolved UI prefixes are used for the established resource slots only.
// 0x002aca18
class CDeathWindow;
class CObjectEdit;
extern CDeathWindow* g_deviceDeathWindow;
extern CObjectEdit* g_deviceObjectEdit;
// 0x002ac9dc
extern CScoreboard* g_deviceScoreboard;
extern CDXUTDialogResourceManager* g_deviceDialogResources;
extern IDirect3DSurface9* g_deviceCursorSurface;
extern DWORD g_deviceResetMarker;
void ClientDeviceObjectsLost();
void ClientDeviceObjectsReset();

class CDXUTDialog;
struct IDirect3DDevice9;
class CDXUTDialog;
extern CAudioStream* g_renderAudioStream;
extern CChatBubble* g_renderChatBubble;
extern CDialog* g_renderDialog;
extern CRenderPanel* g_renderPanel;
extern CDownloadWindow* g_renderDownloadWindow;
extern CObjectSelection* g_renderObjectSelection;
extern CTextDrawSelection* g_renderTextDrawSelection;
extern CNetStats* g_renderNetStats;
extern CSrvNetStats* g_renderServerNetStats;
extern CHelpDialog* g_renderHelp;
extern CDXUTDialog* g_renderFirstDialog;
extern CDXUTDialog* g_renderSecondDialog;
extern DWORD g_renderScreenshotRequested;
extern BYTE g_renderShowVehicleInfo;
extern BYTE g_renderMenuWasVisible;
extern IUnknown* g_gameLastReleasedResource;
extern DWORD g_gameDebugStage;
typedef float(__cdecl* GroundHeightFunction)(float x, float y);
extern GroundHeightFunction g_renderGroundHeight;
extern const int g_renderMapClickRpc;
void ClientProcessMenuTransition();
void GameReleaseRenderResource();
void GameDebugDraw();
// Later render/debug dependencies, not production stand-ins.
void ClientCaptureScreenshot();
void ClientDrawPlayerTags();
void ClientDrawLabels();

extern HWND g_gameInputCooperativeWindow;
void GameReacquireInputDevice();

void ClientInitializeDialogResources();
#endif
