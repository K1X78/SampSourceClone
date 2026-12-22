#ifndef SAMP_LABELPOOL_H
#define SAMP_LABELPOOL_H
#include "game/entity.h"
#include <stddef.h>
#pragma pack(push, 1)
struct TextLabel
{
    char* text;
    DWORD color;
    CVector position;
    float drawDistance;
    BYTE behindWalls;
    WORD attachedPlayer, attachedVehicle;
    TextLabel* Get();
};
class CLabelPool
{
public:
    // Returns the raw activity DWORD; out-of-range IDs return zero.
    // 0x0000e3c0
    DWORD IsActive(WORD id)
    {
        if (id >= 2048)
            return 0;
        return active[id];
    }
    TextLabel labels[2048];
    DWORD active[2048];
    CLabelPool();
    ~CLabelPool();
    // Native color input is RGBA; attachment flags/IDs are stored raw.
    void Create(WORD id, const char* text, DWORD color, float x, float y, float z, float drawDistance, BYTE behindWalls, WORD player, WORD vehicle);
    BOOL Delete(WORD id);
    void Draw();
};
#pragma pack(pop)
typedef char TextLabelExtent[(sizeof(TextLabel) == 29) ? 1 : -1];
typedef char TextLabelPlayerOffset[(offsetof(TextLabel, attachedPlayer) == 0x19) ? 1 : -1];
typedef char LabelPoolFlagsOffset[(offsetof(CLabelPool, active) == 0xe800) ? 1 : -1];
typedef char LabelPoolExtent[(sizeof(CLabelPool) == 0x10800) ? 1 : -1];
#endif
