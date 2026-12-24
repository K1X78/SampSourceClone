#include "main.h"
#include "RakClientInterface.h"
#include "anticheat.h"
#include "audiostream.h"
#include "chatwindow.h"
#include "cmdprocs.h"
#include "cmdwindow.h"
#include "config.h"
#include "d3dhook/ID3DXFontHook.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/game.h"
#include "game/gta_globals.h"
#include "game/hooks.h"
#include "game/model_preview.h"
#include "gui.h"
#include "textdrawselection.h"
#include "game/util.h"
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archive/archive.h"
#include "filehooks.h"
#include <process.h>
#include "game/custommodels.h"
#include <ctype.h>
#include <sys/stat.h>
#include "game/modelfile.h"
#include "net/netgame.h"
#include "net/textdrawpool.h"
#include "Alloc.h"
#include "BitStream.h"
#include "LzmaDec.h"
#include "LzmaLib.h"
#include "exceptions.h"
#include "game/aimstuff.h"
#include "game/animation.h"
#include "game/building_removal.h"
#include "game/keystuff.h"
#include "game/patches.h"
#include "game/playerped.h"
#include "game/scripting.h"
#include "game/textdraw.h"
#include "net/actorpool.h"
#include "net/gangzonepool.h"
#include "net/localplayer.h"
#include "net/menupool.h"
#include "net/pickuppool.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include "playertags.h"
#include "game/vehicle.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <d3dx9math.h>
#include <math.h>
#include "game/quaternion.h"
#include <GetTime.h>
#include "fontrender.h"
#include "text_util.h"
// Client runtime globals, initialization and frame coordination.
// 0x002aca3c
__declspec(selectany) CGame* g_pGame = 0;
// 0x002aca14
__declspec(selectany) CInput* g_pInput = 0;
// 0x002aca10
__declspec(selectany) CChat* g_pChat = 0;
// 0x002aca24
__declspec(selectany) CNetGame* g_pNetGame = 0;
// 0x002abe70
__declspec(selectany) IDirect3DDevice9* g_clientSavedGameDevice;
// 0x002aca40
__declspec(selectany) DWORD g_clientDeviceInitialized;
// 0x002aca44
__declspec(selectany) DWORD g_clientNetworkInitialized;
typedef char NativeNetworkAllocationExtent[(sizeof(CNetGame) == 0x3e2) ? 1 : -1];
typedef char NativeTextDrawSelectionExtent[(sizeof(CTextDrawSelection) == 10) ? 1 : -1];
// 0x002aca60
__declspec(selectany) DWORD g_clientIntegrityFailures;
// 0x002aca64
__declspec(selectany) DWORD g_clientIntegrityFailed;
// 0x002aca68
__declspec(selectany) DWORD g_clientSkipGameFrame;
// 0x002ac9c0
__declspec(selectany) DWORD g_clientQuitRequested;
// 0x002ac9c4
__declspec(selectany) DWORD g_clientQuitStarted;
// 0x00117470
BYTE g_hookHudAspectFix = 0x1;
// 0x00117474: no code reads it
DWORD g_clientUnusedColor = 0x00FF00FF;
DWORD g_clientIntegrityFrameMarker = 0x45;

// 0x000c3a40
IDirect3DDevice9* GameGetCurrentD3DDevice()
{
    return *(IDirect3DDevice9**)0xc97c28;
}

// 0x000c3a50
CTextDrawSelection::CTextDrawSelection()
{
    enabled = 0;
    hoveredId = 0xffff;
    hoverColor = 0xffffffff;
}

// 0x000c3a70
CAudioStream::CAudioStream()
{
    initialized = 0;
}

// 0x000c3a80
void __cdecl ClientStartupThread(void* argument)
{
    (void)argument;
    if (g_pGame)
        g_pGame->InitGame();
    while (*(volatile DWORD*)0xc8d4c0 != 7)
        Sleep(5);
    GameMarkStartupStage();
    g_pGame->StartGame();
    ExitThread(0);
}

