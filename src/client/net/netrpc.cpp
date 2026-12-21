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
extern "C" void __CxxFrameHandler();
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
void SrvNetStats(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    stream.Read((char*)g_srvNetStatsHistory, 0x128);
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
// RPC ScrWorldVehicleAdd (id 164): the server streams a vehicle in.
// Payload: a 40-byte VehiclePoolQueueEntry (id, model, position, colours...)
// followed by 23 bytes of tuning: 14 component slots (component id - 999,
// 0 = empty), the paint job + 1 (0 = none) and the two body colours.
void ScrWorldVehicleAdd(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CVehiclePool* pool = ((CNetGame*)g_pNetGame)->pools->vehicles;
    if (!pool)
        return;

    VehiclePoolQueueEntry entry;
    memset(&entry, 0, sizeof(entry));
    BYTE tuning[23];
    memset(tuning, 0, sizeof(tuning));
    stream.Read((char*)&entry, 40);
    stream.Read((char*)tuning, 23);
    RakNet::GetTimeNS();

    // Only real vehicle models (400..611) are accepted.
    if (entry.model < 400 || entry.model > 611)
        return;
    pool->Create(&entry);
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(pool, entry.id);
    if (!vehicle)
        return;

    // Trains: the freight (537) and Brown Streak (538) locomotives get three
    // carriages, created in the next three vehicle slots. (The two branches
    // are written out separately; the compiler merges their common tail.)
    if (entry.model == 537)
    {
        entry.model = 569;  // freight flat trailer
        ++entry.id;
        pool->Create(&entry);
        ++entry.id;
        pool->Create(&entry);
        ++entry.id;
        pool->Create(&entry);
    }
    else if (entry.model == 538)
    {
        entry.model = 570;  // Brown Streak carriage
        ++entry.id;
        pool->Create(&entry);
        ++entry.id;
        pool->Create(&entry);
        ++entry.id;
        pool->Create(&entry);
    }

    // Tuning applies to cars only (subtype 1).
    if (vehicle->GetSubtype() == 1)
    {
        for (int i = 0; i < 14; ++i)
            if (tuning[i])
                vehicle->AddComponent((WORD)(tuning[i] + 999));
        if (tuning[14])
            vehicle->SetPaintjob((BYTE)(tuning[14] - 1));
    }
    // Colours of -1 keep the vehicle's own colours.
    int first = *(int*)(tuning + 15), second = *(int*)(tuning + 19);
    if (first != -1 || second != -1)
        vehicle->SetColor(first, second);
    RakNet::GetTimeNS();
}

// 0x0000e740
void EnterEditObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (g_renderTextDrawSelection && g_renderTextDrawSelection->enabled)
        g_renderTextDrawSelection->Disable();
    CObjectEdit* edit = (CObjectEdit*)g_deviceObjectEdit;
    if (edit && edit->unknown80)
        edit->Disable(FALSE);
    if (g_renderObjectSelection)
        g_renderObjectSelection->Enable(TRUE);
}

