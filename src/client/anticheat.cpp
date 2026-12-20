#include "anticheat.h"
#include "game/util.h"
#include "main.h"
#include <stdlib.h>
// 0x0018dc24
__declspec(selectany) DWORD g_integrityVehicleChecksum;
// 0x0018dc28
__declspec(selectany) DWORD g_integrityPedChecksum;
// 0x0018dc2c
__declspec(selectany) DWORD g_integrityComparisons;
// 0x0018dc30
__declspec(selectany) DWORD g_integrityPending;
// 0x0018dc34
__declspec(selectany) BYTE g_integritySuppressCount;
// 0x0009d690
DWORD* GameIntegrityVehicleArray()
{
    DWORD* vehicles;
    _asm mov eax, 0xb74494
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov vehicles, eax
    return vehicles;
}
// 0x0009d6b0
DWORD* GameIntegrityPedArray()
{
    DWORD* peds;
    _asm mov eax, 0xb74490
    _asm mov edx, [eax]
    _asm mov eax, [edx]
    _asm mov peds, eax
    return peds;
}
// 0x0009d6d0
DWORD GameIntegrityXor(const DWORD* data, DWORD count)
{
    DWORD value = 0;
    for (DWORD i = 0; i != count; ++i)
        value ^= data[i];
    return value;
}
// 0x0009d6f0
void GameDeviceIntegrityCycle()
{
    DWORD vehicles = 0, peds = 0;
    DWORD* data;
    if (!g_integrityPending)
    {
        data = GameIntegrityVehicleArray();
        g_integrityVehicleChecksum = data ? GameIntegrityXor(data, 2000) : 0;
        data = GameIntegrityPedArray();
        g_integrityPedChecksum = data ? GameIntegrityXor(data, 500) : 0;
        g_integrityPending = 1;
    }
    else
    {
        data = GameIntegrityVehicleArray();
        if (data)
            vehicles = GameIntegrityXor(data, 2000);
        data = GameIntegrityPedArray();
        if (data)
            peds = GameIntegrityXor(data, 500);
        if (g_integrityVehicleChecksum)
        {
            if (g_integrityVehicleChecksum != vehicles)
            {
                ++g_clientIntegrityFailures;
                if (GameIntegrityMismatch(12, 1, 6, 12, 17, 2, 50) != 69)
                    exit(0);
            }
            if (!g_integritySuppressCount)
                ++g_integrityComparisons;
        }
        if (g_integrityPedChecksum)
        {
            if (g_integrityPedChecksum != peds)
            {
                ++g_clientIntegrityFailures;
                if (GameIntegrityMismatch(11, 1, 6, 12, 17, 2, 50) != 69)
                    exit(0);
            }
            if (!g_integritySuppressCount)
                ++g_integrityComparisons;
        }
        g_integrityPending = 0;
    }
}

// 0x0015548c
extern DWORD g_clientIntegrityFrameMarker;

// 0x002aca78
__declspec(selectany) DWORD g_clientIntegrityFramePrevious;

// 0x002aca7c
__declspec(selectany) DWORD g_clientIntegrityFrameFirst;

// 0x002aca80
__declspec(selectany) DWORD g_clientIntegrityFrameCounter;

// 0x002aca88
__declspec(selectany) double g_clientTimerPreviousSeconds;

// 0x002aca90
__declspec(selectany) __int64 g_clientTimerPreviousCounter;

// 0x002aca98
__declspec(selectany) DWORD g_clientTimerFlags;

// 0x002acaa0
__declspec(selectany) __int64 g_clientTimerFrequency;

// 0x002acaa8
__declspec(selectany) DWORD g_clientTimerUsePerformanceCounter;

// 0x002acaac
__declspec(selectany) DWORD g_clientTimerFrequencyAttempted;

// 0x0011a920
extern __declspec(selectany) const double g_clientTimerUnsignedBias = 4294967296.0;

// 0x0011a930
extern __declspec(selectany) const double g_clientTimerMillisecondScale = 0.001;


// Native clock initialization, QPC delta and multimedia fallback; preserve ST0.

