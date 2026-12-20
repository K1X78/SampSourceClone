#include "game/modelfile.h"

// 0x000bda10
extern "C" void asm_f_75d0f219b4();
#pragma comment(linker, "/alternatename:_asm_f_75d0f219b4=??2@YAPAXI@Z")
extern "C" void asm_f_ae67ee6164();
#pragma comment(linker, "/alternatename:_asm_f_ae67ee6164=?Read@CModelFileStream@@QAEKPAXK@Z")
__declspec(naked) CModelFileChunk* CTxdFile::ReadChunk(CModelFileStream* input)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x0c  ; mov edi, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100bda24
    __asm _emit 0x38 __asm _emit 0x5f __asm _emit 0x0c  ; cmp byte ptr [edi + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100bda2b
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x56  ; push esi
    __asm _emit 0x6a __asm _emit 0x23  ; push 0x23
    __asm call asm_f_75d0f219b4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x100bda67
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
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100bda69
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
    __asm _emit 0x73 __asm _emit 0x0b  ; jae 0x100bdb03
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