// 0x0000e800
void ScrCancelEdit(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CObjectEdit* edit = (CObjectEdit*)g_deviceObjectEdit;
    if (edit && edit->unknown80)
        edit->Disable(FALSE);
    if (g_renderObjectSelection && g_renderObjectSelection->enabled)
        g_renderObjectSelection->Enable(FALSE);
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
void ScrCreateActor(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CActorPool* pool = ((CNetGame*)g_pNetGame)->GetActorPool();
    if (!pool)
        return;
    ActorCreateInfo info;
    memset(&info, 0, sizeof(info));
    stream.Read((char*)&info, 31);
    if (GameIsPedModel(info.model))
    {
        pool->Create(&info);
        CActor* actor = pool->Get(info.id);
        if (!actor)
            return;
    }
}

// 0x0000ea40
void ScrCustomModelsReset(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CCustomModels* models = g_customModels;
    if (models)
    {
        models->Initialize();
        g_customModels->DeleteRecord(0);
    }
}

// 0x0000ead0
void ScrCustomModelsComplete(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (g_customModels)
        g_customModels->RequestStop();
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
void ScrSetWorldTime(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE hour;
    stream.Read(hour);
    ((CNetGame*)g_pNetGame)->settings->worldHour = hour;
}

// 0x0000ee60
void ScrClientMessage(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    char text[256];
    memset(text, 0, sizeof(text));
    DWORD color, length;
    stream.Read(color);
    stream.Read(length);
    if (length > 255)
        return;
    stream.Read(text, length);
    text[length] = 0;
    g_pChat->AddMessage(color, text);
}

// 0x0000ef50
void ScrCreatePickup(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int id;
    Pickup pickup;
    stream.Read(id);
    stream.Read((char*)&pickup, sizeof(pickup));
    CPickupPool* pool = ((CNetGame*)g_pNetGame)->pools->pickups;
    if (pool)
        pool->Create(&pickup, id);
}

// 0x0000f010
void ScrDestroyPickup(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int id;
    stream.Read(id);
    CPickupPool* pool = ((CNetGame*)g_pNetGame)->pools->pickups;
    if (pool)
        pool->Delete(id);
}

// 0x0000f0b0
void ScrDestroyWeaponPickup(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE owner;
    stream.Read(owner);
    ((CNetGame*)g_pNetGame)->GetPickupPool()->DeleteWeapon(owner);
}

// 0x0000f150
void ScmEvent(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player;
    DWORD eventType, vehicle, param2, param3;
    stream.Read(player);
    stream.Read(eventType);
    stream.Read(vehicle);
    stream.Read(param2);
    stream.Read(param3);
    GameProcessIncomingEvent(player, eventType, (WORD)vehicle, param2, param3);
}

// 0x0000f240
void ScrSetWeather(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE weather;
    stream.Read(weather);
    ((CNetGame*)g_pNetGame)->settings->weather = weather;
    g_pGame->SetWorldWeather(weather);
}

// 0x0000f2f0
void ScrSetPlayerTime(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE hour, minute;
    stream.Read(hour);
    stream.Read(minute);
    g_pGame->SetWorldTime(hour, minute);
    ((CNetGame*)g_pNetGame)->settings->worldHour = hour;
    ((CNetGame*)g_pNetGame)->settings->worldMinute = minute;
}

// 0x0000f3d0
void ScrToggleClock(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool enabled;
    stream.Read(*(BYTE*)&enabled);
    g_pGame->EnableClock(enabled);
    if (enabled)
        ((CNetGame*)g_pNetGame)->settings->holdWorldTime = 0;
    else
    {
        ((CNetGame*)g_pNetGame)->settings->holdWorldTime = 1;
        CNetGameSettings* settings = ((CNetGame*)g_pNetGame)->settings;
        g_pGame->GetWorldTime(&settings->worldHour, &settings->worldMinute);
    }
}

// 0x0000f4b0
void ScrSetPlayerSkillLevel(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player;
    WORD value;
    int skill;
    stream.Read(player);
    stream.Read(skill);
    stream.Read(value);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (pool)
    {
        if (player == pool->GetLocalId())
        {
            CPed* ped = g_pGame->GetPlayerPed();
            if (ped)
                ped->SetWeaponSkill(skill, value);
        }
        else if (player < 1004 && pool->connected[player])
        {
            CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
            if (remote && remote->GetPed() && remote->GetState())
                remote->GetPed()->SetWeaponSkill(skill, value);
        }
    }
}

// 0x0000f5e0
void ScrCreate3DTextLabel(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CLabelPool* pool = ((CNetGame*)g_pNetGame)->GetLabelPool();
    if (pool)
    {
        char text[2049];
        BYTE behindWalls = 0;
        memset(text, 0, sizeof(text));
        WORD id, player, vehicle;
        DWORD color;
        float x, y, z, distance;
        stream.Read(id);
        stream.Read(color);
        stream.Read(x);
        stream.Read(y);
        stream.Read(z);
        stream.Read(distance);
        stream.Read(behindWalls);
        stream.Read(player);
        stream.Read(vehicle);
        StringCompressor::Instance()->DecodeString(text, 2048, &stream, 0);
        if (id < 2048)
            pool->Create(id, text, color, x, y, z, distance, behindWalls, player, vehicle);
    }
}

// 0x0000f790
void ScrDestroy3DTextLabel(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CLabelPool* pool = ((CNetGame*)g_pNetGame)->GetLabelPool();
    if (!pool)
        return;
    WORD id;
    stream.Read(id);
    if (pool->IsActive(id))
        pool->Delete(id);
}

// 0x0000f850
void ScrChatBubble(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pNetGame)
        return;
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (!pool)
        return;
    char text[257];
    memset(text, 0, sizeof(text));
    WORD player;
    DWORD color;
    float distance;
    int lifespan;
    BYTE length;
    stream.Read(player);
    stream.Read(color);
    stream.Read(distance);
    stream.Read(lifespan);
    stream.Read(length);
    if (length <= 144)
    {
        stream.Read(text, length);
        text[length] = 0;
        if (player < 1004 && pool->connected[player])
            g_renderChatBubble->Add(player, text, color, distance, lifespan);
    }
}

// 0x0000f9c0
void ScrShowDialog(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    short id;
    BYTE type, length;
    char title[257], button1[257], button2[257], text[4097];
    memset(title, 0, sizeof(title));
    memset(button1, 0, sizeof(button1));
    memset(button2, 0, sizeof(button2));
    memset(text, 0, sizeof(text));
    stream.Read(id);
    stream.Read(type);
    stream.Read(length);
    stream.Read(title, length);
    stream.Read(length);
    stream.Read(button1, length);
    stream.Read(length);
    stream.Read(button2, length);
    StringCompressor::Instance()->DecodeString(text, 4096, &stream, 0);
    if (strlen(title) && strlen(text))
        g_renderDialog->Show(id, type, title, text, button1, button2, TRUE);
}

// 0x0000fbb0
void ScrServerJoin(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    char name[256];
    memset(name, 0, sizeof(name));
    WORD player;
    DWORD color;
    BYTE length = 0, npc = 0;
    volatile DWORD npcFlag = 0;
    stream.Read(player);
    stream.Read(color);
    stream.Read(npc);
    stream.Read(length);
    stream.Read(name, length);
    name[length] = 0;
    if (strlen(name) <= 24)
    {
        BOOL flag = TRUE;
        if (!npc)
            flag = npcFlag;
        pool->Create(player, name, flag);
        if (color && player < 1004 && pool->connected[player])
            PLAYER_POOL_GET_PLAYER_AT(pool, player)->SetColor(color);
    }
}

// 0x0000fd40
void ScrServerQuit(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    WORD player;
    BYTE reason;
    stream.Read(player);
    stream.Read(reason);
    pool->Delete(player, reason);
}

// 0x0000fe00
void ScrSetIngameTimer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    DWORD timer = 0;
    stream.Read(timer);
    g_pGame->SetTimer(timer);
}

