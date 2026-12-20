#include "game/modelfile.h"
// 0x0011f8d8
extern __declspec(selectany) const float g_modelCollisionVertexScale = 128.0f;
// 0x0011f8dc
extern __declspec(selectany) const float g_modelCollisionVertexInvScale = 0.0078125f;
struct ModelCollisionVector
{
    float x, y, z;
};

// 0x000b95d0
DWORD CModelCollisionFile::SetInitialHeaderSize()
{
    *(DWORD*)(nativeState + 4) = 0x74;
    return 1;
}

// 0x000b95e0
DWORD CModelCollisionFile::CalculateGeometryBounds(const CModelGeometry* geometry, float* minimum, float* maximum)
{
    minimum[0] = 100000.0f;
    minimum[1] = 100000.0f;
    minimum[2] = 100000.0f;
    maximum[0] = -100000.0f;
    maximum[1] = -100000.0f;
    maximum[2] = -100000.0f;
    if (!geometry->morph.vertices)
        return 0;
    for (DWORD i = 0; i != (DWORD)geometry->vertexCount; ++i)
    {
        if (((float*)geometry->morph.vertices)[i * 3] < minimum[0])
            minimum[0] = ((float*)geometry->morph.vertices)[i * 3];
        if (((float*)geometry->morph.vertices)[i * 3 + 1] < minimum[1])
            minimum[1] = ((float*)geometry->morph.vertices)[i * 3 + 1];
        if (((float*)geometry->morph.vertices)[i * 3 + 2] < minimum[2])
            minimum[2] = ((float*)geometry->morph.vertices)[i * 3 + 2];
        if (((float*)geometry->morph.vertices)[i * 3] > maximum[0])
            maximum[0] = ((float*)geometry->morph.vertices)[i * 3];
        if (((float*)geometry->morph.vertices)[i * 3 + 1] > maximum[1])
            maximum[1] = ((float*)geometry->morph.vertices)[i * 3 + 1];
        if (((float*)geometry->morph.vertices)[i * 3 + 2] > maximum[2])
            maximum[2] = ((float*)geometry->morph.vertices)[i * 3 + 2];
    }
    return 1;
}

// 0x000b96e0
DWORD CModelCollisionFile::SetGeometryBounds(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, (float*)(nativeState + 0x20), (float*)(nativeState + 0x2c));
    memcpy(nativeState + 0x44, geometry->morph.sphere + 3, 4);
    return 1;
}

// 0x000b9710
DWORD CModelCollisionFile::BuildGeometry(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, (float*)(nativeState + 0x20), (float*)(nativeState + 0x2c));
    memcpy(nativeState + 0x44, geometry->morph.sphere + 3, 4);
    if (geometry->morph.hasVertices)
    {
        if (*(void**)(nativeState + 0x88))
        {
            free(*(void**)(nativeState + 0x88));
            *(void**)(nativeState + 0x88) = 0;
        }
        *(void**)(nativeState + 0x88) = calloc(geometry->triangleCount, 8);
        *(DWORD*)(nativeState + 0x8c) = geometry->triangleCount;
        for (DWORD i = 0; i != (DWORD)geometry->triangleCount; ++i)
        {
            (*(ModelCollisionTriangle**)(nativeState + 0x88))[i].vertices[0] = ((WORD*)geometry->triangles)[i * 4 + 3];
            (*(ModelCollisionTriangle**)(nativeState + 0x88))[i].vertices[1] = ((WORD*)geometry->triangles)[i * 4];
            (*(ModelCollisionTriangle**)(nativeState + 0x88))[i].vertices[2] = ((WORD*)geometry->triangles)[i * 4 + 1];
            (*(ModelCollisionTriangle**)(nativeState + 0x88))[i].surface = 0;
            (*(ModelCollisionTriangle**)(nativeState + 0x88))[i].lighting = 255;
        }
        if (*(void**)(nativeState + 0x90))
        {
            free(*(void**)(nativeState + 0x90));
            *(void**)(nativeState + 0x90) = 0;
        }
        *(void**)(nativeState + 0x90) = calloc(geometry->vertexCount, 6);
        *(DWORD*)(nativeState + 0x94) = geometry->vertexCount;
        for (DWORD i = 0; i != (DWORD)geometry->vertexCount; ++i)
        {
            (*(ModelCollisionVertex**)(nativeState + 0x90))[i].values[0] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3] * g_modelCollisionVertexScale);
            (*(ModelCollisionVertex**)(nativeState + 0x90))[i].values[1] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3 + 1] * g_modelCollisionVertexScale);
            (*(ModelCollisionVertex**)(nativeState + 0x90))[i].values[2] = (SHORT)(((const float*)geometry->morph.vertices)[i * 3 + 2] * g_modelCollisionVertexScale);
        }
        return 1;
    }
    return 0;
}

