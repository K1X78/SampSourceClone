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
// 0x00118288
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
void ScrRpc125(RPCParameters* parameters);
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
void ScrRpc64(RPCParameters* parameters);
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
void ScrRpc48(RPCParameters* parameters);
void ScrDeathMessage(RPCParameters* parameters);
void ScrSetPlayerName(RPCParameters* parameters);
void RegisterScriptRPCs(RakClientInterface* client);
// 0x001182b0
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcPlayerOpcode052cCommand = {0x52c, "ii"}
;
// 0x001182c4
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcPlayerOpcode03fdCommand = {0x3fd, "ii"}
;
// Native is a bare RET; this empty body is recovered behavior, not a stub.
// 0x00118274
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcWidescreenCommand = {0x2a3, "i"}
;
// 0x0011844c
extern __declspec(selectany) const char g_rpcWidescreenMessage[] = "Widescreen = %i";
// 0x0011845c
extern __declspec(selectany) const char g_rpcInvalidSkinWarning[] = "Warning: SetPlayerSkin %d isn't a valid ped model.";
// 0x0011829c
extern __declspec(selectany) const Scripting::OpcodeInfo g_rpcExplosionCommand = {0x948, "fffii"}
;
// 0x00118494
extern __declspec(selectany) const char g_rpcLargeTextDrawWarning[] = "Warning: ignoring large TextDraw size=%u";
// 0x00118448
extern __declspec(selectany) const int g_rpcScrDisableVehicleCollisions = 167;
// 0x00118444
extern __declspec(selectany) const int g_rpcScrForceClassSelection = 74;
// 0x00118440
extern __declspec(selectany) const int g_rpcScrAttachObjectToPlayer = 75;
// 0x0011843c
extern __declspec(selectany) const int g_rpcScrInitMenu = 76;
// 0x00118438
extern __declspec(selectany) const int g_rpcScrShowMenu = 77;
// 0x00118434
extern __declspec(selectany) const int g_rpcScrHideMenu = 78;
// 0x00118430
extern __declspec(selectany) const int g_rpcScrSetPlayerWantedLevel = 133;
// 0x0011842c
extern __declspec(selectany) const int g_rpcScrShowTextDraw = 134;
// 0x00118428
extern __declspec(selectany) const int g_rpcScrHideTextDrawForPlayer = 135;
// 0x00118424
extern __declspec(selectany) const int g_rpcScrTextDrawSetString = 105;
// 0x00118420
extern __declspec(selectany) const int g_rpcScrGangZoneCreate = 108;
// 0x0011841c
extern __declspec(selectany) const int g_rpcScrGangZoneDestroy = 120;
// 0x00118418
extern __declspec(selectany) const int g_rpcScrGangZoneFlash = 121;
// 0x00118414
extern __declspec(selectany) const int g_rpcScrGangZoneStopFlash = 85;
// 0x00118410
extern __declspec(selectany) const int g_rpcScrApplyAnimation = 86;
// 0x0011840c
extern __declspec(selectany) const int g_rpcScrClearAnimations = 87;
// 0x00118408
extern __declspec(selectany) const int g_rpcScrSetPlayerSpecialAction = 88;
// 0x00118404
extern __declspec(selectany) const int g_rpcScrEnableStuntBonusForPlayer = 104;
// 0x00118400
extern __declspec(selectany) const int g_rpcScrSetPlayerFightingStyle = 89;
// 0x001183fc
extern __declspec(selectany) const int g_rpcScrSetPlayerVelocity = 90;
// 0x001183f8
extern __declspec(selectany) const int g_rpcScrSetVehicleVelocity = 91;
// 0x001183f4
extern __declspec(selectany) const int g_rpcScrSetPlayerWidescreen = 111;
// 0x001183f0
extern __declspec(selectany) const int g_rpcScrSetVehicleTires = 98;
// Handler RVA0x00018750; semantic name not established.
// 0x001183ec
extern __declspec(selectany) const int g_rpcUnknown001183EC = 92;
// Handler RVA0x00018800; semantic name not established.
// 0x001183e8
extern __declspec(selectany) const int g_rpcUnknown001183E8 = 150;
// 0x001183e4
extern __declspec(selectany) const int g_rpcScrPlayCrimeReport = 112;
// 0x001183e0
extern __declspec(selectany) const int g_rpcScrSetPlayerMapIcon = 56;
// 0x001183dc
extern __declspec(selectany) const int g_rpcScrRemovePlayerMapIcon = 144;
// 0x001183d8
extern __declspec(selectany) const int g_rpcScrSetPlayerAmmo = 145;
// 0x001183d4
extern __declspec(selectany) const int g_rpcScrSetGravity = 146;
// 0x001183d0
extern __declspec(selectany) const int g_rpcScrSetVehicleHealth = 147;
// 0x001183cc
extern __declspec(selectany) const int g_rpcScrAttachTrailerToVehicle = 148;
// 0x001183c8
extern __declspec(selectany) const int g_rpcScrDetachTrailerFromVehicle = 149;
// 0x001183c4
extern __declspec(selectany) const int g_rpcScrCreateObject = 44;
// 0x001183c0
extern __declspec(selectany) const int g_rpcScrSetObjectPosition = 45;
// 0x001183bc
extern __declspec(selectany) const int g_rpcScrSetObjectRotation = 46;
// 0x00117694
extern __declspec(selectany) const int g_rpcScrDestroyObject = 47;
// 0x001183b8
extern __declspec(selectany) const int g_rpcScrCreateExplosion = 79;
// 0x001183b4
extern __declspec(selectany) const int g_rpcScrShowPlayerNametagForPlayer = 80;
// 0x001183b0
extern __declspec(selectany) const int g_rpcScrMoveObject = 99;
// 0x001183ac
extern __declspec(selectany) const int g_rpcScrStopObject = 122;
// 0x001183a8
extern __declspec(selectany) const int g_rpcScrSetNumberPlate = 123;
// 0x001183a4
extern __declspec(selectany) const int g_rpcScrTogglePlayerSpectating = 124;
// Handler RVA0x00017bd0; semantic name not established.
// 0x001183a0
extern __declspec(selectany) const int g_rpcUnknown001183A0 = 125;
// 0x0011839c
extern __declspec(selectany) const int g_rpcScrPlayerSpectatePlayer = 126;
// 0x00118398
extern __declspec(selectany) const int g_rpcScrPlayerSpectateVehicle = 127;
// 0x00118394
extern __declspec(selectany) const int g_rpcScrMoveVehicleComponent = 57;
// 0x00118390
extern __declspec(selectany) const int g_rpcScrSetPlayerShopName = 33;
// 0x0011838c
extern __declspec(selectany) const int g_rpcScrSetPlayerDrunkLevel = 35;
// 0x00118388
extern __declspec(selectany) const int g_rpcScrSetPlayerArmedWeapon = 67;
// 0x00118384
extern __declspec(selectany) const int g_rpcScrSetPlayerAttachedObject = 113;
// 0x00118380
extern __declspec(selectany) const int g_rpcScrPlayAudioStream = 41;
// 0x0011837c
extern __declspec(selectany) const int g_rpcScrStopAudioStream = 42;
// 0x00118378
extern __declspec(selectany) const int g_rpcScrRemoveBuildingForPlayer = 43;
// 0x00118374
extern __declspec(selectany) const int g_rpcScrSetSpawnInfo = 68;
// 0x00118370
extern __declspec(selectany) const int g_rpcScrSetPlayerTeam = 69;
// 0x0011836c
extern __declspec(selectany) const int g_rpcScrSetPlayerName = 11;
// 0x00118368
extern __declspec(selectany) const int g_rpcScrSetPlayerSkin = 153;
// 0x00118364
extern __declspec(selectany) const int g_rpcScrSetPlayerPosition = 12;
// 0x00118360
extern __declspec(selectany) const int g_rpcScrSetPlayerPositionFindZ = 13;
// 0x0011835c
extern __declspec(selectany) const int g_rpcScrSetPlayerHealth = 14;
// 0x00118358
extern __declspec(selectany) const int g_rpcScrPutPlayerInVehicle = 70;
// 0x00118354
extern __declspec(selectany) const int g_rpcScrRemovePlayerFromVehicle = 71;
// 0x00118350
extern __declspec(selectany) const int g_rpcScrSetPlayerColor = 72;
// 0x0011834c
extern __declspec(selectany) const int g_rpcScrDisplayGametext = 73;
// 0x00118348
extern __declspec(selectany) const int g_rpcScrSetPlayerInterior = 156;
// 0x00118344
extern __declspec(selectany) const int g_rpcScrSetPlayerCameraPosition = 157;
// 0x00118340
extern __declspec(selectany) const int g_rpcScrSetPlayerCameraLookAt = 158;
// 0x0011833c
extern __declspec(selectany) const int g_rpcScrSetVehiclePosition = 159;
// 0x00118338
extern __declspec(selectany) const int g_rpcScrSetVehicleZAngle = 160;
// 0x00118334
extern __declspec(selectany) const int g_rpcScrSetVehicleParamsForPlayer = 161;
// 0x00118330
extern __declspec(selectany) const int g_rpcScrSetCameraBehindPlayer = 162;
// 0x0011832c
extern __declspec(selectany) const int g_rpcScrTogglePlayerControllable = 15;
// 0x00118328
extern __declspec(selectany) const int g_rpcScrPlaySound = 16;
// 0x00118324
extern __declspec(selectany) const int g_rpcScrSetPlayerWorldBounds = 17;
// 0x00118320
extern __declspec(selectany) const int g_rpcScrGivePlayerMoney = 18;
// 0x0011831c
extern __declspec(selectany) const int g_rpcScrSetPlayerFacingAngle = 19;
// 0x00118318
extern __declspec(selectany) const int g_rpcScrResetPlayerMoney = 20;
// 0x00118314
extern __declspec(selectany) const int g_rpcScrResetPlayerWeapons = 21;
// 0x00118310
extern __declspec(selectany) const int g_rpcScrGivePlayerWeapon = 22;
// Handler RVA0x0001a230; semantic name not established.
// 0x0011830c
extern __declspec(selectany) const int g_rpcUnknown0011830C = 64;
// 0x00118308
extern __declspec(selectany) const int g_rpcScrLinkVehicleToInterior = 65;
// 0x00118304
extern __declspec(selectany) const int g_rpcScrDeathMessage = 55;
// 0x00118300
extern __declspec(selectany) const int g_rpcScrAttachCameraToObject = 81;
// 0x001182fc
extern __declspec(selectany) const int g_rpcScrInterpolateCamera = 82;
// 0x001182f4
extern __declspec(selectany) const int g_rpcScrSetObjectMaterial = 84;
// 0x001182f0
extern __declspec(selectany) const int g_rpcScrStopObjectCameraCollision = 169;
// 0x001182ec
extern __declspec(selectany) const int g_rpcScrSetActorAnimation = 173;
// 0x001182e8
extern __declspec(selectany) const int g_rpcScrClearActorAnimations = 174;
// 0x001182e4
extern __declspec(selectany) const int g_rpcScrSetActorRotation = 175;
// 0x001182e0
extern __declspec(selectany) const int g_rpcScrSetActorPosition = 176;
// 0x001182dc
extern __declspec(selectany) const int g_rpcScrSetActorHealth = 178;
// Handler RVA0x0001d780; semantic name not established.
// 0x001182d8
extern __declspec(selectany) const int g_rpcUnknown001182D8 = 48;
// 0x001184c0
extern __declspec(selectany) const int g_rpcScrSetPlayerArmor = 66;

// 0x00017860
extern "C" void asm_g_1133bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_606d050c8f();
#pragma comment(linker, "/alternatename:_asm_f_606d050c8f=?EnableStuntBonus@CGame@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ScrEnableStuntBonusForPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1133bb + 11  ; 68bb331110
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
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x24  ; lea eax, [esp]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_606d050c8f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x000178f0
void ScrDisableVehicleCollisions(RPCParameters* parameters)
{
    char* input = (char*)parameters->input;
    int bitCount = parameters->numberOfBitsOfData;
    RakNet::BitStream stream(input, bitCount / 8 + 1, false);
    bool disabled = false;
    stream.Read(disabled);
    if (g_pNetGame)
        ((CNetGame*)g_pNetGame)->disableVehicleCollisions = (BYTE)disabled;
}

// 0x00017950
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void OfficialUnused_00017950()
{
}

// 0x00017960
extern "C" void asm_g_1133db();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_b6ae2d8195[];
#pragma comment(linker, "/alternatename:_asm_d_b6ae2d8195=??_C@_00CNPNBAHC@?$AA@") // @0x10117a39
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_7e864dd5f5();
#pragma comment(linker, "/alternatename:_asm_f_7e864dd5f5=?LoadShoppingDataSubsection@CPed@@QAEXPBD@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_f6ee809715();
#pragma comment(linker, "/alternatename:_asm_f_f6ee809715=?SetBackendShoppingName@CPed@@QAEXPBD@Z")
__declspec(naked) void ScrSetPlayerShopName(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1133db + 11  ; 68db331110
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
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov dword ptr [esp + 4], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x150], 0
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov byte ptr [esp + 0x2c], al
    __asm call asm_f_1fc908ae3b
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x3c  ; je 0x10017a2d
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x100179f8
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x75 __asm _emit 0x0e  ; jne 0x10017a17
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_f6ee809715
    __asm push offset asm_d_b6ae2d8195  ; 68397a1110
    __asm _emit 0xeb __asm _emit 0x0f  ; jmp 0x10017a26
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; lea edx, [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_f6ee809715
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_7e864dd5f5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x148], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x140]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x148
    __asm _emit 0xc3  ; ret 
}

// 0x00017a60
extern "C" void asm_g_1133fb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_041d6a14ac();
#pragma comment(linker, "/alternatename:_asm_f_041d6a14ac=?SetSpawnInfo@CLocalPlayer@@QAEXPBX@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
__declspec(naked) void ScrSetSpawnInfo(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1133fb + 11  ; 68fb331110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x148
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x158]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x32  ; push 0x32
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x15c], 0
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_041d6a14ac
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x154], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x14c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x154
    __asm _emit 0xc3  ; ret 
}

// 0x00017b00
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11341b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1ae41df527();
#pragma comment(linker, "/alternatename:_asm_f_1ae41df527=?ExitVehicle@CPed@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
__declspec(naked) void ScrRemovePlayerFromVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11341b + 11  ; 681b341110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x11c], 0
    __asm call asm_f_1ae41df527
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x00017b90
void ScrSetCameraBehindPlayer(RPCParameters* parameters)
{
    (void)parameters;
    g_pGame->GetCamera()->Restore();
}

// 0x00017ba0
void ScrResetPlayerMoney(RPCParameters* parameters)
{
    (void)parameters;
    g_pGame->ResetMoney();
}

// 0x00017bb0
void ScrResetPlayerWeapons(RPCParameters* parameters)
{
    (void)parameters;
    CLocalPlayer* local = ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetLocalPlayer();
    local->GetPed()->ClearWeapons();
}

