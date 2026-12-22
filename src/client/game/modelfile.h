#ifndef SAMP_MODEL_FILE_H
#define SAMP_MODEL_FILE_H
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <windows.h>
#include "compat/vc7string.hpp"
#include "recordarray.h"
// Descriptive names for the native model-file parser types.
#pragma pack(push, 1)
struct CModelFileStream
{
    // Borrowed buffer; scratch/compression fields start cleared.
    CModelFileStream(BYTE* buffer, DWORD size);
    DWORD SetBuffer(BYTE* buffer, DWORD size);
    float ReadFloat();
    int ReadInt();

    DWORD WriteByte(BYTE value);
    WORD ReadWord();
    BYTE* GetBuffer();
    DWORD GetLength();
    DWORD WriteInt(int value);
    DWORD GetPosition();
    BYTE* data;
    DWORD position, length;
    BYTE ended, owned;
    BYTE* scratch;
    DWORD scratchLength;
    BYTE compressed;
    CModelFileStream();
    ~CModelFileStream();
    int Compress();
    int Decompress(DWORD outputLength);
    DWORD WriteFileChunks(FILE* file);
    DWORD SaveFile(const char* filename);
    DWORD SaveHandle(FILE* file);
    bool CopyBuffer();
    DWORD Write(const void* input, DWORD count);
    DWORD Read(void* output, DWORD count);
    DWORD LoadFile(const char* filename);
    // Equivalent native forwarding entry at RVA 0x000b9590; original duplicate identity unknown.
    DWORD WriteDword(DWORD value);
    DWORD WriteWord(WORD value);
    DWORD ReadDword();
    BYTE ReadByte();
    BYTE* Current();
    // 0x000bc4a0
    DWORD Remaining() { return length - position; }
    DWORD Skip(DWORD count);
    void Reset();
    // Returns the raw BYTE EOF flag.
    BYTE HasEnded();
};
struct CModelFileChunk
{
    CModelFileChunk();
    DWORD SetBuffer(BYTE* buffer, DWORD size);
    void UpdateLength();
    DWORD type, length;
    WORD build, version;
    CModelFileStream stream;
    ~CModelFileChunk();
    DWORD GetType();
    DWORD GetLength();
};
// Texture description read from a texture native chunk.
struct TxdTextureInfo
{
    DWORD platform, filter;
    char name[32], mask[32];
    DWORD rasterFormat, alpha;
    WORD width, height;
    BYTE depth, levels, rasterType, compression;
};
struct CTxdFile
{
    DWORD error;
    void SetError(DWORD value) { if (!error) error = value; }
    CModelFileStream stream;
    DWORD fileLength;
    CModelFileChunk *root, *structure;
    WORD textureCount, parsedCount;
    CTxdFile();
    ~CTxdFile();
    DWORD GetTextureCount();
    DWORD GetError();
    CModelFileChunk* ReadChunk(CModelFileStream* input);
    DWORD ReadStructure(CModelFileChunk* chunk);
    DWORD ReadTexture(CModelFileChunk* chunk);
    DWORD ReadChildren(CModelFileChunk* chunk);
    DWORD LoadFile(const char* filename);
};
struct CModelGeometry;
struct CModelMaterialRecord
{
    // RenderWare material header, as stored in the file.
    DWORD flags, color, unused, textureCount;
    float ambient, specular, diffuse;
    struct Texture
    {
        DWORD flags;
        char name[32], mask[32];
    } textures[2];
};
// One triangle list of a geometry, with the material it uses.
struct CModelMesh
{
    DWORD indexCount, material;
    void* indices;
};
typedef CRecordArray<CModelGeometry*> CModelGeometryArray;
typedef CRecordArray<CModelMaterialRecord*> CModelMaterialArray;
typedef CRecordArray<CModelMesh*> CModelMeshArray;
struct CModelSkin
{
    BYTE boneCount, usedBoneCount, maxWeights, padding;
    void *usedBones, *indices, *weights, *matrices;
    DWORD boneLimit, skinMeshCount, runCount;
    void *boneRemap, *meshRuns, *runs;
};
struct CModelGeometry
{
    CModelFileChunk* BuildStructure();
    bool RemoveExtension(DWORD type);
    bool CopySecondaryColors(CModelGeometry* other);
    DWORD AppendChunk(CModelFileChunk* parent, const CModelFileChunk* child);
    CModelFileChunk* BuildChunk();
    BYTE modified, modifiedOther;
    DWORD error, detail;
    WORD flags, textureSets;
    int triangleCount, vertexCount, morphCount;
    BYTE hasColors, hasNightColors;
    void *colors, *nightColors, *uv, *triangles;
    struct Morph
    {
        float sphere[4];
        DWORD hasVertices, hasNormals;
        void *vertices, *normals;
    } morph;
    CModelFileChunk *material, *extension;
    int materialCount;
    CModelMaterialArray materials;
    BYTE hasMeshes;
    DWORD meshFlags, binMeshCount, meshIndexCount;
    CModelMeshArray meshes;
    union
    {
        BYTE opaque75[44];
        CModelSkin skin;
    };
    CModelGeometry();
    ~CModelGeometry();
    bool IsModified();
    DWORD GetError();
    DWORD GetDetail();
    void SetError(DWORD value);
    void SetDetail(DWORD value);
    int GetVertexCount();
    BYTE HasVertexColors();
    void* GetVertexColors();
    // Descriptive name: each input's first four bytes are repeated for all vertices.
    DWORD SetRepeatedVertexColors(const BYTE* first, const BYTE* second);
    CModelFileChunk* ReadChunk(CModelFileStream* input);
    bool ReadMaterial(CModelFileStream* input);
    bool ReadMaterials(CModelFileStream* input);
    bool ReadSkin(CModelFileStream* input);
    bool ReadExtensions(CModelFileStream* input);
    bool Read(CModelFileStream* input, WORD version);
};
struct CDffFile
{
    bool RebuildGeometryList();
    DWORD SaveFile(const char* filename);
    DWORD SaveCompressedFile(const char* filename);
    void SetError(DWORD value);
    void SetDetail(DWORD value);
    DWORD AppendChunk(CModelFileChunk* parent, const CModelFileChunk* child);
    DWORD AppendCollisionFile(const char* filename);
    DWORD error, detail;
    CModelFileStream stream;
    DWORD fileLength;
    BYTE hasCollision;
    CModelGeometryArray geometries;
    CModelFileChunk *root, *structure, *frames, *geometryList, *atomic, *extension;
    DWORD unknown44;
    void* frameData;
    CDffFile();
    ~CDffFile();
    // Native dereferences every indexed geometry without a null check.
    bool IsModified();
    CModelFileChunk* ReadChunk(CModelFileStream* input);
    DWORD StoreFrames(CModelFileChunk* chunk);
    DWORD StoreGeometryList(CModelFileChunk* chunk);
    DWORD StoreAtomic(CModelFileChunk* chunk);
    DWORD StoreStructure(CModelFileChunk* chunk);
    DWORD StoreExtension(CModelFileChunk* chunk);
    DWORD ReadChildren(CModelFileChunk* chunk);
    DWORD LoadFile(const char* filename);
    DWORD LoadCollisionFile(const char* filename);
    DWORD VerifyFrameExtension(CModelFileChunk* chunk);
    DWORD ReadFrames();
    DWORD ReadGeometries();
};
// Collision conversion records; coordinates are signed fixed-point /128.
struct ModelCollisionVertex
{
    SHORT values[3];
};
struct ModelCollisionTriangle
{
    WORD vertices[3];
    BYTE surface, lighting;
};
struct ModelCollisionBounds
{
    float minimum[3], maximum[3];
};
struct ModelCollisionFaceGroup
{
    ModelCollisionBounds bounds;
    WORD first, last;
};
struct ModelCollisionBox
{
    ModelCollisionBounds bounds;
    BYTE data[4];
};
struct ModelCollisionSphere
{
    BYTE data[20];
};
typedef CRecordArray<ModelCollisionBox*> CModelCollisionBoxArray;
typedef CRecordArray<ModelCollisionSphere*> CModelCollisionSphereArray;
// A GTA collision file: the header as it is written to disk, then the lists it is built from.
class CModelCollisionFile
{
public:
    char magic[4];
    DWORD size;
    char name[22];
    WORD modelId;
    ModelCollisionBounds bounds;
    float centre[3];
    float radius;
    // Counts and offsets of the lists that follow the header; offsets count from the "size" field.
    WORD sphereCount, boxCount, faceCount;
    BYTE lineCount, unknown4f;
    DWORD flags;
    DWORD sphereOffset, boxOffset, lineOffset, vertexOffset, faceOffset, planeOffset;
    DWORD shadowFaceCount, shadowVertexOffset, shadowFaceOffset;
    enum
    {
        HEADER_SIZE = 0x78
    };
    CModelCollisionBoxArray boxes;
    CModelCollisionSphereArray spheres;
    ModelCollisionTriangle* triangles;
    DWORD triangleCount;
    ModelCollisionVertex* vertices;
    DWORD vertexCount;
    ModelCollisionFaceGroup* faceGroups;
    DWORD faceGroupCount;
    // Returns1 even if the final file save fails; secondary API results ignored.
    DWORD SaveFile(const char* filename, const char* modelName);
    // Reorders the existing triangle buffer and replaces the group pointer.
    DWORD BuildFaceGroups();
    // Pointer publication only; no copy, validation or cleanup on insert failure.
    DWORD AddSphere(ModelCollisionSphere* sphere);
    DWORD AddBox(ModelCollisionBox* box);
    // Creates one28-byte box from bounds; ignores bounds/insert failure results.
    DWORD BuildBoxFromGeometry(const CModelGeometry* geometry);
    DWORD SetInitialHeaderSize();
    // Native entry does not consume this. Writes sentinel bounds before checking vertices.
    DWORD CalculateGeometryBounds(const CModelGeometry* geometry, float* minimum, float* maximum);
    DWORD SetGeometryBounds(const CModelGeometry* geometry);
    DWORD BuildGeometry(const CModelGeometry* geometry);
    void MinVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value);
    void MaxVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value);
    bool ContainsVertex(const ModelCollisionVertex* vertex, const ModelCollisionBounds* bounds);
    // Tests any vertex inside, not full triangle/box intersection.
    bool TriangleHasVertexInBounds(const ModelCollisionTriangle* triangle, const ModelCollisionBounds* bounds);
};
#if defined(_MSC_VER) && _MSC_VER < 1400
typedef std::vector<ModelCollisionTriangle> ModelCollisionTriangleVector;
#else
typedef samp::client::compat::Vc7Vector<ModelCollisionTriangle> ModelCollisionTriangleVector;
#endif
struct CModelCollisionNode
{
    ModelCollisionBounds bounds;
    DWORD unknown18;
    CModelCollisionNode *left, *right;
    ModelCollisionTriangleVector triangles;
    // Leaves bounds, unknown18 and vector allocator byte untouched.
    CModelCollisionNode();
    ~CModelCollisionNode();
    // Asymmetric traversal assumes paired children; no added null-right guard.
    void CountLeaves(DWORD* count);
    void WriteLeaves(CModelCollisionFile* file);
    // No added depth limit or progress guard; native recurses for child count>80.
    void Split(CModelCollisionFile* file);
};
// Incoming ECX is unused; original owner/name not established.
// Small members, expanded in place by every unit that uses them.
// 0x000b36f0
inline void CModelFileStream::Reset()
{
    position = 0;
    ended = 0;
}
// 0x000b3700
inline BYTE CModelFileStream::HasEnded()
{
    return ended;
}
// 0x000bc4e0
inline int CModelGeometry::GetVertexCount()
{
    return vertexCount;
}
// 0x000bc4f0
inline BYTE CModelGeometry::HasVertexColors()
{
    return hasColors;
}
// 0x000bc500
inline void* CModelGeometry::GetVertexColors()
{
    return colors;
}
// 0x0000b800
inline CModelFileStream::CModelFileStream()
{
    data = 0;
    length = 0;
    position = 0;
    ended = 0;
    owned = 0;
    compressed = 0;
    scratchLength = 0;
    scratch = 0;
}
// 0x0000b820
// 0x000b6400 scalar deleting destructor
inline CModelFileStream::~CModelFileStream()
{
    if (owned && data)
    {
        free(data);
        data = 0;
    }
}
// 0x000bc470
inline DWORD CModelFileStream::ReadDword()
{
    DWORD value = 0;
    Read(&value, 4);
    return value;
}