// 0x000b98a0
bool CModelCollisionFile::ContainsVertex(const ModelCollisionVertex* vertex, const ModelCollisionBounds* bounds)
{
    float p[3];
    p[0] = vertex->values[0] * g_modelCollisionVertexInvScale;
    p[1] = vertex->values[1] * g_modelCollisionVertexInvScale;
    p[2] = vertex->values[2] * g_modelCollisionVertexInvScale;
    if (p[0] >= bounds->minimum[0] && p[0] <= bounds->maximum[0] && p[1] >= bounds->minimum[1] && p[1] <= bounds->maximum[1] && p[2] >= bounds->minimum[2] && p[2] <= bounds->maximum[2])
        return true;
    return false;
}

// 0x000b9950
bool CModelCollisionFile::TriangleHasVertexInBounds(const ModelCollisionTriangle* triangle, const ModelCollisionBounds* bounds)
{
    ModelCollisionVertex* vertices = *(ModelCollisionVertex**)(nativeState + 0x90);
    if (ContainsVertex(vertices + triangle->vertices[0], bounds) || ContainsVertex(vertices + triangle->vertices[1], bounds) ||
        ContainsVertex(vertices + triangle->vertices[2], bounds))
        return true;
    return false;
}

// 0x000b99c0
void CModelCollisionFile::MinVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value)
{
    if (value->values[0] < target->values[0])
        target->values[0] = value->values[0];
    if (value->values[1] < target->values[1])
        target->values[1] = value->values[1];
    if (value->values[2] < target->values[2])
        target->values[2] = value->values[2];
}

// 0x000b9a00
void CModelCollisionFile::MaxVertex(ModelCollisionVertex* target, const ModelCollisionVertex* value)
{
    if (value->values[0] > target->values[0])
        target->values[0] = value->values[0];
    if (value->values[1] > target->values[1])
        target->values[1] = value->values[1];
    if (value->values[2] > target->values[2])
        target->values[2] = value->values[2];
}

// 0x000b9d10
void CModelCollisionNode::CountLeaves(DWORD* count)
{
    CModelCollisionNode* node = this;
    while (node->left)
    {
        node->left->CountLeaves(count);
        node = node->right;
    }
    if (node->triangles.size() > 0)
        ++*count;
    // Keeps the out-of-line helpers the original has here (the transcribed
    // save and destructor no longer reference them).
    if (0)
    {
        CModelFileStream* stream = 0;
        stream->WriteInt(0);
        stream->GetPosition();
        ((CModelCollisionBoxArray*)0)->GetRecord(((CModelCollisionBoxArray*)0)->GetRecordCount());
        ((CModelCollisionSphereArray*)0)->GetRecord(((CModelCollisionSphereArray*)0)->GetRecordCount());
        delete this;
    }
}

