#include "net/netrpc.h"
#include "BitStream.h"
#include "GetTime.h"
#include "RakClientInterface.h"
#include "StringCompressor.h"
#include "chatwindow.h"
#include "events.h"
#include "game/custommodels.h"
#include "game/game.h"
#include "game/patches.h"
#include "game/playerped.h"
#include "game/vehicle.h"
#include "gui.h"
#include "main.h"
#include "net/actorpool.h"
#include "net/localplayer.h"
#include "net/netgame.h"
#include "net/pickuppool.h"
#include "net/playerinfo.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include "objectedit.h"
#include "objectselection.h"
#include "scoreboard.h"
#include "svrnetstats.h"
#include <string.h>
#include "game/modelfile.h"
#include <process.h>
#include "game/scripting.h"
#include "game/util.h"
#include <stddef.h>
#include "game/aimstuff.h"
#include "game/keystuff.h"
#include <stdlib.h>
#include <stdio.h>
#include "game/animation.h"
#include "game/hooks.h"
#include "game/entity.h"
#include <GetTime.h>
#include "game/object.h"
#include "cmdwindow.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include <DXUT.h>
#include <DXUTgui.h>
void ScrDisableCheckpoint(RPCParameters* parameters);
void ScrDisableRaceCheckpoint(RPCParameters* parameters);
void SrvNetStats(RPCParameters* parameters);
void ScrGamemodeRestart(RPCParameters* parameters);
void ScrWorldVehicleAdd(RPCParameters* parameters);
void EnterEditObject(RPCParameters* parameters);
void ScrCancelEdit(RPCParameters* parameters);
void ScrUpdateCameraTarget(RPCParameters* parameters);
BYTE ClientCheckChecksum(const void* data, WORD length);
void ScrCreateActor(RPCParameters* parameters);
void ScrCustomModelsReset(RPCParameters* parameters);
void ScrCustomModelsComplete(RPCParameters* parameters);
void UnRegisterRPCs(RakClientInterface* client);
void ScrSetWorldTime(RPCParameters* parameters);
void ScrClientMessage(RPCParameters* parameters);
void ScrCreatePickup(RPCParameters* parameters);
void ScrDestroyPickup(RPCParameters* parameters);
void ScrDestroyWeaponPickup(RPCParameters* parameters);
void ScmEvent(RPCParameters* parameters);
void ScrSetWeather(RPCParameters* parameters);
void ScrSetPlayerTime(RPCParameters* parameters);
void ScrToggleClock(RPCParameters* parameters);
void ScrSetPlayerSkillLevel(RPCParameters* parameters);
void ScrCreate3DTextLabel(RPCParameters* parameters);
void ScrDestroy3DTextLabel(RPCParameters* parameters);
void ScrChatBubble(RPCParameters* parameters);
void ScrShowDialog(RPCParameters* parameters);
void ScrServerJoin(RPCParameters* parameters);
void ScrServerQuit(RPCParameters* parameters);
void ScrSetIngameTimer(RPCParameters* parameters);
void RequestClass(RPCParameters* parameters);
void RequestSpawn(RPCParameters* parameters);
void ScrSetCheckpoint(RPCParameters* parameters);
void ScrSetRaceCheckpoint(RPCParameters* parameters);
void UpdateScoresPingsIps(RPCParameters* parameters);
void ConnectionRejected(RPCParameters* parameters);
void ScrInitGame(RPCParameters* parameters);
void ScrWorldPlayerAdd(RPCParameters* parameters);
void ScrWorldPlayerDeath(RPCParameters* parameters);
void ScrWorldPlayerRemove(RPCParameters* parameters);
void ScrWorldVehicleRemove(RPCParameters* parameters);
void DamageVehicle(RPCParameters* parameters);
void ScrSetVehicleParamsEx(RPCParameters* parameters);
void EnterVehicle(RPCParameters* parameters);
void ExitVehicle(RPCParameters* parameters);
void EditAttachedObject(RPCParameters* parameters);
void EditObject(RPCParameters* parameters);
void SendClientCheckResponse(BYTE type, DWORD argument, BYTE result);
void ClientCheck(RPCParameters* parameters);
void ScrDestroyActor(RPCParameters* parameters);
void ScrCustomModelRecord(RPCParameters* parameters);
void ScrCustomModelDownload(RPCParameters* parameters);
void Chat(RPCParameters* parameters);
void RegisterRPCs(RakClientInterface* client);
// 0x0013c0b4
extern DWORD g_rpcInitValue13C0B4;
// 0x001180ec
extern __declspec(selectany) const char g_rpcConnectedFormat[] = "Connected to {B9C9BF}%.64s";
// 0x00118108
extern __declspec(selectany) const char g_rpcCouldNotSpawnPlayer[] = "Warning: Couldn't spawn player(%u)";
// 0x001180c4
extern __declspec(selectany) const char g_rpcRejectedVersion[] = "CONNECTION REJECTED: Incorrect Version.";
// 0x00118098
extern __declspec(selectany) const char g_rpcRejectedNickname[] = "CONNECTION REJECTED: Unacceptable NickName";
// 0x00118060
extern __declspec(selectany) const char g_rpcNicknameLength[] = "Please choose another nick between and 3-20 characters";
// 0x00118040
extern __declspec(selectany) const char g_rpcNicknameCharacters[] = "Please use only a-z, A-Z, 0-9";
// 0x0011800c
extern __declspec(selectany) const char g_rpcNicknameQuit[] = "Use /quit to exit or press ESC and select Quit Game";
// 0x00117fe4
extern __declspec(selectany) const char g_rpcRejectedMod[] = "CONNECTION REJECTED: Bad mod version.";
// 0x00117fac
extern __declspec(selectany) const char g_rpcRejectedSlot[] = "CONNECTION REJECTED: Unable to allocate a player slot.";
// The original handlers use signed bits/8+1, including an extra byte for aligned data.
// Read failures are deliberately ignored; uninitialized native output locals stay so.
// 0x00117fa8
extern __declspec(selectany) const int g_rpcScrSetIngameTimer = 60;
// 0x00117fa4
extern __declspec(selectany) const int g_rpcScrWorldPlayerAdd = 32;
// 0x00117fa0
extern __declspec(selectany) const int g_rpcScrWorldPlayerDeath = 166;
// 0x00117f9c
extern __declspec(selectany) const int g_rpcScrWorldPlayerRemove = 163;
// 0x00117f98
extern __declspec(selectany) const int g_rpcScrWorldVehicleAdd = 164;
// 0x00117f94
extern __declspec(selectany) const int g_rpcScrWorldVehicleRemove = 165;
// 0x00117f90
extern __declspec(selectany) const int g_rpcScrSetVehicleParamsEx = 24;
// 0x00117968
extern __declspec(selectany) const int g_rpcDamageVehicle = 106;
// 0x00117f8c
extern __declspec(selectany) const int g_rpcScrSetPlayerSkillLevel = 34;
// 0x00117f88
extern __declspec(selectany) const int g_rpcScrCreate3DTextLabel = 36;
// 0x00117f84
extern __declspec(selectany) const int g_rpcScrDestroy3DTextLabel = 58;
// 0x00117f80
extern __declspec(selectany) const int g_rpcScrChatBubble = 59;
// 0x00117f7c
extern __declspec(selectany) const int g_rpcScrShowDialog = 61;
// 0x00117f78
extern __declspec(selectany) const int g_rpcScrServerJoin = 137;
// 0x00117f74
extern __declspec(selectany) const int g_rpcScrServerQuit = 138;
// 0x00117f70
extern __declspec(selectany) const int g_rpcScrInitGame = 139;
// 0x00117f6c
extern __declspec(selectany) const int g_rpcScrSetCheckpoint = 107;
// 0x00117f68
extern __declspec(selectany) const int g_rpcScrDisableCheckpoint = 37;
// 0x00117f64
extern __declspec(selectany) const int g_rpcScrSetRaceCheckpoint = 38;
// 0x00117f60
extern __declspec(selectany) const int g_rpcScrDisableRaceCheckpoint = 39;
// 0x00117f5c
extern __declspec(selectany) const int g_rpcSrvNetStats = 102;
// 0x00117f58
extern __declspec(selectany) const int g_rpcScrGamemodeRestart = 40;
// 0x00117f54
extern __declspec(selectany) const int g_rpcConnectionRejected = 130;
// 0x00117f50
extern __declspec(selectany) const int g_rpcScrClientMessage = 93;
// 0x00117f4c
extern __declspec(selectany) const int g_rpcScrSetWorldTime = 94;
// 0x00117f44
extern __declspec(selectany) const int g_rpcScrDestroyPickup = 63;
// 0x00117f40
extern __declspec(selectany) const int g_rpcScrDestroyWeaponPickup = 151;
// 0x00117f3c
extern __declspec(selectany) const int g_rpcScrSetWeather = 152;
// 0x00117f38
extern __declspec(selectany) const int g_rpcScrSetPlayerTime = 29;
// 0x00117f34
extern __declspec(selectany) const int g_rpcScrToggleClock = 30;
// 0x00117f24
extern __declspec(selectany) const int g_rpcScrCancelEdit = 28;
// 0x00117f20
extern __declspec(selectany) const int g_rpcScrUpdateCameraTarget = 170;
// 0x00117f1c
extern __declspec(selectany) const int g_rpcClientCheck = 103;
// 0x00117f18
extern __declspec(selectany) const int g_rpcScrCreateActor = 171;
// 0x00117f14
extern __declspec(selectany) const int g_rpcScrDestroyActor = 172;
// Custom-model record handler RVA0x00011d80; legacy registry name retained.
// 0x00117f10
extern __declspec(selectany) const int g_rpcUnknown00117F10 = 179;
// Custom-model reset handler RVA0x0000ea40; legacy registry name retained.
// 0x00117f0c
extern __declspec(selectany) const int g_rpcUnknown00117F0C = 180;
// Custom-model download handler RVA0x00011f80; legacy registry name retained.
// 0x00117f08
extern __declspec(selectany) const int g_rpcUnknown00117F08 = 183;
// Custom-model completion handler RVA0x0000ead0; legacy registry name retained.
// 0x00117f04
extern __declspec(selectany) const int g_rpcUnknown00117F04 = 185;

// 0x0000e410
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_0000e410(const DWORD* object)
{
    return *object;
}

// 0x0000e420
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_0000e420(const DWORD* object)
{
    return *object;
}

// 0x0000e430
void ScrDisableCheckpoint(RPCParameters* parameters)
{
    // Keeps the out-of-line helper the original has (the transcribed code calls it).
    if (0)
    {
        ((CLocalPlayer*)0)->ClearSurfingState();
        ((CLocalPlayer*)0)->GetSurfingEntity();
        ((CPlayerInfo*)0)->SetScore(0);
        ((CPlayerInfo*)0)->SetPing(0);
        ((CPlayerPool*)0)->SetLocalId(0);
        ((CPlayerPool*)0)->SetScore(0, 0);
        ((CPlayerPool*)0)->SetPing(0, 0);
        ((CLabelPool*)0)->IsActive(0);
        ((CNetGame*)0)->GetLabelPool();
        ((CNetGame*)0)->SetLanMode(0);
        ((CCustomModels*)0)->RequestStop();
        ((CNetGame*)0)->GetPickupPool();
        ((CNetGame*)0)->SetGameState(0);
    }
    (void)parameters;
    g_pGame->SetCheckpointEnabled(0);
}

// 0x0000e440
void ScrDisableRaceCheckpoint(RPCParameters* parameters)
{
    (void)parameters;
    g_pGame->SetRacingCheckpointEnabled(0);
}

// 0x0000e450
extern "C" void asm_g_112ceb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_9e74732ab1[];
#pragma comment(linker, "/alternatename:_asm_d_9e74732ab1=?g_srvNetStatsHistory@@3PAKA") // @0x1016c7f8
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
__declspec(naked) void SrvNetStats(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112ceb + 11  ; 68eb2c1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x124]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x68 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x128
    __asm push offset asm_d_9e74732ab1  ; 68f8c71610
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0000e4e0
void ScrGamemodeRestart(RPCParameters* parameters)
{
    (void)parameters;
    ((CNetGame*)g_pNetGame)->ShutdownForRestart();
}

// Descriptive name; original name and unused parameters are unknown.
// 0x0000e4f0
void GameLoadRequestedModelsAndEndThread()
{
    g_pGame->LoadRequestedModels();
    _endthread();
}