// 0x00017bd0
void ScrRpc125(RPCParameters* parameters)
{
    (void)parameters;
}

// 0x00017be0
void ScrForceClassSelection(RPCParameters* parameters)
{
    (void)parameters;
    CLocalPlayer* local = ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetLocalPlayer();
    local->ReturnToClassSelection();
}

// 0x00017c00
void ScrStopAudioStream(RPCParameters* parameters)
{
    (void)parameters;
    if (g_renderAudioStream)
        g_renderAudioStream->Stop(false);
}

// 0x00017c20
void UnRegisterScriptRPCs(RakClientInterface* client)
{
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrDisableVehicleCollisions));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrForceClassSelection));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachObjectToPlayer));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitMenu));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowMenu));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideMenu));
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
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183EC));
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183E8));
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
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183A0));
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
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown0011830C));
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
    client->UnregisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001182D8));
}

// 0x00018090
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11343b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrClearAnimations(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11343b + 11  ; 683b341110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x158
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x168]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x6c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x16c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x6d  ; je 0x1001816b
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xca  ; cmp cx, dx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10018112
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x30  ; mov esi, dword ptr [eax]
    __asm _emit 0xeb __asm _emit 0x32  ; jmp 0x10018144
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x73 __asm _emit 0x51  ; jae 0x1001816a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x88  ; lea eax, [eax + ecx*4]
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x41  ; je 0x1001816a
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x3a  ; je 0x1001816a
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x33  ; je 0x1001816a
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x04  ; mov esi, dword ptr [eax + 4]
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0xcd __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x1cd], 0
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x22  ; je 0x1001816a
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov eax, dword ptr [esp + 0x40]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; mov ecx, dword ptr [esp + 0x3c]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; mov edx, dword ptr [esp + 0x38]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_577e736fbf
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x160], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x158]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x164
    __asm _emit 0xc3  ; ret 
}

// 0x000181a0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11345b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_5db22ab5d9();
#pragma comment(linker, "/alternatename:_asm_f_5db22ab5d9=?SetSpecialAction@CLocalPlayer@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerSpecialAction(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11345b + 11  ; 685b341110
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
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1001821c
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_5db22ab5d9
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00018250
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11347b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c2724ac36a();
#pragma comment(linker, "/alternatename:_asm_f_c2724ac36a=?SetFightingStyle@CPed@@QAEXH@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerFightingStyle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11347b + 11  ; 687b341110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f __asm _emit 0x00  ; mov byte ptr [esp + 0xf], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x4b  ; je 0x10018320
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov cx, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xca  ; cmp cx, dx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100182e9
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0xeb __asm _emit 0x28  ; jmp 0x10018311
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x73 __asm _emit 0x30  ; jae 0x10018320
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x88  ; lea eax, [eax + ecx*4]
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x20  ; je 0x10018320
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001830c
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001830e
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x10018320
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x03  ; movzx edx, byte ptr [esp + 3]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_c2724ac36a
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00018350
extern "C" void asm_g_11349b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_4ecb630019();
#pragma comment(linker, "/alternatename:_asm_f_4ecb630019=?GetFlags@CPed@@QAEKXZ")
extern "C" void asm_f_7de50a99d7();
#pragma comment(linker, "/alternatename:_asm_f_7de50a99d7=?SetSpeed@CEntity@@QAEXUCVector@@@Z")
extern "C" void asm_f_93d33e0a3b();
#pragma comment(linker, "/alternatename:_asm_f_93d33e0a3b=?SetFlags@CPed@@QAEXK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cada021848();
#pragma comment(linker, "/alternatename:_asm_f_cada021848=?IsOnGround@CPed@@QAEHXZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerVelocity(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11349b + 11  ; 689b341110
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
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x3d  ; je 0x1001841e
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_cada021848
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x100183fe
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_4ecb630019
    __asm _emit 0x83 __asm _emit 0xf0 __asm _emit 0x03  ; xor eax, 3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_93d33e0a3b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x08  ; mov dword ptr [eax], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x04  ; mov dword ptr [eax + 4], edx
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x08  ; mov dword ptr [eax + 8], ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_7de50a99d7
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00018450
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1134bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0c7a3c0f04();
#pragma comment(linker, "/alternatename:_asm_f_0c7a3c0f04=?GetVehicle@CPed@@QAEPAXXZ")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_7de50a99d7();
#pragma comment(linker, "/alternatename:_asm_f_7de50a99d7=?SetSpeed@CEntity@@QAEXUCVector@@@Z")
extern "C" void asm_f_ac697e1f4e();
#pragma comment(linker, "/alternatename:_asm_f_ac697e1f4e=?IsInVehicle@CPed@@QAEHXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c0d87a2705();
#pragma comment(linker, "/alternatename:_asm_f_c0d87a2705=?SetTurnSpeed@CEntity@@QAEXUCVector@@@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e4b10fbb61();
#pragma comment(linker, "/alternatename:_asm_f_e4b10fbb61=?Find@CVehiclePool@@QAEGPAX@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleVelocity(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1134bb + 11  ; 68bb341110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13  ; lea eax, [esp + 0x13]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17 __asm _emit 0x00  ; mov byte ptr [esp + 0x17], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8b __asm _emit 0x7a __asm _emit 0x0c  ; mov edi, dword ptr [edx + 0xc]
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x89 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10018595
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_ac697e1f4e
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x7e  ; je 0x10018595
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_0c7a3c0f04
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_e4b10fbb61
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x74 __asm _emit 0x69  ; je 0x10018595
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x73 __asm _emit 0x63  ; jae 0x10018595
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x87 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [edi + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x55  ; je 0x10018595
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x87 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [edi + eax*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x4a  ; je 0x10018595
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; mov al, byte ptr [esp + 0xb]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x20  ; jne 0x10018573
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x10  ; mov dword ptr [eax], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x04  ; mov dword ptr [eax + 4], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x08  ; mov dword ptr [eax + 8], edx
    __asm call asm_f_7de50a99d7
    __asm _emit 0xeb __asm _emit 0x22  ; jmp 0x10018595
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x75 __asm _emit 0x1e  ; jne 0x10018595
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xc4  ; mov eax, esp
    __asm _emit 0x89 __asm _emit 0x10  ; mov dword ptr [eax], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x04  ; mov dword ptr [eax + 4], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x50 __asm _emit 0x08  ; mov dword ptr [eax + 8], edx
    __asm call asm_f_c0d87a2705
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x134], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x12c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x000185c0
extern "C" void asm_g_1134db();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_c9997001dd[];
#pragma comment(linker, "/alternatename:_asm_d_c9997001dd=?g_rpcWidescreenCommand@@3UOpcodeInfo@Scripting@@B") // @0x10118274
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" char asm_d_e7e9fb9ac7[];
#pragma comment(linker, "/alternatename:_asm_d_e7e9fb9ac7=?g_rpcWidescreenMessage@@3QBDB") // @0x1011844c
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerWidescreen(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1134db + 11  ; 68db341110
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
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; movzx ecx, byte ptr [esp + 3]
    __asm mov edx, dword ptr [asm_d_d134332113]  ; 8b1510ca2a10
    __asm _emit 0x51  ; push ecx
    __asm push offset asm_d_e7e9fb9ac7  ; 684c841110
    __asm _emit 0x52  ; push edx
    __asm call asm_f_9d585b9562
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; movzx eax, byte ptr [esp + 0xf]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_c9997001dd  ; 6874821110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00018670
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1134fb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_70588e6cb3();
#pragma comment(linker, "/alternatename:_asm_f_70588e6cb3=?SetTires@CVehicle@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleTires(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1134fb + 11  ; 68fb341110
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
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x73 __asm _emit 0x17  ; jae 0x1001870e
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001870e
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10018710
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x10018722
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x10018722
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_70588e6cb3
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00018750
extern "C" char asm_d_0caf1edcfd[];
#pragma comment(linker, "/alternatename:_asm_d_0caf1edcfd=?g_rpcPlayerOpcode052cCommand@@3UOpcodeInfo@Scripting@@B") // @0x101182b0
extern "C" void asm_g_11351b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayerOpcode052C(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11351b + 11  ; 681b351110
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
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x100187cd
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm push offset asm_d_0caf1edcfd  ; 68b0821110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00018800
extern "C" char asm_d_177917bda6[];
#pragma comment(linker, "/alternatename:_asm_d_177917bda6=?g_rpcPlayerOpcode03fdCommand@@3UOpcodeInfo@Scripting@@B") // @0x101182c4
extern "C" void asm_g_11353b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayerOpcode03FD(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11353b + 11  ; 683b351110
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
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x1001887d
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm push offset asm_d_177917bda6  ; 68c4821110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x000188b0
extern "C" void asm_g_11355b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_f608f6bec1();
#pragma comment(linker, "/alternatename:_asm_f_f608f6bec1=?SetDrunkLevel@CPed@@QAEXK@Z")
__declspec(naked) void ScrSetPlayerDrunkLevel(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11355b + 11  ; 685b351110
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
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x10018925
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f608f6bec1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00018950
extern "C" void asm_g_11357b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_0bc0306730();
#pragma comment(linker, "/alternatename:_asm_f_0bc0306730=?SetArmedWeapon@CPed@@QAEXKE@Z")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerArmedWeapon(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11357b + 11  ; 687b351110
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
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x74 __asm _emit 0x29  ; je 0x100189d8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x7c __asm _emit 0x0f  ; jl 0x100189d4
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x2e  ; cmp eax, 0x2e
    __asm _emit 0x7f __asm _emit 0x0a  ; jg 0x100189d4
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_0bc0306730
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00018a00
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11359b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_0463e8ceea();
#pragma comment(linker, "/alternatename:_asm_f_0463e8ceea=?AddAccessory@CPed@@QAEXHPBUPedAccessoryState@@@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
extern "C" void asm_f_f7b6d9ca32();
#pragma comment(linker, "/alternatename:_asm_f_f7b6d9ca32=?DeleteAccessory@CPed@@QAEXH@Z")
__declspec(naked) void ScrSetPlayerAttachedObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11359b + 11  ; 689b351110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x154
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x164]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0x57  ; push edi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xb9 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xd
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; lea edi, [esp + 0x18]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x170], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0b  ; lea edx, [esp + 0xb]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8a __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0b  ; mov bl, byte ptr [esp + 0xb]
    __asm _emit 0x84 __asm _emit 0xdb  ; test bl, bl
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x10018aa2
    __asm _emit 0x6a __asm _emit 0x34  ; push 0x34
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_1fc908ae3b
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x5b  ; je 0x10018b10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov cx, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xca  ; cmp cx, dx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10018ac9
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0xeb __asm _emit 0x28  ; jmp 0x10018af1
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x73 __asm _emit 0x40  ; jae 0x10018b10
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x88  ; lea eax, [eax + ecx*4]
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x30  ; je 0x10018b10
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10018aec
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10018aee
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x10018b10
    __asm _emit 0x84 __asm _emit 0xdb  ; test bl, bl
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x75 __asm _emit 0x08  ; jne 0x10018b05
    __asm _emit 0x52  ; push edx
    __asm call asm_f_f7b6d9ca32
    __asm _emit 0xeb __asm _emit 0x0b  ; jmp 0x10018b10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_0463e8ceea
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x164], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x15c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x160
    __asm _emit 0xc3  ; ret 
}

// 0x00018b40
extern "C" void asm_g_1135bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_5d815548d4();
#pragma comment(linker, "/alternatename:_asm_f_5d815548d4=?ApplyPreviewAnimation@CGame@@QAEXKKHHK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayCrimeReport(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1135bb + 11  ; 68bb351110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x134
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x144]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm _emit 0x89 __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x14c], esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], esi
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], esi
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_5d815548d4
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x140], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x138]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x140
    __asm _emit 0xc3  ; ret 
}

