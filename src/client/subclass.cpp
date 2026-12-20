#include "chatwindow.h"
#include "deathwindow.h"
#include "cmdprocs.h"
#include "cmdwindow.h"
#include "game/game.h"
#include "gui.h"
#include "main.h"
#include <DXUT.h>
#include <DXUTgui.h>
#include <d3dx9.h>
#include <stdio.h>
#ifdef GetSystemMetrics
#undef GetSystemMetrics
#endif
// 0x0016be84
__declspec(selectany) DWORD g_clientInputOutsideClick;
// 0x0016be88
__declspec(selectany) DWORD g_clientScoreboardOutsideClick;
void ClientToggleWindowedMode();
BOOL ClientHandleKeyRelease(unsigned int key);
BOOL ClientHandleCharacter(unsigned int character);
LRESULT CALLBACK ClientWindowProcedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam);
void ClientRefreshWindowProcedure();
BOOL ClientInstallWindowProcedure();
int ClientFindScreenshotFilename(std::string* path);
int ClientSaveRenderTarget(IDirect3DDevice9* device, const char* filename);
void ClientCaptureScreenshot();
// 0x0011b928
extern __declspec(selectany) const char g_screenshotFilenamePattern[] = "\\screens\\sa-mp-%03i.png";
// 0x0016be78
__declspec(selectany) WNDPROC g_clientPreviousWindowProcedure;

// 0x00060d90
void ClientToggleWindowedMode()
{
    // GTA SA virtual addresses: current mode C97C18, mode table C97C48, change-mode 745C70.
    struct VideoMode
    {
        DWORD unknown[4];
        DWORD windowed;
    };
    int* current = (int*)0xc97c18;
    int mode = *current;
    VideoMode* entry = (VideoMode*)*(DWORD*)0xc97c48 + mode;
    entry->windowed = entry->windowed == 0;
    *current = -1;
    _asm mov eax, 0x745c70
    _asm push mode
    _asm call eax
    _asm add esp, 4
    *current = mode;
}

// 0x00060de0
BOOL ClientHandleKeyRelease(unsigned int key)
{
    switch (key)
    {
        case VK_RETURN:
            if (g_renderDialog && *(DWORD*)(g_renderDialog->nativeState + 0x28))
            {
                g_renderDialog->Close(1);
                return FALSE;
            }
            break;
        case VK_F6:
            if (!g_pInput->GetEnabledState())
                g_pInput->Open();
            else
                g_pInput->Close();
            return FALSE;
        case VK_F7:
            g_pChat->SwitchMode();
            return FALSE;
        // 0x0016be7c
        case VK_F8:
            g_renderScreenshotRequested = 1;
            return FALSE;
        case VK_F9:
            ((CDeathWindow*)g_deviceDeathWindow)->ToggleEnabled();
            return FALSE;
        case VK_PRIOR:
            if (g_pNetGame && g_pChat && !g_pInput->IsActive())
            {
                g_pChat->PageUp();
                return FALSE;
            }
            break;
        case VK_NEXT:
            if (g_pNetGame && g_pChat && !g_pInput->IsActive())
            {
                g_pChat->PageDown();
                return FALSE;
            }
            break;
        case VK_SUBTRACT:
            if (g_clientSettings.debug)
            {
                Commands::SavePositionOnly("");
                return FALSE;
            }
            break;
        case VK_ESCAPE:
            if (g_pInput->GetEnabledState() && !g_pInput->IsActive())
            {
                g_pInput->Close();
                return FALSE;
            }
            break;
        case VK_UP:
            if (g_pInput->GetEnabledState() && !g_pInput->IsActive())
            {
                g_pInput->RecallUp();
                return FALSE;
            }
            break;
        case VK_DOWN:
            if (g_pInput->GetEnabledState() && !g_pInput->IsActive())
                g_pInput->RecallDown();
            break;
    }
    return FALSE;
}

// 0x00061010
BOOL ClientHandleCharacter(unsigned int character)
{
    if (g_pInput && g_pInput->GetEnabledState())
    {
        if (character == 27)
        {
            g_pInput->Close();
            return TRUE;
        }
    }
    else if (g_deviceScoreboard && *(DWORD*)g_deviceScoreboard)
    {
        if (character == 27)
        {
            g_deviceScoreboard->Close(true);
            return TRUE;
        }
    }
    else if (g_renderDialog && *(DWORD*)(g_renderDialog->nativeState + 0x28))
    {
        if (character == 27)
        {
            g_renderDialog->Close(0);
            return TRUE;
        }
    }
    else if ((character == 'T' || character == '`' || character == 't') && g_pInput && (!g_renderDialog || !*(DWORD*)(g_renderDialog->nativeState + 0x28)) &&
             !g_pGame->IsMenuVisible())
    {
        g_pInput->Open();
        return TRUE;
    }
    return FALSE;
}

