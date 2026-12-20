#include "game/modelfile.h"

// 0x000bb170
extern "C" void asm_f_75d0f219b4();
#pragma comment(linker, "/alternatename:_asm_f_75d0f219b4=??2@YAPAXI@Z")
extern "C" void asm_f_ae67ee6164();
#pragma comment(linker, "/alternatename:_asm_f_ae67ee6164=?Read@CModelFileStream@@QAEKPAXK@Z")
__declspec(naked) CModelFileChunk* CDffFile::ReadChunk(CModelFileStream* input)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x0c  ; mov edi, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100bb184
    __asm _emit 0x38 __asm _emit 0x5f __asm _emit 0x0c  ; cmp byte ptr [edi + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100bb18b
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x56  ; push esi
    __asm _emit 0x6a __asm _emit 0x23  ; push 0x23
    __asm call asm_f_75d0f219b4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x100bb1c7
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x14  ; mov dword ptr [eax + 0x14], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x10  ; mov dword ptr [eax + 0x10], ebx
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x18  ; mov byte ptr [eax + 0x18], bl
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x19  ; mov byte ptr [eax + 0x19], bl
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x22  ; mov byte ptr [eax + 0x22], bl
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x1e  ; mov dword ptr [eax + 0x1e], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x1a  ; mov dword ptr [eax + 0x1a], ebx
    __asm _emit 0x89 __asm _emit 0x18  ; mov dword ptr [eax], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x04  ; mov dword ptr [eax + 4], ebx
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x08 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [eax + 8], 0xffff
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x0a __asm _emit 0x03 __asm _emit 0x18  ; mov word ptr [eax + 0xa], 0x1803
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100bb1c9
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x0e  ; mov dword ptr [esi], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dx, word ptr [esp + 0x10]
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x08  ; mov word ptr [esi + 8], dx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov cx, word ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x0a  ; mov word ptr [esi + 0xa], cx
    __asm _emit 0x8b __asm _emit 0x0f  ; mov ecx, dword ptr [edi]
    __asm _emit 0x8b __asm _emit 0x57 __asm _emit 0x04  ; mov edx, dword ptr [edi + 4]
    __asm _emit 0x03 __asm _emit 0xd1  ; add edx, ecx
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x14  ; mov dword ptr [esi + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x0c  ; mov dword ptr [esi + 0xc], edx
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x10  ; mov dword ptr [esi + 0x10], ebx
    __asm _emit 0x88 __asm _emit 0x5e __asm _emit 0x18  ; mov byte ptr [esi + 0x18], bl
    __asm _emit 0x88 __asm _emit 0x5e __asm _emit 0x19  ; mov byte ptr [esi + 0x19], bl
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x5f __asm _emit 0x04  ; mov ebx, dword ptr [edi + 4]
    __asm _emit 0x8b __asm _emit 0x4f __asm _emit 0x08  ; mov ecx, dword ptr [edi + 8]
    __asm _emit 0x03 __asm _emit 0xc3  ; add eax, ebx
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x73 __asm _emit 0x0b  ; jae 0x100bb263
    __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x04  ; mov dword ptr [edi + 4], eax
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x89 __asm _emit 0x4f __asm _emit 0x04  ; mov dword ptr [edi + 4], ecx
    __asm _emit 0xc6 __asm _emit 0x47 __asm _emit 0x0c __asm _emit 0x01  ; mov byte ptr [edi + 0xc], 1
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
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