// 0x0000e500
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112d0b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_14cf91cbea();
#pragma comment(linker, "/alternatename:_asm_f_14cf91cbea=?SetColor@CVehicle@@QAEXHH@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_3da9301230();
#pragma comment(linker, "/alternatename:_asm_f_3da9301230=?AddComponent@CVehicle@@QAEHG@Z")
extern "C" void asm_f_6406690a13();
#pragma comment(linker, "/alternatename:_asm_f_6406690a13=?SetPaintjob@CVehicle@@QAEXE@Z")
extern "C" void asm_f_7e8dd43d81();
#pragma comment(linker, "/alternatename:_asm_f_7e8dd43d81=?GetTimeNS@RakNet@@YA_JXZ")
extern "C" void asm_f_8144f41a4e();
#pragma comment(linker, "/alternatename:_asm_f_8144f41a4e=?Create@CVehiclePool@@QAEHPBUVehiclePoolQueueEntry@@@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_ec2d84a778();
#pragma comment(linker, "/alternatename:_asm_f_ec2d84a778=?GetSubtype@CVehicle@@QAEHXZ")
__declspec(naked) void ScrWorldVehicleAdd(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112d0b + 11  ; 680b2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x154
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x164]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x0c  ; mov esi, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x160], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xaf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000e70f
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov dword ptr [esp + 0x38], eax
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; mov dword ptr [esp + 0x3c], eax
    __asm _emit 0x6a __asm _emit 0x28  ; push 0x28
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], edx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; mov word ptr [esp + 0x44], ax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], edx
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4a  ; mov byte ptr [esp + 0x4a], al
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x17  ; push 0x17
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm call asm_f_1fc908ae3b
    __asm call asm_f_7e8dd43d81
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; mov eax, dword ptr [esp + 6]
    __asm _emit 0x3d __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x190
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0x32 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x1000e70f
    __asm _emit 0x3d __asm _emit 0x63 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x263
    __asm _emit 0x0f __asm _emit 0x8f __asm _emit 0x27 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jg 0x1000e70f
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_8144f41a4e
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov cx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xdf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1000e6e4
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc1  ; movzx eax, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x86 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xcd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000e6e4
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x86 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esi + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xbe __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000e6e4
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a  ; mov eax, dword ptr [esp + 0xa]
    __asm _emit 0x3d __asm _emit 0x19 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x219
    __asm _emit 0x75 __asm _emit 0x0a  ; jne 0x1000e63b
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a __asm _emit 0x39 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa], 0x239
    __asm _emit 0xeb __asm _emit 0x0f  ; jmp 0x1000e64a
    __asm _emit 0x3d __asm _emit 0x1a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x21a
    __asm _emit 0x75 __asm _emit 0x3d  ; jne 0x1000e67f
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a __asm _emit 0x3a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xa], 0x23a
    __asm _emit 0x66 __asm _emit 0x41  ; inc cx
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov word ptr [esp + 8], cx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_8144f41a4e
    __asm _emit 0x66 __asm _emit 0xff __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; inc word ptr [esp + 8]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x52  ; push edx
    __asm call asm_f_8144f41a4e
    __asm _emit 0x66 __asm _emit 0xff __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; inc word ptr [esp + 8]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x50  ; push eax
    __asm call asm_f_8144f41a4e
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_ec2d84a778
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x75 __asm _emit 0x39  ; jne 0x1000e6c4
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x34 __asm _emit 0x30  ; mov al, byte ptr [esp + esi + 0x30]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000e6aa
    __asm _emit 0x66 __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc8  ; movzx cx, al
    __asm _emit 0x81 __asm _emit 0xc1 __asm _emit 0xe7 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; add ecx, 0x3e7
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_3da9301230
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x83 __asm _emit 0xfe __asm _emit 0x0e  ; cmp esi, 0xe
    __asm _emit 0x7c __asm _emit 0xe0  ; jl 0x1000e690
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3e  ; mov al, byte ptr [esp + 0x3e]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1000e6c4
    __asm _emit 0xfe __asm _emit 0xc8  ; dec al
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6406690a13
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3f  ; mov eax, dword ptr [esp + 0x3f]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0xff  ; cmp eax, -1
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x43  ; mov ecx, dword ptr [esp + 0x43]
    __asm _emit 0x75 __asm _emit 0x05  ; jne 0x1000e6d6
    __asm _emit 0x83 __asm _emit 0xf9 __asm _emit 0xff  ; cmp ecx, -1
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1000e6df
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_14cf91cbea
    __asm call asm_f_7e8dd43d81
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x164], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x154]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x160
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x160], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x158]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x160
    __asm _emit 0xc3  ; ret 
}

// 0x0000e740
extern "C" char asm_d_44a16ab2cd[];
#pragma comment(linker, "/alternatename:_asm_d_44a16ab2cd=?g_renderTextDrawSelection@@3PAVCTextDrawSelection@@A") // @0x102ac9f8
extern "C" void asm_g_112d2b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" void asm_f_685a06bfcd();
#pragma comment(linker, "/alternatename:_asm_f_685a06bfcd=?Disable@CObjectEdit@@QAEXH@Z")
extern "C" void asm_f_7547eda41e();
#pragma comment(linker, "/alternatename:_asm_f_7547eda41e=?Disable@CTextDrawSelection@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d0a4160562();
#pragma comment(linker, "/alternatename:_asm_f_d0a4160562=?Enable@CObjectSelection@@QAEXH@Z")
__declspec(naked) void EnterEditObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112d2b + 11  ; 682b2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x124]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_cc40b4de1c
    __asm mov ecx, dword ptr [asm_d_44a16ab2cd]  ; 8b0df8c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x11c], 0
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1000e79d
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1000e79d
    __asm call asm_f_7547eda41e
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1000e7b8
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x80]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1000e7b8
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_685a06bfcd
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1000e7c9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_d0a4160562
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0000e800
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" void asm_g_112d4b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_685a06bfcd();
#pragma comment(linker, "/alternatename:_asm_f_685a06bfcd=?Disable@CObjectEdit@@QAEXH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d0a4160562();
#pragma comment(linker, "/alternatename:_asm_f_d0a4160562=?Enable@CObjectSelection@@QAEXH@Z")
__declspec(naked) void ScrCancelEdit(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112d4b + 11  ; 684b2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x124]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_cc40b4de1c
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x11c], 0
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1000e864
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x80]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1000e864
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_685a06bfcd
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x1000e87a
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1000e87a
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_d0a4160562
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0000e8b0
void ScrUpdateCameraTarget(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool enabled = false;
    stream.Read(enabled);
    if (g_pNetGame)
        ((CNetGame*)g_pNetGame)->updateCameraTarget = (BYTE)enabled;
}

// 0x0000e910
BYTE ClientCheckChecksum(const void* data, WORD length)
{
    BYTE result = 0;
    const BYTE* bytes = (const BYTE*)data;
    for (unsigned i = 0; i != length; ++i)
        result ^= bytes[i] & 0xcc;
    return result;
}

// 0x0000e940
extern "C" void asm_g_112d6b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_7e6bb8b563();
#pragma comment(linker, "/alternatename:_asm_f_7e6bb8b563=?Create@CActorPool@@QAEHPBUActorCreateInfo@@@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_fc6eae4d57();
#pragma comment(linker, "/alternatename:_asm_f_fc6eae4d57=?GameIsPedModel@@YGHH@Z")
__declspec(naked) void ScrCreateActor(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112d6b + 11  ; 686b2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x134
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x144]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x04  ; mov esi, dword ptr [ecx + 4]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x74 __asm _emit 0x6e  ; je 0x1000ea0e
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], edx
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0x6a __asm _emit 0x1f  ; push 0x1f
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov word ptr [esp + 0x24], dx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2a  ; mov byte ptr [esp + 0x2a], dl
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x06  ; mov ecx, dword ptr [esp + 6]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_fc6eae4d57
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x29  ; je 0x1000ea0a
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; lea edx, [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_7e6bb8b563
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov ax, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xe8 __asm _emit 0x03  ; cmp ax, 0x3e8
    __asm _emit 0x73 __asm _emit 0x12  ; jae 0x1000ea0a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + eax*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1000ea0a
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x86 __asm _emit 0x04  ; mov ecx, dword ptr [esi + eax*4 + 4]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x140], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x138]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x140
    __asm _emit 0xc3  ; ret 
}

// 0x0000ea40
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" void asm_g_112d8b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_16f0e29138();
#pragma comment(linker, "/alternatename:_asm_f_16f0e29138=?Initialize@CCustomModels@@QAEXXZ")
extern "C" void asm_f_468a642e4e();
#pragma comment(linker, "/alternatename:_asm_f_468a642e4e=?DeleteRecord@CCustomModels@@QAEKK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
__declspec(naked) void ScrCustomModelsReset(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112d8b + 11  ; 688b2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x124]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_cc40b4de1c
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x11c], 0
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000eaa5
    __asm call asm_f_16f0e29138
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_468a642e4e
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0000ead0
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" void asm_g_112dab();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_849b62b121();
#pragma comment(linker, "/alternatename:_asm_f_849b62b121=?StopWorkers@CCustomModels@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
__declspec(naked) void ScrCustomModelsComplete(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112dab + 11  ; 68ab2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x114
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x124]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_297d7cae8b]  ; a128ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x11c], 0
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1000eb30
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0xc6 __asm _emit 0x80 __asm _emit 0x21 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [eax + 0x221], 1
    __asm call asm_f_849b62b121
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0000eb60
void UnRegisterRPCs(RakClientInterface* client)
{
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetIngameTimer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerAdd));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerDeath));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerRemove));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldVehicleAdd));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldVehicleRemove));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleParamsEx));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_localRequestClassRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_localSpawnRequestRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcDamageVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_localEnterVehicleRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_localExitVehicleRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSkillLevel));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreate3DTextLabel));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroy3DTextLabel));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrChatBubble));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowDialog));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrServerJoin));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrServerQuit));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitGame));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_localChatRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetCheckpoint));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableCheckpoint));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetRaceCheckpoint));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableRaceCheckpoint));
    client->UnregisterAsRemoteProcedureCall((int*)"\x9b");
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcSrvNetStats));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGamemodeRestart));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcConnectionRejected));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClientMessage));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetWorldTime));
    client->UnregisterAsRemoteProcedureCall((int*)"_");
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyPickup));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyWeaponPickup));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_scmEventRpcId));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetWeather));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerTime));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrToggleClock));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_objectEditAttachedRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_objectEditRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_objectSelectionRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCancelEdit));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrUpdateCameraTarget));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcClientCheck));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateActor));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyActor));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F10));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F0C));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F08));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F04));
}

// 0x0000edc0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112dcb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetWorldTime(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112dcb + 11  ; 68cb2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x88 __asm _emit 0x42 __asm _emit 0x2c  ; mov byte ptr [edx + 0x2c], al
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000ee60
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_g_112deb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_6c8af02a5f();
#pragma comment(linker, "/alternatename:_asm_f_6c8af02a5f=?AddMessage@CChat@@QAEXKPAD@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrClientMessage(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112deb + 11  ; 68eb2d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x28 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x228
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x12c]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x240], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x3d __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0xff
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x77 __asm _emit 0x36  ; ja 0x1000ef25
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x12c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x128]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x04 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + eax + 0x130], 0
    __asm call asm_f_6c8af02a5f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x234], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x22c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0000ef50
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112e0b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_5bf067a131();
#pragma comment(linker, "/alternatename:_asm_f_5bf067a131=?Create@CPickupPool@@QAEXPBUPickup@@H@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCreatePickup(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112e0b + 11  ; 680b2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x12c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x13c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x14  ; push 0x14
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_1fc908ae3b
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x10  ; mov ecx, dword ptr [eax + 0x10]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1000efdc
    __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0x24  ; mov edx, dword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_5bf067a131
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x134], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x12c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x138
    __asm _emit 0xc3  ; ret 
}

// 0x0000f010
extern "C" void asm_g_112e2b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_78b4572216();
#pragma comment(linker, "/alternatename:_asm_f_78b4572216=?Delete@CPickupPool@@QAEXH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDestroyPickup(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112e2b + 11  ; 682b2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x10  ; mov ecx, dword ptr [edx + 0x10]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1000f087
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0x24  ; mov eax, dword ptr [esp]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_78b4572216
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f0b0
extern "C" void asm_g_112e4b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_3f7c3bd8ee();
#pragma comment(linker, "/alternatename:_asm_f_3f7c3bd8ee=?DeleteWeapon@CPickupPool@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDestroyWeaponPickup(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112e4b + 11  ; 684b2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; movzx ax, byte ptr [esp + 3]
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x10  ; mov ecx, dword ptr [edx + 0x10]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_3f7c3bd8ee
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f150
extern "C" void asm_g_112e6b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_01404c03c7();
#pragma comment(linker, "/alternatename:_asm_f_01404c03c7=?GameProcessIncomingEvent@@YAXGKGKK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScmEvent(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112e6b + 11  ; 686b2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x128
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x138]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x13c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_01404c03c7
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

