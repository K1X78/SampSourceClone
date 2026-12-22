#include "game/modelfile.h"
// Same body as CModelFileStream::Skip, expanded inline in the extension loop.
#define MODEL_STREAM_ADVANCE(stream, count) \
    { \
        DWORD next = (stream)->position + (count); \
        if (next < (stream)->length) \
            (stream)->position = next; \
        else \
        { \
            (stream)->position = (stream)->length; \
            (stream)->ended = 1; \
        } \
    }
struct MaterialChunkHeader
{
    DWORD type, length, version;
};

// 0x000bc510
DWORD CModelGeometry::SetRepeatedVertexColors(const BYTE* first, const BYTE* second)
{
    modified = 1;
    flags = (WORD)((flags & 0xffdf) | 8);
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
    hasColors = 1;
    hasNightColors = 1;
    colors = calloc(vertexCount, 4);
    nightColors = calloc(vertexCount, 4);
    for (DWORD i = 0; i != (DWORD)vertexCount; ++i)
    {
        ((BYTE*)colors)[i * 4] = first[0];
        ((BYTE*)colors)[i * 4 + 1] = first[1];
        ((BYTE*)colors)[i * 4 + 2] = first[2];
        ((BYTE*)colors)[i * 4 + 3] = first[3];
        ((BYTE*)nightColors)[i * 4] = second[0];
        ((BYTE*)nightColors)[i * 4 + 1] = second[1];
        ((BYTE*)nightColors)[i * 4 + 2] = second[2];
        ((BYTE*)nightColors)[i * 4 + 3] = second[3];
    }
    return 1;
}

// 0x000bc600
CModelFileChunk* CModelGeometry::ReadChunk(CModelFileStream* input)
{
    if (!input->length)
        return 0;
    if (input->ended)
        return 0;
    CModelFileChunk* chunk = new CModelFileChunk;
    chunk->type = input->ReadDword();
    chunk->length = input->ReadDword();
    chunk->build = input->ReadWord();
    chunk->version = input->ReadWord();
    // The chunk's stream borrows its body straight out of the input buffer.
    CModelFileStream* stream = &chunk->stream;
    DWORD size = chunk->length;
    BYTE* buffer = input->data + input->position;
    stream->data = buffer;
    stream->length = size;
    stream->position = 0;
    stream->ended = 0;
    stream->owned = 0;
    input->Skip(chunk->length);
    return chunk;
}

// 0x000bc710
DWORD CModelGeometry::AppendChunk(CModelFileChunk* parent, const CModelFileChunk* child)
{
    if (!parent || !child)
        return 0;
    parent->stream.Write(child, 12);
    parent->stream.Write(child->stream.data, child->stream.length);
    parent->length += child->stream.length + 12;
    return 1;
}

// 0x000bc760
bool CModelGeometry::ReadSkin(CModelFileStream* input)
{
    if (vertexCount <= 0)
        return false;
    skin.boneCount = input->ReadByte();
    skin.usedBoneCount = input->ReadByte();
    skin.maxWeights = input->ReadByte();
    skin.padding = input->ReadByte();
    if (skin.boneCount >= 64 || skin.usedBoneCount > skin.boneCount)
        return false;
    skin.usedBones = calloc(skin.usedBoneCount, 1);
    input->Read(skin.usedBones, skin.usedBoneCount);
    skin.indices = calloc(vertexCount, 4);
    input->Read(skin.indices, (DWORD)vertexCount * 4);
    skin.weights = calloc(vertexCount, 16);
    input->Read(skin.weights, (DWORD)vertexCount * 16);
    skin.matrices = calloc(skin.boneCount, 64);
    input->Read(skin.matrices, (DWORD)skin.boneCount * 64);
    skin.boneLimit = input->ReadDword();
    skin.skinMeshCount = input->ReadDword();
    skin.runCount = input->ReadDword();
    if (skin.boneLimit > 0 || skin.skinMeshCount > 0 || skin.runCount > 0)
        return false;
    return true;
}

