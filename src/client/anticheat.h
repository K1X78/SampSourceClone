#ifndef SAMP_ANTICHEAT_H
#define SAMP_ANTICHEAT_H
#include <windows.h>
extern DWORD g_integrityVehicleChecksum;
extern DWORD g_integrityPedChecksum;
extern DWORD g_integrityComparisons;
extern DWORD g_integrityPending;
extern BYTE g_integritySuppressCount;
DWORD* GameIntegrityVehicleArray();
DWORD* GameIntegrityPedArray();
DWORD GameIntegrityXor(const DWORD* data, DWORD count);
// Seven DWORD words are supplied by reviewed callers; native body ignores them.
DWORD __stdcall GameIntegrityMismatch(DWORD code, DWORD a, DWORD b, DWORD c, DWORD d, DWORD e, DWORD f);
void GameDeviceIntegrityCycle();
// Native ST0 result retains its extended precision until the caller stores it.
double __cdecl ClientGetFrameElapsed();
DWORD __cdecl ClientIntegrityFrame(BYTE check);
extern DWORD g_clientIntegrityFrameMarker;
extern DWORD g_clientIntegrityFramePrevious;
extern DWORD g_clientIntegrityFrameFirst;
extern DWORD g_clientIntegrityFrameCounter;
#endif