// 0x0000fea0
void RequestClass(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE outcome = 0;
    CLocalPlayer* local = ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetLocalPlayer();
    BYTE info[50];
    stream.Read(outcome);
    stream.Read((char*)info, 50);
    if (outcome)
    {
        local->SetSpawnInfo(info);
        local->PrepareForClassSelection_Outcome(TRUE);
    }
    else
        local->PrepareForClassSelection_Outcome(FALSE);
}

// 0x0000ff70
void RequestSpawn(RPCParameters* parameters)
{
    BYTE outcome = 0;
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    stream.Read(outcome);
    CLocalPlayer* local = ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetLocalPlayer();
    if (outcome == 2 || (outcome && local->m_state.waitingForSpawnReply))
        local->Spawn();
    else
        local->m_state.waitingForSpawnReply = 0;
}

// 0x00010040
void ScrSetCheckpoint(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float x, y, z, radius;
    CVector position, size;
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(radius);
    position.x = x;
    position.y = y;
    position.z = z;
    size.x = radius;
    size.y = radius;
    size.z = radius;
    g_pGame->SetCheckpoint(&position, &size);
    g_pGame->SetCheckpointEnabled(1);
}

// 0x00010150
void ScrSetRaceCheckpoint(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE type;
    float x, y, z;
    stream.Read(type);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    CVector position;
    position.x = x;
    position.y = y;
    position.z = z;
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    CVector next;
    next.x = x;
    next.y = y;
    next.z = z;
    stream.Read(x);
    g_pGame->SetRacingCheckpoint(type, &position, &next, x);
    g_pGame->SetRacingCheckpointEnabled(1);
}

// 0x000102b0
void UpdateScoresPingsIps(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    unsigned size = bitCount / 8;
    RakNet::BitStream stream(input, size + 1, false);
    if (size)
    {
        unsigned count = size / 10;
        CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
        WORD id;
        int score;
        DWORD ping;
        for (WORD i = 0; i < count; i++)
        {
            stream.Read(id);
            stream.Read(score);
            stream.Read(ping);
            if (id < 1004)
            {
                pool->SetScore(id, score);
                pool->SetPing(id, ping);
            }
        }
        if (g_deviceScoreboard)
            g_deviceScoreboard->UpdateList();
    }
}

