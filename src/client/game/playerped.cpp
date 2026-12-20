#include "game/playerped.h"
#include "exceptions.h"
#include "game/aimstuff.h"
#include "game/textdraw.h"
#include "main.h"
#include "game/animation.h"
#include "game/building_removal.h"
#include "game/debug.h"
#include "game/game.h"
#include "game/hooks.h"
#include "game/keystuff.h"
#include "game/scripting.h"
#include "game/task.h"
#include "game/util.h"
#include "gui.h"
#include "label.h"
#include "net/localplayer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
// Between the flags and the matrix caches: the scene raster depth and width
// (g_rwImageDepth, g_rwImageWidth in game/util.cpp).
// 0x002a9da0
__declspec(selectany) DWORD g_gameLocalPedMatrix;
// 0x002a9da4
__declspec(selectany) DWORD g_gameVehicleMatrix;
#include "game/util.h"
#include "NetworkTypes.h"
#include "game/aimstuff.h"
#include "exceptions.h"
#include "game/keystuff.h"
#include "game/vehicle.h"
// 0x002a92a0
__declspec(selectany) void* g_pedCommandTaskSnapshot;
#include "game/entity.h"
// 0x0011f258
extern __declspec(selectany) const float g_pedFloorRayLength = 1.75f;
// 0x0018f4a4
__declspec(selectany) DWORD g_pedVehicleEntryFlag;
#include "net/vehiclepool.h"
#include <stdlib.h>
// 0x002a92a4
__declspec(selectany) DWORD g_pedDrunkVehicleTick;
// 0x00117668
extern __declspec(selectany) const float g_pedDrunkSpeedThreshold = 0.05f;
// 0x0011f15c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedDetachParachute = {0x682, "ifffi"}
;
// 0x0011f148
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedDestroyParachute = {0x9a2, "i"}
;
// 0x0011f238
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedDropStuff = {0x70a, "iifffiissi"}
;
// 0x0011efcc
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedWarpFromVehicle = {0x362, "ifff"}
;
// 0x0011f320
extern __declspec(selectany) const char g_pedNullAnimation[5] = "NULL";
// 0x0011ef54
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedGetCurrentWeaponCommand = {0x470, "iv"}
;
// 0x0011ef40
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedSetArmedWeaponCommand = {0x1b9, "ii"}
;
// 0x0011f0d0
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCommand087e = {0x87e, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef90
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCommand0446 = {0x446, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011e604
extern __declspec(selectany) const Scripting::OpcodeInfo g_entityTeleportCommand = {0x7c7, {0x69, 0x66, 0x66, 0x66, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f1c0
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedFightingStyleCommand = {0x7fe, {0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f198
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCellphoneCommand = {0x729, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011eef0
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedDeleteArrowCommand = {0x164, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef18
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedSpawnInfoCommand = {0x16c, {0x66, 0x66, 0x66, 0x66, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f1ac
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedHandsUpCommand = {0x5c4, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef7c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedImmunitiesCommand = {0x2ab, {0x69, 0x69, 0x69, 0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f01c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedRotationCommand = {0x173, {0x69, 0x66, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f1d4
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedParachuteCleanupCommand = {0x108, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ee8c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCreateArrowCommand = {0x187, {0x69, 0x76, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef04
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedArrowColorCommand = {0x165, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f184
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedArrowModeCommand = {0x18b, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ae68
extern __declspec(selectany) const double g_pedParachuteZero = 0.0;
// 0x0011f1e8
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedStopUrinationEffectCommand = {0x650, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f008
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedExitVehicleCommand = {0x5cd, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f0a8
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedApplyAnimationCommand = {0x812, {0x69, 0x73, 0x73, 0x66, 0x69, 0x69, 0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f0bc
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedIsPerformingAnimationCommand = {0x611, {0x69, 0x73, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011e324
extern __declspec(selectany) const char g_pedBlockedAnimationLibrary[4] = {0x53, 0x45, 0x58, 0x0}
;
// 0x00154db0
extern char g_pedDanceLibraries[4][16] = { "WOP", "GFUNK", "RUNNINGMAN", "STRIP" };
// 0x00154df0
extern char g_pedDanceNames[4][16] = { "DANCE_LOOP", "DANCE_LOOP", "DANCE_LOOP", "STR_Loop_B" };
// 0x00154e30
char g_pedDanceMoveTables[3][16][16] = {
    { "DANCE_G1", "DANCE_G2", "DANCE_G3", "DANCE_G4", "DANCE_G5", "DANCE_G6", "DANCE_G7", "DANCE_G8", "DANCE_G9", "DANCE_G10", "DANCE_G11", "DANCE_G12", "DANCE_G13", "DANCE_G14", "DANCE_G15", "DANCE_G16" },
    { "DANCE_B1", "DANCE_B2", "DANCE_B3", "DANCE_B4", "DANCE_B5", "DANCE_B6", "DANCE_B7", "DANCE_B8", "DANCE_B9", "DANCE_B10", "DANCE_B11", "DANCE_B12", "DANCE_B13", "DANCE_B14", "DANCE_B15", "DANCE_B16" },
    { "strip_A", "strip_B", "strip_C", "strip_D", "strip_E", "strip_F", "strip_G", "STR_A2B", "STR_B2A", "STR_B2C", "STR_C1", "STR_C2", "STR_C2B", "STR_A2B", "STR_B2C", "STR_C2" }
};
// 0x00155130
static DWORD g_pedSecondaryPose[12][5] = {
    {0x00000007, 0x3d440e17, 0xbd80895d, 0x3f147b03, 0x3f4f8f69}, {0x00000009, 0xbf24ab2e, 0xbd978a2b, 0xbf3f8cfc, 0xbe140a28},
    {0x0000000e, 0x00000000, 0x00000000, 0x3dee03b4, 0x3f7e43ee}, {0x00000013, 0x397fda40, 0x00000000, 0x3e2d883c, 0x3f7c4c16},
    {0x0000000a, 0xbe05c422, 0x3f0c8440, 0xbde2070c, 0x3f517657}, {0x0000000b, 0x00000000, 0x00000000, 0xbf1f0175, 0x3f48a1cf},
    {0x0000000c, 0xbf7ca3d7, 0xbd98023a, 0x3cdc0336, 0xbe104253}, {0x0000000d, 0xb97fda40, 0x00000000, 0x3e2d883c, 0x3f7c4c16},
    {0x0000000f, 0x3f25b888, 0x3db5097d, 0xbf3d89be, 0xbe21c865}, {0x00000010, 0x3e368944, 0xbf13e76d, 0xbd8b06c4, 0x3f4b2a39},
    {0x00000011, 0x00000000, 0x00000000, 0xbf1228dd, 0x3f522cba}, {0x00000012, 0xbf768134, 0xbd170a3d, 0xbc68101f, 0x3e88a99b},
};
// 0x00155220: a pose no code applies
static DWORD g_pedUnusedPose[6][5] = {
    {0x00000001, 0xbf050df1, 0xbf050df1, 0xbef579af, 0x3ef579af}, {0x00000002, 0x3b600086, 0x3ba80065, 0xbc84039b, 0x3f7ff63c},
    {0x00000003, 0x3c2400fc, 0x3d5a0275, 0x3d307076, 0x3f7f62e9}, {0x00000004, 0xbcf40c41, 0xbc940789, 0x3e05186e, 0x3f7dabf3},
};
// 0x00155298
static DWORD g_pedDancePose[9][5] = {
    {0x00000009, 0xbf2b14fd, 0x3e38cda7, 0xbf38b8e1, 0xbc4c0bdd}, {0x0000000a, 0x3d2bd2b7, 0x3f07455a, 0x3d9ce0fc, 0x3f583090},
    {0x0000000b, 0xbdcc5543, 0x3f0e6245, 0x3e959429, 0x3f4586fd}, {0x0000000c, 0xbf05aa93, 0xbec5dfa8, 0xbee184a1, 0x3f1ea37b},
    {0x0000000d, 0xb97fda40, 0x00000000, 0x3e9b074a, 0x3f73fb8b}, {0x0000000f, 0x3f23e3c1, 0xbe08e326, 0xbf41388b, 0xbd510d39},
    {0x00000010, 0x3c69ff0d, 0xbf01e00d, 0x3de86163, 0x3f5aa876}, {0x00000011, 0x3e027aea, 0xbf0cee39, 0x3ea91eeb, 0x3f418bc6},
    {0x00000012, 0x3f1470da, 0x3eede311, 0xbe784a0e, 0x3f1fb0a3},
};
// 0x00117a39
extern __declspec(selectany) const char g_pedEmptyDanceAnimation[1] = {0x0}
;
// 0x0011eec8
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedSelectInteriorCommand = {0x4bb, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f0f8
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedLinkInteriorCommand = {0x860, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f058
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedRefreshInteriorCommand = {0x4e4, {0x66, 0x66, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef2c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedControllableCommand = {0x1b4, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f044
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedFreezeCommand = {0x4d7, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f080
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedKillCommand = {0x321, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f06c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedWarpPassengerCommand = {0x430, {0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011eff4
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedEnterPassengerCommand = {0x5ca, {0x69, 0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011efe0
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedEnterDriverCommand = {0x5cb, {0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f1fc
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCreateUrinationEffectCommand = {0x66a, {0x73, 0x69, 0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x69, 0x76, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011f210
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedStartUrinationEffectCommand = {0x64c, {0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011eacc
extern __declspec(selectany) const char g_pedUrinationLibrary[9] = {0x50, 0x41, 0x55, 0x4c, 0x4e, 0x4d, 0x41, 0x43, 0x0}
;
// 0x0011f378
extern __declspec(selectany) const char g_pedUrinationAnimation[10] = {0x50, 0x49, 0x53, 0x53, 0x5f, 0x4c, 0x4f, 0x4f, 0x50, 0x0}
;
// 0x0011f354
extern __declspec(selectany) const char g_pedUrinationEffect[10] = {0x50, 0x45, 0x54, 0x52, 0x4f, 0x4c, 0x43, 0x41, 0x4e, 0x0}
;
// 0x0011f360
extern __declspec(selectany) const double g_pedUrinationOffsetY = 0.57999998331069946;
// 0x0011f368
extern __declspec(selectany) const double g_pedUrinationOffsetZ = -0.079999998211860657;
// 0x0011f370
extern __declspec(selectany) const double g_pedUrinationDirectionY = 0.0099999997764825821;
// 0x0011ef68
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedWarpDriverCommand = {0x36a, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011eedc
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedTrainCameraCommand = {0x158, {0x69, 0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ead8
extern __declspec(selectany) const char g_pedSmokeLibrary[6] = {0x47, 0x41, 0x4e, 0x47, 0x53, 0x0}
;
// 0x0011f348
extern __declspec(selectany) const char g_pedSmokeAnimation[12] = {0x73, 0x6d, 0x6b, 0x63, 0x69, 0x67, 0x5f, 0x70, 0x72, 0x74, 0x6c, 0x0}
;
// 0x0011eae0
extern __declspec(selectany) const char g_pedDrinkLibrary[4] = {0x42, 0x41, 0x52, 0x0}
;
// 0x0011f338
extern __declspec(selectany) const char g_pedDrinkAnimationM[15] = {0x64, 0x6e, 0x6b, 0x5f, 0x73, 0x74, 0x6e, 0x64, 0x4d, 0x5f, 0x6c, 0x6f, 0x6f, 0x70, 0x0}
;
// 0x0011f328
extern __declspec(selectany) const char g_pedDrinkAnimationF[15] = {0x64, 0x6e, 0x6b, 0x5f, 0x73, 0x74, 0x6e, 0x64, 0x46, 0x5f, 0x6c, 0x6f, 0x6f, 0x70, 0x0}
;
// 0x0011f224
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedDrunkShakeCommand = {0x52c, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011eea0
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCreatePlayerCommand = {0x53, "vfffv"}
;
// 0x0011eeb4
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedGetPlayerHandleCommand = {0x1f5, "vv"}
;
// 0x0011f0e4
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCommand03fe = {0x3fe, "ii"}
;
// 0x0011f388
extern __declspec(selectany) const float g_pedSpawnLift = 0.15f;
#include "game/custommodels.h"
#include "game/object.h"
#include "net/playerpool.h"
#include "net/vehiclepool.h"
// 0x0011f094
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorWalkStyleCommand = {0x245, "is"}
;
// 0x0011f030
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorDrivebyCommand = {0x713, "iiiffffiii"}
;
// 0x0011efa4
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorCreateObjectCommand = {0x107, "ifffv"}
;
// 0x0011f120
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorAttachCommand = {0x69b, "iiffffff"}
;
// 0x0011f134
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorObjectFlagCommand = {0x750, "ii"}
;
// 0x0011f170
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorObjectScalarCommand = {0x8d2, "if"}
;
// 0x0011f10c
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorObjectAnimationCommand = {0x75a, "issfii"}
;
// 0x0011efb8
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedBehaviorEffectCommand = {0x18c, "fffi"}
;
// 0x0011f314
extern __declspec(selectany) const char g_pedParachuteOpen[10] = "PARA_OPEN";
// 0x0011f2b4
extern __declspec(selectany) const char g_pedParachuteSteerLeft[12] = "PARA_STEERL";
// 0x0011f294
extern __declspec(selectany) const char g_pedParachuteLandWater[16] = "PARA_LAND_WATER";
// 0x0011f268
extern __declspec(selectany) const char g_pedParachuteOpenObject[12] = "PARA_OPEN_O";
// 0x0011f2f8
extern __declspec(selectany) const char g_pedParachuteDecelObject[13] = "PARA_DECEL_O";
// 0x0011f2dc
extern __declspec(selectany) const char g_pedParachuteFloatObject[13] = "PARA_FLOAT_O";
// 0x0011f2c0
extern __declspec(selectany) const char g_pedParachuteSteerRightObject[14] = "PARA_STEERR_O";
// 0x0011f2a4
extern __declspec(selectany) const char g_pedParachuteSteerLeftObject[14] = "PARA_STEERL_O";
// 0x0011f280
extern __declspec(selectany) const char g_pedParachuteLandWaterObject[18] = "PARA_LAND_WATER_O";
// 0x0011a928
extern __declspec(selectany) const double g_pedParachuteOne = 1.0;
// 0x0011f278
extern __declspec(selectany) const double g_pedParachuteOpeningSpeed = 1000.0;
// 0x0011f260
extern __declspec(selectany) const double g_pedDrivebyDistance = 300.0;
// 0x0011f3a8
extern __declspec(selectany) const double g_pedStuffOffset1X = 0.05000000074505806;
// 0x0011f3b0
extern __declspec(selectany) const double g_pedStuffOffset1Y = 0.029999999329447746;
// 0x0011f3b8
extern __declspec(selectany) const double g_pedStuffOffset1Z = -0.30000001192092896;
// 0x0011f3a0
extern __declspec(selectany) const double g_pedStuffOffset2Z = -0.05000000074505806;
// 0x0011f390
extern __declspec(selectany) const double g_pedStuffOffset3X = 0.03999999910593033;
// 0x0011c988
extern __declspec(selectany) const double g_pedStuffOffset3Y = 0.10000000149011612;
// 0x0011f398
extern __declspec(selectany) const double g_pedStuffOffset3Z = -0.019999999552965164;
// Raw quaternion DWORDs from the native animation-frame tables.
struct PedWeaponSlot
{
    DWORD type;
    BYTE unknown04[0x18];
};
struct PedPoseQuaternion
{
    DWORD x, y, z, w;
};
// 0x002a9280
__declspec(selectany) char g_pedShoppingName[32];
// 0x0018f664
__declspec(selectany) CPed* g_pedFiringContext;
// 0x0018f668
__declspec(selectany) void* g_pedFiringData;
// 0x0011c6d4
extern __declspec(selectany) const char g_pedBoneIdFormat[3] = "%d";

// 0x000ab670
PedBulletData* CPed::GetBulletData()
{
    return *(DWORD*)(unknown2fd + 44) ? (PedBulletData*)unknown2fd : 0;
}

// 0x000ab690
CPed::CPed()
{
    m_nHandle = 1;
    m_pGamePed = GameFindLocalPed();
    m_pGameEntity = GameFindLocalPed();
    m_nPlayerNumber = 0;
    GameAssignPlayerPed(0, m_pGamePed);
    Scripting::ProcessCommand(&g_pedCommand087e, m_nHandle, 1);
    Scripting::ProcessCommand(&g_pedCommand0446, m_nHandle, 0);
    unknown2a8 = 1;
    unknown2ac = 1;
    m_arrow = 0;
    m_parachuteObject = 0;
    m_bUrinating = 0;
    unknown2d2 = 0;
    m_bDancing = 0;
    m_danceStyle = 0;
    m_bUsingCellphone = 0;
    m_lastDanceMove = 0;
    m_stuffType = 0;
    m_stuffObject = 0;
    m_drunkLevel = 0;
    unknown2f6 = 0;
    unknown2f7 = 0;
    unknown2f8 = 0;
    for (int i = 0; i < 10; i++)
    {
        m_accessoryOccupied[i] = FALSE;
        m_accessoryObjects[i] = 0;
        memset(&m_accessoryInfo[i], 0, 52);
    }
    unknown2f9 = 0;
}

// 0x000ab7d0
void CPed::ResetPointers()
{
    m_pGamePed = GamePoolPedGetAt(m_nHandle);
    m_pGameEntity = m_pGamePed;
}

// 0x000ab7f0
void CPed::SetInitialState()
{
    // GTA SA virtual address: 0x0060cd20, backend ECX, one callee-popped argument.
    void* ped = m_pGamePed;
    // clang-format off
    __asm { push 0
        mov ecx,ped
        mov edx,0x60cd20
        call edx
    }
    // clang-format on
}

// 0x000ab810
BYTE CPed::GetAim()
{
    KeyPad* keys = KeyStuff::GetInternalKeys();
    if (keys->keys1[11])
        return 1;
    if (keys->keys1[10])
        return 2;
    if (keys->keys1[9])
        return 3;
    return 0;
}

// 0x000ab840
CameraAim* CPed::GetCameraAim()
{
    return AimStuff::GetInternalAim();
}

// 0x000ab850
void CPed::SetAim(const CameraAim* aim)
{
    AimStuff::SetAim(m_nPlayerNumber, aim);
}

// 0x000ab870
BYTE CPed::GetCurrentWeapon()
{
    if (!m_pGamePed)
        return 0;
    if (!GamePoolPedGetAt(m_nHandle))
        return 0;
    DWORD weapon;
    Scripting::ProcessCommand(&g_pedGetCurrentWeaponCommand, m_nHandle, &weapon);
    return (BYTE)weapon;
}

// 0x000ab8b0
DWORD CPed::GetVehicleRef()
{
    if (!m_pGamePed)
        return 0;
    void* vehicle = *(void**)((BYTE*)m_pGamePed + 0x58c);
    return GamePoolVehicleGetIndex(vehicle);
}

// 0x000ab8d0
void CPed::DeleteArrow()
{
    if (m_arrow)
    {
        Scripting::ProcessCommand(&g_pedDeleteArrowCommand, m_arrow);
    }
    m_arrow = 0;
}

// 0x000ab900
BOOL CPed::IsOnScreen()
{
    return m_pGamePed ? GameIsBackendOnScreen(m_pGamePed) : FALSE;
}

// 0x000ab920
void CPed::SetImmunities(DWORD bullet, DWORD fire, DWORD explosion, DWORD collision, DWORD melee)
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle))
        Scripting::ProcessCommand(&g_pedImmunitiesCommand, m_nHandle, bullet, fire, explosion, collision, melee);
}

// 0x000ab970
float CPed::GetHealth()
{
    if (!m_pGamePed)
        return g_objectScaleLowerBound;
    return *(float*)((BYTE*)m_pGamePed + 0x540);
}

// 0x000ab990
void CPed::SetHealth(float health)
{
    if (m_pGamePed)
        *(DWORD*)((BYTE*)m_pGamePed + 0x540) = *(DWORD*)&health;
}

// 0x000ab9b0
float CPed::GetArmour()
{
    if (!m_pGamePed)
        return g_objectScaleLowerBound;
    return *(float*)((BYTE*)m_pGamePed + 0x548);
}

// 0x000ab9d0
void CPed::SetArmour(float armour)
{
    if (m_pGamePed)
        *(DWORD*)((BYTE*)m_pGamePed + 0x548) = *(DWORD*)&armour;
}

// 0x000ab9f0
DWORD CPed::GetFlags()
{
    if (!m_pGamePed)
        return 0;
    return *(DWORD*)((BYTE*)m_pGamePed + 0x46c);
}

// 0x000aba10
void CPed::SetFlags(DWORD flags)
{
    if (m_pGamePed)
        *(DWORD*)((BYTE*)m_pGamePed + 0x46c) = flags;
}

// 0x000aba30
BOOL CPed::IsDead()
{
    if (!m_pGamePed)
        return TRUE;
    if (*(float*)((BYTE*)m_pGamePed + 0x540) > 0.0f)
        return FALSE;
    return TRUE;
}

// 0x000aba60
BYTE CPed::GetState()
{
    return *((BYTE*)m_pGamePed + 0x530);
}

// 0x000aba70
void CPed::SetState(BYTE state)
{
    if (m_pGamePed)
        *(DWORD*)((BYTE*)m_pGamePed + 0x530) = state;
}

// 0x000aba90
BOOL CPed::IsInVehicle()
{
    if (!m_pGamePed)
        return FALSE;
    return (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) >> 8) & 1;
}

// 0x000abab0
__declspec(naked) float CPed::GetRotation()
{
    // clang-format off
    __asm { sub esp,0x40
        push esi
        mov esi,ecx
        mov eax,[esi+0x2a4]
        test eax,eax
        jz no_rotation
        mov eax,[esi+0x44]
        push eax
        call GamePoolPedGetAt
        test eax,eax
        jnz rotation_matrix
    no_rotation:
        fld dword ptr [g_objectScaleLowerBound]
        pop esi
        add esp,0x40
        ret
    rotation_matrix:
        lea ecx,[esp+4]
        push ecx
        mov ecx,esi
        call CEntity::GetMatrix
        fld dword ptr [esp+0x14]
        fchs
        fld dword ptr [esp+0x18]
        fpatan
        fmul dword ptr [g_entityRadiansToDegrees]
        fcom dword ptr [g_objectScaleLowerBound]
        fnstsw ax
        test ah,5
        jp rotation_upper
        fadd dword ptr [g_anglePeriod]
        pop esi
        add esp,0x40
        ret
    rotation_upper:
        fcom dword ptr [g_anglePeriod]
        fnstsw ax
        test ah,1
        jnz rotation_done
        fsub dword ptr [g_anglePeriod]
    rotation_done:
        pop esi
        add esp,0x40
        ret
    }
    // clang-format on
}

// 0x000abb30
void CPed::ForceRotation(float rotation)
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle))
    {
        *(float*)((BYTE*)m_pGamePed + 0x55c) = GameHeadingToRadians(rotation);
        *(float*)((BYTE*)m_pGamePed + 0x558) = GameHeadingToRadians(rotation);
    }
}

// 0x000abb80
void CPed::SetRotation(float rotation)
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle))
    {
        *(float*)((BYTE*)m_pGamePed + 0x55c) = GameHeadingToRadians(rotation);
        *(float*)((BYTE*)m_pGamePed + 0x558) = GameHeadingToRadians(rotation);
        Scripting::ProcessCommand(&g_pedRotationCommand, m_nHandle, (double)rotation);
    }
}

// 0x000abbe0
BOOL CPed::IsPassenger()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    BYTE* vehicle = *(BYTE**)(ped + 0x58c);
    if (vehicle && (*(DWORD*)(ped + 0x46c) & 0x100) && (*(void**)(vehicle + 0x460) != ped || *(short*)(vehicle + 0x22) == 0x23a || *(short*)(vehicle + 0x22) == 0x239))
        return TRUE;
    return FALSE;
}

// 0x000abc20
void* CPed::GetVehicle()
{
    return *(void**)((BYTE*)m_pGamePed + 0x58c);
}

// 0x000abc30
void CPed::ClearWeapons()
{
    void* ped = m_pGamePed;
    *g_clientCrashPedContext = m_nPlayerNumber;
    if (ped)
    {
        // clang-format off
        // GTA SA virtual address: 0x005e6320, unchecked backend ECX, no stack arguments.
        __asm { mov ecx,ped
            mov eax,0x5e6320
            call eax
        }
        // clang-format on
    }
    *g_clientCrashPedContext = 0;
}

// 0x000abc80
void CPed::SetArmedWeapon(DWORD weapon, BYTE direct)
{
    if (!m_pGamePed)
        return;
    if (!GamePoolPedGetAt(m_nHandle))
        return;
    *g_clientCrashPedContext = m_nPlayerNumber;
    AimStuff::UpdateLocalSkills();
    AimStuff::ApplyPlayerSkills(m_nPlayerNumber);
    if ((!m_pGamePed || !(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100)) && !direct)
    {
        Scripting::ProcessCommand(&g_pedSetArmedWeaponCommand, m_nHandle, weapon);
    }
    else
    {
    void* ped = m_pGamePed;
    if (ped)
    {
        // clang-format off
        // GTA SA virtual address: 0x005e6280, thiscall.
        __asm {
            mov ecx,ped
            push weapon
            mov edx,0x5e6280
            call edx
        }
        // clang-format on
    }
    }
    AimStuff::ApplyLocalSkills();
    *g_clientCrashPedContext = 0;
}

// 0x000abd30
void CPed::RemoveWeaponWhenEnteringVehicle()
{
    void* ped = m_pGamePed;
    if (ped)
    {
        // clang-format off
        // GTA SA virtual address: 0x005e6370, backend ECX, argument0.
        __asm { mov ecx,ped
            push 0
            mov edx,0x5e6370
            call edx
        }
        // clang-format on
    }
}

// 0x000abd60
void* CPed::GetCurrentWeaponSlot()
{
    if (m_pGamePed)
        return (BYTE*)m_pGamePed + 0x5a0 + *((BYTE*)m_pGamePed + 0x718) * 0x1c;
    return 0;
}

// 0x000abd80
BOOL CPed::CurrentWeaponHasAmmo()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (!ped)
        return TRUE;
    BYTE* slot = (BYTE*)((DWORD)ped + 0x5a0 + *(ped + 0x718) * 0x1c);
    if (!slot)
        return TRUE;
    DWORD weapon = *(DWORD*)slot;
    if (weapon <= 15 || weapon == 46 || *(DWORD*)(slot + 0x0c))
        return TRUE;
    return FALSE;
}

// 0x000abdc0
__declspec(naked) float CPed::GetDistanceToEntity(CEntity* entity)
{
    // clang-format off
    // Native uninitialized matrix outputs and extended x87 return are intentional.
    __asm { sub esp,0x80
        lea eax,[esp]
        push eax
        call CEntity::GetMatrix
        lea ecx,[esp+0x40]
        push ecx
        mov ecx,[esp+0x88]
        call CEntity::GetMatrix
        fld dword ptr [esp+0x38]
        fsub dword ptr [esp+0x78]
        fld dword ptr [esp+0x34]
        fsub dword ptr [esp+0x74]
        fld dword ptr [esp+0x30]
        fsub dword ptr [esp+0x70]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st(0)
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st(0)
        fsqrt
        fstp st(3)
        fstp st(0)
        fstp st(0)
        add esp,0x80
        ret 4
    }
    // clang-format on
}

// 0x000abe20
int CPed::GetVehicleSeatIndex()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (*(ped + 0x530) == 50)
    {
        BYTE* vehicle = *(BYTE**)(ped + 0x58c);
        if (vehicle)
        {
            void** seats = (void**)(vehicle + 0x460);
            if (seats[0] == ped)
                return 0;
            if (seats[1] == ped)
                return 1;
            if (seats[2] == ped)
                return 2;
            if (seats[3] == ped)
                return 3;
            if (seats[4] == ped)
                return 4;
            if (seats[5] == ped)
                return 5;
            if (seats[6] == ped)
                return 6;
            if (seats[7] == ped)
                return 7;
        }
    }
    return -1;
}

// 0x000abeb0
void CPed::PutIntoVehicle(int vehicle, int seat)
{
    if (!m_pGamePed || !GamePoolVehicleGetAt(vehicle) || !GamePoolPedGetAt(m_nHandle))
        return;
    if (GetCurrentWeapon() == 46)
        SetArmedWeapon(0, 0);
    BYTE* backend = (BYTE*)GamePoolVehicleGetAt(vehicle);
    if (*(float*)(backend + 0x4c0) == 0.0f)
        return;
    // GTA SA virtual address: excluded vehicle vtable0x00863c40.
    if (*(DWORD*)backend == 0x863c40)
        return;
    if ((GameGetVehicleSubtype(backend) == 1 || GameGetVehicleSubtype(backend) == 2) && seat > (int)*(backend + 0x488))
        return;
    if (seat == 0)
    {
        BYTE* driver = *(BYTE**)(backend + 0x460);
        if (driver && (*(DWORD*)(driver + 0x46c) & 0x100))
            return;
        Scripting::ProcessCommand(&g_pedWarpDriverCommand, m_nHandle, vehicle);
    }
    else
        Scripting::ProcessCommand(&g_pedWarpPassengerCommand, m_nHandle, vehicle, (DWORD)seat - 1u);
    void* ped = m_pGamePed;
    if (ped == GameFindLocalPed() && (*(DWORD*)((BYTE*)ped + 0x46c) & 0x100))
        g_pGame->GetCamera()->Restore();
    if (g_pNetGame)
    {
        BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
        CVehiclePool* pool = *(CVehiclePool**)(pools + 0xc);
        WORD id = pool->Find(backend);
        if (id == 0xffff || id > 2000)
            return;
        CVehicle* wrapper = pool->Get(id);
        if (wrapper && wrapper->IsTrainPart() && m_pGamePed == GameFindLocalPed())
            Scripting::ProcessCommand(&g_pedTrainCameraCommand, wrapper->m_nHandle, 3, 2);
    }
}

// 0x000ac030
void CPed::EnterVehicle(int vehicle, BOOL passenger)
{
    if (!m_pGamePed)
        return;
    BYTE* backend = (BYTE*)GamePoolVehicleGetAt(vehicle);
    if (!backend || !GamePoolPedGetAt(m_nHandle))
        return;
    g_pedVehicleEntryFlag = 1;
    if (GetCurrentWeapon() == 46)
        SetArmedWeapon(0, 0);
    if (passenger)
    {
        if (*(WORD*)(backend + 0x22) == 570 && m_pGamePed == GameFindLocalPed())
            Scripting::ProcessCommand(&g_pedWarpPassengerCommand, m_nHandle, vehicle, -1);
        else
            Scripting::ProcessCommand(&g_pedEnterPassengerCommand, m_nHandle, vehicle, 3000, -1);
    }
    else
        Scripting::ProcessCommand(&g_pedEnterDriverCommand, m_nHandle, vehicle, 3000);
}

// 0x000ac100
void CPed::ExitVehicle()
{
    if (!m_pGamePed)
        return;
    if (!GamePoolPedGetAt(m_nHandle))
        return;
    if (!(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100))
        return;
    if (!GetVehicleRef())
        return;
    BYTE* vehicle = (BYTE*)GamePoolVehicleGetAt(GetVehicleRef());
    if (!vehicle)
        return;
    WORD model = *(WORD*)(vehicle + 0x22);
    if (model == 570 || model == 538)
        return;
    Scripting::ProcessCommand(&g_pedExitVehicleCommand, m_nHandle, GetVehicleRef());
}

// 0x000ac190
void CPed::WarpFromVehicle(float x, float y, float z)
{
    if (GamePoolPedGetAt(m_nHandle) && m_pGamePed && (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100))
        Scripting::ProcessCommand(&g_pedWarpFromVehicle, m_nHandle, (double)x, (double)y, (double)z);
}

// 0x000ac1f0
int CPed::GetVehicleTransitionTaskState()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return 0;
    BYTE* tasks = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
    if (!tasks)
        return 0;
    void* task = *(void**)(tasks + 0x10);
    if (!task)
        return 0;
    DWORD type = GameGetTaskType(task);
    if (type == 700 || type == 712)
        return 2;
    if (type == 701 || type == 713)
        return 1;
    return 0;
}

// 0x000ac260
BOOL CPed::HasTaskType704()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return FALSE;
    BYTE* tasks = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
    if (!tasks)
        return FALSE;
    void* task = *(void**)(tasks + 0x10);
    if (task && GameGetTaskType(task) == 704)
        return TRUE;
    return FALSE;
}

// 0x000ac2b0
BOOL CPed::IsDucking()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return FALSE;
    return (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) >> 26) & 1;
}

// 0x000ac2e0
void CPed::ClearTasksIfOnFoot()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return;
    if (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100)
        return;
    if (IsDucking())
        return;
    void* tasks = *(void**)((BYTE*)m_pGamePed + 0x47c);
    if (tasks)
    {
        // clang-format off
        // GTA SA virtual address: task-manager thiscall, argument 0.
        __asm {
            push 0
            mov ecx,tasks
            mov edx,601230h
            call edx
        }
        // clang-format on
    }
}

// 0x000ac340
void CPed::ClearDuckingFlag()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return;
    *(DWORD*)((BYTE*)m_pGamePed + 0x46c) &= 0xfbffffff;
}

// 0x000ac370
void CPed::SetSpawnInfo(const CVector* position, float rotation)
{
    Scripting::ProcessCommand(&g_pedSpawnInfoCommand, (double)position->x, (double)position->y, (double)position->z, (double)rotation, 0);
}

// 0x000ac3b0
void CPed::SetControllable(BOOL enabled)
{
    if (!GamePoolPedGetAt(m_nHandle))
        return;
    if (!enabled)
    {
        Scripting::ProcessCommand(&g_pedControllableCommand, (DWORD)m_nPlayerNumber, 0);
        Scripting::ProcessCommand(&g_pedFreezeCommand, m_nHandle, 1);
    }
    else
    {
        Scripting::ProcessCommand(&g_pedControllableCommand, (DWORD)m_nPlayerNumber, 1);
        Scripting::ProcessCommand(&g_pedFreezeCommand, m_nHandle, 0);
        if (m_pGamePed && (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100))
            return;
        CMatrix matrix;
        GetMatrix(&matrix);
        Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
    }
}

// 0x000ac470
BYTE CPed::GetDeathInfo(WORD* killer)
{
    if (g_pNetGame)
    {
        CVehiclePool* vehicles = ((CNetGame*)g_pNetGame)->GetVehiclePool();
        CPlayerPool* players = ((CNetGame*)g_pNetGame)->GetPlayerPool();
        if (m_pGamePed)
        {
            BYTE reason = *((BYTE*)m_pGamePed + 0x760);
            WORD id;
            if (reason < 43 || reason == 50 || reason == 51)
            {
                if (*(void**)((BYTE*)m_pGamePed + 0x764))
                {
                    id = players->Find(*(void**)((BYTE*)m_pGamePed + 0x764));
                    if (id != 0xffff)
                    {
                        *killer = id;
                        return reason;
                    }
                    if (vehicles->Find(*(void**)((BYTE*)m_pGamePed + 0x764)) != 0xffff)
                    {
                        BYTE* vehicle = *(BYTE**)((BYTE*)m_pGamePed + 0x764);
                        id = players->Find(*(void**)(vehicle + 0x460));
                        if (id != 0xffff)
                        {
                            *killer = id;
                            return reason;
                        }
                    }
                }
                *killer = 0xffff;
                return 0xff;
            }
            else if (reason == 53)
            {
                *killer = 0xffff;
                return reason;
            }
            else if (reason == 49)
            {
                if (*(void**)((BYTE*)m_pGamePed + 0x764))
                {
                    if (vehicles->Find(*(void**)((BYTE*)m_pGamePed + 0x764)) != 0xffff)
                    {
                        BYTE* vehicle = *(BYTE**)((BYTE*)m_pGamePed + 0x764);
                        id = players->Find(*(void**)(vehicle + 0x460));
                        if (id != 0xffff)
                        {
                            *killer = id;
                            return reason;
                        }
                    }
                }
            }
            else if (reason == 54)
            {
                if (*(void**)((BYTE*)m_pGamePed + 0x764))
                {
                    if (vehicles->Find(*(void**)((BYTE*)m_pGamePed + 0x764)) != 0xffff)
                    {
                        BYTE* vehicle = *(BYTE**)((BYTE*)m_pGamePed + 0x764);
                        id = players->Find(*(void**)(vehicle + 0x460));
                        if (id != 0xffff)
                        {
                            *killer = id;
                            return reason;
                        }
                    }
                    else
                    {
                        *killer = 0xffff;
                        return 54;
                    }
                }
            }
        }
        *killer = 0xffff;
        return 0xff;
    }
    *killer = 0xffff;
    return 0xff;
}

// 0x000ac630
__declspec(naked) void* CPed::GetFloor()
{
    // clang-format off
    // Preserve native float spills, x87 stack lifetime and unchecked query output.
    __asm { sub esp,0x50
        push esi
        mov esi,ecx
        mov eax,[esi+0x2a4]
        test eax,eax
        jz floor_rejected
        mov ecx,[eax+0x46c]
        test ch,1
        jnz floor_rejected
        mov eax,[esi+0x44]
        push eax
        call GamePoolPedGetAt
        test eax,eax
        jz floor_rejected
        mov eax,[esi+0x2a4]
        mov ecx,[eax+0x14]
        fld dword ptr [ecx+0x30]
        push 0
        fst dword ptr [esp+0xc]
        mov edx,[eax+0x14]
        fld dword ptr [edx+0x34]
        push 0
        fst dword ptr [esp+0x14]
        mov eax,[eax+0x14]
        fld dword ptr [eax+0x38]
        push 0
        fsub dword ptr [g_vehicleCreationLift]
        push 0
        push 1
        push 0
        fstp dword ptr [esp+0x28]
        push 1
        fxch st(1)
        push 0
        fstp dword ptr [esp+0x34]
        lea ecx,[esp+0x24]
        push ecx
        fstp dword ptr [esp+0x3c]
        lea edx,[esp+0x44]
        fld dword ptr [esp+0x34]
        push edx
        fsub dword ptr [g_pedFloorRayLength]
        lea eax,[esp+0x3c]
        push eax
        lea ecx,[esp+0x34]
        push ecx
        fstp dword ptr [esp+0x4c]
        call GameProcessLineOfSightRaw
        mov eax,[esp+0x34]
        add esp,0x30
        pop esi
        add esp,0x50
        ret
    floor_rejected:
        xor eax,eax
        pop esi
        add esp,0x50
        ret
    }
    // clang-format on
}

// 0x000ac6e0
__declspec(naked) void* CPed::GetCurrentWeaponInfo()
{
    // clang-format off
    // Preserve the native uninitialized output slot on a null-backend path.
    __asm { mov eax,[ecx+0x2a4]
        sub esp,8
        test eax,eax
        jz weapon_info_return
        test eax,eax
        jz no_weapon_slot
        movzx ecx,byte ptr [eax+0x718]
        imul ecx,ecx,0x1c
        lea eax,[ecx+eax+0x5a0]
        jmp query_weapon_info
    no_weapon_slot:
        xor eax,eax
    query_weapon_info:
        mov edx,[eax]
        mov ecx,g_pGame
        push ebx
        push 1
        push edx
        call CGame::GetWeaponInfo
        mov [esp+8],eax
        mov ebx,[esp+8]
        lea eax,[ebx+0x24]
        mov [esp+4],eax
        pop ebx
    weapon_info_return:
        mov eax,[esp]
        add esp,8
        ret
    }
    // clang-format on
}

// 0x000ac730
void CPed::HandsUp()
{
    if (m_pGamePed && !(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100) && CEntity::DoesExist() && GamePoolPedGetAt(m_nHandle))
        Scripting::ProcessCommand(&g_pedHandsUpCommand, m_nHandle, -2);
}

// 0x000ac780
BOOL CPed::DoesHandsUp()
{
    if (m_pGamePed && !(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100) && CEntity::DoesExist() && GamePoolPedGetAt(m_nHandle))
    {
        BYTE* manager = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
        BYTE* task = *(BYTE**)(manager + 0x10);
        // GTA SA virtual address: task vtable0x0085a29c.
        if (!task)
            return FALSE;
        if (*(DWORD*)task != 0x85a29c)
            return FALSE;
        return TRUE;
    }
    return FALSE;
}

// 0x000ac7e0
void CPed::HoldObject(DWORD object)
{
    if (m_pGamePed && CEntity::DoesExist() && GamePoolPedGetAt(m_nHandle))
    {
        void* ped = m_pGamePed;
        // clang-format off
        // GTA SA virtual address: 0x005e4390, ECX backend, arguments object/1.
        __asm { push 1
            push object
            mov ecx,ped
            mov ebx,0x5e4390
            call ebx
        }
        // clang-format on
    }
}

// 0x000ac830
BOOL CPed::HasTaskType211()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (!ped || (*(DWORD*)(ped + 0x46c) & 0x100))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = *(void**)(*(BYTE**)(ped + 0x47c) + 0x10);
    return task ? GameGetTaskType(task) == 211 : FALSE;
}

// 0x000ac870
BOOL CPed::HasTaskType1016()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (!ped || (*(DWORD*)(ped + 0x46c) & 0x100))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = *(void**)(*(BYTE**)(ped + 0x47c) + 0x18);
    return task ? GameGetTaskType(task) == 1016 : FALSE;
}

// 0x000ac8b0
BOOL CPed::HasTaskType208()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (!ped || (*(DWORD*)(ped + 0x46c) & 0x100))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = *(void**)(*(BYTE**)(ped + 0x47c) + 0x4);
    return task ? GameGetTaskType(task) == 208 : FALSE;
}

// 0x000ac8f0
BOOL CPed::HasTaskType268()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (ped && !(*(DWORD*)(ped + 0x46c) & 0x100))
    {
        void* task = *(void**)(*(BYTE**)(ped + 0x47c) + 0xc);
        if (task)
            return GameGetTaskType(task) == 0x10c;
    }
    return FALSE;
}

// 0x000ac930
void CPed::EnableJetpack()
{
    if (m_pGamePed)
    {
        *g_clientCrashPedContext = m_nPlayerNumber;
        CMatrix* matrix = *(CMatrix**)((BYTE*)m_pGamePed + 0x14);
        Teleport(matrix->position.x, matrix->position.y, matrix->position.z);
        // GTA SA virtual address: 0x00439600, no stack arguments.
        _asm mov eax, 0x439600
        _asm call eax
        *g_clientCrashPedContext = 0;
    }
}

// 0x000ac980
void CPed::DisableJetpack()
{
    if (m_pGamePed && !(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100))
    {
        BYTE* manager = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
        // GTA SA virtual addresses: vtable0x008705c4 and callee0x006801d0.
        DWORD* current = *(DWORD**)(manager + 0x10);
        if (current && *current == 0x8705c4)
        {
            DWORD* task = current;
            // clang-format off
            __asm { mov ecx,task
                mov edx,0x6801d0
                push 1
                call edx
            }
            // clang-format on
            manager = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
            *(DWORD*)(manager + 0x10) = 0;
        }
    }
}

// 0x000ac9e0
BOOL CPed::HasJetpack()
{
    if (!m_pGamePed || ((*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100) >> 8))
        return FALSE;
    BYTE* tasks = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
    DWORD* task = *(DWORD**)(tasks + 0x10);
    if (!task)
        return FALSE;
    // GTA SA virtual address: 0x008705c4, native task vtable comparison.
    if (*task == 0x8705c4)
        return TRUE;
    return FALSE;
}

// 0x000aca20
BOOL CPed::HasAimTarget()
{
    if (!m_pGamePed)
        return FALSE;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x500) && !m_lastDanceMove)
        return FALSE;
    return TRUE;
}

// 0x000aca50
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
int OfficialUnused_000aca50()
{
    return 0;
}

// 0x000aca60
BOOL CPed::HasDanceStyle()
{
    return m_danceStyle != 0;
}

// 0x000aca70
void CPed::SetSecondaryPoseState(DWORD state)
{
    m_danceStyle = state;
    if (state)
    {
        unknown2f7 = 1;
        unknown2f6 = 1;
        unknown2f8 = 1;
    }
    else
    {
        unknown2f7 = 0;
        unknown2f6 = 0;
        unknown2f8 = 0;
    }
}

// 0x000acab0
void CPed::ProcessSecondaryPoseWeapon()
{
    if (!m_danceStyle || !m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    DWORD weapon;
    Scripting::ProcessCommand(&g_pedGetCurrentWeaponCommand, m_nHandle, &weapon);
    if ((BYTE)weapon)
        SetArmedWeapon(0, 0);
}

// 0x000acb10
BOOL CPed::HasDanceState()
{
    return m_bDancing != 0;
}

// 0x000acb20
void CPed::SetDancePoseState(DWORD state)
{
    m_bDancing = state;
    unknown2f8 = state != 0;
}

// 0x000acb40
void CPed::ProcessDancePoseWeapon()
{
    if (!m_bDancing)
        return;
    if (g_deviceObjectEdit && *(DWORD*)(g_deviceObjectEdit + 0x80))
        unknown2f8 = 0;
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    DWORD weapon;
    Scripting::ProcessCommand(&g_pedGetCurrentWeaponCommand, m_nHandle, &weapon);
    if ((BYTE)weapon)
        SetArmedWeapon(0, 0);
}

// 0x000acbb0
BOOL CPed::EnablePassengerDrivebyMode()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (!ped || !(*(DWORD*)(ped + 0x46c) & 0x100) || !*(void**)(ped + 0x58c))
        return FALSE;
    DWORD weapon = GetCurrentWeapon();
    if (weapon == 46)
    {
        SetArmedWeapon(0, 0);
        return FALSE;
    }
    SetArmedWeapon(weapon, 0);
    Scripting::ProcessCommand(&g_pedBehaviorDrivebyCommand, m_nHandle, -1, -1, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero, g_pedDrivebyDistance, 8, 1, 20);
    return TRUE;
}

// 0x000acc50
BOOL CPed::HasTaskType1022()
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return FALSE;
    void* task = *(void**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10);
    if (task && GameGetTaskType(task) == 1022)
        return TRUE;
    return FALSE;
}

// 0x000acca0
void CPed::StopTaskType1022()
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    void* task = *(void**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10);
    if (!task || GameGetTaskType(task) != 1022)
        return;
    // clang-format off
    // GTA SA virtual address: original task teardown, thiscall/1.
    __asm {
        mov ecx,task
        mov edx,6275e0h
        push 1
        call edx
    }
    // clang-format on
    // Native reloads the backend and task manager after teardown.
    *(DWORD*)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10) = 0;
}

// 0x000acd10
void CPed::CallBackend730AndVehicle490()
{
    if (m_pGamePed)
    {
        void* state = *(void**)((BYTE*)m_pGamePed + 0x730);
        if (state)
        {
            // clang-format off
            // GTA SA virtual address: 0x005393f0, ECX raw state/no arguments.
            __asm { mov ecx,state
                mov eax,0x5393f0
                call eax
            }
            // clang-format on
        }
        BYTE* ped = (BYTE*)m_pGamePed;
        if (*(DWORD*)(ped + 0x46c) & 0x100)
        {
            BYTE* vehicle = *(BYTE**)(ped + 0x58c);
            if (vehicle)
            {
                state = *(void**)(vehicle + 0x490);
                if (state)
                {
                    // clang-format off
                    __asm { mov ecx,state
                        mov eax,0x5393f0
                        call eax
                    }
                    // clang-format on
                }
            }
        }
    }
}

// 0x000acd70
WORD CPed::GetCurrentWeaponTotalAmmo()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    if (ped)
    {
        DWORD slot = (DWORD)ped + 0x5a0 + (DWORD)ped[0x718] * 28;
        if (!slot)
            return 0xffff;
        DWORD weapon = *(DWORD*)slot;
        if (weapon <= 15)
            return 0xffff;
        if (weapon != 46)
        {
            return *(WORD*)(slot + 0xc);
        }
        return 0xffff;
    }
    return 0;
}

// 0x000acdb0
void* CPed::GetWeaponSlot(DWORD weapon)
{
    if (m_pGamePed)
    {
        for (BYTE index = 0; index < 13; index++)
        {
            if (((PedWeaponSlot*)((BYTE*)m_pGamePed + 0x5a0))[index].type == weapon)
                return &((PedWeaponSlot*)((BYTE*)m_pGamePed + 0x5a0))[index];
        }
    }
    return 0;
}

// 0x000acdf0
void CPed::SetWalkStyle(const char* name)
{
    if (m_pGamePed)
        Scripting::ProcessCommand(&g_pedBehaviorWalkStyleCommand, m_nHandle, name);
}

// 0x000ace20
void CPed::SetMoney(int amount)
{
    Scripting::ProcessCommand(&g_pedCommand03fe, m_nHandle, 0);
    Scripting::ProcessCommand(&g_pedCommand03fe, m_nHandle, amount);
}

// 0x000ace50
void CPed::ApplyAnimation(const char* name, const char* library, float speed, DWORD loop, DWORD lockX, DWORD lockY, DWORD freeze, int time)
{
    int attempts = 0;
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    if (_stricmp(library, g_pedBlockedAnimationLibrary) == 0)
        return;
    if (!g_pGame->IsAnimationLoaded(library))
    {
        g_pGame->RequestAnimation(library);
        while (!g_pGame->IsAnimationLoaded(library))
        {
            Sleep(1);
            attempts++;
            if (attempts == 15)
                return;
        }
    }
    Scripting::ProcessCommand(&g_pedApplyAnimationCommand, m_nHandle, name, library, (double)speed, loop, lockX, lockY, freeze, time);
}

// 0x000acf20
BOOL CPed::IsPerformingAnimation(const char* name)
{
    if (m_pGamePed)
    {
        if (Scripting::ProcessCommand(&g_pedIsPerformingAnimationCommand, m_nHandle, name))
            return TRUE;
    }
    return FALSE;
}

// 0x000acf60
void CPed::LinkToInterior(BYTE interior, BOOL refresh)
{
    if (!m_pGamePed)
        return;
    if (m_nPlayerNumber == 0)
    {
        Scripting::ProcessCommand(&g_pedSelectInteriorCommand, (DWORD)interior);
        Scripting::ProcessCommand(&g_pedLinkInteriorCommand, m_nHandle, (DWORD)interior);
        if (refresh)
        {
            CMatrix matrix;
            GetMatrix(&matrix);
            Scripting::ProcessCommand(&g_pedRefreshInteriorCommand, (double)matrix.position.x, (double)matrix.position.y);
        }
    }
    else
        Scripting::ProcessCommand(&g_pedLinkInteriorCommand, m_nHandle, (DWORD)interior);
}

// 0x000ad000
void CPed::DestroyParachute()
{
    if (m_parachuteObject)
    {
        Scripting::ProcessCommand(&g_pedDetachParachute, m_parachuteObject, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero, 0);
        Scripting::ProcessCommand(&g_pedParachuteCleanupCommand, m_parachuteObject);
        m_parachuteObject = 0;
    }
}

// 0x000ad060
void CPed::CheckParachuteWeapon()
{
    if (!GamePoolPedGetAt(m_nHandle) || !DoesExist() || !m_parachuteObject)
        return;
    if (GetCurrentWeapon() == 46)
        return;
    Scripting::ProcessCommand(&g_pedDetachParachute, m_parachuteObject, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero, 0);
    Scripting::ProcessCommand(&g_pedDestroyParachute, m_parachuteObject);
    m_parachuteObject = 0;
}

// 0x000ad0f0
BOOL CPed::OpenParachute()
{
    if (m_parachuteObject)
        return TRUE;
    CMatrix matrix;
    GetMatrix(&matrix);
    Scripting::ProcessCommand(&g_pedBehaviorCreateObjectCommand, 3131, (double)matrix.position.x, (double)matrix.position.y, (double)matrix.position.z, &m_parachuteObject);
    if (!GamePoolObjectGetAt(m_parachuteObject))
    {
        m_parachuteObject = 0;
        return FALSE;
    }
    Scripting::ProcessCommand(&g_pedBehaviorAttachCommand, m_parachuteObject, m_nHandle, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero,
                              g_pedParachuteZero, g_pedParachuteZero);
    Scripting::ProcessCommand(&g_pedBehaviorObjectFlagCommand, m_parachuteObject, 0);
    Scripting::ProcessCommand(&g_pedBehaviorObjectScalarCommand, m_parachuteObject, g_pedParachuteZero);
    Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteOpenObject, g_gameParachuteLibrary, g_pedParachuteOpeningSpeed, 0, 1);
    Scripting::ProcessCommand(&g_pedBehaviorObjectFlagCommand, m_parachuteObject, 1);
    Scripting::ProcessCommand(&g_pedBehaviorObjectScalarCommand, m_parachuteObject, g_pedParachuteOne);
    return TRUE;
}

// 0x000ad240
void CPed::ProcessParachuteEvent(const char* name)
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    DWORD weapon;
    Scripting::ProcessCommand(&g_pedGetCurrentWeaponCommand, m_nHandle, &weapon);
    if ((BYTE)weapon != 46)
        return;
    if (!strcmp(name, "PARA_OPEN"))
    {
        if (!OpenParachute())
            return;
        CMatrix matrix;
        GetMatrix(&matrix);
        if (!GameFindLocalPed())
            return;
        CMatrix* local = *(CMatrix**)((BYTE*)GameFindLocalPed() + 0x14);
        CVector effect;
        effect.x = (matrix.position.x - local->position.x) * 0.1f + local->position.x;
        effect.y = (matrix.position.y - local->position.y) * 0.1f + local->position.y;
        effect.z = (matrix.position.z - local->position.z) * 0.1f + local->position.z;
        Scripting::ProcessCommand(&g_pedBehaviorEffectCommand, effect.x, effect.y, effect.z, 1039);
    }
    else if (!strcmp(name, "PARA_DECEL"))
    {
        if (OpenParachute())
            Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteDecelObject, g_gameParachuteLibrary, g_pedParachuteOne, 1, 1);
    }
    else if (!strcmp(name, "PARA_FLOAT"))
    {
        if (OpenParachute())
            Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteFloatObject, g_gameParachuteLibrary, g_pedParachuteOne, 1, 1);
    }
    else if (!strcmp(name, "PARA_STEERR"))
    {
        if (OpenParachute())
            Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteSteerRightObject, g_gameParachuteLibrary, g_pedParachuteOne, 1, 1);
    }
    else if (!strcmp(name, "PARA_STEERL"))
    {
        if (OpenParachute())
            Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteSteerLeftObject, g_gameParachuteLibrary, g_pedParachuteOne, 1, 1);
    }
    else if (!strcmp(name, "PARA_LAND_WATER"))
    {
        if (OpenParachute())
            Scripting::ProcessCommand(&g_pedBehaviorObjectAnimationCommand, m_parachuteObject, g_pedParachuteLandWaterObject, g_gameParachuteLibrary, g_pedParachuteOne, 0, 1);
    }
}

// 0x000ad480
BOOL CPed::IsOnGround()
{
    return m_pGamePed && (*((BYTE*)m_pGamePed + 0x46c) & 3) ? TRUE : FALSE;
}

// 0x000ad4a0
void CPed::ResetDamageEntity()
{
    if (m_pGamePed)
    {
        *(DWORD*)((BYTE*)m_pGamePed + 0x764) = 0;
        *(DWORD*)((BYTE*)m_pGamePed + 0x760) = 255;
    }
}

// 0x000ad4d0
void CPed::RemoveWeaponModel(int weapon)
{
    if (m_pGamePed)
    {
        void* ped = m_pGamePed;
        void* info = g_pGame->GetWeaponInfo(weapon, 1);
        // clang-format off
        // GTA SA virtual address: 0x005e3990, ECX original backend, argument model.
        __asm {
            mov ebx,info
            mov eax,[ebx+0xc]
            push eax
            mov ecx,ped
            mov edx,0x5e3990
            call edx
        }
        // clang-format on
    }
}

// 0x000ad510
float CPed::GetAimZ()
{
    if (m_pGamePed)
    {
        DWORD data = *(DWORD*)((BYTE*)m_pGamePed + 0x480);
        float aim;
        // clang-format off
        __asm {
            mov eax, data
            mov ebx, [eax+0x54]
            mov aim, ebx
        }
        // clang-format on
        return aim;
    }
    return 0.0f;
}

// 0x000ad550
void CPed::SetAimZ(float value)
{
    if (value > 100.0f || value < -100.0f)
        return;
    if (!m_pGamePed)
        return;
    DWORD data = *(DWORD*)((BYTE*)m_pGamePed + 0x480);
    // clang-format off
    __asm {
        mov eax, data
        mov ebx, value
        mov [eax+0x54], ebx
    }
    // clang-format on
}

// 0x000ad5a0
void* CPed::GetContactEntity()
{
    return *(void**)((BYTE*)m_pGamePed + 0x584);
}

// 0x000ad5b0
void* CPed::GetContactVehicle()
{
    return *(void**)((BYTE*)m_pGamePed + 0x568);
}

// 0x000ad5c0
DWORD CPed::GetModelTable28()
{
    if (!m_pGamePed)
        return 0xffffffff;
    return GameReadPedModelTable28(*(short*)((BYTE*)m_pGamePed + 0x22));
}

// 0x000ad5e0
DWORD CPed::GetModelTable24()
{
    if (!m_pGamePed)
        return 0xffffffff;
    return GameReadPedModelTable24(*(short*)((BYTE*)m_pGamePed + 0x22));
}

// 0x000ad600
BOOL CPed::PerformingCustomAnimation()
{
    if (!m_pGamePed)
        return FALSE;
    if (!CEntity::DoesExist())
        return FALSE;
    BYTE* tasks = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
    if (*(DWORD*)(tasks + 0x10))
        return TRUE;
    return FALSE;
}

// 0x000ad640
BOOL CPed::HasTaskType401()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    // GTA SA virtual address: excluded backend vtable.
    if (!ped)
        return FALSE;
    if (*(DWORD*)ped == 0x863c40)
        return FALSE;
    if (!*(void**)(ped + 0x18))
        return FALSE;
    void* task = *(void**)(*(BYTE**)(ped + 0x47c) + 0x10);
    if (!task)
        return FALSE;
    if (GameGetTaskType(task) != 401)
    {
        task = GameGetTaskChild(task);
        while (task)
        {
            if (GameGetTaskType(task) == 401)
            {
                // Native checks the matching child again, retaining both calls.
                return task && GameGetTaskType(task) == 401;
            }
            task = GameGetTaskChild(task);
        }
        return FALSE;
    }
    return TRUE;
}

// 0x000ad6d0
void CPed::StartDancing(int style)
{
    if (style < 0 || style > 3)
        return;
    unknown2d2 = 1;
    *(DWORD*)unknown2d6 = style;
    if (m_nPlayerNumber == 0)
        ApplyAnimation(g_pedDanceNames[style], g_pedDanceLibraries[style], 16.0f, 1, 0, 0, 0, -1);
}

// 0x000ad720
void CPed::StopDancing()
{
    CMatrix matrix;
    unknown2d2 = 0;
    GetMatrix(&matrix);
    Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
}

// 0x000ad760
BOOL CPed::DoesDancing()
{
    return unknown2d2 != 0;
}

// 0x000ad770
const char* CPed::GetAnimationForDance(int move)
{
    if (!unknown2d2)
        return g_pedEmptyDanceAnimation;
    int style = *(int*)unknown2d6;
    if (style >= 0 && style <= 2)
    {
        if (GetModelTable28() == 5 || GetModelTable28() == 22)
            return g_pedDanceMoveTables[0][move];
        return g_pedDanceMoveTables[1][move];
    }
    if (style == 3)
        return g_pedDanceMoveTables[2][move];
    return g_pedEmptyDanceAnimation;
}

// 0x000ad800
void CPed::DropStuff()
{
    if (m_stuffObject)
    {
        Scripting::ProcessCommand(&g_pedDropStuff, m_nHandle, m_stuffObject, 0.0, 0.0, 0.0, 6, 16, g_pedNullAnimation, g_pedNullAnimation, 0);
        m_stuffObject = 0;
    }
    CMatrix matrix;
    GetMatrix(&matrix);
    Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
    m_stuffType = 0;
}

// 0x000ad890
DWORD CPed::GetStuff()
{
    return m_stuffType;
}

// 0x000ad8a0
BOOL CPed::ApplyStuff()
{
    if (!m_stuffType)
        return FALSE;
    if (!m_pGamePed)
        return FALSE;
    if (!CEntity::DoesExist())
        return FALSE;
    KeyPad* keys;
    if (!m_nPlayerNumber)
        keys = KeyStuff::GetInternalKeys();
    else
        keys = KeyStuff::GetPlayerKeys(m_nPlayerNumber);
    SetArmedWeapon(0, 0);
    if (!m_nPlayerNumber && !PerformingCustomAnimation() && keys->keys1[17])
    {
        if (m_stuffType == 1 || m_stuffType == 2 || m_stuffType == 3)
        {
            if (GetModelTable28() == 5 || GetModelTable28() == 22)
                ApplyAnimation(g_pedDrinkAnimationF, g_pedDrinkLibrary, 4.0f, 0, 0, 0, 0, -1);
            else
                ApplyAnimation(g_pedDrinkAnimationM, g_pedDrinkLibrary, 4.0f, 0, 0, 0, 0, -1);
            // Native reload after ApplyAnimation, modular add followed by signed upper bound.
            if (m_stuffType != 3)
            {
                m_drunkLevel += 1250;
                if ((int)m_drunkLevel > 50000)
                    m_drunkLevel = 50000;
            }
            return TRUE;
        }
        else if (m_stuffType == 4)
        {
            ApplyAnimation(g_pedSmokeAnimation, g_pedSmokeLibrary, 700.0f, 0, 0, 0, 0, 2750);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x000ad9f0
void CPed::ProcessDrunk()
{
    float delta = 0.0f;
    int level = (int)m_drunkLevel;
    if (level > 2000 && !m_nPlayerNumber)
    {
        int shake = (int)(level * 0.02f);
        if (shake > 250)
            shake = 250;
        else if (shake < 5)
            shake = 0;
        Scripting::ProcessCommand(&g_pedDrunkShakeCommand, 0, shake);
        if ((int)m_drunkLevel > 2000)
        {
            BYTE* ped = (BYTE*)m_pGamePed;
            if (ped && (*(DWORD*)(ped + 0x46c) & 0x100) && !IsPassenger())
            {
                BYTE* vehicle = *(BYTE**)(ped + 0x58c);
                if (vehicle && (!g_pedDrunkVehicleTick || GetTickCount() - g_pedDrunkVehicleTick > 200))
                {
                    int outcome = rand() % 40;
                    if (outcome >= 20)
                    {
                        if (outcome > 30)
                        {
                            if ((int)m_drunkLevel < 5000)
                                delta = 0.012f;
                            else
                                delta = 0.015f;
                        }
                        else
                        {
                            delta = -0.012f;
                            if ((int)m_drunkLevel >= 5000)
                                delta = -0.015f;
                        }
                    }
                    if (FloatOffset(*(float*)(vehicle + 0x44), 0.0f) > g_pedDrunkSpeedThreshold ||
                        FloatOffset(*(float*)(vehicle + 0x48), 0.0f) > g_pedDrunkSpeedThreshold)
                        *(float*)(vehicle + 0x58) += delta;
                    g_pedDrunkVehicleTick = GetTickCount();
                }
            }
        }
        m_drunkLevel--;
    }
    else if ((int)m_drunkLevel <= 2000 && !m_nPlayerNumber)
    {
        if (level > 0)
            m_drunkLevel = (DWORD)(level - 1);
        Scripting::ProcessCommand(&g_pedDrunkShakeCommand, 0, 0);
    }
}

// 0x000adba0
DWORD CPed::GetDrunkLevel()
{
    return m_drunkLevel;
}

// 0x000adbb0
void CPed::SetDrunkLevel(DWORD level)
{
    m_drunkLevel = level;
}

// 0x000adbc0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void __stdcall OfficialUnused_000adbc0(DWORD, DWORD, DWORD)
{
}

// 0x000adbd0
void CPed::ApplyCommandTask(const char* name, int p1, int p2, int p3, const CVector* p4, int p5, float p6, int p7, int p8, int p9)
{
    void* ped = m_pGamePed;
    if (ped)
    {
        // clang-format off
        // GTA SA virtual addresses: receiver0x00c15448, callee0x00618970.
        __asm { push p9
            push p8
            push p7
            push p6
            push p5
            push p4
            push p3
            push p2
            push p1
            push ped
            push name
            mov ecx,0xc15448
            mov edx,0x618970
            call edx
        }
        // clang-format on
    }
}

// 0x000adc20
void CPed::DestroyCommandTask()
{
    if (m_pGamePed)
    {
        BYTE* manager = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
        void* task = *(void**)(manager + 0x2c);
        g_pedCommandTaskSnapshot = task;
        if (task)
        {
            // clang-format off
            // GTA SA virtual address: 0x00639330, ECX published task, argument1.
            __asm { mov ecx,g_pedCommandTaskSnapshot
                mov edx,0x639330
                push 1
                call edx
            }
            // clang-format on
            manager = *(BYTE**)((BYTE*)m_pGamePed + 0x47c);
            *(DWORD*)(manager + 0x2c) = 0;
        }
    }
}

// 0x000adc70
void CPed::EnableCellphone(BOOL enabled)
{
    if (m_pGamePed)
    {
        m_bUsingCellphone = enabled;
        Scripting::ProcessCommand(&g_pedCellphoneCommand, m_nHandle, enabled);
    }
}

// 0x000adca0
BOOL CPed::UsingCellphone()
{
    return m_bUsingCellphone;
}

// 0x000adcb0
DWORD CPed::GetBackendByte72D()
{
    if (!m_pGamePed)
        return 0;
    return *(BYTE*)((BYTE*)m_pGamePed + 0x72d);
}

// 0x000adcd0
void CPed::SetFightingStyle(int style)
{
    if (m_pGamePed)
        Scripting::ProcessCommand(&g_pedFightingStyleCommand, m_nHandle, style, 6);
}

// 0x000add00
void CPed::StartUrinating()
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle) || m_bUrinating)
        return;
    if (m_nPlayerNumber == 0)
        ApplyAnimation(g_pedUrinationAnimation, g_pedUrinationLibrary, 4.0f, 1, 0, 0, 0, -1);
    Scripting::ProcessCommand(&g_pedCreateUrinationEffectCommand, g_pedUrinationEffect, m_nHandle, g_pedParachuteZero, g_pedUrinationOffsetY, g_pedUrinationOffsetZ,
                              g_pedParachuteZero, g_pedUrinationDirectionY, g_pedParachuteZero, 1, (DWORD*)unknown2bd);
    Scripting::ProcessCommand(&g_pedStartUrinationEffectCommand, *(DWORD*)unknown2bd);
    m_bUrinating = 1;
}

// 0x000adde0
void CPed::StopUrinating()
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle) && m_bUrinating)
    {
        DWORD* effect = (DWORD*)unknown2bd;
        if (*effect)
        {
            Scripting::ProcessCommand(&g_pedStopUrinationEffectCommand, *effect);
            *effect = 0;
        }
        CMatrix matrix;
        GetMatrix(&matrix);
        Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
        m_bUrinating = 0;
    }
}

// 0x000ade60
BOOL CPed::DoesUrinating()
{
    return m_bUrinating;
}

// 0x000ade70
void CPed::ProcessVehicleHorn()
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    KeyPad* keys;
    if (!m_nPlayerNumber)
        keys = KeyStuff::GetInternalKeys();
    else
        keys = KeyStuff::GetPlayerKeys(m_nPlayerNumber);
    BYTE* ped = (BYTE*)m_pGamePed;
    BYTE* vehicle = *(BYTE**)(ped + 0x58c);
    if (vehicle && (*(DWORD*)(ped + 0x46c) & 0x100) && *(void**)(vehicle + 0x460) == ped)
        *(BYTE*)(vehicle + 0x514) = *(WORD*)((BYTE*)keys + 0x24) != 0;
}

// 0x000adee0
const char* CPed::GetLoadedShoppingDataSubsection()
{
    if (!m_pGamePed)
        return 0;
    // GTA SA virtual address: 0x00a9a7d8; returns the address, not a pointer loaded there.
    return GamePoolPedGetAt(m_nHandle) ? (const char*)0xa9a7d8 : 0;
}

// 0x000adf00
void CPed::LoadShoppingDataSubsection(const char* name)
{
    if (strlen(name) <= 8)
    {
        // GTA SA virtual address: 0x0049bbe0, cdecl.
        _asm push name
        _asm mov edx, 0x49bbe0
        _asm call edx
        _asm pop edx
    }
}

// 0x000adf30
const char* CPed::GetBackendShoppingName()
{
    if (!m_pGamePed)
        return 0;
    if (!GamePoolPedGetAt(m_nHandle))
        return 0;
    void* ped = m_pGamePed;
    const char* name = 0;
    // clang-format off
    __asm {
        mov eax, ped
        mov ebx, [eax+0x78c]
        mov name, ebx
    }
    // clang-format on
    return name;
}

// 0x000adf80
void CPed::SetBackendShoppingName(const char* name)
{
    if (!m_pGamePed)
        return;
    if (!GamePoolPedGetAt(m_nHandle))
        return;
    void* ped = m_pGamePed;
    if (name && strlen(name))
    {
        if (strlen(name) > 31)
            return;
        memset(g_pedShoppingName, 0, 32);
        strncpy(g_pedShoppingName, name, 32);
        // clang-format off
        __asm {
            mov eax, ped
            mov ebx, offset g_pedShoppingName
            mov [eax+0x78c], ebx
        }
        // clang-format on
    }
    else
    {
        // Native clears only the low byte of the field, not the whole pointer.
        // clang-format off
        __asm {
            mov eax, ped
            mov byte ptr [eax+0x78c], 0
        }
        // clang-format on
    }
}

// 0x000ae050
void CPed::SetWeaponSkill(int skill, WORD value)
{
    if (!m_nPlayerNumber)
        AimStuff::SetLocalSkill(skill, value);
    else
        AimStuff::SetPlayerSkill(m_nPlayerNumber, skill, value);
}

// 0x000ae080
DWORD CPed::GetBonePosition(int bone, CVector* position)
{
    // GTA SA virtual addresses: excluded vtable0x00863c40, callee0x005e4280.
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    void* ped = m_pGamePed;
    DWORD result;
    // clang-format off
    __asm { push 0
        push bone
        push position
        mov ecx,ped
        mov edx,0x5e4280
        call edx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000ae0d0
DWORD CPed::CallBackend5E01C0(DWORD first, DWORD second)
{
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    void* ped = m_pGamePed;
    DWORD result;
    // clang-format off
    // GTA SA virtual address: thiscall backend(second,first,0).
    __asm {
        push 0
        push first
        push second
        mov ecx,ped
        mov edx,5e01c0h
        call edx
        mov result,eax
    }
    // clang-format on
    return result;
}

// 0x000ae120
void CPed::ResetLocalControlWord()
{
    // GTA SA virtual address: local control word.
    *(WORD*)0xb7cedc = 0;
}

// 0x000ae130
void CPed::UpdateClumpAnimations(float timeStep, DWORD onScreen)
{
    if (!m_pGamePed)
        return;
    void* clump = GetRwObject();
    if (clump)
        GameRwUpdateClumpAnimations(clump, timeStep, onScreen);
}

// 0x000ae160
void CPed::ApplyClumpAnimation(int mode, DWORD first, DWORD second, DWORD third)
{
    if (!m_pGamePed || *(DWORD*)m_pGamePed == 0x863c40)
        return;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual addresses: native clump animation backends.
    if (mode == 1)
    {
        // clang-format off
        __asm {
            push second
            push first
            push clump
            mov edx, 0x4d3aa0
            call edx
            add esp, 12
        }
        // clang-format on
    }
    else if (mode == 2)
    {
        // clang-format off
        __asm {
            push third
            push second
            push first
            push clump
            mov edx, 0x4d4610
            call edx
            add esp, 16
        }
        // clang-format on
    }
}

// 0x000ae1d0
BYTE* CPed::GetControlFlags()
{
    return m_nPlayerNumber ? GameGetPlayerControlFlags(m_nPlayerNumber) : 0;
}

// 0x000ae1f0
DWORD CPed::PackAnimationTask(const void* task)
{
    const BYTE* data = (const BYTE*)task;
    WORD index = GameFindAnimation((const char*)data + 0x28, (const char*)data + 0x10);
    BYTE speed = (BYTE)(int)*(const float*)(data + 0x38);
    DWORD flags = *(const DWORD*)(data + 0x5c);
    int time;
    BYTE loop = 0, lockX = 0, lockY = 0, freeze = 1, direction = 0;
    if (flags & 2)
        loop = 1;
    if (flags & 0x40)
        lockX = 1;
    if (flags & 0x80)
        lockY = 1;
    if (flags & 8)
        freeze = 0;
    time = *(const int*)(data + 0x40);
    if (time > 0)
        direction = 2;
    else if (time == 0)
        direction = 0;
    else if (time < 0)
        direction = 1;
    // Native sign-extends the index before OR, even for a failed lookup.
    return (int)(short)index | ((((((((((direction << 1) | freeze) << 1) | lockY) << 1) | lockX) << 1) | loop) << 8 | speed) << 16);
}

// 0x000ae2a0
DWORD CPed::PackQueuedAnimation()
{
    DWORD key = GameGetAnimationGroupKey(g_hookQueuedAnimationGroup, g_hookQueuedAnimationId);
    short index = (short)GameFindAnimationByKey(key);
    BYTE speed = (BYTE)(int)*(float*)&g_hookQueuedAnimationBlend;
    return (DWORD)(int)index | ((0xffff8000u | (DWORD)speed) << 16);
}

// 0x000ae2e0
void* CPed::FindAnimationTask()
{
    void* task = *(void**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10);
    if (!task)
        return 0;
    if (GameGetTaskType(task) == 401 || GameGetTaskType(task) == 934)
        return task;
    task = GameGetTaskChild(task);
    while (task)
    {
        if (GameGetTaskType(task) == 401 || GameGetTaskType(task) == 934)
        {
            // Native repeats the matching-child type tests before returning it.
            if (task && (GameGetTaskType(task) == 401 || GameGetTaskType(task) == 934))
                return task;
            return 0;
        }
        task = GameGetTaskChild(task);
    }
    return 0;
}

// 0x000ae390
DWORD CPed::GetPackedAnimation()
{
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return 0;
    void* task = FindAnimationTask();
    return task ? PackAnimationTask(task) : PackQueuedAnimation();
}

// 0x000ae3d0
void CPed::ApplyPackedAnimation(DWORD packed)
{
    if (!m_pGamePed || *(DWORD*)m_pGamePed == 0x863c40 || !*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return;
    WORD index = (WORD)packed;
    int time = 0;
    packed >>= 16;
    float speed = (float)(packed & 0xff);
    packed >>= 8;
    BYTE loop = (BYTE)(packed & 1);
    packed >>= 1;
    BYTE lockX = (BYTE)(packed & 1);
    packed >>= 1;
    BYTE lockY = (BYTE)(packed & 1);
    packed >>= 1;
    BYTE freeze = (BYTE)(packed & 1);
    packed >>= 1;
    BYTE direction = (BYTE)(packed & 3);
    if (direction == 2)
        time = 1;
    else if (direction == 1)
        time = -1;
    else if (direction == 0)
        time = 0;
    char* combined = GameGetAnimationName((short)index);
    char library[32], name[32];
    memset(library, 0, sizeof(library));
    memset(name, 0, sizeof(name));
    if (combined)
    {
        char* separator = strchr(combined, ':');
        if (separator)
        {
            // Retain native unbounded split/copy behavior; do not add truncation.
            strncpy(library, combined, separator - combined);
            strcpy(name, separator + 1);
            ApplyAnimation(name, library, speed, loop, lockX, lockY, freeze, time);
        }
    }
    if (!strcmp(library, "PARACHUTE"))
        ProcessParachuteEvent(name);
}

// 0x000ae560
int CPed::GetBoneId(int bone)
{
    void* ped = m_pGamePed;
    int id;
    // clang-format off
    __asm {
        mov edi, ped
        mov eax, bone
        mov edx, [edi+eax*4+0x488]
        mov eax, [edx+0x14]
        mov id, eax
    }
    // clang-format on
    return id;
}

// 0x000ae590
DWORD CPed::GetBoneHierarchyFlags()
{
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return 0;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual address: clump animation hierarchy lookup.
    DWORD function = 0x734a40;
    DWORD flags;
    // clang-format off
    __asm {
        push clump
        mov edx, function
        call edx
        pop edx
        mov edx, [eax]
        mov flags, edx
    }
    // clang-format on
    return flags;
}

// 0x000ae5e0
int CPed::GetBoneCount()
{
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return 0;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual address: clump animation hierarchy lookup.
    DWORD function = 0x734a40;
    int count;
    // clang-format off
    __asm {
        push clump
        mov edx, function
        call edx
        pop edx
        mov edx, [eax+4]
        mov count, edx
    }
    // clang-format on
    return count;
}

// 0x000ae630
CMatrix* CPed::GetBoneMatrices()
{
    if (!m_pGamePed)
        return 0;
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return 0;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual address: clump animation hierarchy lookup.
    DWORD function = 0x734a40;
    CMatrix* matrices;
    // clang-format off
    __asm {
        push clump
        mov edx, function
        call edx
        pop edx
        mov edx, [eax+8]
        mov matrices, edx
    }
    // clang-format on
    return matrices;
}

// 0x000ae680
void CPed::GetBoneMatrixById(CMatrix* out, int bone)
{
    // GTA SA virtual address: excluded vtable 0x00863c40.
    if (!m_pGamePed || *(DWORD*)m_pGamePed == 0x863c40)
        return;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual addresses: hierarchy lookup and US/EU bone-index lookup.
    DWORD hierarchy = 0;
    DWORD getHierarchy, getIndex;
    if (g_gameVersion == 1)
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51a0;
    }
    else
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51e0;
    }
    int index;
    CMatrix* matrices;
    // clang-format off
    __asm {
        push clump
        mov edx, getHierarchy
        call edx
        pop edx
        mov hierarchy, eax
        push bone
        push hierarchy
        mov edx, getIndex
        call edx
        pop edx
        pop edx
        mov index, eax
        mov eax, hierarchy
        mov edx, [eax+8]
        mov matrices, edx
    }
    // clang-format on
    matrices = &matrices[index];
    memcpy(out, matrices, sizeof(CMatrix));
}

// 0x000ae710
void CPed::SetBoneMatrixById(const CMatrix* matrix, int bone)
{
    if (!m_pGamePed || *(DWORD*)m_pGamePed == 0x863c40)
        return;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    // GTA SA virtual addresses: hierarchy lookup and US/EU bone-index lookup.
    DWORD hierarchy = 0;
    DWORD getHierarchy, getIndex;
    if (g_gameVersion == 1)
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51a0;
    }
    else
    {
        getHierarchy = 0x734a40;
        getIndex = 0x7c51e0;
    }
    int index;
    CMatrix* matrices;
    // clang-format off
    __asm {
        push clump
        mov edx, getHierarchy
        call edx
        pop edx
        mov hierarchy, eax
        push bone
        push hierarchy
        mov edx, getIndex
        call edx
        pop edx
        pop edx
        mov index, eax
        mov eax, hierarchy
        mov edx, [eax+8]
        mov matrices, edx
    }
    matrices = &matrices[index];
    memcpy(matrices, matrix, sizeof(CMatrix));
    // Clears the native RW matrix flags.
    __asm {
        mov eax, matrices
        and dword ptr [eax+0xc], 0xfffdfffc
    }
    // clang-format on
}

// 0x000ae7b0
inline void* CPed::GetBoneQuaternion(int bone)
{
    if (!m_pGamePed)
        return 0;
    // GTA SA virtual address: excluded vtable 0x00863c40.
    if (*(DWORD*)m_pGamePed == 0x863c40)
        return 0;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return 0;
    DWORD clump = *(DWORD*)((BYTE*)m_pGamePed + 0x18);
    DWORD hierarchy = 0;
    // GTA SA virtual address: clump animation hierarchy lookup.
    DWORD function = 0x734a40;
    // clang-format off
    __asm {
        push clump
        mov edx,function
        call edx
        pop edx
        mov hierarchy,eax
    }
    // clang-format on
    BYTE* animation = *(BYTE**)(hierarchy + 0x20);
    return (void*)((DWORD)animation + 0x4c + *(DWORD*)(animation + 0x24) * (DWORD)bone);
}

// 0x000ae810
__forceinline void CPed::GetBoneMatrix(CMatrix* out, int bone)
{
    bone = bone;
    void* ped = m_pGamePed;
    int id;
    // clang-format off
    __asm {
        mov edi, ped
        mov eax, bone
        mov edx, [edi+eax*4+0x488]
        mov eax, [edx+0x14]
        mov id, eax
    }
    // clang-format on
    GetBoneMatrixById(out, id);
}

// 0x000ae850
void CPed::SetBoneMatrix(const CMatrix* matrix, int bone)
{
    DWORD ped = (DWORD)m_pGamePed;
    int id;
    // clang-format off
    __asm {
        mov edi,ped
        mov eax,bone
        mov edx,[edi+eax*4+488h]
        mov eax,[edx+14h]
        mov id,eax
    }
    // clang-format on
    SetBoneMatrixById(matrix, id);
}

// 0x000ae890
void CPed::UpdateBoneMatrices()
{
    void* ped = m_pGamePed;
    if (ped)
    {
        // clang-format off
        // GTA SA virtual address: native thiscall backend.
        __asm {
            mov ecx,ped
            mov eax,532b20h
            call eax
        }
        // clang-format on
    }
}

// 0x000ae8b0
void CPed::ApplySecondaryPose()
{
    for (int i = 0; i < 12; i++)
    {
        PedPoseQuaternion* destination = (PedPoseQuaternion*)GetBoneQuaternion(g_pedSecondaryPose[i][0]);
        if (destination)
            *destination = *(const PedPoseQuaternion*)&g_pedSecondaryPose[i][1];
    }
    void* backend = m_pGamePed;
    if (backend)
    {
        // clang-format off
        // GTA SA virtual address: update ped bone matrices, thiscall.
        __asm {
            mov ecx,backend
            mov eax,532b20h
            call eax
        }
        // clang-format on
    }
}

// 0x000ae960
float CPed::GetArmBoneDistance()
{
    CMatrix first, second;
    memset(&first, 0, 64);
    memset(&second, 0, 64);
    GetBoneMatrix(&first, 5);
    GetBoneMatrix(&second, 6);
    return GameDistanceBetweenPoints(first.position.x, first.position.y, first.position.z, second.position.x, second.position.y, second.position.z);
}

// 0x000aea30
BOOL CPed::HasAccessory()
{
    for (int i = 0; i < 10; ++i)
        if (m_accessoryOccupied[i] == 1)
            return TRUE;
    return FALSE;
}

// 0x000aea50
void CPed::DeleteAccessory(int index)
{
    if (index < 0 || index >= 10 || m_accessoryOccupied[index] != 1)
        return;
    if (m_accessoryObjects[index])
    {
        delete (CEntity*)m_accessoryObjects[index];
        m_accessoryObjects[index] = 0;
    }
    memset(&m_accessoryInfo[index], 0, sizeof(m_accessoryInfo[index]));
    m_accessoryOccupied[index] = 0;
}

// 0x000aeab0
BOOL CPed::GetAccessoryState(int index)
{
    if (index < 0 || index >= 10)
        return FALSE;
    return m_accessoryOccupied[index] == 1;
}

// 0x000aeae0
void CPed::GetAimOffsetMatrix(CMatrix* matrix)
{
    GetBoneMatrix(matrix, 2);
    CameraAim* aim = AimStuff::GetInternalAim();
    // Native float constants at RVAs 0011b31c and 0011f384.
    matrix->position.x = aim->front.x * 0.04f + matrix->position.x;
    matrix->position.y = aim->front.y * 0.04f + matrix->position.y;
    matrix->position.z = matrix->position.z + 0.08f;
}

// 0x000aeb60
void* CPed::GetAimedPed()
{
    BYTE* ped = (BYTE*)m_pGamePed;
    // GTA SA virtual address: excluded vtable0x00863c40.
    if (!ped)
        return 0;
    if (*(DWORD*)ped == 0x863c40)
        return 0;
    if (!*(DWORD*)(ped + 0x18))
        return 0;
    return *(void**)(ped + 0x79c);
}

// 0x000aeb90
void CPed::DrawBoneIds()
{
    int bone = 0;
    if (!g_deviceLabel)
        return;
    g_deviceLabel->Begin();
    CMatrix matrix;
    while (bone != 64)
    {
        GetBoneMatrixById(&matrix, bone);
        CVector position;
        memcpy(&position, &matrix.position, 12);
        char text[256];
        sprintf(text, g_pedBoneIdFormat, bone);
        g_deviceLabel->Draw(&position, text, 0xffffffff, 1, 0);
        bone++;
    }
    g_deviceLabel->End();
}

// 0x000aec20
void CPed::DrawMappedBoneIds()
{
    int bone = 1;
    if (!g_deviceLabel)
        return;
    g_deviceLabel->Begin();
    CMatrix matrix;
    do
    {
        GetBoneMatrix(&matrix, bone);
        CVector position;
        memcpy(&position, &matrix.position, 12);
        char text[256];
        sprintf(text, g_pedBoneIdFormat, bone);
        g_deviceLabel->Draw(&position, text, 0xffffffff, 1, 0);
        bone++;
    } while (bone <= 18);
    g_deviceLabel->End();
}

// 0x000aecf0
extern "C" char asm_d_e9e0b6b11b[];
#pragma comment(linker, "/alternatename:_asm_d_e9e0b6b11b=?g_deviceLabel@@3PAVCLabel@@A") // @0x102ac9ec
extern "C" char asm_d_fdbfe02a64[];
#pragma comment(linker, "/alternatename:_asm_d_fdbfe02a64=?g_pedBoneIdFormat@@3QBDB") // @0x1011c6d4
extern "C" void asm_f_357d0a49f6();
#pragma comment(linker, "/alternatename:_asm_f_357d0a49f6=?Begin@CLabel@@QAEXXZ")
extern "C" void asm_f_47ecd60387();
#pragma comment(linker, "/alternatename:_asm_f_47ecd60387=?Draw@CLabel@@QAEXPBUCVector@@PBDKHE@Z")
extern "C" void asm_f_594baa92cc();
#pragma comment(linker, "/alternatename:_asm_f_594baa92cc=?GameTransformPoint@@YAXPAUCVector@@PBVCMatrix@@PBU1@@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_7d31dc8d90();
#pragma comment(linker, "/alternatename:_asm_f_7d31dc8d90=?End@CLabel@@QAEXXZ")
extern "C" void asm_f_88d60e8259();
#pragma comment(linker, "/alternatename:_asm_f_88d60e8259=_sprintf")
__declspec(naked) void CPed::DrawAnimationFrameIds()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x168
    __asm mov eax, dword ptr [asm_d_e9e0b6b11b]  ; a1ecc92a10
    __asm _emit 0x56  ; push esi
    __asm _emit 0x33 __asm _emit 0xf6  ; xor esi, esi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0xe8  ; mov dword ptr [ebp - 0x18], ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xd6 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100aede2
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0x98  ; lea eax, [ebp - 0x68]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_6975d070f0
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm call asm_f_357d0a49f6
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0xe8  ; mov ecx, dword ptr [ebp - 0x18]
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x2a4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100aedcd
    __asm _emit 0x81 __asm _emit 0x38 __asm _emit 0x40 __asm _emit 0x3c __asm _emit 0x86 __asm _emit 0x00  ; cmp dword ptr [eax], 0x863c40
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100aedcd
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x18  ; mov eax, dword ptr [eax + 0x18]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x85 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100aedcd
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xf8  ; mov dword ptr [ebp - 8], eax
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0xfc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [ebp - 4], 0
    __asm _emit 0xc7 __asm _emit 0x45 __asm _emit 0xe4 __asm _emit 0x40 __asm _emit 0x4a __asm _emit 0x73 __asm _emit 0x00  ; mov dword ptr [ebp - 0x1c], 0x734a40
    __asm _emit 0xff __asm _emit 0x75 __asm _emit 0xf8  ; push dword ptr [ebp - 8]
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0xe4  ; mov edx, dword ptr [ebp - 0x1c]
    __asm _emit 0xff __asm _emit 0xd2  ; call edx
    __asm _emit 0x5a  ; pop edx
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xfc  ; mov dword ptr [ebp - 4], eax
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0xfc  ; mov edx, dword ptr [ebp - 4]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x20  ; mov eax, dword ptr [edx + 0x20]
    __asm _emit 0x8b __asm _emit 0x48 __asm _emit 0x24  ; mov ecx, dword ptr [eax + 0x24]
    __asm _emit 0x0f __asm _emit 0xaf __asm _emit 0xce  ; imul ecx, esi
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x01 __asm _emit 0x4c  ; lea eax, [ecx + eax + 0x4c]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x54  ; je 0x100aedcd
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x10  ; add eax, 0x10
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x55 __asm _emit 0x98  ; lea edx, [ebp - 0x68]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0xec  ; lea eax, [ebp - 0x14]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_594baa92cc
    __asm _emit 0x8b __asm _emit 0x4d __asm _emit 0xec  ; mov ecx, dword ptr [ebp - 0x14]
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0xf0  ; mov edx, dword ptr [ebp - 0x10]
    __asm _emit 0x8b __asm _emit 0x45 __asm _emit 0xf4  ; mov eax, dword ptr [ebp - 0xc]
    __asm _emit 0x56  ; push esi
    __asm _emit 0x89 __asm _emit 0x4d __asm _emit 0xd8  ; mov dword ptr [ebp - 0x28], ecx
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0x98 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x168]
    __asm push offset asm_d_fdbfe02a64  ; 68d4c61110
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x89 __asm _emit 0x55 __asm _emit 0xdc  ; mov dword ptr [ebp - 0x24], edx
    __asm _emit 0x89 __asm _emit 0x45 __asm _emit 0xe0  ; mov dword ptr [ebp - 0x20], eax
    __asm call asm_f_88d60e8259
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x18  ; add esp, 0x18
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm _emit 0x8d __asm _emit 0x95 __asm _emit 0x98 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea edx, [ebp - 0x168]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x45 __asm _emit 0xd8  ; lea eax, [ebp - 0x28]
    __asm _emit 0x50  ; push eax
    __asm call asm_f_47ecd60387
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x83 __asm _emit 0xfe __asm _emit 0x1e  ; cmp esi, 0x1e
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x49 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jne 0x100aed20
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm call asm_f_7d31dc8d90
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x000aedf0
void CPed::UpdateAndDrawBoneIds()
{
    UpdateBoneMatrices();
    DrawBoneIds();
}

// 0x000aee20
float CPed::GetRootPoseFactor()
{
    void* quaternion = GetBoneQuaternion(0);
    if (!quaternion)
        return 0.0f;
    CVector axis = {0, 0, 0};
    float angle = 0.0f;
    GameQueryRwQuaternionAngle(quaternion, &axis, &angle);
    // Native returns the subtraction in extended ST0, without a float spill.
    return 1.0f - axis.z;
}

// 0x000aee80
void CPed::SetBulletData(PedBulletData* data)
{
    if (!data)
    {
        *(DWORD*)&unknown2fd[44] = 0;
        memset(unknown2fd, 0, sizeof(PedBulletData));
        return;
    }
    *(DWORD*)&unknown2fd[44] = 1;
    ((PedBulletData*)unknown2fd)->entity = data->entity;
    ((PedBulletData*)unknown2fd)->origin = data->origin;
    ((PedBulletData*)unknown2fd)->target = data->target;
    ((PedBulletData*)unknown2fd)->offset = data->offset;
    if (!m_nPlayerNumber && g_pNetGame)
    {
        if (((CNetGame*)g_pNetGame)->GetPlayerPool())
            ((CNetGame*)g_pNetGame)->GetPlayerPool()->GetLocalPlayer()->SendBullet(data);
    }
}

// 0x000aef40
void CPed::SetKeys(WORD mask, WORD leftRight, WORD upDown)
{
    KeyPad* keys = KeyStuff::GetPlayerKeys(m_nPlayerNumber);
    if (keys->keys1[0] && leftRight)
    {
        keys->keys1[0] = leftRight;
        keys->keys2[0] = leftRight;
    }
    else if (leftRight)
    {
        keys->keys1[0] = leftRight;
        keys->keys2[0] = 0;
    }
    else
    {
        keys->keys1[0] = 0;
        keys->keys2[0] = 0;
    }
    if (keys->keys1[1] && upDown)
    {
        keys->keys1[1] = upDown;
        keys->keys2[1] = upDown;
    }
    else if (upDown)
    {
        keys->keys1[1] = upDown;
        keys->keys2[1] = 0;
    }
    else
    {
        keys->keys1[1] = 0;
        keys->keys2[1] = 0;
    }
    if (mask & 1)
    {
        if (keys->keys1[4])
        {
            keys->keys1[4] = 255;
            keys->keys2[4] = 255;
        }
        else
        {
            keys->keys1[4] = 255;
            keys->keys2[4] = 0;
        }
    }
    else
    {
        keys->keys1[4] = 0;
        keys->keys2[4] = 0;
    }
    mask >>= 1;
    if (m_pGamePed && (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100) && (mask & 1))
    {
        if (keys->keys1[18])
        {
            keys->keys1[18] = 255;
            keys->keys2[18] = 255;
        }
        else
        {
            keys->keys1[18] = 255;
            keys->keys2[18] = 0;
        }
    }
    else
    {
        keys->keys1[18] = 0;
        keys->keys2[18] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[17])
        {
            keys->keys1[17] = 255;
            keys->keys2[17] = 255;
        }
        else
        {
            keys->keys1[17] = 255;
            keys->keys2[17] = 0;
        }
    }
    else
    {
        keys->keys1[17] = 0;
        keys->keys2[17] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[16])
        {
            keys->keys1[16] = 255;
            keys->keys2[16] = 255;
        }
        else
        {
            keys->keys1[16] = 255;
            keys->keys2[16] = 0;
        }
    }
    else
    {
        keys->keys1[16] = 0;
        keys->keys2[16] = 0;
    }
    mask >>= 1;
    if ((mask & 1) && !(m_pGamePed && !(*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100) && *(DWORD**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10) && **(DWORD**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10) == 0x8705c4))
    {
        if (keys->keys1[15])
        {
            keys->keys1[15] = 255;
            keys->keys2[15] = 255;
        }
        else
        {
            keys->keys1[15] = 255;
            keys->keys2[15] = 0;
        }
    }
    else
    {
        keys->keys1[15] = 0;
        keys->keys2[15] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[14])
        {
            keys->keys1[14] = 255;
            keys->keys2[14] = 255;
        }
        else
        {
            keys->keys1[14] = 255;
            keys->keys2[14] = 0;
        }
    }
    else
    {
        keys->keys1[14] = 0;
        keys->keys2[14] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[7])
        {
            keys->keys1[7] = 255;
            keys->keys2[7] = 255;
        }
        else
        {
            keys->keys1[7] = 255;
            keys->keys2[7] = 0;
        }
    }
    else
    {
        keys->keys1[7] = 0;
        keys->keys2[7] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[6])
        {
            keys->keys1[6] = 255;
            keys->keys2[6] = 255;
        }
        else
        {
            keys->keys1[6] = 255;
            keys->keys2[6] = 0;
        }
    }
    else
    {
        keys->keys1[6] = 0;
        keys->keys2[6] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[5])
        {
            keys->keys1[5] = 255;
            keys->keys2[5] = 255;
        }
        else
        {
            keys->keys1[5] = 255;
            keys->keys2[5] = 0;
        }
    }
    else
    {
        keys->keys1[5] = 0;
        keys->keys2[5] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[19] == 255)
        {
            keys->keys1[19] = 255;
            keys->keys2[19] = 255;
        }
        else
        {
            keys->keys1[19] = 255;
            keys->keys2[19] = 0;
        }
    }
    else
    {
        keys->keys1[19] = 0;
        keys->keys2[19] = 0;
    }
    mask >>= 1;
    if (mask & 1)
    {
        if (keys->keys1[21] == 255)
        {
            keys->keys1[21] = 255;
            keys->keys2[21] = 255;
        }
        else
        {
            keys->keys1[21] = 255;
            keys->keys2[21] = 0;
        }
    }
    else
    {
        keys->keys1[21] = 0;
        keys->keys2[21] = 0;
    }
    mask >>= 1;
    BYTE direction = mask & 3;
    if (direction == 2)
    {
        keys->keys1[3] = 0x0080;
        keys->keys2[3] = 0x0080;
    }
    else if (direction == 1)
    {
        keys->keys1[3] = 0xff80;
        keys->keys2[3] = 0xff80;
    }
    else
    {
        keys->keys1[3] = 0;
        keys->keys2[3] = 0;
    }
    mask >>= 2;
    direction = mask & 3;
    if (direction == 2)
    {
        keys->keys1[2] = 0x0080;
        keys->keys2[2] = 0x0080;
    }
    else if (direction == 1)
    {
        keys->keys1[2] = 0xff80;
        keys->keys2[2] = 0xff80;
    }
    else
    {
        keys->keys1[2] = 0;
        keys->keys2[2] = 0;
    }
    KeyStuff::SetKeys(m_nPlayerNumber, keys);
}