// 0x000c3ad0
const char* ClientGetDataDirectory()
{
    return g_clientDataDirectory;
}

// 0x000c3ae0
const char* ClientGetCacheDirectory()
{
    return g_clientCacheDirectory;
}

// 0x000c3af0
void ClientInitializeCacheDirectory()
{
    memset(g_clientCacheDirectory, 0, 261);
    DWORD length = 260, type;
    BYTE configured[261];
    memset(configured, 0, sizeof(configured));
    HKEY key;
    sprintf(g_clientCacheDirectory, "%s\\cache", g_clientDataDirectory);
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\SAMP", 0, KEY_READ, &key) == ERROR_SUCCESS)
    {
        if (RegQueryValueExA(key, "model_cache", 0, &type, configured, &length) == ERROR_SUCCESS)
            strncpy(g_clientCacheDirectory, (const char*)configured, 261);
    }
    // Native does not close key and does not validate value type or copied termination.
    if (!GameFileExists(g_clientCacheDirectory))
        CreateDirectoryA(g_clientCacheDirectory, 0);
    char local[264];
    sprintf(local, "%s\\local", g_clientCacheDirectory);
    if (!GameFileExists(local))
        CreateDirectoryA(local, 0);
}

// 0x000c3c00
const char* CustomModelGetProxy()
{
    memset(g_customProxy, 0, 261);
    HKEY key;
    DWORD length = 260, type;
    // Native intentionally does not close the opened key.
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\SAMP", 0, 0x20019, &key) == ERROR_SUCCESS)
        return RegQueryValueExA(key, "artwork_proxy", 0, &type, (BYTE*)g_customProxy, &length) == 0 ? g_customProxy : 0;
    return 0;
}

// 0x000c3c70
void ClientInitializePaths()
{
    memset(g_clientDataDirectory, 0, 261);
    const char* documents = (const char*)0xc92368; // GTA SA virtual address.
    if (!strlen(documents))
    {
        GetCurrentDirectoryA(261, g_clientDataDirectory);
        return;
    }
    sprintf(g_clientDataDirectory, "%s\\SAMP", documents);
    if (!GameFileExists(g_clientDataDirectory))
        CreateDirectoryA(g_clientDataDirectory, 0);
    char screens[264];
    sprintf(screens, "%s\\screens", g_clientDataDirectory);
    if (!GameFileExists(screens))
        CreateDirectoryA(screens, 0);
    ClientInitializeCacheDirectory();
}

// 0x000c3d30
void GameSetupD3DFog(DWORD enabled)
{
    if (g_hookDisableFog)
        enabled = 0;
    if (g_gameD3DDevice)
    {
        g_gameD3DDevice->SetRenderState(D3DRS_FOGENABLE, enabled);
        g_gameD3DDevice->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        g_gameD3DDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    }
}

// 0x000c3d80
__declspec(naked) void ClientRenderStateHook()
{
    // clang-format off
    __asm {
        mov eax,[esp]
        mov g_clientRenderCaller,eax
        mov eax,[esp+4]
        mov g_clientRenderState,eax
        mov eax,[esp+8]
        mov g_clientRenderValue,eax
        cmp g_clientRenderState,14
        jne forward
        cmp g_clientRenderValue,0
        je fog_off
        push 1
        call GameSetupD3DFog
        add esp,4
        mov g_hookFogEnabled,1
        jmp clear_fog
    fog_off:
        push 0
        call GameSetupD3DFog
        add esp,4
        mov g_hookFogEnabled,0
    clear_fog:
        mov byte ptr [esp+8],0
    forward:
        mov eax,g_clientPreviousRenderState
        jmp eax
    }
    // clang-format on
}

