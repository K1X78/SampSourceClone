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
    if (unknown20)
    {
        free(unknown20);
        unknown20 = 0;
    }
    hasColors = 1;
    unknown1b = 1;
    colors = calloc(vertexCount, 4);
    unknown20 = calloc(vertexCount, 4);
    for (DWORD i = 0; i != (DWORD)vertexCount; ++i)
    {
        ((BYTE*)colors)[i * 4] = first[0];
        ((BYTE*)colors)[i * 4 + 1] = first[1];
        ((BYTE*)colors)[i * 4 + 2] = first[2];
        ((BYTE*)colors)[i * 4 + 3] = first[3];
        ((BYTE*)unknown20)[i * 4] = second[0];
        ((BYTE*)unknown20)[i * 4 + 1] = second[1];
        ((BYTE*)unknown20)[i * 4 + 2] = second[2];
        ((BYTE*)unknown20)[i * 4 + 3] = second[3];
    }
    return 1;
}

// 0x000bc600
extern "C" void asm_f_75d0f219b4();
#pragma comment(linker, "/alternatename:_asm_f_75d0f219b4=??2@YAPAXI@Z")
extern "C" void asm_f_ae67ee6164();
#pragma comment(linker, "/alternatename:_asm_f_ae67ee6164=?Read@CModelFileStream@@QAEKPAXK@Z")
__declspec(naked) CModelFileChunk* CModelGeometry::ReadChunk(CModelFileStream* input)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x0c  ; mov edi, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100bc614
    __asm _emit 0x38 __asm _emit 0x5f __asm _emit 0x0c  ; cmp byte ptr [edi + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100bc61b
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x56  ; push esi
    __asm _emit 0x6a __asm _emit 0x23  ; push 0x23
    __asm call asm_f_75d0f219b4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x100bc657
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
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100bc659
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
    __asm _emit 0x73 __asm _emit 0x0b  ; jae 0x100bc6f3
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
    skin.unknown3 = input->ReadByte();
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
    skin.unknown14 = input->ReadDword();
    skin.unknown18 = input->ReadDword();
    skin.unknown1c = input->ReadDword();
    if (skin.unknown14 > 0 || skin.unknown18 > 0 || skin.unknown1c > 0)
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
    if (unknown20)
    {
        free(unknown20);
        unknown20 = 0;
    }
    unknown20 = calloc(vertexCount, 4);
    memcpy(unknown20, colors, (DWORD)vertexCount * 4);
    int count = other->GetVertexCount();
    if (count > vertexCount)
        count = vertexCount;
    memcpy(unknown20, other->GetVertexColors(), (DWORD)count * 4);
    unknown1b = 1;
    modified = 1;
    return true;
}