#define IN_VEHICLE(ped) ((*(DWORD*)((BYTE*)(ped) + 0x46c) & 0x100) >> 8)
// 0x000af1d0
WORD CPed::GetKeys(WORD* leftRight, WORD* upDown)
{
    DWORD bits = 0;
    KeyPad* keys = KeyStuff::GetInternalKeys();
    *leftRight = keys->keys1[0];
    *upDown = keys->keys1[1];
    if ((short)keys->keys1[2] > 0)
        bits |= 1;
    bits <<= 1;
    if ((short)keys->keys1[2] < 0)
        bits |= 1;
    bits <<= 1;
    if ((short)keys->keys1[3] > 0)
        bits |= 1;
    bits <<= 1;
    if ((short)keys->keys1[3] < 0)
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[21])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[19])
        bits |= 1;
    bits <<= 1;
    if (m_pGamePed && IN_VEHICLE(m_pGamePed) && keys->keys1[5])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[6])
        bits |= 1;
    bits <<= 1;
    if (m_pGamePed && IN_VEHICLE(m_pGamePed) && keys->keys1[7])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[14])
        bits |= 1;
    bits <<= 1;
    // GTA SA virtual address: 0x008705c4, native jetpack task vtable.
    if (m_pGamePed && !IN_VEHICLE(m_pGamePed) && *(DWORD**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10) && **(DWORD**)(*(BYTE**)((BYTE*)m_pGamePed + 0x47c) + 0x10) == 0x8705c4)
    {
    }
    else if (keys->keys1[15])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[16])
        bits |= 1;
    bits <<= 1;
    BOOL fire = TRUE;
    if (m_pGamePed)
    {
        BYTE* slot = (BYTE*)GetCurrentWeaponSlot();
        if (slot)
        {
            if (*(DWORD*)slot > 15 && *(DWORD*)slot != 46 && !*(DWORD*)(slot + 0x0c))
                fire = FALSE;
        }
    }
    if (fire && keys->keys1[17])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[18])
        bits |= 1;
    bits <<= 1;
    if (keys->keys1[4])
        bits |= 1;
    return (WORD)bits;
}

