#include "audiostream.h"
#include "bass.h"
#include "config.h"
#include "game/game.h"
#include "main.h"
// 0x0016c7cc
__declspec(selectany) DWORD g_audioStreamHandle;
// 0x001407b0
char g_audioStreamAgent[10] = "SA-MP/0.3";
void __cdecl AudioStreamSwapYZNegateX(const CVector* input, CVector* output);
void __cdecl AudioStreamSwapNegateYZ(const CVector* input, CVector* output);

// 0x0016c7d0
__declspec(selectany) BYTE g_audioStreamRadioActive;

#include "fontrender.h"
#include "game/entity.h"
#include "game/gta_globals.h"
#include "gui.h"
#include <stdio.h>
#include <string.h>
// 0x0016c5c0
__declspec(selectany) char g_audioStreamTitle[257];
// 0x0016c3b0
__declspec(selectany) char g_audioStreamStation[257];
// 0x0011bbf0
extern __declspec(selectany) const char g_audioStreamInfoFormat[8] = "%s - %s";

#include <stdlib.h>
// 0x001407ba
BYTE g_audioStreamStopRequested = 1;
// 0x0011bc08
extern __declspec(selectany) const char g_audioStreamIcyTitleMarker[14] = "StreamTitle='";
// 0x0011bc00
extern __declspec(selectany) const char g_audioStreamArtistMarker[8] = "artist=";
// 0x0011bbf8
extern __declspec(selectany) const char g_audioStreamTitleMarker[7] = "title=";
// 0x001185d8
extern __declspec(selectany) const char g_audioStreamStringFormat[3] = "%s";

#include "chatwindow.h"
#include "game/playerped.h"
#include "game/quaternion.h"
#include "game/util.h"
#include <process.h>
#include "NetworkTypes.h"
// MSVC CRT conversion helper, supplied by selected static runtime.
// 0x000f9324
extern "C" __int64 __cdecl _ftol2();
// 0x0016c4b8
__declspec(selectany) char g_audioStreamUrl[257];
// 0x0016c6c8
__declspec(selectany) char g_audioStreamStationUrl[257];
// 0x0016c7d4
__declspec(selectany) CVector g_audioStreamPosition;
// 0x0016c7e0
__declspec(selectany) BYTE g_audioStreamSpatial;
// 0x001407bc
float g_audioStreamRadius = 5e+01f;
// 0x0011bbec
extern __declspec(selectany) const float g_audioStreamVolumeScale = 7000.0f;
// 0x0011bc18
extern __declspec(selectany) const float g_audioStreamSpatialVolumeScale = 8000.0f;
// 0x0011bc28
extern __declspec(selectany) const char g_audioStreamStationMarker[10] = "icy-name:";
// 0x0011bc1c
extern __declspec(selectany) const char g_audioStreamStationUrlMarker[9] = "icy-url:";
// 0x0011bc48
extern __declspec(selectany) const char g_audioStreamMessageOffKey[12] = "audiomsgoff";
// 0x0011bc34
extern __declspec(selectany) const char g_audioStreamMessageFormat[17] = "Audio stream: %s";

// 0x0011bc98
extern __declspec(selectany) const char g_audioStreamOffsetFormat[45] = "BASS_ChannelSet3DAttributes offset: %f %f %f";
// 0x0011bc74
extern __declspec(selectany) const char g_audioStreamAttributesError[34] = "BASS_ChannelSet3DAttributes Error";
// 0x0011bc54
extern __declspec(selectany) const char g_audioStreamPositionError[32] = "BASS_ChannelSet3DPosition Error";

// 0x00065f00
BOOL CAudioStream::Reset()
{
    g_audioStreamHandle = 0;
    BASS_Free();
    if (BASS_Init(-1, 44100, 0, 0, 0))
    {
        BASS_SetConfigPtr(16, g_audioStreamAgent);
        DWORD volume = (DWORD)(__int64)(g_pGame->GetAudio()->GetRadioVolume() * 7000.0f);
        BASS_SetConfig(5, volume);
        BASS_SetConfig(21, 1);
        BASS_SetConfig(11, 10000);
        if (!g_pConfig->DoesExist("audioproxyoff"))
            g_pConfig->WriteIntValue("audioproxyoff", 0, FALSE);
        if (g_pConfig->GetIntValue("audioproxyoff"))
            BASS_SetConfigPtr(17, 0);
        BASS_SetEAXParameters(-1, 0.0f, -1.0f, -1.0f);
        initialized = 1;
        return TRUE;
    }
    return FALSE;
}

