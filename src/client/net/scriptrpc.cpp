#include "net/scriptrpc.h"
#include "BitStream.h"
#include "RakClientInterface.h"
#include "StringCompressor.h"
#include "chatwindow.h"
#include "game/actor.h"
#include "game/audio.h"
#include "game/building_removal.h"
#include "game/camera.h"
#include "game/custommodels.h"
#include "game/playerped.h"
#include "gui.h"
#include "main.h"
#include "net/actorpool.h"
#include "net/gangzonepool.h"
#include "net/localplayer.h"
#include "net/menupool.h"
#include "net/netgame.h"
#include "net/objectpool.h"
#include "net/playerinfo.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/textdrawpool.h"
#include "net/vehiclepool.h"
#include "textdrawselection.h"
#include <string.h>
// 0x000e61f8
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcAttachObjectToPlayerCommand = {0x69b, "iiffffff"}
;
void ScrEnableStuntBonusForPlayer(RPCParameters* parameters);
void ScrDisableVehicleCollisions(RPCParameters* parameters);
void ScrSetPlayerShopName(RPCParameters* parameters);
void ScrSetSpawnInfo(RPCParameters* parameters);
void ScrRemovePlayerFromVehicle(RPCParameters* parameters);
void ScrSetCameraBehindPlayer(RPCParameters* parameters);
void ScrResetPlayerMoney(RPCParameters* parameters);
void ScrResetPlayerWeapons(RPCParameters* parameters);
void ScrIgnored125(RPCParameters* parameters);
void ScrForceClassSelection(RPCParameters* parameters);
void ScrStopAudioStream(RPCParameters* parameters);
void UnRegisterScriptRPCs(RakClientInterface* client);
void ScrClearAnimations(RPCParameters* parameters);
void ScrSetPlayerSpecialAction(RPCParameters* parameters);
void ScrSetPlayerFightingStyle(RPCParameters* parameters);
void ScrSetPlayerVelocity(RPCParameters* parameters);
void ScrSetVehicleVelocity(RPCParameters* parameters);
void ScrSetPlayerWidescreen(RPCParameters* parameters);
void ScrSetVehicleTires(RPCParameters* parameters);
void ScrPlayerOpcode052C(RPCParameters* parameters);
void ScrPlayerOpcode03FD(RPCParameters* parameters);
void ScrSetPlayerDrunkLevel(RPCParameters* parameters);
void ScrSetPlayerArmedWeapon(RPCParameters* parameters);
void ScrSetPlayerAttachedObject(RPCParameters* parameters);
void ScrPlayCrimeReport(RPCParameters* parameters);
void ScrSetPlayerSkin(RPCParameters* parameters);
void ScrSetPlayerPosition(RPCParameters* parameters);
void ScrSetPlayerPositionFindZ(RPCParameters* parameters);
void ScrSetPlayerHealth(RPCParameters* parameters);
void ScrPutPlayerInVehicle(RPCParameters* parameters);
void ScrSetPlayerTeam(RPCParameters* parameters);
void ScrSetPlayerColor(RPCParameters* parameters);
void ScrDisplayGametext(RPCParameters* parameters);
void ScrSetPlayerInterior(RPCParameters* parameters);
void ScrSetPlayerCameraPosition(RPCParameters* parameters);
void ScrSetPlayerCameraLookAt(RPCParameters* parameters);
void ScrSetVehiclePosition(RPCParameters* parameters);
void ScrSetVehicleZAngle(RPCParameters* parameters);
void ScrSetVehicleParamsForPlayer(RPCParameters* parameters);
void ScrLinkVehicleToInterior(RPCParameters* parameters);
void ScrAttachCameraToObject(RPCParameters* parameters);
void ScrInterpolateCamera(RPCParameters* parameters);
void ScrTogglePlayerControllable(RPCParameters* parameters);
void ScrPlaySound(RPCParameters* parameters);
void ScrSetPlayerWorldBounds(RPCParameters* parameters);
void ScrGivePlayerMoney(RPCParameters* parameters);
void ScrSetPlayerFacingAngle(RPCParameters* parameters);
void ScrGivePlayerWeapon(RPCParameters* parameters);
void ScrIgnored64(RPCParameters* parameters);
void ScrSetPlayerMapIcon(RPCParameters* parameters);
void ScrRemovePlayerMapIcon(RPCParameters* parameters);
void ScrApplyAnimation(RPCParameters* parameters);
void ScrSetPlayerArmor(RPCParameters* parameters);
void ScrSetPlayerAmmo(RPCParameters* parameters);
void ScrSetGravity(RPCParameters* parameters);
void ScrSetVehicleHealth(RPCParameters* parameters);
void ScrAttachTrailerToVehicle(RPCParameters* parameters);
void ScrDetachTrailerFromVehicle(RPCParameters* parameters);
void ObjectReadMaterials(BYTE count, CObject* object, RakNet::BitStream* stream);
void ScrCreateObject(RPCParameters* parameters);
void ScrSetObjectMaterial(RPCParameters* parameters);
void ScrSetObjectPosition(RPCParameters* parameters);
void ScrSetObjectRotation(RPCParameters* parameters);
void ScrDestroyObject(RPCParameters* parameters);
void ScrCreateExplosion(RPCParameters* parameters);
void ScrShowPlayerNametagForPlayer(RPCParameters* parameters);
void ScrMoveObject(RPCParameters* parameters);
void ScrStopObject(RPCParameters* parameters);
void ScrStopObjectCameraCollision(RPCParameters* parameters);
void ScrSetNumberPlate(RPCParameters* parameters);
void ScrTogglePlayerSpectating(RPCParameters* parameters);
void ScrPlayerSpectatePlayer(RPCParameters* parameters);
void ScrPlayerSpectateVehicle(RPCParameters* parameters);
void ScrMoveVehicleComponent(RPCParameters* parameters);
void ScrAttachObjectToPlayer(RPCParameters* parameters);
void ScrInitMenu(RPCParameters* parameters);
void ScrShowMenu(RPCParameters* parameters);
void ScrHideMenu(RPCParameters* parameters);
void ScrSetPlayerWantedLevel(RPCParameters* parameters);
void ScrShowTextDraw(RPCParameters* parameters);
void ScrHideTextDrawForPlayer(RPCParameters* parameters);
void ScrTextDrawSetString(RPCParameters* parameters);
void ScrGangZoneCreate(RPCParameters* parameters);
void ScrGangZoneDestroy(RPCParameters* parameters);
void ScrGangZoneFlash(RPCParameters* parameters);
void ScrGangZoneStopFlash(RPCParameters* parameters);
void ScrPlayAudioStream(RPCParameters* parameters);
void ScrRemoveBuildingForPlayer(RPCParameters* parameters);
void ClickTextDraw(RPCParameters* parameters);
void ScrSetActorAnimation(RPCParameters* parameters);
void ScrClearActorAnimations(RPCParameters* parameters);
void ScrSetActorRotation(RPCParameters* parameters);
void ScrSetActorPosition(RPCParameters* parameters);
void ScrSetActorHealth(RPCParameters* parameters);
void ScrSetPlayerVirtualWorld(RPCParameters* parameters);
void ScrDeathMessage(RPCParameters* parameters);
void ScrSetPlayerName(RPCParameters* parameters);
void RegisterScriptRPCs(RakClientInterface* client);
// 0x000e6220
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcPlayerOpcode052cCommand = {0x52c, "ii"}
;
// 0x000e6234
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcPlayerOpcode03fdCommand = {0x3fd, "ii"}
;
// Native is a bare RET; this empty body is recovered behavior, not a stub.
// 0x000e61e4
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcWidescreenCommand = {0x2a3, "i"}
;
// 0x000e63bc
extern __declspec(selectany) const char g_rpcWidescreenMessage[] = "Widescreen = %i";
// 0x000e63cc
extern __declspec(selectany) const char g_rpcInvalidSkinWarning[] = "Warning: SetPlayerSkin %d isn't a valid ped model.";
// 0x000e620c
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcExplosionCommand = {0x948, "fffii"}
;
// 0x000e6404
extern __declspec(selectany) const char g_rpcLargeTextDrawWarning[] = "Warning: ignoring large TextDraw size=%u";
// 0x000e63b8
extern __declspec(selectany) const int g_rpcScrDisableVehicleCollisions = 167;
// 0x000e63b4
extern __declspec(selectany) const int g_rpcScrForceClassSelection = 74;
// 0x000e63b0
extern __declspec(selectany) const int g_rpcScrAttachObjectToPlayer = 75;
// 0x000e63ac
extern __declspec(selectany) const int g_rpcScrSetPlayerWantedLevel = 133;
// 0x000e63a8
extern __declspec(selectany) const int g_rpcScrShowTextDraw = 134;
// 0x000e63a4
extern __declspec(selectany) const int g_rpcScrHideTextDrawForPlayer = 135;
// 0x000e63a0
extern __declspec(selectany) const int g_rpcScrTextDrawSetString = 105;
// 0x000e639c
extern __declspec(selectany) const int g_rpcScrGangZoneCreate = 108;
// 0x000e6398
extern __declspec(selectany) const int g_rpcScrGangZoneDestroy = 120;
// 0x000e6394
extern __declspec(selectany) const int g_rpcScrGangZoneFlash = 121;
// 0x000e6390
extern __declspec(selectany) const int g_rpcScrGangZoneStopFlash = 85;
// 0x000e638c
extern __declspec(selectany) const int g_rpcScrApplyAnimation = 86;
// 0x000e6388
extern __declspec(selectany) const int g_rpcScrClearAnimations = 87;
// 0x000e6384
extern __declspec(selectany) const int g_rpcScrSetPlayerSpecialAction = 88;
// 0x000e6380
extern __declspec(selectany) const int g_rpcScrEnableStuntBonusForPlayer = 104;
// 0x000e637c
extern __declspec(selectany) const int g_rpcScrSetPlayerFightingStyle = 89;
// 0x000e6378
extern __declspec(selectany) const int g_rpcScrSetPlayerVelocity = 90;
// 0x000e6374
extern __declspec(selectany) const int g_rpcScrSetVehicleVelocity = 91;
// 0x000e6370
extern __declspec(selectany) const int g_rpcScrSetPlayerWidescreen = 111;
// 0x000e636c
extern __declspec(selectany) const int g_rpcScrSetVehicleTires = 98;
// Handler RVA0x00018c50; semantic name not established.
// 0x000e6368
extern __declspec(selectany) const int g_rpcScrPlayerOpcode052C = 92;
// Handler RVA0x00018d00; semantic name not established.
// 0x000e6364
extern __declspec(selectany) const int g_rpcScrPlayerOpcode03FD = 150;
// 0x000e6360
extern __declspec(selectany) const int g_rpcScrPlayCrimeReport = 112;
// 0x000e635c
extern __declspec(selectany) const int g_rpcScrSetPlayerMapIcon = 56;
// 0x000e6358
extern __declspec(selectany) const int g_rpcScrRemovePlayerMapIcon = 144;
// 0x000e6354
extern __declspec(selectany) const int g_rpcScrSetPlayerAmmo = 145;
// 0x000e6350
extern __declspec(selectany) const int g_rpcScrSetGravity = 146;
// 0x000e634c
extern __declspec(selectany) const int g_rpcScrSetVehicleHealth = 147;
// 0x000e6348
extern __declspec(selectany) const int g_rpcScrAttachTrailerToVehicle = 148;
// 0x000e6344
extern __declspec(selectany) const int g_rpcScrDetachTrailerFromVehicle = 149;
// 0x000e6340
extern __declspec(selectany) const int g_rpcScrCreateObject = 44;
// 0x000e633c
extern __declspec(selectany) const int g_rpcScrSetObjectPosition = 45;
// 0x000e6338
extern __declspec(selectany) const int g_rpcScrSetObjectRotation = 46;
// 0x000e5624
extern __declspec(selectany) const int g_rpcScrDestroyObject = 47;
// 0x000e6334
extern __declspec(selectany) const int g_rpcScrCreateExplosion = 79;
// 0x000e6330
extern __declspec(selectany) const int g_rpcScrShowPlayerNametagForPlayer = 80;
// 0x000e632c
extern __declspec(selectany) const int g_rpcScrMoveObject = 99;
// 0x000e6328
extern __declspec(selectany) const int g_rpcScrStopObject = 122;
// 0x000e6324
extern __declspec(selectany) const int g_rpcScrSetNumberPlate = 123;
// 0x000e6320
extern __declspec(selectany) const int g_rpcScrTogglePlayerSpectating = 124;
// Handler RVA0x000180c0; semantic name not established.
// 0x000e631c
extern __declspec(selectany) const int g_rpcScrIgnored125 = 125;
// 0x000e6318
extern __declspec(selectany) const int g_rpcScrPlayerSpectatePlayer = 126;
// 0x000e6314
extern __declspec(selectany) const int g_rpcScrPlayerSpectateVehicle = 127;
// 0x000e6310
extern __declspec(selectany) const int g_rpcScrMoveVehicleComponent = 57;
// 0x000e630c
extern __declspec(selectany) const int g_rpcScrSetPlayerShopName = 33;
// 0x000e6308
extern __declspec(selectany) const int g_rpcScrSetPlayerDrunkLevel = 35;
// 0x000e6304
extern __declspec(selectany) const int g_rpcScrSetPlayerArmedWeapon = 67;
// 0x000e6300
extern __declspec(selectany) const int g_rpcScrSetPlayerAttachedObject = 113;
// 0x000e62fc
extern __declspec(selectany) const int g_rpcScrPlayAudioStream = 41;
// 0x000e62f8
extern __declspec(selectany) const int g_rpcScrStopAudioStream = 42;
// 0x000e62f4
extern __declspec(selectany) const int g_rpcScrRemoveBuildingForPlayer = 43;
// 0x000e62f0
extern __declspec(selectany) const int g_rpcScrSetSpawnInfo = 68;
// 0x000e62ec
extern __declspec(selectany) const int g_rpcScrSetPlayerTeam = 69;
// 0x000e62e8
extern __declspec(selectany) const int g_rpcScrSetPlayerName = 11;
// 0x000e62e4
extern __declspec(selectany) const int g_rpcScrSetPlayerSkin = 153;
// 0x000e62e0
extern __declspec(selectany) const int g_rpcScrSetPlayerPosition = 12;
// 0x000e62dc
extern __declspec(selectany) const int g_rpcScrSetPlayerPositionFindZ = 13;
// 0x000e62d8
extern __declspec(selectany) const int g_rpcScrSetPlayerHealth = 14;
// 0x000e62d4
extern __declspec(selectany) const int g_rpcScrPutPlayerInVehicle = 70;
// 0x000e62d0
extern __declspec(selectany) const int g_rpcScrRemovePlayerFromVehicle = 71;
// 0x000e62cc
extern __declspec(selectany) const int g_rpcScrSetPlayerColor = 72;
// 0x000e62c8
extern __declspec(selectany) const int g_rpcScrDisplayGametext = 73;
// 0x000e62c4
extern __declspec(selectany) const int g_rpcScrSetPlayerInterior = 156;
// 0x000e62c0
extern __declspec(selectany) const int g_rpcScrSetPlayerCameraPosition = 157;
// 0x000e62bc
extern __declspec(selectany) const int g_rpcScrSetPlayerCameraLookAt = 158;
// 0x000e62b8
extern __declspec(selectany) const int g_rpcScrSetVehiclePosition = 159;
// 0x000e62b4
extern __declspec(selectany) const int g_rpcScrSetVehicleZAngle = 160;
// 0x000e62b0
extern __declspec(selectany) const int g_rpcScrSetVehicleParamsForPlayer = 161;
// 0x000e62ac
extern __declspec(selectany) const int g_rpcScrSetCameraBehindPlayer = 162;
// 0x000e62a8
extern __declspec(selectany) const int g_rpcScrTogglePlayerControllable = 15;
// 0x000e62a4
extern __declspec(selectany) const int g_rpcScrPlaySound = 16;
// 0x000e62a0
extern __declspec(selectany) const int g_rpcScrSetPlayerWorldBounds = 17;
// 0x000e629c
extern __declspec(selectany) const int g_rpcScrGivePlayerMoney = 18;
// 0x000e6298
extern __declspec(selectany) const int g_rpcScrSetPlayerFacingAngle = 19;
// 0x000e6294
extern __declspec(selectany) const int g_rpcScrResetPlayerMoney = 20;
// 0x000e6290
extern __declspec(selectany) const int g_rpcScrResetPlayerWeapons = 21;
// 0x000e628c
extern __declspec(selectany) const int g_rpcScrGivePlayerWeapon = 22;
// Handler RVA0x0001a700; semantic name not established.
// 0x000e6288
extern __declspec(selectany) const int g_rpcScrIgnored64 = 64;
// 0x000e6284
extern __declspec(selectany) const int g_rpcScrLinkVehicleToInterior = 65;
// 0x000e6280
extern __declspec(selectany) const int g_rpcScrDeathMessage = 55;
// 0x000e627c
extern __declspec(selectany) const int g_rpcScrAttachCameraToObject = 81;
// 0x000e6278
extern __declspec(selectany) const int g_rpcScrInterpolateCamera = 82;
// 0x000e6270
extern __declspec(selectany) const int g_rpcScrSetObjectMaterial = 84;
// 0x000e626c
extern __declspec(selectany) const int g_rpcScrStopObjectCameraCollision = 169;
// 0x000e6268
extern __declspec(selectany) const int g_rpcScrSetActorAnimation = 173;
// 0x000e6264
extern __declspec(selectany) const int g_rpcScrClearActorAnimations = 174;
// 0x000e6260
extern __declspec(selectany) const int g_rpcScrSetActorRotation = 175;
// 0x000e625c
extern __declspec(selectany) const int g_rpcScrSetActorPosition = 176;
// 0x000e6258
extern __declspec(selectany) const int g_rpcScrSetActorHealth = 178;
// Handler RVA0x0001dcc0; semantic name not established.
// 0x000e6254
extern __declspec(selectany) const int g_rpcScrSetPlayerVirtualWorld = 48;
// 0x000e6250
extern __declspec(selectany) const int g_rpcScrInitMenu = 76;
// 0x000e624c
extern __declspec(selectany) const int g_rpcScrShowMenu = 77;
// 0x000e6248
extern __declspec(selectany) const int g_rpcScrHideMenu = 78;
// 0x000e6430
extern __declspec(selectany) const int g_rpcScrSetPlayerArmor = 66;