// 0x000bc900
CModelFileChunk* CModelGeometry::BuildStructure()
{
    CModelFileChunk* chunk = new CModelFileChunk;
    chunk->type = 1;
    {
        WORD value = flags;
        chunk->stream.Write(&value, 2);
    }
    {
        WORD value = textureSets;
        chunk->stream.Write(&value, 2);
    }
    {
        DWORD value = (DWORD)triangleCount;
        chunk->stream.Write(&value, 4);
    }
    {
        DWORD value = (DWORD)vertexCount;
        chunk->stream.Write(&value, 4);
    }
    {
        DWORD value = (DWORD)morphCount;
        chunk->stream.Write(&value, 4);
    }
    if ((flags & 8) && hasColors)
        chunk->stream.Write(colors, (DWORD)vertexCount * 4);
    if (flags & 0x84)
        chunk->stream.Write(uv, (DWORD)vertexCount * 8);
    chunk->stream.Write(triangles, (DWORD)triangleCount * 8);
    chunk->stream.Write(morph.sphere, 16);
    {
        DWORD value = morph.hasVertices;
        chunk->stream.Write(&value, 4);
    }
    {
        DWORD value = morph.hasNormals;
        chunk->stream.Write(&value, 4);
    }
    if (morph.hasVertices && morph.vertices)
        chunk->stream.Write(morph.vertices, (DWORD)vertexCount * 12);
    if ((flags & 0x10) && morph.normals)
        chunk->stream.Write(morph.normals, (DWORD)vertexCount * 12);
    chunk->length = chunk->stream.length;
    return chunk;
}

// 0x000bca90
bool CModelGeometry::RemoveExtension(DWORD type)
{
    CModelFileChunk* replacement = new CModelFileChunk;
    replacement->type = 3;
    extension->stream.Reset();
    while (extension->stream.Remaining() >= 12)
    {
        DWORD header[3];
        extension->stream.Read(header, 12);
        if (header[0] != type)
        {
            replacement->stream.Write(header, 12);
            replacement->stream.Write(extension->stream.Current(), header[1]);
        }
        extension->stream.Skip(header[1]);
    }
    replacement->length = replacement->stream.length;
    if (extension)
    {
        delete extension;
        extension = 0;
    }
    extension = replacement;
    return true;
}

// 0x000bcbc0
bool CModelGeometry::CopySecondaryColors(CModelGeometry* other)
{
    if (!other->HasVertexColors())
        return false;
    if (nightColors)
    {
        free(nightColors);
        nightColors = 0;
    }
    nightColors = calloc(vertexCount, 4);
    memcpy(nightColors, colors, (DWORD)vertexCount * 4);
    int count = other->GetVertexCount();
    if (count > vertexCount)
        count = vertexCount;
    memcpy(nightColors, other->GetVertexColors(), (DWORD)count * 4);
    hasNightColors = 1;
    modified = 1;
    return true;
}

// 0x000bcc40
CModelFileChunk* CModelGeometry::BuildChunk()
{
    CModelFileChunk* chunk = new CModelFileChunk;
    CModelFileChunk* structure = BuildStructure();
    chunk->type = 0xf;
    AppendChunk(chunk, structure);
    if (structure)
        delete structure;
    AppendChunk(chunk, material);
    if (nightColors)
    {
        CModelFileChunk* secondary = new CModelFileChunk;
        secondary->type = 0x253f2f9;
        {
            // The marker is the first DWORD of the extension's body.
            DWORD marker = 0x37505050;
            secondary->stream.Write(&marker, 4);
        }
        secondary->stream.Write(nightColors, (DWORD)vertexCount * 4);
        secondary->UpdateLength();
        RemoveExtension(0x253f2f9);
        AppendChunk(extension, secondary);
        delete secondary;
    }
    AppendChunk(chunk, extension);
    return chunk;
}