// 0x000c3df0
void ClientInstallRenderStateHook()
{
    // GTA SA VA: 0x00c97b24; capture the engine table once, as native does.
    DWORD hook = (DWORD)ClientRenderStateHook;
    // clang-format off
    __asm {
        mov ebx,0xc97b24
        mov eax,[ebx]
        mov edx,[eax+0x20]
        mov g_clientPreviousRenderState,edx
        mov edx,hook
        mov [eax+0x20],edx
    }
    // clang-format on
}

// 0x000c3e20
void ClientSetRenderState(DWORD state, DWORD value)
{
    // GTA SA virtual address: RenderWare engine pointer, outside samp.dll.
    _asm push value
    _asm push state
    _asm mov ebx, 0xc97b24
    _asm mov eax, [ebx]
    _asm call dword ptr [eax+0x20]
    _asm add esp, 8
}

// 0x000c3e40
DWORD GameRwInvokeEngineSlot24(DWORD first, DWORD second)
{
    // clang-format off
    __asm {
        push second
        push first
        mov ebx,0xc97b24
        mov eax,[ebx]
        call dword ptr [eax+0x24]
        add esp,8
    }
    // clang-format on
}

// 0x000c4ff0
void ClientGameLoop()
{
    _asm pushad
    ClientProcessFrame();
    _asm popad
    if (!g_clientSkipGameFrame)
    {
        _asm mov edx, 0x53e230
        _asm call edx
    }
    if (g_clientSkipGameFrame)
        g_clientSkipGameFrame = 0;
    _asm pushad
    if (g_pGame && !g_pGame->IsMenuVisible() && g_pNetGame && g_pNetGame->GetTextDrawPool())
        g_pNetGame->GetTextDrawPool()->Draw();
    if (g_clientQuitRequested)
    {
        if (GetTickCount() - g_clientQuitStarted > 1000)
        {
            if (g_pNetGame)
            {
                delete g_pNetGame;
                g_pNetGame = 0;
            }
            ExitProcess(0);
        }
        _asm popad
        return;
    }
    if (g_pGame)
        g_pGame->ProcessInputEnabling();
    if (g_clientIntegrityFailures > 10)
        g_clientIntegrityFailed = 1;
    _asm popad
}

// 0x000c3e80
void ClientRequestQuit()
{
    if (g_pNetGame && g_pNetGame->GetState() == 5)
        g_pNetGame->GetRakClient()->Disconnect(500, 0);
    g_clientQuitRequested = 1;
    g_clientQuitStarted = GetTickCount();
}

// 0x000c3ec0
void Settings::GetFromCommandLine(const char* line, char* output)
{
    while (*line == ' ')
        ++line;
    while (*line && *line != ' ' && *line != '-' && *line != '/')
        *output++ = *line++;
    *output = 0;
}

// 0x000c3f10
void Settings::GetFromQuotes(const char* line, char* output)
{
    while (*line != '"')
        ++line;
    ++line;
    while (*line && *line != '"')
        *output++ = *line++;
    *output = 0;
}