// Small member functions the original defines in this file, ahead of the
// RPC handlers. Defined here (not inline in the headers) so the compiler
// inlines them into the handlers below and still emits one out-of-line copy.

// 0x00017c40
// Stops the camera colliding with the object (the camera passes through it).
void CObject::DisableCameraCollision()
{
    cameraCollisionDisabled = 1;
}

// 0x00017c50
// Clears only the entity and mode, retaining lock and offset state.
void CLocalPlayer::ClearSurfingEntityAndMode()
{
    m_state.surfingEntity = 0;
    m_state.surfingMode = 0;
}

// 0x00017c70
void CLocalPlayer::SetTeam(BYTE team)
{
    m_state.team = team;
}

// 0x00017ca0
// Accepts id 128 too, reading the DWORD at 0x400 past the end of the table.
DWORD CMenuPool::GetActiveState(BYTE id)
{
    if (id > 128)
        return 0;
    return active[id];
}

// 0x00017d00
CGangZonePool* CNetGame::GetGangZonePool()
{
    return pools->gangZones;
}

// 0x00017d10
// Changing the world clears the stop and requests-complete flags.
void CCustomModels::SetActiveVirtualWorld(DWORD world)
{
    if (m_nActiveVirtualWorld != world)
    {
        m_nActiveVirtualWorld = world;
        m_bStop = 0;
        m_bRequestsComplete = 0;
    }
}