// 0x000af330
void CPed::CreateArrow(DWORD color)
{
    if (m_arrow)
    {
        Scripting::ProcessCommand(&g_pedDeleteArrowCommand, m_arrow);
        m_arrow = 0;
    }
    Scripting::ProcessCommand(&g_pedCreateArrowCommand, m_nHandle, &m_arrow);
    Scripting::ProcessCommand(&g_pedArrowColorCommand, m_arrow, color);
    Scripting::ProcessCommand(&g_pedArrowModeCommand, m_arrow, 2);
}

// 0x000af390
void CPed::GiveWeapon(int weapon, int ammo)
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    int model = GameGetWeaponModel(weapon);
    if (model == -1)
        return;
    if (!g_pGame->IsModelAvailable(model))
    {
        g_pGame->RequestModel(model, 2);
        g_pGame->LoadRequestedModels();
        while (!g_pGame->IsModelAvailable(model))
            Sleep(1);
    }
    *g_clientCrashPedContext = m_nPlayerNumber;
    AimStuff::UpdateLocalSkills();
    AimStuff::ApplyPlayerSkills(m_nPlayerNumber);
    void* ped = m_pGamePed;
    // clang-format off
    // GTA SA virtual address: backend GiveWeapon(weapon,ammo,1), thiscall.
    __asm {
        mov ecx,ped
        push 1
        push ammo
        push weapon
        mov edx,5e6080h
        call edx
    }
    // clang-format on
    AimStuff::ApplyLocalSkills();
    SetArmedWeapon(weapon, 0);
    *g_clientCrashPedContext = 0;
}

