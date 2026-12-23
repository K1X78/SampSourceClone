#include "game/aimstuff.h"
#include "game/quaternion.h"
#include "game/util.h"
#include <d3dx9.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x000ec304
extern __declspec(selectany) const float g_aimCameraZoomRange = 35.0f;
// 0x000ec300
extern __declspec(selectany) const float g_aimCameraZoomReciprocal = 1.0f / 35.0f;
// 0x001039c8
CameraAim* g_aimInternal = (CameraAim*)0x00B6F32C;
// 0x001039cc
float* g_aimInternalStats = (float*)0x00B79380;
// 0x001039d0
float* g_aimInternalAspect = (float*)0x00C3EFA4;
// 0x001039d4
float* g_aimInternalZoom = (float*)0x00B6F250;
// 0x00113974
extern BYTE* g_aimInternalCameraMode;
// 0x001443f8
__declspec(selectany) CameraAim g_aimLocal;
// 0x00144428
__declspec(selectany) CameraAim g_aimPlayers[210];
// 0x00143fd0
__declspec(selectany) float g_aimLocalZoom;
// 0x00146b88
__declspec(selectany) float g_aimLocalAspect;
// 0x001440b0
__declspec(selectany) float g_aimPlayerZoom[210];
// 0x00146bb8
__declspec(selectany) float g_aimPlayerAspect[210];
// 0x00143fd8
__declspec(selectany) BYTE g_aimPlayerCameraMode[210];
// 0x00146b8c
__declspec(selectany) float g_aimLocalSkills[WEAPON_SKILL_COUNT];
// 0x00146f00
__declspec(selectany) float g_aimPlayerSkills[210][11];

// 0x0009c7c0
void __stdcall AimStuff::UpdateCamera()
{
    memcpy(&g_aimLocalZoom, g_aimInternalZoom, 4);
    memcpy(&g_aimLocalAspect, g_aimInternalAspect, 4);
}

// 0x0009c7e0
void __stdcall AimStuff::ApplyLocalCamera()
{
    *g_aimInternalZoom = g_aimLocalZoom;
    *g_aimInternalAspect = g_aimLocalAspect;
}

// 0x0009c800
void __stdcall AimStuff::SetPlayerCamera(BYTE player, float zoom, float aspect)
{
    memcpy(&g_aimPlayerZoom[player], &zoom, 4);
    memcpy(&g_aimPlayerAspect[player], &aspect, 4);
}

// 0x0009c820
float __stdcall AimStuff::GetAspectRatio()
{
    return *g_aimInternalAspect - 1.0f;
}

// 0x0009c830
float __stdcall AimStuff::GetCameraExtZoom()
{
    return (*g_aimInternalZoom - g_aimCameraZoomRange) * g_aimCameraZoomReciprocal;
}

// 0x0009c850
void __stdcall AimStuff::ApplyPlayerCamera(BYTE player)
{
    float zoom = g_aimPlayerZoom[player] * g_aimCameraZoomRange;
    *g_aimInternalZoom = zoom + g_aimCameraZoomRange;
    *g_aimInternalAspect = g_aimPlayerAspect[player] + 1.0f;
}

// 0x0009c890
void __stdcall AimStuff::SetPlayerCameraMode(BYTE mode, BYTE player)
{
    g_aimPlayerCameraMode[player] = mode;
}

// 0x0009c8b0
BYTE __stdcall AimStuff::GetPlayerCameraMode(BYTE player)
{
    return g_aimPlayerCameraMode[player];
}

// 0x0009c8c0
BYTE __stdcall AimStuff::GetCameraMode()
{
    return *g_aimInternalCameraMode;
}

