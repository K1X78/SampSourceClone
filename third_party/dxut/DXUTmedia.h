#ifndef DXUT_MEDIA_H
#define DXUT_MEDIA_H
#include <windows.h>
HRESULT DXUTFindDXSDKMediaFileCch(char* dest, int size, const char* filename);
bool DXUTFindMediaSearchTypicalDirs(char* dest, int size, const char* leaf, char* exePath, char* exeName);
bool DXUTFindMediaSearchParentDirs(char* dest, int size, char* start, char* leaf);
// DXUTmisc.cpp (0x00093290)
char* DXUTMediaSearchPath();
#endif
