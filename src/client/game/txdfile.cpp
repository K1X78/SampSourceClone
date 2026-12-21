#include "game/modelfile.h"

// 0x000bda10
CModelFileChunk* CTxdFile::ReadChunk(CModelFileStream* input)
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
// 0x000bdb20
DWORD CTxdFile::ReadStructure(CModelFileChunk* chunk)
{
    if (!structure)
    {
        structure = chunk;
        DWORD count = 0;
        chunk->stream.Read(&count, 2);
        textureCount = (WORD)count;
        return 1;
    }
    else
        return 0;
}
// 0x000bdb60
DWORD CTxdFile::ReadTexture(CModelFileChunk* chunk)
{
    DWORD header[3];
    CModelFileStream* input = &chunk->stream;
    input->Read(header, 12);
    if (header[0] != 1)
        return 0;
    TxdTextureInfo info;
    memset(&info, 0, sizeof(info));
    info.platform = input->ReadInt();
    if (info.platform != 8 && info.platform != 9)
    {
        SetError(0xd2f6);
        return 0;
    }
    info.filter = input->ReadInt();
    char name[65], mask[65];
    memset(name, 0, sizeof(name));
    memset(mask, 0, sizeof(mask));
    input->Read(name, 32);
    if (strlen(name) > 31)
    {
        SetError(0xd2f5);
        return 0;
    }
    strncpy(info.name, name, 31);
    input->Read(mask, 32);
    if (strlen(mask) > 31)
    {
        SetError(0xd2f5);
        return 0;
    }
    strncpy(info.mask, mask, 31);
    info.rasterFormat = input->ReadInt();
    info.alpha = input->ReadInt();
    info.width = input->ReadWord();
    info.height = input->ReadWord();
    if (info.width > 2048 || info.height > 2048)
    {
        SetError(0xd2f7);
        return 0;
    }
    info.depth = input->ReadByte();
    info.levels = input->ReadByte();
    info.rasterType = input->ReadByte();
    input->ReadByte();
    ++parsedCount;
    return 1;
}
// 0x000bdd80
DWORD CTxdFile::ReadChildren(CModelFileChunk* parent)
{
    CModelFileStream* input = &parent->stream;
    CModelFileChunk* chunk = ReadChunk(input);
    while (chunk)
    {
        switch (chunk->type)
        {
            case 1:
                if (!ReadStructure(chunk))
                    delete chunk;
                break;
            case 0x15:
                if (!ReadTexture(chunk))
                {
                    delete chunk;
                    if (!error)
                        error = 0xd2f2;
                    return 0;
                }
                // Native retains successful texture chunks without publishing a pointer.
                break;
            default:
                delete chunk;
                break;
        }
        chunk = ReadChunk(input);
    }
    return 1;
}
// 0x000bde10
DWORD CTxdFile::LoadFile(const char* filename)
{
    if (!stream.LoadFile(filename))
        return 0xffffffff;
    fileLength = stream.length;
    root = ReadChunk(&stream);
    if (root)
    {
        if (root->type == 0x16)
        {
            ReadChildren(root);
            if (textureCount != parsedCount)
            {
                if (!error)
                    error = 0xd2f2;
                return 0;
            }
        }
        else
        {
            if (!error)
                error = 54000;
            return 0;
        }
    }
    return 1;
}
