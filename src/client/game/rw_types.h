#ifndef SAMP_GAME_RW_TYPES_H
#define SAMP_GAME_RW_TYPES_H
#include <stddef.h>
#include <windows.h>
// RenderWare 3.6 objects as GTA SA lays them out in memory; unknownXX covers
// the bytes at offset 0xXX that the client doesn't use.
enum RwObjectType
{
    RW_OBJECT_ATOMIC = 1,
    RW_OBJECT_CLUMP = 2
};

enum RpGeometryFlag
{
    RP_GEOMETRY_PRELIT = 0x08,
    RP_GEOMETRY_MODULATE_MATERIAL_COLOR = 0x40
};

struct RwObject
{
    BYTE type, subType, flags, privateFlags;
    void* parent;  // the frame of an atomic or a clump
};

struct RwTexture
{
    void* raster;
    BYTE unknown04[12];
    char name[32];
    char mask[32];
    DWORD filterAddressing;
};

struct RwColor
{
    BYTE red, green, blue, alpha;
};

struct RwSurface
{
    float ambient, specular, diffuse;
};

struct RpMaterial
{
    RwTexture* texture;
    RwColor color;
    void* pipeline;
    RwSurface surface;
};

struct RpMaterialList
{
    RpMaterial** materials;
    int count;
};

struct RpGeometry
{
    BYTE unknown00[8];
    DWORD flags;
    BYTE unknown0c[20];
    RpMaterialList materialList;
};

struct RpAtomic
{
    RwObject object;
    BYTE unknown08[0x10];
    RpGeometry* geometry;
    BYTE unknown1c[0x2c];
    void* renderCallback;
    BYTE unknown4c[0x30];
    void* pluginData;
};

// State of a skeleton's animation; the keyframes, one per bone, follow it in memory.
struct RtAnimInterpolator
{
    BYTE unknown00[0x24];
    int keyFrameSize;
    BYTE unknown28[0x24];
};
struct RpHAnimHierarchy
{
    BYTE unknown00[0x20];
    RtAnimInterpolator* animation;
};

#define RW_CHECK_OFFSET(type, field, offset) typedef char type##_##field[(offsetof(type, field) == offset) ? 1 : -1]
RW_CHECK_OFFSET(RwObject, parent, 4);
RW_CHECK_OFFSET(RwTexture, name, 0x10);
RW_CHECK_OFFSET(RwTexture, filterAddressing, 0x50);
RW_CHECK_OFFSET(RpMaterial, color, 4);
RW_CHECK_OFFSET(RpMaterial, surface, 0xc);
RW_CHECK_OFFSET(RpGeometry, flags, 8);
RW_CHECK_OFFSET(RpGeometry, materialList, 0x20);
RW_CHECK_OFFSET(RpAtomic, geometry, 0x18);
RW_CHECK_OFFSET(RpAtomic, renderCallback, 0x48);
RW_CHECK_OFFSET(RpAtomic, pluginData, 0x7c);
#endif