// 0x00010410
void ConnectionRejected(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE reason;
    stream.Read(reason);
    if (reason == 1)
        g_pChat->AddInfoMessage(g_rpcRejectedVersion);
    else if (reason == 2)
    {
        g_pChat->AddInfoMessage(g_rpcRejectedNickname);
        g_pChat->AddInfoMessage(g_rpcNicknameLength);
        g_pChat->AddInfoMessage(g_rpcNicknameCharacters);
        g_pChat->AddInfoMessage(g_rpcNicknameQuit);
    }
    else if (reason == 3)
        g_pChat->AddInfoMessage(g_rpcRejectedMod);
    else if (reason == 4)
        g_pChat->AddInfoMessage(g_rpcRejectedSlot);
    ((CNetGame*)g_pNetGame)->GetRakClient()->Disconnect(500, 0);
}

// 0x00010530
void ScrInitGame(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    DWORD mode = 0;
    WORD player;
    BYTE stunt, holdTime, length, models[212];
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->zoneNames);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->useCJWalk);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->unknown15);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->unknown39);
    stream.Read(((CNetGame*)g_pNetGame)->settings->unknown34);
    stream.Read(*(bool*)&stunt);
    stream.Read(((CNetGame*)g_pNetGame)->settings->nameTagDrawDistance);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->disableEnterExits);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->nameTagLineOfSight);
    ((CNetGame*)g_pNetGame)->settings->nameTagLineOfSight = 1;
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->manualVehicleControl);
    stream.Read(((CNetGame*)g_pNetGame)->settings->spawnsAvailable);
    stream.Read(player);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->showNameTags);
    stream.Read(((CNetGame*)g_pNetGame)->settings->playerMarkersMode);
    stream.Read(((CNetGame*)g_pNetGame)->settings->worldHour);
    stream.Read(((CNetGame*)g_pNetGame)->settings->weather);
    stream.Read(((CNetGame*)g_pNetGame)->settings->gravity);
    stream.Read(*(bool*)&holdTime);
    stream.Read(((CNetGame*)g_pNetGame)->settings->unknown01);
    stream.Read(*(bool*)&((CNetGame*)g_pNetGame)->settings->instantKill);
    stream.Read(g_localOnFootSendRate);
    stream.Read(g_localInCarSendRate);
    stream.Read(g_localAimSendRate);
    stream.Read(g_rpcInitValue13C0B4);
    stream.Read(mode);
    if (mode == 1)
        g_netStatsShotCompMode = 0;
    else if (mode == 2)
        g_netStatsShotCompMode = 1;
    else
        g_netStatsShotCompMode = 2;
    if (g_netStatsShotCompMode != 2)
    {
        GameInstallShotHooks();
        if (g_pGame)
            g_pGame->DisableAutoAiming();
    }
    stream.Read(length);
    if (length)
    {
        memset(((CNetGame*)g_pNetGame)->hostName, 0, 257);
        stream.Read(((CNetGame*)g_pNetGame)->hostName, length);
    }
    ((CNetGame*)g_pNetGame)->hostName[length] = 0;
    stream.Read((char*)models, 212);
    g_pGame->SetRequiredVehicleModels(models);
    stream.Read(((CNetGame*)g_pNetGame)->settings->vehicleDamageFilter);
    players->SetLocalId(player);
    g_pGame->EnableStuntBonus(stunt);
    if (holdTime)
        ((CNetGame*)g_pNetGame)->SetLanMode(1);
    ((CNetGame*)g_pNetGame)->InitializeGameLogic();
    g_pGame->SetWorldGravity(((CNetGame*)g_pNetGame)->settings->gravity);
    if (((CNetGame*)g_pNetGame)->settings->disableEnterExits)
        g_pGame->DisableEnterExits();
    if (((CNetGame*)g_pNetGame)->settings->vehicleDamageFilter)
        GameInstallVehicleDamageFilter();
    g_pGame->SetWorldWeather(((CNetGame*)g_pNetGame)->settings->weather);
    g_pChat->AddDebugMessage(g_rpcConnectedFormat, ((CNetGame*)g_pNetGame)->hostName);
    ((CNetGame*)g_pNetGame)->SetGameState(CNetGame::StateConnected);
    players->GetLocalPlayer()->PrepareForClassSelection();
}