// 0x00017d40
// Id of the object being edited.
WORD CObjectEdit::GetObjectId()
{
    return objectId;
}

// 0x00017d50
void ScrEnableStuntBonusForPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool enabled;
    stream.Read(enabled);
    g_pGame->EnableStuntBonus((BYTE)enabled);
}

// 0x00017de0
void ScrDisableVehicleCollisions(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool disabled = false;
    stream.Read(disabled);
    if (g_pNetGame)
        g_pNetGame->disableVehicleCollisions = (BYTE)disabled;
}

// 0x00017e40
// Not called.
void ScrUnused017950(RPCParameters* parameters)
{
    (void)parameters;
}

// 0x00017e50
void ScrSetPlayerShopName(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    char name[33];
    memset(name, 0, sizeof(name));
    stream.Read(name, 32);
    CPed* ped = g_pGame->GetPlayerPed();
    if (ped)
    {
        if (!strlen(name))
        {
            ped->SetBackendShoppingName(0);
            ped->LoadShoppingDataSubsection("");
        }
        else
        {
            ped->SetBackendShoppingName(name);
            ped->LoadShoppingDataSubsection(name);
        }
    }
}

// 0x00017f50
void ScrSetSpawnInfo(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    LocalSpawnInfo info;
    stream.Read((char*)&info, sizeof(info));
    pool->GetLocalPlayer()->SetSpawnInfo(&info);
}

// 0x00017ff0
void ScrRemovePlayerFromVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->GetPed()->ExitVehicle();
}

// 0x00018080
void ScrSetCameraBehindPlayer(RPCParameters* parameters)
{
    (void)parameters;
    g_pGame->GetCamera()->Restore();
}

// 0x00018090
void ScrResetPlayerMoney(RPCParameters* parameters)
{
    (void)parameters;
    g_pGame->ResetMoney();
}

// 0x000180a0
void ScrResetPlayerWeapons(RPCParameters* parameters)
{
    (void)parameters;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->GetPed()->ClearWeapons();
}

// 0x000180c0
void ScrIgnored125(RPCParameters* parameters)
{
    (void)parameters;
}

// 0x000180d0
void ScrForceClassSelection(RPCParameters* parameters)
{
    (void)parameters;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->ReturnToClassSelection();
}

// 0x000180f0
void ScrStopAudioStream(RPCParameters* parameters)
{
    (void)parameters;
    if (g_renderAudioStream)
        g_renderAudioStream->Stop(false);
}

// 0x00018110
void UnRegisterScriptRPCs(RakClientInterface* client)
{
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableVehicleCollisions));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrForceClassSelection));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachObjectToPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWantedLevel));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowTextDraw));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideTextDrawForPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTextDrawSetString));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneCreate));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneDestroy));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneFlash));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneStopFlash));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrApplyAnimation));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClearAnimations));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSpecialAction));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrEnableStuntBonusForPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerFightingStyle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerVelocity));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleVelocity));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWidescreen));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleTires));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerOpcode052C));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerOpcode03FD));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayCrimeReport));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerMapIcon));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemovePlayerMapIcon));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerAmmo));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetGravity));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleHealth));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachTrailerToVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDetachTrailerFromVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectPosition));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectRotation));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateExplosion));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowPlayerNametagForPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrMoveObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetNumberPlate));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTogglePlayerSpectating));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrIgnored125));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectatePlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectateVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrMoveVehicleComponent));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerShopName));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerDrunkLevel));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerArmedWeapon));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerAttachedObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayAudioStream));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopAudioStream));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemoveBuildingForPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetSpawnInfo));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerTeam));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerName));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSkin));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerPosition));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerPositionFindZ));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerHealth));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPutPlayerInVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemovePlayerFromVehicle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerColor));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisplayGametext));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerInterior));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerCameraPosition));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerCameraLookAt));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehiclePosition));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleZAngle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleParamsForPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetCameraBehindPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTogglePlayerControllable));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlaySound));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWorldBounds));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGivePlayerMoney));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerFacingAngle));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrResetPlayerMoney));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrResetPlayerWeapons));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGivePlayerWeapon));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrIgnored64));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrLinkVehicleToInterior));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDeathMessage));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachCameraToObject));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInterpolateCamera));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_textDrawClickRpc));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectMaterial));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopObjectCameraCollision));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorAnimation));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClearActorAnimations));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorRotation));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorPosition));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorHealth));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerVirtualWorld));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitMenu));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowMenu));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideMenu));
}

// 0x00018580
void ScrClearAnimations(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (pool)
    {
        CPed* ped = 0;
        if (id == pool->GetLocalId())
            ped = pool->GetLocalPlayer()->GetPed();
        else if (id < 1004 && pool->connected[id] && pool->players[id] && pool->players[id]->remote)
        {
            CRemotePlayer* remote = pool->players[id]->remote;
            ped = remote->GetPed();
            remote->m_state.scriptedAnimation = 0;
        }
        if (ped)
        {
            CMatrix matrix;
            ped->GetMatrix(&matrix);
            ped->Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
        }
    }
}

// 0x00018690
void ScrSetPlayerSpecialAction(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE action;
    stream.Read(action);
    CPlayerPool* players = g_pNetGame->GetPlayerPool();
    if (players)
        players->GetLocalPlayer()->SetSpecialAction(action);
}

// 0x00018740
void ScrSetPlayerFightingStyle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE style = 0;
    stream.Read(id);
    stream.Read(style);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (pool)
    {
        CPed* ped;
        if (id == pool->GetLocalId())
        {
            ped = pool->GetLocalPlayer()->GetPed();
        }
        else
        {
            if (id >= 1004 || !pool->connected[id])
                return;
            ped = (PLAYER_POOL_GET_PLAYER_AT(pool, id))->GetPed();
        }
        if (ped)
            ped->SetFightingStyle(style);
    }
}