// 0x0000f240
extern "C" void asm_g_112e8b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_edb3365947();
#pragma comment(linker, "/alternatename:_asm_f_edb3365947=?SetWorldWeather@CGame@@QAEXH@Z")
__declspec(naked) void ScrSetWeather(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112e8b + 11  ; 688b2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x88 __asm _emit 0x42 __asm _emit 0x2e  ; mov byte ptr [edx + 0x2e], al
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; movzx ecx, byte ptr [esp + 3]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_edb3365947
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f2f0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112eab();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_a5bfed497f();
#pragma comment(linker, "/alternatename:_asm_f_a5bfed497f=?SetWorldTime@CGame@@QAEXHH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerTime(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112eab + 11  ; 68ab2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0a  ; lea ecx, [esp + 0xa]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x02  ; movzx edx, byte ptr [esp + 2]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; movzx eax, byte ptr [esp + 3]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_a5bfed497f
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x88 __asm _emit 0x42 __asm _emit 0x2c  ; mov byte ptr [edx + 0x2c], al
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x02  ; mov al, byte ptr [esp + 2]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x88 __asm _emit 0x42 __asm _emit 0x2d  ; mov byte ptr [edx + 0x2d], al
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f3d0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112ecb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_1535e886cc();
#pragma comment(linker, "/alternatename:_asm_f_1535e886cc=?GetWorldTime@CGame@@QAEXPAE0@Z")
extern "C" void asm_f_7be113f58e();
#pragma comment(linker, "/alternatename:_asm_f_7be113f58e=?EnableClock@CGame@@QAEX_N@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrToggleClock(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112ecb + 11  ; 68cb2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_7be113f58e
    __asm _emit 0x8a __asm _emit 0x04 __asm _emit 0x24  ; mov al, byte ptr [esp]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000f453
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0xc6 __asm _emit 0x40 __asm _emit 0x1f __asm _emit 0x00  ; mov byte ptr [eax + 0x1f], 0
    __asm _emit 0xeb __asm _emit 0x2e  ; jmp 0x1000f481
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0xc6 __asm _emit 0x42 __asm _emit 0x1f __asm _emit 0x01  ; mov byte ptr [edx + 0x1f], 1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x8d __asm _emit 0x48 __asm _emit 0x2d  ; lea ecx, [eax + 0x2d]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x2c  ; add eax, 0x2c
    __asm _emit 0x50  ; push eax
    __asm call asm_f_1535e886cc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f4b0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112eeb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_895d6e43db();
#pragma comment(linker, "/alternatename:_asm_f_895d6e43db=?SetWeaponSkill@CPed@@QAEXHG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerSkillLevel(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112eeb + 11  ; 68eb2e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x120
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x130]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x6c  ; je 0x1000f5ad
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xca  ; cmp cx, dx
    __asm _emit 0x75 __asm _emit 0x1d  ; jne 0x1000f56a
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x51  ; je 0x1000f5ad
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0xeb __asm _emit 0x3e  ; jmp 0x1000f5a8
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x73 __asm _emit 0x3c  ; jae 0x1000f5ad
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd1  ; movzx edx, cx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x90 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + edx*4 + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x90  ; lea eax, [eax + edx*4]
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x1000f5ad
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x1000f5ad
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x1000f5ad
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x1000f5ad
    __asm _emit 0x8a __asm _emit 0x50 __asm _emit 0x1a  ; mov dl, byte ptr [eax + 0x1a]
    __asm _emit 0x84 __asm _emit 0xd2  ; test dl, dl
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x1000f5ad
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_895d6e43db
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x0000f5e0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112f0b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_4da1801feb();
#pragma comment(linker, "/alternatename:_asm_f_4da1801feb=?Instance@StringCompressor@@SAPAV1@XZ")
extern "C" void asm_f_ab895d0ab8();
#pragma comment(linker, "/alternatename:_asm_f_ab895d0ab8=?Create@CLabelPool@@QAEXGPBDKMMMMEGG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c1e4ff567f();
#pragma comment(linker, "/alternatename:_asm_f_c1e4ff567f=?DecodeString@StringCompressor@@QAE_NPADHPAVBitStream@RakNet@@H@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCreate3DTextLabel(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112f0b + 11  ; 680b2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x4c __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x94c
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x1c  ; mov esi, dword ptr [ecx + 0x1c]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x95c], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x1a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000f75d
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x200
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x148]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00  ; mov byte ptr [esp + 0x18], 0
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; lea eax, [esp + 0x2c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x150]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00  ; push 0x800
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4da1801feb
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_c1e4ff567f
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x00 __asm _emit 0x08  ; cmp ax, 0x800
    __asm _emit 0x73 __asm _emit 0x38  ; jae 0x1000f75d
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; mov edx, dword ptr [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov ecx, dword ptr [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3c  ; mov edx, dword ptr [esp + 0x3c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x168]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ab895d0ab8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x95c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x09 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x954]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0000f790
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112f2b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_59cca3f6f3();
#pragma comment(linker, "/alternatename:_asm_f_59cca3f6f3=?Delete@CLabelPool@@QAEHG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDestroy3DTextLabel(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112f2b + 11  ; 682b2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x1c  ; mov esi, dword ptr [ecx + 0x1c]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x74 __asm _emit 0x32  ; je 0x1000f822
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x00 __asm _emit 0x08  ; cmp ax, 0x800
    __asm _emit 0x73 __asm _emit 0x16  ; jae 0x1000f81e
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x8e __asm _emit 0x00 __asm _emit 0xe8 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + ecx*4 + 0xe800]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x1000f81e
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_59cca3f6f3
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000f850
extern "C" char asm_d_4c93f40605[];
#pragma comment(linker, "/alternatename:_asm_d_4c93f40605=?g_renderChatBubble@@3PAVCChatBubble@@A") // @0x102aca08
extern "C" void asm_g_112f4b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_0456bcb412();
#pragma comment(linker, "/alternatename:_asm_f_0456bcb412=?Add@CChatBubble@@QAEXGPBDKMH@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrChatBubble(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112f4b + 11  ; 684b2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x3c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x23c
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24c], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xe1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000f98b
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x08  ; mov esi, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xd0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1000f98b
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x138]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x17  ; lea edx, [esp + 0x17]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x3c __asm _emit 0x90  ; cmp al, 0x90
    __asm _emit 0x77 __asm _emit 0x5d  ; ja 0x1000f98b
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc0  ; movzx eax, al
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x13c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0f  ; movzx edx, byte ptr [esp + 0xf]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x14 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + edx + 0x138], 0
    __asm _emit 0x73 __asm _emit 0x31  ; jae 0x1000f98b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x8e __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esi + ecx*4 + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x23  ; je 0x1000f98b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x144]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_4c93f40605]  ; 8b0d08ca2a10
    __asm _emit 0x50  ; push eax
    __asm call asm_f_0456bcb412
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x24c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x244]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0000f9c0
extern "C" char asm_d_14d9e2cedd[];
#pragma comment(linker, "/alternatename:_asm_d_14d9e2cedd=?g_renderDialog@@3PAVCDialog@@A") // @0x102ac9e0
extern "C" void asm_g_112f6b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_4da1801feb();
#pragma comment(linker, "/alternatename:_asm_f_4da1801feb=?Instance@StringCompressor@@SAPAV1@XZ")
extern "C" void asm_f_765afc70cb();
#pragma comment(linker, "/alternatename:_asm_f_765afc70cb=__chkstk")
extern "C" void asm_f_9e2e6fa935();
#pragma comment(linker, "/alternatename:_asm_f_9e2e6fa935=?Show@CDialog@@QAEXHHPBD000H@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c1e4ff567f();
#pragma comment(linker, "/alternatename:_asm_f_c1e4ff567f=?DecodeString@StringCompressor@@QAE_NPADHPAVBitStream@RakNet@@H@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrShowDialog(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112f6b + 11  ; 686b2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xb8 __asm _emit 0x44 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x1444
    __asm call asm_f_765afc70cb
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x128]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x338]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x230]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x400
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x440]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1460], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; lea ecx, [esp + 0xf]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0e  ; lea edx, [esp + 0xe]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; movzx eax, byte ptr [esp + 6]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x12c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0e  ; lea edx, [esp + 0xe]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; movzx eax, byte ptr [esp + 6]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x33c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0e  ; lea edx, [esp + 0xe]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; movzx eax, byte ptr [esp + 6]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x234]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x448]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00  ; push 0x1000
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4da1801feb
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_c1e4ff567f
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x128]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8b __asm _emit 0xff  ; mov edi, edi
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1000fb20
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0x74 __asm _emit 0x59  ; je 0x1000fb88
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x440]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0xa4 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1000fb40
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0x74 __asm _emit 0x39  ; je 0x1000fb88
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x234]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x340]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x13  ; movzx edx, byte ptr [esp + 0x13]
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x44c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x0f __asm _emit 0xbf __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; movsx eax, word ptr [esp + 0x18]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x138]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_14d9e2cedd]  ; 8b0de0c92a10
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_9e2e6fa935
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1454], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x144c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0000fbb0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112f8b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_0a46cd865b();
#pragma comment(linker, "/alternatename:_asm_f_0a46cd865b=?Create@CPlayerPool@@QAEHGPBDK@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c21f0ed5c5();
#pragma comment(linker, "/alternatename:_asm_f_c21f0ed5c5=?SetColor@CRemotePlayer@@QAEXK@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrServerJoin(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112f8b + 11  ; 688b2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x30 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x230
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x13c]
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x250], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1e  ; mov byte ptr [esp + 0x1e], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1f  ; mov byte ptr [esp + 0x1f], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1b  ; lea ecx, [esp + 0x1b]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1a  ; lea edx, [esp + 0x1a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x12  ; movzx eax, byte ptr [esp + 0x12]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x13c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x12  ; movzx edx, byte ptr [esp + 0x12]
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x138]
    __asm _emit 0x88 __asm _emit 0x9c __asm _emit 0x14 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + edx + 0x138], bl
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1000fca0
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x18  ; cmp eax, 0x18
    __asm _emit 0x77 __asm _emit 0x5a  ; ja 0x1000fd08
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x13  ; cmp byte ptr [esp + 0x13], bl
    __asm _emit 0xb8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 1
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x1000fcbd
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x13c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_0a46cd865b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x74 __asm _emit 0x2e  ; je 0x1000fd08
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x73 __asm _emit 0x24  ; jae 0x1000fd08
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd0  ; movzx edx, ax
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x96  ; lea eax, [esi + edx*4]
    __asm _emit 0x39 __asm _emit 0x98 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [eax + 0xfd6], ebx
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x1000fd08
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1000fcfe
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1000fd00
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_c21f0ed5c5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x244], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x23c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0000fd40
extern "C" void asm_g_112fab();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_2bcf23ad41();
#pragma comment(linker, "/alternatename:_asm_f_2bcf23ad41=?Delete@CPlayerPool@@QAEHGE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrServerQuit(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112fab + 11  ; 68ab2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x12c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_2bcf23ad41
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0000fe00
extern "C" void asm_g_112fcb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_7aeb43c288();
#pragma comment(linker, "/alternatename:_asm_f_7aeb43c288=?SetTimer@CGame@@QAEXK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetIngameTimer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112fcb + 11  ; 68cb2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_7aeb43c288
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0000fea0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_112feb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_041d6a14ac();
#pragma comment(linker, "/alternatename:_asm_f_041d6a14ac=?SetSpawnInfo@CLocalPlayer@@QAEXPBX@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_ea3ad7c273();
#pragma comment(linker, "/alternatename:_asm_f_ea3ad7c273=?PrepareForClassSelection_Outcome@CLocalPlayer@@QAEXH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void RequestClass(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112feb + 11  ; 68eb2f1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x14c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x15c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07 __asm _emit 0x00  ; mov byte ptr [esp + 7], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x1e  ; mov esi, dword ptr [eax + 0x1e]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0f  ; lea edx, [esp + 0xf]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x164], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x32  ; push 0x32
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07  ; mov al, byte ptr [esp + 7]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x1000ff3a
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_041d6a14ac
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1000ff3c
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ea3ad7c273
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x158], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x150]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x158
    __asm _emit 0xc3  ; ret 
}

// 0x0000ff70
extern "C" void asm_g_11300b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eab48b9a78();
#pragma comment(linker, "/alternatename:_asm_f_eab48b9a78=?Spawn@CLocalPlayer@@QAEHXZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void RequestSpawn(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11300b + 11  ; 680b301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f __asm _emit 0x00  ; mov byte ptr [esp + 0xf], 0
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; mov cl, byte ptr [esp + 3]
    __asm _emit 0x80 __asm _emit 0xf9 __asm _emit 0x02  ; cmp cl, 2
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x74 __asm _emit 0x1a  ; je 0x10010005
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1000fff9
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0x06 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x306]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10010005
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0x06 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x306], 0
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x1001000c
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_eab48b9a78
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00010040
extern "C" void asm_g_11302b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_f2ac1da990();
#pragma comment(linker, "/alternatename:_asm_f_f2ac1da990=?SetCheckpoint@CGame@@QAEXPBUCVector@@0@Z")
__declspec(naked) void ScrSetCheckpoint(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11302b + 11  ; 682b301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x13c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x14c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x150], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ecx
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0x8b __asm _emit 0xd1  ; mov edx, ecx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x8b __asm _emit 0xc1  ; mov eax, ecx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], eax
    __asm call asm_f_f2ac1da990
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x4d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x4d], 1
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x144], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x13c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x148
    __asm _emit 0xc3  ; ret 
}

// 0x00010150
extern "C" void asm_g_11304b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee5ee098aa();
#pragma comment(linker, "/alternatename:_asm_f_ee5ee098aa=?SetRacingCheckpoint@CGame@@QAEXEPBUCVector@@0M@Z")
__declspec(naked) void ScrSetRaceCheckpoint(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11304b + 11  ; 684b301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x13c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x14c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x150], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], ecx
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ecx
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], eax
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0x24  ; mov edx, dword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_ee5ee098aa
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x40 __asm _emit 0x29 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x29], 1
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x144], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x13c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x148
    __asm _emit 0xc3  ; ret 
}