// 0x000bc490
inline BYTE* CModelFileStream::Current()
{
    return data + position;
}
// 0x00117884
// 0x000bab60
inline CModelCollisionNode::CModelCollisionNode()
{
    right = 0;
    left = 0;
}
// 0x000b36a0
inline BYTE CModelFileStream::ReadByte()
{
    BYTE value = 0;
    Read(&value, 1);
    return value;
}
// 0x0000b850
// 0x0000b880 scalar deleting destructor
inline CModelFileChunk::~CModelFileChunk()
{
    // The stream member performs the native owned-buffer cleanup.
}
// 0x0000b8a0
inline DWORD CModelFileChunk::GetType()
{
    return type;
}
// 0x0000b8b0
inline DWORD CModelFileChunk::GetLength()
{
    return length;
}
// 0x0000b8c0
inline CTxdFile::CTxdFile()
{
    error = 0;
    fileLength = 0;
    root = 0;
    structure = 0;
    textureCount = 0;
    parsedCount = 0;
}
// 0x0000b8f0
inline CTxdFile::~CTxdFile()
{
    if (structure)
    {
        delete structure;
        structure = 0;
    }
    if (root)
    {
        delete root;
        root = 0;
    }
}
// 0x0000b970
inline DWORD CTxdFile::GetTextureCount()
{
    return textureCount;
}
// 0x0000b980
inline DWORD CTxdFile::GetError()
{
    return error;
}
// 0x000bbe80
inline CModelGeometry::CModelGeometry()
{
    error = 0;
    detail = 0;
    flags = 0;
    textureSets = 0;
    triangleCount = 0;
    vertexCount = 0;
    morphCount = 0;
    hasColors = 0;
    colors = 0;
    hasNightColors = 0;
    nightColors = 0;
    uv = 0;
    triangles = 0;
    memset(&morph, 0, sizeof(morph));
    materialCount = 0;
    hasMeshes = 0;
    meshFlags = 0;
    binMeshCount = 0;
    meshIndexCount = 0;
    modified = 0;
    modifiedOther = 0;
    memset(opaque75, 0, 44);
    material = 0;
    extension = 0;
}
// 0x0000d620
// 0x0000d870 scalar deleting destructor
inline CModelGeometry::~CModelGeometry()
{
    if (morph.normals)
    {
        free(morph.normals);
        morph.normals = 0;
    }
    if (morph.vertices)
    {
        free(morph.vertices);
        morph.vertices = 0;
    }
    if (triangles)
    {
        free(triangles);
        triangles = 0;
    }
    if (uv)
    {
        free(uv);
        uv = 0;
    }
    if (colors)
    {
        free(colors);
        colors = 0;
    }
    if (nightColors)
    {
        free(nightColors);
        nightColors = 0;
    }
    if (skin.usedBones)
    {
        free(skin.usedBones);
        skin.usedBones = 0;
    }
    if (skin.indices)
    {
        free(skin.indices);
        skin.indices = 0;
    }
    if (skin.weights)
    {
        free(skin.weights);
        skin.weights = 0;
    }
    if (skin.matrices)
    {
        free(skin.matrices);
        skin.matrices = 0;
    }
    if (skin.boneRemap)
    {
        free(skin.boneRemap);
        skin.boneRemap = 0;
    }
    if (skin.meshRuns)
    {
        free(skin.meshRuns);
        skin.meshRuns = 0;
    }
    if (skin.runs)
    {
        free(skin.runs);
        skin.runs = 0;
    }
    DWORD materialCount = materials.GetRecordCount();
    for (DWORD i = 0; i != materialCount; ++i)
    {
        CModelMaterialRecord* record = materials.GetRecord(i);
        if (record)
            free(record);
    }
    DWORD meshCount = meshes.GetRecordCount();
    for (DWORD j = 0; j != meshCount; ++j)
    {
        CModelMesh* mesh = meshes.GetRecord(j);
        if (mesh)
        {
            if (mesh->indices)
            {
                free(mesh->indices);
                mesh->indices = 0;
            }
            free(mesh);
        }
    }
    if (material)
    {
        delete material;
        material = 0;
    }
    if (extension)
    {
        delete extension;
        extension = 0;
    }
    // Member destructors clear meshes, then materials, matching native order.
}
// 0x000bb110
inline bool CModelGeometry::IsModified()
{
    if (modified || modifiedOther)
        return true;
    return false;
}
// 0x000bb130
inline DWORD CModelGeometry::GetError()
{
    return error;
}
// 0x000bb140
inline DWORD CModelGeometry::GetDetail()
{
    return detail;
}
// 0x000bc4b0
inline void CModelGeometry::SetError(DWORD value)
{
    if (!error)
        error = value;
}
// 0x000bc4d0
inline void CModelGeometry::SetDetail(DWORD value)
{
    detail = value;
}
// 0x0000d820
inline CDffFile::CDffFile()
{
    error = 0;
    detail = 0;
    fileLength = 0;
    root = 0;
    structure = 0;
    frames = 0;
    geometryList = 0;
    atomic = 0;
    extension = 0;
    hasCollision = 0;
    unknown44 = 0;
    frameData = 0;
}
// 0x0000d8f0
inline CDffFile::~CDffFile()
{
    if (extension)
    {
        delete extension;
        extension = 0;
    }
    if (atomic)
    {
        delete atomic;
        atomic = 0;
    }
    if (geometryList)
    {
        delete geometryList;
        geometryList = 0;
    }
    if (frames)
    {
        delete frames;
        frames = 0;
    }
    if (structure)
    {
        delete structure;
        structure = 0;
    }
    if (root)
    {
        delete root;
        root = 0;
    }
    if (frameData)
    {
        ::operator delete(frameData);
        frameData = 0;
    }
    int count = geometries.GetRecordCount();
    for (int i = 0; i < count; ++i)
    {
        CModelGeometry* geometry = geometries.GetRecord(i);
        if (geometry)
            delete geometry;
    }
    // Native explicit clear precedes the geometry-array member destructor.
    geometries.FreeRecords();
}
// 0x000b36c0
inline DWORD CModelFileStream::Skip(DWORD count)
{
    DWORD next = position + count;
    if (next < length)
    {
        position = next;
        return next;
    }
    position = length;
    ended = 1;
    return length;
}
// 0x000bb060
inline DWORD CModelFileStream::WriteByte(BYTE value)
{
    return Write(&value, 1);
}
// 0x000bb070
inline WORD CModelFileStream::ReadWord()
{
    WORD value = 0;
    Read(&value, 2);
    return value;
}
// 0x000bb090
inline BYTE* CModelFileStream::GetBuffer()
{
    return data;
}
// 0x000bb0a0
inline DWORD CModelFileStream::GetLength()
{
    return length;
}
// 0x000b9590
inline DWORD CModelFileStream::WriteInt(int value)
{
    return Write(&value, 4);
}
// 0x000b95a0
inline DWORD CModelFileStream::GetPosition()
{
    return position;
}
// 0x000bb0b0
inline CModelFileChunk::CModelFileChunk()
{
    type = 0;
    length = 0;
    build = 0xffff;
    version = 0x1803;
}
// 0x000bb100
inline void CModelFileChunk::UpdateLength()
{
    length = stream.length;
}
// 0x000bb150
inline void CDffFile::SetError(DWORD value)
{
    if (!error)
        error = value;
}
// 0x000bb160
inline void CDffFile::SetDetail(DWORD value)
{
    detail = value;
}
// 0x000b3630
inline CModelFileStream::CModelFileStream(BYTE* buffer, DWORD size)
{
    data = buffer;
    length = size;
    position = 0;
    ended = 0;
    owned = 0;
    compressed = 0;
    scratchLength = 0;
    scratch = 0;
}
// 0x000b3660
inline float CModelFileStream::ReadFloat()
{
    float value = 0;
    Read(&value, 4);
    return value;
}
// 0x000b3680
inline int CModelFileStream::ReadInt()
{
    int value = 0;
    Read(&value, 4);
    return value;
}