// 0x000af490
extern "C" char asm_d_5221846e7f[];
#pragma comment(linker, "/alternatename:_asm_d_5221846e7f=__real@42480000") // @0x1011c664
extern "C" char asm_d_8287d65744[];
#pragma comment(linker, "/alternatename:_asm_d_8287d65744=__real@3e4ccccd") // @0x1011bcc8
extern "C" void asm_f_1b16966d6f();
#pragma comment(linker, "/alternatename:_asm_f_1b16966d6f=?GetBonePosition@CPed@@QAEKHPAUCVector@@@Z")
extern "C" void asm_f_4263951a36();
#pragma comment(linker, "/alternatename:_asm_f_4263951a36=?GetPlayerCameraMode@AimStuff@@YGEE@Z")
extern "C" void asm_f_51c1764c2e();
#pragma comment(linker, "/alternatename:_asm_f_51c1764c2e=?GameProcessLineOfSightRaw@@YAEPBUCVector@@0PAXPAPAXKKKKKKKK@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_749f2610b5();
#pragma comment(linker, "/alternatename:_asm_f_749f2610b5=?GetCameraMode@AimStuff@@YGEXZ")
extern "C" void asm_f_e067c015a0();
#pragma comment(linker, "/alternatename:_asm_f_e067c015a0=?GetInternalAim@AimStuff@@YGPAUCameraAim@@XZ")
__declspec(naked) void* CPed::GetAimHit(CVector* position)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x9c
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xf9  ; mov edi, ecx
    __asm _emit 0x8b __asm _emit 0x87 __asm _emit 0xa4 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [edi + 0x2a4]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x04 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 4], 0
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x100af4c6
    __asm _emit 0x8a __asm _emit 0x87 __asm _emit 0xb0 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov al, byte ptr [edi + 0x2b0]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x75 __asm _emit 0x07  ; jne 0x100af4bc
    __asm call asm_f_749f2610b5
    __asm _emit 0xeb __asm _emit 0x06  ; jmp 0x100af4c2
    __asm _emit 0x50  ; push eax
    __asm call asm_f_4263951a36
    __asm _emit 0x3c __asm _emit 0x04  ; cmp al, 4
    __asm _emit 0x74 __asm _emit 0x0c  ; je 0x100af4d2
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x9c
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x64  ; lea eax, [esp + 0x64]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm call asm_f_6975d070f0
    __asm call asm_f_e067c015a0
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8b __asm _emit 0xcf  ; mov ecx, edi
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm call asm_f_1b16966d6f
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm fmul dword ptr [asm_d_8287d65744]  ; d80dc8bc1110
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; fadd dword ptr [esp + 0x18]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x38  ; fstp dword ptr [esp + 0x38]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm fmul dword ptr [asm_d_8287d65744]  ; d80dc8bc1110
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; fadd dword ptr [esp + 0x34]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; lea eax, [esp + 0x54]
    __asm _emit 0x50  ; push eax
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; fstp dword ptr [esp + 0x50]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x40  ; lea ecx, [esp + 0x40]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm _emit 0x51  ; push ecx
    __asm fmul dword ptr [asm_d_8287d65744]  ; d80dc8bc1110
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x50  ; lea edx, [esp + 0x50]
    __asm _emit 0x52  ; push edx
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; fadd dword ptr [esp + 0x44]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; fstp dword ptr [esp + 0x5c]
    __asm _emit 0xd9 __asm _emit 0x06  ; fld dword ptr [esi]
    __asm fmul dword ptr [asm_d_5221846e7f]  ; d80d64c61110
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; fadd dword ptr [esp + 0x3c]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x48  ; fstp dword ptr [esp + 0x48]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x04  ; fld dword ptr [esi + 4]
    __asm fmul dword ptr [asm_d_5221846e7f]  ; d80d64c61110
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; fadd dword ptr [esp + 0x40]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x4c  ; fstp dword ptr [esp + 0x4c]
    __asm _emit 0xd9 __asm _emit 0x46 __asm _emit 0x08  ; fld dword ptr [esi + 8]
    __asm fmul dword ptr [asm_d_5221846e7f]  ; d80d64c61110
    __asm _emit 0xd8 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; fadd dword ptr [esp + 0x44]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x50  ; fstp dword ptr [esp + 0x50]
    __asm call asm_f_51c1764c2e
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x38  ; mov eax, dword ptr [esp + 0x38]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x30  ; add esp, 0x30
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x74 __asm _emit 0x1b  ; je 0x100af5a8
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0xa4 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0xa4]
    __asm _emit 0xd9 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; fld dword ptr [esp + 0x2c]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x30  ; mov edx, dword ptr [esp + 0x30]
    __asm _emit 0xd9 __asm _emit 0x19  ; fstp dword ptr [ecx]
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x04  ; mov dword ptr [ecx + 4], edx
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; mov edx, dword ptr [esp + 0x34]
    __asm _emit 0x89 __asm _emit 0x51 __asm _emit 0x08  ; mov dword ptr [ecx + 8], edx
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x9c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x9c
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x000af5c0
BOOL CPed::GetWeaponAimOffsets(BOOL alternate, CVector* position, CVector* weaponOffsetOut)
{
    int bone = 24;
    if (alternate)
        bone = 34;
    CVector* weaponOffset = (CVector*)GetCurrentWeaponInfo();
    weaponOffsetOut->x = weaponOffset->x;
    weaponOffsetOut->y = weaponOffset->y;
    weaponOffsetOut->z = weaponOffset->z;
    if (m_pGamePed && *(DWORD*)m_pGamePed != 0x863c40)
    {
        void* ped = m_pGamePed;
        DWORD result;
        // clang-format off
        // GTA SA virtual address: backend(position,bone,0), thiscall.
        __asm {
            push 0
            push bone
            push position
            mov ecx,ped
            mov edx,5e4280h
            call edx
            mov result,eax
        }
        // clang-format on
    }
    position->z = (weaponOffset->z + position->z) + g_pedSpawnLift;
    if (m_pGamePed && *(DWORD*)m_pGamePed != 0x863c40)
    {
        void* ped = m_pGamePed;
        DWORD result;
        // clang-format off
        // GTA SA virtual address: backend(weaponOffsetOut,bone,0), thiscall.
        __asm {
            push 0
            push bone
            push weaponOffsetOut
            mov ecx,ped
            mov edx,5e01c0h
            call edx
            mov result,eax
        }
        // clang-format on
    }
    return TRUE;
}