// 0x000c3f50
void ClientDeviceObjectsLost()
{
    if (g_devicePlayerTags)
        g_devicePlayerTags->OnLostDevice();
    if (g_deviceFonts)
        g_deviceFonts->OnLostDevice();
    if (g_deviceSpawnScreen)
        g_deviceSpawnScreen->OnLostDevice();
    if (g_deviceLabel)
        g_deviceLabel->OnLostDevice();
    if (g_devicePlateManager)
        g_devicePlateManager->OnLostDevice();
    if (g_deviceMaterialText)
        g_deviceMaterialText->OnLostDevice();
    if (g_pNetGame && g_pNetGame->GetObjectPool())
        g_pNetGame->GetObjectPool()->ShutdownMaterials();
    if (g_deviceDeathWindow && g_deviceDeathWindow->font)
        g_deviceDeathWindow->font->OnLostDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->weaponFont)
        g_deviceDeathWindow->weaponFont->OnLostDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->weaponBackgroundFont)
        g_deviceDeathWindow->weaponBackgroundFont->OnLostDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->auxiliaryFont)
        g_deviceDeathWindow->auxiliaryFont->OnLostDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->auxiliaryBackgroundFont)
        g_deviceDeathWindow->auxiliaryBackgroundFont->OnLostDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->sprite)
        g_deviceDeathWindow->sprite->OnLostDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->smallFont)
        g_deviceObjectEdit->smallFont->OnLostDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->largeFont)
        g_deviceObjectEdit->largeFont->OnLostDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->line)
        g_deviceObjectEdit->line->OnLostDevice();
    if (g_pChat)
        g_pChat->OnLostDevice();
    if (g_pChat && g_pChat->m_pTextSprite)
        g_pChat->m_pTextSprite->OnLostDevice();
    if (g_pChat && g_pChat->m_pSprite)
        g_pChat->m_pSprite->OnLostDevice();
    if (g_pInput && g_pInput->GetEnabledState())
        g_pInput->Close();
    if (g_deviceScoreboard && g_deviceScoreboard->enabled)
        g_deviceScoreboard->Close(true);
    if (g_deviceDialogResources)
        g_deviceDialogResources->OnLostDevice();
    if (g_deviceCursorSurface)
    {
        g_deviceCursorSurface->Release();
        g_deviceCursorSurface = 0;
    }
    g_deviceResetMarker = 0;
    g_hookKeepBuffer = 0;
    if (g_pNetGame)
    {
        if (g_pNetGame->GetVehiclePool())
        {
            g_pNetGame->GetVehiclePool()->licensePlatesReady = FALSE;
            g_pNetGame->GetVehiclePool()->ShutdownLicensePlates();
        }
        if (g_pNetGame && g_pNetGame->GetTextDrawPool())
            g_pNetGame->GetTextDrawPool()->OnLostDevice();
    }
}

// 0x000c41b0
void ClientDeviceObjectsReset()
{
    SetCursor(0);
    if (g_deviceDialogResources)
        g_deviceDialogResources->OnResetDevice();
    if (g_devicePlayerTags)
        g_devicePlayerTags->OnResetDevice();
    if (g_deviceFonts)
        g_deviceFonts->OnResetDevice();
    if (g_deviceSpawnScreen)
        g_deviceSpawnScreen->OnResetDevice();
    if (g_deviceLabel)
        g_deviceLabel->OnResetDevice();
    if (g_devicePlateManager)
        g_devicePlateManager->OnResetDevice();
    if (g_deviceMaterialText)
        g_deviceMaterialText->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->font)
        g_deviceDeathWindow->font->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->weaponFont)
        g_deviceDeathWindow->weaponFont->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->weaponBackgroundFont)
        g_deviceDeathWindow->weaponBackgroundFont->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->auxiliaryFont)
        g_deviceDeathWindow->auxiliaryFont->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->auxiliaryBackgroundFont)
        g_deviceDeathWindow->auxiliaryBackgroundFont->OnResetDevice();
    if (g_deviceDeathWindow && g_deviceDeathWindow->sprite)
        g_deviceDeathWindow->sprite->OnResetDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->smallFont)
        g_deviceObjectEdit->smallFont->OnResetDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->largeFont)
        g_deviceObjectEdit->largeFont->OnResetDevice();
    if (g_deviceObjectEdit && g_deviceObjectEdit->line)
        g_deviceObjectEdit->line->OnResetDevice();
    if (g_pChat)
        g_pChat->OnResetDevice();
    if (g_pChat && g_pChat->m_pTextSprite)
        g_pChat->m_pTextSprite->OnResetDevice();
    if (g_pChat && g_pChat->m_pSprite)
        g_pChat->m_pSprite->OnResetDevice();
    g_gameD3DDevice->CreateOffscreenPlainSurface(32, 32, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &g_deviceCursorSurface, 0);
    D3DXLoadSurfaceFromFileA(g_deviceCursorSurface, 0, 0, "mouse.png", 0, D3DX_FILTER_NONE, 0, 0);
    if (g_deviceCursorSurface)
        g_gameD3DDevice->SetCursorProperties(0, 0, g_deviceCursorSurface);
    if (g_deviceScoreboard)
        g_deviceScoreboard->Recalc();
    if (!g_pGame->IsMenuVisible())
    {
        g_pGame->SetCursorMode(2, FALSE);
        g_pGame->SetCursorMode(0, TRUE);
        g_pGame->ProcessInputEnabling();
    }
    g_hookKeepBuffer = 1;
    if (g_pNetGame)
    {
        CVehiclePool* pool = g_pNetGame->pools->vehicles;
        if (pool)
            pool->licensePlatesReady = TRUE;
    }
}