// 0x00018850
void ScrSetPlayerVelocity(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CVector velocity;
    stream.Read(velocity.x);
    stream.Read(velocity.y);
    stream.Read(velocity.z);
    CPed* ped = g_pGame->GetPlayerPed();
    if (ped)
    {
        if (ped->IsOnGround())
            ped->SetFlags(ped->GetFlags() ^ 3);
        ped->SetSpeed(velocity);
    }
}

// 0x00018950
void ScrSetVehicleVelocity(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE type = 0;
    CVector velocity;
    stream.Read(type);
    stream.Read(velocity.x);
    stream.Read(velocity.y);
    stream.Read(velocity.z);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    CPed* ped = g_pGame->GetPlayerPed();
    if (ped && ped->IsInVehicle())
    {
        WORD id = pool->Find(ped->GetVehicle());
        if (id != 0xffff)
        {
            CVehicle* vehicle = VEHICLE_POOL_GET_AT(pool, id);
            if (vehicle)
            {
                if (type == 0)
                    vehicle->SetSpeed(velocity);
                else if (type == 1)
                    vehicle->SetTurnSpeed(velocity);
            }
        }
    }
}

// 0x00018ac0
void ScrSetPlayerWidescreen(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE enabled;
    stream.Read(enabled);
    g_pChat->AddDebugMessage(g_rpcWidescreenMessage, (int)enabled);
    Scripting::ProcessCommand(&g_rpcWidescreenCommand, (int)enabled);
}

// 0x00018b70
void ScrSetVehicleTires(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE tires;
    stream.Read(id);
    stream.Read(tires);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(pool, id);
    if (pool && vehicle)
        vehicle->SetTires(tires);
}

// 0x00018c50
void ScrPlayerOpcode052C(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    DWORD value;
    stream.Read(value);
    if (g_pGame->GetPlayerPed())
        Scripting::ProcessCommand(&g_rpcPlayerOpcode052cCommand, 0, value);
}

// 0x00018d00
void ScrPlayerOpcode03FD(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    DWORD value;
    stream.Read(value);
    if (g_pGame->GetPlayerPed())
        Scripting::ProcessCommand(&g_rpcPlayerOpcode03fdCommand, 0, value);
}

// 0x00018db0
void ScrSetPlayerDrunkLevel(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    DWORD level;
    stream.Read(level);
    CPed* ped = g_pGame->GetPlayerPed();
    if (ped)
        ped->SetDrunkLevel(level);
}

// 0x00018e50
void ScrSetPlayerArmedWeapon(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPed* ped = g_pGame->GetPlayerPed();
    if (!ped)
        return;
    int weapon;
    stream.Read(weapon);
    if (weapon >= 0 && weapon <= 46)
        ped->SetArmedWeapon(weapon, 0);
}

// 0x00018f00
void ScrSetPlayerAttachedObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    PedAccessoryState info;
    memset(&info, 0, sizeof(info));
    WORD player;
    int index;
    bool create;
    stream.Read(player);
    stream.Read(index);
    stream.Read(create);
    if (create)
        stream.Read((char*)&info, 52);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (!pool)
        return;
    CPed* ped;
    if (player == pool->GetLocalId())
        ped = pool->GetLocalPlayer()->GetPed();
    else
    {
        if (player >= 1004 || !pool->connected[player])
            return;
        CRemotePlayer* remote = pool->players[player] ? pool->players[player]->remote : 0;
        ped = remote->GetPed();
    }
    if (ped)
    {
        if (!create)
        {
            ped->DeleteAccessory(index);
        }
        else
        {
            ped->AddAccessory(index, &info);
        }
    }
}

// 0x00019050
void ScrPlayCrimeReport(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD unused;
    BOOL useVehicle = 0;
    int model = 0;
    DWORD color = 0, first = 0;
    CVector position;
    stream.Read(unused);
    stream.Read(useVehicle);
    stream.Read(model);
    stream.Read(color);
    stream.Read(first);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    // Native passes a pointer to the three-word vector, not its first DWORD.
    g_pGame->ApplyPreviewAnimation(first, (DWORD)&position, useVehicle, model, color);
}

// 0x00019190
void ScrSetPlayerSkin(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    int model = 0;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (!pool)
        return;
    int id;
    stream.Read(id);
    stream.Read(model);
    int skin = model;
    if (!GameIsPedModel(skin))
    {
        if (g_pChat)
            g_pChat->AddInfoMessage(g_rpcInvalidSkinWarning, skin);
        return;
    }
    if (id == pool->GetLocalId())
    {
        pool->GetLocalPlayer()->GetPed()->SetModelIndex(skin);
    }
    else if (pool->IsConnected(id))
    {
        CRemotePlayer* remote = pool->GetPlayer(id);
        if (remote->IsActive())
        {
            CPed* ped = pool->GetPlayer(id)->GetPed();
            if (ped)
                ped->SetModelIndex(skin);
        }
    }
}

// 0x00019320
void ScrSetPlayerPosition(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* players = g_pNetGame->GetPlayerPool();
    if (!players)
        return;
    CLocalPlayer* local = players->GetLocalPlayer();
    if (!local)
        return;
    CVector position;
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    local->m_state.surfingMode = 0;
    local->SetSurfingEntity(0, 0);
    local->GetPed()->Teleport(position.x, position.y, position.z);
}

// 0x00019440
void ScrSetPlayerPositionFindZ(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    CVector position;
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    position.z = g_pGame->FindGroundZ(position.x, position.y, position.z) + 1.5f;
    local->ClearSurfingState();
    local->GetPed()->Teleport(position.x, position.y, position.z);
}

// 0x00019550
void ScrSetPlayerHealth(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float health;
    stream.Read(health);
    local->GetPed()->SetHealth(health);
}

// 0x00019600
void ScrPutPlayerInVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE seat;
    stream.Read(id);
    stream.Read(seat);
    void* local1 = g_pNetGame;
    DWORD ref = ((CNetGame*)local1)->GetVehiclePool()->GetRef((int)id);
    CVehiclePool* vehiclePool = g_pNetGame->GetVehiclePool();
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehiclePool, id);
    if (ref && vehicle)
        g_pGame->GetPlayerPed()->PutIntoVehicle(ref, seat);
}

// 0x00019710
void ScrSetPlayerTeam(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    WORD id;
    BYTE team;
    stream.Read(id);
    stream.Read(team);
    if (id == pool->GetLocalId())
        pool->GetLocalPlayer()->SetTeam(team);
    else if (id <= 1004)
    {
        if (pool->players[id] && pool->players[id]->remote)
            pool->players[id]->remote->SetTeam(team);
    }
}

// 0x00019800
void ScrSetPlayerColor(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD player;
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    DWORD color;
    stream.Read(player);
    stream.Read(color);
    if (player == pool->GetLocalId())
        pool->GetLocalPlayer()->SetColor(color);
    // Native admits1004; adjacency beyond players[] remains unproven.
    else if (player <= 1004)
    {
        CPlayerInfo* info = pool->players[player];
        if (info && info->remote)
            info->remote->SetColor(color);
    }
}

// 0x000198f0
void ScrDisplayGametext(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    char text[256];
    memset(text, 0, sizeof(text));
    int style, time, length;
    stream.Read(style);
    stream.Read(time);
    stream.Read(length);
    if (length >= 1 && length <= 200)
    {
        stream.Read(text, length);
        text[length] = 0;
        g_pGame->DisplayGameText(text, time, style);
    }
}

// 0x00019a00
void ScrSetPlayerInterior(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE interior;
    stream.Read(interior);
    g_pGame->GetPlayerPed()->LinkToInterior(interior, TRUE);
}

// 0x00019aa0
void ScrSetPlayerCameraPosition(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CVector position;
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    CCamera* camera = g_pGame->GetCamera();
    camera->Set(position.x, position.y, position.z, 0.0f, 0.0f, 0.0f);
}

// 0x00019b70
void ScrSetPlayerCameraLookAt(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CVector position;
    BYTE style = 0;
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    stream.Read(style);
    if (style < 1 || style > 2)
        style = 2;
    CCamera* camera = g_pGame->GetCamera();
    camera->PointAt(position.x, position.y, position.z, style);
}

// 0x00019c70
void ScrSetVehiclePosition(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float x, y, z;
    stream.Read(id);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    if (g_pNetGame)
    {
        CVehiclePool* pool = g_pNetGame->GetVehiclePool();
        // The existence check fetches the pool again; the original does, and
        // that keeps the slot test in Get() from being folded away.
        if (pool && g_pNetGame->GetVehiclePool()->DoesExist(id))
            pool->Get(id)->Teleport(x, y, z);
    }
}

