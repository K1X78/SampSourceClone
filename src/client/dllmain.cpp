#include "archive/archive.h"
#include "filehooks.h"
#include "game/hooks.h"
#include "main.h"
#include <process.h>
#include <string.h>

// 0x002ac9c8
__declspec(selectany) HMODULE g_clientModule;

// 0x002ac9d4
__declspec(selectany) SignedArchive* g_pArchive;

// 0x0014fda4
__declspec(selectany) DWORD g_clientStartupMarker;



// 0x0009dd50
void GameMarkStartupStage()
{
    g_clientStartupMarker = 1;
}