// 0x000c4420
double __cdecl ClientGetFrameElapsed()
{
    static BOOL frequencyChecked = FALSE;
    static BOOL usePerformanceCounter = FALSE;
    static __int64 frequency = 0;
    if (!frequencyChecked)
    {
        frequencyChecked = TRUE;
        __int64 ticksPerSecond;
        usePerformanceCounter = QueryPerformanceFrequency((LARGE_INTEGER*)&ticksPerSecond);
        if (usePerformanceCounter)
            frequency = ticksPerSecond;
    }
    if (usePerformanceCounter)
    {
        __int64 counter;
        QueryPerformanceCounter((LARGE_INTEGER*)&counter);
        static __int64 previousCounter = counter;
        double elapsed = (double)(counter - previousCounter) / (double)frequency;
        previousCounter = counter;
        return (float)elapsed;
    }
    double seconds = timeGetTime() * 0.001;
    static double previousSeconds = seconds;
    double elapsed = seconds - previousSeconds;
    previousSeconds = seconds;
    return (float)elapsed;
}

// 0x000c4530
DWORD __stdcall GameIntegrityMismatch(DWORD code, DWORD a, DWORD b, DWORD c, DWORD d, DWORD e, DWORD f)
{
    if (g_pNetGame && g_pGame)
    {
        UnFuck((void*)0x541df5, 5);
        memset((void*)0x541df5, 0x90, 5);
        GameDisableMouseCalls();
        GameClearMouseDelta();
        GameUpdateMouse();
        UnFuck((void*)0x6194a0, 1);
        *(BYTE*)0x6194a0 = 0xc3;
        ++g_clientIntegrityFailures;
    }
    return 69;
}

// 0x000c4780
inline IDirect3DDevice9Hook::IDirect3DDevice9Hook() {}

// 0x000c45b0
void Settings::Initialize()
{
    const char* line = GetCommandLineA();
    memset(&g_clientSettings, 0, sizeof(g_clientSettings));
    while (*line)
    {
        if (*line == '-' || *line == '/')
        {
            ++line;
            switch (*line)
            {
                case 'd':
                    g_clientSettings.debug = TRUE;
                    g_clientSettings.online = FALSE;
                    break;
                case 'c':
                    g_clientSettings.online = TRUE;
                    g_clientSettings.debug = FALSE;
                    break;
                case 'z':
                    GetFromCommandLine(++line, g_clientSettings.password);
                    break;
                case 'h':
                    GetFromCommandLine(++line, g_clientSettings.host);
                    break;
                case 'p':
                    GetFromCommandLine(++line, g_clientSettings.port);
                    break;
                case 'n':
                    GetFromCommandLine(++line, g_clientSettings.nickname);
                    break;
                case 'l':
                    GetFromQuotes(++line, g_clientSettings.debugScript);
                    break;
            }
        }
        ++line;
    }
}