// Shared native half constant, already maintained by textdraw.
#pragma pack(pop)

typedef char NativeCollisionVertexExtent[(sizeof(ModelCollisionVertex) == 6) ? 1 : -1];
typedef char NativeCollisionTriangleExtent[(sizeof(ModelCollisionTriangle) == 8) ? 1 : -1];
typedef char NativeCollisionBoundsExtent[(sizeof(ModelCollisionBounds) == 24) ? 1 : -1];
typedef char NativeCollisionGroupExtent[(sizeof(ModelCollisionFaceGroup) == 28) ? 1 : -1];
typedef char NativeCollisionBoxExtent[(sizeof(ModelCollisionBox) == 28) ? 1 : -1];
typedef char NativeCollisionSphereExtent[(sizeof(ModelCollisionSphere) == 20) ? 1 : -1];
typedef char NativeCollisionVectorExtent[(sizeof(ModelCollisionTriangleVector) == 16) ? 1 : -1];
typedef char NativeCollisionNodeExtent[(sizeof(CModelCollisionNode) == 0x34) ? 1 : -1];
typedef char NativeCollisionNodeLeftOffset[(offsetof(CModelCollisionNode, left) == 0x1c) ? 1 : -1];
typedef char NativeCollisionNodeVectorOffset[(offsetof(CModelCollisionNode, triangles) == 0x24) ? 1 : -1];
typedef char NativeCollisionArrayAExtent[(sizeof(CModelCollisionBoxArray) == 8) ? 1 : -1];
typedef char NativeCollisionArrayBExtent[(sizeof(CModelCollisionSphereArray) == 8) ? 1 : -1];
extern const float g_modelCollisionVertexScale;
extern const float g_modelCollisionVertexInvScale;
typedef char NativeModelStreamExtent[(sizeof(CModelFileStream) == 0x17) ? 1 : -1];
typedef char NativeModelChunkExtent[(sizeof(CModelFileChunk) == 0x23) ? 1 : -1];
typedef char NativeTxdFileExtent[(sizeof(CTxdFile) == 0x2b) ? 1 : -1];
typedef char NativeDffFileExtent[(sizeof(CDffFile) == 0x4c) ? 1 : -1];
typedef char NativeModelGeometryExtent[(sizeof(CModelGeometry) == 0xa1) ? 1 : -1];
typedef char NativeModelMaterialRecordExtent[(sizeof(CModelMaterialRecord) == 0xa4) ? 1 : -1];
typedef char NativeModelSkinExtent[(sizeof(CModelSkin) == 44) ? 1 : -1];
typedef char NativeModelGeometryMaterialsOffset[(offsetof(CModelGeometry, materials) == 0x58) ? 1 : -1];
typedef char NativeModelGeometryMeshesOffset[(offsetof(CModelGeometry, meshes) == 0x6d) ? 1 : -1];
typedef char NativeDffFramesOffset[(offsetof(CDffFile, frames) == 0x34) ? 1 : -1];
typedef char NativeModelStreamOwnedOffset[(offsetof(CModelFileStream, owned) == 0xd) ? 1 : -1];
extern const char g_customTxdVerifyError[];
extern const char g_customTxdCountError[];
extern const char g_customDffVerifyError[];
extern const char g_customDffParseError[];
extern BYTE g_modelLzmaProperties[5];
// Stack ABI is stdcall-compatible; incoming ECX is unused. Original owner/name unknown.
// Incoming ECX is unused; original owner/name is not established.
DWORD __stdcall ModelSaveChunk(const CModelFileChunk* chunk, const char* filename);
// Other model editing/writing paths remain under recovery.
void GameParseStreamData(const void* data, DWORD length, void* destination);
#endif