// 0x00065fe0
// Out of line in samp.dll: Play calls it rather than expanding it.
__declspec(noinline) BOOL CAudioStream::Stop(bool wait)
{
    if (!initialized)
        return FALSE;
    if (!g_audioStreamRadioActive)
        return FALSE;
    g_audioStreamStopRequested = 1;
    while (wait && g_audioStreamRadioActive)
        Sleep(2);
    BASS_StreamFree(g_audioStreamHandle);
    g_audioStreamHandle = 0;
    return TRUE;
}

// 0x00066040
void CAudioStream::ReadMetadata()
{
    memset(g_audioStreamTitle, 0, 257);
    const char* tags = BASS_ChannelGetTags(g_audioStreamHandle, 5);
    if (tags)
    {
        const char* title = strstr(tags, g_audioStreamIcyTitleMarker);
        if (title)
        {
            char* copy = _strdup(title + 13);
            // Original assumes allocation and a trailing quote/semicolon are present.
            char* separator = strchr(copy, ';');
            separator[-1] = 0;
            _snprintf(g_audioStreamTitle, 256, g_audioStreamStringFormat, copy);
            free(copy);
        }
        return;
    }
    tags = BASS_ChannelGetTags(g_audioStreamHandle, 2);
    if (!tags)
        return;
    const char *artist = 0, *title = 0;
    for (const char* cursor = tags; *cursor; cursor += strlen(cursor) + 1)
    {
        if (!_strnicmp(cursor, g_audioStreamArtistMarker, 7))
            artist = cursor + 7;
        if (!_strnicmp(cursor, g_audioStreamTitleMarker, 6))
            title = cursor + 6;
    }
    if (artist)
        _snprintf(g_audioStreamTitle, 256, g_audioStreamInfoFormat, artist, title);
    else if (title)
        _snprintf(g_audioStreamTitle, 256, g_audioStreamStringFormat, title);
}

// 0x00066170
void CALLBACK CAudioStream::MetadataSync(DWORD, DWORD, DWORD, void*)
{
    ReadMetadata();
}


// 0x00066180
void __cdecl CAudioStream::Worker(void*)
{
    g_audioStreamRadioActive = 1;
    if (g_audioStreamHandle)
    {
        BASS_ChannelStop(g_audioStreamHandle);
        g_audioStreamHandle = 0;
    }
    g_audioStreamHandle = BASS_StreamCreateURL(g_audioStreamUrl, 0, 0x940000, 0, 0);
    BASS_ChannelPlay(g_audioStreamHandle, FALSE);
    memset(g_audioStreamStation, 0, 257);
    memset(g_audioStreamStationUrl, 0, 257);
    const char* tags = BASS_ChannelGetTags(g_audioStreamHandle, 4);
    if (!tags)
        tags = BASS_ChannelGetTags(g_audioStreamHandle, 3);
    if (tags)
        while (*tags)
        {
            if (!_strnicmp(tags, g_audioStreamStationMarker, 9))
                _snprintf(g_audioStreamStation, 256, g_audioStreamStringFormat, tags + 9);
            if (!_strnicmp(tags, g_audioStreamStationUrlMarker, 8))
                _snprintf(g_audioStreamStationUrl, 256, g_audioStreamStringFormat, tags + 8);
            tags += strlen(tags) + 1;
        }
    ReadMetadata();
    BASS_ChannelSetSync(g_audioStreamHandle, 4, 0, MetadataSync, 0);
    BASS_ChannelSetSync(g_audioStreamHandle, 12, 0, MetadataSync, 0);
    HWND window;
    while (!*(volatile BYTE*)&g_audioStreamStopRequested)
    {
        BASS_StreamGetFilePosition(g_audioStreamHandle, 4);
        if (!g_pGame->IsMenuVisible() && (window = g_inputGameWindow, GetForegroundWindow() == window))
        {
            if (g_audioStreamSpatial)
            {
                int baseVolume = (int)(g_pGame->GetAudio()->GetRadioVolume() * g_audioStreamSpatialVolumeScale);
                int volume = 0;
                CPed* ped = g_pGame->GetPlayerPed();
                if (ped)
                {
                    float distance = ped->GetDistanceToPoint(g_audioStreamPosition.x, g_audioStreamPosition.y, g_audioStreamPosition.z);
                    if (distance < g_audioStreamRadius)
                        volume = (int)((1.0f - distance / g_audioStreamRadius) * baseVolume);
                }
                BASS_SetConfig(5, volume);
            }
            else
                BASS_SetConfig(5, (int)(g_pGame->GetAudio()->GetRadioVolume() * 7000.0f));
        }
        else
            BASS_SetConfig(5, 0);
        Sleep(20);
    }
    BASS_ChannelStop(g_audioStreamHandle);
    g_audioStreamHandle = 0;
    g_audioStreamRadioActive = 0;
}

