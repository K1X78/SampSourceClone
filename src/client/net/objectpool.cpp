#include "net/objectpool.h"
#include "main.h"
#include "game/vehicle.h"
#include <GetTime.h>
#include <string.h>
void DrawObjectPoolCollisionDebug();

// 0x00156b74
__declspec(selectany) DWORD g_objectPoolLastTick;
// 0x00118130
extern __declspec(selectany) const float g_objectPoolSecondsPerTick = 0.001f;

#include "game/custommodels.h"

// 0x00156b5c
__declspec(selectany) GameEntityCollisionShape g_objectPoolRayOrigin;
// 0x00156b48
__declspec(selectany) GameEntityCollisionShape g_objectPoolRayEnd;
// 0x00156b70
__declspec(selectany) CObject* g_objectPoolRayDebugObject;

#include "gui.h"
#include "label.h"
// 0x0011813c
extern __declspec(selectany) const char g_objectPoolRayOriginText[8] = "Sphere1";
// 0x00118134
extern __declspec(selectany) const char g_objectPoolRayEndText[8] = "Sphere2";

// 0x000126a0
void CObjectPool::UpdateLargestId()
{
    int largest = 0;
    for (int i = 0; i < 2100; ++i)
        if (active[i])
            largest = i;
    largestId = largest;
}

// 0x00012700
CObjectPool::CObjectPool()
{
    for (int i = 0; i < 2100; ++i)
    {
        active[i] = 0;
        objects[i] = 0;
    }
    largestId = 0;
}

// 0x00012730
int CObjectPool::GetCount()
{
    int count = 0;
    for (int i = 0; i != 2100; i++)
        if (active[i])
            count++;
    return count;
}

// 0x00012750
BOOL CObjectPool::Delete(WORD id)
{
    BYTE* state = (BYTE*)this;
    if (id > 2100 || !*(DWORD*)(state + 4 + id * 4) || !*(CObject**)(state + 0x20d4 + id * 4))
        return FALSE;
    CObject* object = *(CObject**)(state + 0x20d4 + id * 4);
    CCamera* camera = g_pGame->GetCamera();
    if (camera->m_pAttachedTo == object)
        camera->Attach(0);
    object = *(CObject**)(state + 0x20d4 + id * 4);
    *(DWORD*)(state + 4 + id * 4) = 0;
    delete object;
    *(CObject**)(state + 0x20d4 + id * 4) = 0;
    UpdateLargestId();
    return TRUE;
}

// 0x000127d0
BOOL CObjectPool::Create(WORD id, int model, CVector position, CVector rotation, float drawDistance)
{
    BYTE* state = (BYTE*)this;
    if (*(CObject**)(state + 0x20d4 + id * 4))
        Delete(id);
    BYTE firstHour = 0, lastHour = 0;
    if (model < 0 && g_customModels && g_customModels->IsObjectEntry(model))
    {
        firstHour = g_customModels->GetObjectFirstHour(model);
        lastHour = g_customModels->GetObjectLastHour(model);
        if (!g_customModels->GetLoadedFlag(model) && !g_customModels->LoadObjectEntry(model))
            model = 18631;
    }
    CObject* object = g_pGame->NewObject(model, position.x, position.y, position.z, rotation, drawDistance, firstHour, lastHour);
    *(CObject**)(state + 0x20d4 + id * 4) = object;
    if (object)
    {
    *(DWORD*)(state + 4 + id * 4) = 1;
    UpdateLargestId();
    return TRUE;
    }
    return FALSE;
}

// 0x000128d0
CObject* CObjectPool::Find(void* backend)
{
    int largest = GetLargestId();
    for (int i = 1; i <= largest; ++i)
        if (objects[i] && backend == objects[i]->m_pGameEntity)
            return objects[i];
    return 0;
}

// 0x00012910
int CObjectPool::GetId(void* backend)
{
    int largest = largestId;
    for (int i = 1; i <= largest; ++i)
        if (objects[i] && backend == objects[i]->m_pGameEntity)
            return i;
    return 0xffff;
}

// 0x00012950
void CObjectPool::Process()
{
    if (!g_objectPoolLastTick)
        g_objectPoolLastTick = RakNet::GetTime();
    DWORD now = RakNet::GetTime();
    float seconds = (float)(int)(now - g_objectPoolLastTick) * g_objectPoolSecondsPerTick;
    for (int i = 0; i <= largestId; i++)
        if (active[i])
            objects[i]->Process(seconds);
    g_objectPoolLastTick = now;
}

// 0x000129d0
void CObjectPool::UpdateAttachedObjectRotations()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
            objects[i]->UpdateAttachedObjectRotation();
}

// 0x00012a10
void CObjectPool::ConstructMaterials()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->hasMaterials)
                object->ConstructMaterialText();
        }
}

// 0x00012a50
void CObjectPool::ShutdownMaterials()
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->hasMaterials)
                object->ShutdownMaterialText();
        }
}