// 0x000b9d50
extern "C" void asm_g_1167b8();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_33cff9b0f4();
#pragma comment(linker, "/alternatename:_asm_f_33cff9b0f4=?SaveFile@CModelFileStream@@QAEKPBD@Z")
extern "C" void asm_f_38cddbb28d();
#pragma comment(linker, "/alternatename:_asm_f_38cddbb28d=_strncpy")
extern "C" void asm_f_4ab07f1011();
#pragma comment(linker, "/alternatename:_asm_f_4ab07f1011=?SetInitialHeaderSize@CModelCollisionFile@@QAEKXZ")
extern "C" void asm_f_6f9d6c65d9();
#pragma comment(linker, "/alternatename:_asm_f_6f9d6c65d9=_free")
extern "C" void asm_f_b02c89edc8();
#pragma comment(linker, "/alternatename:_asm_f_b02c89edc8=?Write@CModelFileStream@@QAEKPBXK@Z")
__declspec(naked) DWORD CModelCollisionFile::SaveFile(const char* filename, const char* modelName)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1167b8 + 8  ; 68b8671110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x18  ; sub esp, 0x18
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edi
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edi
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edi
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00  ; mov byte ptr [esp + 0x1c], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1d __asm _emit 0x00  ; mov byte ptr [esp + 0x1d], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x26 __asm _emit 0x00  ; mov byte ptr [esp + 0x26], 0
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x22  ; mov dword ptr [esp + 0x22], edi
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1e  ; mov dword ptr [esp + 0x1e], edi
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; mov eax, dword ptr [esp + 0x3c]
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4e __asm _emit 0x08  ; lea ecx, [esi + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], edi
    __asm call asm_f_38cddbb28d
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_4ab07f1011
    __asm _emit 0x6a __asm _emit 0x78  ; push 0x78
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0xae __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, dword ptr [esi + 0x84]
    __asm _emit 0x3b __asm _emit 0xef  ; cmp ebp, edi
    __asm _emit 0x74 __asm _emit 0x5b  ; je 0x100b9e22
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov ebx, dword ptr [esp + 0x14]
    __asm _emit 0x83 __asm _emit 0xc3 __asm _emit 0xfc  ; add ebx, -4
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x48  ; mov word ptr [esi + 0x48], bp
    __asm _emit 0x3b __asm _emit 0xbe __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, dword ptr [esi + 0x84]
    __asm _emit 0x73 __asm _emit 0x2d  ; jae 0x100b9e07
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x80]
    __asm _emit 0x83 __asm _emit 0x3c __asm _emit 0xba __asm _emit 0x00  ; cmp dword ptr [edx + edi*4], 0
    __asm _emit 0x74 __asm _emit 0x21  ; je 0x100b9e07
    __asm _emit 0x3b __asm _emit 0xbe __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp edi, dword ptr [esi + 0x84]
    __asm _emit 0x72 __asm _emit 0x04  ; jb 0x100b9df2
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x100b9dfb
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x80]
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0xb8  ; mov eax, dword ptr [eax + edi*4]
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_b02c89edc8
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x3b __asm _emit 0xfd  ; cmp edi, ebp
    __asm _emit 0x75 __asm _emit 0xc6  ; jne 0x100b9dd2
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x2b __asm _emit 0xcb  ; sub ecx, ebx
    __asm _emit 0x83 __asm _emit 0xe9 __asm _emit 0x04  ; sub ecx, 4
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x54  ; mov dword ptr [esi + 0x54], ebx
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8b __asm _emit 0x6e __asm _emit 0x7c  ; mov ebp, dword ptr [esi + 0x7c]
    __asm _emit 0x3b __asm _emit 0xef  ; cmp ebp, edi
    __asm _emit 0x74 __asm _emit 0x4f  ; je 0x100b9e78
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov ebx, dword ptr [esp + 0x14]
    __asm _emit 0x83 __asm _emit 0xc3 __asm _emit 0xfc  ; add ebx, -4
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x6e __asm _emit 0x4a  ; mov word ptr [esi + 0x4a], bp
    __asm _emit 0x3b __asm _emit 0x7e __asm _emit 0x7c  ; cmp edi, dword ptr [esi + 0x7c]
    __asm _emit 0x73 __asm _emit 0x24  ; jae 0x100b9e5d
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x78  ; mov edx, dword ptr [esi + 0x78]
    __asm _emit 0x83 __asm _emit 0x3c __asm _emit 0xba __asm _emit 0x00  ; cmp dword ptr [edx + edi*4], 0
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x100b9e5d
    __asm _emit 0x3b __asm _emit 0x7e __asm _emit 0x7c  ; cmp edi, dword ptr [esi + 0x7c]
    __asm _emit 0x72 __asm _emit 0x04  ; jb 0x100b9e4b
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100b9e51
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x78  ; mov eax, dword ptr [esi + 0x78]
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0xb8  ; mov eax, dword ptr [eax + edi*4]
    __asm _emit 0x6a __asm _emit 0x1c  ; push 0x1c
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_b02c89edc8
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x3b __asm _emit 0xfd  ; cmp edi, ebp
    __asm _emit 0x75 __asm _emit 0xd2  ; jne 0x100b9e34
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x2b __asm _emit 0xcb  ; sub ecx, ebx
    __asm _emit 0x83 __asm _emit 0xe9 __asm _emit 0x04  ; sub ecx, 4
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x58  ; mov dword ptr [esi + 0x58], ebx
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x9c]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x4f  ; je 0x100b9ed1
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x50  ; mov edx, dword ptr [esi + 0x50]
    __asm _emit 0x6b __asm _emit 0xc0 __asm _emit 0x1c  ; imul eax, eax, 0x1c
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov edi, dword ptr [esp + 0x14]
    __asm _emit 0x83 __asm _emit 0xca __asm _emit 0x08  ; or edx, 8
    __asm _emit 0x89 __asm _emit 0x56 __asm _emit 0x50  ; mov dword ptr [esi + 0x50], edx
    __asm _emit 0x8b __asm _emit 0x96 __asm _emit 0x98 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + 0x98]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + 0x9c]
    __asm _emit 0x2b __asm _emit 0xc7  ; sub eax, edi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x04  ; mov edi, dword ptr [esi + 4]
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; lea edx, [esp + 0x40]
    __asm _emit 0x03 __asm _emit 0xf8  ; add edi, eax
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x04  ; mov dword ptr [esi + 4], edi
    __asm call asm_f_b02c89edc8
    __asm _emit 0x83 __asm _emit 0x46 __asm _emit 0x04 __asm _emit 0x04  ; add dword ptr [esi + 4], 4
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x8c]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x3c  ; je 0x100b9f17
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov edi, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0xc8  ; mov cx, ax
    __asm _emit 0x8d __asm _emit 0x14 __asm _emit 0xc5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [eax*8]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x88]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4e __asm _emit 0x4c  ; mov word ptr [esi + 0x4c], cx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0xfc  ; add edi, -4
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x2b __asm _emit 0xcf  ; sub ecx, edi
    __asm _emit 0x83 __asm _emit 0xe9 __asm _emit 0x04  ; sub ecx, 4
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x64  ; mov dword ptr [esi + 0x64], edi
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x94]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x33  ; je 0x100b9f54
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov edi, dword ptr [esp + 0x14]
    __asm _emit 0x8d __asm _emit 0x14 __asm _emit 0x40  ; lea edx, [eax + eax*2]
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0x90]
    __asm _emit 0xd1 __asm _emit 0xe2  ; shl edx, 1
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0xfc  ; add edi, -4
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x04  ; mov eax, dword ptr [esi + 4]
    __asm _emit 0x2b __asm _emit 0xcf  ; sub ecx, edi
    __asm _emit 0x83 __asm _emit 0xe9 __asm _emit 0x04  ; sub ecx, 4
    __asm _emit 0x03 __asm _emit 0xc1  ; add eax, ecx
    __asm _emit 0x89 __asm _emit 0x7e __asm _emit 0x60  ; mov dword ptr [esi + 0x60], edi
    __asm _emit 0x89 __asm _emit 0x46 __asm _emit 0x04  ; mov dword ptr [esi + 4], eax
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x6a __asm _emit 0x78  ; push 0x78
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edi
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00  ; mov byte ptr [esp + 0x24], 0
    __asm call asm_f_b02c89edc8
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; mov edx, dword ptr [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_33cff9b0f4
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1d  ; mov al, byte ptr [esp + 0x1d]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x100b9f90
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100b9f90
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6f9d6c65d9
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov ecx, dword ptr [esp + 0x28]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x24  ; add esp, 0x24
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}