// 0x00018c80
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" char asm_d_d40e99199c[];
#pragma comment(linker, "/alternatename:_asm_d_d40e99199c=?g_rpcInvalidSkinWarning@@3QBDB") // @0x1011845c
extern "C" void asm_g_1135db();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_27365a27fe();
#pragma comment(linker, "/alternatename:_asm_f_27365a27fe=?GetPlayer@CPlayerPool@@QAEPAVCRemotePlayer@@G@Z")
extern "C" void asm_f_a3407964bf();
#pragma comment(linker, "/alternatename:_asm_f_a3407964bf=?DoesExist@CCustomModels@@QAEHH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d751117ddb();
#pragma comment(linker, "/alternatename:_asm_f_d751117ddb=?AddInfoMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_fc6eae4d57();
#pragma comment(linker, "/alternatename:_asm_f_fc6eae4d57=?GameIsPedModel@@YGHH@Z")
extern "C" void asm_f_fe989139dc();
#pragma comment(linker, "/alternatename:_asm_f_fe989139dc=?SetModelIndex@CPed@@QAEXH@Z")
__declspec(naked) void ScrSetPlayerSkin(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1135db + 11  ; 68db351110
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
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x14], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x10], 0
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x75 __asm _emit 0x26  ; jne 0x10018d16
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x3d __asm _emit 0x20 __asm _emit 0x4e __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x4e20
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x0c  ; mov ebp, dword ptr [esp + 0xc]
    __asm _emit 0x7e __asm _emit 0x26  ; jle 0x10018d7e
    __asm _emit 0x50  ; push eax
    __asm call asm_f_fc6eae4d57
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x18  ; jne 0x10018d7a
    __asm mov ecx, dword ptr [asm_d_297d7cae8b]  ; 8b0d28ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x10018d7e
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_a3407964bf
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x10018d7e
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x08  ; mov ebp, dword ptr [esp + 8]
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_fc6eae4d57
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x43  ; jne 0x10018dcb
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10018da0
    __asm _emit 0x55  ; push ebp
    __asm push offset asm_d_d40e99199c  ; 685c841110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d751117ddb
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x06  ; mov ax, word ptr [esi]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; mov edi, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xf8  ; cmp di, ax
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x10018ddf
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x1e  ; mov esi, dword ptr [esi + 0x1e]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x10018e1b
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xec __asm _emit 0x03  ; cmp di, 0x3ec
    __asm _emit 0x73 __asm _emit 0x3b  ; jae 0x10018e21
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc7  ; movzx eax, di
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x86 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + eax*4 + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x2d  ; je 0x10018e21
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_27365a27fe
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x10018e21
    __asm _emit 0x8a __asm _emit 0x48 __asm _emit 0x1a  ; mov cl, byte ptr [eax + 0x1a]
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x74 __asm _emit 0x17  ; je 0x10018e21
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_27365a27fe
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x08  ; je 0x10018e21
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x55  ; push ebp
    __asm call asm_f_fe989139dc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x134], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x12c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00018e50
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1135fb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_50d47c22c0();
#pragma comment(linker, "/alternatename:_asm_f_50d47c22c0=?SetSurfingEntity@CLocalPlayer@@QAEXPAVCEntity@@K@Z")
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerPosition(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1135fb + 11  ; 68fb351110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x75 __asm _emit 0x25  ; jne 0x10018ed4
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x1e  ; mov esi, dword ptr [eax + 0x1e]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x61  ; je 0x10018f3d
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e6], 0
    __asm call asm_f_50d47c22c0
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_577e736fbf
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00018f70
extern "C" void asm_g_11361b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
// 0x00118490
extern __declspec(selectany) const DWORD asm_d_86e4783a30 = 0x3fc00000;
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_128a799900();
#pragma comment(linker, "/alternatename:_asm_f_128a799900=?FindGroundZ@CGame@@QAEMMMM@Z")
extern "C" void asm_f_50d47c22c0();
#pragma comment(linker, "/alternatename:_asm_f_50d47c22c0=?SetSurfingEntity@CLocalPlayer@@QAEXPAVCEntity@@K@Z")
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerPositionFindZ(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11361b + 11  ; 681b361110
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
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x1e  ; mov esi, dword ptr [eax + 0x1e]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_128a799900
    __asm fadd dword ptr [asm_d_86e4783a30]  ; d80590841110
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; fstp dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xc7 __asm _emit 0x86 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esi + 0x2e6], 0
    __asm call asm_f_50d47c22c0
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_577e736fbf
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00019080
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11363b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_fa374f5a08();
#pragma comment(linker, "/alternatename:_asm_f_fa374f5a08=?SetHealth@CPed@@QAEXM@Z")
__declspec(naked) void ScrSetPlayerHealth(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11363b + 11  ; 683b361110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x08  ; mov edx, dword ptr [edx + 8]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x72 __asm _emit 0x1e  ; mov esi, dword ptr [edx + 0x1e]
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_fa374f5a08
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00019130
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11365b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_b88c6c0261();
#pragma comment(linker, "/alternatename:_asm_f_b88c6c0261=?PutIntoVehicle@CPed@@QAEXHH@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d4ce742321();
#pragma comment(linker, "/alternatename:_asm_f_d4ce742321=?GetRef@CVehiclePool@@QAEKH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPutPlayerInVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11365b + 11  ; 685b361110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; movzx edx, word ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x0c  ; mov ecx, dword ptr [eax + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_d4ce742321
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x0c  ; mov ecx, dword ptr [edx + 0xc]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov dx, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0xd0 __asm _emit 0x07  ; cmp dx, 0x7d0
    __asm _emit 0x73 __asm _emit 0x19  ; jae 0x100191eb
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd2  ; movzx edx, dx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x91 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [ecx + edx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x100191eb
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x91 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ecx + edx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x100191ed
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x1001920e
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x1001920e
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; movzx ecx, byte ptr [esp + 3]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x50  ; push eax
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_b88c6c0261
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00019240
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11367b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerTeam(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11367b + 11  ; 687b361110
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
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; lea eax, [esp + 0xf]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x06  ; mov ax, word ptr [esi]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov cx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xc8  ; cmp cx, ax
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x100192d8
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x1e  ; mov esi, dword ptr [esi + 0x1e]
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x07  ; mov cl, byte ptr [esp + 7]
    __asm _emit 0x88 __asm _emit 0x8e __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esi + 0x130], cl
    __asm _emit 0xeb __asm _emit 0x20  ; jmp 0x100192f8
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x77 __asm _emit 0x19  ; ja 0x100192f8
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd1  ; movzx edx, cx
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x96 __asm _emit 0x26  ; mov esi, dword ptr [esi + edx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x100192f8
    __asm _emit 0x8b __asm _emit 0x76 __asm _emit 0x08  ; mov esi, dword ptr [esi + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x100192f8
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07  ; mov al, byte ptr [esp + 7]
    __asm _emit 0x88 __asm _emit 0x46 __asm _emit 0x19  ; mov byte ptr [esi + 0x19], al
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00019330
extern "C" void asm_g_11369b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_02616257c9();
#pragma comment(linker, "/alternatename:_asm_f_02616257c9=?SetColor@CLocalPlayer@@QAEXK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c21f0ed5c5();
#pragma comment(linker, "/alternatename:_asm_f_c21f0ed5c5=?SetColor@CRemotePlayer@@QAEXK@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerColor(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11369b + 11  ; 689b361110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x06  ; mov ax, word ptr [esi]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov cx, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xc8  ; cmp cx, ax
    __asm _emit 0x75 __asm _emit 0x0f  ; jne 0x100193c8
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_02616257c9
    __asm _emit 0xeb __asm _emit 0x23  ; jmp 0x100193eb
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x77 __asm _emit 0x1c  ; ja 0x100193eb
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc1  ; movzx eax, cx
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x86 __asm _emit 0x26  ; mov esi, dword ptr [esi + eax*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x100193eb
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x100193eb
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_c21f0ed5c5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00019420
extern "C" void asm_g_1136bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_965b940205();
#pragma comment(linker, "/alternatename:_asm_f_965b940205=?DisplayGameText@CGame@@QAEXPBDHH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDisplayGametext(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1136bb + 11  ; 68bb361110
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
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x7c __asm _emit 0x42  ; jl 0x100194fd
    __asm _emit 0x3d __asm _emit 0xc8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0xc8
    __asm _emit 0x7f __asm _emit 0x3b  ; jg 0x100194fd
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x12c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x0c __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + ecx + 0x12c], 0
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x130]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_965b940205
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

// 0x00019530
extern "C" void asm_g_1136db();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d2e20e6f0b();
#pragma comment(linker, "/alternatename:_asm_f_d2e20e6f0b=?LinkToInterior@CPed@@QAEXEH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerInterior(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1136db + 11  ; 68db361110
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
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_d2e20e6f0b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x000195d0
extern "C" void asm_g_1136fb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_ca3aaccae5();
#pragma comment(linker, "/alternatename:_asm_f_ca3aaccae5=?Set@CCamera@@QAEXMMMMMM@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerCameraPosition(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1136fb + 11  ; 68fb361110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_ca3aaccae5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x000196a0
extern "C" void asm_g_11371b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_1abd0f3ce1();
#pragma comment(linker, "/alternatename:_asm_f_1abd0f3ce1=?PointAt@CCamera@@QAEXMMMH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerCameraLookAt(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11371b + 11  ; 681b371110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f __asm _emit 0x00  ; mov byte ptr [esp + 0xf], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x72 __asm _emit 0x04  ; jb 0x10019742
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x76 __asm _emit 0x06  ; jbe 0x10019748
    __asm _emit 0xb0 __asm _emit 0x02  ; mov al, 2
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov byte ptr [esp + 3], al
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x04  ; mov ecx, dword ptr [ecx + 4]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xd0  ; movzx edx, al
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_1abd0f3ce1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x000197a0
extern "C" void asm_g_11373b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehiclePosition(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11373b + 11  ; 683b371110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x49  ; je 0x10019883
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x0c  ; mov eax, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x3c  ; je 0x10019883
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x73 __asm _emit 0x31  ; jae 0x10019883
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x23  ; je 0x10019883
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001986d
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001986f
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_577e736fbf
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x000198b0
extern "C" void asm_g_11375b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_8d241f87e5();
#pragma comment(linker, "/alternatename:_asm_f_8d241f87e5=?SetRotation@CVehicle@@QAEXM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleZAngle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11375b + 11  ; 685b371110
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
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2a  ; je 0x1001995a
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x73 __asm _emit 0x1f  ; jae 0x1001995a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1001995a
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_8d241f87e5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00019990
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11377b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_0412290e19();
#pragma comment(linker, "/alternatename:_asm_f_0412290e19=?AssignSpecialParams@CVehiclePool@@QAEXGEE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleParamsForPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11377b + 11  ; 687b371110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x0c  ; mov ecx, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x10019a34
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0x24  ; mov eax, dword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_0412290e19
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x12c
    __asm _emit 0xc3  ; ret 
}

// 0x00019a60
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11379b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_30e7198fc1();
#pragma comment(linker, "/alternatename:_asm_f_30e7198fc1=?ChangeInterior@CVehiclePool@@QAEXGH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrLinkVehicleToInterior(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11379b + 11  ; 689b371110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x03  ; movzx edx, byte ptr [esp + 3]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x0c  ; mov ecx, dword ptr [eax + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_30e7198fc1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x00019b20
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1137bb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_db797402ee();
#pragma comment(linker, "/alternatename:_asm_f_db797402ee=?Attach@CCamera@@QAEXPAVCEntity@@@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrAttachCameraToObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1137bb + 11  ; 68bb371110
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0x24  ; mov dx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0x34 __asm _emit 0x08  ; cmp dx, 0x834
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x14  ; mov ecx, dword ptr [eax + 0x14]
    __asm _emit 0x77 __asm _emit 0x5b  ; ja 0x10019bf0
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd2  ; movzx edx, dx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x91 __asm _emit 0x04  ; mov esi, dword ptr [ecx + edx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x74 __asm _emit 0x4e  ; je 0x10019bf0
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x318], 1
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x14  ; mov eax, dword ptr [ecx + 0x14]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x34 __asm _emit 0x08  ; cmp cx, 0x834
    __asm _emit 0x77 __asm _emit 0x14  ; ja 0x10019bdf
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x88 __asm _emit 0x04  ; mov edx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x10019bdf
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x88 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + ecx*4 + 0x20d4]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10019be1
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm mov edx, dword ptr [asm_d_fd4553962f]  ; 8b153cca2a10
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_db797402ee
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00019c20
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1137db();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_60f9f4e350();
#pragma comment(linker, "/alternatename:_asm_f_60f9f4e350=?SetMoveVector@CCamera@@QAEXPAUCVector@@0HE@Z")
extern "C" void asm_f_8e8e06450d();
#pragma comment(linker, "/alternatename:_asm_f_8e8e06450d=?SetTrackVector@CCamera@@QAEXPAUCVector@@0HE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ScrInterpolateCamera(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1137db + 11  ; 68db371110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x138
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x148]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; lea eax, [esp + 3]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x144], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x07 __asm _emit 0x01  ; mov byte ptr [esp + 7], 1
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x72 __asm _emit 0x04  ; jb 0x10019d18
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x76 __asm _emit 0x05  ; jbe 0x10019d1d
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04 __asm _emit 0x02  ; mov byte ptr [esp + 4], 2
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x7e __asm _emit 0x68  ; jle 0x10019d8d
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0x18 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x318], 1
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x10019d6c
    __asm mov edx, dword ptr [asm_d_fd4553962f]  ; 8b153cca2a10
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x04  ; mov ecx, dword ptr [edx + 4]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_60f9f4e350
    __asm _emit 0xeb __asm _emit 0x21  ; jmp 0x10019d8d
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_8e8e06450d
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x140], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x138]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x144
    __asm _emit 0xc3  ; ret 
}

// 0x00019dc0
extern "C" void asm_g_1137fb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d5a7d4c808();
#pragma comment(linker, "/alternatename:_asm_f_d5a7d4c808=?SetControllable@CPed@@QAEXH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrTogglePlayerControllable(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1137fb + 11  ; 68fb371110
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
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; movzx ecx, byte ptr [esp + 3]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_d5a7d4c808
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x00019e60
extern "C" void asm_g_11381b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_8038a24684();
#pragma comment(linker, "/alternatename:_asm_f_8038a24684=?Play@CAudio@@QAEXHMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlaySound(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11381b + 11  ; 681b381110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8b __asm _emit 0x09  ; mov ecx, dword ptr [ecx]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_8038a24684
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x00019f40
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11383b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerWorldBounds(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11383b + 11  ; 683b381110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x05  ; add eax, 5
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x09  ; add eax, 9
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x0d  ; add eax, 0xd
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x11  ; add eax, 0x11
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x0c __asm _emit 0x24  ; lea ecx, [esp]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x11c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x114]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x120
    __asm _emit 0xc3  ; ret 
}

// 0x0001a030
extern "C" void asm_g_11385b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c8cb437634();
#pragma comment(linker, "/alternatename:_asm_f_c8cb437634=?IncreasePlayerMoney@CGame@@QAEXH@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrGivePlayerMoney(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11385b + 11  ; 685b381110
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
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_c8cb437634
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a0d0
extern "C" void asm_g_11387b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_6660da33bd();
#pragma comment(linker, "/alternatename:_asm_f_6660da33bd=?SetRotation@CPed@@QAEXM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerFacingAngle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11387b + 11  ; 687b381110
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
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_6660da33bd
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a170
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11389b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_f22416055b();
#pragma comment(linker, "/alternatename:_asm_f_f22416055b=?GiveWeapon@CPed@@QAEXHH@Z")
__declspec(naked) void ScrGivePlayerWeapon(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11389b + 11  ; 689b381110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x00  ; mov eax, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0x24  ; mov edx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f22416055b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001a230
extern "C" void asm_g_1138bb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrRpc64(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1138bb + 11  ; 68bb381110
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a2c0
extern "C" void asm_g_1138db();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_5e01f291bd();
#pragma comment(linker, "/alternatename:_asm_f_5e01f291bd=?CreateMapIcon@CNetGame@@QAEXEMMMEKH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerMapIcon(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1138db + 11  ; 68db381110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x130
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x140]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x144], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0b  ; lea eax, [esp + 0xb]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x03  ; movzx ecx, byte ptr [esp + 3]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm call asm_f_5e01f291bd
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x138], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x13c
    __asm _emit 0xc3  ; ret 
}