// 0x000bcc40
extern "C" void asm_f_310e6186c3();
#pragma comment(linker, "/alternatename:_asm_f_310e6186c3=?BuildStructure@CModelGeometry@@QAEPAUCModelFileChunk@@XZ")
extern "C" void asm_f_4fd143b53a();
#pragma comment(linker, "/alternatename:_asm_f_4fd143b53a=??3@YAXPAX@Z")
extern "C" void asm_f_6095779742();
#pragma comment(linker, "/alternatename:_asm_f_6095779742=?RemoveExtension@CModelGeometry@@QAE_NK@Z")
extern "C" void asm_f_6f9d6c65d9();
#pragma comment(linker, "/alternatename:_asm_f_6f9d6c65d9=_free")
extern "C" void asm_f_75d0f219b4();
#pragma comment(linker, "/alternatename:_asm_f_75d0f219b4=??2@YAPAXI@Z")
extern "C" void asm_f_af3794d64b();
#pragma comment(linker, "/alternatename:_asm_f_af3794d64b=?AppendChunk@CModelGeometry@@QAEKPAUCModelFileChunk@@PBU2@@Z")
extern "C" void asm_f_b02c89edc8();
#pragma comment(linker, "/alternatename:_asm_f_b02c89edc8=?Write@CModelFileStream@@QAEKPBXK@Z")
__declspec(naked) CModelFileChunk* CModelGeometry::BuildChunk()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x6a __asm _emit 0x23  ; push 0x23
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm call asm_f_75d0f219b4
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x31  ; je 0x100bcc8a
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x14  ; mov dword ptr [eax + 0x14], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x10  ; mov dword ptr [eax + 0x10], ebx
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x18  ; mov byte ptr [eax + 0x18], bl
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x19  ; mov byte ptr [eax + 0x19], bl
    __asm _emit 0x88 __asm _emit 0x58 __asm _emit 0x22  ; mov byte ptr [eax + 0x22], bl
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x1e  ; mov dword ptr [eax + 0x1e], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x1a  ; mov dword ptr [eax + 0x1a], ebx
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x89 __asm _emit 0x18  ; mov dword ptr [eax], ebx
    __asm _emit 0x89 __asm _emit 0x58 __asm _emit 0x04  ; mov dword ptr [eax + 4], ebx
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x08 __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [eax + 8], 0xffff
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x0a __asm _emit 0x03 __asm _emit 0x18  ; mov word ptr [eax + 0xa], 0x1803
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebp
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100bcc90
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm _emit 0x8b __asm _emit 0xeb  ; mov ebp, ebx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_310e6186c3
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x57  ; push edi
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x00 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp], 0xf
    __asm call asm_f_af3794d64b
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x21  ; je 0x100bccce
    __asm _emit 0x38 __asm _emit 0x5f __asm _emit 0x19  ; cmp byte ptr [edi + 0x19], bl
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x100bccc5
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x0c  ; mov eax, dword ptr [edi + 0xc]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100bccc5
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x89 __asm _emit 0x5f __asm _emit 0x0c  ; mov dword ptr [edi + 0xc], ebx
    __asm _emit 0x57  ; push edi
    __asm call asm_f_4fd143b53a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x4c  ; mov eax, dword ptr [esi + 0x4c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_af3794d64b
    __asm _emit 0x39 __asm _emit 0x5e __asm _emit 0x20  ; cmp dword ptr [esi + 0x20], ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100bcd94
    __asm _emit 0x6a __asm _emit 0x23  ; push 0x23
    __asm call asm_f_75d0f219b4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x100bcd1e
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
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100bcd20
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x8d __asm _emit 0x6f __asm _emit 0x0c  ; lea ebp, [edi + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0xc7 __asm _emit 0x07 __asm _emit 0xf9 __asm _emit 0xf2 __asm _emit 0x53 __asm _emit 0x02  ; mov dword ptr [edi], 0x253f2f9
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x50 __asm _emit 0x50 __asm _emit 0x50 __asm _emit 0x37  ; mov dword ptr [esp + 0x1c], 0x37505050
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x12  ; mov edx, dword ptr [esi + 0x12]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x20  ; mov eax, dword ptr [esi + 0x20]
    __asm _emit 0xc1 __asm _emit 0xe2 __asm _emit 0x02  ; shl edx, 2
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x4f __asm _emit 0x14  ; mov ecx, dword ptr [edi + 0x14]
    __asm _emit 0x89 __asm _emit 0x4f __asm _emit 0x04  ; mov dword ptr [edi + 4], ecx
    __asm _emit 0x68 __asm _emit 0xf9 __asm _emit 0xf2 __asm _emit 0x53 __asm _emit 0x02  ; push 0x253f2f9
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6095779742
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x50  ; mov edx, dword ptr [esi + 0x50]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_af3794d64b
    __asm _emit 0x38 __asm _emit 0x5d __asm _emit 0x0d  ; cmp byte ptr [ebp + 0xd], bl
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x100bcd87
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x00  ; mov eax, dword ptr [ebp]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100bcd87
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x89 __asm _emit 0x5d __asm _emit 0x00  ; mov dword ptr [ebp], ebx
    __asm _emit 0x57  ; push edi
    __asm call asm_f_4fd143b53a
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x14  ; mov ebp, dword ptr [esp + 0x14]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x50  ; mov eax, dword ptr [esi + 0x50]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_af3794d64b
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xc5  ; mov eax, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0xc3  ; ret 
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
                unknown60 = 1;
                unknown61 = extension->stream.ReadDword();
                unknown65 = extension->stream.ReadDword();
                unknown69 = extension->stream.ReadDword();
                if (unknown65 >= 100000)
                {
                    SetError(0xabe5);
                    return false;
                }
                for (DWORD i = 0; i < unknown65; ++i)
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
                    unknown1b = 1;
                    extension->stream.Skip(4);
                    unknown20 = calloc(vertexCount, 4);
                    if (!unknown20 || extension->stream.Remaining() < (DWORD)vertexCount * 4)
                    {
                        SetError(0xabe1);
                        SetDetail(0x253f2f9);
                        return false;
                    }
                    extension->stream.Read(unknown20, (DWORD)vertexCount * 4);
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
extern "C" void asm_f_6f9d6c65d9();
#pragma comment(linker, "/alternatename:_asm_f_6f9d6c65d9=_free")
extern "C" void asm_f_7b33741db4();
#pragma comment(linker, "/alternatename:_asm_f_7b33741db4=?AddRecord@?$CRecordArray@PAUCModelMaterialRecord@@@@QAEHPAUCModelMaterialRecord@@@Z")
extern "C" void asm_f_ae67ee6164();
#pragma comment(linker, "/alternatename:_asm_f_ae67ee6164=?Read@CModelFileStream@@QAEKPAXK@Z")
extern "C" void asm_f_e28d246cb1();
#pragma comment(linker, "/alternatename:_asm_f_e28d246cb1=?Skip@CModelFileStream@@QAEKK@Z")
extern "C" void asm_f_f0601a856a();
#pragma comment(linker, "/alternatename:_asm_f_f0601a856a=_calloc")
__declspec(naked) bool CModelGeometry::ReadMaterial(CModelFileStream* input)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x50  ; sub esp, 0x50
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x68 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; push 0xa4
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebp
    __asm call asm_f_f0601a856a
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x68  ; mov esi, dword ptr [esp + 0x68]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; lea eax, [esp + 0x3c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01  ; cmp dword ptr [esp + 0x38], 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xf8 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd5b6
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x1c  ; cmp dword ptr [esp + 0x3c], 0x1c
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xed __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd5b6
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x64  ; mov edx, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; lea eax, [esp + 0x68]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x17  ; mov dword ptr [edi], edx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; mov ecx, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x68  ; lea edx, [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x4f __asm _emit 0x04  ; mov dword ptr [edi + 4], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; mov eax, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x08  ; mov dword ptr [edi + 8], eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x64  ; mov edx, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; lea eax, [esp + 0x68]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x57 __asm _emit 0x0c  ; mov dword ptr [edi + 0xc], edx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; mov ecx, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x68  ; lea edx, [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x4f __asm _emit 0x10  ; mov dword ptr [edi + 0x10], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; mov eax, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x47 __asm _emit 0x14  ; mov dword ptr [edi + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x6c  ; mov dword ptr [esp + 0x6c], ebx
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x0c  ; mov eax, dword ptr [edi + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x64  ; mov edx, dword ptr [esp + 0x64]
    __asm _emit 0xbb __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, 2
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x89 __asm _emit 0x57 __asm _emit 0x18  ; mov dword ptr [edi + 0x18], edx
    __asm _emit 0x76 __asm _emit 0x29  ; jbe 0x100bd2af
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x02  ; mov eax, dword ptr [ebp + 2]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd294
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x02 __asm _emit 0xe8 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 2], 0xabe8
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x0c  ; mov eax, dword ptr [edi + 0xc]
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0x06  ; mov dword ptr [ebp + 6], eax
    __asm _emit 0x57  ; push edi
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x33 __asm _emit 0xed  ; xor ebp, ebp
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100bd3bd
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x20  ; add edi, 0x20
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x06  ; cmp dword ptr [esp + 0x54], 6
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xcf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd3a8
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4c  ; lea edx, [esp + 0x4c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01  ; cmp dword ptr [esp + 0x48], 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd4b6
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x04  ; cmp dword ptr [esp + 0x4c], 4
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xb9 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd4b6
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x68  ; lea eax, [esp + 0x68]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x6c], 0
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; mov ecx, dword ptr [esp + 0x64]
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x89 __asm _emit 0x4f __asm _emit 0xfc  ; mov dword ptr [edi - 4], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x39 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; cmp dword ptr [esp + 0x24], ebx
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x52 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd484
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x20  ; cmp eax, 0x20
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0x45 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x100bd484
    __asm _emit 0x50  ; push eax
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x39 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; cmp dword ptr [esp + 0x24], ebx
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xf2 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd452
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x20  ; cmp eax, 0x20
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0xe5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x100bd452
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4f __asm _emit 0x20  ; lea ecx, [edi + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x03  ; cmp dword ptr [esp + 0x18], 3
    __asm _emit 0x75 __asm _emit 0x12  ; jne 0x100bd3a0
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x100bd3a8
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_e28d246cb1
    __asm _emit 0xeb __asm _emit 0x08  ; jmp 0x100bd3a8
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x78  ; jne 0x100bd420
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x0c  ; mov ecx, dword ptr [eax + 0xc]
    __asm _emit 0x45  ; inc ebp
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x44  ; add edi, 0x44
    __asm _emit 0x3b __asm _emit 0xe9  ; cmp ebp, ecx
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x05 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jne 0x100bd2c0
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x83 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x03  ; cmp dword ptr [esp + 0x18], 3
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc2 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd598
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x69 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100bd54d
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ae67ee6164
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov eax, dword ptr [esp + 0x30]
    __asm _emit 0x83 __asm _emit 0xef __asm _emit 0x0c  ; sub edi, 0xc
    __asm _emit 0x3d __asm _emit 0xfc __asm _emit 0xf2 __asm _emit 0x53 __asm _emit 0x02  ; cmp eax, 0x253f2fc
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xe4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100bd4e8
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x100bd53c
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0xe9 __asm _emit 0x23 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x100bd543
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x02  ; mov ecx, dword ptr [eax + 2]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd432
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 2], 0xabe7
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x06 __asm _emit 0x07 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 6], 7
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x02  ; mov ecx, dword ptr [eax + 2]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd464
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 2], 0xabe7
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x06 __asm _emit 0x06 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 6], 6
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x02  ; mov ecx, dword ptr [eax + 2]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd496
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 2], 0xabe7
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x06 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 6], 5
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x02  ; mov ecx, dword ptr [eax + 2]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd4c8
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 2], 0xabe7
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x06 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 6], 4
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x3d __asm _emit 0xf6 __asm _emit 0xf2 __asm _emit 0x53 __asm _emit 0x02  ; cmp eax, 0x253f2f6
    __asm _emit 0x75 __asm _emit 0x15  ; jne 0x100bd504
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x73 __asm _emit 0x3d  ; jae 0x100bd53c
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0xeb __asm _emit 0x3f  ; jmp 0x100bd543
    __asm _emit 0x3d __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x120
    __asm _emit 0x75 __asm _emit 0x15  ; jne 0x100bd520
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x73 __asm _emit 0x21  ; jae 0x100bd53c
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0xeb __asm _emit 0x23  ; jmp 0x100bd543
    __asm _emit 0x3d __asm _emit 0x35 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x135
    __asm _emit 0x75 __asm _emit 0x43  ; jne 0x100bd56a
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x73 __asm _emit 0x05  ; jae 0x100bd53c
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100bd543
    __asm _emit 0xc6 __asm _emit 0x46 __asm _emit 0x0c __asm _emit 0x01  ; mov byte ptr [esi + 0xc], 1
    __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x04  ; mov dword ptr [esi + 4], ecx
    __asm _emit 0x2b __asm _emit 0xfa  ; sub edi, edx
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x97 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jne 0x100bd3e4
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x58  ; add ecx, 0x58
    __asm call asm_f_7b33741db4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0xb0 __asm _emit 0x01  ; mov al, 1
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x51 __asm _emit 0x02  ; mov edx, dword ptr [ecx + 2]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd57c
    __asm _emit 0xc7 __asm _emit 0x41 __asm _emit 0x02 __asm _emit 0xe2 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ecx + 2], 0xabe2
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x06  ; mov dword ptr [ecx + 6], eax
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x02  ; mov ecx, dword ptr [eax + 2]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd5aa
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 2], 0xabe7
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x06 __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 6], 8
    __asm _emit 0xe9 __asm _emit 0xe4 __asm _emit 0xfc __asm _emit 0xff __asm _emit 0xff  ; jmp 0x100bd29a
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x02  ; mov eax, dword ptr [ebp + 2]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100bd5c4
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x02 __asm _emit 0xe7 __asm _emit 0xab __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 2], 0xabe7
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0x06 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp + 6], 9
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100bd5d8
    __asm _emit 0x57  ; push edi
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x50  ; add esp, 0x50
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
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

// Keeps the record-array insert that the transcribed material reader calls.
template int CRecordArray<CModelMaterialRecord*>::AddRecord(CModelMaterialRecord*);