// 0x00012a90
void CObjectPool::Draw()
{
    for (int i = 0; i <= largestId; ++i)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object->renderReady && !object->drawLast)
                object->Draw();
        }
}

// 0x00012ad0
void CObjectPool::DrawLast()
{
    float distances[1000];
    memset(distances, 0, sizeof(distances));
    CObject* ordered[1000];
    memset(ordered, 0, sizeof(ordered));
    int count = 0;
    for (int i = 0; i <= largestId; ++i)
        if (active[i] && count < 1000)
        {
            CObject* object = objects[i];
            if (object->renderReady && object->drawLast)
            {
                ordered[count] = object;
                distances[count] = object->GetDistanceToCamera();
                ++count;
            }
        }
    for (int i = 0; i < count - 1; i++)
        for (int j = 0; j < count - 1 - i; j++)
            if (distances[j + 1] > distances[j])
            {
                float distance = distances[j];
                CObject* object = ordered[j];
                distances[j] = distances[j + 1];
                ordered[j] = ordered[j + 1];
                distances[j + 1] = distance;
                ordered[j + 1] = object;
            }
    for (int j = 0; j < count; ++j)
        if (ordered[j])
            ordered[j]->Draw();
}

// 0x00012ce0
bool CObjectPool::TestCollisionShapes(const GameEntityCollisionShape* first, const GameEntityCollisionShape* second)
{
    for (int i = 0; i <= largestId; i++)
        if (active[i])
        {
            CObject* object = objects[i];
            if (object && object->IsAdded() && !object->cameraCollisionDisabled && object->GetDistanceToCamera() < g_vehicleMarkerDistance && !object->IsIgnored())
                if (object->CEntity::TestCollisionShapes(first, second, 1))
                    return true;
        }
    return false;
}

