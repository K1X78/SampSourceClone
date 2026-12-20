#include "ArchiveFS.h"
#include "filehooks.h"
#include "game/hooks.h"
#include "main.h"
#include <DXUTgui.h>
#include <process.h>
#include <string.h>

// 0x002ac9c8
__declspec(selectany) HMODULE g_clientModule;

// 0x002ac9d4
__declspec(selectany) CArchiveFS* g_pArchive;

// 0x0018dc38
__declspec(selectany) DWORD g_clientStartupMarker;



// 0x0009db90
void GameMarkStartupStage()
{
    g_clientStartupMarker = 1;
    // Emits no code: the reference makes this unit, linked before fontrender,
    // carry the out-of-line SetBackgroundColors copy, as samp.dll places it.
    if (0)
        ((CDXUTDialog*)0)->SetBackgroundColors(0);
}