// 0x000610d0
LRESULT CALLBACK ClientWindowProcedure(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (g_clientIntegrityFailures > 10)
        return 0;
    if (message == WM_ACTIVATEAPP && wparam == 1 && g_pGame && g_gameD3DDevice && !g_pGame->IsMenuVisible() && !g_pGame->GetCursorMode())
        g_gameD3DDevice->ShowCursor(FALSE);
    if (g_pInput)
        g_pInput->MsgProc(message, wparam, lparam);
    if (g_renderDialog)
        g_renderDialog->MsgProc(message, wparam, lparam);
    if (g_renderFirstDialog && g_pInput && g_pInput->GetEnabledState() && !g_pGame->IsMenuVisible())
    {
        if (g_renderFirstDialog->MsgProc(window, message, wparam, lparam))
            return 0;
        if ((message == WM_KEYUP || message == WM_KEYDOWN) && wparam == VK_RETURN)
            return 0;
        if (message == WM_CHAR && wparam == 10)
            return 0;
    }
    else if (g_deviceScoreboard && g_guiScoreboardDialog)
    {
        if (!g_pGame->IsMenuVisible() && message == WM_KEYUP && wparam == VK_TAB)
        {
            if (*(DWORD*)g_deviceScoreboard)
                g_deviceScoreboard->Close(true);
            else if (!g_renderPanel->IsVisible())
                g_deviceScoreboard->Enable();
        }
        if (*(DWORD*)g_deviceScoreboard && !g_pGame->IsMenuVisible())
            g_guiScoreboardDialog->MsgProc(window, message, wparam, lparam);
    }
    if (g_renderSecondDialog && *((BYTE*)g_renderSecondDialog + 0x13) && !g_pGame->IsMenuVisible())
        g_renderSecondDialog->MsgProc(window, message, wparam, lparam);
    if (g_renderDialog && g_guiServerDialog && *(DWORD*)(g_renderDialog->nativeState + 0x28) && !*(DWORD*)g_deviceScoreboard && !g_pInput->GetEnabledState() &&
        !g_pGame->IsMenuVisible() && g_guiServerDialog->MsgProc(window, message, wparam, lparam))
    {
        if (message == WM_CHAR && wparam == VK_ESCAPE && !g_renderDialog->IsInputHidden())
            g_renderDialog->Close(0);
        return 0;
    }
    if (g_deviceObjectEdit)
    {
        if (((CObjectEdit*)g_deviceObjectEdit)->MsgProc(message, wparam, lparam))
            return 0;
        if (*(DWORD*)(g_deviceObjectEdit + 0x80) && message == WM_CHAR && wparam == VK_ESCAPE)
        {
            ((CObjectEdit*)g_deviceObjectEdit)->Disable(FALSE);
            return 0;
        }
    }
    if (g_renderObjectSelection)
    {
        if (g_renderObjectSelection->MsgProc(message, wparam, lparam))
            return 0;
        if (g_renderObjectSelection->enabled && message == WM_CHAR && wparam == VK_ESCAPE)
        {
            g_renderObjectSelection->Enable(FALSE);
            return 0;
        }
    }
    if (g_renderTextDrawSelection)
    {
        if (g_renderTextDrawSelection->MsgProc(message, wparam, lparam))
            return 0;
        if (g_renderTextDrawSelection->enabled && message == WM_CHAR && wparam == VK_ESCAPE)
        {
            g_renderTextDrawSelection->Disable();
            return 0;
        }
    }
    if (g_renderPanel && g_guiPanelDialog && g_renderPanel->IsVisible() && !*(DWORD*)g_deviceScoreboard && !g_pInput->GetEnabledState() && !g_pGame->IsMenuVisible() &&
        g_guiPanelDialog->MsgProc(window, message, wparam, lparam))
        return 0;
    RECT rect;
    switch (message)
    {
        case WM_KEYDOWN:
            if (wparam == VK_ESCAPE)
            {
                if (g_pInput && g_pInput->GetEnabledState())
                    return 0;
                if (g_deviceScoreboard && *(DWORD*)g_deviceScoreboard)
                    return 0;
                if (g_renderDialog && *(DWORD*)(g_renderDialog->nativeState + 0x28))
                    return 0;
                if (g_renderPanel && g_renderPanel->IsVisible())
                    return 0;
                if (g_renderSecondDialog && *((BYTE*)g_renderSecondDialog + 0x13))
                    return 0;
                if (g_deviceObjectEdit && *(DWORD*)(g_deviceObjectEdit + 0x80))
                    return 0;
                if (g_renderObjectSelection && g_renderObjectSelection->enabled)
                    return 0;
                if (g_renderTextDrawSelection && g_renderTextDrawSelection->enabled)
                    return 0;
            }
            break;
        // 0x00060de0
        case WM_KEYUP:
            ClientHandleKeyRelease(wparam);
            break;
        case WM_SETCURSOR:
            if (!g_deviceResetMarker)
            {
                SetCursor(0);
                g_deviceResetMarker = 1;
            }
            return 1;
        case WM_KILLFOCUS:
            if (g_deviceScoreboard && *(DWORD*)g_deviceScoreboard)
                g_deviceScoreboard->Close(true);
            if (g_pInput && g_pInput->GetEnabledState())
                g_pInput->Close();
            if (g_renderSecondDialog && *((BYTE*)g_renderSecondDialog + 0x13))
                g_pGame->SetCursorMode(0, TRUE);
            g_pGame->ProcessInputEnabling();
            break;
        // 0x00061010
        case WM_CHAR:
            ClientHandleCharacter(wparam);
            break;
        case WM_LBUTTONDOWN:
            if (g_deviceScoreboard && *(DWORD*)g_deviceScoreboard)
            {
                int x = (short)LOWORD(lparam), y = (short)HIWORD(lparam);
                g_deviceScoreboard->GetRect(&rect);
                if (x < rect.left || x > rect.right || y < rect.top || y > rect.bottom)
                {
                    g_clientScoreboardOutsideClick = 1;
                    return 0;
                }
            }
            else if (g_pInput && g_pInput->GetEnabledState() && !*(DWORD*)(g_deviceObjectEdit + 0x80) && !g_renderObjectSelection->enabled)
            {
                int x = (short)LOWORD(lparam), y = (short)HIWORD(lparam);
                g_pInput->GetRect((InputRect*)&rect);
                if (x < rect.left || x > rect.right || y < rect.top || y > rect.bottom)
                {
                    g_clientInputOutsideClick = 1;
                    return 0;
                }
            }
            break;
        case WM_SYSKEYUP:
            if (wparam == VK_RETURN)
                ClientToggleWindowedMode();
            break;
        case WM_LBUTTONUP:
            if (g_clientInputOutsideClick)
            {
                if (g_pInput && g_pInput->GetEnabledState())
                    g_pInput->Close();
                g_clientInputOutsideClick = 0;
                return 0;
            }
            if (g_clientScoreboardOutsideClick)
            {
                if (g_deviceScoreboard && *(DWORD*)g_deviceScoreboard)
                    g_deviceScoreboard->Close(true);
                g_clientScoreboardOutsideClick = 0;
                return 0;
            }
            break;
        case WM_MOUSEWHEEL:
            if (g_pInput->GetEnabledState() && g_pChat->GetMode())
            {
                g_pChat->Scroll((short)HIWORD(wparam) / 120);
                return 0;
            }
            break;
    }
    return CallWindowProcA(g_clientPreviousWindowProcedure, window, message, wparam, lparam);
}