// 0x000663e0
BOOL CAudioStream::Play(const char* url, float x, float y, float z, float radius, bool spatial)
{
    if (!initialized)
        return FALSE;
    Stop(true);
    if (g_audioStreamHandle)
    {
        BASS_ChannelStop(g_audioStreamHandle);
        g_audioStreamHandle = 0;
    }
    if (g_pGame->GetAudio()->GetRadioVolume() <= 0.0f)
        return FALSE;
    memset(g_audioStreamUrl, 0, 257);
    strncpy(g_audioStreamUrl, url, 256);
    memset(g_audioStreamTitle, 0, 257);
    memset(g_audioStreamStation, 0, 257);
    memset(g_audioStreamStationUrl, 0, 257);
    g_audioStreamPosition.x = x;
    g_audioStreamPosition.y = y;
    g_audioStreamPosition.z = z;
    g_audioStreamRadius = radius;
    g_audioStreamSpatial = spatial;
    if (!g_pConfig->GetIntValue(g_audioStreamMessageOffKey))
        g_pChat->AddInfoMessage(g_audioStreamMessageFormat, g_audioStreamUrl);
    g_audioStreamStopRequested = 0;
    _beginthread(Worker, 0, 0);
    return TRUE;
}

// 0x00066500
void CAudioStream::ControlGameRadio()
{
    if (initialized && g_audioStreamRadioActive)
    {
        g_pGame->GetAudio()->StartRadio(-1);
        g_pGame->GetAudio()->StopRadio();
    }
}

// 0x00066530
void CAudioStream::DrawInfo()
{
    if (!initialized || !g_audioStreamRadioActive)
        return;
    char text[257];
    memset(text, 0, 257);
    if (!strlen(g_audioStreamTitle) || !strlen(g_audioStreamStation))
        return;
    _snprintf(text, 256, g_audioStreamInfoFormat, g_audioStreamTitle, g_audioStreamStation);
    // GTA SA virtual addresses: screen height0x00c17048, width0x00c17044.
    DWORD height = *(DWORD*)0xc17048, width = (DWORD)g_chatScreenWidth;
    RECT rect;
    rect.left = 15;
    rect.top = (LONG)(height - 20);
    rect.bottom = rect.top + 30;
    rect.right = (LONG)width;
    g_deviceFonts->DrawLittleText(0, text, rect, 0x100, 0x99ffffff, FALSE);
}

// 0x00066610
__declspec(noinline) void __cdecl AudioStreamSwapYZNegateX(const CVector* input, CVector* output)
{
    output->x = -input->x;
    output->y = input->z;
    output->z = input->y;
}

// 0x00066630
__declspec(noinline) void __cdecl AudioStreamSwapNegateYZ(const CVector* input, CVector* output)
{
    // clang-format off
    __asm {
        mov eax,input
        mov edx,dword ptr [eax]
        mov ecx,output
        mov dword ptr [ecx],edx
        fld dword ptr [eax+8]
        fchs
        fstp dword ptr [ecx+4]
        fld dword ptr [eax+4]
        fchs
        fstp dword ptr [ecx+8]
    }
    // clang-format on
}