// 0x000af670
BOOL CPed::FireWeapon()
{
    BYTE savedMode;
    WORD savedModeWord;
    if (m_nPlayerNumber)
    {
        savedMode = *g_aimInternalCameraMode;
        *g_aimInternalCameraMode = AimStuff::GetPlayerCameraMode(m_nPlayerNumber);
        savedModeWord = *g_hookCameraModeWord;
        *g_hookCameraModeWord = AimStuff::GetPlayerCameraMode(m_nPlayerNumber);
        if (*g_hookCameraModeWord == 4)
            *g_hookCameraModeWord = 0;
        AimStuff::UpdateCamera();
        AimStuff::ApplyPlayerCamera(m_nPlayerNumber);
        AimStuff::UpdateAim();
        AimStuff::ApplyPlayerAim(m_nPlayerNumber);
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(m_nPlayerNumber);
    }
    g_pedFiringContext = this;
    BYTE* data;
    if (*(DWORD*)(unknown2fd + 44))
        data = unknown2fd;
    else
        data = 0;
    g_pedFiringData = data;
    CVector origin = {0, 0, 0}, muzzle = {0, 0, 0};
    if (GetCurrentWeapon() == 34)
        GameWeaponFireSniper(GetCurrentWeaponSlot(), m_pGamePed);
    else
    {
        GetWeaponAimOffsets(0, &origin, &muzzle);
        GameWeaponFireInstantHit(GetCurrentWeaponSlot(), m_pGamePed, &origin, &muzzle, 0, 0, 0, 0, 1);
    }
    g_pedFiringContext = 0;
    g_pedFiringData = 0;
    if (m_nPlayerNumber)
    {
        *g_aimInternalCameraMode = savedMode;
        *g_hookCameraModeWord = savedModeWord;
        AimStuff::ApplyLocalCamera();
        AimStuff::ApplyLocalAim();
        AimStuff::ApplyLocalSkills();
    }
    return TRUE;
}

