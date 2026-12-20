#ifndef SAMP_GANGZONEPOOL_H
#define SAMP_GANGZONEPOOL_H
#include <windows.h>
#pragma pack(push, 1)
struct GangZone
{
    float rectangle[4];
    DWORD color, flashColor;
};
class CGangZonePool
{
    GangZone* zones[1024];
    DWORD active[1024];

public:
    CGangZonePool();
    ~CGangZonePool();
    void Create(WORD id, float minX, float minY, float maxX, float maxY, DWORD color);
    void StartFlashing(WORD id, DWORD color);
    void StopFlashing(WORD id);
    void Delete(WORD id);
    void Draw();
};
#pragma pack(pop)
typedef char NativeGangZoneRecordExtent[(sizeof(GangZone) == 24) ? 1 : -1];
typedef char NativeGangZonePoolExtent[(sizeof(CGangZonePool) == 0x2000) ? 1 : -1];
extern BYTE g_gangZoneFlashPhase;
extern DWORD g_gangZoneFlashTick;
#endif