// 0x0009c8d0
void __stdcall AimStuff::Initialize()
{
    memset(&g_aimLocal, 0, sizeof(g_aimLocal));
    memset(g_aimPlayers, 0, sizeof(g_aimPlayers));
    memset(g_aimPlayerCameraMode, 4, sizeof(g_aimPlayerCameraMode));
    for (int i = 0; i < 210; i++)
    {
        for (int skill = 0; skill < WEAPON_SKILL_COUNT; skill++)
            g_aimPlayerSkills[i][skill] = 999.0f;
    }
    for (int p = 0; p < 210; p++)
        g_aimPlayerAspect[p] = 0.333333f;
    for (int n = 0; n < 210; n++)
        g_aimPlayerZoom[n] = 1.0f;
}

// 0x0009c940
void __stdcall AimStuff::UpdateAim()
{
    memcpy(&g_aimLocal, g_aimInternal, sizeof(CameraAim));
}

// 0x0009c960
void __stdcall AimStuff::ApplyLocalAim()
{
    memcpy(g_aimInternal, &g_aimLocal, sizeof(CameraAim));
}

// 0x0009c980
CameraAim* __stdcall AimStuff::GetInternalAim()
{
    return g_aimInternal;
}

// 0x0009c990
void __stdcall AimStuff::SetAim(int player, const CameraAim* aim)
{
    memcpy(&g_aimPlayers[player], aim, sizeof(CameraAim));
}

// 0x0009c9c0
void __stdcall AimStuff::ApplyPlayerAim(int player)
{
    memcpy(g_aimInternal, &g_aimPlayers[player], sizeof(CameraAim));
}

// 0x0009c9f0
CameraAim* __stdcall AimStuff::GetPlayerAim(int player)
{
    return &g_aimPlayers[player];
}

// 0x0009ca10
void __stdcall AimStuff::SetPlayerSkill(int player, int skill, WORD value)
{
    if (skill < WEAPON_SKILL_COUNT && player < 210)
        g_aimPlayerSkills[player][skill] = (float)value;
}

// 0x0009ca40
void __stdcall AimStuff::SetLocalSkill(int skill, WORD value)
{
    if (skill < WEAPON_SKILL_COUNT)
    {
        float converted = (float)value;
        g_aimLocalSkills[skill] = converted;
        WEAPON_SKILL_STAT(skill) = converted;
    }
}

// 0x0009ca70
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

// 0x0009cb30
void __stdcall AimStuff::UpdateLocalSkills()
{
    g_aimLocalSkills[WEAPON_SKILL_PISTOL] = WEAPON_SKILL_STAT(WEAPON_SKILL_PISTOL);
    g_aimLocalSkills[WEAPON_SKILL_SILENCED_PISTOL] = WEAPON_SKILL_STAT(WEAPON_SKILL_SILENCED_PISTOL);
    g_aimLocalSkills[WEAPON_SKILL_DESERT_EAGLE] = WEAPON_SKILL_STAT(WEAPON_SKILL_DESERT_EAGLE);
    g_aimLocalSkills[WEAPON_SKILL_SHOTGUN] = WEAPON_SKILL_STAT(WEAPON_SKILL_SHOTGUN);
    g_aimLocalSkills[WEAPON_SKILL_SAWNOFF_SHOTGUN] = WEAPON_SKILL_STAT(WEAPON_SKILL_SAWNOFF_SHOTGUN);
    g_aimLocalSkills[WEAPON_SKILL_COMBAT_SHOTGUN] = WEAPON_SKILL_STAT(WEAPON_SKILL_COMBAT_SHOTGUN);
    g_aimLocalSkills[WEAPON_SKILL_MICRO_UZI] = WEAPON_SKILL_STAT(WEAPON_SKILL_MICRO_UZI);
    g_aimLocalSkills[WEAPON_SKILL_MP5] = WEAPON_SKILL_STAT(WEAPON_SKILL_MP5);
    g_aimLocalSkills[WEAPON_SKILL_AK47] = WEAPON_SKILL_STAT(WEAPON_SKILL_AK47);
    g_aimLocalSkills[WEAPON_SKILL_M4] = WEAPON_SKILL_STAT(WEAPON_SKILL_M4);
    g_aimLocalSkills[WEAPON_SKILL_SNIPER_RIFLE] = WEAPON_SKILL_STAT(WEAPON_SKILL_SNIPER_RIFLE);
}