// 0x0001a3e0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1138fb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_96100547f3();
#pragma comment(linker, "/alternatename:_asm_f_96100547f3=?RemoveMapIcon@CNetGame@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrRemovePlayerMapIcon(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1138fb + 11  ; 68fb381110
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
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm call asm_f_96100547f3
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a480
extern "C" void asm_g_11391b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e86f6dcaa6();
#pragma comment(linker, "/alternatename:_asm_f_e86f6dcaa6=?ApplyAnimation@CPed@@QAEXPBD0MKKKKH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ScrApplyAnimation(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11391b + 11  ; 681b391110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x30 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x330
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x130]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x234]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x348], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0e  ; lea ecx, [esp + 0xe]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x06  ; movzx edx, byte ptr [esp + 6]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x134]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; lea ecx, [esp + 0xf]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x07  ; movzx edx, byte ptr [esp + 7]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x234]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x09  ; lea eax, [esp + 9]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0a  ; lea edx, [esp + 0xa]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x06  ; movzx ecx, byte ptr [esp + 6]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x07  ; movzx edx, byte ptr [esp + 7]
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x0c __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + ecx + 0x130], 0
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x14 __asm _emit 0x30 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + edx + 0x230], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x82 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001a65c
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; mov cx, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xca  ; cmp cx, dx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1001a5ee
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0xeb __asm _emit 0x33  ; jmp 0x1001a621
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x73 __asm _emit 0x67  ; jae 0x1001a65c
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd1  ; movzx edx, cx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x90 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + edx*4 + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x90  ; lea eax, [eax + edx*4]
    __asm _emit 0x74 __asm _emit 0x56  ; je 0x1001a65c
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x4f  ; je 0x1001a65c
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x48  ; je 0x1001a65c
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x04  ; mov ecx, dword ptr [eax + 4]
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0xcd __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x1cd], 1
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x37  ; je 0x1001a65c
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0a  ; movzx edx, byte ptr [esp + 0xa]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; movzx eax, byte ptr [esp + 0xf]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x11  ; movzx edx, byte ptr [esp + 0x11]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; movzx eax, byte ptr [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x148]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x24c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_e86f6dcaa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x33c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x334]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0001a690
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11393b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e43778338a();
#pragma comment(linker, "/alternatename:_asm_f_e43778338a=?SetArmour@CPed@@QAEXM@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerArmor(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11393b + 11  ; 683b391110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x08  ; mov edx, dword ptr [edx + 8]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x72 __asm _emit 0x1e  ; mov esi, dword ptr [edx + 0x1e]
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_e43778338a
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a740
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11395b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_3502d0151f();
#pragma comment(linker, "/alternatename:_asm_f_3502d0151f=?SetWeaponAmmo@CPed@@QAEXEG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerAmmo(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11395b + 11  ; 685b391110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x11c
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x12c]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x08  ; mov edx, dword ptr [edx + 8]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x72 __asm _emit 0x1e  ; mov esi, dword ptr [edx + 0x1e]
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
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x134], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x0e  ; mov ecx, dword ptr [esi]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_3502d0151f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001a800
extern "C" void asm_g_11397b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_4695535608();
#pragma comment(linker, "/alternatename:_asm_f_4695535608=?SetWorldGravity@CGame@@QAEXM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetGravity(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11397b + 11  ; 687b391110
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
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_4695535608
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001a8a0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_11399b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_76e6c60e75();
#pragma comment(linker, "/alternatename:_asm_f_76e6c60e75=?SetHealth@CVehicle@@QAEXM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetVehicleHealth(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11399b + 11  ; 689b391110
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
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x32  ; je 0x1001a952
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x73 __asm _emit 0x27  ; jae 0x1001a952
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x19  ; je 0x1001a952
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x1001a952
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001a952
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_76e6c60e75
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001a980
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1139bb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d81ece25fc();
#pragma comment(linker, "/alternatename:_asm_f_d81ece25fc=?AttachTrailer@CVehicle@@QAEXXZ")
extern "C" void asm_f_dddbd941b9();
#pragma comment(linker, "/alternatename:_asm_f_dddbd941b9=?SetTrailer@CVehicle@@QAEXPAV1@@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrAttachTrailerToVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1139bb + 11  ; 68bb391110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x0c  ; mov eax, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0x75 __asm _emit 0x25  ; jne 0x1001aa04
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov cx, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x0c  ; mov eax, dword ptr [edx + 0xc]
    __asm _emit 0x73 __asm _emit 0x17  ; jae 0x1001aa56
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001aa56
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001aa58
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x56  ; push esi
    __asm _emit 0x73 __asm _emit 0x17  ; jae 0x1001aa7b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001aa7b
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001aa7d
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x1001aa94
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x1001aa94
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dddbd941b9
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_d81ece25fc
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001aac0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1139db();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_3a799adb7b();
#pragma comment(linker, "/alternatename:_asm_f_3a799adb7b=?DetachTrailer@CVehicle@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_dddbd941b9();
#pragma comment(linker, "/alternatename:_asm_f_dddbd941b9=?SetTrailer@CVehicle@@QAEXPAV1@@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDetachTrailerFromVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1139db + 11  ; 68db391110
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x52 __asm _emit 0x0c  ; mov edx, dword ptr [edx + 0xc]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x8d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001ab88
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x0c  ; mov eax, dword ptr [edx + 0xc]
    __asm _emit 0x73 __asm _emit 0x2b  ; jae 0x1001ab74
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x1001ab74
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x1001ab73
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_3a799adb7b
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_dddbd941b9
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001aba0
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

// 0x0001ae70
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_1139fb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_4a4cc9a642();
#pragma comment(linker, "/alternatename:_asm_f_4a4cc9a642=?SetAttachedVehicle@CObject@@QAEXGPBUCVector@@0@Z")
extern "C" void asm_f_5fce4ea96d();
#pragma comment(linker, "/alternatename:_asm_f_5fce4ea96d=?Create@CObjectPool@@QAEHGHUCVector@@0M@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_df6b4a26ac();
#pragma comment(linker, "/alternatename:_asm_f_df6b4a26ac=?SetAttachedObject@CObject@@QAEXGPBUCVector@@0E@Z")
extern "C" void asm_f_e2846bed30();
#pragma comment(linker, "/alternatename:_asm_f_e2846bed30=?ObjectReadMaterials@@YAXEPAVCObject@@PAVBitStream@RakNet@@@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCreateObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_1139fb + 11  ; 68fb391110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x164
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x174]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x99  ; cdq 
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xe2 __asm _emit 0x07  ; and edx, 7
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x03 __asm _emit 0xc2  ; add eax, edx
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0xbf __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xffff
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x2c], 0xffffffff
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x30], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x34], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x38], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x40], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x44], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x48], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x3c], 0
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edi
    __asm _emit 0x89 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edi
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x5c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x60], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x64], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x50], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x54], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x58], 0
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x4c  ; mov byte ptr [esp + 0x4c], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; mov byte ptr [esp + 0x28], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1b  ; mov byte ptr [esp + 0x1b], bl
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x184], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; lea edx, [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3c  ; lea edx, [esp + 0x3c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; lea eax, [esp + 0x40]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x38  ; lea edx, [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; lea eax, [esp + 0x17]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x10  ; cmp word ptr [esp + 0x10], di
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1001b02c
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x14  ; cmp word ptr [esp + 0x14], di
    __asm _emit 0x74 __asm _emit 0x7e  ; je 0x1001b0aa
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58  ; lea eax, [esp + 0x58]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x60  ; lea edx, [esp + 0x60]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; lea eax, [esp + 0x4c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x54  ; lea edx, [esp + 0x54]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; lea eax, [esp + 0x48]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov ecx, dword ptr [esp + 0x30]
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x14  ; mov esi, dword ptr [eax + 0x14]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov eax, dword ptr [esp + 0x34]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; mov ecx, dword ptr [esp + 0x3c]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xd4  ; mov edx, esp
    __asm _emit 0x89 __asm _emit 0x02  ; mov dword ptr [edx], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov eax, dword ptr [esp + 0x4c]
    __asm _emit 0x89 __asm _emit 0x4a __asm _emit 0x04  ; mov dword ptr [edx + 4], ecx
    __asm _emit 0x89 __asm _emit 0x42 __asm _emit 0x08  ; mov dword ptr [edx + 8], eax
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x0c  ; sub esp, 0xc
    __asm _emit 0x8b __asm _emit 0xcc  ; mov ecx, esp
    __asm _emit 0x89 __asm _emit 0x11  ; mov dword ptr [ecx], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x48  ; mov edx, dword ptr [esp + 0x48]
    __asm _emit 0x89 __asm _emit 0x41 __asm _emit 0x04  ; mov dword ptr [ecx + 4], eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; mov eax, dword ptr [esp + 0x3c]
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x08  ; mov dword ptr [ecx + 8], edx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; mov ecx, dword ptr [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_5fce4ea96d
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x34 __asm _emit 0x08  ; cmp ax, 0x834
    __asm _emit 0x77 __asm _emit 0x12  ; ja 0x1001b12f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x39 __asm _emit 0x5c __asm _emit 0x86 __asm _emit 0x04  ; cmp dword ptr [esi + eax*4 + 4], ebx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001b12f
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x86 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esi + eax*4 + 0x20d4]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001b131
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xc7  ; cmp ax, di
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1001b152
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x38  ; je 0x1001b176
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; lea edx, [esp + 0x44]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_4a4cc9a642
    __asm _emit 0xeb __asm _emit 0x24  ; jmp 0x1001b176
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xc7  ; cmp ax, di
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x1001b176
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x17  ; je 0x1001b176
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x40  ; mov edx, dword ptr [esp + 0x40]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x48  ; lea ecx, [esp + 0x48]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x58  ; lea edx, [esp + 0x58]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_df6b4a26ac
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; cmp byte ptr [esp + 0x1c], bl
    __asm _emit 0x76 __asm _emit 0x13  ; jbe 0x1001b18f
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5c  ; lea eax, [esp + 0x5c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_e2846bed30
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0x3b __asm _emit 0xf3  ; cmp esi, ebx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001b19d
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0f  ; cmp byte ptr [esp + 0xf], bl
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1001b19d
    __asm _emit 0xc6 __asm _emit 0x46 __asm _emit 0x53 __asm _emit 0x01  ; mov byte ptr [esi + 0x53], 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x5c  ; lea ecx, [esp + 0x5c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x178], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x170]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x70 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x170
    __asm _emit 0xc3  ; ret 
}

// 0x0001b1d0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113a1b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_3b1291f3e1();
#pragma comment(linker, "/alternatename:_asm_f_3b1291f3e1=?SetMaterialText@CObject@@QAEXHPBDE0EEKKE@Z")
extern "C" void asm_f_4da1801feb();
#pragma comment(linker, "/alternatename:_asm_f_4da1801feb=?Instance@StringCompressor@@SAPAV1@XZ")
extern "C" void asm_f_61914dcb5c();
#pragma comment(linker, "/alternatename:_asm_f_61914dcb5c=?SetMaterial@CObject@@QAEXHHPBD0K@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c1e4ff567f();
#pragma comment(linker, "/alternatename:_asm_f_c1e4ff567f=?DecodeString@StringCompressor@@QAE_NPADHPAVBitStream@RakNet@@H@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetObjectMaterial(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113a1b + 11  ; 681b3a1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x6c __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0xc6c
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x14  ; mov esi, dword ptr [ecx + 0x14]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc88], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov ax, word ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x34 __asm _emit 0x08  ; cmp ax, 0x834
    __asm _emit 0x77 __asm _emit 0x14  ; ja 0x1001b25c
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x86 __asm _emit 0x04  ; mov ecx, dword ptr [esi + eax*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001b25c
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x86 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esi + eax*4 + 0x20d4]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001b25e
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x258]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x360]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x150]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x200
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x468]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; lea eax, [esp + 0x17]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x19 __asm _emit 0x00  ; mov byte ptr [esp + 0x19], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x3c __asm _emit 0x01  ; cmp al, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x04 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1001b3d1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x16  ; lea ecx, [esp + 0x16]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x15  ; lea eax, [esp + 0x15]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0d  ; movzx ecx, byte ptr [esp + 0xd]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x5c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x25c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x15  ; lea eax, [esp + 0x15]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0d  ; movzx ecx, byte ptr [esp + 0xd]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x364]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x258]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x90  ; nop 
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001b360
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x20  ; cmp eax, 0x20
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xa4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1001b516
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x360]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0x64 __asm _emit 0x24 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001b380
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x20  ; cmp eax, 0x20
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1001b516
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; movzx eax, word ptr [esp + 0x10]
    __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0xffff
    __asm _emit 0x75 __asm _emit 0x03  ; jne 0x1001b3a1
    __asm _emit 0x83 __asm _emit 0xc8 __asm _emit 0xff  ; or eax, 0xffffffff
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x6d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001b516
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; mov ecx, dword ptr [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x364]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x16  ; movzx edx, byte ptr [esp + 0x16]
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x260]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_61914dcb5c
    __asm _emit 0xe9 __asm _emit 0x45 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x1001b516
    __asm _emit 0x3c __asm _emit 0x02  ; cmp al, 2
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x3d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1001b516
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x16  ; lea eax, [esp + 0x16]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x15  ; lea edx, [esp + 0x15]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0d  ; movzx eax, byte ptr [esp + 0xd]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x154]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; lea edx, [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x44  ; lea ecx, [esp + 0x44]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3c  ; lea ecx, [esp + 0x3c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x70 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x470]
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00  ; push 0x800
    __asm _emit 0x52  ; push edx
    __asm call asm_f_4da1801feb
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_c1e4ff567f
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x150]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001b4b0
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x20  ; cmp eax, 0x20
    __asm _emit 0x73 __asm _emit 0x58  ; jae 0x1001b516
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x468]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001b4c8
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov dword ptr [esp + 0x34], eax
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x1001b516
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x74 __asm _emit 0x3b  ; je 0x1001b516
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov eax, dword ptr [esp + 0x2c]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; mov ecx, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; mov ecx, dword ptr [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov eax, dword ptr [esp + 0x40]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x164]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x26  ; movzx edx, byte ptr [esp + 0x26]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x484]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_3b1291f3e1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0xc7c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xc74]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0001b540
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113a3b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetObjectPosition(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113a3b + 11  ; 683b3a1110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x34 __asm _emit 0x08  ; cmp cx, 0x834
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x14  ; mov eax, dword ptr [eax + 0x14]
    __asm _emit 0x77 __asm _emit 0x2a  ; ja 0x1001b627
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x88 __asm _emit 0x04  ; mov edx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x1f  ; je 0x1001b627
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x1001b627
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_577e736fbf
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

// 0x0001b650
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113a5b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e097a26890();
#pragma comment(linker, "/alternatename:_asm_f_e097a26890=?SetRotation@CObject@@QAEXPBUCVector@@@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetObjectRotation(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113a5b + 11  ; 685b3a1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x14  ; mov eax, dword ptr [edx + 0x14]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x1001b71f
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x34 __asm _emit 0x08  ; cmp cx, 0x834
    __asm _emit 0x77 __asm _emit 0x20  ; ja 0x1001b71f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x88 __asm _emit 0x04  ; mov edx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x1001b71f
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001b71f
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; lea eax, [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_e097a26890
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x0001b750
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113a7b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_72f169da5e();
#pragma comment(linker, "/alternatename:_asm_f_72f169da5e=?Delete@CObjectPool@@QAEHG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDestroyObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113a7b + 11  ; 687b3a1110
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
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x14  ; mov ecx, dword ptr [eax + 0x14]
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x04  ; mov esi, dword ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0x34 __asm _emit 0x08  ; cmp si, 0x834
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x77 __asm _emit 0x42  ; ja 0x1001b80e
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd6  ; movzx edx, si
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x5c __asm _emit 0x91 __asm _emit 0x04  ; mov ebx, dword ptr [ecx + edx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xdb  ; test ebx, ebx
    __asm _emit 0x74 __asm _emit 0x35  ; je 0x1001b80d
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x91 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + edx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x2a  ; je 0x1001b80d
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x20  ; je 0x1001b807
    __asm _emit 0x39 __asm _emit 0x90 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [eax + 0x2de], edx
    __asm _emit 0x75 __asm _emit 0x18  ; jne 0x1001b807
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x2de], 0
    __asm _emit 0xc7 __asm _emit 0x80 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x2e6], 0
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x08  ; mov esi, dword ptr [esp + 8]
    __asm _emit 0x56  ; push esi
    __asm call asm_f_72f169da5e
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001b840
extern "C" void asm_g_113a9b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_1c6095053d[];
#pragma comment(linker, "/alternatename:_asm_d_1c6095053d=?g_rpcExplosionCommand@@3UOpcodeInfo@Scripting@@B") // @0x1011829c
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrCreateExplosion(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113a9b + 11  ; 689b3a1110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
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
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; fld dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; fld dword ptr [esp + 0xc]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x18  ; sub esp, 0x18
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; fld dword ptr [esp + 0x28]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; fld dword ptr [esp + 0x30]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm push offset asm_d_1c6095053d  ; 689c821110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x28  ; add esp, 0x28
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

// 0x0001b950
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113abb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrShowPlayerNametagForPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113abb + 11  ; 68bb3a1110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x08  ; mov ecx, dword ptr [eax + 8]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov ax, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x73 __asm _emit 0x2e  ; jae 0x1001ba05
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0xc1 __asm _emit 0xe0 __asm _emit 0x02  ; shl eax, 2
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x08 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx + 0xfd6]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x1001ba05
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x08 __asm _emit 0x26  ; mov eax, dword ptr [eax + ecx + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001b9f5
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001b9f7
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8a __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x03  ; mov dl, byte ptr [esp + 3]
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x84 __asm _emit 0xd2  ; test dl, dl
    __asm _emit 0x0f __asm _emit 0x95 __asm _emit 0xc1  ; setne cl
    __asm _emit 0x89 __asm _emit 0x48 __asm _emit 0x10  ; mov dword ptr [eax + 0x10], ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001ba30
extern "C" void asm_g_113adb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_0c8a0b78e5();
#pragma comment(linker, "/alternatename:_asm_f_0c8a0b78e5=?Move@CObject@@QAEXMMMMMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrMoveObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113adb + 11  ; 68db3a1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x140
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x150]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x154], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; lea edx, [esp + 0x30]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; lea eax, [esp + 0x2c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_5d84cb994c]  ; a1f0c92a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x14 __asm _emit 0x24  ; mov dx, word ptr [esp]
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x1001bb5f
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x80]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x09  ; je 0x1001bb5f
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x90 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; cmp word ptr [eax + 0x88], dx
    __asm _emit 0x74 __asm _emit 0x53  ; je 0x1001bbb2
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0x34 __asm _emit 0x08  ; cmp dx, 0x834
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x14  ; mov ecx, dword ptr [ecx + 0x14]
    __asm _emit 0x77 __asm _emit 0x3e  ; ja 0x1001bbb2
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc2  ; movzx eax, dx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x81 __asm _emit 0x04  ; mov edx, dword ptr [ecx + eax*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x33  ; je 0x1001bbb2
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x81 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ecx + eax*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x28  ; je 0x1001bbb2
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov eax, dword ptr [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm call asm_f_0c8a0b78e5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x148], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x140]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x14c
    __asm _emit 0xc3  ; ret 
}