// 0x000102b0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11306b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_d8b1624cf6[];
#pragma comment(linker, "/alternatename:_asm_d_d8b1624cf6=?g_deviceScoreboard@@3PAVCScoreboard@@A") // @0x102ac9dc
extern "C" void asm_f_39109271e3();
#pragma comment(linker, "/alternatename:_asm_f_39109271e3=?UpdateList@CScoreboard@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void UpdateScoresPingsIps(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11306b + 11  ; 686b301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x120
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x130]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0xc1 __asm _emit 0xfe __asm _emit 0x03  ; sar esi, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x01  ; lea eax, [esi + 1]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xd8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100103de
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0xb8 __asm _emit 0xcd __asm _emit 0xcc __asm _emit 0xcc __asm _emit 0xcc  ; mov eax, 0xcccccccd
    __asm _emit 0xf7 __asm _emit 0xe6  ; mul esi
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xfa  ; mov edi, edx
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x72 __asm _emit 0x08  ; mov esi, dword ptr [edx + 8]
    __asm _emit 0xc1 __asm _emit 0xef __asm _emit 0x03  ; shr edi, 3
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x0f __asm _emit 0x86 __asm _emit 0xa0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jbe 0x100103cd
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov ax, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x73 __asm _emit 0x50  ; jae 0x100103c1
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x06  ; cmp ax, word ptr [esi]
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x10010382
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x3a __asm _emit 0x2f __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2f3a], eax
    __asm _emit 0xeb __asm _emit 0x11  ; jmp 0x10010393
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x8e __asm _emit 0x26  ; mov ecx, dword ptr [esi + ecx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x10010398
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x11  ; mov dword ptr [ecx], edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov ax, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x06  ; cmp ax, word ptr [esi]
    __asm _emit 0x75 __asm _emit 0x0c  ; jne 0x100103a9
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x86 __asm _emit 0x36 __asm _emit 0x2f __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2f36], eax
    __asm _emit 0xeb __asm _emit 0x18  ; jmp 0x100103c1
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x77 __asm _emit 0x12  ; ja 0x100103c1
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x8e __asm _emit 0x26  ; mov eax, dword ptr [esi + ecx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100103c1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x0c  ; mov dword ptr [eax + 0xc], edx
    __asm _emit 0x43  ; inc ebx
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc3  ; movzx eax, bx
    __asm _emit 0x3b __asm _emit 0xc7  ; cmp eax, edi
    __asm _emit 0x0f __asm _emit 0x82 __asm _emit 0x63 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jb 0x10010330
    __asm mov ecx, dword ptr [asm_d_d8b1624cf6]  ; 8b0ddcc92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100103de
    __asm call asm_f_39109271e3
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00010410
extern "C" char asm_d_0727196f99[];
#pragma comment(linker, "/alternatename:_asm_d_0727196f99=?g_rpcNicknameLength@@3QBDB") // @0x10118060
extern "C" char asm_d_3fa5cf268d[];
#pragma comment(linker, "/alternatename:_asm_d_3fa5cf268d=?g_rpcRejectedNickname@@3QBDB") // @0x10118098
extern "C" char asm_d_4d10b412bd[];
#pragma comment(linker, "/alternatename:_asm_d_4d10b412bd=?g_rpcNicknameCharacters@@3QBDB") // @0x10118040
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_70d2bc9d6f[];
#pragma comment(linker, "/alternatename:_asm_d_70d2bc9d6f=?g_rpcNicknameQuit@@3QBDB") // @0x1011800c
extern "C" char asm_d_80e85eedde[];
#pragma comment(linker, "/alternatename:_asm_d_80e85eedde=?g_rpcRejectedVersion@@3QBDB") // @0x101180c4
extern "C" char asm_d_89f4d965e5[];
#pragma comment(linker, "/alternatename:_asm_d_89f4d965e5=?g_rpcRejectedMod@@3QBDB") // @0x10117fe4
extern "C" void asm_g_11308b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_a50611db61[];
#pragma comment(linker, "/alternatename:_asm_d_a50611db61=?g_rpcRejectedSlot@@3QBDB") // @0x10117fac
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d751117ddb();
#pragma comment(linker, "/alternatename:_asm_f_d751117ddb=?AddInfoMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ConnectionRejected(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11308b + 11  ; 688b301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1001047a
    __asm push offset asm_d_80e85eedde  ; 68c4801110
    __asm _emit 0xeb __asm _emit 0x66  ; jmp 0x100104e0
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x75 __asm _emit 0x48  ; jne 0x100104c6
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm push offset asm_d_3fa5cf268d  ; 6898801110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_d751117ddb
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm push offset asm_d_0727196f99  ; 6860801110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d751117ddb
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm push offset asm_d_4d10b412bd  ; 6840801110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_d751117ddb
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm push offset asm_d_70d2bc9d6f  ; 680c801110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_d751117ddb
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x20  ; add esp, 0x20
    __asm _emit 0xeb __asm _emit 0x29  ; jmp 0x100104ef
    __asm _emit 0x3c __asm _emit 0x03  ; cmp al, 3
    __asm _emit 0x75 __asm _emit 0x0d  ; jne 0x100104d7
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm push offset asm_d_89f4d965e5  ; 68e47f1110
    __asm _emit 0x50  ; push eax
    __asm _emit 0xeb __asm _emit 0x10  ; jmp 0x100104e7
    __asm _emit 0x3c __asm _emit 0x04  ; cmp al, 4
    __asm _emit 0x75 __asm _emit 0x14  ; jne 0x100104ef
    __asm push offset asm_d_a50611db61  ; 68ac7f1110
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_d751117ddb
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x2c  ; mov ecx, dword ptr [edx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x01  ; mov eax, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x68 __asm _emit 0xf4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; push 0x1f4
    __asm _emit 0xff __asm _emit 0x50 __asm _emit 0x08  ; call dword ptr [eax + 8]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00010530
extern "C" char asm_d_0fecec3315[];
#pragma comment(linker, "/alternatename:_asm_d_0fecec3315=?g_rpcConnectedFormat@@3QBDB") // @0x101180ec
extern "C" char asm_d_4061471f21[];
#pragma comment(linker, "/alternatename:_asm_d_4061471f21=?g_localInCarSendRate@@3KA") // @0x1013c0ac
extern "C" void asm_g_1130ab();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_612c6d4da6[];
#pragma comment(linker, "/alternatename:_asm_d_612c6d4da6=?g_localAimSendRate@@3KA") // @0x1013c0b0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_6bdb44b94e[];
#pragma comment(linker, "/alternatename:_asm_d_6bdb44b94e=?g_localOnFootSendRate@@3KA") // @0x1013c0a8
extern "C" char asm_d_9c3704512f[];
#pragma comment(linker, "/alternatename:_asm_d_9c3704512f=?g_netStatsShotCompMode@@3KA") // @0x10156ab0
extern "C" char asm_d_b0959cd1ac[];
#pragma comment(linker, "/alternatename:_asm_d_b0959cd1ac=?g_rpcInitValue13C0B4@@3KA") // @0x1013c0b4
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_2ac7bfd361();
#pragma comment(linker, "/alternatename:_asm_f_2ac7bfd361=?DisableAutoAiming@CGame@@QAEXXZ")
extern "C" void asm_f_38c0b2ecd3();
#pragma comment(linker, "/alternatename:_asm_f_38c0b2ecd3=?DisableEnterExits@CGame@@QAEXXZ")
extern "C" void asm_f_4695535608();
#pragma comment(linker, "/alternatename:_asm_f_4695535608=?SetWorldGravity@CGame@@QAEXM@Z")
extern "C" void asm_f_5c00044645();
#pragma comment(linker, "/alternatename:_asm_f_5c00044645=?InitializeGameLogic@CNetGame@@QAEXXZ")
extern "C" void asm_f_606d050c8f();
#pragma comment(linker, "/alternatename:_asm_f_606d050c8f=?EnableStuntBonus@CGame@@QAEXE@Z")
extern "C" void asm_f_8d57b36215();
#pragma comment(linker, "/alternatename:_asm_f_8d57b36215=?SetRequiredVehicleModels@CGame@@QAEXPAE@Z")
extern "C" void asm_f_936d807c50();
#pragma comment(linker, "/alternatename:_asm_f_936d807c50=?GameInstallShotHooks@@YAXXZ")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_dd49c5b62b();
#pragma comment(linker, "/alternatename:_asm_f_dd49c5b62b=?GameInstallVehicleDamageFilter@@YAXXZ")
extern "C" void asm_f_eab652c5d4();
#pragma comment(linker, "/alternatename:_asm_f_eab652c5d4=?PrepareForClassSelection@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_edb3365947();
#pragma comment(linker, "/alternatename:_asm_f_edb3365947=?SetWorldWeather@CGame@@QAEXH@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ScrInitGame(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1130ab + 11  ; 68ab301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0xf8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x1f8
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x208]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm _emit 0x8b __asm _emit 0x90 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x21  ; add edx, 0x21
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20c], ebx
    __asm call asm_f_ee0debc7a5
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3d5]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x15  ; add eax, 0x15
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x39  ; add edx, 0x39
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x34  ; add eax, 0x34
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x27  ; add eax, 0x27
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x1a  ; add ecx, 0x1a
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x2f  ; add eax, 0x2f
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0xc6 __asm _emit 0x42 __asm _emit 0x2f __asm _emit 0x01  ; mov byte ptr [edx + 0x2f], 1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x2b  ; add ecx, 0x2b
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x23  ; add eax, 0x23
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x38  ; add edx, 0x38
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x30  ; add eax, 0x30
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x2c  ; add eax, 0x2c
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x2e  ; add eax, 0x2e
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x16  ; add eax, 0x16
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3d5]
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x20  ; add ecx, 0x20
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm push offset asm_d_6bdb44b94e  ; 68a8c01310
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm push offset asm_d_4061471f21  ; 68acc01310
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm push offset asm_d_612c6d4da6  ; 68b0c01310
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm push offset asm_d_b0959cd1ac  ; 68b4c01310
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc1 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100109a7
    __asm mov dword ptr [asm_d_9c3704512f], ebx  ; 891db06a1510
    __asm call asm_f_936d807c50
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10010800
    __asm call asm_f_2ac7bfd361
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x12  ; lea eax, [esp + 0x12]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0a  ; cmp byte ptr [esp + 0xa], bl
    __asm _emit 0x74 __asm _emit 0x34  ; je 0x1001084c
    __asm _emit 0x57  ; push edi
    __asm mov edi, dword ptr [asm_d_6bb765ddf4]  ; 8b3d24ca2a10
    __asm _emit 0x81 __asm _emit 0xc7 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add edi, 0x131
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0e  ; movzx ecx, byte ptr [esp + 0xe]
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x81 __asm _emit 0xc2 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add edx, 0x131
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a  ; movzx eax, byte ptr [esp + 0xa]
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x68 __asm _emit 0xd4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; push 0xd4
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x130]
    __asm _emit 0x88 __asm _emit 0x9c __asm _emit 0x08 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [eax + ecx + 0x131], bl
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_1fc908ae3b
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x12c]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_8d57b36215
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x1b  ; add eax, 0x1b
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dx, word ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x89 __asm _emit 0x16  ; mov word ptr [esi], dx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x50  ; push eax
    __asm call asm_f_606d050c8f
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0b  ; cmp byte ptr [esp + 0xb], bl
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x100108d2
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0xc7 __asm _emit 0x81 __asm _emit 0x39 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ecx + 0x239], 1
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm call asm_f_5c00044645
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x16  ; mov ecx, dword ptr [eax + 0x16]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_4695535608
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x38 __asm _emit 0x58 __asm _emit 0x1a  ; cmp byte ptr [eax + 0x1a], bl
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x10010914
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_38c0b2ecd3
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0x39 __asm _emit 0x5a __asm _emit 0x1b  ; cmp dword ptr [edx + 0x1b], ebx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001092a
    __asm call asm_f_dd49c5b62b
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3d5]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x51 __asm _emit 0x2e  ; movzx edx, byte ptr [ecx + 0x2e]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_edb3365947
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x05 __asm _emit 0x31 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add eax, 0x131
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_0fecec3315  ; 68ec801110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_9d585b9562
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0xc7 __asm _emit 0x82 __asm _emit 0xcd __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [edx + 0x3cd], 5
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm call asm_f_eab652c5d4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x208], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x200]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x04 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x204
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x02  ; cmp eax, 2
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x100109bb
    __asm mov dword ptr [asm_d_9c3704512f], 1  ; c705b06a151001000000
    __asm _emit 0xe9 __asm _emit 0x31 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jmp 0x100107ec
    __asm mov dword ptr [asm_d_9c3704512f], 2  ; c705b06a151002000000
    __asm _emit 0xe9 __asm _emit 0x36 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jmp 0x10010800
}