// 0x00019d80
void ScrSetVehicleZAngle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float angle;
    stream.Read(id);
    stream.Read(angle);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    if (pool && id < 2000 && pool->m_bNotEmpty[id])
        pool->m_pObjects[id]->SetRotation(angle);
}

// 0x00019e60
void ScrSetVehicleParamsForPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE objective, locked;
    stream.Read(id);
    stream.Read(objective);
    stream.Read(locked);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    if (pool)
        pool->AssignSpecialParams(id, objective, locked);
}

// 0x00019f30
void ScrLinkVehicleToInterior(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE interior;
    stream.Read(id);
    stream.Read(interior);
    g_pNetGame->GetVehiclePool()->ChangeInterior(id, interior);
}

// 0x00019ff0
void ScrAttachCameraToObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    if (pool->IsActive(id))
    {
        CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
        local->m_state.spectateProcessed = 1;
        CEntity* object = g_pNetGame->GetObjectPool()->Get(id);
        g_pGame->GetCamera()->Attach(object);
    }
}

// 0x0001a0f0
void ScrInterpolateCamera(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool move = true;
    CVector from, to;
    int time;
    BYTE mode;
    stream.Read(move);
    stream.Read(from.x);
    stream.Read(from.y);
    stream.Read(from.z);
    stream.Read(to.x);
    stream.Read(to.y);
    stream.Read(to.z);
    stream.Read(time);
    stream.Read(mode);
    if (mode < 1 || mode > 2)
        mode = 2;
    if (time > 0)
    {
        (g_pNetGame->GetPlayerPool()->GetLocalPlayer())->m_state.spectateProcessed = 1;
        if (move)
            g_pGame->GetCamera()->SetMoveVector(&from, &to, time, mode);
        else
            g_pGame->GetCamera()->SetTrackVector(&from, &to, time, mode);
    }
}

// 0x0001a290
void ScrTogglePlayerControllable(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE enabled;
    stream.Read(enabled);
    g_pGame->GetPlayerPed()->SetControllable(enabled);
}

// 0x0001a330
void ScrPlaySound(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int sound;
    float x, y, z;
    stream.Read(sound);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    CAudio* audio = g_pGame->GetAudio();
    audio->Play(sound, x, y, z);
}

// 0x0001a410
void ScrSetPlayerWorldBounds(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    stream.Read(*(DWORD*)&g_pNetGame->settings->worldBounds[0]);
    stream.Read(*(DWORD*)&g_pNetGame->settings->worldBounds[1]);
    stream.Read(*(DWORD*)&g_pNetGame->settings->worldBounds[2]);
    stream.Read(*(DWORD*)&g_pNetGame->settings->worldBounds[3]);
}

// 0x0001a500
void ScrGivePlayerMoney(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int amount;
    stream.Read(amount);
    g_pGame->IncreasePlayerMoney(amount);
}

// 0x0001a5a0
void ScrSetPlayerFacingAngle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float angle;
    stream.Read(angle);
    g_pGame->GetPlayerPed()->SetRotation(angle);
}

// 0x0001a640
void ScrGivePlayerWeapon(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int weapon, ammo;
    stream.Read(weapon);
    stream.Read(ammo);
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->GetPed()->GiveWeapon(weapon, ammo);
}

// 0x0001a700
void ScrIgnored64(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD ignored;
    stream.Read(ignored);
}

// 0x0001a790
void ScrSetPlayerMapIcon(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE id, icon, type;
    CVector position;
    DWORD color;
    stream.Read(id);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    stream.Read(icon);
    stream.Read(color);
    stream.Read(type);
    g_pNetGame->CreateMapIcon(id, position.x, position.y, position.z, icon, color, type);
}

// 0x0001a8b0
void ScrRemovePlayerMapIcon(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE id;
    stream.Read(id);
    g_pNetGame->RemoveMapIcon(id);
}

// 0x0001a950
void ScrApplyAnimation(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE libraryLength, nameLength;
    char library[256], name[256];
    float speed;
    bool loop, lockX, lockY, freeze;
    int time;
    memset(library, 0, sizeof(library));
    memset(name, 0, sizeof(name));
    stream.Read(id);
    stream.Read(libraryLength);
    stream.Read(library, libraryLength);
    stream.Read(nameLength);
    stream.Read(name, nameLength);
    stream.Read(speed);
    stream.Read(loop);
    stream.Read(lockX);
    stream.Read(lockY);
    stream.Read(freeze);
    stream.Read(time);
    library[libraryLength] = 0;
    name[nameLength] = 0;
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (pool)
    {
        CPed* ped;
        if (id == pool->GetLocalId())
            ped = pool->GetLocalPlayer()->GetPed();
        else
        {
            if (id >= 1004 || !pool->connected[id] || !pool->players[id] || !pool->players[id]->remote)
                return;
            CRemotePlayer* remote = pool->players[id]->remote;
            ped = remote->GetPed();
            remote->m_state.scriptedAnimation = 1;
        }
        if (ped)
            ped->ApplyAnimation(name, library, speed, loop, lockX, lockY, freeze, time);
    }
}

// 0x0001ab60
void ScrSetPlayerArmor(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float armour;
    stream.Read(armour);
    local->GetPed()->SetArmour(armour);
}

// 0x0001ac10
void ScrSetPlayerAmmo(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE weapon;
    WORD ammo;
    stream.Read(weapon);
    stream.Read(ammo);
    local->GetPed()->SetWeaponAmmo(weapon, ammo);
}

// 0x0001acd0
void ScrSetGravity(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float gravity;
    stream.Read(gravity);
    g_pGame->SetWorldGravity(gravity);
}

// 0x0001ad70
void ScrSetVehicleHealth(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float health;
    stream.Read(id);
    stream.Read(health);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    if (pool && id < 2000 && g_pNetGame->GetVehiclePool()->m_bNotEmpty[id])
    {
        CVehicle* vehicle = VEHICLE_POOL_GET_AT(pool, id);
        if (vehicle)
            vehicle->SetHealth(health);
    }
}

// 0x0001ae50
void ScrAttachTrailerToVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pNetGame->GetVehiclePool())
        return;
    WORD trailerId, tractorId;
    stream.Read(trailerId);
    stream.Read(tractorId);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    CVehicle *trailer = VEHICLE_POOL_GET_AT(pool, trailerId), *tractor = VEHICLE_POOL_GET_AT(pool, tractorId);
    if (trailer && tractor)
    {
        tractor->SetTrailer(trailer);
        tractor->AttachTrailer();
    }
}

// 0x0001af90
void ScrDetachTrailerFromVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    unsigned bits = parameters->numberOfBitsOfData;
    if (!g_pNetGame->GetVehiclePool())
        return;
    RakNet::BitStream stream(input, (int)bits / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CVehiclePool* vehiclePool = g_pNetGame->GetVehiclePool();
    CVehicle* vehicle = VEHICLE_POOL_GET_AT(vehiclePool, id);
    if (vehicle)
    {
        vehicle->DetachTrailer();
        vehicle->SetTrailer(0);
    }
}

// 0x0001b070
void ObjectReadMaterials(BYTE count, CObject* object, RakNet::BitStream* stream)
{
    DWORD color = 0;
    BYTE length = 0, type, index, size, fontSize, bold, alignment;
    WORD model;
    DWORD fontColor, backgroundColor;
    char dictionary[257], texture[257], font[257], text[2049];
    for (unsigned left = count; left; --left)
    {
        memset(dictionary, 0, sizeof(dictionary));
        memset(texture, 0, sizeof(texture));
        memset(font, 0, sizeof(font));
        memset(text, 0, sizeof(text));
        stream->Read(type);
        if (type == 1)
        {
            stream->Read(index);
            stream->Read(model);
            stream->Read(length);
            stream->Read(dictionary, length);
            stream->Read(length);
            stream->Read(texture, length);
            stream->Read(color);
            if (strlen(dictionary) < 32 && strlen(texture) < 32)
            {
                int materialModel = model;
                if (materialModel == 0xffff || materialModel > 20000)
                    materialModel = -1;
                if (object)
                    object->SetMaterial(materialModel, index, dictionary, texture, color);
            }
        }
        else if (type == 2)
        {
            stream->Read(index);
            stream->Read(size);
            stream->Read(length);
            stream->Read(font, length);
            stream->Read(fontSize);
            stream->Read(bold);
            stream->Read(fontColor);
            stream->Read(backgroundColor);
            stream->Read(alignment);
            StringCompressor::Instance()->DecodeString(text, 2048, stream, 0);
            if (strlen(font) < 32 && strlen(text) && object)
                object->SetMaterialText(index, text, size, font, fontSize, bold, fontColor, backgroundColor, alignment);
        }
    }
}

