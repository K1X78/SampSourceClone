#ifndef SAMP_RECOVERED_ANIMATION_H
#define SAMP_RECOVERED_ANIMATION_H
#include <windows.h>
extern char g_animationNames[1812][36];
extern DWORD g_animationKeys[1812];
WORD GameFindAnimation(const char* library, const char* name);
char* GameGetAnimationName(short index);
// One-based index; a miss returns 0xffff in AX.
WORD GameFindAnimationByKey(DWORD key);
DWORD __stdcall GameGetAnimationGroupKey(int group, int animation);
DWORD __stdcall GameAnimationKey(const char* name);
void GameInitializeAnimationKeys();
#endif