// 0x00012d70
extern "C" char asm_d_1e0ce42a0c[];
#pragma comment(linker, "/alternatename:_asm_d_1e0ce42a0c=?g_objectPoolRayOrigin@@3UGameEntityCollisionShape@@A") // @0x10156b5c
extern "C" char asm_d_f83a6f78a0[];
#pragma comment(linker, "/alternatename:_asm_d_f83a6f78a0=?g_objectPoolRayEnd@@3UGameEntityCollisionShape@@A") // @0x10156b48
extern "C" void asm_f_5a1c4ad51e();
#pragma comment(linker, "/alternatename:_asm_f_5a1c4ad51e=?GetDistanceToPoint@CEntity@@QAEMMMM@Z")
extern "C" void asm_f_6a3456dba4();
#pragma comment(linker, "/alternatename:_asm_f_6a3456dba4=?IsAdded@CObject@@QAEHXZ")
extern "C" void asm_f_83b898391c();
#pragma comment(linker, "/alternatename:_asm_f_83b898391c=?GetCollisionFlag@CEntity@@QAEKXZ")
extern "C" void asm_f_99fa77f319();
#pragma comment(linker, "/alternatename:_asm_f_99fa77f319=?GameTestEntityLineSphere@@YGEPBUCVector@@0PAX0ME@Z")
extern "C" void asm_f_9ed1bc72ef();
#pragma comment(linker, "/alternatename:_asm_f_9ed1bc72ef=?GameGetModelCollision@@YGPAXH@Z")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_a45774bd7b();
#pragma comment(linker, "/alternatename:_asm_f_a45774bd7b=?GetBoundCentre@CEntity@@QAEXPAUCVector@@@Z")
extern "C" void asm_f_c492969955();
#pragma comment(linker, "/alternatename:_asm_f_c492969955=?TestCollisionShapes@CEntity@@QAE_NPBUGameEntityCollisionShape@@0E@Z")
__declspec(naked) WORD CObjectPool::FindInRay(float maxDistance, const CVector* origin, const CVector* end)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x3c  ; sub esp, 0x3c
    __asm _emit 0x57  ; push edi
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ecx
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x48  ; mov edi, dword ptr [esp + 0x48]
    __asm _emit 0x8b __asm _emit 0x07  ; mov eax, dword ptr [edi]
    __asm _emit 0x8b __asm _emit 0x57 __asm _emit 0x04  ; mov edx, dword ptr [edi + 4]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov eax, dword ptr [esp + 0x4c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], edx
    __asm _emit 0x8b __asm _emit 0x10  ; mov edx, dword ptr [eax]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0x04  ; mov edx, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov edx, dword ptr [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov eax, dword ptr [esp + 0x30]
    __asm mov dword ptr [asm_d_1e0ce42a0c], edx  ; 89155c6b1510
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm mov dword ptr [asm_d_1e0ce42a0c+4], eax  ; a3606b1510
    __asm mov dword ptr [asm_d_1e0ce42a0c+8], edx  ; 8915646b1510
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3c  ; mov edx, dword ptr [esp + 0x3c]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3e  ; mov dword ptr [esp + 0x38], 0x3e800000
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm mov dword ptr [asm_d_1e0ce42a0c+12], eax  ; a3686b1510
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm mov dword ptr [asm_d_1e0ce42a0c+16], edx  ; 89156c6b1510
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm mov dword ptr [asm_d_f83a6f78a0], eax  ; a3486b1510
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov eax, dword ptr [esp + 0x20]
    __asm mov dword ptr [asm_d_f83a6f78a0+4], edx  ; 89154c6b1510
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3e  ; mov dword ptr [esp + 0x24], 0x3e800000
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm mov dword ptr [asm_d_f83a6f78a0+8], eax  ; a3506b1510
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov eax, dword ptr [esp + 0x28]
    __asm mov dword ptr [asm_d_f83a6f78a0+12], edx  ; 8915546b1510
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov edx, dword ptr [esp + 0x44]
    __asm mov dword ptr [asm_d_f83a6f78a0+16], eax  ; a3586b1510
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; mov dword ptr [esp + 0x44], edx
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0xb8 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0xffff
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x48], 0
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0x03 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x10012f3c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0xa9 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; lea ebp, [ecx + 0x20d4]
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0x30 __asm _emit 0xdf __asm _emit 0xff __asm _emit 0xff  ; mov eax, dword ptr [ebp - 0x20d0]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xca __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10012f1a
    __asm _emit 0x8b __asm _emit 0x47 __asm _emit 0x08  ; mov eax, dword ptr [edi + 8]
    __asm _emit 0x8b __asm _emit 0x4f __asm _emit 0x04  ; mov ecx, dword ptr [edi + 4]
    __asm _emit 0x8b __asm _emit 0x75 __asm _emit 0x00  ; mov esi, dword ptr [ebp]
    __asm _emit 0x8b __asm _emit 0x17  ; mov edx, dword ptr [edi]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_5a1c4ad51e
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x58  ; fstp dword ptr [esp + 0x58]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa9 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10012f1a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6a3456dba4
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9a __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10012f1a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x3d __asm _emit 0x64 __asm _emit 0x4b __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x4b64
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10012f1a
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58  ; fld dword ptr [esp + 0x58]
    __asm _emit 0xd8 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; fcomp dword ptr [esp + 0x50]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x79  ; jp 0x10012f1a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x50  ; push eax
    __asm call asm_f_9ed1bc72ef
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x74 __asm _emit 0x66  ; je 0x10012f1a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_83b898391c
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x1c  ; je 0x10012edb
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x2c  ; mov eax, dword ptr [ebx + 0x2c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x10012edb
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_c492969955
    __asm _emit 0xeb __asm _emit 0x2b  ; jmp 0x10012f06
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a45774bd7b
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x40  ; mov ecx, dword ptr [esi + 0x40]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; lea eax, [esp + 0x4c]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_99fa77f319
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10012f1a
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; mov ecx, dword ptr [esp + 0x58]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x54  ; mov edx, dword ptr [esp + 0x54]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; mov dword ptr [esp + 0x50], ecx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; mov eax, dword ptr [esp + 0x54]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x83 __asm _emit 0xc5 __asm _emit 0x04  ; add ebp, 4
    __asm _emit 0x3b __asm _emit 0xc2  ; cmp eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], eax
    __asm _emit 0x0f __asm _emit 0x8e __asm _emit 0x0e __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jle 0x10012e42
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov ax, word ptr [esp + 0x10]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x3c  ; add esp, 0x3c
    __asm _emit 0xc2 __asm _emit 0x0c __asm _emit 0x00  ; ret 0xc
}

// 0x00012f50
void DrawObjectPoolCollisionDebug()
{
    if (!g_deviceLabel)
        return;
    CVector origin, end;
    memcpy(&origin, g_objectPoolRayOrigin.words, 12);
    memcpy(&end, g_objectPoolRayEnd.words, 12);
    g_deviceLabel->Draw(&origin, g_objectPoolRayOriginText, 0xffffffff, TRUE, FALSE);
    g_deviceLabel->Draw(&end, g_objectPoolRayEndText, 0xffffffff, TRUE, FALSE);
    if (!g_objectPoolRayDebugObject)
    {
        CVector rotation = {0, 0, 0};
        g_objectPoolRayDebugObject = g_pGame->NewObject(3065, 0, 0, 0, rotation, 200.0f, 0, 0);
        g_objectPoolRayDebugObject->SetCollisionFlag(FALSE);
        g_objectPoolRayDebugObject->Add();
    }
    g_objectPoolRayDebugObject->Teleport(((CVector*)&g_objectPoolRayEnd)->x, ((CVector*)&g_objectPoolRayEnd)->y, ((CVector*)&g_objectPoolRayEnd)->z);
}

// 0x00013060
// 0x00008550 scalar deleting destructor
CObjectPool::~CObjectPool()
{
    for (int i = 0; i < 2100; ++i)
        Delete(i);
}