// 0x0001bbe0
extern "C" void asm_g_113afb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_16b2ae3804();
#pragma comment(linker, "/alternatename:_asm_f_16b2ae3804=?Stop@CObject@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrStopObject(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113afb + 11  ; 68fb3a1110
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x34 __asm _emit 0x08  ; cmp cx, 0x834
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x14  ; mov eax, dword ptr [edx + 0x14]
    __asm _emit 0x77 __asm _emit 0x1b  ; ja 0x1001bc70
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x88 __asm _emit 0x04  ; mov edx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x1001bc70
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001bc70
    __asm call asm_f_16b2ae3804
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001bca0
extern "C" void asm_g_113b1b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrStopObjectCameraCollision(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113b1b + 11  ; 681b3b1110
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0x34 __asm _emit 0x08  ; cmp cx, 0x834
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x14  ; mov eax, dword ptr [edx + 0x14]
    __asm _emit 0x77 __asm _emit 0x1a  ; ja 0x1001bd2f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x88 __asm _emit 0x04  ; mov edx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x1001bd2f
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x88 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + ecx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1001bd2f
    __asm _emit 0xc6 __asm _emit 0x40 __asm _emit 0x53 __asm _emit 0x01  ; mov byte ptr [eax + 0x53], 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001bd60
extern "C" void asm_g_113b3b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_70073e2990();
#pragma comment(linker, "/alternatename:_asm_f_70073e2990=?SetLicensePlateText@CVehicle@@QAEXPBD@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetNumberPlate(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113b3b + 11  ; 683b3b1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x140
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x150]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov dword ptr [esp + 8], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov dword ptr [esp + 0xc], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; mov dword ptr [esp + 0x2c], eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x154], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f __asm _emit 0x00  ; mov byte ptr [esp + 0xf], 0
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; mov byte ptr [esp + 0x34], al
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0b  ; lea edx, [esp + 0xb]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; lea ecx, [esp + 0x38]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x3c __asm _emit 0x20  ; cmp al, 0x20
    __asm _emit 0x77 __asm _emit 0x50  ; ja 0x1001be50
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc0  ; movzx eax, al
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_1fc908ae3b
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x0c  ; mov eax, dword ptr [eax + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x1001be50
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov cx, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xd0 __asm _emit 0x07  ; cmp cx, 0x7d0
    __asm _emit 0x73 __asm _emit 0x1f  ; jae 0x1001be50
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1001be50
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + ecx*4 + 0x1134]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; lea edx, [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_70073e2990
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x148], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x140]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x14c
    __asm _emit 0xc3  ; ret 
}

// 0x0001be80
extern "C" void asm_g_113b5b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_4a254ae645();
#pragma comment(linker, "/alternatename:_asm_f_4a254ae645=?ToggleSpectating@CLocalPlayer@@QAEXH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrTogglePlayerSpectating(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113b5b + 11  ; 685b3b1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3de]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x72 __asm _emit 0x08  ; mov esi, dword ptr [edx + 8]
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_4a254ae645
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001bf30
extern "C" void asm_g_113b7b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_6db3662265();
#pragma comment(linker, "/alternatename:_asm_f_6db3662265=?SpectatePlayer@CLocalPlayer@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayerSpectatePlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113b7b + 11  ; 687b3b1110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; movzx eax, byte ptr [esp + 3]
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x02  ; sub eax, 2
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x1001bfb2
    __asm _emit 0x48  ; dec eax
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1001bfae
    __asm _emit 0xb2 __asm _emit 0x04  ; mov dl, 4
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x1001bfb4
    __asm _emit 0xb2 __asm _emit 0x0e  ; mov dl, 0xe
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001bfb4
    __asm _emit 0xb2 __asm _emit 0x0f  ; mov dl, 0xf
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x03  ; mov byte ptr [esp + 3], dl
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x1e  ; mov ecx, dword ptr [eax + 0x1e]
    __asm _emit 0x88 __asm _emit 0x91 __asm _emit 0x12 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x312], dl
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_6db3662265
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001c010
extern "C" void asm_g_113b9b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_a89747d404();
#pragma comment(linker, "/alternatename:_asm_f_a89747d404=?SpectateVehicle@CLocalPlayer@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayerSpectateVehicle(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113b9b + 11  ; 689b3b1110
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
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; lea ecx, [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; movzx eax, byte ptr [esp + 3]
    __asm _emit 0x83 __asm _emit 0xe8 __asm _emit 0x02  ; sub eax, 2
    __asm _emit 0x74 __asm _emit 0x0b  ; je 0x1001c092
    __asm _emit 0x48  ; dec eax
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1001c08e
    __asm _emit 0xb2 __asm _emit 0x03  ; mov dl, 3
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x1001c094
    __asm _emit 0xb2 __asm _emit 0x0e  ; mov dl, 0xe
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001c094
    __asm _emit 0xb2 __asm _emit 0x0f  ; mov dl, 0xf
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x03  ; mov byte ptr [esp + 3], dl
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x1e  ; mov ecx, dword ptr [eax + 0x1e]
    __asm _emit 0x88 __asm _emit 0x91 __asm _emit 0x12 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x312], dl
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_a89747d404
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001c0f0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113bbb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_bca884176f();
#pragma comment(linker, "/alternatename:_asm_f_bca884176f=?RemoveComponent@CVehicle@@QAEHG@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrMoveVehicleComponent(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113bbb + 11  ; 68bb3b1110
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
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x0c  ; mov esi, dword ptr [ecx + 0xc]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x74 __asm _emit 0x50  ; je 0x1001c1a0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov ax, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x73 __asm _emit 0x21  ; jae 0x1001c19c
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x86 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + eax*4 + 0x3074]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x13  ; je 0x1001c19c
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x86 __asm _emit 0x34 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + eax*4 + 0x1134]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_bca884176f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001c1d0
extern "C" void asm_g_113bdb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_4fda4fcc8a[];
#pragma comment(linker, "/alternatename:_asm_d_4fda4fcc8a=?g_rpcAttachObjectToPlayerCommand@@3UOpcodeInfo@Scripting@@B") // @0x10118288
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrAttachObjectToPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113bdb + 11  ; 68db3b1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x140
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0x08  ; mov eax, dword ptr [ebp + 8]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x158], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; lea eax, [esp + 0x2c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov dx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfa __asm _emit 0x34 __asm _emit 0x08  ; cmp dx, 0x834
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x14  ; mov ecx, dword ptr [eax + 0x14]
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0x94 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x1001c35f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd2  ; movzx edx, dx
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x91 __asm _emit 0x04  ; mov esi, dword ptr [ecx + edx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x85 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001c35f
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x91 __asm _emit 0xd4 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ecx + edx*4 + 0x20d4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x7a  ; je 0x1001c35f
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x10  ; mov dx, word ptr [eax]
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x0c  ; mov si, word ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3b __asm _emit 0xf2  ; cmp si, dx
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x1001c2fc
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x1e  ; mov eax, dword ptr [eax + 0x1e]
    __asm _emit 0x8b __asm _emit 0x00  ; mov eax, dword ptr [eax]
    __asm _emit 0xeb __asm _emit 0x1c  ; jmp 0x1001c318
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xfe __asm _emit 0xec __asm _emit 0x03  ; cmp si, 0x3ec
    __asm _emit 0x77 __asm _emit 0x5c  ; ja 0x1001c35f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd6  ; movzx edx, si
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x90 __asm _emit 0x26  ; mov eax, dword ptr [eax + edx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x51  ; je 0x1001c35f
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x4a  ; je 0x1001c35f
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; fld dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x44  ; mov eax, dword ptr [eax + 0x44]
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x44  ; mov ecx, dword ptr [ecx + 0x44]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x30  ; sub esp, 0x30
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; fstp qword ptr [esp + 0x28]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; fld dword ptr [esp + 0x54]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp qword ptr [esp + 0x20]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; fld dword ptr [esp + 0x40]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; fld dword ptr [esp + 0x44]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x48  ; fld dword ptr [esp + 0x48]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; fld dword ptr [esp + 0x50]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm push offset asm_d_4fda4fcc8a  ; 6888821110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x3c  ; add esp, 0x3c
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x14c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x144]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0001c390
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113bfb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_3998208944();
#pragma comment(linker, "/alternatename:_asm_f_3998208944=?Create@CMenuPool@@QAEPAVCMenu@@EPBDMMEMMPBX@Z")
extern "C" void asm_f_437b21303c();
#pragma comment(linker, "/alternatename:_asm_f_437b21303c=?AddItem@CMenu@@QAEXEEPBD@Z")
extern "C" void asm_f_660123c010();
#pragma comment(linker, "/alternatename:_asm_f_660123c010=?SetColumnTitle@CMenu@@QAEXEPBD@Z")
extern "C" void asm_f_aa3f8a265b();
#pragma comment(linker, "/alternatename:_asm_f_aa3f8a265b=?Delete@CMenuPool@@QAEHE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrInitMenu(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113bfb + 11  ; 68fb3b1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x94 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x194
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x1a4]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x19c], 0
    __asm _emit 0x75 __asm _emit 0x29  ; jne 0x1001c40b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x9c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x19c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x194]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xa0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1a0
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3de]
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x18  ; mov ebx, dword ptr [eax]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28  ; lea eax, [esp + 0x28]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1001c4a0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x50  ; lea ecx, [esp + 0x50]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x168]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea esi, [esp + 0x164]
    __asm _emit 0xbf __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, 0xc
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x4f  ; dec edi
    __asm _emit 0x75 __asm _emit 0xec  ; jne 0x1001c4c3
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x3c __asm _emit 0x80  ; cmp al, 0x80
    __asm _emit 0x77 __asm _emit 0x1a  ; ja 0x1001c4f9
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc8  ; movzx ecx, al
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x8b __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebx + ecx*4 + 0x200]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x1001c4f9
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_aa3f8a265b
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x160]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov edx, dword ptr [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov cl, byte ptr [esp + 0x1c]
    __asm _emit 0xfe __asm _emit 0xc1  ; inc cl
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov edx, dword ptr [esp + 0x30]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov ecx, dword ptr [esp + 0x38]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x44  ; lea edx, [esp + 0x44]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_3998208944
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xec __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001c625
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_660123c010
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x17  ; lea edx, [esp + 0x17]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x32 __asm _emit 0xdb  ; xor bl, bl
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm _emit 0x76 __asm _emit 0x31  ; jbe 0x1001c5a4
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_437b21303c
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0xfe __asm _emit 0xc3  ; inc bl
    __asm _emit 0x3a __asm _emit 0xd8  ; cmp bl, al
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm _emit 0x72 __asm _emit 0xcf  ; jb 0x1001c573
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x75  ; je 0x1001c621
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_660123c010
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x17  ; lea edx, [esp + 0x17]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0x32 __asm _emit 0xdb  ; xor bl, bl
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm _emit 0x76 __asm _emit 0x37  ; jbe 0x1001c621
    __asm _emit 0x8d __asm _emit 0x9b __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea ebx, [ebx]
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_437b21303c
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; mov al, byte ptr [esp + 0xf]
    __asm _emit 0xfe __asm _emit 0xc3  ; inc bl
    __asm _emit 0x3a __asm _emit 0xd8  ; cmp bl, al
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm _emit 0x72 __asm _emit 0xcf  ; jb 0x1001c5f0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x1a8], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x1a0]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0xa0 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x1a0
    __asm _emit 0xc3  ; ret 
}

// 0x0001c650
extern "C" void asm_g_113c1b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_69679c8412();
#pragma comment(linker, "/alternatename:_asm_f_69679c8412=?Show@CMenuPool@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrShowMenu(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113c1b + 11  ; 681b3c1110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x74 __asm _emit 0x29  ; je 0x1001c6cf
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0x24  ; mov eax, dword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x0a  ; mov ecx, dword ptr [edx]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_69679c8412
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001c700
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113c3b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b0a7c7cff1();
#pragma comment(linker, "/alternatename:_asm_f_b0a7c7cff1=?Hide@CMenuPool@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrHideMenu(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113c3b + 11  ; 683b3c1110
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
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x74 __asm _emit 0x29  ; je 0x1001c77f
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x04 __asm _emit 0x24  ; mov eax, dword ptr [esp]
    __asm _emit 0x8b __asm _emit 0x0a  ; mov ecx, dword ptr [edx]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_b0a7c7cff1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001c7b0