// 0x000109d0
extern "C" void asm_g_1130cb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_c66eadc8a3[];
#pragma comment(linker, "/alternatename:_asm_d_c66eadc8a3=?g_rpcCouldNotSpawnPlayer@@3QBDB") // @0x10118108
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_4d7e859d14();
#pragma comment(linker, "/alternatename:_asm_f_4d7e859d14=?Spawn@CRemotePlayer@@QAEHEHHPBUCVector@@MKE@Z")
extern "C" void asm_f_6e66e29241();
#pragma comment(linker, "/alternatename:_asm_f_6e66e29241=?GetPlayerInfoFlag@CPlayerPool@@QAEKG@Z")
extern "C" void asm_f_895d6e43db();
#pragma comment(linker, "/alternatename:_asm_f_895d6e43db=?SetWeaponSkill@CPed@@QAEXHG@Z")
extern "C" void asm_f_8dfe93fdfb();
#pragma comment(linker, "/alternatename:_asm_f_8dfe93fdfb=?SetImmunities@CPed@@QAEXKKKKK@Z")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrWorldPlayerAdd(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1130cb + 11  ; 68cb301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x158
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x168]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x178], ebx
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], esi
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x04  ; mov byte ptr [esp + 0x28], 4
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov byte ptr [esp + 0x18], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; mov dword ptr [esp + 0x30], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3c  ; lea edx, [esp + 0x3c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x16  ; push 0x16
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; lea eax, [esp + 0x3c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xdb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10010beb
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xcd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x10010beb
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x8e  ; lea eax, [esi + ecx*4]
    __asm _emit 0x39 __asm _emit 0x98 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [eax + 0xfd6], ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xbb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10010beb
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb0 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10010beb
    __asm _emit 0x8b __asm _emit 0x78 __asm _emit 0x08  ; mov edi, dword ptr [eax + 8]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10010beb
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; lea edx, [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_4d7e859d14
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x75 __asm _emit 0x1f  ; jne 0x10010b93
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x6e  ; je 0x10010beb
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; movzx ecx, word ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm push offset asm_d_c66eadc8a3  ; 6808811110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_9d585b9562
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xeb __asm _emit 0x58  ; jmp 0x10010beb
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0x6f __asm _emit 0x04  ; mov ebp, dword ptr [edi + 4]
    __asm _emit 0x3b __asm _emit 0xeb  ; cmp ebp, ebx
    __asm _emit 0x74 __asm _emit 0x1f  ; je 0x10010bba
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x74 __asm _emit 0x3c  ; mov dx, word ptr [esp + esi*2 + 0x3c]
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm _emit 0x52  ; push edx
    __asm _emit 0x56  ; push esi
    __asm call asm_f_895d6e43db
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x83 __asm _emit 0xfe __asm _emit 0x0b  ; cmp esi, 0xb
    __asm _emit 0x75 __asm _emit 0xea  ; jne 0x10010ba0
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x2c  ; mov esi, dword ptr [esp + 0x2c]
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov al, byte ptr [esp + 0x10]
    __asm _emit 0x3c __asm _emit 0xff  ; cmp al, 0xff
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x74 __asm _emit 0x03  ; je 0x10010bc6
    __asm _emit 0x88 __asm _emit 0x47 __asm _emit 0x19  ; mov byte ptr [edi + 0x19], al
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6e66e29241
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x10010beb
    __asm _emit 0x8b __asm _emit 0x7f __asm _emit 0x04  ; mov edi, dword ptr [edi + 4]
    __asm _emit 0x3b __asm _emit 0xfb  ; cmp edi, ebx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10010beb
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_8dfe93fdfb
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x16c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x164]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x164
    __asm _emit 0xc3  ; ret 
}

// 0x00010c20
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1130eb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_cd0a34bbf4();
#pragma comment(linker, "/alternatename:_asm_f_cd0a34bbf4=?Kill@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrWorldPlayerDeath(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1130eb + 11  ; 68eb301110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x22  ; je 0x10010cb0
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov ax, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x77 __asm _emit 0x17  ; ja 0x10010cb0
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x86 __asm _emit 0x26  ; mov esi, dword ptr [esi + eax*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x10010cb0
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10010cb0
    __asm call asm_f_cd0a34bbf4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00010ce0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11310b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c6a247bad8();
#pragma comment(linker, "/alternatename:_asm_f_c6a247bad8=?Remove@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrWorldPlayerRemove(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11310b + 11  ; 680b311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 4], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x74 __asm _emit 0x31  ; je 0x10010d88
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x77 __asm _emit 0x19  ; ja 0x10010d88
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd1  ; movzx edx, cx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x90 __asm _emit 0x26  ; mov eax, dword ptr [eax + edx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10010d88
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x10010d88
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_c6a247bad8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00010dc0
extern "C" void asm_g_11312b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_dbe60dacdf[];
#pragma comment(linker, "/alternatename:_asm_d_dbe60dacdf=?g_clientSkipGameFrame@@3KA") // @0x102aca68
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0c7a3c0f04();
#pragma comment(linker, "/alternatename:_asm_f_0c7a3c0f04=?GetVehicle@CPed@@QAEPAXXZ")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_204eb565d7();
#pragma comment(linker, "/alternatename:_asm_f_204eb565d7=?OnExitVehicle@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_3a799adb7b();
#pragma comment(linker, "/alternatename:_asm_f_3a799adb7b=?DetachTrailer@CVehicle@@QAEXXZ")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_7aa383836a();
#pragma comment(linker, "/alternatename:_asm_f_7aa383836a=?Get@CVehiclePool@@QAEPAVCVehicle@@G@Z")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_a3a871de4d();
#pragma comment(linker, "/alternatename:_asm_f_a3a871de4d=?ClearSurfingState@CLocalPlayer@@QAEXXZ")
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_b74305a7b2();
#pragma comment(linker, "/alternatename:_asm_f_b74305a7b2=?Delete@CVehiclePool@@QAEHG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_dddbd941b9();
#pragma comment(linker, "/alternatename:_asm_f_dddbd941b9=?SetTrailer@CVehicle@@QAEXPAV1@@Z")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee2c226242();
#pragma comment(linker, "/alternatename:_asm_f_ee2c226242=?WarpFromVehicle@CPed@@QAEXMMM@Z")
__declspec(naked) void ScrWorldVehicleRemove(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11312b + 11  ; 682b311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x5c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x15c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x16c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0x6a __asm _emit 0x0c  ; mov ebp, dword ptr [edx + 0xc]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x56  ; push esi
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x56  ; push esi
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x3b __asm _emit 0xee  ; cmp ebp, esi
    __asm _emit 0x89 __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x16c], esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm _emit 0x75 __asm _emit 0x27  ; jne 0x10010e46
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x16c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x15c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x168
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x73 __asm _emit 0x19  ; jae 0x10010e77
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x39 __asm _emit 0xb4 __asm _emit 0x85 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ebp + eax*4 + 0x3074], esi
    __asm _emit 0x74 __asm _emit 0x0d  ; je 0x10010e77
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x85 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + eax*4 + 0x1134]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ecx
    __asm _emit 0xeb __asm _emit 0x04  ; jmp 0x10010e7b
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], esi
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x58 __asm _emit 0x08  ; mov ebx, dword ptr [eax + 8]
    __asm _emit 0x39 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; cmp dword ptr [esp + 0x10], esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xce __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10011063
    __asm _emit 0x3b __asm _emit 0xde  ; cmp ebx, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xc6 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10011063
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7b __asm _emit 0x1e  ; mov edi, dword ptr [ebx + 0x1e]
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x63  ; je 0x10010f1a
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_0c7a3c0f04
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; cmp ax, word ptr [esp + 0x10]
    __asm _emit 0x75 __asm _emit 0x42  ; jne 0x10010f1a
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x50  ; mov edx, dword ptr [esp + 0x50]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov eax, dword ptr [esp + 0x4c]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; mov ecx, dword ptr [esp + 0x48]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_ee2c226242
    __asm mov dword ptr [asm_d_dbe60dacdf], 1  ; c70568ca2a1001000000
    __asm _emit 0x3b __asm _emit 0xfe  ; cmp edi, esi
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x10010f3b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0xb7 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [edi + 0x2de]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_7aa383836a
    __asm _emit 0x3b __asm _emit 0xf0  ; cmp esi, eax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10010f3b
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_a3a871de4d
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x8d __asm _emit 0x73 __asm _emit 0x26  ; lea esi, [ebx + 0x26]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xec __asm _emit 0x03  ; cmp di, 0x3ec
    __asm _emit 0x73 __asm _emit 0x33  ; jae 0x10010f7a
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xb0 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + 0xfb0]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x29  ; je 0x10010f7a
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10010f5c
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10010f5e
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x04  ; mov eax, dword ptr [ecx + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x10010f7a
    __asm _emit 0x8a __asm _emit 0x41 __asm _emit 0x1a  ; mov al, byte ptr [ecx + 0x1a]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10010f7a
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x39 __asm _emit 0x41 __asm _emit 0x08  ; cmp dword ptr [ecx + 8], eax
    __asm _emit 0x75 __asm _emit 0x05  ; jne 0x10010f7a
    __asm call asm_f_204eb565d7
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xec __asm _emit 0x03  ; cmp di, 0x3ec
    __asm _emit 0x75 __asm _emit 0xc0  ; jne 0x10010f45
    __asm _emit 0xbf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 1
    __asm _emit 0x8d __asm _emit 0xb5 __asm _emit 0x78 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [ebp + 0x3078]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xd0 __asm _emit 0x07  ; cmp di, 0x7d0
    __asm _emit 0x73 __asm _emit 0x4d  ; jae 0x10010fe4
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x47  ; je 0x10010fe4
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x10  ; cmp di, word ptr [esp + 0x10]
    __asm _emit 0x74 __asm _emit 0x40  ; je 0x10010fe4
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10010fb0
    __asm _emit 0x8b __asm _emit 0x86 __asm _emit 0xc0 __asm _emit 0xe0 __asm _emit 0xff __asm _emit 0xff  ; mov eax, dword ptr [esi - 0x1f40]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10010fb2
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x39 __asm _emit 0x50 __asm _emit 0x48  ; cmp dword ptr [eax + 0x48], edx
    __asm _emit 0x75 __asm _emit 0x29  ; jne 0x10010fe4
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10010fc7
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xc0 __asm _emit 0xe0 __asm _emit 0xff __asm _emit 0xff  ; mov ecx, dword ptr [esi - 0x1f40]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10010fc9
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm call asm_f_3a799adb7b
    __asm _emit 0x83 __asm _emit 0x3e __asm _emit 0x00  ; cmp dword ptr [esi], 0
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10010fdb
    __asm _emit 0x8b __asm _emit 0x8e __asm _emit 0xc0 __asm _emit 0xe0 __asm _emit 0xff __asm _emit 0xff  ; mov ecx, dword ptr [esi - 0x1f40]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10010fdd
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_dddbd941b9
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xd0 __asm _emit 0x07  ; cmp di, 0x7d0
    __asm _emit 0x75 __asm _emit 0xa6  ; jne 0x10010f95
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x73 __asm _emit 0x17  ; jae 0x10011011
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x85 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebp + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10011011
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x85 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ebp + eax*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10011013
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b74305a7b2
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x19 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x219
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10011038
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x1a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x21a
    __asm _emit 0x75 __asm _emit 0x2b  ; jne 0x10011063
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x41  ; inc ecx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b74305a7b2
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xc2 __asm _emit 0x02  ; add edx, 2
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b74305a7b2
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x03  ; add eax, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_b74305a7b2
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x170], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x168]
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x168
    __asm _emit 0xc3  ; ret 
}

// 0x00011090
extern "C" void asm_g_11314b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_445cb2f11d();
#pragma comment(linker, "/alternatename:_asm_f_445cb2f11d=?UpdateDamage@CVehicle@@QAEXKKE@Z")
extern "C" void asm_f_70588e6cb3();
#pragma comment(linker, "/alternatename:_asm_f_70588e6cb3=?SetTires@CVehicle@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void DamageVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11314b + 11  ; 684b311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x128
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x138]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x13c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x73 __asm _emit 0x3d  ; jae 0x1001118a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x2f  ; je 0x1001118a
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x22  ; je 0x10011189
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_445cb2f11d
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_70588e6cb3
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

struct VehicleParamsEx
{
    BYTE engine, lights, alarm, doors, bonnet, boot, objective, siren;
    BYTE doorOpen[4];
    BYTE window0 : 8;
    BYTE window1 : 8;
    BYTE window2 : 8;
    BYTE window3 : 8;
};

