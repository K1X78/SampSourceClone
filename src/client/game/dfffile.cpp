#include "game/modelfile.h"
#include <math.h>

// 0x000b9630
CModelFileChunk* CDffFile::ReadChunk(CModelFileStream* input)
{
    if (!input->length)
        return 0;
    if (input->ended)
        return 0;
    CModelFileChunk* chunk = new CModelFileChunk;
    chunk->type = input->ReadInt();
    chunk->length = input->ReadInt();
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

// 0x000b9740
DWORD CDffFile::StoreFrames(CModelFileChunk* chunk)
{
    if (!frames)
    {
        frames = chunk;
        return 1;
    }
    return 0;
}

// 0x000b9760
DWORD CDffFile::StoreGeometryList(CModelFileChunk* chunk)
{
    if (!geometryList)
    {
        geometryList = chunk;
        return 1;
    }
    else
        return 0;
}

// 0x000b9780
DWORD CDffFile::StoreAtomic(CModelFileChunk* chunk)
{
    if (!atomic)
    {
        atomic = chunk;
        return 1;
    }
    else
        return 0;
}

// 0x000b97a0
DWORD CDffFile::StoreStructure(CModelFileChunk* chunk)
{
    if (!structure)
    {
        structure = chunk;
        return 1;
    }
    return 0;
}

// 0x000b97c0
DWORD CDffFile::StoreExtension(CModelFileChunk* chunk)
{
    if (!extension)
    {
        extension = chunk;
        return 1;
    }
    return 0;
}

// 0x000b97e0
DWORD CDffFile::ReadChildren(CModelFileChunk* parent)
{
    CModelFileChunk* chunk = ReadChunk(&parent->stream);
    while (chunk)
    {
        switch (chunk->GetType())
        {
            case 1:
                if (!StoreStructure(chunk))
                    delete chunk;
                break;
            case 14:
                if (!StoreFrames(chunk))
                {
                    delete chunk;
                    SetError(0xabf0);
                    return 0;
                }
                break;
            case 26:
                if (!StoreGeometryList(chunk))
                {
                    delete chunk;
                    SetError(0xabef);
                    return 0;
                }
                break;
            case 3:
                if (!StoreExtension(chunk))
                    delete chunk;
                break;
            case 20:
                if (!StoreAtomic(chunk))
                {
                    delete chunk;
                    SetError(0xabf1);
                    return 0;
                }
                break;
            default:
                delete chunk;
                break;
        }
        chunk = ReadChunk(&parent->stream);
    }
    return 1;
}

// 0x000b9920
DWORD CDffFile::LoadFile(const char* filename)
{
    if (!stream.LoadFile(filename))
        return 0xffffffff;
    fileLength = stream.length;
    root = ReadChunk(&stream);
    if (root)
    {
        if (root->type == 0x2b)
        {
            delete root;
            root = 0;
            root = ReadChunk(&stream);
        }
        // Native does not recheck root after skipping the leading chunk.
        if (root->type == 0x10)
        {
            if (!ReadChildren(root))
                return 0;
            if (extension && extension->GetLength() > 0)
            {
                CModelFileChunk* chunk = ReadChunk(&extension->stream);
                if (chunk && chunk->type == 0x253f2ff)
                    hasCollision = 1;
                // The collision probe chunk is deliberately not deleted by native.
            }
        }
        else
        {
            SetError(44000);
            return 0;
        }
    }
    return 1;
}

// 0x000b99e0
DWORD CDffFile::LoadCollisionFile(const char* filename)
{
    if (!stream.LoadFile(filename))
        return 0xffffffff;
    fileLength = stream.length;
    root = ReadChunk(&stream);
    if (root && root->type == 0x10)
    {
        ReadChildren(root);
        if (extension && extension->length > 0)
        {
            CModelFileChunk* chunk = ReadChunk(&extension->stream);
            if (chunk && chunk->type == 0x253f2ff)
                hasCollision = 1;
        }
    }
    return 1;
}

// 0x000b9a60
DWORD __stdcall ModelSaveChunk(const CModelFileChunk* chunk, const char* filename)
{
    CModelFileStream output;
    output.Write(chunk, 12);
    output.Write(chunk->stream.data, chunk->stream.length);
    return output.SaveFile(filename);
}

// 0x000b9b00
DWORD CDffFile::SaveFile(const char* filename)
{
    CModelFileStream output;
    if (!root)
        return 0;
    DWORD length = geometryList->length + extension->length;
    length += frames->length;
    length += structure->length;
    length += atomic->length;
    root->length = length + 60;
    output.Write(root, 12);
    structure->length = 12;
    output.Write(structure, 12);
    structure->stream.Reset();
    int count = structure->stream.ReadInt();
    output.WriteInt(count);
    output.WriteInt(0);
    output.WriteInt(0);
    output.Write(frames, 12);
    output.Write(frames->stream.data, frames->stream.length);
    output.Write(geometryList, 12);
    output.Write(geometryList->stream.data, geometryList->stream.length);
    output.Write(atomic, 12);
    output.Write(atomic->stream.data, atomic->stream.length);
    output.Write(extension, 12);
    output.Write(extension->stream.data, extension->stream.length);
    return output.SaveFile(filename);
}

// 0x000b9ce0
DWORD CDffFile::SaveCompressedFile(const char* filename)
{
    CModelFileStream output;
    if (!root)
        return 0;
    output.WriteInt(0x504d4153);
    output.WriteByte(1);
    output.WriteInt(root->stream.GetLength());
    root->stream.Compress();
    output.WriteInt(root->stream.GetLength());
    output.Write(root->stream.GetBuffer(), root->stream.GetLength());
    return output.SaveFile(filename);
}

// 0x000b9e00
DWORD CDffFile::AppendChunk(CModelFileChunk* parent, const CModelFileChunk* child)
{
    if (!parent || !child)
        return 0;
    parent->stream.Write(child, 12);
    parent->stream.Write(child->stream.data, child->stream.length);
    parent->length += child->stream.length + 12;
    return 1;
}

// 0x000b9e50
DWORD CDffFile::AppendCollisionFile(const char* filename)
{
    CModelFileChunk chunk;
    if (!root || !extension)
        return (DWORD)-1;
    if (!chunk.stream.LoadFile(filename))
        return (DWORD)-2;
    chunk.length = chunk.stream.length;
    chunk.type = 0x253f2ff;
    return AppendChunk(extension, &chunk);
}

// 0x000b9f60
DWORD CDffFile::VerifyFrameExtension(CModelFileChunk* chunk)
{
    while (!chunk->stream.HasEnded())
    {
        DWORD header[3];
        chunk->stream.Read(header, 12);
        if (header[0] == 0x11e)
            chunk->stream.Skip(header[1]);
        else if (header[0] == 0x253f2fe)
        {
            if (header[1] >= 24)
                return 0;
            chunk->stream.Skip(header[1]);
        }
        else
            chunk->stream.Skip(header[1]);
    }
    return 1;
}

// 0x000b9ff0
DWORD CDffFile::ReadFrames()
{
    if (!frames)
        return 0;
    frames->stream.Reset();
    DWORD header[3];
    frames->stream.Read(header, 12);
    if (header[0] != 1)
    {
        SetError(0xabe7);
        SetDetail(1);
        return 0;
    }
    DWORD count = frames->stream.ReadInt();
    if (count >= 256)
    {
        SetError(0xabec);
        SetDetail(count);
        return 0;
    }
    frameData = calloc(count, 56);
    frames->stream.Read(frameData, count * 56);
    CModelFileChunk* chunk = ReadChunk(&frames->stream);
    while (chunk)
    {
        if (chunk->type == 3 && chunk->length > 0 && !VerifyFrameExtension(chunk))
        {
            delete chunk;
            SetError(0xabee);
            return 0;
        }
        delete chunk;
        chunk = ReadChunk(&frames->stream);
    }
    return 1;
}

// 0x000ba140
bool CDffFile::IsModified()
{
    DWORD count = geometries.GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
        if (geometries.GetRecord(i)->IsModified())
            return true;
    return false;
}

// 0x000ba180
bool CDffFile::RebuildGeometryList()
{
    if (geometries.GetRecordCount() <= 0)
        return false;
    CModelGeometry* geometry = geometries.GetRecord(0);
    if (geometry)
    {
        if (!geometry->IsModified())
            return false;
        CModelFileChunk* replacement = new CModelFileChunk;
        CModelFileChunk* structure = new CModelFileChunk;
        replacement->type = 0x1a;
        structure->type = 1;
        structure->stream.WriteInt(1);
        structure->UpdateLength();
        CModelFileChunk* body = geometry->BuildChunk();
        AppendChunk(replacement, structure);
        AppendChunk(replacement, body);
        delete structure;
        if (body)
            delete body;
        if (geometryList)
        {
            delete geometryList;
            geometryList = 0;
        }
        geometryList = replacement;
        return true;
    }
    else
        return false;
}

// 0x000ba3c0
DWORD CDffFile::ReadGeometries()
{
    if (geometryList)
    {
        geometryList->stream.Reset();
        DWORD header[3];
        geometryList->stream.Read(header, 12);
        if (header[0] == 1 && header[1] == 4)
        {
            int count = geometryList->stream.ReadInt();
            printf("[geometry:info] Geometry list contains %u geometries\n", count);
            if (count != 1)
            {
                printf("[geometry:error] Only a clump with 1 geometry is supported\n");
                SetError(0xabe6);
                return 0;
            }
            CModelFileChunk* chunk = ReadChunk(&geometryList->stream);
            if (chunk)
            {
                if (chunk->type == 15)
                {
                    chunk->stream.Read(header, 12);
                    if (header[0] == 1)
                    {
                        CModelGeometry* geometry = new CModelGeometry;
                        if (geometry->Read(&chunk->stream, chunk->version))
                            geometries.AddRecord(geometry);
                        else
                        {
                            printf("[info] Read geometry failed error = %u\n", geometry->GetError());
                            SetError(geometry->GetError());
                            SetDetail(geometry->GetDetail());
                            delete geometry;
                            return 0;
                        }
                    }
                }
                delete chunk;
            }
            return 1;
        }
        SetError(0xabe7);
    }
    return 0;
}

// 0x000b9500
// Not called.
inline DWORD CModelFileStream::SetBuffer(BYTE* buffer, DWORD size)
{
    data = buffer;
    length = size;
    position = 0;
    ended = 0;
    owned = 0;
    return size;
}

// 0x000b95a0
// Not called.
DWORD CModelFileChunk::SetBuffer(BYTE* buffer, DWORD size)
{
    return stream.SetBuffer(buffer, size);
}

// 0x000ba540
float ModelVectorDot(const CVector* a, const CVector* b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

// 0x000ba560
void ModelVectorCross(CVector* out, const CVector* a, const CVector* b)
{
    out->x = (a->y * b->z) - (b->y * a->z);
    out->y = (a->z * b->x) - (b->z * a->x);
    out->z = (a->x * b->y) - (b->x * a->y);
}

// 0x000ba5a0
void ModelVectorSubtract(CVector* out, const CVector* a, const CVector* b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

// 0x000ba5d0
void ModelVectorAdd(CVector* out, const CVector* a, const CVector* b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

// 0x000ba600
float ModelVectorLength(const CVector* vector)
{
    float z = vector->z, y = vector->y, x = vector->x;
    return sqrtf(x * x + y * y + z * z);
}

// 0x000ba630
void ModelVectorNormalize(CVector* out, const CVector* vector)
{
    float scale = 1.0f / ModelVectorLength(vector);
    out->x = scale * vector->x;
    out->y = scale * vector->y;
    out->z = scale * vector->z;
}
