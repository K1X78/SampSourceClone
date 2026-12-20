#include "game/aimstuff.h"
#include "game/quaternion.h"
#include "game/util.h"
#include <d3dx9.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x0011e32c
extern __declspec(selectany) const float g_aimCameraZoomRange = 35.0f;
// 0x0011e328
extern __declspec(selectany) const float g_aimCameraZoomReciprocal = 1.0f / 35.0f;
// 0x001419b0
CameraAim* g_aimInternal = (CameraAim*)0x00B6F32C;
// 0x001419b4
float* g_aimInternalStats = (float*)0x00B79380;
// 0x001419b8
float* g_aimInternalAspect = (float*)0x00C3EFA4;
// 0x001419bc
float* g_aimInternalZoom = (float*)0x00B6F250;
// 0x0015195c
extern BYTE* g_aimInternalCameraMode;
// 0x00182288
__declspec(selectany) CameraAim g_aimLocal;
// 0x001822b8
__declspec(selectany) CameraAim g_aimPlayers[210];
// 0x00181e60
__declspec(selectany) float g_aimLocalZoom;
// 0x00184a18
__declspec(selectany) float g_aimLocalAspect;
// 0x00181f40
__declspec(selectany) float g_aimPlayerZoom[210];
// 0x00184a48
__declspec(selectany) float g_aimPlayerAspect[210];
// 0x00181e68
__declspec(selectany) BYTE g_aimPlayerCameraMode[210];
// 0x00184a1c
__declspec(selectany) float g_aimLocalSkills[11];
// 0x00184d90
__declspec(selectany) float g_aimPlayerSkills[210][11];

// 0x0009c240
void __stdcall AimStuff::UpdateCamera()
{
    memcpy(&g_aimLocalZoom, g_aimInternalZoom, 4);
    memcpy(&g_aimLocalAspect, g_aimInternalAspect, 4);
}

// 0x0009c260
void __stdcall AimStuff::ApplyLocalCamera()
{
    __asm {
        fld g_aimLocalZoom
        mov eax, g_aimInternalZoom
        fstp dword ptr [eax]
        mov ecx, g_aimInternalAspect
        fld g_aimLocalAspect
        fstp dword ptr [ecx]
    }
}

// 0x0009c280
void __stdcall AimStuff::SetPlayerCamera(BYTE player, float zoom, float aspect)
{
    memcpy(&g_aimPlayerZoom[player], &zoom, 4);
    memcpy(&g_aimPlayerAspect[player], &aspect, 4);
}

// 0x0009c2a0
float __stdcall AimStuff::GetAspectRatio()
{
    return *g_aimInternalAspect - 1.0f;
}

// 0x0009c2b0
__declspec(naked) float __stdcall AimStuff::GetCameraExtZoom()
{
    __asm {
        mov eax, g_aimInternalZoom
        fld dword ptr [eax]
        fsub g_aimCameraZoomRange
        fmul g_aimCameraZoomReciprocal
        ret
    }
}

// 0x0009c2d0
void __stdcall AimStuff::ApplyPlayerCamera(BYTE player)
{
    float zoom = g_aimPlayerZoom[player] * g_aimCameraZoomRange;
    *g_aimInternalZoom = zoom + g_aimCameraZoomRange;
    *g_aimInternalAspect = g_aimPlayerAspect[player] + 1.0f;
}

// 0x0009c310
void __stdcall AimStuff::SetPlayerCameraMode(BYTE mode, BYTE player)
{
    g_aimPlayerCameraMode[player] = mode;
}

// 0x0009c330
BYTE __stdcall AimStuff::GetPlayerCameraMode(BYTE player)
{
    return g_aimPlayerCameraMode[player];
}

// 0x0009c340
BYTE __stdcall AimStuff::GetCameraMode()
{
    return *g_aimInternalCameraMode;
}

// 0x0009c350
void __stdcall AimStuff::Initialize()
{
    memset(&g_aimLocal, 0, sizeof(g_aimLocal));
    memset(g_aimPlayers, 0, sizeof(g_aimPlayers));
    memset(g_aimPlayerCameraMode, 4, sizeof(g_aimPlayerCameraMode));
    for (int i = 0; i < 210; i++)
    {
        for (int skill = 0; skill < 11; skill++)
            g_aimPlayerSkills[i][skill] = 999.0f;
    }
    for (int p = 0; p < 210; p++)
        g_aimPlayerAspect[p] = 0.333333f;
    for (int n = 0; n < 210; n++)
        g_aimPlayerZoom[n] = 1.0f;
}

// 0x0009c3c0
void __stdcall AimStuff::UpdateAim()
{
    memcpy(&g_aimLocal, g_aimInternal, sizeof(CameraAim));
}

// 0x0009c3e0
void __stdcall AimStuff::ApplyLocalAim()
{
    memcpy(g_aimInternal, &g_aimLocal, sizeof(CameraAim));
}

// 0x0009c400
CameraAim* __stdcall AimStuff::GetInternalAim()
{
    return g_aimInternal;
}

// 0x0009c410
void __stdcall AimStuff::SetAim(int player, const CameraAim* aim)
{
    memcpy(&g_aimPlayers[player], aim, sizeof(CameraAim));
}

// 0x0009c440
void __stdcall AimStuff::ApplyPlayerAim(int player)
{
    memcpy(g_aimInternal, &g_aimPlayers[player], sizeof(CameraAim));
}

// 0x0009c470
CameraAim* __stdcall AimStuff::GetPlayerAim(int player)
{
    return &g_aimPlayers[player];
}

// 0x0009c490
void __stdcall AimStuff::SetPlayerSkill(int player, int skill, WORD value)
{
    if (skill < 11 && player < 210)
        g_aimPlayerSkills[player][skill] = (float)value;
}