// 0x000109d0
void ScrWorldPlayerAdd(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    WORD id;
    CVector position;
    BYTE style = 4;
    BYTE team = 0;
    int model = 0;
    int customModel = 0;
    float rotation = 0;
    DWORD color = 0;
    WORD skills[11];
    stream.Read(id);
    stream.Read(team);
    stream.Read(model);
    stream.Read(customModel);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    stream.Read(rotation);
    stream.Read(color);
    stream.Read(style);
    stream.Read((char*)skills, 22);
    if (!pool || id >= 1004 || !pool->connected[id] || !pool->players[id] || !pool->players[id]->remote)
        return;
    CRemotePlayer* remote = pool->players[id]->remote;
    BOOL local1 = remote->Spawn(team, model, customModel, &position, rotation, color, style);
    if (!local1)
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_rpcCouldNotSpawnPlayer, (unsigned)id);
        return;
    }
    CPed* ped = remote->GetPed();
    if (ped)
        for (int i = 0; i != 11; ++i)
            ped->SetWeaponSkill(i, skills[i]);
    if (team != 0xff)
        remote->SetTeam(team);
    if (pool->GetPlayerInfoFlag(id))
    {
        ped = remote->GetPed();
        if (ped)
            ped->SetImmunities(0, 1, 1, 0, 0);
    }
}

// 0x00010c20
void ScrWorldPlayerDeath(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    WORD player;
    stream.Read(player);
    if (pool && player <= 1004 && pool->players[player] && pool->players[player]->remote)
        pool->players[player]->remote->Kill();
}

// 0x00010ce0
void ScrWorldPlayerRemove(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player = 0;
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    stream.Read(player);
    if (pool)
    {
        CRemotePlayer* remote = ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetPlayer(player);
        if (remote)
            remote->Remove();
    }
}

// 0x00010dc0
void ScrWorldVehicleRemove(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!vehicles)
        return;
    WORD id;
    stream.Read(id);
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehicles, id);
    CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (!vehicle || !players)
        return;
    CLocalPlayer* local = players->GetLocalPlayer();
    if (g_pGame->GetPlayerPed()->IsInVehicle())
    {
        if (vehicles->Find(g_pGame->GetPlayerPed()->GetVehicle()) == id)
        {
            CMatrix matrix;
            g_pGame->GetPlayerPed()->GetMatrix(&matrix);
            g_pGame->GetPlayerPed()->WarpFromVehicle(matrix.position.x, matrix.position.y, matrix.position.z);
            g_clientSkipGameFrame = 1;
        }
    }
    if (local)
    {
        CEntity* surfing = local->GetSurfingEntity();
        if (surfing == vehicles->Get(id))
            local->ClearSurfingState();
    }
    for (WORD player = 0; player != 1004; player++)
        if (player < 1004 && players->connected[player])
        {
            CRemotePlayer* remote = players->players[player] ? players->players[player]->remote : 0;
            if (remote->GetPed() && remote->GetState() && remote->m_state.vehicle == vehicle)
                remote->OnExitVehicle();
        }
    for (WORD other = 1; other != 2000; other++)
    {
        if (vehicles->DoesExist(other) && other != id)
        {
            CVehicle* car = VEHICLE_POOL_GET_AT(vehicles, other);
            if (car->m_pTrailer == vehicle)
            {
                VEHICLE_POOL_GET_AT(vehicles, other)->DetachTrailer();
                VEHICLE_POOL_GET_AT(vehicles, other)->SetTrailer(0);
            }
        }
    }
    int model = VEHICLE_POOL_GET_AT(vehicles, id)->GetModelIndex();
    vehicles->Delete(id);
    if (model == 537 || model == 538)
    {
        vehicles->Delete((WORD)(id + 1));
        vehicles->Delete((WORD)(id + 2));
        vehicles->Delete((WORD)(id + 3));
    }
}

