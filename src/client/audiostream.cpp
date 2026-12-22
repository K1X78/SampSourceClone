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
BOOL CAudioStream::Stop(bool wait)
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
void __cdecl AudioStreamSwapYZNegateX(const CVector* input, CVector* output)
{
    output->x = -input->x;
    output->y = input->z;
    output->z = input->y;
}

// 0x00066630
void __cdecl AudioStreamSwapNegateYZ(const CVector* input, CVector* output)
{
    output->x = input->x;
    output->y = -input->z;
    output->z = -input->y;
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
void CAudioStream::Update3D()
{
    CPed* ped = g_pGame->GetPlayerPed();
    if (!ped)
        return;
    AudioStreamAim camera = *(AudioStreamAim*)ped->GetCameraAim();
    CVector front, source;
    {
        AudioStreamAim aim = camera;
        AudioStreamSwapNegateYZ(&aim.front, &source);
        front = source;
        AudioStreamSwapYZNegateX(&aim.source, &source);
    }
    CVector listener = source;
    AudioStreamSwapYZNegateX(&g_audioStreamPosition, &source);
    CVector velocity;
    memset(&velocity, 0, sizeof(velocity));
    if (ped->IsInVehicle())
    {
        AudioStreamBackend* vehicle = (AudioStreamBackend*)ped->GetVehicle();
        if (!vehicle)
            return;
        velocity.x = vehicle->moveSpeed.x;
        velocity.y = vehicle->moveSpeed.y;
        velocity.z = vehicle->moveSpeed.z;
    }
    else
    {
        AudioStreamBackend* backend = (AudioStreamBackend*)ped->GetGtaActor();
        velocity.x = backend->moveSpeed.x;
        velocity.y = backend->moveSpeed.y;
        velocity.z = backend->moveSpeed.z;
    }
    BASS_Set3DFactors(1.0f, 1.0f, 2.0f);
    BASS_Set3DPosition(0, (const BASS_3DVECTOR*)&velocity, (const BASS_3DVECTOR*)&front, 0);
    if (g_audioStreamHandle && g_audioStreamSpatial)
    {
        CVector offset;
        offset.x = listener.x - source.x;
        offset.y = listener.y - source.y;
        offset.z = listener.z - source.z;
        g_pChat->AddDebugMessage(g_audioStreamOffsetFormat, offset.x, offset.y, offset.z);
        if (!BASS_ChannelSet3DAttributes(g_audioStreamHandle, 1, 10.0f, 100.0f, 360, 360, 1.0f))
            g_pChat->AddDebugMessage(g_audioStreamAttributesError);
        if (!BASS_ChannelSet3DPosition(g_audioStreamHandle, (const BASS_3DVECTOR*)&offset, 0, 0))
            g_pChat->AddDebugMessage(g_audioStreamPositionError);
    }
    BASS_Apply3D();
}