// 0x0001b340
void ScrCreateObject(RPCParameters* parameters)
{
    WORD id = 0xffff;
    int model = -1;
    CVector position = {0, 0, 0};
    CVector rotation = {0, 0, 0};
    float distance = 0;
    WORD vehicle = 0xffff, attachedObject = 0xffff;
    CVector offset = {0, 0, 0};
    CVector attachedRotation = {0, 0, 0};
    BYTE syncRotation = 0, materials = 0, noCameraCollision = 0;
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    stream.Read(id);
    stream.Read(model);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    stream.Read(rotation.x);
    stream.Read(rotation.y);
    stream.Read(rotation.z);
    stream.Read(distance);
    stream.Read(noCameraCollision);
    stream.Read(vehicle);
    stream.Read(attachedObject);
    if (vehicle != 0xffff || attachedObject != 0xffff)
    {
        stream.Read(offset.x);
        stream.Read(offset.y);
        stream.Read(offset.z);
        stream.Read(attachedRotation.x);
        stream.Read(attachedRotation.y);
        stream.Read(attachedRotation.z);
        stream.Read(syncRotation);
    }
    stream.Read(materials);
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    pool->Create(id, model, position, rotation, distance);
    CObject* object = (CObject*)pool->Get(id);
    if (vehicle != 0xffff)
    {
        if (object)
            object->SetAttachedVehicle(vehicle, &offset, &attachedRotation);
    }
    else if (attachedObject != 0xffff && object)
        object->SetAttachedObject(attachedObject, &offset, &attachedRotation, syncRotation);
    if (materials > 0)
        ObjectReadMaterials(materials, object, &stream);
    if (object && noCameraCollision)
        ((BYTE*)object)[0x53] = 1;
}

// 0x0001b6a0
void ScrSetObjectMaterial(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    WORD id;
    stream.Read(id);
    CObject* object = (CObject*)pool->Get(id);
    char dictionary[257], texture[257], font[257], text[2049];
    memset(dictionary, 0, sizeof(dictionary));
    memset(texture, 0, sizeof(texture));
    memset(font, 0, sizeof(font));
    memset(text, 0, sizeof(text));
    BYTE length = 0, type, index, size, fontSize, bold, alignment;
    DWORD color = 0, fontColor, backgroundColor;
    WORD model;
    stream.Read(type);
    if (type == 1)
    {
        stream.Read(index);
        stream.Read(model);
        stream.Read(length);
        stream.Read(dictionary, length);
        stream.Read(length);
        stream.Read(texture, length);
        stream.Read(color);
        if (strlen(dictionary) < 32 && strlen(texture) < 32)
        {
            int materialModel = model;
            if (materialModel == 0xffff)
                materialModel = -1;
            if (object)
                object->SetMaterial(materialModel, index, dictionary, texture, color);
        }
    }
    else if (type == 2)
    {
        stream.Read(index);
        stream.Read(size);
        stream.Read(length);
        stream.Read(font, length);
        stream.Read(fontSize);
        stream.Read(bold);
        stream.Read(fontColor);
        stream.Read(backgroundColor);
        stream.Read(alignment);
        StringCompressor::Instance()->DecodeString(text, 2048, &stream, 0);
        if (strlen(font) < 32 && strlen(text) && object)
            object->SetMaterialText(index, text, size, font, fontSize, bold, fontColor, backgroundColor, alignment);
    }
}

// 0x0001ba10
void ScrSetObjectPosition(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float x, y, z, rotation;
    stream.Read(id);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(rotation);
    CEntity* object = g_pNetGame->GetObjectPool()->Get(id);
    if (object)
        object->Teleport(x, y, z);
}

// 0x0001bb20
void ScrSetObjectRotation(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    CVector rotation;
    stream.Read(id);
    stream.Read(rotation.x);
    stream.Read(rotation.y);
    stream.Read(rotation.z);
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    if (pool)
    {
        CObject* object = (CObject*)pool->Get(id);
        if (object)
            object->SetRotation(&rotation);
    }
}

// 0x0001bc20
void ScrDestroyObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CObjectPool* pool = g_pNetGame->GetObjectPool();
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    CEntity* object = pool->Get(id);
    if (object)
    {
        if (local && local->GetSurfingEntity() == object)
        {
            local->ClearSurfingEntityAndMode();
        }
        pool->Delete(id);
    }
}

// 0x0001bd10
void ScrCreateExplosion(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    float x, y, z, radius;
    int type;
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(type);
    stream.Read(radius);
    // Preserve native descriptor "fffii" despite its double-promoted radius argument.
    Scripting::ProcessCommand(&g_rpcExplosionCommand, x, y, z, type, radius);
}

// 0x0001be20
void ScrShowPlayerNametagForPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE show;
    stream.Read(id);
    stream.Read(show);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (id < 1004 && g_pNetGame->GetPlayerPool()->connected[id])
        pool->GetPlayer(id)->ShowNameTag(show);
}

// 0x0001bf00
void ScrMoveObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float fromX, fromY, fromZ, x, y, z, speed, rx, ry, rz;
    stream.Read(id);
    stream.Read(fromX);
    stream.Read(fromY);
    stream.Read(fromZ);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(speed);
    stream.Read(rx);
    stream.Read(ry);
    stream.Read(rz);
    CObjectEdit* edit = g_deviceObjectEdit;
    if (edit && edit->enabled && edit->GetObjectId() == id)
        return;
    CObject* object = (CObject*)g_pNetGame->GetObjectPool()->Get(id);
    if (object)
        object->Move(x, y, z, speed, rx, ry, rz);
}

// 0x0001c0b0
void ScrStopObject(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CObject* object = (CObject*)g_pNetGame->GetObjectPool()->Get(id);
    if (object)
        object->Stop();
}

// 0x0001c170
void ScrStopObjectCameraCollision(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CEntity* object = g_pNetGame->GetObjectPool()->Get(id);
    if (object)
        ((CObject*)object)->DisableCameraCollision();
}

// 0x0001c230
void ScrSetNumberPlate(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BYTE length = 0;
    char text[33];
    memset(text, 0, sizeof(text));
    WORD id;
    stream.Read(id);
    stream.Read(length);
    if (length <= 32)
    {
        stream.Read(text, length);
        CVehiclePool* pool = g_pNetGame->GetVehiclePool();
        if (pool && id < 2000 && pool->m_bNotEmpty[id])
            pool->m_pObjects[id]->SetLicensePlateText(text);
    }
}

// 0x0001c350
void ScrTogglePlayerSpectating(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    BOOL enabled;
    stream.Read(enabled);
    pool->GetLocalPlayer()->ToggleSpectating(enabled);
}

// 0x0001c400
void ScrPlayerSpectatePlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE mode;
    stream.Read(id);
    stream.Read(mode);
    switch (mode)
    {
        case 3:
            mode = 14;
            break;
        case 2:
            mode = 15;
            break;
        default:
            mode = 4;
    }
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->m_state.spectateCameraMode = mode;
    local->SpectatePlayer(id);
}

// 0x0001c4e0
void ScrPlayerSpectateVehicle(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    BYTE mode;
    stream.Read(id);
    stream.Read(mode);
    switch (mode)
    {
        case 3:
            mode = 14;
            break;
        case 2:
            mode = 15;
            break;
        default:
            mode = 3;
    }
    CLocalPlayer* local = g_pNetGame->GetPlayerPool()->GetLocalPlayer();
    local->m_state.spectateCameraMode = mode;
    local->SpectateVehicle(id);
}

// 0x0001c5c0
void ScrMoveVehicleComponent(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CVehiclePool* pool = g_pNetGame->GetVehiclePool();
    if (!pool)
        return;
    WORD id, component;
    stream.Read(id);
    stream.Read(component);
    if (!pool->DoesExist(id))
        return;
    CVehicle* vehicle = pool->m_pObjects[id];
    vehicle->RemoveComponent(component);
}