// 0x00011090
void DamageVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    DWORD panels, doors;
    BYTE lights, tires;
    stream.Read(id);
    stream.Read(panels);
    stream.Read(doors);
    stream.Read(lights);
    stream.Read(tires);
    CVehiclePool* pool = ((CNetGame*)g_pNetGame)->GetVehiclePool();
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(pool, id);
    if (vehicle)
    {
        vehicle->UpdateDamage(panels, doors, lights);
        vehicle->SetTires(tires);
    }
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
void ScrSetVehicleParamsEx(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!((CNetGame*)g_pNetGame)->GetVehiclePool())
        return;
    {
        WORD id;
        VehicleParamsEx params;
        stream.Read(id);
        stream.Read((char*)&params, 16);
        CVehiclePool* vehiclePool = ((CNetGame*)g_pNetGame)->GetVehiclePool();
        if (id < 2000 && vehiclePool->m_bNotEmpty[id])
        {
            CVehicle* vehicle = vehiclePool->m_pObjects[id];
            if (vehicle)
            {
                if (params.engine == 0)
                    vehicle->SetField50(0);
                else if (params.engine == 1)
                    vehicle->SetField50(1);
                if (params.lights == 0)
                    vehicle->SetField54(0);
                else if (params.lights == 1)
                    vehicle->SetField54(1);
                if (params.doors == 0)
                    vehicle->Lock(0);
                else if (params.doors == 1)
                    vehicle->Lock(1);
                if (params.objective == 0)
                    ((BYTE*)vehicle)[0x64] = 0;
                else if (params.objective == 1)
                    ((BYTE*)vehicle)[0x64] = 1;
                if (params.boot == 0)
                    vehicle->CallBackend6a6ae0(1, 0x11, 0);
                else if (params.boot == 1)
                    vehicle->CallBackend6a6ae0(1, 0x11, 0x3f800000);
                if (params.bonnet == 0)
                    vehicle->CallBackend6a6ae0(0, 0x10, 0);
                else if (params.bonnet == 1)
                    vehicle->CallBackend6a6ae0(0, 0x10, 0x3f800000);
                if (params.alarm == 0)
                {
                    vehicle->EnableSiren(0);
                    vehicle->SetBackendWord45c(0);
                }
                else if (params.alarm == 1)
                {
                    vehicle->EnableSiren(1);
                    vehicle->SetBackendWord45c(20000);
                }
                if (params.siren == 0)
                    vehicle->EnableSiren(0);
                else if (params.siren == 1)
                    vehicle->EnableSiren(1);
                if (params.doorOpen[0] == 0)
                    vehicle->CallBackend6a6ae0(2, 10, 0);
                else if (params.doorOpen[0] == 1)
                    vehicle->CallBackend6a6ae0(2, 10, 0x3f800000);
                if (params.doorOpen[1] == 0)
                    vehicle->CallBackend6a6ae0(3, 8, 0);
                else if (params.doorOpen[1] == 1)
                    vehicle->CallBackend6a6ae0(3, 8, 0x3f800000);
                if (params.doorOpen[2] == 0)
                    vehicle->CallBackend6a6ae0(4, 11, 0);
                else if (params.doorOpen[2] == 1)
                    vehicle->CallBackend6a6ae0(4, 11, 0x3f800000);
                if (params.doorOpen[3] == 0)
                    vehicle->CallBackend6a6ae0(5, 9, 0);
                else if (params.doorOpen[3] == 1)
                    vehicle->CallBackend6a6ae0(5, 9, 0x3f800000);
                if (params.window0 == 0)
                    vehicle->SetWindowOpenFlag(10);
                else if (params.window0 == 1)
                    vehicle->ClearWindowOpenFlag(10);
                if (params.window1 == 0)
                    vehicle->SetWindowOpenFlag(8);
                else if (params.window1 == 1)
                    vehicle->ClearWindowOpenFlag(8);
                if (params.window2 == 0)
                    vehicle->SetWindowOpenFlag(11);
                else if (params.window2 == 1)
                    vehicle->ClearWindowOpenFlag(11);
                if (params.window3 == 0)
                    vehicle->SetWindowOpenFlag(9);
                else if (params.window3 == 1)
                    vehicle->ClearWindowOpenFlag(9);
            }
        }
    }
}

// 0x000114a0
void EnterVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player;
    WORD vehicle = 0;
    BYTE passenger = 0;
    BOOL asPassenger = FALSE;
    stream.Read(player);
    stream.Read(vehicle);
    stream.Read(passenger);
    if (passenger)
        asPassenger = TRUE;
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
    if (remote)
    {
        if (remote->GetDistanceToLocalPlayer() < g_vehicleMarkerDistance)
            remote->EnterVehicle(vehicle, asPassenger);
    }
}