// 0x000c46b0
DWORD __cdecl ClientIntegrityFrame(BYTE check)
{
    if (g_clientIntegrityFrameMarker == 69)
    {
        g_clientIntegrityFrameFirst = g_integrityComparisons;
        g_clientIntegrityFramePrevious = g_integrityComparisons;
        g_clientIntegrityFrameMarker = 70;
        return ++g_clientIntegrityFrameCounter;
    }
    if (check)
    {
        if (g_integrityComparisons <= g_clientIntegrityFrameFirst && GameIntegrityMismatch(0x3b, 1, 6, 12, 17, 2, 50) != 69)
            exit(0);
        if (g_clientIntegrityFramePrevious >= g_integrityComparisons && GameIntegrityMismatch(0x3c, 1, 6, 12, 17, 2, 50) != 69)
            exit(0);
        g_clientIntegrityFramePrevious = g_integrityComparisons;
    }
    if (g_clientIntegrityFailures > 5 && GameIntegrityMismatch(0x41, 1, 6, 12, 17, 2, 50) != 69)
        exit(0);
    return ++g_clientIntegrityFrameCounter;
}

// 0x000c4790
void ClientInitializeDeviceAndGui()
{
    if (!g_clientDeviceInitialized)
    {
        ClientInitializePaths();
        sprintf(g_clientConfigFilename, "%s\\sa-mp.cfg", g_clientDataDirectory);
        sprintf(g_clientChatFilename, "%s\\chatlog.txt", g_clientDataDirectory);
        g_pConfig = new CConfig(g_clientConfigFilename);
        timeBeginPeriod(1);
        GameMarkStartupStage();
        ClientInstallWindowProcedure();
        g_clientSavedGameDevice = GameGetCurrentD3DDevice();
        g_gameD3DDevice = g_pGame->GetDevice();
        *(IDirect3DDevice9**)0xc97c28 = new IDirect3DDevice9Hook;
        g_gameD3DDevice->ShowCursor(FALSE);
        g_deviceFonts = new CFonts(g_gameD3DDevice);
        g_pChat = new CChat(g_gameD3DDevice, g_deviceFonts, g_clientChatFilename);
        g_pInput = new CInput(g_gameD3DDevice);
        g_fontOriginalText = (char*)calloc(1, 100001);
        g_fontStrippedText = (char*)calloc(1, 100001);
        if (g_pConfig->GetIntValue("timestamp"))
        {
            CChat* chat = g_pChat;
            chat->m_bTimestamps = true;
            chat->m_bRedraw = TRUE;
        }
        if (g_pConfig->GetIntValue("pagesize"))
            g_pChat->SetPageSize(g_pConfig->GetIntValue("pagesize"));
        if (g_pConfig->GetIntValue("nohudscalefix") == 1)
            g_hookHudAspectFix = 0;
        ClientInitializeDialogResources();
        if (g_clientSettings.online)
        {
            g_deviceDeathWindow = new CDeathWindow(g_gameD3DDevice);
            g_deviceSpawnScreen = new CSpawnScreen(g_gameD3DDevice);
            g_devicePlayerTags = new CPlayerTags(g_gameD3DDevice);
            g_deviceScoreboard = new CScoreboard(g_gameD3DDevice);
            g_renderDialog = new CDialog(g_gameD3DDevice);
            g_renderPanel = new CRenderPanel(g_gameD3DDevice);
            g_renderDownloadWindow = new CDownloadWindow(g_gameD3DDevice);
            g_renderNetStats = new CNetStats(g_gameD3DDevice);
            g_renderServerNetStats = new CSrvNetStats(g_gameD3DDevice);
            g_renderHelp = new CHelpDialog(g_gameD3DDevice);
            g_renderChatBubble = new CChatBubble;
        }
        g_deviceLabel = new CLabel(g_gameD3DDevice);
        g_deviceObjectEdit = new CObjectEdit(g_gameD3DDevice);
        g_renderObjectSelection = new CObjectSelection;
        g_renderTextDrawSelection = new CTextDrawSelection;
        g_devicePlateManager = new CLicensePlate(g_gameD3DDevice);
        g_deviceMaterialText = new CObjectMaterialText(g_gameD3DDevice);
        g_modelPreview = new CModelPreview;
        ClientInitializeGui();
        Commands::Setup();
        ClientInstallRenderStateHook();
        g_pGame->SetMaxStats();
        g_pGame->LetTimeGo(0);
        if (g_clientSettings.debug)
        {
            CCamera* camera = g_pGame->GetCamera();
            camera->Detach();
            camera->Restore();
            g_pGame->EnableHUD(TRUE);
            g_pGame->EnableClock(false);
            if (strlen(g_clientSettings.debugScript))
                DebugScript::Initialize(g_clientSettings.debugScript);
        }
        int limit = g_pConfig->GetIntValue("fpslimit");
        if (!limit)
        {
            g_pConfig->WriteIntValue("fpslimit", 48, FALSE);
            limit = 48;
        }
        if (limit >= 20 && limit <= 90)
            g_pGame->SetFrameLimiter(limit);
        if (!g_pConfig->DoesExist("multicore"))
            g_pConfig->WriteIntValue("multicore", 1, FALSE);
        if (!g_pConfig->GetIntValue("multicore"))
            SetProcessAffinityMask(GetCurrentProcess(), 1);
        g_renderAudioStream = new CAudioStream;
        g_renderAudioStream->Reset();
        g_pGame->SetHeadMovement(g_pConfig->GetIntValue("disableheadmove") == 0);
        g_clientDeviceInitialized = 1;
    }
    else if (!g_clientNetworkInitialized && g_clientSettings.online)
    {
        g_pNetGame = new CNetGame(g_clientSettings.host, atoi(g_clientSettings.port), g_clientSettings.nickname, g_clientSettings.password);
        g_clientNetworkInitialized = 1;
    }
}