extern "C" void asm_g_113c5b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_951f4071af();
#pragma comment(linker, "/alternatename:_asm_f_951f4071af=?SetWantedLevel@CGame@@QAEXE@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerWantedLevel(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113c5b + 11  ; 685b3c1110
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
    __asm mov eax, dword ptr [asm_d_fd4553962f]  ; a13cca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x120], 0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0x74 __asm _emit 0x21  ; je 0x1001c827
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov ecx, dword ptr [esp]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_951f4071af
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001c850
extern "C" char asm_d_31d8e85e63[];
#pragma comment(linker, "/alternatename:_asm_d_31d8e85e63=?g_rpcLargeTextDrawWarning@@3QBDB") // @0x10118494
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113c7b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_be351d62f5();
#pragma comment(linker, "/alternatename:_asm_f_be351d62f5=?Create@CTextDrawPool@@QAEPAVCTextDraw@@GPBUTextDrawTransmit@@PBD@Z")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d751117ddb();
#pragma comment(linker, "/alternatename:_asm_f_d751117ddb=?AddInfoMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrShowTextDraw(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113c7b + 11  ; 687b3c1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x7c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x47c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x48c]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 4], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x20  ; mov esi, dword ptr [ecx + 0x20]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x488], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x97 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001c94f
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x3f  ; push 0x3f
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x58  ; lea ecx, [esp + 0x58]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x20 __asm _emit 0x03  ; cmp ax, 0x320
    __asm _emit 0x72 __asm _emit 0x1e  ; jb 0x1001c914
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x4f  ; je 0x1001c94f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd0  ; movzx edx, ax
    __asm _emit 0x52  ; push edx
    __asm push offset asm_d_31d8e85e63  ; 6894841110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_d751117ddb
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xeb __asm _emit 0x3b  ; jmp 0x1001c94f
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x164]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; lea ecx, [esp + 0x54]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; movzx edx, word ptr [esp + 4]
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x60 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x160]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x14 __asm _emit 0x64 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + edx + 0x164], 0
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; mov edx, dword ptr [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_be351d62f5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x488], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x80 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x480]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x88 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x488
    __asm _emit 0xc3  ; ret 
}

// 0x0001c980
extern "C" void asm_g_113c9b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_aa430c8e87();
#pragma comment(linker, "/alternatename:_asm_f_aa430c8e87=?Delete@CTextDrawPool@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrHideTextDrawForPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113c9b + 11  ; 689b3c1110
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
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x20  ; mov esi, dword ptr [ecx + 0x20]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x1001c9fa
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_aa430c8e87
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001ca30
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113cbb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_16002c09a6();
#pragma comment(linker, "/alternatename:_asm_f_16002c09a6=?SetText@CTextDraw@@QAEXPBD@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrTextDrawSetString(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113cbb + 11  ; 68bb3c1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x3c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x43c
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x44c]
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
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 4], 0
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x20  ; mov esi, dword ptr [ecx + 0x20]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x448], 0
    __asm _emit 0x74 __asm _emit 0x7e  ; je 0x1001cb12
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x20 __asm _emit 0x03  ; cmp ax, 0x320
    __asm _emit 0x77 __asm _emit 0x50  ; ja 0x1001cb12
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc8  ; movzx ecx, ax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x124]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; movzx eax, word ptr [esp + 4]
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x04 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + eax + 0x120], 0
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov ax, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0x00 __asm _emit 0x09  ; cmp ax, 0x900
    __asm _emit 0x73 __asm _emit 0x23  ; jae 0x1001cb12
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x83 __asm _emit 0x3c __asm _emit 0x86 __asm _emit 0x00  ; cmp dword ptr [esi + eax*4], 0
    __asm _emit 0x74 __asm _emit 0x1a  ; je 0x1001cb12
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x86 __asm _emit 0x00 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esi + eax*4 + 0x2400]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x1001cb12
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x120]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_16002c09a6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x448], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x440]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x48 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x448
    __asm _emit 0xc3  ; ret 
}

// 0x0001cb40
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113cdb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_32956ac16a();
#pragma comment(linker, "/alternatename:_asm_f_32956ac16a=?Create@CGangZonePool@@QAEXGMMMMK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrGangZoneCreate(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113cdb + 11  ; 68db3c1110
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
    __asm _emit 0x56  ; push esi
    __asm _emit 0xc1 __asm _emit 0xf8 __asm _emit 0x03  ; sar eax, 3
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x18  ; mov esi, dword ptr [ecx + 0x18]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x91 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001cc31
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; mov ecx, dword ptr [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_32956ac16a
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x138], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x130]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x138
    __asm _emit 0xc3  ; ret 
}

// 0x0001cc60
extern "C" void asm_g_113cfb();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_979cd66014();
#pragma comment(linker, "/alternatename:_asm_f_979cd66014=?Delete@CGangZonePool@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrGangZoneDestroy(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113cfb + 11  ; 68fb3c1110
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
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x18  ; mov esi, dword ptr [ecx + 0x18]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x1001ccda
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_979cd66014
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001cd10
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113d1b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_92b0893654();
#pragma comment(linker, "/alternatename:_asm_f_92b0893654=?StartFlashing@CGangZonePool@@QAEXGK@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrGangZoneFlash(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113d1b + 11  ; 681b3d1110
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
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x18  ; mov esi, dword ptr [ecx + 0x18]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x128], 0
    __asm _emit 0x74 __asm _emit 0x35  ; je 0x1001cda1
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov ecx, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_92b0893654
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x128], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x120]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001cdd0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113d3b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b36eba527f();
#pragma comment(linker, "/alternatename:_asm_f_b36eba527f=?StopFlashing@CGangZonePool@@QAEXG@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrGangZoneStopFlash(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113d3b + 11  ; 683b3d1110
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
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x18  ; mov esi, dword ptr [ecx + 0x18]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x124], 0
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x1001ce4a
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_b36eba527f
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001ce80
extern "C" void asm_g_113d5b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_e6d140affd[];
#pragma comment(linker, "/alternatename:_asm_d_e6d140affd=?g_renderAudioStream@@3PAVCAudioStream@@A") // @0x102aca1c
extern "C" void asm_f_00eb6f45a8();
#pragma comment(linker, "/alternatename:_asm_f_00eb6f45a8=?Play@CAudioStream@@QAEHPBDMMMM_N@Z")
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrPlayAudioStream(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113d5b + 11  ; 685b3d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x40 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x240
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
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x258], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17 __asm _emit 0x00  ; mov byte ptr [esp + 0x17], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x20], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x24], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 0
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x00  ; mov byte ptr [esp + 0x28], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0b  ; movzx ecx, byte ptr [esp + 0xb]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x13c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_e6d140affd]  ; 8b0d1cca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x1001cfba
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; mov eax, dword ptr [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x14c]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_00eb6f45a8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x4c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x24c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x244]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0001cff0
extern "C" void asm_g_113d7b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_3dbcc63731();
#pragma comment(linker, "/alternatename:_asm_f_3dbcc63731=?GameRemoveBuilding@@YAXHMMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrRemoveBuildingForPlayer(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113d7b + 11  ; 687b3d1110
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
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x13c], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x18], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x10], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0xc], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x14], 0
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x1c], 0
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
    __asm call asm_f_3dbcc63731
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x14  ; add esp, 0x14
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x130], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x128]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x134
    __asm _emit 0xc3  ; ret 
}

// 0x0001d110
extern "C" char asm_d_44a16ab2cd[];
#pragma comment(linker, "/alternatename:_asm_d_44a16ab2cd=?g_renderTextDrawSelection@@3PAVCTextDrawSelection@@A") // @0x102ac9f8
extern "C" void asm_g_113d9b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" void asm_f_03c53ea230();
#pragma comment(linker, "/alternatename:_asm_f_03c53ea230=?Enable@CTextDrawSelection@@QAEXK@Z")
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
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ClickTextDraw(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113d9b + 11  ; 689b3d1110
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
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 8], 0
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x1001d19c
    __asm _emit 0x83 __asm _emit 0x39 __asm _emit 0x00  ; cmp dword ptr [ecx], 0
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1001d19c
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_d0a4160562
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1001d1b7
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x80]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x07  ; je 0x1001d1b7
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_685a06bfcd
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x03  ; mov al, byte ptr [esp + 3]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm mov ecx, dword ptr [asm_d_44a16ab2cd]  ; 8b0df8c92a10
    __asm _emit 0x74 __asm _emit 0x10  ; je 0x1001d1d5
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x15  ; je 0x1001d1de
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_03c53ea230
    __asm _emit 0xeb __asm _emit 0x09  ; jmp 0x1001d1de
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001d1de
    __asm call asm_f_7547eda41e
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001d210
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113dbb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_de29e797ae();
#pragma comment(linker, "/alternatename:_asm_f_de29e797ae=?PerformAnimation@CActor@@QAEXPBD0MKKKKH@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void ScrSetActorAnimation(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113dbb + 11  ; 68bb3d1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x34 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x334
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
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x04  ; mov esi, dword ptr [ecx + 4]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x344], 0
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x52 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1001d3c5
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x138]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xb9 __asm _emit 0x40 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x40
    __asm _emit 0x8d __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edi, [esp + 0x23c]
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x16  ; lea eax, [esp + 0x16]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0e  ; movzx ecx, byte ptr [esp + 0xe]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x13c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; lea eax, [esp + 0x17]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; movzx ecx, byte ptr [esp + 0xf]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x23c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; lea eax, [esp + 0x24]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x11  ; lea edx, [esp + 0x11]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x13  ; lea eax, [esp + 0x13]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x12  ; lea ecx, [esp + 0x12]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; lea edx, [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; lea ecx, [esp + 0x2c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0e  ; movzx eax, byte ptr [esp + 0xe]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; movzx ecx, byte ptr [esp + 0xf]
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x04 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + eax + 0x138], 0
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov ax, word ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xe8 __asm _emit 0x03  ; cmp ax, 0x3e8
    __asm _emit 0xc6 __asm _emit 0x84 __asm _emit 0x0c __asm _emit 0x38 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [esp + ecx + 0x238], 0
    __asm _emit 0x73 __asm _emit 0x4f  ; jae 0x1001d3c5
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x86 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + eax*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x41  ; je 0x1001d3c5
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x86 __asm _emit 0x04  ; mov eax, dword ptr [esi + eax*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x39  ; je 0x1001d3c5
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x12  ; movzx ecx, byte ptr [esp + 0x12]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x17  ; movzx edx, byte ptr [esp + 0x17]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x19  ; movzx ecx, byte ptr [esp + 0x19]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; movzx edx, byte ptr [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2c  ; mov ecx, dword ptr [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x94 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea edx, [esp + 0x150]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x54 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x254]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_de29e797ae
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x344], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x33c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x0001d3f0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113ddb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_383bc54462();
#pragma comment(linker, "/alternatename:_asm_f_383bc54462=?ClearTasks@CActor@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrClearActorAnimations(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113ddb + 11  ; 68db3d1110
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
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x12c], 0
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x04  ; mov eax, dword ptr [edx + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x1001d484
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xe8 __asm _emit 0x03  ; cmp cx, 0x3e8
    __asm _emit 0x73 __asm _emit 0x1b  ; jae 0x1001d484
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x0d  ; je 0x1001d484
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x88 __asm _emit 0x04  ; mov ecx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1001d484
    __asm call asm_f_383bc54462
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; lea ecx, [esp + 4]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x20 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x120], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x118]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001d4b0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113dfb();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e21f92a28b();
#pragma comment(linker, "/alternatename:_asm_f_e21f92a28b=?SetRotation@CActor@@QAEXM@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetActorRotation(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113dfb + 11  ; 68fb3d1110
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
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x1001d55b
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xe8 __asm _emit 0x03  ; cmp cx, 0x3e8
    __asm _emit 0x73 __asm _emit 0x20  ; jae 0x1001d55b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1001d55b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x88 __asm _emit 0x04  ; mov ecx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001d55b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_e21f92a28b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001d590
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113e1b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_577e736fbf();
#pragma comment(linker, "/alternatename:_asm_f_577e736fbf=?Teleport@CEntity@@QAEXMMM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetActorPosition(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113e1b + 11  ; 681b3e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; lea eax, [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x138], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm call asm_f_eca8bc8aa6
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x04  ; mov eax, dword ptr [edx + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x35  ; je 0x1001d669
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xe8 __asm _emit 0x03  ; cmp cx, 0x3e8
    __asm _emit 0x73 __asm _emit 0x2a  ; jae 0x1001d669
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x1c  ; je 0x1001d669
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x88 __asm _emit 0x04  ; mov ecx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x1001d669
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x08  ; mov edx, dword ptr [esp + 8]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov eax, dword ptr [esp + 8]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_577e736fbf
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; lea ecx, [esp + 0x10]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x2c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x12c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x0001d6a0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_g_113e3b();  // unwind funclets and handler stub, at the end of the file
extern "C" void asm_f_7f5786caff();
#pragma comment(linker, "/alternatename:_asm_f_7f5786caff=?SetHealth@CActor@@QAEXM@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetActorHealth(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113e3b + 11  ; 683b3e1110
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
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_eca8bc8aa6
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x82 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x04  ; mov eax, dword ptr [eax + 4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x2b  ; je 0x1001d74b
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x0c __asm _emit 0x24  ; mov cx, word ptr [esp]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xe8 __asm _emit 0x03  ; cmp cx, 0x3e8
    __asm _emit 0x73 __asm _emit 0x20  ; jae 0x1001d74b
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x94 __asm _emit 0x88 __asm _emit 0xa4 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + ecx*4 + 0xfa4]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1001d74b
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x88 __asm _emit 0x04  ; mov ecx, dword ptr [eax + ecx*4 + 4]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001d74b
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x04  ; mov edx, dword ptr [esp + 4]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_7f5786caff
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x128
    __asm _emit 0xc3  ; ret 
}

// 0x0001d780
extern "C" void asm_g_113e5b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_297d7cae8b[];
#pragma comment(linker, "/alternatename:_asm_d_297d7cae8b=?g_customModels@@3PAVCCustomModels@@A") // @0x102aca28
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrRpc48(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113e5b + 11  ; 685b3e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x18 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x118
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x128]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; lea ecx, [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x130], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm call asm_f_eca8bc8aa6
    __asm mov eax, dword ptr [asm_d_297d7cae8b]  ; a128ca2a10
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x1e  ; je 0x1001d804
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x04  ; mov ecx, dword ptr [esp + 4]
    __asm _emit 0x39 __asm _emit 0x88 __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [eax + 0x217], ecx
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1001d804
    __asm _emit 0x89 __asm _emit 0x88 __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [eax + 0x217], ecx
    __asm _emit 0x88 __asm _emit 0x98 __asm _emit 0x21 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [eax + 0x221], bl
    __asm _emit 0x88 __asm _emit 0x98 __asm _emit 0x20 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [eax + 0x220], bl
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; lea ecx, [esp + 8]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x124], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x1c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x11c]
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x124
    __asm _emit 0xc3  ; ret 
}