// 0x000115c0
void ExitVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player;
    DWORD vehicle = 0;
    stream.Read(player);
    stream.Read(*(WORD*)&vehicle);
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (player <= 1004 && pool->players[player] && pool->players[player]->remote)
    {
        CRemotePlayer* remote = pool->players[player]->remote;
        if (remote->GetDistanceToLocalPlayer() < g_vehicleMarkerDistance)
            remote->ExitVehicle();
    }
}

// 0x000116b0
void EditAttachedObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int index = 0;
    stream.Read(index);
    if (g_renderObjectSelection && g_renderObjectSelection->enabled)
        g_renderObjectSelection->Enable(FALSE);
    ((CObjectEdit*)g_deviceObjectEdit)->EnterEditAttachedObject(index);
}

// 0x00011770
void EditObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool playerObject = false;
    WORD id = 0xffff;
    stream.Read(playerObject);
    stream.Read(id);
    if (g_renderObjectSelection && g_renderObjectSelection->enabled)
        g_renderObjectSelection->Enable(FALSE);
    if (g_renderTextDrawSelection && g_renderTextDrawSelection->enabled)
        g_renderTextDrawSelection->Disable();
    if (playerObject)
        ((CObjectEdit*)g_deviceObjectEdit)->EnterEditObject(id, TRUE);
    else
        ((CObjectEdit*)g_deviceObjectEdit)->EnterEditObject(id, FALSE);
}

// 0x00011860
void SendClientCheckResponse(BYTE type, DWORD argument, BYTE result)
{
    RakNet::BitStream stream;
    stream.Write(type);
    stream.Write(argument);
    stream.Write(result);
    ((CNetGame*)g_pNetGame)->GetRakClient()->RPC(const_cast<int*>(&g_rpcClientCheck), &stream, HIGH_PRIORITY, RELIABLE_ORDERED, 0, false);
}

// 0x00011930
void ClientCheck(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE type = 0;
    DWORD offset = 0, length = 0;
    BYTE result = 0;
    DWORD argument = 0;
    stream.Read(type);
    stream.Read(argument);
    stream.Read(*(WORD*)&offset);
    stream.Read(*(WORD*)&length);
    if ((WORD)offset > 256 || (WORD)length > 256 || (WORD)length < 2)
        return;
    if (type == 0x46)
    {
        if (GameHasModelInfo(argument))
        {
            void* info = GameGetModelInfo(argument);
            if (info)
                result = ClientCheckChecksum((void*)((DWORD)info + (WORD)offset), (WORD)length);
        }
        SendClientCheckResponse(0x46, argument, result);
        return;
    }
    else if (type == 2)
    {
        if (g_pGame->GetPlayerPed())
        {
            if (g_pGame->GetPlayerPed()->IsInVehicle() && !g_pGame->GetPlayerPed()->IsPassenger())
            {
                BYTE* vehicle = *(BYTE**)((*(BYTE**)((BYTE*)g_pGame->GetPlayerPed() + 0x2a4)) + 0x58c);
                if (vehicle)
                {
                    argument = *(DWORD*)(vehicle + 0x40);
                    result = 2;
                }
            }
            else
            {
                BYTE* backend = *(BYTE**)((BYTE*)g_pGame->GetPlayerPed() + 0x2a4);
                if (backend)
                {
                    argument = *(DWORD*)(backend + 0x40);
                    result = 1;
                }
            }
        }
        SendClientCheckResponse(2, argument, result);
        return;
    }
    else if (type == 0x47)
    {
        if (GameHasModelInfo(argument))
        {
            BOOL waits = 0;
            if (!g_pGame->IsModelAvailable(argument))
            {
                g_pGame->RequestModel(argument, 2);
                g_pGame->LoadRequestedModels();
                while (!g_pGame->IsModelAvailable(argument))
                {
                    if (++waits > 1000)
                        break;
                    Sleep(1);
                }
            }
            if (g_pGame->IsModelAvailable(argument))
            {
                void* collision = GameGetModelCollision(argument);
                if (collision)
                    result = ClientCheckChecksum((void*)((DWORD)collision + (WORD)offset), (WORD)length);
                if (!GameGetModelReferenceCount(argument))
                    g_pGame->ReleaseModel(argument, 0);
            }
        }
        SendClientCheckResponse(0x47, argument, result);
        return;
    }
    else if (type == 5)
    {
        if (argument < 0x400000 || argument > 0x856e00)
            return;
        if (argument)
            result = ClientCheckChecksum((void*)(argument + (WORD)offset), (WORD)length);
        SendClientCheckResponse(5, argument, result);
    }
    else if (type == 0x45)
    {
        if (argument > 800000)
            return;
        DWORD address = (DWORD)g_clientModule + argument;
        if (address)
            result = ClientCheckChecksum((void*)(address + (WORD)offset), (WORD)length);
        SendClientCheckResponse(0x45, argument, result);
    }
    else if (type == 0x48)
    {
        SendClientCheckResponse(0x48, RakNet::GetTime(), 0);
    }
}

