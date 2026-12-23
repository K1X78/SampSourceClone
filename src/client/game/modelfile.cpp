#include "game/modelfile.h"
#include "LzmaLib.h"
#include "game/custommodels.h"
// 0x00117458
BYTE g_modelLzmaProperties[5] = { 0x5D, 0x0, 0x0, 0x1, 0x0 };
// 0x000e5c6c
extern __declspec(selectany) const char g_customTxdVerifyError[] = "[warning] Could not verify 0x%X.txd. Error(%d) Deleting..";
// 0x000e5c30
extern __declspec(selectany) const char g_customTxdCountError[] = "[warning] Too many textures in 0x%X.txd. (%u) Deleting..";
// 0x000e5ddc
extern __declspec(selectany) const char g_customDffVerifyError[] = "[warning] Could not validate 0x%X.dff. Error(%d) Deleting..";
// 0x000e5d98
extern __declspec(selectany) const char g_customDffParseError[] = "[warning] Could not validate 0x%X.dff. Error(%d:0x%X) Deleting..";

// 0x000ba660
DWORD CModelFileStream::WriteFileChunks(FILE* file)
{
    BYTE* buffer = data;
    DWORD offset = 0;
    while (offset < length)
    {
        DWORD next = offset + 1024;
        if (next < length)
        {
            fwrite(buffer + offset, 1, 1024, file);
            offset = next;
        }
        else
        {
            fwrite(buffer + offset, 1, length - offset, file);
            offset = length;
        }
    }
    return length;
}

// 0x000ba6c0
DWORD CModelFileStream::SaveFile(const char* filename)
{
    FILE* file = fopen(filename, g_customDownloadWriteMode);
    if (!file)
        return 0;
    WriteFileChunks(file);
    fclose(file);
    return length;
}

// 0x000ba700
DWORD CModelFileStream::SaveHandle(FILE* file)
{
    return WriteFileChunks(file);
}

// 0x000ba710
bool CModelFileStream::CopyBuffer()
{
    BYTE* copy = (BYTE*)malloc(length);
    if (!copy)
        return false;
    memcpy(copy, data, length);
    data = copy;
    owned = 1;
    return true;
}

// 0x000ba750
DWORD CModelFileStream::Write(const void* input, DWORD count)
{
    if (position + count > length)
    {
        if (!owned)
            CopyBuffer();
        DWORD extra = count - length + position;
        data = (BYTE*)realloc(data, length + extra);
        length += extra;
    }
    memcpy(data + position, input, count);
    position += count;
    return count;
}

// 0x000ba7d0
DWORD CModelFileStream::Read(void* output, DWORD count)
{
    memset(output, 0, count);
    if (position + count > length)
        count = length - position;
    if (count <= 0)
        return 0;
    memcpy(output, data + position, count);
    DWORD next = position + count;
    if (next < length)
        position = next;
    else
    {
        position = length;
        ended = 1;
    }
    return count;
}

// 0x000ba850
int CModelFileStream::Compress()
{
    BYTE properties[5];
    DWORD propertySize = 5;
    DWORD size = length;
    scratchLength = size;
    if (compressed)
        return -1;
    scratch = (BYTE*)malloc(size);
    int result = LzmaCompress(scratch, (size_t*)&scratchLength, data, size, properties, (size_t*)&propertySize, 1, 0x10000, 3, 0, 2, 32, 1);
    if (result == 0)
    {
        if (owned)
            free(data);
        data = scratch;
        owned = 1;
        length = scratchLength;
        compressed = 1;
    }
    else
    {
        free(scratch);
        compressed = 0;
    }
    return result;
}

// 0x000ba900
int CModelFileStream::Decompress(DWORD outputLength)
{
    if (!compressed)
        return -1;
    scratch = (BYTE*)malloc(outputLength);
    int result = LzmaUncompress(scratch, (size_t*)&outputLength, data, (SizeT*)&length, g_modelLzmaProperties, 5);
    if (result == 0)
    {
        if (owned)
            free(data);
        owned = 1;
        data = scratch;
        length = outputLength;
        compressed = 0;
    }
    else
    {
        free(scratch);
        compressed = 1;
    }
    return result;
}

// 0x000ba990
DWORD CModelFileStream::LoadFile(const char* filename)
{
    BYTE buffer[2048];
    position = 0;
    if (owned && data)
    {
        free(data);
        data = 0;
    }
    FILE* file = fopen(filename, g_customDownloadReadMode);
    if (!file)
        return 0;
    owned = 1;
    data = (BYTE*)malloc(1);
    length = 1;
    // Native loops on the VC7 FILE EOF bit (_iobuf::_flag & _IOEOF), without a
    // separate ferror escape. The UCRT's FILE has another layout (bit 0x10 of
    // its flags is the error bit), so the same test there never ends at the end
    // of the file; feof() reports the native EOF bit's condition.
    while (!feof(file))
    {
        DWORD count = (DWORD)fread(buffer, 1, 2048, file);
        Write(buffer, count);
    }
    fclose(file);
    position = 0;
    ended = 0;
    return length;
}

// Equivalent native forwarding entry at RVA 0x000b8b70; original duplicate identity unknown.
// 0x000baa50
DWORD CModelFileStream::WriteDword(DWORD value)
{
    return Write(&value, 4);
}

// 0x000baa60
DWORD CModelFileStream::WriteWord(WORD value)
{
    return Write(&value, 2);
}