// 0x000af870
void CPed::GetCameraAimRay(CVector* origin, CVector* target)
{
    CVector source = {0, 0, 0}, destination = {0, 0, 0};
    // Native saves these only on the nonlocal path. A later changed player byte
    // still controls restoration, so do not invent initialized fallback values.
    BYTE savedMode;
    WORD savedModeWord;
    if (m_nPlayerNumber)
    {
        savedMode = *g_aimInternalCameraMode;
        *g_aimInternalCameraMode = AimStuff::GetPlayerCameraMode(m_nPlayerNumber);
        savedModeWord = *g_hookCameraModeWord;
        *g_hookCameraModeWord = AimStuff::GetPlayerCameraMode(m_nPlayerNumber);
        if (*g_hookCameraModeWord == 4)
            *g_hookCameraModeWord = 0;
        AimStuff::UpdateCamera();
        AimStuff::ApplyPlayerCamera(m_nPlayerNumber);
        AimStuff::UpdateAim();
        AimStuff::ApplyPlayerAim(m_nPlayerNumber);
        AimStuff::UpdateLocalSkills();
        AimStuff::ApplyPlayerSkills(m_nPlayerNumber);
    }
    // This camera-mode query is present even though its return is unused.
    GetCameraMode();
    CVector* weaponOffset = (CVector*)GetCurrentWeaponInfo();
    if (*g_aimInternalCameraMode == 55)
    {
        CMatrix matrix;
        GetBoneMatrixById(&matrix, *(int*)(*(BYTE**)((BYTE*)m_pGamePed + 0x4a0) + 0x14));
        GameTransformRwPoint(origin, weaponOffset, &matrix);
    }
    else
    {
        if (m_pGamePed && *(DWORD*)m_pGamePed != 0x863c40)
        {
            void* ped = m_pGamePed;
            DWORD result;
            // clang-format off
            // GTA SA virtual address: backend(origin,24,0), thiscall.
            __asm {
                push 0
                push 24
                push origin
                mov ecx,ped
                mov edx,5e4280h
                call edx
                mov result,eax
            }
            // clang-format on
        }
        origin->z = (weaponOffset->z + origin->z) + g_pedSpawnLift;
    }
    float range = 300.0f;
    float x = origin->x, y = origin->y, z = origin->z;
    // clang-format off
    // GTA SA virtual addresses: camera 00b6f028, thiscall 00514970.
    __asm {
        lea eax,destination
        push eax
        lea eax,source
        push eax
        push z
        push y
        push x
        push range
        mov ecx,0b6f028h
        mov eax,514970h
        call eax
    }
    // clang-format on
    target->x = destination.x;
    target->y = destination.y;
    target->z = destination.z;
    if (m_nPlayerNumber)
    {
        *g_aimInternalCameraMode = savedMode;
        *g_hookCameraModeWord = savedModeWord;
        AimStuff::ApplyLocalSkills();
        AimStuff::ApplyLocalCamera();
        AimStuff::ApplyLocalAim();
    }
}

