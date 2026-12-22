#ifndef SAMP_TEXTDRAW_POOL_H
#define SAMP_TEXTDRAW_POOL_H
#include "game/textdraw.h"
#include <windows.h>
struct RPCParameters;
#pragma pack(push, 1)
class CTextDrawPool
{
    friend void ScrTextDrawSetString(RPCParameters* parameters);
    DWORD active[2304];
    CTextDraw* draws[2304];

public:
    // 0x000177d0
    CTextDraw* Get(WORD id)
    {
        if (id >= 2304)
            return 0;
        if (!active[id])
            return 0;
        return draws[id];
    }
    CTextDrawPool();
    ~CTextDrawPool();
    void Delete(WORD id);
    CTextDraw* Create(WORD id, const TextDrawTransmit* info, const char* text);
    void Draw();
    void CreatePreviews();
    void OnLostDevice();
};
#pragma pack(pop)
typedef char NativeTextDrawPoolExtent[(sizeof(CTextDrawPool) == 0x4800) ? 1 : -1];
#endif