// 0x00061940
void ClientRefreshWindowProcedure()
{
    HWND window = g_inputGameWindow;
    if (window)
    {
        g_clientPreviousWindowProcedure = (WNDPROC)GetWindowLongA(window, GWL_WNDPROC);
        if (g_clientPreviousWindowProcedure != ClientWindowProcedure)
            SetWindowLongA(window, GWL_WNDPROC, (LONG)ClientWindowProcedure);
    }
}

// 0x00061970
BOOL ClientInstallWindowProcedure()
{
    HWND window = g_inputGameWindow;
    if (window)
    {
        SetClassLongA(window, GCL_STYLE, GetClassLongA(window, GCL_STYLE) | CS_DBLCLKS);
        HWND current = g_inputGameWindow;
        if (current)
        {
            g_clientPreviousWindowProcedure = (WNDPROC)GetWindowLongA(current, GWL_WNDPROC);
            if (g_clientPreviousWindowProcedure != ClientWindowProcedure)
                SetWindowLongA(current, GWL_WNDPROC, (LONG)ClientWindowProcedure);
        }
        SetWindowTextA(window, "GTA:SA:MP");
        IsWindowUnicode(window);
        return TRUE;
    }
    return FALSE;
}

// 0x00061cf0
int ClientFindScreenshotFilename(std::string* path)
{
    path->assign(ClientGetDataDirectory());
    char candidate[260] = {0};
    int index;
    for (index = 0; index < 1000; index++)
    {
        sprintf(candidate, (*path + g_screenshotFilenamePattern).c_str(), index);
        WIN32_FIND_DATAA data;
        HANDLE found = FindFirstFileA(candidate, &data);
        if (found == INVALID_HANDLE_VALUE)
            break;
        FindClose(found);
    }
    path->assign(candidate);
    // If all names exist, native reports1000 but retains the final999 filename.
    return index;
}