// 0x000c4f70
void ClientProcessFrame()
{
    ClientInitializeDeviceAndGui();
    DWORD fog = TRUE;
    if (g_hookDisableFog)
        fog = FALSE;
    if (g_gameD3DDevice)
    {
        g_gameD3DDevice->SetRenderState(D3DRS_FOGENABLE, fog);
        g_gameD3DDevice->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_NONE);
        g_gameD3DDevice->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    }
    if (g_pNetGame)
        g_pNetGame->Process();
    if (g_renderAudioStream)
        g_renderAudioStream->ControlGameRadio();
    if (g_pGame)
        g_pGame->GetAudio()->Process();
}

// 0x000c50c0
BOOL WINAPI ClientDllMain(HINSTANCE module, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        g_clientModule = module;
        Settings::Initialize();
        if (g_clientSettings.debug || g_clientSettings.online)
        {
            SetUnhandledExceptionFilter(ClientExceptionFilter);
            g_gameLoopAddress = (DWORD)ClientGameLoop;
            char archivePath[MAX_PATH];
            GetModuleFileNameA(g_clientModule, archivePath, MAX_PATH);
            int end = strlen(archivePath);
            while (archivePath[end] != '\\')
                --end;
            memcpy(archivePath + end + 1, "samp.saa", 9);
            // Native computes archivePath but opens the relative name below.
            g_pArchive = new SignedArchive;
            if (!g_pArchive->open("samp.saa"))
            {
                // clang-format off
                __asm { int 3 }
                // clang-format on
            }
            AddFontResourceA("gtaweap3.ttf");
            AddFontResourceA("sampaux3.ttf");
            ArchiveInstallFileHooks();
            ArchiveInstallCursorHook();
            g_pGame = new CGame;
            _beginthread(ClientStartupThread, 0, 0);
        }
    }
    else if (reason == DLL_PROCESS_DETACH && (g_clientSettings.debug || g_clientSettings.online))
    {
        ArchiveRemoveHooks();
    }
    return TRUE;
}

// 0x000c5270
extern "C" BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID reserved)
{
    return ClientDllMain(module, reason, reserved);
}