// 0x000ba190
DWORD CModelCollisionFile::AddSphere(ModelCollisionSphere* sphere)
{
    return ((CModelCollisionSphereArray*)(nativeState + 0x80))->AddRecord(sphere);
}

// 0x000ba1a0
DWORD CModelCollisionFile::AddBox(ModelCollisionBox* box)
{
    return ((CModelCollisionBoxArray*)(nativeState + 0x78))->AddRecord(box);
}

// 0x000ba240
DWORD CModelCollisionFile::BuildBoxFromGeometry(const CModelGeometry* geometry)
{
    CalculateGeometryBounds(geometry, (float*)(nativeState + 0x20), (float*)(nativeState + 0x2c));
    memcpy(nativeState + 0x44, geometry->morph.sphere + 3, 4);
    ModelCollisionBox* box = (ModelCollisionBox*)calloc(1, 28);
    memcpy(box->bounds.minimum, nativeState + 0x20, 12);
    memcpy(box->bounds.maximum, nativeState + 0x2c, 12);
    box->data[2] = 255;
    box->data[3] = 255;
    box->data[0] = 0;
    AddBox(box);
    return 1;
}

// 0x000ba320
void CModelCollisionNode::WriteLeaves(CModelCollisionFile* file)
{
    CModelCollisionNode* node = this;
    while (node->left)
    {
        node->left->WriteLeaves(file);
        node = node->right;
    }
    if (node->triangles.size() > 0)
    {
        BYTE* state = file->nativeState;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].first = (WORD)*(DWORD*)(state + 0x8c);
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].last = (WORD)(*(DWORD*)(state + 0x8c) + node->triangles.size() - 1);
        ModelCollisionVertex minimum = (*(ModelCollisionVertex**)(state + 0x90))[node->triangles[0].vertices[0]];
        ModelCollisionVertex maximum = (*(ModelCollisionVertex**)(state + 0x90))[node->triangles[0].vertices[0]];
        for (DWORD i = 0; i < node->triangles.size(); ++i)
        {
            (*(ModelCollisionTriangle**)(state + 0x88))[*(DWORD*)(state + 0x8c) + i] = node->triangles[i];
            ModelCollisionVertex* vertices = *(ModelCollisionVertex**)(state + 0x90);
            file->MinVertex(&minimum, &vertices[node->triangles[i].vertices[0]]);
            file->MinVertex(&minimum, &vertices[node->triangles[i].vertices[1]]);
            file->MinVertex(&minimum, &vertices[node->triangles[i].vertices[2]]);
            file->MaxVertex(&maximum, &vertices[node->triangles[i].vertices[0]]);
            file->MaxVertex(&maximum, &vertices[node->triangles[i].vertices[1]]);
            file->MaxVertex(&maximum, &vertices[node->triangles[i].vertices[2]]);
        }
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.minimum[0] = minimum.values[0] * g_modelCollisionVertexInvScale;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.minimum[1] = minimum.values[1] * g_modelCollisionVertexInvScale;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.minimum[2] = minimum.values[2] * g_modelCollisionVertexInvScale;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.maximum[0] = maximum.values[0] * g_modelCollisionVertexInvScale;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.maximum[1] = maximum.values[1] * g_modelCollisionVertexInvScale;
        (*(ModelCollisionFaceGroup**)(state + 0x98))[*(DWORD*)(state + 0x9c)].bounds.maximum[2] = maximum.values[2] * g_modelCollisionVertexInvScale;
        ++*(DWORD*)(state + 0x9c);
        *(DWORD*)(state + 0x8c) += node->triangles.size();
    }
}