// 0x000bce70
bool CModelGeometry::ReadExtensions(CModelFileStream* input)
{
    extension = ReadChunk(input);
    if (extension->type == 3)
    {
        while (extension->stream.Remaining() > 12)
        {
            DWORD header[3];
            extension->stream.Read(header, 12);
            if (header[0] == 0x50e)
            {
                hasMeshes = 1;
                meshFlags = extension->stream.ReadDword();
                binMeshCount = extension->stream.ReadDword();
                meshIndexCount = extension->stream.ReadDword();
                if (binMeshCount >= 100000)
                {
                    SetError(0xabe5);
                    return false;
                }
                for (DWORD i = 0; i < binMeshCount; ++i)
                {
                    CModelMesh* mesh = (CModelMesh*)calloc(1, 12);
                    mesh->indexCount = extension->stream.ReadDword();
                    mesh->material = extension->stream.ReadDword();
                    mesh->indices = calloc(mesh->indexCount, 4);
                    extension->stream.Read(mesh->indices, mesh->indexCount * 4);
                    meshes.AddRecord(mesh);
                }
            }
            else if (header[0] == 0x253f2fd)
                extension->stream.Skip(header[1]);
            else if (header[0] == 0x253f2f9)
            {
                if (((header[1] - 4) >> 2) == (DWORD)vertexCount)
                {
                    hasNightColors = 1;
                    extension->stream.Skip(4);
                    nightColors = calloc(vertexCount, 4);
                    if (!nightColors || extension->stream.Remaining() < (DWORD)vertexCount * 4)
                    {
                        SetError(0xabe1);
                        SetDetail(0x253f2f9);
                        return false;
                    }
                    extension->stream.Read(nightColors, (DWORD)vertexCount * 4);
                }
            }
            else if (header[0] == 0x116)
            {
                DWORD previous = extension->stream.GetPosition();
                if (!ReadSkin(&extension->stream) || header[1] != extension->stream.GetPosition() - previous)
                {
                    SetError(0xabe7);
                    SetDetail(0x116);
                    return false;
                }
            }
            else if (header[0] == 0x105)
                extension->stream.Skip(header[1]);
            else if (header[0] == 0x253f2f8)
                extension->stream.Skip(header[1]);
            else
            {
                SetError(0xabe2);
                SetDetail(header[0]);
                return false;
            }
        }
        return true;
    }
    else
    {
        SetError(0xabf2);
        SetDetail(0);
        return false;
    }
}

// 0x000bd180
bool CModelGeometry::ReadMaterial(CModelFileStream* input)
{
    CModelMaterialRecord* record = (CModelMaterialRecord*)calloc(1, 0xa4);
    MaterialChunkHeader header, texture, flagsHeader, string, ending, nested;
    input->Read(&header, 12);
    if (header.type == 1 && header.length == 28)
    {
        record->flags = input->ReadDword();
        record->color = input->ReadDword();
        record->unused = input->ReadDword();
        record->textureCount = input->ReadDword();
        record->ambient = input->ReadFloat();
        record->specular = input->ReadFloat();
        record->diffuse = input->ReadFloat();
        if (record->textureCount > 2)
        {
            SetError(0xabe8);
            SetDetail(record->textureCount);
            free(record);
            return false;
        }
        for (DWORD i = 0; i != record->textureCount; ++i)
        {
            input->Read(&texture, 12);
            if (texture.type == 6)
            {
                input->Read(&flagsHeader, 12);
                if (flagsHeader.type != 1 || flagsHeader.length != 4)
                {
                    SetError(0xabe7);
                    SetDetail(4);
                    free(record);
                    return false;
                }
                record->textures[i].flags = input->ReadDword();
                input->Read(&string, 12);
                if (string.type != 2 || string.length > 32)
                {
                    SetError(0xabe7);
                    SetDetail(5);
                    free(record);
                    return false;
                }
                input->Read(record->textures[i].name, string.length);
                input->Read(&string, 12);
                if (string.type != 2 || string.length > 32)
                {
                    SetError(0xabe7);
                    SetDetail(6);
                    free(record);
                    return false;
                }
                input->Read(record->textures[i].mask, string.length);
                input->Read(&ending, 12);
                if (ending.type == 3)
                {
                    if (ending.length)
                        input->Skip(ending.length);
                }
                else if (ending.length)
                {
                    SetError(0xabe7);
                    SetDetail(7);
                    free(record);
                    return false;
                }
            }
        }
        input->Read(&ending, 12);
        if (ending.type == 3)
        {
            DWORD remaining = ending.length;
            while (remaining)
            {
                input->Read(&nested, 12);
                remaining -= 12;
                if (nested.type == 0x253f2fc)
                {
                    input->Skip(nested.length);
                    remaining -= nested.length;
                    continue;
                }
                if (nested.type == 0x253f2f6)
                {
                    input->Skip(nested.length);
                    remaining -= nested.length;
                    continue;
                }
                if (nested.type == 0x120)
                {
                    input->Skip(nested.length);
                    remaining -= nested.length;
                    continue;
                }
                if (nested.type == 0x135)
                {
                    input->Skip(nested.length);
                    remaining -= nested.length;
                    continue;
                }
                SetError(0xabe2);
                SetDetail(nested.type);
                free(record);
                return false;
            }
            materials.AddRecord(record);
            return true;
        }
        else
        {
            SetError(0xabe7);
            SetDetail(8);
            free(record);
            return false;
        }
    }
    else
    {
        SetError(0xabe7);
        SetDetail(9);
        if (record)
            free(record);
        return false;
    }
}