struct AudioStreamBackend
{
    BYTE unknown0[0x44];
    CVector moveSpeed;
};
struct AudioStreamAim
{
    CVector front, source;
};
// 0x00066650
extern "C" char asm_d_01ed255999[];
#pragma comment(linker, "/alternatename:_asm_d_01ed255999=?g_audioStreamHandle@@3KA") // @0x1016c7cc
extern "C" char asm_d_2c13970098[];
#pragma comment(linker, "/alternatename:_asm_d_2c13970098=?g_audioStreamPosition@@3UCVector@@A") // @0x1016c7d4
extern "C" char asm_d_4923ac36f1[];
#pragma comment(linker, "/alternatename:_asm_d_4923ac36f1=?g_audioStreamSpatial@@3EA") // @0x1016c7e0
extern "C" char asm_d_5391416052[];
#pragma comment(linker, "/alternatename:_asm_d_5391416052=?g_audioStreamOffsetFormat@@3QBDB") // @0x1011bc98
extern "C" char asm_d_6075712680[];
#pragma comment(linker, "/alternatename:_asm_d_6075712680=?g_audioStreamPositionError@@3QBDB") // @0x1011bc54
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" char asm_d_db4f7057d0[];
#pragma comment(linker, "/alternatename:_asm_d_db4f7057d0=?g_audioStreamAttributesError@@3QBDB") // @0x1011bc74
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0c7a3c0f04();
#pragma comment(linker, "/alternatename:_asm_f_0c7a3c0f04=?GetVehicle@CPed@@QAEPAXXZ")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_250889aee9();
#pragma comment(linker, "/alternatename:_asm_f_250889aee9=_BASS_Set3DFactors@12")
extern "C" void asm_f_4451d7caff();
#pragma comment(linker, "/alternatename:_asm_f_4451d7caff=_BASS_ChannelSet3DPosition@16")
extern "C" void asm_f_5d60dfc6aa();
#pragma comment(linker, "/alternatename:_asm_f_5d60dfc6aa=?AudioStreamSwapYZNegateX@@YAXPBUCVector@@PAU1@@Z")
extern "C" void asm_f_68d7ffb883();
#pragma comment(linker, "/alternatename:_asm_f_68d7ffb883=_BASS_Set3DPosition@16")
extern "C" void asm_f_6bbf15e1c9();
#pragma comment(linker, "/alternatename:_asm_f_6bbf15e1c9=?GetCameraAim@CPed@@QAEPAUCameraAim@@XZ")
extern "C" void asm_f_83a541f301();
#pragma comment(linker, "/alternatename:_asm_f_83a541f301=_BASS_ChannelSet3DAttributes@28")
extern "C" void asm_f_949049cbc8();
#pragma comment(linker, "/alternatename:_asm_f_949049cbc8=_BASS_Apply3D@0")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_dc8c381ebb();
#pragma comment(linker, "/alternatename:_asm_f_dc8c381ebb=?AudioStreamSwapNegateYZ@@YAXPBUCVector@@PAU1@@Z")
__declspec(naked) void CAudioStream::Update3D()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x48  ; sub esp, 0x48
    __asm _emit 0x56  ; push esi
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xe5 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006684e
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6bbf15e1c9
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x04  ; mov edx, dword ptr [eax + 4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ecx
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], edx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x0c  ; mov edx, dword ptr [eax + 0xc]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], ecx
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x10  ; mov ecx, dword ptr [eax + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], edx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x14  ; mov edx, dword ptr [eax + 0x14]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], edx
    __asm call asm_f_dc8c381ebb
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], edx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; lea eax, [esp + 0x40]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; mov dword ptr [esp + 0x58], ecx
    __asm call asm_f_5d60dfc6aa
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm push offset asm_d_2c13970098  ; 68d4c71610
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; mov dword ptr [esp + 0x48], eax
    __asm call asm_f_5d60dfc6aa
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], edx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x18  ; add esp, 0x18
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edx
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x22  ; je 0x10066734
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_0c7a3c0f04
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x2d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1006684e
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x44  ; mov ecx, dword ptr [eax + 0x44]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x48  ; mov edx, dword ptr [eax + 0x48]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x4c  ; mov eax, dword ptr [eax + 0x4c]
    __asm _emit 0xeb __asm _emit 0x17  ; jmp 0x1006674b
    __asm _emit 0x8b __asm _emit 0xb6 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esi + 0x2a4]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x44  ; mov ecx, dword ptr [esi + 0x44]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x48  ; mov edx, dword ptr [esi + 0x48]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x4c  ; mov eax, dword ptr [esi + 0x4c]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x40  ; push 0x40000000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm call asm_f_250889aee9
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_68d7ffb883
    __asm mov eax, dword ptr [asm_d_01ed255999]  ; a1ccc71610
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xc6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10066849
    __asm mov al, byte ptr [asm_d_4923ac36f1]  ; a0e0c71610
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10066849
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x04  ; fsub dword ptr [esp + 4]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x18  ; sub esp, 0x18
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x34  ; fstp dword ptr [esp + 0x34]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; fld dword ptr [esp + 0x44]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x20  ; fsub dword ptr [esp + 0x20]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; fld dword ptr [esp + 0x48]
    __asm _emit 0xd8 __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x24  ; fsub dword ptr [esp + 0x24]
    __asm _emit 0xd9 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3c  ; fst dword ptr [esp + 0x3c]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; fld dword ptr [esp + 0x38]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; fld dword ptr [esp + 0x34]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm push offset asm_d_5391416052  ; 6898bc1110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_9d585b9562
    __asm mov ecx, dword ptr [asm_d_01ed255999]  ; 8b0dccc71610
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x20  ; add esp, 0x20
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x68 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x168
    __asm _emit 0x68 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x168
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xc8 __asm _emit 0x42  ; push 0x42c80000
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x41  ; push 0x41200000
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_83a541f301
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x14  ; jne 0x1006681c
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm push offset asm_d_db4f7057d0  ; 6874bc1110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_9d585b9562
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm mov ecx, dword ptr [asm_d_01ed255999]  ; 8b0dccc71610
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_4451d7caff
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x14  ; jne 0x10066849
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm push offset asm_d_6075712680  ; 6854bc1110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_9d585b9562
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm call asm_f_949049cbc8
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x48  ; add esp, 0x48
    __asm _emit 0xc3  ; ret 
}