// The destructor, transcribed: a plain naked function the destructor symbol
// names (a naked destructor would still get member destruction appended).
extern "C" void asm_g_1167db();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_4fd143b53a();
#pragma comment(linker, "/alternatename:_asm_f_4fd143b53a=??3@YAXPAX@Z")
#pragma comment(linker, "/alternatename:??1CModelCollisionNode@@QAE@XZ=?NodeDestructorBody@@YAXXZ")
// 0x000ba750
__declspec(naked) void NodeDestructorBody()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1167db + 11  ; 68db671110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], esi
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x1c  ; mov edi, dword ptr [esi + 0x1c]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x100ba78c
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0xe8 __asm _emit 0xcd __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; call 0x100ba750
    __asm _emit 0x57  ; push edi
    __asm call asm_f_4fd143b53a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x7e __asm _emit 0x20  ; mov edi, dword ptr [esi + 0x20]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x100ba7a3
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0xe8 __asm _emit 0xb6 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; call 0x100ba750
    __asm _emit 0x57  ; push edi
    __asm call asm_f_4fd143b53a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x28  ; mov eax, dword ptr [esi + 0x28]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100ba7b3
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4fd143b53a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x28  ; mov dword ptr [esi + 0x28], ebx
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x2c  ; mov dword ptr [esi + 0x2c], ebx
    __asm _emit 0x89 __asm _emit 0x5e __asm _emit 0x30  ; mov dword ptr [esi + 0x30], ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0xc3  ; ret 
}