// 0x0001c6a0
void ScrAttachObjectToPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id, player;
    float x, y, z, rx, ry, rz;
    stream.Read(id);
    stream.Read(player);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(rx);
    stream.Read(ry);
    stream.Read(rz);
    CObject* object = (CObject*)g_pNetGame->GetObjectPool()->Get(id);
    if (!object)
        return;
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    if (player == pool->GetLocalId())
    {
        CPed* ped = pool->GetLocalPlayer()->GetPed();
        Scripting::ProcessCommand(&g_rpcAttachObjectToPlayerCommand, object->m_nHandle, ped->m_nHandle, x, y, z, rx, ry, rz);
    }
    else
    {
        CRemotePlayer* remote = pool->GetPlayer(player);
        if (!remote)
            return;
        Scripting::ProcessCommand(&g_rpcAttachObjectToPlayerCommand, object->m_nHandle, remote->GetPed()->m_nHandle, x, y, z, rx, ry, rz);
    }
}

// 0x0001c870
void ScrInitMenu(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pNetGame)
        return;
    CMenuPool* pool = g_pNetGame->GetMenuPool();
    BYTE id;
    DWORD twoColumns;
    static char text[257];
    float x, y, width1, width2 = 0;
    DWORD interaction[16];
    stream.Read(id);
    stream.Read(twoColumns);
    memset(text, 0, sizeof(text));
    stream.Read(text, 32);
    stream.Read(x);
    stream.Read(y);
    stream.Read(width1);
    if (twoColumns)
        stream.Read(width2);
    stream.Read(interaction[0]);
    for (int i = 1; i < 13; i++)
        stream.Read(interaction[i]);
    if (pool->GetActiveState(id))
        pool->Delete(id);
    CMenu* menu = pool->Create(id, x, y, (BYTE)((BYTE)twoColumns + 1), width1, width2, interaction);
    if (!menu)
        return;
    menu->SetTitle(text);
    memset(text, 0, sizeof(text));
    stream.Read(text, 32);
    menu->SetColumnTitle(0, text);
    BYTE count;
    stream.Read(count);
    if (count > 12)
        return;
    for (BYTE row = 0; row < count; row++)
    {
        memset(text, 0, sizeof(text));
        stream.Read(text, 32);
        menu->AddItem(0, row, text);
    }
    if (twoColumns)
    {
        memset(text, 0, sizeof(text));
        stream.Read(text, 32);
        menu->SetColumnTitle(1, text);
        stream.Read(count);
        if (count > 12)
            return;
        for (BYTE row = 0; row < count; row++)
        {
            memset(text, 0, sizeof(text));
            stream.Read(text, 32);
            menu->AddItem(1, row, text);
        }
    }
}

// 0x0001cb90
void ScrShowMenu(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pNetGame)
        return;
    BYTE id;
    stream.Read(id);
    g_pNetGame->GetMenuPool()->Show(id);
}

// 0x0001cc40
void ScrHideMenu(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pNetGame)
        return;
    BYTE id;
    stream.Read(id);
    g_pNetGame->GetMenuPool()->Hide(id);
}

// 0x0001ccf0
void ScrSetPlayerWantedLevel(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    if (!g_pGame)
        return;
    BYTE level;
    stream.Read(level);
    g_pGame->SetWantedLevel(level);
}

// 0x0001cd90
void ScrShowTextDraw(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD length = 0;
    CTextDrawPool* pool = g_pNetGame->GetTextDrawPool();
    if (pool)
    {
        WORD id;
        TextDrawTransmit info;
        char text[800];
        stream.Read(id);
        stream.Read((char*)&info, 63);
        stream.Read(length);
        if (length >= 800)
        {
            if (g_pChat)
                g_pChat->AddInfoMessage(g_rpcLargeTextDrawWarning, (unsigned)length);
        }
        else
        {
            stream.Read(text, length);
            text[length] = 0;
            pool->Create(id, &info, text);
        }
    }
}

// 0x0001cec0
void ScrHideTextDrawForPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CTextDrawPool* pool = g_pNetGame->GetTextDrawPool();
    if (pool)
    {
        WORD id;
        stream.Read(id);
        pool->Delete(id);
    }
}

// 0x0001cf70
void ScrTextDrawSetString(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD length = 0;
    CTextDrawPool* pool = g_pNetGame->GetTextDrawPool();
    if (pool)
    {
        WORD id;
        char text[800];
        stream.Read(id);
        stream.Read(length);
        // Native accepts800 and writes its terminator one byte beyond this buffer.
        if (length <= 800)
        {
            stream.Read(text, length);
            text[length] = 0;
            CTextDraw* draw = pool->Get(id);
            if (draw)
                draw->SetText(text);
        }
    }
}

// 0x0001d080
void ScrGangZoneCreate(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CGangZonePool* zones = g_pNetGame->GetGangZonePool();
    if (zones)
    {
        WORD id;
        float minX, minY, maxX, maxY;
        DWORD color;
        stream.Read(id);
        stream.Read(minX);
        stream.Read(minY);
        stream.Read(maxX);
        stream.Read(maxY);
        stream.Read(color);
        zones->Create(id, minX, minY, maxX, maxY, color);
    }
}

// 0x0001d1a0
void ScrGangZoneDestroy(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CGangZonePool* zones = g_pNetGame->GetGangZonePool();
    if (zones)
    {
        WORD id;
        stream.Read(id);
        zones->Delete(id);
    }
}

// 0x0001d250
void ScrGangZoneFlash(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CGangZonePool* zones = g_pNetGame->GetGangZonePool();
    if (zones)
    {
        WORD id;
        DWORD color;
        stream.Read(id);
        stream.Read(color);
        zones->StartFlashing(id, color);
    }
}

// 0x0001d310
void ScrGangZoneStopFlash(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CGangZonePool* zones = g_pNetGame->GetGangZonePool();
    if (zones)
    {
        WORD id;
        stream.Read(id);
        zones->StopFlashing(id);
    }
}

// 0x0001d3c0
void ScrPlayAudioStream(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    char url[257];
    memset(url, 0, sizeof(url));
    BYTE length = 0;
    CVector position = {0, 0, 0};
    float radius = 0;
    bool spatial = false;
    stream.Read(length);
    stream.Read(url, length);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    stream.Read(radius);
    stream.Read(*(BYTE*)&spatial);
    if (g_renderAudioStream)
        g_renderAudioStream->Play(url, position.x, position.y, position.z, radius, spatial);
}

// 0x0001d530
void ScrRemoveBuildingForPlayer(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    int model = 0;
    float x = 0, y = 0, z = 0, radius = 0;
    stream.Read(model);
    stream.Read(x);
    stream.Read(y);
    stream.Read(z);
    stream.Read(radius);
    GameRemoveBuilding(model, x, y, z, radius);
}

// 0x0001d650
void ClickTextDraw(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool enabled = false;
    DWORD color = 0;
    stream.Read(enabled);
    stream.Read(color);
    if (g_renderObjectSelection && g_renderObjectSelection->enabled)
        g_renderObjectSelection->Enable(FALSE);
    CObjectEdit* edit = g_deviceObjectEdit;
    if (edit && edit->enabled)
        edit->Disable(FALSE);
    if (enabled)
    {
        if (g_renderTextDrawSelection)
            g_renderTextDrawSelection->Enable(color);
    }
    else if (g_renderTextDrawSelection)
        g_renderTextDrawSelection->Disable();
}

// 0x0001d750
void ScrSetActorAnimation(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CActorPool* pool = g_pNetGame->GetActorPool();
    if (pool)
    {
        char library[256];
        memset(library, 0, sizeof(library));
        char name[256];
        memset(name, 0, sizeof(name));
        BYTE libraryLength, nameLength;
        WORD id;
        float speed;
        bool loop, lockX, lockY, freeze;
        int time;
        stream.Read(id);
        stream.Read(libraryLength);
        stream.Read(library, libraryLength);
        stream.Read(nameLength);
        stream.Read(name, nameLength);
        stream.Read(speed);
        stream.Read(loop);
        stream.Read(lockX);
        stream.Read(lockY);
        stream.Read(freeze);
        stream.Read(time);
        library[libraryLength] = 0;
        name[nameLength] = 0;
        CActor* actor = pool->Get(id);
        if (actor)
            actor->PerformAnimation(name, library, speed, loop, lockX, lockY, freeze, time);
    }
}

// 0x0001d930
void ScrClearActorAnimations(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    stream.Read(id);
    CActorPool* pool = g_pNetGame->GetActorPool();
    if (pool)
    {
        CActor* actor = pool->Get(id);
        if (actor)
            actor->ClearTasks();
    }
}

// 0x0001d9f0
void ScrSetActorRotation(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float angle;
    stream.Read(id);
    stream.Read(angle);
    CActorPool* pool = g_pNetGame->GetActorPool();
    if (pool)
    {
        CActor* actor = pool->Get(id);
        if (actor)
            actor->SetRotation(angle);
    }
}