// 0x000bd5f0
bool CModelGeometry::ReadMaterials(CModelFileStream* input)
{
    material = ReadChunk(input);
    if (material->type == 8)
    {
        DWORD header[3], entry[3];
        material->stream.Read(header, 12);
        if (header[0] == 1)
        {
            materialCount = material->stream.ReadDword();
            material->stream.Skip(header[1] - 4);
            if (materialCount <= 0 || materialCount >= 256)
            {
                SetError(0xabe9);
                return false;
            }
            for (int i = 0; i < materialCount; ++i)
            {
                material->stream.Read(entry, 12);
                if (entry[0] == 7)
                {
                    if (!ReadMaterial(&material->stream))
                    {
                        SetError(0xabe9);
                        return false;
                    }
                }
            }
        }
        return true;
    }
    else
    {
        SetError(0xabf3);
        return false;
    }
}

// 0x000bd700
bool CModelGeometry::Read(CModelFileStream* input, WORD version)
{
    flags = input->ReadWord();
    textureSets = input->ReadWord();
    triangleCount = input->ReadDword();
    vertexCount = input->ReadDword();
    morphCount = input->ReadDword();
    if ((WORD)((version >> 6) + 0x300) < 0x340)
    {
        input->ReadDword();
        input->ReadDword();
        input->ReadDword();
    }
    if (input->HasEnded())
    {
        SetError(0xabe1);
        return false;
    }
    if (triangleCount < 0 || triangleCount > 100000)
    {
        SetError(0xabe5);
        return false;
    }
    if (vertexCount < 0 || vertexCount > 200000)
    {
        SetError(0xabe4);
        return false;
    }
    if (flags & 8)
    {
        hasColors = 1;
        colors = calloc(vertexCount, 4);
        if (!colors || input->Remaining() < (DWORD)vertexCount * 4)
        {
            SetError(0xabe1);
            return false;
        }
        input->Read(colors, (DWORD)vertexCount * 4);
    }
    if (flags & 0x84)
    {
        uv = calloc(vertexCount, 8);
        if (!uv || input->Remaining() < (DWORD)vertexCount * 8)
        {
            SetError(0xabe1);
            return false;
        }
        input->Read(uv, (DWORD)vertexCount * 8);
    }
    triangles = calloc(triangleCount, 8);
    if (!triangles || input->Remaining() < (DWORD)triangleCount * 8)
    {
        SetError(0xabe1);
        return false;
    }
    input->Read(triangles, (DWORD)triangleCount * 8);
    if (input->HasEnded())
    {
        SetError(0xabe1);
        return false;
    }
    input->Read(morph.sphere, 16);
    morph.hasVertices = input->ReadDword();
    morph.hasNormals = input->ReadDword();
    if (morph.hasVertices)
    {
        morph.vertices = calloc(vertexCount, 12);
        if (!morph.vertices || input->Remaining() < (DWORD)vertexCount * 12)
        {
            SetError(0xabe1);
            return false;
        }
        input->Read(morph.vertices, (DWORD)vertexCount * 12);
    }
    if (flags & 0x10)
    {
        morph.normals = calloc(vertexCount, 12);
        if (!morph.normals || input->Remaining() < (DWORD)vertexCount * 12)
        {
            SetError(0xabe1);
            return false;
        }
        input->Read(morph.normals, (DWORD)vertexCount * 12);
    }
    if (!ReadMaterials(input))
    {
        SetError(0xabea);
        return false;
    }
    if (!ReadExtensions(input))
    {
        SetError(0xabeb);
        return false;
    }
    return true;
}
