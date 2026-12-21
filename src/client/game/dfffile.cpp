#include "game/modelfile.h"

// 0x000bb170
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

// 0x000bb280
DWORD CDffFile::StoreFrames(CModelFileChunk* chunk)
{
    if (!frames)
    {
        frames = chunk;
        return 1;
    }
    return 0;
}

// 0x000bb2a0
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

// 0x000bb2c0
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

// 0x000bb2e0
DWORD CDffFile::StoreStructure(CModelFileChunk* chunk)
{
    if (!structure)
    {
        structure = chunk;
        return 1;
    }
    return 0;
}

// 0x000bb300
DWORD CDffFile::StoreExtension(CModelFileChunk* chunk)
{
    if (!extension)
    {
        extension = chunk;
        return 1;
    }
    return 0;
}

// 0x000bb320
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

// 0x000bb460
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

// 0x000bb520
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

// 0x000bb5a0
DWORD __stdcall ModelSaveChunk(const CModelFileChunk* chunk, const char* filename)
{
    CModelFileStream output;
    output.Write(chunk, 12);
    output.Write(chunk->stream.data, chunk->stream.length);
    return output.SaveFile(filename);
}

// 0x000bb640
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

// 0x000bb820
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

// 0x000bb940
DWORD CDffFile::AppendChunk(CModelFileChunk* parent, const CModelFileChunk* child)
{
    if (!parent || !child)
        return 0;
    parent->stream.Write(child, 12);
    parent->stream.Write(child->stream.data, child->stream.length);
    parent->length += child->stream.length + 12;
    return 1;
}

// 0x000bb990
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

// 0x000bbaa0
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

// 0x000bbb30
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

// 0x000bbc80
bool CDffFile::IsModified()
{
    DWORD count = geometries.GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
        if (geometries.GetRecord(i)->IsModified())
            return true;
    return false;
}

// 0x000bbcc0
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

// 0x000bbf00
DWORD CDffFile::ReadGeometries()
{
    if (!geometryList)
        return 0;
    geometryList->stream.Reset();
    DWORD header[3];
    geometryList->stream.Read(header, 12);
    if (header[0] != 1 || header[1] != 4)
    {
        SetError(0xabe7);
        return 0;
    }
    if (geometryList->stream.ReadInt() != 1)
    {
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

// Out-of-line copies the original keeps (nothing calls them); transcribed (see tools: asmgen.py).
// 0x000bb040
__declspec(naked) void CModelFileStream::SetBuffer(BYTE*, DWORD)
{
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x01  ; mov dword ptr [ecx], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x08  ; mov dword ptr [ecx + 8], eax
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x04  ; mov dword ptr [ecx + 4], edx
    __asm _emit 0x88 __asm _emit 0x51 __asm _emit 0x0c  ; mov byte ptr [ecx + 0xc], dl
    __asm _emit 0x88 __asm _emit 0x51 __asm _emit 0x0d  ; mov byte ptr [ecx + 0xd], dl
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}
// 0x000bb0e0
__declspec(naked) void CModelFileChunk::SetBuffer(BYTE*, DWORD)
{
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x0c  ; mov dword ptr [ecx + 0xc], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x14  ; mov dword ptr [ecx + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x10  ; mov dword ptr [ecx + 0x10], edx
    __asm _emit 0x88 __asm _emit 0x51 __asm _emit 0x18  ; mov byte ptr [ecx + 0x18], dl
    __asm _emit 0x88 __asm _emit 0x51 __asm _emit 0x19  ; mov byte ptr [ecx + 0x19], dl
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}
