#ifndef SAMP_LABEL_H
#define SAMP_LABEL_H
#include "game/entity.h"
#include "game/scripting.h"
#include <d3dx9.h>
#pragma pack(push, 1)
class CLabel
{
public:
    CLabel(IDirect3DDevice9* device);
    ~CLabel();
    IDirect3DDevice9* device;
    ID3DXSprite* sprite;
    void OnLostDevice();
    void OnResetDevice();
    BOOL HasLineOfSight(float x, float y, float z);
    void Begin();
    void End();
    void Draw(const CVector* position, const char* text, DWORD color, BOOL shadow, BYTE status);
};
#pragma pack(pop)
extern const Scripting::OpcodeInfo g_labelLineOfSightCommand;
#endif