// 0x000afa60
void CPed::EnableGoggles()
{
    if (m_pGamePed && (*(DWORD*)((BYTE*)m_pGamePed + 0x500) || m_lastDanceMove))
        return;
    if (!GetWeaponSlot(44) && !GetWeaponSlot(45))
        GiveWeapon(44, 1);
    CTaskUseGoggles* task = new CTaskUseGoggles;
    // The native allocation/constructor path does not handle a null result here.
    task->ApplyToPed(this);
    m_lastDanceMove = 1;
}

// 0x000afb10
void CPed::ClearAimTarget()
{
    if (!m_pGamePed)
        return;
    if (!*(DWORD*)((BYTE*)m_pGamePed + 0x500) && !m_lastDanceMove)
        return;
    m_lastDanceMove = 0;
    void* ped = m_pGamePed;
    // clang-format off
    // GTA SA virtual address: native thiscall backend, no arguments.
    __asm {
        mov ecx,ped
        mov eax,5e6010h
        call eax
    }
    // clang-format on
}

// 0x000afb50
void CPed::SetModelIndex(int model)
{
    void* ped = m_pGamePed;
    if (GamePoolPedGetAt(m_nHandle))
    {
        if (!GameIsPedModel(model))
            model = 0;
        if (ped)
        {
            // GTA SA virtual address: persistent one-byte patch0x005a82c0.
            UnFuck((void*)0x5a82c0, 1);
            *(BYTE*)0x5a82c0 = 0xc3;
            DestroyCommandTask();
            CEntity::SetModelIndex(model);
            // clang-format off
            // GTA SA virtual address: 0x004e68d0, ECX original backend+294, argument original backend.
            __asm { mov eax,ped
                lea ecx,[eax+0x294]
                push eax
                mov ebx,0x4e68d0
                call ebx
            }
            // clang-format on
        }
    }
}

// 0x000afbd0
void CPed::Kill()
{
    if (!m_nHandle || !m_pGamePed)
        return;
    if (HasJetpack())
        DisableJetpack();
    CallBackend730AndVehicle490();
    CMatrix matrix;
    GetMatrix(&matrix);
    Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
    *(float*)((BYTE*)m_pGamePed + 0x540) = 0.0f;
    *g_clientCrashPedContext = m_nPlayerNumber;
    Scripting::ProcessCommand(&g_pedKillCommand, m_nHandle);
    *g_clientCrashPedContext = 0;
}

// 0x000afc80
void CPed::SetWeaponAmmo(BYTE weapon, WORD ammo)
{
    if (m_pGamePed)
    {
        BYTE* slot = (BYTE*)GetWeaponSlot(weapon);
        if (slot)
            *(DWORD*)(slot + 0x0c) = ammo;
    }
}

// 0x000afcb0
void CPed::ProcessDancing()
{
    if (!unknown2d2 || !m_pGamePed || !CEntity::DoesExist() || m_nPlayerNumber)
        return;
    KeyPad* keys = KeyStuff::GetInternalKeys();
    short vertical = (short)keys->keys2[1], horizontal = (short)keys->keys2[0];
    if (!PerformingCustomAnimation())
        ApplyAnimation(g_pedDanceNames[*(DWORD*)unknown2d6], g_pedDanceLibraries[*(DWORD*)unknown2d6], 4.0f, 1, 0, 0, 0, 0);
    DWORD alternate = keys->keys1[16];
    int move;
    if (vertical > 0 && !horizontal && !alternate)
        move = 0;
    else if (vertical < 0 && !horizontal && !alternate)
        move = 1;
    else if (!vertical && horizontal < 0 && !alternate)
        move = 2;
    else if (!vertical && horizontal > 0 && !alternate)
        move = 3;
    else if (vertical > 0 && horizontal < 0 && !alternate)
        move = 4;
    else if (vertical > 0 && horizontal > 0 && !alternate)
        move = 5;
    else if (vertical < 0 && horizontal < 0 && !alternate)
        move = 6;
    else if (vertical < 0 && horizontal > 0 && !alternate)
        move = 7;
    else if (vertical > 0 && !horizontal && alternate)
        move = 8;
    else if (vertical < 0 && !horizontal && alternate)
        move = 9;
    else if (!vertical && horizontal < 0 && alternate)
        move = 10;
    else if (!vertical && horizontal > 0 && alternate)
        move = 11;
    else if (vertical > 0 && horizontal < 0 && alternate)
        move = 12;
    else if (vertical > 0 && horizontal > 0 && alternate)
        move = 13;
    else if (vertical < 0 && horizontal < 0 && alternate)
        move = 14;
    else if (vertical < 0 && horizontal > 0 && alternate)
        move = 15;
    else
        return;
    if (move == *(int*)(unknown2d6 + 4))
        return;
    *(int*)(unknown2d6 + 4) = move;
    const char* animation = GetAnimationForDance(move);
    if (animation)
        ApplyAnimation(animation, g_pedDanceLibraries[*(DWORD*)unknown2d6], 4.0f, 0, 0, 0, 0, 0);
}