// 0x0009cbc0
void __stdcall AimStuff::ApplyLocalSkills()
{
    WEAPON_SKILL_STAT(WEAPON_SKILL_PISTOL) = g_aimLocalSkills[WEAPON_SKILL_PISTOL];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SILENCED_PISTOL) = g_aimLocalSkills[WEAPON_SKILL_SILENCED_PISTOL];
    WEAPON_SKILL_STAT(WEAPON_SKILL_DESERT_EAGLE) = g_aimLocalSkills[WEAPON_SKILL_DESERT_EAGLE];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SHOTGUN) = g_aimLocalSkills[WEAPON_SKILL_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SAWNOFF_SHOTGUN) = g_aimLocalSkills[WEAPON_SKILL_SAWNOFF_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_COMBAT_SHOTGUN) = g_aimLocalSkills[WEAPON_SKILL_COMBAT_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_MICRO_UZI) = g_aimLocalSkills[WEAPON_SKILL_MICRO_UZI];
    WEAPON_SKILL_STAT(WEAPON_SKILL_MP5) = g_aimLocalSkills[WEAPON_SKILL_MP5];
    WEAPON_SKILL_STAT(WEAPON_SKILL_AK47) = g_aimLocalSkills[WEAPON_SKILL_AK47];
    WEAPON_SKILL_STAT(WEAPON_SKILL_M4) = g_aimLocalSkills[WEAPON_SKILL_M4];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SNIPER_RIFLE) = g_aimLocalSkills[WEAPON_SKILL_SNIPER_RIFLE];
}

// 0x0009cc90
void __stdcall AimStuff::ResetLocalSkills()
{
    WEAPON_SKILL_STAT(WEAPON_SKILL_PISTOL) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_SILENCED_PISTOL) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_DESERT_EAGLE) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_SHOTGUN) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_SAWNOFF_SHOTGUN) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_COMBAT_SHOTGUN) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_MICRO_UZI) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_MP5) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_AK47) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_M4) = 999.0f;
    WEAPON_SKILL_STAT(WEAPON_SKILL_SNIPER_RIFLE) = 999.0f;
    UpdateLocalSkills();
}

// 0x0009cd20
void __stdcall AimStuff::ApplyPlayerSkills(int player)
{
    WEAPON_SKILL_STAT(WEAPON_SKILL_PISTOL) = g_aimPlayerSkills[player][WEAPON_SKILL_PISTOL];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SILENCED_PISTOL) = g_aimPlayerSkills[player][WEAPON_SKILL_SILENCED_PISTOL];
    WEAPON_SKILL_STAT(WEAPON_SKILL_DESERT_EAGLE) = g_aimPlayerSkills[player][WEAPON_SKILL_DESERT_EAGLE];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SHOTGUN) = g_aimPlayerSkills[player][WEAPON_SKILL_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SAWNOFF_SHOTGUN) = g_aimPlayerSkills[player][WEAPON_SKILL_SAWNOFF_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_COMBAT_SHOTGUN) = g_aimPlayerSkills[player][WEAPON_SKILL_COMBAT_SHOTGUN];
    WEAPON_SKILL_STAT(WEAPON_SKILL_MICRO_UZI) = g_aimPlayerSkills[player][WEAPON_SKILL_MICRO_UZI];
    WEAPON_SKILL_STAT(WEAPON_SKILL_MP5) = g_aimPlayerSkills[player][WEAPON_SKILL_MP5];
    WEAPON_SKILL_STAT(WEAPON_SKILL_AK47) = g_aimPlayerSkills[player][WEAPON_SKILL_AK47];
    WEAPON_SKILL_STAT(WEAPON_SKILL_M4) = g_aimPlayerSkills[player][WEAPON_SKILL_M4];
    WEAPON_SKILL_STAT(WEAPON_SKILL_SNIPER_RIFLE) = g_aimPlayerSkills[player][WEAPON_SKILL_SNIPER_RIFLE];
}