// 0x000111c0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11316b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_0e1320411e();
#pragma comment(linker, "/alternatename:_asm_f_0e1320411e=?CallBackend6a6ae0@CVehicle@@QAEXKKK@Z")
extern "C" void asm_f_158c40a86c();
#pragma comment(linker, "/alternatename:_asm_f_158c40a86c=?EnableSiren@CVehicle@@QAEXH@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_41fd24b9c3();
#pragma comment(linker, "/alternatename:_asm_f_41fd24b9c3=?SetWindowOpenFlag@CVehicle@@QAEXE@Z")
extern "C" void asm_f_47b4374b22();
#pragma comment(linker, "/alternatename:_asm_f_47b4374b22=?SetField54@CVehicle@@QAEXK@Z")
extern "C" void asm_f_61b48ee06a();
#pragma comment(linker, "/alternatename:_asm_f_61b48ee06a=?ClearWindowOpenFlag@CVehicle@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_cedeb1b833();
#pragma comment(linker, "/alternatename:_asm_f_cedeb1b833=?SetField50@CVehicle@@QAEXK@Z")
extern "C" void asm_f_da41d222f9();
#pragma comment(linker, "/alternatename:_asm_f_da41d222f9=?SetBackendWord45c@CVehicle@@QAEXG@Z")
extern "C" void asm_f_eab0f1ed87();
#pragma comment(linker, "/alternatename:_asm_f_eab0f1ed87=?Lock@CVehicle@@QAEXH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleParamsEx(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11316b + 11  ; 686b311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x128
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x138]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x0c  ; mov eax, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x4d __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10011470
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_1fc908ae3b
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov ax, word ptr [esp + 0x10]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x0c  ; mov ecx, dword ptr [edx + 0xc]
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x0d __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1001146c
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x81 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xfb __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001146c
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x81 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [ecx + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xea __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001146b
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x1001128d
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x10011293
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x1001129a
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_cedeb1b833
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x05  ; mov al, byte ptr [esp + 5]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100112a6
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100112ac
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x100112b3
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_47b4374b22
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07  ; mov al, byte ptr [esp + 7]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100112bf
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100112c5
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x100112cc
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_eab0f1ed87
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0a  ; mov al, byte ptr [esp + 0xa]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x05  ; jne 0x100112d9
    __asm _emit 0x88 __asm _emit 0x46 __asm _emit 0x64  ; mov byte ptr [esi + 0x64], al
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x100112e0
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x03  ; jne 0x100112e0
    __asm _emit 0x88 __asm _emit 0x46 __asm _emit 0x64  ; mov byte ptr [esi + 0x64], al
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x09  ; mov al, byte ptr [esp + 9]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100112ec
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x100112f5
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x10011300
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x11  ; push 0x11
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm call asm_f_0e1320411e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov al, byte ptr [esp + 8]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x1001130c
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x10011315
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x10011320
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_0e1320411e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; mov al, byte ptr [esp + 6]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x0d  ; jne 0x10011335
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_158c40a86c
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x12  ; jmp 0x10011347
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x15  ; jne 0x1001134e
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_158c40a86c
    __asm _emit 0x68 __asm _emit 0x20 __asm _emit 0x4e __asm _emit 0x00 __asm _emit 0x00  ; push 0x4e20
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_da41d222f9
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; mov al, byte ptr [esp + 0xb]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x1001135a
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x10011360
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x10011367
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_158c40a86c
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov al, byte ptr [esp + 0xc]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x10011373
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x1001137c
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x10011387
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm call asm_f_0e1320411e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0d  ; mov al, byte ptr [esp + 0xd]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x10011393
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x1001139c
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x100113a7
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm call asm_f_0e1320411e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0e  ; mov al, byte ptr [esp + 0xe]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100113b3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x100113bc
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x100113c7
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x0b  ; push 0xb
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x04  ; push 4
    __asm call asm_f_0e1320411e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x04  ; jne 0x100113d3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x100113dc
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x10  ; jne 0x100113e7
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x80 __asm _emit 0x3f  ; push 0x3f800000
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x6a __asm _emit 0x05  ; push 5
    __asm call asm_f_0e1320411e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x100113fa
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_41fd24b9c3
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x10011407
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x0d  ; jne 0x1001140b
    __asm _emit 0x6a __asm _emit 0x0a  ; push 0xa
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_61b48ee06a
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x84 __asm _emit 0xe4  ; test ah, ah
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x1001141a
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_41fd24b9c3
    __asm _emit 0xeb __asm _emit 0x0e  ; jmp 0x10011428
    __asm _emit 0x80 __asm _emit 0xfc __asm _emit 0x01  ; cmp ah, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x10011428
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_61b48ee06a
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x12  ; mov ax, word ptr [esp + 0x12]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x1001143c
    __asm _emit 0x6a __asm _emit 0x0b  ; push 0xb
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_41fd24b9c3
    __asm _emit 0xeb __asm _emit 0x0d  ; jmp 0x10011449
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x0e  ; jne 0x1001144e
    __asm _emit 0x6a __asm _emit 0x0b  ; push 0xb
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_61b48ee06a
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x12  ; mov ax, word ptr [esp + 0x12]
    __asm _emit 0x84 __asm _emit 0xe4  ; test ah, ah
    __asm _emit 0x75 __asm _emit 0x0b  ; jne 0x1001145d
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_41fd24b9c3
    __asm _emit 0xeb __asm _emit 0x0e  ; jmp 0x1001146b
    __asm _emit 0x80 __asm _emit 0xfc __asm _emit 0x01  ; cmp ah, 1
    __asm _emit 0x75 __asm _emit 0x09  ; jne 0x1001146b
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_61b48ee06a
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

// 0x000114a0
extern "C" char asm_d_201ef9e208[];
#pragma comment(linker, "/alternatename:_asm_d_201ef9e208=?g_vehicleMarkerDistance@@3MB") // @0x1011812c
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11318b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d48a3448c0();
#pragma comment(linker, "/alternatename:_asm_f_d48a3448c0=?EnterVehicle@CRemotePlayer@@QAEXGH@Z")
extern "C" void asm_f_dc4a498058();
#pragma comment(linker, "/alternatename:_asm_f_dc4a498058=?GetDistanceToLocalPlayer@CRemotePlayer@@QAEMXZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void EnterVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11318b + 11  ; 688b311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x120
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x130]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13 __asm _emit 0x00  ; mov byte ptr [esp + 0x13], 0
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0f  ; lea edx, [esp + 0xf]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07  ; mov al, byte ptr [esp + 7]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001153c
    __asm _emit 0xbf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov cx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x77 __asm _emit 0x35  ; ja 0x1001158b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd1  ; movzx edx, cx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x90 __asm _emit 0x26  ; mov eax, dword ptr [eax + edx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2a  ; je 0x1001158b
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x08  ; mov esi, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x21  ; je 0x1001158a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dc4a498058
    __asm fcomp dword ptr [asm_d_201ef9e208]  ; d81d2c811110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x0d  ; jp 0x1001158a
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_d48a3448c0
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x000115c0
extern "C" char asm_d_201ef9e208[];
#pragma comment(linker, "/alternatename:_asm_d_201ef9e208=?g_vehicleMarkerDistance@@3MB") // @0x1011812c
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1131ab();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_39a740351e();
#pragma comment(linker, "/alternatename:_asm_f_39a740351e=?ExitVehicle@CRemotePlayer@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_dc4a498058();
#pragma comment(linker, "/alternatename:_asm_f_dc4a498058=?GetDistanceToLocalPlayer@CRemotePlayer@@QAEMXZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ExitVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1131ab + 11  ; 68ab311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x12c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x10], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x77 __asm _emit 0x2f  ; ja 0x1001167e
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x88 __asm _emit 0x26  ; mov eax, dword ptr [eax + ecx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x1001167e
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x08  ; mov esi, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x1001167d
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dc4a498058
    __asm fcomp dword ptr [asm_d_201ef9e208]  ; d81d2c811110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x05  ; test ah, 5
    __asm _emit 0x7a __asm _emit 0x07  ; jp 0x1001167d
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_39a740351e
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x000116b0
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" void asm_g_1131cb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_5888478093();
#pragma comment(linker, "/alternatename:_asm_f_5888478093=?EnterEditAttachedObject@CObjectEdit@@QAEXH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d0a4160562();
#pragma comment(linker, "/alternatename:_asm_f_d0a4160562=?Enable@CObjectSelection@@QAEXH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void EditAttachedObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1131cb + 11  ; 68cb311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x10011729
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x10011729
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_d0a4160562
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm call asm_f_5888478093
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00011770
extern "C" char asm_d_44a16ab2cd[];
#pragma comment(linker, "/alternatename:_asm_d_44a16ab2cd=?g_renderTextDrawSelection@@3PAVCTextDrawSelection@@A") // @0x102ac9f8
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" void asm_g_1131eb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" void asm_f_4f7701849c();
#pragma comment(linker, "/alternatename:_asm_f_4f7701849c=?EnterEditObject@CObjectEdit@@QAEXGH@Z")
extern "C" void asm_f_7547eda41e();
#pragma comment(linker, "/alternatename:_asm_f_7547eda41e=?Disable@CTextDrawSelection@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d0a4160562();
#pragma comment(linker, "/alternatename:_asm_f_d0a4160562=?Enable@CObjectSelection@@QAEXH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void EditObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1131eb + 11  ; 68eb311110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x12c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; lea eax, [esp + 3]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07 __asm _emit 0x00  ; mov byte ptr [esp + 7], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 8], 0xffff
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100117fc
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100117fc
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_d0a4160562
    __asm mov ecx, dword ptr [asm_d_44a16ab2cd]  ; 8b0df8c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x10011810
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10011810
    __asm call asm_f_7547eda41e
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10011827
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x52  ; push edx
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x1001182e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4f7701849c
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00011860
extern "C" char asm_d_21b1829ae2[];
#pragma comment(linker, "/alternatename:_asm_d_21b1829ae2=?g_rpcClientCheck@@3HB") // @0x10117f1c
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11320b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
__declspec(naked) void SendClientCheckResponse(BYTE type, DWORD argument, BYTE result)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11320b + 11  ; 680b321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8a __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [esp + 0x12c]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov byte ptr [esp + 0xc], al
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [esp + 0x130]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8a __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov cl, byte ptr [esp + 0x134]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov byte ptr [esp + 8], cl
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_6712370bef
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x2c  ; mov ecx, dword ptr [eax + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x09  ; push 9
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_21b1829ae2  ; 681c7f1110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00011930
extern "C" void asm_g_11322b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_9fd2372356[];
#pragma comment(linker, "/alternatename:_asm_d_9fd2372356=?g_clientModule@@3PAUHINSTANCE__@@A") // @0x102ac9c8
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0099a2fd98();
#pragma comment(linker, "/alternatename:_asm_f_0099a2fd98=?ReleaseModel@CGame@@QAEXHE@Z")
extern "C" void asm_f_1219fb49fa();
#pragma comment(linker, "/alternatename:_asm_f_1219fb49fa=?IsModelAvailable@CGame@@QAEHH@Z")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_5ac7add5fe();
#pragma comment(linker, "/alternatename:_asm_f_5ac7add5fe=?IsPassenger@CPed@@QAEHXZ")
extern "C" void asm_f_6b172fa3c2();
#pragma comment(linker, "/alternatename:_asm_f_6b172fa3c2=?RequestModel@CGame@@QAEXHH@Z")
extern "C" void asm_f_6ebb96d3a3();
#pragma comment(linker, "/alternatename:_asm_f_6ebb96d3a3=?GameHasModelInfo@@YGHH@Z")
extern "C" void asm_f_81cac3ab16();
#pragma comment(linker, "/alternatename:_asm_f_81cac3ab16=?LoadRequestedModels@CGame@@QAEXXZ")
extern "C" void asm_f_88ae425f85();
#pragma comment(linker, "/alternatename:_asm_f_88ae425f85=?ClientCheckChecksum@@YAEPBXG@Z")
extern "C" void asm_f_96e7b22a13();
#pragma comment(linker, "/alternatename:_asm_f_96e7b22a13=?GameGetModelInfo@@YGPAXH@Z")
extern "C" void asm_f_9ed1bc72ef();
#pragma comment(linker, "/alternatename:_asm_f_9ed1bc72ef=?GameGetModelCollision@@YGPAXH@Z")
extern "C" void asm_f_a045c9b37d();
#pragma comment(linker, "/alternatename:_asm_f_a045c9b37d=?GameGetModelReferenceCount@@YGGH@Z")
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_b62c53ba44();
#pragma comment(linker, "/alternatename:_asm_f_b62c53ba44=?GetTime@RakNet@@YAIXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d118817984();
#pragma comment(linker, "/alternatename:_asm_f_d118817984=?SendClientCheckResponse@@YAXEKE@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ClientCheck(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11322b + 11  ; 682b321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x128
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x138]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; lea eax, [esp + 0x17]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1b  ; mov byte ptr [esp + 0x1b], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x17  ; mov byte ptr [esp + 0x17], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov ecx, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x00 __asm _emit 0x01  ; cmp cx, 0x100
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x10011aea
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0x00 __asm _emit 0x01  ; cmp dx, 0x100
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0xf9 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x10011aea
    __asm _emit 0x66 __asm _emit 0x83 __asm _emit 0xfa __asm _emit 0x02  ; cmp dx, 2
    __asm _emit 0x0f __asm _emit 0x82 __asm _emit 0xef __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jb 0x10011aea
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x3c __asm _emit 0x46  ; cmp al, 0x46
    __asm _emit 0x75 __asm _emit 0x46  ; jne 0x10011a49
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_6ebb96d3a3
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x10011a38
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_96e7b22a13
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x10011a38
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; movzx edx, word ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_88ae425f85
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; mov byte ptr [esp + 0xb], al
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; mov eax, dword ptr [esp + 0xb]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x46  ; push 0x46
    __asm _emit 0xe9 __asm _emit 0x99 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10011ae2
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc3 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10011b14
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x76  ; je 0x10011ad6
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x10011ab5
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_5ac7add5fe
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x29  ; jne 0x10011ab5
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0x90 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + 0x2a4]
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0x8c __asm _emit 0x05 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x58c]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x2f  ; je 0x10011ad6
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x40  ; mov eax, dword ptr [eax + 0x40]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], eax
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b __asm _emit 0x02  ; mov byte ptr [esp + 0xb], 2
    __asm _emit 0xeb __asm _emit 0x21  ; jmp 0x10011ad6
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x2a4]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x10011ad6
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x40  ; mov ecx, dword ptr [eax + 0x40]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], ecx
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b __asm _emit 0x01  ; mov byte ptr [esp + 0xb], 1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0b  ; mov edx, dword ptr [esp + 0xb]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm call asm_f_d118817984
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x134], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x3c __asm _emit 0x47  ; cmp al, 0x47
    __asm _emit 0x56  ; push esi
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x1f __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x10011c3c
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_6ebb96d3a3
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xce __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10011bfd
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x5d  ; jne 0x10011ba2
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6b172fa3c2
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_81cac3ab16
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x2c  ; jne 0x10011ba2
    __asm _emit 0x57  ; push edi
    __asm mov edi, dword ptr [Sleep]  ; 8b3d68721110
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xe8 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; cmp esi, 0x3e8
    __asm _emit 0x7f __asm _emit 0x18  ; jg 0x10011ba1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xff __asm _emit 0xd7  ; call edi
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0xdf  ; je 0x10011b80
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x50  ; push eax
    __asm call asm_f_1219fb49fa
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x47  ; je 0x10011bfd
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_9ed1bc72ef
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x10011bdd
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; movzx ecx, word ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_88ae425f85
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov byte ptr [esp + 0xf], al
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_a045c9b37d
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm _emit 0x75 __asm _emit 0x11  ; jne 0x10011bfd
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_0099a2fd98
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; mov ecx, dword ptr [esp + 0xf]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x47  ; push 0x47
    __asm call asm_f_d118817984
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x138], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x3c __asm _emit 0x05  ; cmp al, 5
    __asm _emit 0x75 __asm _emit 0x35  ; jne 0x10011c75
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x08  ; mov esi, dword ptr [esp + 8]
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x40 __asm _emit 0x00  ; cmp esi, 0x400000
    __asm _emit 0x72 __asm _emit 0xc5  ; jb 0x10011c11
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x00 __asm _emit 0x6e __asm _emit 0x85 __asm _emit 0x00  ; cmp esi, 0x856e00
    __asm _emit 0x77 __asm _emit 0xbd  ; ja 0x10011c11
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x10011c6b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc1  ; movzx eax, cx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x03 __asm _emit 0xc6  ; add eax, esi
    __asm _emit 0x50  ; push eax
    __asm call asm_f_88ae425f85
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov byte ptr [esp + 0xf], al
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; mov ecx, dword ptr [esp + 0xf]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x6a __asm _emit 0x05  ; push 5
    __asm _emit 0xeb __asm _emit 0x94  ; jmp 0x10011c09
    __asm _emit 0x3c __asm _emit 0x45  ; cmp al, 0x45
    __asm _emit 0x75 __asm _emit 0x37  ; jne 0x10011cb0
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x08  ; mov esi, dword ptr [esp + 8]
    __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x00 __asm _emit 0x35 __asm _emit 0x0c __asm _emit 0x00  ; cmp esi, 0xc3500
    __asm _emit 0x77 __asm _emit 0x8c  ; ja 0x10011c11
    __asm mov eax, dword ptr [asm_d_9fd2372356]  ; a1c8c92a10
    __asm _emit 0x03 __asm _emit 0xc6  ; add eax, esi
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x10011ca3
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_88ae425f85
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov byte ptr [esp + 0xf], al
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0f  ; mov edx, dword ptr [esp + 0xf]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x6a __asm _emit 0x45  ; push 0x45
    __asm _emit 0xe9 __asm _emit 0x59 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jmp 0x10011c09
    __asm _emit 0x3c __asm _emit 0x48  ; cmp al, 0x48
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x59 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jne 0x10011c11
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_b62c53ba44
    __asm _emit 0x50  ; push eax
    __asm _emit 0x6a __asm _emit 0x48  ; push 0x48
    __asm _emit 0xe9 __asm _emit 0x43 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jmp 0x10011c09
}