// 0x0001d830
extern "C" void asm_g_113e7b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_d903194c5c[];
#pragma comment(linker, "/alternatename:_asm_d_d903194c5c=?g_deviceDeathWindow@@3PAEA") // @0x102aca18
extern "C" void asm_f_07f087fb09();
#pragma comment(linker, "/alternatename:_asm_f_07f087fb09=?AddMessage@CDeathWindow@@QAEXPBD0KKE@Z")
extern "C" void asm_f_27365a27fe();
#pragma comment(linker, "/alternatename:_asm_f_27365a27fe=?GetPlayer@CPlayerPool@@QAEPAVCRemotePlayer@@G@Z")
extern "C" void asm_f_b806425d22();
#pragma comment(linker, "/alternatename:_asm_f_b806425d22=?GetColorAsARGB@CLocalPlayer@@QAEKXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_e4a6e16ee1();
#pragma comment(linker, "/alternatename:_asm_f_e4a6e16ee1=?GetColorAsARGB@CRemotePlayer@@QAEKXZ")
extern "C" void asm_f_eb5ab76064();
#pragma comment(linker, "/alternatename:_asm_f_eb5ab76064=?GetName@CPlayerPool@@QAEPBDG@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrDeathMessage(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113e7b + 11  ; 687b3e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x124
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x134]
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
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; lea edx, [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x40 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x140], ebx
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; mov eax, dword ptr [esp + 0xc]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xff __asm _emit 0xff  ; cmp ax, 0xffff
    __asm _emit 0x75 __asm _emit 0x2b  ; jne 0x1001d8f1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x134], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x124]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; mov edi, dword ptr [esp + 0x18]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; cmp di, 0xffff
    __asm _emit 0x74 __asm _emit 0x6f  ; je 0x1001d96d
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x3e  ; cmp word ptr [esi], di
    __asm _emit 0x75 __asm _emit 0x34  ; jne 0x1001d937
    __asm _emit 0x83 __asm _emit 0x7e __asm _emit 0x1a __asm _emit 0x10  ; cmp dword ptr [esi + 0x1a], 0x10
    __asm _emit 0x72 __asm _emit 0x17  ; jb 0x1001d920
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x06  ; mov edx, dword ptr [esi + 6]
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm call asm_f_b806425d22
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0xeb __asm _emit 0x53  ; jmp 0x1001d973
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x8d __asm _emit 0x46 __asm _emit 0x06  ; lea eax, [esi + 6]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm call asm_f_b806425d22
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0xeb __asm _emit 0x3c  ; jmp 0x1001d973
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xec __asm _emit 0x03  ; cmp di, 0x3ec
    __asm _emit 0x73 __asm _emit 0x2f  ; jae 0x1001d96d
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xcf  ; movzx ecx, di
    __asm _emit 0x39 __asm _emit 0x9c __asm _emit 0x8e __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [esi + ecx*4 + 0xfd6], ebx
    __asm _emit 0x74 __asm _emit 0x23  ; je 0x1001d96d
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_eb5ab76064
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm call asm_f_27365a27fe
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_e4a6e16ee1
    __asm _emit 0x8b __asm _emit 0xe8  ; mov ebp, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x1001d973
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ebx
    __asm _emit 0x33 __asm _emit 0xed  ; xor ebp, ebp
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x06  ; cmp word ptr [esi], ax
    __asm _emit 0x75 __asm _emit 0x20  ; jne 0x1001d998
    __asm _emit 0x83 __asm _emit 0x7e __asm _emit 0x1a __asm _emit 0x10  ; cmp dword ptr [esi + 0x1a], 0x10
    __asm _emit 0x72 __asm _emit 0x0d  ; jb 0x1001d98b
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x8b __asm _emit 0x5e __asm _emit 0x06  ; mov ebx, dword ptr [esi + 6]
    __asm call asm_f_b806425d22
    __asm _emit 0xeb __asm _emit 0x4a  ; jmp 0x1001d9d5
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x1e  ; mov ecx, dword ptr [esi + 0x1e]
    __asm _emit 0x8d __asm _emit 0x5e __asm _emit 0x06  ; lea ebx, [esi + 6]
    __asm call asm_f_b806425d22
    __asm _emit 0xeb __asm _emit 0x3d  ; jmp 0x1001d9d5
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x73 __asm _emit 0x35  ; jae 0x1001d9d3
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd0  ; movzx edx, ax
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x96 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esi + edx*4 + 0xfd6]
    __asm _emit 0x3b __asm _emit 0xcb  ; cmp ecx, ebx
    __asm _emit 0x8d __asm _emit 0x3c __asm _emit 0x96  ; lea edi, [esi + edx*4]
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x1001d9d3
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_eb5ab76064
    __asm _emit 0x8b __asm _emit 0x7f __asm _emit 0x26  ; mov edi, dword ptr [edi + 0x26]
    __asm _emit 0x85 __asm _emit 0xff  ; test edi, edi
    __asm _emit 0x8b __asm _emit 0xd8  ; mov ebx, eax
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001d9ca
    __asm _emit 0x8b __asm _emit 0x4f __asm _emit 0x08  ; mov ecx, dword ptr [edi + 8]
    __asm call asm_f_e4a6e16ee1
    __asm _emit 0xeb __asm _emit 0x0b  ; jmp 0x1001d9d5
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm call asm_f_e4a6e16ee1
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x1001d9d5
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm mov ecx, dword ptr [asm_d_d903194c5c]  ; 8b0d18ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1001d9f1
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov edx, dword ptr [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x50  ; push eax
    __asm call asm_f_07f087fb09
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x13c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x34 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x134]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x130
    __asm _emit 0xc3  ; ret 
}

// 0x0001da90
extern "C" void asm_g_113e9b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_d195cd7411();
#pragma comment(linker, "/alternatename:_asm_f_d195cd7411=?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
__declspec(naked) void ScrSetPlayerName(RPCParameters* parameters)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_113e9b + 11  ; 689b3e1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x38 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x138
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x48 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x148]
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
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_cc40b4de1c
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x88 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x71 __asm _emit 0x08  ; mov esi, dword ptr [ecx + 8]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x50 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x150], 0
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0e  ; lea eax, [esp + 0xe]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x06  ; mov al, byte ptr [esp + 6]
    __asm _emit 0x3c __asm _emit 0x18  ; cmp al, 0x18
    __asm _emit 0x0f __asm _emit 0x87 __asm _emit 0x9f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; ja 0x1001dbb7
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc8  ; movzx ecx, al
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x30  ; lea ecx, [esp + 0x30]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; lea eax, [esp + 0xf]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x06  ; movzx ecx, byte ptr [esp + 6]
    __asm _emit 0x80 __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x07 __asm _emit 0x01  ; cmp byte ptr [esp + 7], 1
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x0c __asm _emit 0x0c __asm _emit 0x00  ; mov byte ptr [esp + ecx + 0xc], 0
    __asm _emit 0x75 __asm _emit 0x3b  ; jne 0x1001db88
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x08  ; mov ax, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x77 __asm _emit 0x30  ; ja 0x1001db88
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xd0  ; movzx edx, ax
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x96 __asm _emit 0x26  ; mov edx, dword ptr [esi + edx*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x25  ; je 0x1001db88
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x78 __asm _emit 0x01  ; lea edi, [eax + 1]
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x1001db70
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001db70
    __asm _emit 0x2b __asm _emit 0xc7  ; sub eax, edi
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4a __asm _emit 0x10  ; lea ecx, [edx + 0x10]
    __asm call asm_f_d195cd7411
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x08  ; mov cx, word ptr [esp + 8]
    __asm _emit 0x66 __asm _emit 0x39 __asm _emit 0x0e  ; cmp word ptr [esi], cx
    __asm _emit 0x75 __asm _emit 0x25  ; jne 0x1001dbb7
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8d __asm _emit 0xa4 __asm _emit 0x24 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; lea esp, [esp]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001dba0
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; lea edx, [esp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4e __asm _emit 0x02  ; lea ecx, [esi + 2]
    __asm call asm_f_d195cd7411
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x144], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x3c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x13c]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x144
    __asm _emit 0xc3  ; ret 
}

// 0x0001dbf0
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
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183A0), ScrRpc125);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectatePlayer), ScrPlayerSpectatePlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrPlayerSpectateVehicle), ScrPlayerSpectateVehicle);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrMoveVehicleComponent), ScrMoveVehicleComponent);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrForceClassSelection), ScrForceClassSelection);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrAttachObjectToPlayer), ScrAttachObjectToPlayer);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrInitMenu), ScrInitMenu);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrShowMenu), ScrShowMenu);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcScrHideMenu), ScrHideMenu);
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
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183EC), ScrPlayerOpcode052C);
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001183E8), ScrPlayerOpcode03FD);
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
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown0011830C), ScrRpc64);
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
    client->RegisterAsRemoteProcedureCall(const_cast<int*>(&g_rpcUnknown001182D8), ScrRpc48);
}

// Out-of-line helpers the original keeps here (nothing calls them); transcribed (see tools: asmgen.py).
// 0x00017760
__declspec(naked) void CLocalPlayer::ClearSurfingEntityAndMode()
{
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x89 __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ecx + 0x2de], eax
    __asm _emit 0x89 __asm _emit 0x81 __asm _emit 0xe6 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ecx + 0x2e6], eax
    __asm _emit 0xc3  ; ret
}
// 0x00017780
__declspec(naked) void CLocalPlayer::SetTeam(BYTE)
{
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x88 __asm _emit 0x81 __asm _emit 0x30 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x130], al
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x000177b0
__declspec(naked) DWORD CMenuPool::GetActiveState(BYTE)
{
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov al, byte ptr [esp + 4]
    __asm _emit 0x3c __asm _emit 0x80  ; cmp al, 0x80
    __asm _emit 0x76 __asm _emit 0x05  ; jbe 0x100177bd
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xc0  ; movzx eax, al
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x81 __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + eax*4 + 0x200]
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x00017820
__declspec(naked) void CCustomModels::SetActiveVirtualWorld(DWORD)
{
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov eax, dword ptr [esp + 4]
    __asm _emit 0x39 __asm _emit 0x81 __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp dword ptr [ecx + 0x217], eax
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x10017840
    __asm _emit 0x89 __asm _emit 0x81 __asm _emit 0x17 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ecx + 0x217], eax
    __asm _emit 0x32 __asm _emit 0xc0  ; xor al, al
    __asm _emit 0x88 __asm _emit 0x81 __asm _emit 0x21 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x221], al
    __asm _emit 0x88 __asm _emit 0x81 __asm _emit 0x20 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov byte ptr [ecx + 0x220], al
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x0001da20
__declspec(naked) void CPlayerInfo::SetName(const char*)
{
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x08  ; mov esi, dword ptr [esp + 8]
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x78 __asm _emit 0x01  ; lea edi, [eax + 1]
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x1001da30
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x10  ; mov dl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xd2  ; test dl, dl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001da30
    __asm _emit 0x2b __asm _emit 0xc7  ; sub eax, edi
    __asm _emit 0x50  ; push eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x83 __asm _emit 0xc1 __asm _emit 0x10  ; add ecx, 0x10
    __asm call asm_f_d195cd7411
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}
// 0x0001da50
__declspec(naked) void CPlayerPool::SetName(WORD, const char*)
{
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04  ; mov ax, word ptr [esp + 4]
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xec __asm _emit 0x03  ; cmp ax, 0x3ec
    __asm _emit 0x77 __asm _emit 0x2b  ; ja 0x1001da86
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc0  ; movzx eax, ax
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x81 __asm _emit 0x26  ; mov edx, dword ptr [ecx + eax*4 + 0x26]
    __asm _emit 0x85 __asm _emit 0xd2  ; test edx, edx
    __asm _emit 0x74 __asm _emit 0x20  ; je 0x1001da86
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x0c  ; mov esi, dword ptr [esp + 0xc]
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x78 __asm _emit 0x01  ; lea edi, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x1001da71
    __asm _emit 0x2b __asm _emit 0xc7  ; sub eax, edi
    __asm _emit 0x50  ; push eax
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x4a __asm _emit 0x10  ; lea ecx, [edx + 0x10]
    __asm call asm_f_d195cd7411
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0xc2 __asm _emit 0x08 __asm _emit 0x00  ; ret 8
}

// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
// 017860: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1133bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1133bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1133bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1133bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1133bb, (const void*)0x19930520, (const void*)0x1, asm_t_1133bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 017960: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1133db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1133db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1133db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1133db[9] = {(const void*)0xffffffff, (const void*)asm_g_1133db, (const void*)0x19930520, (const void*)0x1, asm_t_1133db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 017a60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1133fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1133fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1133fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1133fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1133fb, (const void*)0x19930520, (const void*)0x1, asm_t_1133fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 017b00: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11341b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11341b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11341b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11341b[9] = {(const void*)0xffffffff, (const void*)asm_g_11341b, (const void*)0x19930520, (const void*)0x1, asm_t_11341b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018090: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11343b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11343b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11343b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11343b[9] = {(const void*)0xffffffff, (const void*)asm_g_11343b, (const void*)0x19930520, (const void*)0x1, asm_t_11343b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0181a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11345b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11345b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11345b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11345b[9] = {(const void*)0xffffffff, (const void*)asm_g_11345b, (const void*)0x19930520, (const void*)0x1, asm_t_11345b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018250: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11347b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11347b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11347b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11347b[9] = {(const void*)0xffffffff, (const void*)asm_g_11347b, (const void*)0x19930520, (const void*)0x1, asm_t_11347b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018350: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11349b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11349b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11349b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11349b[9] = {(const void*)0xffffffff, (const void*)asm_g_11349b, (const void*)0x19930520, (const void*)0x1, asm_t_11349b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018450: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1134bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1134bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1134bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1134bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1134bb, (const void*)0x19930520, (const void*)0x1, asm_t_1134bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0185c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1134db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1134db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1134db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1134db[9] = {(const void*)0xffffffff, (const void*)asm_g_1134db, (const void*)0x19930520, (const void*)0x1, asm_t_1134db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018670: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1134fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1134fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1134fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1134fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1134fb, (const void*)0x19930520, (const void*)0x1, asm_t_1134fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018750: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11351b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11351b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11351b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11351b[9] = {(const void*)0xffffffff, (const void*)asm_g_11351b, (const void*)0x19930520, (const void*)0x1, asm_t_11351b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018800: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11353b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11353b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11353b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11353b[9] = {(const void*)0xffffffff, (const void*)asm_g_11353b, (const void*)0x19930520, (const void*)0x1, asm_t_11353b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0188b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11355b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11355b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11355b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11355b[9] = {(const void*)0xffffffff, (const void*)asm_g_11355b, (const void*)0x19930520, (const void*)0x1, asm_t_11355b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018950: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11357b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11357b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11357b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11357b[9] = {(const void*)0xffffffff, (const void*)asm_g_11357b, (const void*)0x19930520, (const void*)0x1, asm_t_11357b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018a00: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11359b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11359b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11359b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11359b[9] = {(const void*)0xffffffff, (const void*)asm_g_11359b, (const void*)0x19930520, (const void*)0x1, asm_t_11359b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018b40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1135bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1135bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1135bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1135bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1135bb, (const void*)0x19930520, (const void*)0x1, asm_t_1135bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018c80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1135db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1135db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1135db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1135db[9] = {(const void*)0xffffffff, (const void*)asm_g_1135db, (const void*)0x19930520, (const void*)0x1, asm_t_1135db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018e50: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1135fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1135fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1135fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1135fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1135fb, (const void*)0x19930520, (const void*)0x1, asm_t_1135fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 018f70: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11361b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11361b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11361b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11361b[9] = {(const void*)0xffffffff, (const void*)asm_g_11361b, (const void*)0x19930520, (const void*)0x1, asm_t_11361b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019080: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11363b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11363b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11363b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11363b[9] = {(const void*)0xffffffff, (const void*)asm_g_11363b, (const void*)0x19930520, (const void*)0x1, asm_t_11363b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019130: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11365b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11365b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11365b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11365b[9] = {(const void*)0xffffffff, (const void*)asm_g_11365b, (const void*)0x19930520, (const void*)0x1, asm_t_11365b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019240: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11367b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11367b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11367b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11367b[9] = {(const void*)0xffffffff, (const void*)asm_g_11367b, (const void*)0x19930520, (const void*)0x1, asm_t_11367b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019330: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11369b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11369b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11369b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11369b[9] = {(const void*)0xffffffff, (const void*)asm_g_11369b, (const void*)0x19930520, (const void*)0x1, asm_t_11369b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019420: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1136bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1136bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x228]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1136bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1136bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1136bb, (const void*)0x19930520, (const void*)0x1, asm_t_1136bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019530: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1136db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1136db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1136db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1136db[9] = {(const void*)0xffffffff, (const void*)asm_g_1136db, (const void*)0x19930520, (const void*)0x1, asm_t_1136db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0195d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1136fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1136fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1136fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1136fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1136fb, (const void*)0x19930520, (const void*)0x1, asm_t_1136fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0196a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11371b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11371b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11371b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11371b[9] = {(const void*)0xffffffff, (const void*)asm_g_11371b, (const void*)0x19930520, (const void*)0x1, asm_t_11371b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0197a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11373b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11373b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11373b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11373b[9] = {(const void*)0xffffffff, (const void*)asm_g_11373b, (const void*)0x19930520, (const void*)0x1, asm_t_11373b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0198b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11375b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11375b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11375b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11375b[9] = {(const void*)0xffffffff, (const void*)asm_g_11375b, (const void*)0x19930520, (const void*)0x1, asm_t_11375b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019990: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11377b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11377b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11377b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11377b[9] = {(const void*)0xffffffff, (const void*)asm_g_11377b, (const void*)0x19930520, (const void*)0x1, asm_t_11377b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019a60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11379b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11379b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11379b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11379b[9] = {(const void*)0xffffffff, (const void*)asm_g_11379b, (const void*)0x19930520, (const void*)0x1, asm_t_11379b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019b20: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1137bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1137bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1137bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1137bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1137bb, (const void*)0x19930520, (const void*)0x1, asm_t_1137bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019c20: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1137db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1137db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1137db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1137db[9] = {(const void*)0xffffffff, (const void*)asm_g_1137db, (const void*)0x19930520, (const void*)0x1, asm_t_1137db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019dc0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1137fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1137fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1137fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1137fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1137fb, (const void*)0x19930520, (const void*)0x1, asm_t_1137fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019e60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11381b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11381b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11381b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11381b[9] = {(const void*)0xffffffff, (const void*)asm_g_11381b, (const void*)0x19930520, (const void*)0x1, asm_t_11381b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 019f40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11383b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11383b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11383b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11383b[9] = {(const void*)0xffffffff, (const void*)asm_g_11383b, (const void*)0x19930520, (const void*)0x1, asm_t_11383b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a030: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11385b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11385b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11385b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11385b[9] = {(const void*)0xffffffff, (const void*)asm_g_11385b, (const void*)0x19930520, (const void*)0x1, asm_t_11385b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a0d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11387b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11387b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11387b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11387b[9] = {(const void*)0xffffffff, (const void*)asm_g_11387b, (const void*)0x19930520, (const void*)0x1, asm_t_11387b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a170: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11389b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11389b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11389b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11389b[9] = {(const void*)0xffffffff, (const void*)asm_g_11389b, (const void*)0x19930520, (const void*)0x1, asm_t_11389b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a230: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1138bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1138bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1138bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1138bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1138bb, (const void*)0x19930520, (const void*)0x1, asm_t_1138bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a2c0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1138db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1138db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1138db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1138db[9] = {(const void*)0xffffffff, (const void*)asm_g_1138db, (const void*)0x19930520, (const void*)0x1, asm_t_1138db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a3e0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1138fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1138fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1138fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1138fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1138fb, (const void*)0x19930520, (const void*)0x1, asm_t_1138fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a480: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11391b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11391b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfc __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x328]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11391b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11391b[9] = {(const void*)0xffffffff, (const void*)asm_g_11391b, (const void*)0x19930520, (const void*)0x1, asm_t_11391b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a690: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11393b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11393b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11393b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11393b[9] = {(const void*)0xffffffff, (const void*)asm_g_11393b, (const void*)0x19930520, (const void*)0x1, asm_t_11393b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a740: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11395b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11395b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11395b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11395b[9] = {(const void*)0xffffffff, (const void*)asm_g_11395b, (const void*)0x19930520, (const void*)0x1, asm_t_11395b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a800: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11397b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11397b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11397b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11397b[9] = {(const void*)0xffffffff, (const void*)asm_g_11397b, (const void*)0x19930520, (const void*)0x1, asm_t_11397b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a8a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11399b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11399b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11399b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11399b[9] = {(const void*)0xffffffff, (const void*)asm_g_11399b, (const void*)0x19930520, (const void*)0x1, asm_t_11399b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01a980: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1139bb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1139bb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1139bb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1139bb[9] = {(const void*)0xffffffff, (const void*)asm_g_1139bb, (const void*)0x19930520, (const void*)0x1, asm_t_1139bb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01aac0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1139db[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1139db()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1139db + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1139db[9] = {(const void*)0xffffffff, (const void*)asm_g_1139db, (const void*)0x19930520, (const void*)0x1, asm_t_1139db, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01ae70: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_1139fb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_1139fb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_1139fb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_1139fb[9] = {(const void*)0xffffffff, (const void*)asm_g_1139fb, (const void*)0x19930520, (const void*)0x1, asm_t_1139fb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b1d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113a1b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113a1b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xb8 __asm _emit 0xf3 __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0xc48]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113a1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113a1b[9] = {(const void*)0xffffffff, (const void*)asm_g_113a1b, (const void*)0x19930520, (const void*)0x1, asm_t_113a1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b540: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113a3b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113a3b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113a3b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113a3b[9] = {(const void*)0xffffffff, (const void*)asm_g_113a3b, (const void*)0x19930520, (const void*)0x1, asm_t_113a3b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b650: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113a5b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113a5b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113a5b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113a5b[9] = {(const void*)0xffffffff, (const void*)asm_g_113a5b, (const void*)0x19930520, (const void*)0x1, asm_t_113a5b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b750: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113a7b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113a7b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113a7b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113a7b[9] = {(const void*)0xffffffff, (const void*)asm_g_113a7b, (const void*)0x19930520, (const void*)0x1, asm_t_113a7b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b840: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113a9b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113a9b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113a9b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113a9b[9] = {(const void*)0xffffffff, (const void*)asm_g_113a9b, (const void*)0x19930520, (const void*)0x1, asm_t_113a9b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01b950: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113abb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113abb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113abb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113abb[9] = {(const void*)0xffffffff, (const void*)asm_g_113abb, (const void*)0x19930520, (const void*)0x1, asm_t_113abb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01ba30: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113adb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113adb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113adb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113adb[9] = {(const void*)0xffffffff, (const void*)asm_g_113adb, (const void*)0x19930520, (const void*)0x1, asm_t_113adb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01bbe0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113afb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113afb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113afb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113afb[9] = {(const void*)0xffffffff, (const void*)asm_g_113afb, (const void*)0x19930520, (const void*)0x1, asm_t_113afb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01bca0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113b1b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113b1b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113b1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113b1b[9] = {(const void*)0xffffffff, (const void*)asm_g_113b1b, (const void*)0x19930520, (const void*)0x1, asm_t_113b1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01bd60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113b3b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113b3b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113b3b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113b3b[9] = {(const void*)0xffffffff, (const void*)asm_g_113b3b, (const void*)0x19930520, (const void*)0x1, asm_t_113b3b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01be80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113b5b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113b5b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113b5b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113b5b[9] = {(const void*)0xffffffff, (const void*)asm_g_113b5b, (const void*)0x19930520, (const void*)0x1, asm_t_113b5b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01bf30: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113b7b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113b7b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113b7b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113b7b[9] = {(const void*)0xffffffff, (const void*)asm_g_113b7b, (const void*)0x19930520, (const void*)0x1, asm_t_113b7b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c010: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113b9b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113b9b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113b9b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113b9b[9] = {(const void*)0xffffffff, (const void*)asm_g_113b9b, (const void*)0x19930520, (const void*)0x1, asm_t_113b9b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c0f0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113bbb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113bbb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113bbb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113bbb[9] = {(const void*)0xffffffff, (const void*)asm_g_113bbb, (const void*)0x19930520, (const void*)0x1, asm_t_113bbb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c1d0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113bdb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113bdb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x128]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113bdb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113bdb[9] = {(const void*)0xffffffff, (const void*)asm_g_113bdb, (const void*)0x19930520, (const void*)0x1, asm_t_113bdb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c390: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113bfb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113bfb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xa0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x160]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113bfb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113bfb[9] = {(const void*)0xffffffff, (const void*)asm_g_113bfb, (const void*)0x19930520, (const void*)0x1, asm_t_113bfb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c650: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113c1b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113c1b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113c1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113c1b[9] = {(const void*)0xffffffff, (const void*)asm_g_113c1b, (const void*)0x19930520, (const void*)0x1, asm_t_113c1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c700: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113c3b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113c3b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113c3b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113c3b[9] = {(const void*)0xffffffff, (const void*)asm_g_113c3b, (const void*)0x19930520, (const void*)0x1, asm_t_113c3b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c7b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113c5b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113c5b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113c5b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113c5b[9] = {(const void*)0xffffffff, (const void*)asm_g_113c5b, (const void*)0x19930520, (const void*)0x1, asm_t_113c5b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c850: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113c7b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113c7b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xc0 __asm _emit 0xfb __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x440]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113c7b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113c7b[9] = {(const void*)0xffffffff, (const void*)asm_g_113c7b, (const void*)0x19930520, (const void*)0x1, asm_t_113c7b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01c980: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113c9b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113c9b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113c9b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113c9b[9] = {(const void*)0xffffffff, (const void*)asm_g_113c9b, (const void*)0x19930520, (const void*)0x1, asm_t_113c9b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01ca30: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113cbb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113cbb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xc0 __asm _emit 0xfb __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x440]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113cbb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113cbb[9] = {(const void*)0xffffffff, (const void*)asm_g_113cbb, (const void*)0x19930520, (const void*)0x1, asm_t_113cbb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01cb40: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113cdb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113cdb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113cdb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113cdb[9] = {(const void*)0xffffffff, (const void*)asm_g_113cdb, (const void*)0x19930520, (const void*)0x1, asm_t_113cdb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01cc60: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113cfb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113cfb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113cfb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113cfb[9] = {(const void*)0xffffffff, (const void*)asm_g_113cfb, (const void*)0x19930520, (const void*)0x1, asm_t_113cfb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01cd10: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113d1b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113d1b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113d1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113d1b[9] = {(const void*)0xffffffff, (const void*)asm_g_113d1b, (const void*)0x19930520, (const void*)0x1, asm_t_113d1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01cdd0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113d3b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113d3b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113d3b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113d3b[9] = {(const void*)0xffffffff, (const void*)asm_g_113d3b, (const void*)0x19930520, (const void*)0x1, asm_t_113d3b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01ce80: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113d5b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113d5b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd0 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x230]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113d5b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113d5b[9] = {(const void*)0xffffffff, (const void*)asm_g_113d5b, (const void*)0x19930520, (const void*)0x1, asm_t_113d5b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01cff0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113d7b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113d7b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113d7b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113d7b[9] = {(const void*)0xffffffff, (const void*)asm_g_113d7b, (const void*)0x19930520, (const void*)0x1, asm_t_113d7b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d110: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113d9b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113d9b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113d9b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113d9b[9] = {(const void*)0xffffffff, (const void*)asm_g_113d9b, (const void*)0x19930520, (const void*)0x1, asm_t_113d9b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d210: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113dbb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113dbb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd8 __asm _emit 0xfc __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x328]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113dbb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113dbb[9] = {(const void*)0xffffffff, (const void*)asm_g_113dbb, (const void*)0x19930520, (const void*)0x1, asm_t_113dbb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d3f0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113ddb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113ddb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113ddb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113ddb[9] = {(const void*)0xffffffff, (const void*)asm_g_113ddb, (const void*)0x19930520, (const void*)0x1, asm_t_113ddb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d4b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113dfb[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113dfb()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113dfb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113dfb[9] = {(const void*)0xffffffff, (const void*)asm_g_113dfb, (const void*)0x19930520, (const void*)0x1, asm_t_113dfb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d590: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113e1b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113e1b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113e1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113e1b[9] = {(const void*)0xffffffff, (const void*)asm_g_113e1b, (const void*)0x19930520, (const void*)0x1, asm_t_113e1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d6a0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113e3b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113e3b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113e3b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113e3b[9] = {(const void*)0xffffffff, (const void*)asm_g_113e3b, (const void*)0x19930520, (const void*)0x1, asm_t_113e3b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d780: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113e5b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113e5b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113e5b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113e5b[9] = {(const void*)0xffffffff, (const void*)asm_g_113e5b, (const void*)0x19930520, (const void*)0x1, asm_t_113e5b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01d830: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113e7b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113e7b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113e7b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113e7b[9] = {(const void*)0xffffffff, (const void*)asm_g_113e7b, (const void*)0x19930520, (const void*)0x1, asm_t_113e7b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 01da90: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_113e9b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_113e9b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_113e9b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_113e9b[9] = {(const void*)0xffffffff, (const void*)asm_g_113e9b, (const void*)0x19930520, (const void*)0x1, asm_t_113e9b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