// 0x00011cd0
void ScrDestroyActor(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CActorPool* pool = ((CNetGame*)g_pNetGame)->GetActorPool();
    if (!pool)
        return;
    WORD id;
    stream.Read(id);
    pool->Delete(id);
}

// 0x00011d80
void ScrCustomModelRecord(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CustomModelRecord record;
    memset(&record, 0, sizeof(record));
    DWORD index = 0, count = 0;
    if (!g_customModels)
    {
        CCustomModels* models = new CCustomModels;
        g_customModels = models;
        models->Initialize();
        if (!g_customModels)
            return;
    }
    stream.Read(index);
    stream.Read(count);
    stream.Read(record.type);
    stream.Read(record.virtualWorld);
    stream.Read(record.baseModel);
    stream.Read(record.model);
    stream.Read(record.dffHash);
    stream.Read(record.txdHash);
    stream.Read(record.dffSize);
    stream.Read(record.txdSize);
    stream.Read(record.firstHour);
    stream.Read(record.lastHour);
    g_customModels->AddRecord(index, &record);
    g_customModels->SetExpectedRecordCount(count);
}

// 0x00011f80
void ScrCustomModelDownload(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    char url[257];
    memset(url, 0, sizeof(url));
    BYTE status = 0;
    BYTE stage = 0;
    int length = 0;
    DWORD unpackedLength = 0;
    BYTE urlLength = 0;
    BYTE type = 0;
    DWORD hash = 0;
    BYTE chunk[4096];
    stream.Read(status);
    if (status == 0)
    {
        g_customModels->ResumeReadyWorker();
        g_customModels->AbortDownload(0, 6001, 0);
    }
    else if (status == 2)
        g_customModels->FinishDownload(0);
    else if (status == 6)
    {
        stream.Read(type);
        stream.Read(hash);
        stream.Read(urlLength);
        stream.Read(url, (int)urlLength);
        g_customModels->ResumeReadyWorker();
        g_customModels->BeginUrlDownload(type, hash, url);
    }
    else if (status == 5)
    {
        stream.Read(type);
        stream.Read(hash);
        g_customModels->ResumeReadyWorker();
        g_customModels->BeginDirectDownload(type, hash);
    }
    else if (status == 1)
    {
        stream.Read(stage);
        stream.Read(unpackedLength);
        stream.Read(length);
        if (length < 0 || length > 4096)
            return;
        stream.Read((char*)chunk, length);
        g_customModels->ProcessCompressedChunk(stage, unpackedLength, chunk, (DWORD)length);
    }
}

// 0x000121c0
void Chat(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (((CNetGame*)g_pNetGame)->GetState() != CNetGame::StateConnected)
        return;
    char text[256];
    memset(text, 0, sizeof(text));
    WORD player;
    BYTE length;
    stream.Read(player);
    stream.Read(length);
    stream.Read(text, length);
    text[length] = 0;
    CPlayerPool* pool = ((CNetGame*)g_pNetGame)->GetPlayerPool();
    if (player == pool->GetLocalId())
    {
        g_pChat->AddChatMessage(pool->GetLocalPlayerName(), (DWORD)pool->GetLocalPlayer()->GetColorAsARGB(), text);
    }
    else if (player <= 1004 && pool->players[player] && pool->players[player]->remote)
        pool->players[player]->remote->Chat(text);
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
extern "C" void asm_f_4fd143b53a();
#pragma comment(linker, "/alternatename:_asm_f_4fd143b53a=??3@YAXPAX@Z")