// 0x00011cd0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11324b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bc47332724();
#pragma comment(linker, "/alternatename:_asm_f_bc47332724=?Delete@CActorPool@@QAEHG@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDestroyActor(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11324b + 11  ; 684b321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x04  ; mov esi, dword ptr [ecx + 4]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x10011d4e
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_bc47332724
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00011d80
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" void asm_g_113279();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_16f0e29138();
#pragma comment(linker, "/alternatename:_asm_f_16f0e29138=?Initialize@CCustomModels@@QAEXXZ")
extern "C" void asm_f_1a151cab1b();
#pragma comment(linker, "/alternatename:_asm_f_1a151cab1b=?SetExpectedRecordCount@CCustomModels@@QAEXK@Z")
extern "C" void asm_f_25284be4c4();
#pragma comment(linker, "/alternatename:_asm_f_25284be4c4=?AddRecord@CCustomModels@@QAEKKPBUCustomModelRecord@@@Z")
extern "C" void asm_f_55e31c7d2e();
#pragma comment(linker, "/alternatename:_asm_f_55e31c7d2e=??0CCustomModels@@QAE@XZ")
extern "C" void asm_f_75d0f219b4();
#pragma comment(linker, "/alternatename:_asm_f_75d0f219b4=??2@YAPAXI@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCustomModelRecord(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113279 + 25  ; 6879321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x80 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x180
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x190]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x17 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x17
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; lea edi, [esp + 0x14]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x66 __asm _emit 0xab  ; stosw word ptr es:[edi], ax
    __asm cmp dword ptr [asm_d_297d7cae8b], ebx  ; 391d28ca2a10
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x190], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], ebx
    __asm _emit 0x75 __asm _emit 0x47  ; jne 0x10011e31
    __asm _emit 0x68 __asm _emit 0x6d __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; push 0x206d
    __asm call asm_f_75d0f219b4
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01  ; mov byte ptr [esp + 0x190], 1
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10011e10
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_55e31c7d2e
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10011e12
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x88 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + 0x190], bl
    __asm mov dword ptr [asm_d_297d7cae8b], eax  ; a328ca2a10
    __asm call asm_f_16f0e29138
    __asm cmp dword ptr [asm_d_297d7cae8b], ebx  ; 391d28ca2a10
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x21 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10011f52
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x23  ; lea edx, [esp + 0x23]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; lea edx, [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x62  ; lea eax, [esp + 0x62]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x66  ; lea ecx, [esp + 0x66]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x6a  ; lea edx, [esp + 0x6a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x6e  ; lea eax, [esp + 0x6e]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x72  ; lea ecx, [esp + 0x72]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x73  ; lea edx, [esp + 0x73]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x80]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm call asm_f_25284be4c4
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_1a151cab1b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x190], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x188]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x8c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x18c
    __asm _emit 0xc3  ; ret 
}

// 0x00011f80
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" void asm_g_11329b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_12d49f72a0();
#pragma comment(linker, "/alternatename:_asm_f_12d49f72a0=?AbortDownload@CCustomModels@@QAEXPAUCustomModelDownload@@HPBD@Z")
extern "C" void asm_f_1821dda560();
#pragma comment(linker, "/alternatename:_asm_f_1821dda560=?BeginDirectDownload@CCustomModels@@QAEHEK@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_3c7440a6ef();
#pragma comment(linker, "/alternatename:_asm_f_3c7440a6ef=?FinishDownload@CCustomModels@@QAEXPAUCustomModelDownload@@@Z")
extern "C" void asm_f_765afc70cb();
#pragma comment(linker, "/alternatename:_asm_f_765afc70cb=__chkstk")
extern "C" void asm_f_882ce1997d();
#pragma comment(linker, "/alternatename:_asm_f_882ce1997d=?ResumeReadyWorker@CCustomModels@@QAEXXZ")
extern "C" void asm_f_931645c395();
#pragma comment(linker, "/alternatename:_asm_f_931645c395=?ProcessCompressedChunk@CCustomModels@@QAEXEKPBXK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cb31d7e9a5();
#pragma comment(linker, "/alternatename:_asm_f_cb31d7e9a5=?BeginUrlDownload@CCustomModels@@QAEXEKPBD@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCustomModelDownload(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11329b + 11  ; 689b321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x51  ; push ecx
    __asm _emit 0xb8 __asm _emit 0x38 __asm _emit 0x12 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, 0x1238
    __asm call asm_f_765afc70cb
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x138]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13  ; lea eax, [esp + 0x13]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x12 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1258], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x17  ; mov byte ptr [esp + 0x17], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x24  ; mov byte ptr [esp + 0x24], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x16  ; mov byte ptr [esp + 0x16], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov byte ptr [esp + 0x1c], bl
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; mov al, byte ptr [esp + 0xb]
    __asm _emit 0x3a __asm _emit 0xc3  ; cmp al, bl
    __asm _emit 0x75 __asm _emit 0x22  ; jne 0x10012038
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm call asm_f_882ce1997d
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x68 __asm _emit 0x71 __asm _emit 0x17 __asm _emit 0x00 __asm _emit 0x00  ; push 0x1771
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_12d49f72a0
    __asm _emit 0xe9 __asm _emit 0x5a __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10012192
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x75 __asm _emit 0x11  ; jne 0x1001204d
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x53  ; push ebx
    __asm call asm_f_3c7440a6ef
    __asm _emit 0xe9 __asm _emit 0x45 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10012192
    __asm _emit 0x3c __asm _emit 0x06  ; cmp al, 6
    __asm _emit 0x75 __asm _emit 0x7a  ; jne 0x100120cb
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x12  ; lea eax, [esp + 0x12]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0a  ; movzx ecx, byte ptr [esp + 0xa]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x13c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm call asm_f_882ce1997d
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov ecx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x138]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_cb31d7e9a5
    __asm _emit 0xe9 __asm _emit 0xc7 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x10012192
    __asm _emit 0x3c __asm _emit 0x05  ; cmp al, 5
    __asm _emit 0x75 __asm _emit 0x46  ; jne 0x10012115
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm call asm_f_882ce1997d
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_1821dda560
    __asm _emit 0xeb __asm _emit 0x7d  ; jmp 0x10012192
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x79  ; jne 0x10012192
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x7c __asm _emit 0x3b  ; jl 0x10012192
    __asm _emit 0x3d __asm _emit 0x00 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1000
    __asm _emit 0x7f __asm _emit 0x34  ; jg 0x10012192
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x244]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x244]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x52  ; push edx
    __asm call asm_f_931645c395
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x12 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x12 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1244]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x000121c0
extern "C" void asm_g_1132bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_1cdc0ab7c5();
#pragma comment(linker, "/alternatename:_asm_f_1cdc0ab7c5=?AddChatMessage@CChat@@QAEXPBDKPAD@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_a6cc902fd7();
#pragma comment(linker, "/alternatename:_asm_f_a6cc902fd7=?Chat@CRemotePlayer@@QAEXPAD@Z")
extern "C" void asm_f_b806425d22();
#pragma comment(linker, "/alternatename:_asm_f_b806425d22=?GetColorAsARGB@CLocalPlayer@@QAEKXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void Chat(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1132bb + 11  ; 68bb321110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x224
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x83 __asm _emit 0xb8 __asm _emit 0xcd __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05  ; cmp dword ptr [eax + 0x3cd], 5
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x234], 0
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100122e7
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x12c]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x13  ; lea edx, [esp + 0x13]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; movzx eax, byte ptr [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x12c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0b  ; movzx edx, byte ptr [esp + 0xb]
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x14 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + edx + 0x128], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x08  ; mov cx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov dx, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xd1  ; cmp dx, cx
    __asm _emit 0x75 __asm _emit 0x2d  ; jne 0x100122bf
    __asm _emit 0x83 __asm _emit 0x78 __asm _emit 0x1a __asm _emit 0x10  ; cmp dword ptr [eax + 0x1a], 0x10
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x1e  ; mov ecx, dword ptr [eax + 0x1e]
    __asm _emit 0x72 __asm _emit 0x05  ; jb 0x100122a0
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x06  ; mov esi, dword ptr [eax + 6]
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x100122a3
    __asm _emit 0x8d __asm _emit 0x70 __asm _emit 0x06  ; lea esi, [eax + 6]
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x128]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_b806425d22
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x50  ; push eax
    __asm _emit 0x56  ; push esi
    __asm call asm_f_1cdc0ab7c5
    __asm _emit 0xeb __asm _emit 0x28  ; jmp 0x100122e7
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0xec __asm _emit 0x03  ; cmp dx, 0x3ec
    __asm _emit 0x77 __asm _emit 0x21  ; ja 0x100122e7
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xca  ; movzx ecx, dx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x88 __asm _emit 0x26  ; mov eax, dword ptr [eax + ecx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x16  ; je 0x100122e7
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x100122e7
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x128]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_a6cc902fd7
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x234], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x22c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x00012310
void RegisterRPCs(RakClientInterface* client)
{
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSkillLevel), ScrSetPlayerSkillLevel);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreate3DTextLabel), ScrCreate3DTextLabel);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroy3DTextLabel), ScrDestroy3DTextLabel);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrChatBubble), ScrChatBubble);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowDialog), ScrShowDialog);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetCheckpoint), ScrSetCheckpoint);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableCheckpoint), ScrDisableCheckpoint);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetRaceCheckpoint), ScrSetRaceCheckpoint);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableRaceCheckpoint), ScrDisableRaceCheckpoint);
    client->RegisterAsRemoteProcedureCall((int*)"\x9b", UpdateScoresPingsIps);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcSrvNetStats), SrvNetStats);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGamemodeRestart), ScrGamemodeRestart);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcConnectionRejected), ConnectionRejected);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClientMessage), ScrClientMessage);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetWorldTime), ScrSetWorldTime);
    client->RegisterAsRemoteProcedureCall((int*)"_", ScrCreatePickup);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyPickup), ScrDestroyPickup);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyWeaponPickup), ScrDestroyWeaponPickup);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_scmEventRpcId), ScmEvent);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetWeather), ScrSetWeather);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerTime), ScrSetPlayerTime);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrToggleClock), ScrToggleClock);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetIngameTimer), ScrSetIngameTimer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerAdd), ScrWorldPlayerAdd);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerDeath), ScrWorldPlayerDeath);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldPlayerRemove), ScrWorldPlayerRemove);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldVehicleAdd), ScrWorldVehicleAdd);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrWorldVehicleRemove), ScrWorldVehicleRemove);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcDamageVehicle), DamageVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleParamsEx), ScrSetVehicleParamsEx);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_localEnterVehicleRpc), EnterVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_localExitVehicleRpc), ExitVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrServerJoin), ScrServerJoin);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrServerQuit), ScrServerQuit);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitGame), ScrInitGame);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_localChatRpc), Chat);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_localRequestClassRpc), RequestClass);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_localSpawnRequestRpc), RequestSpawn);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_objectEditAttachedRpc), EditAttachedObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_objectEditRpc), EditObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_objectSelectionRpc), EnterEditObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCancelEdit), ScrCancelEdit);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrUpdateCameraTarget), ScrUpdateCameraTarget);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcClientCheck), ClientCheck);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateActor), ScrCreateActor);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyActor), ScrDestroyActor);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F10), ScrCustomModelRecord);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F0C), ScrCustomModelsReset);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F08), ScrCustomModelDownload);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown00117F04), ScrCustomModelsComplete);
}

// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
extern "C" void asm_f_4fd143b53a();
#pragma comment(linker, "/alternatename:_asm_f_4fd143b53a=??3@YAXPAX@Z")
// 00e450: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112ceb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112ceb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112ceb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112ceb[9] = {(const void*)0xffffffff, (const void*)asm_g_112ceb, (const void*)0x19930520, (const void*)0x1, asm_t_112ceb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00e500: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112d0b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112d0b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112d0b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112d0b[9] = {(const void*)0xffffffff, (const void*)asm_g_112d0b, (const void*)0x19930520, (const void*)0x1, asm_t_112d0b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00e740: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112d2b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112d2b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112d2b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112d2b[9] = {(const void*)0xffffffff, (const void*)asm_g_112d2b, (const void*)0x19930520, (const void*)0x1, asm_t_112d2b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00e800: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112d4b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112d4b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112d4b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112d4b[9] = {(const void*)0xffffffff, (const void*)asm_g_112d4b, (const void*)0x19930520, (const void*)0x1, asm_t_112d4b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00e940: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112d6b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112d6b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112d6b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112d6b[9] = {(const void*)0xffffffff, (const void*)asm_g_112d6b, (const void*)0x19930520, (const void*)0x1, asm_t_112d6b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00ea40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112d8b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112d8b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112d8b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112d8b[9] = {(const void*)0xffffffff, (const void*)asm_g_112d8b, (const void*)0x19930520, (const void*)0x1, asm_t_112d8b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00ead0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112dab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112dab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112dab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112dab[9] = {(const void*)0xffffffff, (const void*)asm_g_112dab, (const void*)0x19930520, (const void*)0x1, asm_t_112dab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00edc0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112dcb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112dcb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112dcb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112dcb[9] = {(const void*)0xffffffff, (const void*)asm_g_112dcb, (const void*)0x19930520, (const void*)0x1, asm_t_112dcb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00ee60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112deb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112deb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x228]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112deb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112deb[9] = {(const void*)0xffffffff, (const void*)asm_g_112deb, (const void*)0x19930520, (const void*)0x1, asm_t_112deb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00ef50: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112e0b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112e0b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112e0b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112e0b[9] = {(const void*)0xffffffff, (const void*)asm_g_112e0b, (const void*)0x19930520, (const void*)0x1, asm_t_112e0b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f010: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112e2b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112e2b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112e2b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112e2b[9] = {(const void*)0xffffffff, (const void*)asm_g_112e2b, (const void*)0x19930520, (const void*)0x1, asm_t_112e2b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f0b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112e4b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112e4b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112e4b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112e4b[9] = {(const void*)0xffffffff, (const void*)asm_g_112e4b, (const void*)0x19930520, (const void*)0x1, asm_t_112e4b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f150: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112e6b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112e6b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112e6b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112e6b[9] = {(const void*)0xffffffff, (const void*)asm_g_112e6b, (const void*)0x19930520, (const void*)0x1, asm_t_112e6b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f240: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112e8b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112e8b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112e8b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112e8b[9] = {(const void*)0xffffffff, (const void*)asm_g_112e8b, (const void*)0x19930520, (const void*)0x1, asm_t_112e8b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f2f0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112eab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112eab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112eab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112eab[9] = {(const void*)0xffffffff, (const void*)asm_g_112eab, (const void*)0x19930520, (const void*)0x1, asm_t_112eab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f3d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112ecb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112ecb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112ecb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112ecb[9] = {(const void*)0xffffffff, (const void*)asm_g_112ecb, (const void*)0x19930520, (const void*)0x1, asm_t_112ecb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f4b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112eeb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112eeb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112eeb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112eeb[9] = {(const void*)0xffffffff, (const void*)asm_g_112eeb, (const void*)0x19930520, (const void*)0x1, asm_t_112eeb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f5e0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112f0b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112f0b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd0 __asm _emit 0xf6 __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x930]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112f0b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112f0b[9] = {(const void*)0xffffffff, (const void*)asm_g_112f0b, (const void*)0x19930520, (const void*)0x1, asm_t_112f0b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f790: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112f2b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112f2b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112f2b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112f2b[9] = {(const void*)0xffffffff, (const void*)asm_g_112f2b, (const void*)0x19930520, (const void*)0x1, asm_t_112f2b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f850: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112f4b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112f4b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd0 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x230]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112f4b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112f4b[9] = {(const void*)0xffffffff, (const void*)asm_g_112f4b, (const void*)0x19930520, (const void*)0x1, asm_t_112f4b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00f9c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112f6b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112f6b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xb8 __asm _emit 0xeb __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x1448]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112f6b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112f6b[9] = {(const void*)0xffffffff, (const void*)asm_g_112f6b, (const void*)0x19930520, (const void*)0x1, asm_t_112f6b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00fbb0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112f8b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112f8b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x228]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112f8b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112f8b[9] = {(const void*)0xffffffff, (const void*)asm_g_112f8b, (const void*)0x19930520, (const void*)0x1, asm_t_112f8b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00fd40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112fab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112fab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112fab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112fab[9] = {(const void*)0xffffffff, (const void*)asm_g_112fab, (const void*)0x19930520, (const void*)0x1, asm_t_112fab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00fe00: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112fcb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112fcb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112fcb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112fcb[9] = {(const void*)0xffffffff, (const void*)asm_g_112fcb, (const void*)0x19930520, (const void*)0x1, asm_t_112fcb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00fea0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_112feb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_112feb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112feb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_112feb[9] = {(const void*)0xffffffff, (const void*)asm_g_112feb, (const void*)0x19930520, (const void*)0x1, asm_t_112feb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 00ff70: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11300b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11300b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11300b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11300b[9] = {(const void*)0xffffffff, (const void*)asm_g_11300b, (const void*)0x19930520, (const void*)0x1, asm_t_11300b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010040: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11302b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11302b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11302b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11302b[9] = {(const void*)0xffffffff, (const void*)asm_g_11302b, (const void*)0x19930520, (const void*)0x1, asm_t_11302b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010150: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11304b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11304b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11304b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11304b[9] = {(const void*)0xffffffff, (const void*)asm_g_11304b, (const void*)0x19930520, (const void*)0x1, asm_t_11304b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0102b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11306b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11306b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11306b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11306b[9] = {(const void*)0xffffffff, (const void*)asm_g_11306b, (const void*)0x19930520, (const void*)0x1, asm_t_11306b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010410: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11308b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11308b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11308b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11308b[9] = {(const void*)0xffffffff, (const void*)asm_g_11308b, (const void*)0x19930520, (const void*)0x1, asm_t_11308b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010530: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1130ab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1130ab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x1f4]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1130ab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1130ab[9] = {(const void*)0xffffffff, (const void*)asm_g_1130ab, (const void*)0x19930520, (const void*)0x1, asm_t_1130ab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0109d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1130cb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1130cb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1130cb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1130cb[9] = {(const void*)0xffffffff, (const void*)asm_g_1130cb, (const void*)0x19930520, (const void*)0x1, asm_t_1130cb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010c20: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1130eb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1130eb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1130eb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1130eb[9] = {(const void*)0xffffffff, (const void*)asm_g_1130eb, (const void*)0x19930520, (const void*)0x1, asm_t_1130eb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010ce0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11310b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11310b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11310b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11310b[9] = {(const void*)0xffffffff, (const void*)asm_g_11310b, (const void*)0x19930520, (const void*)0x1, asm_t_11310b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 010dc0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11312b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11312b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11312b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11312b[9] = {(const void*)0xffffffff, (const void*)asm_g_11312b, (const void*)0x19930520, (const void*)0x1, asm_t_11312b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011090: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11314b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11314b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11314b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11314b[9] = {(const void*)0xffffffff, (const void*)asm_g_11314b, (const void*)0x19930520, (const void*)0x1, asm_t_11314b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0111c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11316b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11316b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11316b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11316b[9] = {(const void*)0xffffffff, (const void*)asm_g_11316b, (const void*)0x19930520, (const void*)0x1, asm_t_11316b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0114a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11318b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11318b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11318b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11318b[9] = {(const void*)0xffffffff, (const void*)asm_g_11318b, (const void*)0x19930520, (const void*)0x1, asm_t_11318b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0115c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1131ab[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1131ab()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1131ab + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1131ab[9] = {(const void*)0xffffffff, (const void*)asm_g_1131ab, (const void*)0x19930520, (const void*)0x1, asm_t_1131ab, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0116b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1131cb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1131cb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1131cb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1131cb[9] = {(const void*)0xffffffff, (const void*)asm_g_1131cb, (const void*)0x19930520, (const void*)0x1, asm_t_1131cb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011770: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1131eb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1131eb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1131eb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1131eb[9] = {(const void*)0xffffffff, (const void*)asm_g_1131eb, (const void*)0x19930520, (const void*)0x1, asm_t_1131eb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011860: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11320b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11320b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11320b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11320b[9] = {(const void*)0xffffffff, (const void*)asm_g_11320b, (const void*)0x19930520, (const void*)0x1, asm_t_11320b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011930: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11322b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11322b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11322b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11322b[9] = {(const void*)0xffffffff, (const void*)asm_g_11322b, (const void*)0x19930520, (const void*)0x1, asm_t_11322b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011cd0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11324b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11324b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11324b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11324b[9] = {(const void*)0xffffffff, (const void*)asm_g_11324b, (const void*)0x19930520, (const void*)0x1, asm_t_11324b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011d80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113279[11];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113279()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x85 __asm _emit 0x7c __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; mov eax, dword ptr [ebp - 0x184]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4fd143b53a
    __asm _emit 0x59  ; pop ecx
    __asm _emit 0xc3  ; ret
    __asm mov eax, offset asm_t_113279 + 16
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
// A char alias of the funclet block: MSVC drops the offset of a function address in a static initializer.
extern "C" char asm_c_113279[];
#pragma comment(linker, "/alternatename:_asm_c_113279=_asm_g_113279")
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113279[11] = {(const void*)0xffffffff, (const void*)asm_g_113279, (const void*)0x0, asm_c_113279 + 11, (const void*)0x19930520, (const void*)0x2, asm_t_113279, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 011f80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11329b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11329b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd0 __asm _emit 0xed __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x1230]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11329b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11329b[9] = {(const void*)0xffffffff, (const void*)asm_g_11329b, (const void*)0x19930520, (const void*)0x1, asm_t_11329b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0121c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1132bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1132bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x228]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1132bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1132bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1132bb, (const void*)0x19930520, (const void*)0x1, asm_t_1132bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