// 0x0009c4c0
void __stdcall AimStuff::SetLocalSkill(int skill, WORD value)
{
    if (skill < 11)
    {
        float converted = (float)value;
        g_aimLocalSkills[skill] = converted;
        *(float*)((BYTE*)g_aimInternalStats + 0x114 + skill * 4) = converted;
    }
}

// 0x0009c4f0
void GameAimLookAtPartial(CameraAim* aim, float x, float y, float z)
{
    D3DXVECTOR3 eye(aim->source.x, aim->source.y, aim->source.z), target(x, y, z), vertical(0, 0, 1);
    D3DXMATRIX matrix;
    D3DXMatrixLookAtRH(&matrix, &eye, &target, &vertical);
    CVector direction, up;
    direction.x = -matrix._13;
    direction.y = -matrix._23;
    direction.z = -matrix._33;
    GameBuildAimUpVector(&direction, &up);
    // Preserve the four observed DWORD publications, including shifted Y sources.
    memcpy(&aim->front.x, &direction.y, 4);
    memcpy(&aim->front.z, &direction.z, 4);
    memcpy(&aim->up.x, &up.y, 4);
    memcpy(&aim->up.z, &up.z, 4);
}

// 0x0009c5b0
void __stdcall AimStuff::UpdateLocalSkills()
{
    g_aimLocalSkills[0] = *(float*)((BYTE*)g_aimInternalStats + 0x114);
    g_aimLocalSkills[1] = *(float*)((BYTE*)g_aimInternalStats + 0x118);
    g_aimLocalSkills[2] = *(float*)((BYTE*)g_aimInternalStats + 0x11c);
    g_aimLocalSkills[3] = *(float*)((BYTE*)g_aimInternalStats + 0x120);
    g_aimLocalSkills[4] = *(float*)((BYTE*)g_aimInternalStats + 0x124);
    g_aimLocalSkills[5] = *(float*)((BYTE*)g_aimInternalStats + 0x128);
    g_aimLocalSkills[6] = *(float*)((BYTE*)g_aimInternalStats + 0x12c);
    g_aimLocalSkills[7] = *(float*)((BYTE*)g_aimInternalStats + 0x130);
    g_aimLocalSkills[8] = *(float*)((BYTE*)g_aimInternalStats + 0x134);
    g_aimLocalSkills[9] = *(float*)((BYTE*)g_aimInternalStats + 0x138);
    g_aimLocalSkills[10] = *(float*)((BYTE*)g_aimInternalStats + 0x13c);
}

// 0x0009c640
void __stdcall AimStuff::ApplyLocalSkills()
{
    *(float*)((BYTE*)g_aimInternalStats + 0x114) = g_aimLocalSkills[0];
    *(float*)((BYTE*)g_aimInternalStats + 0x118) = g_aimLocalSkills[1];
    *(float*)((BYTE*)g_aimInternalStats + 0x11c) = g_aimLocalSkills[2];
    *(float*)((BYTE*)g_aimInternalStats + 0x120) = g_aimLocalSkills[3];
    *(float*)((BYTE*)g_aimInternalStats + 0x124) = g_aimLocalSkills[4];
    *(float*)((BYTE*)g_aimInternalStats + 0x128) = g_aimLocalSkills[5];
    *(float*)((BYTE*)g_aimInternalStats + 0x12c) = g_aimLocalSkills[6];
    *(float*)((BYTE*)g_aimInternalStats + 0x130) = g_aimLocalSkills[7];
    *(float*)((BYTE*)g_aimInternalStats + 0x134) = g_aimLocalSkills[8];
    *(float*)((BYTE*)g_aimInternalStats + 0x138) = g_aimLocalSkills[9];
    *(float*)((BYTE*)g_aimInternalStats + 0x13c) = g_aimLocalSkills[10];
}

// 0x0009c710
void __stdcall AimStuff::ResetLocalSkills()
{
    *(float*)((BYTE*)g_aimInternalStats + 0x114) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x118) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x11c) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x120) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x124) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x128) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x12c) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x130) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x134) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x138) = 999.0f;
    *(float*)((BYTE*)g_aimInternalStats + 0x13c) = 999.0f;
    UpdateLocalSkills();
}

// 0x0009c7a0
void __stdcall AimStuff::ApplyPlayerSkills(int player)
{
    *(float*)((BYTE*)g_aimInternalStats + 0x114) = g_aimPlayerSkills[player][0];
    *(float*)((BYTE*)g_aimInternalStats + 0x118) = g_aimPlayerSkills[player][1];
    *(float*)((BYTE*)g_aimInternalStats + 0x11c) = g_aimPlayerSkills[player][2];
    *(float*)((BYTE*)g_aimInternalStats + 0x120) = g_aimPlayerSkills[player][3];
    *(float*)((BYTE*)g_aimInternalStats + 0x124) = g_aimPlayerSkills[player][4];
    *(float*)((BYTE*)g_aimInternalStats + 0x128) = g_aimPlayerSkills[player][5];
    *(float*)((BYTE*)g_aimInternalStats + 0x12c) = g_aimPlayerSkills[player][6];
    *(float*)((BYTE*)g_aimInternalStats + 0x130) = g_aimPlayerSkills[player][7];
    *(float*)((BYTE*)g_aimInternalStats + 0x134) = g_aimPlayerSkills[player][8];
    *(float*)((BYTE*)g_aimInternalStats + 0x138) = g_aimPlayerSkills[player][9];
    *(float*)((BYTE*)g_aimInternalStats + 0x13c) = g_aimPlayerSkills[player][10];
}