// 0x0001dad0
void ScrSetActorPosition(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    CVector position;
    stream.Read(id);
    stream.Read(position.x);
    stream.Read(position.y);
    stream.Read(position.z);
    CActorPool* pool = g_pNetGame->GetActorPool();
    if (pool)
    {
        CActor* actor = pool->Get(id);
        if (actor)
            actor->Teleport(position.x, position.y, position.z);
    }
}

// 0x0001dbe0
void ScrSetActorHealth(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    WORD id;
    float health;
    stream.Read(id);
    stream.Read(health);
    CActorPool* pool = g_pNetGame->GetActorPool();
    if (pool)
    {
        CActor* actor = pool->Get(id);
        if (actor)
            actor->SetHealth(health);
    }
}

// 0x0001dcc0
void ScrSetPlayerVirtualWorld(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    DWORD value = 0;
    stream.Read(value);
    if (g_customModels)
        g_customModels->SetActiveVirtualWorld(value);
}

// 0x0001dd70
void ScrDeathMessage(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    WORD killer, victim;
    BYTE weapon;
    stream.Read(killer);
    stream.Read(victim);
    stream.Read(weapon);
    if (victim == 0xffff)
        return;
    const char* killerName;
    DWORD killerColor;
    const char* victimName;
    DWORD victimColor;
    if (killer == 0xffff)
    {
        killerName = 0;
        killerColor = 0;
    }
    else if (pool->GetLocalId() == killer)
    {
        killerName = pool->GetLocalPlayerName();
        killerColor = pool->GetLocalPlayer()->GetColorAsARGB();
    }
    else if (killer < 1004 && pool->connected[killer])
    {
        killerName = pool->GetName(killer);
        killerColor = pool->GetPlayer(killer)->GetColorAsARGB();
    }
    else
    {
        killerName = 0;
        killerColor = 0;
    }
    if (pool->GetLocalId() == victim)
    {
        victimName = pool->GetLocalPlayerName();
        victimColor = pool->local->GetColorAsARGB();
    }
    else
    {
        DWORD connected = 0;
        if (victim < 1004)
            connected = pool->connected[victim];
        if (connected)
        {
            victimName = pool->GetName(victim);
            victimColor = (PLAYER_POOL_GET_PLAYER_AT(pool, victim))->GetColorAsARGB();
        }
        else
        {
            victimName = 0;
            victimColor = 0;
        }
    }
    if (g_deviceDeathWindow)
        g_deviceDeathWindow->AddMessage(killerName, victimName, killerColor, victimColor, weapon);
}

// 0x0001df60
void CPlayerInfo::SetName(const char* text)
{
    name.assign(text, strlen(text));
}

// 0x0001df90
// Accepts id 1004 as well (one past the last player slot); empty slots are skipped.
void CPlayerPool::SetName(WORD player, const char* text)
{
    if (player <= 1004 && players[player])
        players[player]->SetName(text);
}

// 0x0001dfd0
void ScrSetPlayerName(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    CPlayerPool* pool = g_pNetGame->GetPlayerPool();
    WORD id;
    BYTE length, status;
    char name[25];
    stream.Read(id);
    stream.Read(length);
    if (length > 24)
        return;
    stream.Read(name, length);
    stream.Read(status);
    name[length] = 0;
    if (status == 1)
        pool->SetName(id, name);
    if (pool->GetLocalId() == id)
        pool->SetLocalPlayerName(name);
}

// 0x0001e130
void RegisterScriptRPCs(RakClientInterface* client)
{
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableVehicleCollisions), ScrDisableVehicleCollisions);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerMapIcon), ScrSetPlayerMapIcon);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemovePlayerMapIcon), ScrRemovePlayerMapIcon);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerAmmo), ScrSetPlayerAmmo);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetGravity), ScrSetGravity);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleHealth), ScrSetVehicleHealth);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachTrailerToVehicle), ScrAttachTrailerToVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDetachTrailerFromVehicle), ScrDetachTrailerFromVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateObject), ScrCreateObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectPosition), ScrSetObjectPosition);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectRotation), ScrSetObjectRotation);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDestroyObject), ScrDestroyObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrCreateExplosion), ScrCreateExplosion);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowPlayerNametagForPlayer), ScrShowPlayerNametagForPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrMoveObject), ScrMoveObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopObject), ScrStopObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetNumberPlate), ScrSetNumberPlate);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTogglePlayerSpectating), ScrTogglePlayerSpectating);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrIgnored125), ScrIgnored125);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectatePlayer), ScrPlayerSpectatePlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectateVehicle), ScrPlayerSpectateVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrMoveVehicleComponent), ScrMoveVehicleComponent);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrForceClassSelection), ScrForceClassSelection);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachObjectToPlayer), ScrAttachObjectToPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWantedLevel), ScrSetPlayerWantedLevel);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowTextDraw), ScrShowTextDraw);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideTextDrawForPlayer), ScrHideTextDrawForPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTextDrawSetString), ScrTextDrawSetString);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneCreate), ScrGangZoneCreate);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneDestroy), ScrGangZoneDestroy);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneFlash), ScrGangZoneFlash);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGangZoneStopFlash), ScrGangZoneStopFlash);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrApplyAnimation), ScrApplyAnimation);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClearAnimations), ScrClearAnimations);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSpecialAction), ScrSetPlayerSpecialAction);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrEnableStuntBonusForPlayer), ScrEnableStuntBonusForPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerFightingStyle), ScrSetPlayerFightingStyle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerVelocity), ScrSetPlayerVelocity);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleVelocity), ScrSetVehicleVelocity);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWidescreen), ScrSetPlayerWidescreen);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleTires), ScrSetVehicleTires);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerOpcode052C), ScrPlayerOpcode052C);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerOpcode03FD), ScrPlayerOpcode03FD);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayCrimeReport), ScrPlayCrimeReport);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetSpawnInfo), ScrSetSpawnInfo);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerTeam), ScrSetPlayerTeam);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerSkin), ScrSetPlayerSkin);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerName), ScrSetPlayerName);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerPosition), ScrSetPlayerPosition);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerPositionFindZ), ScrSetPlayerPositionFindZ);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerHealth), ScrSetPlayerHealth);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPutPlayerInVehicle), ScrPutPlayerInVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemovePlayerFromVehicle), ScrRemovePlayerFromVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerColor), ScrSetPlayerColor);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisplayGametext), ScrDisplayGametext);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerInterior), ScrSetPlayerInterior);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerCameraPosition), ScrSetPlayerCameraPosition);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerCameraLookAt), ScrSetPlayerCameraLookAt);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehiclePosition), ScrSetVehiclePosition);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleZAngle), ScrSetVehicleZAngle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetVehicleParamsForPlayer), ScrSetVehicleParamsForPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetCameraBehindPlayer), ScrSetCameraBehindPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrTogglePlayerControllable), ScrTogglePlayerControllable);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlaySound), ScrPlaySound);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerWorldBounds), ScrSetPlayerWorldBounds);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGivePlayerMoney), ScrGivePlayerMoney);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerFacingAngle), ScrSetPlayerFacingAngle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrResetPlayerMoney), ScrResetPlayerMoney);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrResetPlayerWeapons), ScrResetPlayerWeapons);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrGivePlayerWeapon), ScrGivePlayerWeapon);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrIgnored64), ScrIgnored64);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrLinkVehicleToInterior), ScrLinkVehicleToInterior);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerArmor), ScrSetPlayerArmor);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDeathMessage), ScrDeathMessage);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerShopName), ScrSetPlayerShopName);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerDrunkLevel), ScrSetPlayerDrunkLevel);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerArmedWeapon), ScrSetPlayerArmedWeapon);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerAttachedObject), ScrSetPlayerAttachedObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayAudioStream), ScrPlayAudioStream);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopAudioStream), ScrStopAudioStream);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrRemoveBuildingForPlayer), ScrRemoveBuildingForPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachCameraToObject), ScrAttachCameraToObject);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInterpolateCamera), ScrInterpolateCamera);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_textDrawClickRpc), ClickTextDraw);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetObjectMaterial), ScrSetObjectMaterial);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrStopObjectCameraCollision), ScrStopObjectCameraCollision);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorAnimation), ScrSetActorAnimation);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrClearActorAnimations), ScrClearActorAnimations);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorRotation), ScrSetActorRotation);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorPosition), ScrSetActorPosition);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetActorHealth), ScrSetActorHealth);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrSetPlayerVirtualWorld), ScrSetPlayerVirtualWorld);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitMenu), ScrInitMenu);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowMenu), ScrShowMenu);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideMenu), ScrHideMenu);
}