// 0x000afed0
void CPed::GiveStuff(int type)
{
    if (m_stuffObject)
        DropStuff();
    CMatrix matrix;
    GetMatrix(&matrix);
    if (type == 4)
    {
        Scripting::ProcessCommand(&g_pedBehaviorCreateObjectCommand, 1485, (double)matrix.position.x, (double)matrix.position.y, (double)matrix.position.z, &m_stuffObject);
        if (!GamePoolObjectGetAt(m_stuffObject))
        {
            m_stuffObject = 0;
            return;
        }
        Scripting::ProcessCommand(&g_pedDropStuff, m_nHandle, m_stuffObject, g_pedParachuteZero, g_pedParachuteZero, g_pedParachuteZero, 6, 16, g_pedNullAnimation, g_pedNullAnimation, -1);
        m_stuffType = 4;
    }
    else if (type == 1)
    {
        Scripting::ProcessCommand(&g_pedBehaviorCreateObjectCommand, 1543, (double)matrix.position.x, (double)matrix.position.y, (double)matrix.position.z, &m_stuffObject);
        if (!GamePoolObjectGetAt(m_stuffObject))
        {
            m_stuffObject = 0;
            return;
        }
        Scripting::ProcessCommand(&g_pedDropStuff, m_nHandle, m_stuffObject, g_pedStuffOffset1X, g_pedStuffOffset1Y, g_pedStuffOffset1Z, 6, 16, g_pedNullAnimation, g_pedNullAnimation, -1);
        m_stuffType = 1;
    }
    else if (type == 2)
    {
        Scripting::ProcessCommand(&g_pedBehaviorCreateObjectCommand, 1486, (double)matrix.position.x, (double)matrix.position.y, (double)matrix.position.z, &m_stuffObject);
        if (!GamePoolObjectGetAt(m_stuffObject))
        {
            m_stuffObject = 0;
            return;
        }
        Scripting::ProcessCommand(&g_pedDropStuff, m_nHandle, m_stuffObject, g_pedStuffOffset1X, g_pedStuffOffset1Y, g_pedStuffOffset2Z, 6, 16, g_pedNullAnimation, g_pedNullAnimation, -1);
        m_stuffType = 2;
    }
    else if (type == 3)
    {
        Scripting::ProcessCommand(&g_pedBehaviorCreateObjectCommand, 1546, (double)matrix.position.x, (double)matrix.position.y, (double)matrix.position.z, &m_stuffObject);
        if (!GamePoolObjectGetAt(m_stuffObject))
        {
            m_stuffObject = 0;
            return;
        }
        Scripting::ProcessCommand(&g_pedDropStuff, m_nHandle, m_stuffObject, g_pedStuffOffset3X, g_pedStuffOffset3Y, g_pedStuffOffset3Z, 6, 16, g_pedNullAnimation, g_pedNullAnimation, -1);
        m_stuffType = 3;
    }
}

// 0x000b0180
void CPed::ProcessAccessories()
{
    bool bonesUpdated = false;
    for (int i = 0; i < 10; i++)
    {
        if (i < 0 || i >= 10 || m_accessoryOccupied[i] != 1)
            continue;
        CEntity* object = (CEntity*)m_accessoryObjects[i];
        if (!object || !object->m_pGameEntity)
            continue;
        // The native ECX is this ped, not the accessory wrapper.
        if (DoesExist())
        {
            if (!bonesUpdated)
            {
                void* ped = m_pGamePed;
                if (ped)
                {
                    // clang-format off
                    // GTA SA virtual address: update ped bone matrices, thiscall.
                    __asm {
                        mov ecx,ped
                        mov eax,532b20h
                        call eax
                    }
                    // clang-format on
                }
                bonesUpdated = true;
            }
            DWORD* vtable = *(DWORD**)((CEntity*)m_accessoryObjects[i])->m_pGameEntity;
            void* backend = ((CEntity*)m_accessoryObjects[i])->m_pGameEntity;
            // clang-format off
            __asm {
                mov eax,vtable
                mov ecx,backend
                call dword ptr [eax+0ch]
            }
            // clang-format on
            CMatrix matrix;
            GetBoneMatrix(&matrix, m_accessoryInfo[i].bone);
            CVector position;
            GameTransformPoint(&position, &matrix, &m_accessoryInfo[i].offset);
            matrix.position = position;
            if (m_accessoryInfo[i].rotation.x != 0.0f)
                GameRotateRwMatrixOnAxis(&matrix, 0, m_accessoryInfo[i].rotation.x);
            if (m_accessoryInfo[i].rotation.y != 0.0f)
                GameRotateRwMatrixOnAxis(&matrix, 1, m_accessoryInfo[i].rotation.y);
            if (m_accessoryInfo[i].rotation.z != 0.0f)
                GameRotateRwMatrixOnAxis(&matrix, 2, m_accessoryInfo[i].rotation.z);
            GameScaleRwMatrix(&matrix, &m_accessoryInfo[i].scale);
            ((CEntity*)m_accessoryObjects[i])->SetMatrix(matrix);
            ((CEntity*)m_accessoryObjects[i])->UpdateRwFrame();
            // clang-format off
            __asm {
                mov eax,vtable
                mov ecx,backend
                call dword ptr [eax+8]
            }
            // clang-format on
        }
        else
            ((CEntity*)m_accessoryObjects[i])->Teleport(0.0f, 0.0f, 0.0f);
    }
}

// 0x000b0360
void CPed::ApplyDancePose()
{
    for (int i = 0; i < 9; i++)
    {
        PedPoseQuaternion* destination = (PedPoseQuaternion*)GetBoneQuaternion(g_pedDancePose[i][0]);
        if (destination)
            *destination = *(const PedPoseQuaternion*)&g_pedDancePose[i][1];
    }
    float factor = GetRootPoseFactor();
    void* quaternion;
    // Keep repeated backend/model lookups: each native helper may change state.
    if (GetModelTable28() == 5 || GetModelTable28() == 22)
    {
        quaternion = GetBoneQuaternion(9);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, -6.25f, 1);
            GameRotateRwQuaternion(quaternion, 0, 12.5f, 1);
        }
        quaternion = GetBoneQuaternion(15);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, 6.25f, 1);
            GameRotateRwQuaternion(quaternion, 0, -12.5f, 1);
        }
    }
    else if (GetModelTable24() == 124)
    {
        quaternion = GetBoneQuaternion(9);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, 10.0f, 1);
            GameRotateRwQuaternion(quaternion, 0, 25.0f, 1);
        }
        quaternion = GetBoneQuaternion(15);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, -10.0f, 1);
            GameRotateRwQuaternion(quaternion, 0, -25.0f, 1);
        }
    }
    else
    {
        // Native float constants: RVAs 0011e33c/0011f3c8/0011f3c4/
        // 0011c194/0011f3c0. Every product is spilled to a float argument.
        factor = factor + 0.25f;
        quaternion = GetBoneQuaternion(9);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, factor * -5.0f, 1);
            GameRotateRwQuaternion(quaternion, 0, factor * 25.0f, 1);
        }
        quaternion = GetBoneQuaternion(15);
        if (quaternion)
        {
            GameRotateRwQuaternion(quaternion, 1, factor * 5.0f, 1);
            GameRotateRwQuaternion(quaternion, 0, factor * -25.0f, 1);
        }
    }
    void* backend = m_pGamePed;
    if (backend)
    {
        // clang-format off
        // GTA SA virtual address: update ped bone matrices, thiscall.
        __asm {
            mov ecx,backend
            mov eax,532b20h
            call eax
        }
        // clang-format on
    }
}

// 0x000b06b0
void CPed::DeleteAllAccessories()
{
    for (int i = 0; i < 10; i++)
    {
        if (i >= 0 && i < 10 && m_accessoryOccupied[i] == 1)
        {
            CEntity* object = (CEntity*)m_accessoryObjects[i];
            if (object)
            {
                delete object;
                m_accessoryObjects[i] = 0;
            }
            memset(&m_accessoryInfo[i], 0, sizeof(m_accessoryInfo[i]));
            m_accessoryOccupied[i] = 0;
        }
    }
}

// 0x000b0710
void CPed::AddAccessory(int index, const PedAccessoryState* info)
{
    // GTA SA virtual address: excluded backend vtable0x00863c40.
    if (!m_pGamePed || *(DWORD*)m_pGamePed == 0x863c40 || !*(DWORD*)((BYTE*)m_pGamePed + 0x18))
        return;
    if (index < 0 || index >= 10 || info->bone <= 0 || info->bone > 18)
        return;
    if (GetAccessoryState(index))
        DeleteAccessory(index);
    CMatrix matrix;
    GetMatrix(&matrix);
    m_accessoryInfo[index] = *info;
    if (m_accessoryInfo[index].model < 0 && g_customModels && g_customModels->IsObjectEntry(m_accessoryInfo[index].model) && !g_customModels->GetLoadedFlag(m_accessoryInfo[index].model) &&
        !g_customModels->LoadObjectEntry(m_accessoryInfo[index].model))
        m_accessoryInfo[index].model = 18631;
    m_accessoryObjects[index] = new CObject(m_accessoryInfo[index].model, matrix.position.x, matrix.position.y, matrix.position.z, m_accessoryInfo[index].rotation, 200.0f, 1, 0, 0);
    if (info->materialColor1)
        ((CObject*)m_accessoryObjects[index])->SetMaterial(-1, 0, 0, 0, info->materialColor1);
    if (info->materialColor2)
        ((CObject*)m_accessoryObjects[index])->SetMaterial(-1, 1, 0, 0, info->materialColor2);
    ((CObject*)m_accessoryObjects[index])->SetCollisionFlag(FALSE);
    m_accessoryOccupied[index] = 1;
}

// 0x000b08e0
CPed::CPed(BYTE player, int model, float x, float y, float z, float rotation)
{
    DWORD handle = 0, scriptPlayer = (BYTE)player;
    m_pGamePed = 0;
    m_nHandle = 0;
    Scripting::ProcessCommand(&g_pedCreatePlayerCommand, &scriptPlayer, (double)x, (double)y, (double)z, &handle);
    Scripting::ProcessCommand(&g_pedGetPlayerHandleCommand, &scriptPlayer, &handle);
    m_nHandle = handle;
    m_pGamePed = GamePoolPedGetAt(handle);
    m_pGameEntity = m_pGamePed;
    m_nPlayerNumber = (BYTE)player;
    GameAssignPlayerPed((BYTE)player, m_pGamePed);
    Scripting::ProcessCommand(&g_pedCommand087e, m_nHandle, 1);
    Scripting::ProcessCommand(&g_pedImmunitiesCommand, m_nHandle, 0, 0, 1, 0, 0);
    Scripting::ProcessCommand(&g_pedCommand0446, m_nHandle, 0);
    if (g_pNetGame)
    {
        DWORD setting = *(DWORD*)(*(BYTE**)((BYTE*)g_pNetGame + 0x3d5) + 1);
        Scripting::ProcessCommand(&g_pedCommand03fe, m_nHandle, 0);
        Scripting::ProcessCommand(&g_pedCommand03fe, m_nHandle, setting);
    }
    unknown2a8 = 1;
    unknown2ac = 1;
    m_arrow = 0;
    m_parachuteObject = 0;
    m_bUsingCellphone = 0;
    m_lastDanceMove = 0;
    unknown2d2 = 0;
    m_bUrinating = 0;
    m_bDancing = 0;
    m_danceStyle = 0;
    SetModelIndex(model);
    ForceRotation(rotation);
    KeyStuff::ResetKeys(m_nPlayerNumber);
    m_stuffType = 0;
    m_stuffObject = 0;
    m_drunkLevel = 0;
    unknown2f6 = 0;
    unknown2f7 = 0;
    unknown2f8 = 0;
    *(DWORD*)((BYTE*)this + 0x329) = 0;
    memset(unknown2fd, 0, 44);
    CMatrix matrix;
    GetMatrix(&matrix);
    matrix.position.x = x;
    matrix.position.y = y;
    matrix.position.z = z + g_pedSpawnLift;
    SetMatrix(matrix);
    for (int i = 0; i < 10; i++)
    {
        m_accessoryOccupied[i] = 0;
        m_accessoryObjects[i] = 0;
        memset(&m_accessoryInfo[i], 0, 52);
    }
    unknown2f9 = 0;
    *(DWORD*)((BYTE*)this + 0x329) = 0;
    memset(unknown2fd, 0, 44);
}

// 0x000b0ba0
void CPed::Destroy()
{
    DWORD ped = (DWORD)m_pGamePed;
    KeyStuff::ResetKeys(m_nPlayerNumber);
    GameAssignPlayerPed(m_nPlayerNumber, 0);
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle) && *(DWORD*)m_pGamePed != 0x863c40)
    {
        if (m_parachuteObject)
        {
            Scripting::ProcessCommand(&g_pedDetachParachute, m_parachuteObject, 0.0, 0.0, 0.0, 0);
            Scripting::ProcessCommand(&g_pedDestroyParachute, m_parachuteObject);
            m_parachuteObject = 0;
        }
        if (HasAccessory())
            DeleteAllAccessories();
        if (m_stuffType)
            DropStuff();
        if (*(DWORD*)((BYTE*)m_pGamePed + 0x46c) & 0x100)
            WarpFromVehicle(100.0f, 100.0f, 10.0f);
        // clang-format off
        __asm {
            mov esi, ped
            mov eax, [esi+0x480]
            mov dword ptr [eax+0x4c], 0
            mov ecx, ped
            mov ebx, [ecx]
            push 1
            call [ebx]
        }
        // clang-format on
        m_pGamePed = 0;
        m_pGameEntity = 0;
        // Native successful deletion deliberately retains m_nHandle.
        return;
    }
    m_pGamePed = 0;
    m_pGameEntity = 0;
    m_nHandle = 0;
}

// 0x000b0ce0
void* CPed::GetCameraAimHit(CVector* position)
{
    void* entity = 0;
    if (!m_pGamePed)
        return 0;
    BYTE mode = GetCameraMode();
    if (mode != 53 && mode != 55 && mode != 65)
        return 0;
    CVector origin, target;
    GetCameraAimRay(&origin, &target);
    BYTE collision[52];
    GameProcessLineOfSightRaw(&origin, &target, collision, &entity, 0, 1, 1, 1, 0, 0, 0, 0);
    if (entity)
    {
        position->x = *(float*)collision;
        position->y = *(float*)(collision + 4);
        position->z = *(float*)(collision + 8);
    }
    return entity;
}

// 0x000b0d90
void CPed::ProcessAimMarker()
{
    CVector position;
    if (GetAimHit(&position))
    {
        if (!unknown2f9)
        {
            CVector rotation = {0, 0, 0};
            srand((unsigned)time(0));
            CObject* object = g_pGame->NewObject(19282, 0, 0, 0, rotation, 200.0f, 0, 0);
            unknown2f9 = (DWORD)object;
            object->SetCollisionFlag(0);
            ((CEntity*)unknown2f9)->Add();
        }
        ((CEntity*)unknown2f9)->Teleport(position.x, position.y, position.z);
    }
    else if (unknown2f9)
    {
        delete (CObject*)unknown2f9;
        unknown2f9 = 0;
    }
}

// 0x000b0e70
void CPed::ProcessAnimationPose()
{
    if (m_bDancing)
        ApplyDancePose();
    if (m_danceStyle)
        ApplySecondaryPose();
}

// 0x000b0ea0
// 0x000b0fd0 scalar deleting destructor
CPed::~CPed()
{
    Destroy();
}

// 0x000b0ef0
void CPed::ProcessCameraAimMarker()
{
    CVector position;
    if (GetCameraAimHit(&position))
    {
        if (!unknown2f9)
        {
            CVector rotation = {0, 0, 0};
            srand((unsigned)time(0));
            CObject* object = g_pGame->NewObject(3065, 0, 0, 0, rotation, 200.0f, 0, 0);
            unknown2f9 = (DWORD)object;
            object->SetCollisionFlag(0);
            ((CEntity*)unknown2f9)->Add();
        }
        ((CEntity*)unknown2f9)->Teleport(position.x, position.y, position.z);
    }
    else if (unknown2f9)
    {
        delete (CObject*)unknown2f9;
        unknown2f9 = 0;
    }
}