// 0x000babf0
void CModelCollisionNode::Split(CModelCollisionFile* file)
{
    CModelCollisionNode* first = new CModelCollisionNode;
    left = first;
    CModelCollisionNode* second = new CModelCollisionNode;
    right = second;
    *(ModelCollisionVector*)left->bounds.minimum = *(ModelCollisionVector*)bounds.minimum;
    *(ModelCollisionVector*)left->bounds.maximum = *(ModelCollisionVector*)bounds.maximum;
    *(ModelCollisionVector*)right->bounds.minimum = *(ModelCollisionVector*)bounds.minimum;
    *(ModelCollisionVector*)right->bounds.maximum = *(ModelCollisionVector*)bounds.maximum;
    float delta[3];
    delta[0] = bounds.maximum[0] - bounds.minimum[0];
    delta[1] = bounds.maximum[1] - bounds.minimum[1];
    delta[2] = bounds.maximum[2] - bounds.minimum[2];
    if (delta[0] > delta[1] && delta[0] > delta[2])
    {
        float half = delta[0] * 0.5f;
        left->bounds.maximum[0] = half + bounds.minimum[0];
        right->bounds.minimum[0] = half + bounds.minimum[0];
    }
    else if (delta[1] > delta[2])
    {
        float half = delta[1] * 0.5f;
        left->bounds.maximum[1] = half + bounds.minimum[1];
        right->bounds.minimum[1] = half + bounds.minimum[1];
    }
    else
    {
        float half = delta[2] * 0.5f;
        left->bounds.maximum[2] = half + bounds.minimum[2];
        right->bounds.minimum[2] = half + bounds.minimum[2];
    }
    for (DWORD i = 0; i < triangles.size(); ++i)
    {
        if (file->TriangleHasVertexInBounds(&triangles[i], &left->bounds))
            left->triangles.push_back(triangles[i]);
        else
            right->triangles.push_back(triangles[i]);
    }
    // VC7 clear() is _Tidy(), so it releases capacity as well as elements.
    triangles.clear();
    if (left->triangles.size() > 80)
        left->Split(file);
    if (right->triangles.size() > 80)
        right->Split(file);
}

// 0x000baec0
DWORD CModelCollisionFile::BuildFaceGroups()
{
    CModelCollisionNode root;
    DWORD i = 0;
    while (i < *(DWORD*)(nativeState + 0x8c))
    {
        root.triangles.push_back((*(ModelCollisionTriangle**)(nativeState + 0x88))[i]);
        ++i;
    }
    memcpy(&root.bounds.maximum, nativeState + 0x2c, 12);
    memcpy(&root.bounds.minimum, nativeState + 0x20, 12);
    root.Split(this);
    DWORD count = 0;
    if (root.left)
    {
        root.left->CountLeaves(&count);
        root.right->CountLeaves(&count);
    }
    else if (root.triangles.size() > 0)
        count = 1;
    *(void**)(nativeState + 0x98) = calloc(count, 28);
    *(DWORD*)(nativeState + 0x9c) = 0;
    *(DWORD*)(nativeState + 0x8c) = 0;
    root.WriteLeaves(this);
    return count;
}

// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
extern "C" void asm_f_d361544fb4();
#pragma comment(linker, "/alternatename:_asm_f_d361544fb4=??1CModelFileStream@@QAE@XZ")
extern "C" void asm_f_07eb0a4f75();
#pragma comment(linker, "/alternatename:_asm_f_07eb0a4f75=??1?$vector@UModelCollisionTriangle@@V?$allocator@UModelCollisionTriangle@@@std@@@std@@QAE@XZ")
// 0b9d50: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1167b8[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1167b8()
{
    __asm _emit 0x8d __asm _emit 0x4d __asm _emit 0xdc  ; lea ecx, [ebp - 0x24]
    __asm jmp asm_f_d361544fb4
    __asm mov eax, offset asm_t_1167b8 + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1167b8[9] = {(const void*)0xffffffff, (const void*)asm_g_1167b8, (const void*)0x19930520, (const void*)0x1, asm_t_1167b8, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0ba750: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1167db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1167db()
{
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0xf0  ; mov ecx, dword ptr [ebp - 0x10]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x24  ; add ecx, 0x24
    __asm jmp asm_f_07eb0a4f75
    __asm mov eax, offset asm_t_1167db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1167db[9] = {(const void*)0xffffffff, (const void*)asm_g_1167db, (const void*)0x19930520, (const void*)0x1, asm_t_1167db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
