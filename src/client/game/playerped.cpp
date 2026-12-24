#include "game/playerped.h"
#include "game/rw_types.h"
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
__declspec(selectany) CMatrix* g_gameLocalPedMatrix;
// 0x002a9da4
__declspec(selectany) CMatrix* g_gameVehicleMatrix;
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
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedWeaponDroppableCommand = {0x87e, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
;
// 0x0011ef90
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedCanBeDecapitatedCommand = {0x446, {0x69, 0x69, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}}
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
extern __declspec(selectany) const Scripting::OpcodeInfo g_pedSetMoneyCommand = {0x3fe, "ii"}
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
struct PedPoseQuaternion
{
    DWORD x, y, z, w;
};
// 0x002a9280
__declspec(selectany) char g_pedShoppingName[32];
// 0x0018f664
__declspec(selectany) CPed* g_pedFiringContext;
// 0x0018f668
__declspec(selectany) PedBulletData* g_pedFiringData;
// 0x0011c6d4
extern __declspec(selectany) const char g_pedBoneIdFormat[3] = "%d";

// 0x000ab670
PedBulletData* CPed::GetBulletData()
{
    return m_bHasBulletData ? &m_bulletData : 0;
}

// 0x000ab690
CPed::CPed()
{
    m_nHandle = 1;
    m_pGamePed = (GtaPed*)GameFindLocalPed();
    m_pGameEntity = (GtaPhysical*)GameFindLocalPed();
    m_nPlayerNumber = 0;
    GameAssignPlayerPed(0, m_pGamePed);
    Scripting::ProcessCommand(&g_pedWeaponDroppableCommand, m_nHandle, 1);
    Scripting::ProcessCommand(&g_pedCanBeDecapitatedCommand, m_nHandle, 0);
    unknown2a8 = 1;
    unknown2ac = 1;
    m_arrow = 0;
    m_parachuteObject = 0;
    m_bUrinating = 0;
    m_bDancing = 0;
    m_dancePose = 0;
    m_secondaryPose = 0;
    m_bUsingCellphone = 0;
    m_bGogglesOn = 0;
    m_stuffType = 0;
    m_stuffObject = 0;
    m_drunkLevel = 0;
    m_bBlockJumpKey = 0;
    m_bBlockCrouchKey = 0;
    m_bBlockSprintKey = 0;
    for (int i = 0; i < 10; i++)
    {
        m_accessoryOccupied[i] = FALSE;
        m_accessoryObjects[i] = 0;
        memset(&m_accessoryInfo[i], 0, 52);
    }
    m_aimMarkerObject = 0;
}

// 0x000ab7d0
void CPed::ResetPointers()
{
    m_pGamePed = (GtaPed*)GamePoolPedGetAt(m_nHandle);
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
    void* vehicle = m_pGamePed->vehicle;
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
    return m_pGamePed->health;
}

// 0x000ab990
void CPed::SetHealth(float health)
{
    if (m_pGamePed)
        m_pGamePed->health = health;
}

// 0x000ab9b0
float CPed::GetArmour()
{
    if (!m_pGamePed)
        return g_objectScaleLowerBound;
    return m_pGamePed->armour;
}

// 0x000ab9d0
void CPed::SetArmour(float armour)
{
    if (m_pGamePed)
        m_pGamePed->armour = armour;
}

// 0x000ab9f0
DWORD CPed::GetFlags()
{
    if (!m_pGamePed)
        return 0;
    return m_pGamePed->pedFlags;
}

// 0x000aba10
void CPed::SetFlags(DWORD flags)
{
    if (m_pGamePed)
        m_pGamePed->pedFlags = flags;
}

// 0x000aba30
BOOL CPed::IsDead()
{
    if (!m_pGamePed)
        return TRUE;
    if (m_pGamePed->health > 0.0f)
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
        m_pGamePed->state = state;
}

// 0x000aba90
BOOL CPed::IsInVehicle()
{
    if (!m_pGamePed)
        return FALSE;
    return (m_pGamePed->pedFlags >> 8) & 1;
}

// 0x000abab0
float CPed::GetRotation()
{
    if (!m_pGamePed)
        return 0.0f;
    if (!GamePoolPedGetAt(m_nHandle))
        return 0.0f;
    CMatrix matrix;
    GetMatrix(&matrix);
    float rotation = (float)atan2(-matrix.up.x, matrix.up.y) * g_entityRadiansToDegrees;
    if (rotation < 0.0f)
        return rotation + 360.0f;
    if (rotation >= 360.0f)
        rotation -= 360.0f;
    return rotation;
}

// 0x000abb30
void CPed::ForceRotation(float rotation)
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle))
    {
        m_pGamePed->targetRotation = GameHeadingToRadians(rotation);
        m_pGamePed->currentRotation = GameHeadingToRadians(rotation);
    }
}

// 0x000abb80
void CPed::SetRotation(float rotation)
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle))
    {
        m_pGamePed->targetRotation = GameHeadingToRadians(rotation);
        m_pGamePed->currentRotation = GameHeadingToRadians(rotation);
        Scripting::ProcessCommand(&g_pedRotationCommand, m_nHandle, (double)rotation);
    }
}

// 0x000abbe0
BOOL CPed::IsPassenger()
{
    GtaPed* ped = m_pGamePed;
    GtaVehicle* vehicle = ped->vehicle;
    if (vehicle && (ped->pedFlags & GTA_PED_IN_VEHICLE) && (vehicle->driver != ped || vehicle->model == 0x23a || vehicle->model == 0x239))
        return TRUE;
    return FALSE;
}

// 0x000abc20
void* CPed::GetVehicle()
{
    return m_pGamePed->vehicle;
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
    if ((!m_pGamePed || !(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE)) && !direct)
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
    GtaPed* ped = m_pGamePed;
    if (!ped)
        return TRUE;
    GtaWeaponSlot* slot = &ped->weapons[ped->currentWeaponSlot];
    if (!slot)
        return TRUE;
    DWORD weapon = slot->type;
    if (weapon <= 15 || weapon == 46 || slot->totalAmmo)
        return TRUE;
    return FALSE;
}

// 0x000abdc0
float CPed::GetDistanceToEntity(CEntity* entity)
{
    CMatrix matrix, other;
    GetMatrix(&matrix);
    entity->GetMatrix(&other);
    float z = matrix.position.z - other.position.z;
    float y = matrix.position.y - other.position.y;
    float x = matrix.position.x - other.position.x;
    return (float)sqrt(x * x + y * y + z * z);
}

// 0x000abe20
int CPed::GetVehicleSeatIndex()
{
    GtaPed* ped = m_pGamePed;
    if ((BYTE)ped->state == 50)
    {
        GtaVehicle* vehicle = ped->vehicle;
        if (vehicle)
        {
            void** seats = (void**)&vehicle->driver;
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
    GtaVehicle* backend = (GtaVehicle*)GamePoolVehicleGetAt(vehicle);
    if (backend->health == 0.0f)
        return;
    // GTA SA virtual address: excluded vehicle vtable0x00863c40.
    if (backend->vtable == GTA_VTABLE_DELETED)
        return;
    if ((GameGetVehicleSubtype(backend) == 1 || GameGetVehicleSubtype(backend) == 2) && seat > (int)backend->maxPassengers)
        return;
    if (seat == 0)
    {
        GtaPed* driver = backend->driver;
        if (driver && (driver->pedFlags & GTA_PED_IN_VEHICLE))
            return;
        Scripting::ProcessCommand(&g_pedWarpDriverCommand, m_nHandle, vehicle);
    }
    else
        Scripting::ProcessCommand(&g_pedWarpPassengerCommand, m_nHandle, vehicle, (DWORD)seat - 1u);
    void* ped = m_pGamePed;
    if (ped == GameFindLocalPed() && (((GtaPed*)ped)->pedFlags & GTA_PED_IN_VEHICLE))
        g_pGame->GetCamera()->Restore();
    if (g_pNetGame)
    {
        CVehiclePool* pool = g_pNetGame->GetVehiclePool();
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
    GtaVehicle* backend = (GtaVehicle*)GamePoolVehicleGetAt(vehicle);
    if (!backend || !GamePoolPedGetAt(m_nHandle))
        return;
    g_pedVehicleEntryFlag = 1;
    if (GetCurrentWeapon() == 46)
        SetArmedWeapon(0, 0);
    if (passenger)
    {
        if (backend->model == 570 && m_pGamePed == GameFindLocalPed())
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
    if (!(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE))
        return;
    if (!GetVehicleRef())
        return;
    GtaVehicle* vehicle = (GtaVehicle*)GamePoolVehicleGetAt(GetVehicleRef());
    if (!vehicle)
        return;
    WORD model = vehicle->model;
    if (model == 570 || model == 538)
        return;
    Scripting::ProcessCommand(&g_pedExitVehicleCommand, m_nHandle, GetVehicleRef());
}

// 0x000ac190
void CPed::WarpFromVehicle(float x, float y, float z)
{
    if (GamePoolPedGetAt(m_nHandle) && m_pGamePed && (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE))
        Scripting::ProcessCommand(&g_pedWarpFromVehicle, m_nHandle, (double)x, (double)y, (double)z);
}

// 0x000ac1f0
int CPed::GetVehicleTransitionTaskState()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return 0;
    GtaPedIntelligence* tasks = m_pGamePed->intelligence;
    if (!tasks)
        return 0;
    void* task = tasks->primaryTasks[GTA_TASK_PRIMARY];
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
    GtaPedIntelligence* tasks = m_pGamePed->intelligence;
    if (!tasks)
        return FALSE;
    void* task = tasks->primaryTasks[GTA_TASK_PRIMARY];
    if (task && GameGetTaskType(task) == 704)
        return TRUE;
    return FALSE;
}

// 0x000ac2b0
BOOL CPed::IsDucking()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return FALSE;
    return (m_pGamePed->pedFlags >> 26) & 1;
}

// 0x000ac2e0
void CPed::ClearTasksIfOnFoot()
{
    if (!GamePoolPedGetAt(m_nHandle) || !m_pGamePed)
        return;
    if (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE)
        return;
    if (IsDucking())
        return;
    void* tasks = m_pGamePed->intelligence;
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
    m_pGamePed->pedFlags &= ~GTA_PED_DUCKING;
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
        if (m_pGamePed && (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE))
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
        CVehiclePool* vehicles = g_pNetGame->GetVehiclePool();
        CPlayerPool* players = g_pNetGame->GetPlayerPool();
        if (m_pGamePed)
        {
            BYTE reason = (BYTE)m_pGamePed->lastDamageWeapon;
            WORD id;
            if (reason < 43 || reason == 50 || reason == 51)
            {
                if (m_pGamePed->lastDamageEntity)
                {
                    id = players->Find(m_pGamePed->lastDamageEntity);
                    if (id != 0xffff)
                    {
                        *killer = id;
                        return reason;
                    }
                    if (vehicles->Find(m_pGamePed->lastDamageEntity) != 0xffff)
                    {
                        GtaVehicle* vehicle = (GtaVehicle*)m_pGamePed->lastDamageEntity;
                        id = players->Find(vehicle->driver);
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
                if (m_pGamePed->lastDamageEntity)
                {
                    if (vehicles->Find(m_pGamePed->lastDamageEntity) != 0xffff)
                    {
                        GtaVehicle* vehicle = (GtaVehicle*)m_pGamePed->lastDamageEntity;
                        id = players->Find(vehicle->driver);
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
                if (m_pGamePed->lastDamageEntity)
                {
                    if (vehicles->Find(m_pGamePed->lastDamageEntity) != 0xffff)
                    {
                        GtaVehicle* vehicle = (GtaVehicle*)m_pGamePed->lastDamageEntity;
                        id = players->Find(vehicle->driver);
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
void* CPed::GetFloor()
{
    if (!m_pGamePed || (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) || !GamePoolPedGetAt(m_nHandle))
        return 0;
    void* entity;
    CVector origin, target;
    GtaCollisionPoint collision;
    origin.x = m_pGamePed->matrix->position.x;
    origin.y = m_pGamePed->matrix->position.y;
    origin.z = m_pGamePed->matrix->position.z - 0.25f;
    target.x = origin.x;
    target.y = origin.y;
    target.z = origin.z - g_pedFloorRayLength;
    GameProcessLineOfSightRaw(&origin, &target, &collision, &entity, 0, 1, 0, 1, 0, 0, 0, 0);
    return entity;
}

// 0x000ac6e0
void* CPed::GetCurrentWeaponInfo()
{
    void* fireOffset;
    if (m_pGamePed)
    {
        DWORD ped = (DWORD)m_pGamePed;
        // The second null check is in the official DLL as well.
        GtaWeaponSlot* slot = m_pGamePed ? &((GtaPed*)ped)->weapons[((GtaPed*)ped)->currentWeaponSlot] : 0;
        void* info = g_pGame->GetWeaponInfo(slot->type, 1);
        // The fire offset is at 0x24 of GTA's CWeaponInfo.
        _asm mov ebx, info
        _asm lea eax, [ebx + 0x24]
        _asm mov fireOffset, eax
    }
    return fireOffset;
}

// 0x000ac730
void CPed::HandsUp()
{
    if (m_pGamePed && !(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) && CEntity::DoesExist() && GamePoolPedGetAt(m_nHandle))
        Scripting::ProcessCommand(&g_pedHandsUpCommand, m_nHandle, -2);
}

// 0x000ac780
BOOL CPed::DoesHandsUp()
{
    if (m_pGamePed && !(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) && CEntity::DoesExist() && GamePoolPedGetAt(m_nHandle))
    {
        GtaPedIntelligence* manager = m_pGamePed->intelligence;
        GtaTask* task = manager->primaryTasks[GTA_TASK_PRIMARY];
        // GTA SA virtual address: task vtable0x0085a29c.
        if (!task)
            return FALSE;
        if (task->vtable != GTA_VTABLE_TASK_HANDS_UP)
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
    GtaPed* ped = m_pGamePed;
    if (!ped || (ped->pedFlags & GTA_PED_IN_VEHICLE))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = ped->intelligence->primaryTasks[GTA_TASK_PRIMARY];
    return task ? GameGetTaskType(task) == 211 : FALSE;
}

// 0x000ac870
BOOL CPed::HasTaskType1016()
{
    GtaPed* ped = m_pGamePed;
    if (!ped || (ped->pedFlags & GTA_PED_IN_VEHICLE))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = ped->intelligence->secondaryTasks[GTA_TASK_ATTACK];
    return task ? GameGetTaskType(task) == 1016 : FALSE;
}

// 0x000ac8b0
BOOL CPed::HasTaskType208()
{
    GtaPed* ped = m_pGamePed;
    if (!ped || (ped->pedFlags & GTA_PED_IN_VEHICLE))
        return FALSE;
    // Native task-manager pointer is unchecked here.
    void* task = ped->intelligence->primaryTasks[GTA_TASK_PHYSICAL_RESPONSE];
    return task ? GameGetTaskType(task) == 208 : FALSE;
}

// 0x000ac8f0
BOOL CPed::HasTaskType268()
{
    GtaPed* ped = m_pGamePed;
    if (ped && !(ped->pedFlags & GTA_PED_IN_VEHICLE))
    {
        void* task = ped->intelligence->primaryTasks[GTA_TASK_EVENT_RESPONSE_NONTEMP];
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
        CMatrix* matrix = m_pGamePed->matrix;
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
    if (m_pGamePed && !(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE))
    {
        GtaPedIntelligence* manager = m_pGamePed->intelligence;
        // GTA SA virtual addresses: vtable0x008705c4 and callee0x006801d0.
        GtaTask* current = manager->primaryTasks[GTA_TASK_PRIMARY];
        if (current && current->vtable == GTA_VTABLE_TASK_JETPACK)
        {
            GtaTask* task = current;
            // clang-format off
            __asm { mov ecx,task
                mov edx,0x6801d0
                push 1
                call edx
            }
            // clang-format on
            manager = m_pGamePed->intelligence;
            manager->primaryTasks[GTA_TASK_PRIMARY] = 0;
        }
    }
}

// 0x000ac9e0
BOOL CPed::HasJetpack()
{
    if (!m_pGamePed || ((m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) >> 8))
        return FALSE;
    GtaPedIntelligence* tasks = m_pGamePed->intelligence;
    GtaTask* task = tasks->primaryTasks[GTA_TASK_PRIMARY];
    if (!task)
        return FALSE;
    // GTA SA virtual address: 0x008705c4, native task vtable comparison.
    if (task->vtable == GTA_VTABLE_TASK_JETPACK)
        return TRUE;
    return FALSE;
}

// 0x000aca20
BOOL CPed::HasAimTarget()
{
    if (!m_pGamePed)
        return FALSE;
    if (!m_pGamePed->gogglesState && !m_bGogglesOn)
        return FALSE;
    return TRUE;
}

// 0x000aca50
// Not called.
BOOL CPed::UnusedQuery()
{
    return FALSE;
}

// 0x000aca60
BOOL CPed::HasDanceStyle()
{
    return m_secondaryPose != 0;
}

// 0x000aca70
void CPed::SetSecondaryPoseState(DWORD state)
{
    m_secondaryPose = state;
    if (state)
    {
        m_bBlockCrouchKey = 1;
        m_bBlockJumpKey = 1;
        m_bBlockSprintKey = 1;
    }
    else
    {
        m_bBlockCrouchKey = 0;
        m_bBlockJumpKey = 0;
        m_bBlockSprintKey = 0;
    }
}

// 0x000acab0
void CPed::ProcessSecondaryPoseWeapon()
{
    if (!m_secondaryPose || !m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    DWORD weapon;
    Scripting::ProcessCommand(&g_pedGetCurrentWeaponCommand, m_nHandle, &weapon);
    if ((BYTE)weapon)
        SetArmedWeapon(0, 0);
}

// 0x000acb10
BOOL CPed::HasDanceState()
{
    return m_dancePose != 0;
}

// 0x000acb20
void CPed::SetDancePoseState(DWORD state)
{
    m_dancePose = state;
    m_bBlockSprintKey = state != 0;
}

// 0x000acb40
void CPed::ProcessDancePoseWeapon()
{
    if (!m_dancePose)
        return;
    if (g_deviceObjectEdit && g_deviceObjectEdit->enabled)
        m_bBlockSprintKey = 0;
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
    GtaPed* ped = m_pGamePed;
    if (!ped || !(ped->pedFlags & GTA_PED_IN_VEHICLE) || !ped->vehicle)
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
    void* task = m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY];
    if (task && GameGetTaskType(task) == 1022)
        return TRUE;
    return FALSE;
}

// 0x000acca0
void CPed::StopTaskType1022()
{
    if (!m_pGamePed || !GamePoolPedGetAt(m_nHandle))
        return;
    void* task = m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY];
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
    m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY] = 0;
}

// 0x000acd10
void CPed::ExtinguishFires()
{
    if (m_pGamePed)
    {
        void* state = m_pGamePed->fire;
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
        GtaPed* ped = m_pGamePed;
        if (ped->pedFlags & GTA_PED_IN_VEHICLE)
        {
            GtaVehicle* vehicle = ped->vehicle;
            if (vehicle)
            {
                state = vehicle->fire;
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
    GtaPed* ped = m_pGamePed;
    if (ped)
    {
        GtaWeaponSlot* slot = &ped->weapons[ped->currentWeaponSlot];
        if (!slot)
            return 0xffff;
        DWORD weapon = slot->type;
        if (weapon <= 15)
            return 0xffff;
        if (weapon != 46)
        {
            return (WORD)slot->totalAmmo;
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
            if (m_pGamePed->weapons[index].type == weapon)
                return &m_pGamePed->weapons[index];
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
    Scripting::ProcessCommand(&g_pedSetMoneyCommand, m_nHandle, 0);
    Scripting::ProcessCommand(&g_pedSetMoneyCommand, m_nHandle, amount);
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
        CMatrix* local = ((GtaPed*)GameFindLocalPed())->matrix;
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
        m_pGamePed->lastDamageEntity = 0;
        m_pGamePed->lastDamageWeapon = 255;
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
        BYTE* data = m_pGamePed->playerData;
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
    BYTE* data = m_pGamePed->playerData;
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
    return m_pGamePed->standingOnEntity;
}

// 0x000ad5b0
void* CPed::GetContactVehicle()
{
    return m_pGamePed->contactEntity;
}

// 0x000ad5c0
DWORD CPed::GetModelTable28()
{
    if (!m_pGamePed)
        return 0xffffffff;
    return GameReadPedModelTable28(m_pGamePed->model);
}

// 0x000ad5e0
DWORD CPed::GetModelTable24()
{
    if (!m_pGamePed)
        return 0xffffffff;
    return GameReadPedModelTable24(m_pGamePed->model);
}

// 0x000ad600
BOOL CPed::PerformingCustomAnimation()
{
    if (!m_pGamePed)
        return FALSE;
    if (!CEntity::DoesExist())
        return FALSE;
    GtaPedIntelligence* tasks = m_pGamePed->intelligence;
    if (tasks->primaryTasks[GTA_TASK_PRIMARY])
        return TRUE;
    return FALSE;
}

// 0x000ad640
BOOL CPed::HasTaskType401()
{
    GtaPed* ped = m_pGamePed;
    // GTA SA virtual address: excluded backend vtable.
    if (!ped)
        return FALSE;
    if (ped->vtable == GTA_VTABLE_DELETED)
        return FALSE;
    if (!ped->rwObject)
        return FALSE;
    void* task = ped->intelligence->primaryTasks[GTA_TASK_PRIMARY];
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
    m_bDancing = 1;
    m_danceStyle = style;
    if (m_nPlayerNumber == 0)
        ApplyAnimation(g_pedDanceNames[style], g_pedDanceLibraries[style], 16.0f, 1, 0, 0, 0, -1);
}

// 0x000ad720
void CPed::StopDancing()
{
    CMatrix matrix;
    m_bDancing = 0;
    GetMatrix(&matrix);
    Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
}

// 0x000ad760
BOOL CPed::DoesDancing()
{
    return m_bDancing != 0;
}

// 0x000ad770
const char* CPed::GetAnimationForDance(int move)
{
    if (!m_bDancing)
        return g_pedEmptyDanceAnimation;
    int style = m_danceStyle;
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
            GtaPed* ped = m_pGamePed;
            if (ped && (ped->pedFlags & GTA_PED_IN_VEHICLE) && !IsPassenger())
            {
                GtaVehicle* vehicle = ped->vehicle;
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
                    if (GameAbsoluteDifference(vehicle->moveSpeed.x, 0.0f) > g_pedDrunkSpeedThreshold ||
                        GameAbsoluteDifference(vehicle->moveSpeed.y, 0.0f) > g_pedDrunkSpeedThreshold)
                        vehicle->turnSpeed.z += delta;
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
// Not called.
void CPed::UnusedStub(DWORD, DWORD, DWORD)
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
        GtaPedIntelligence* manager = m_pGamePed->intelligence;
        void* task = manager->secondaryTasks[GTA_TASK_IK];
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
            manager = m_pGamePed->intelligence;
            manager->secondaryTasks[GTA_TASK_IK] = 0;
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
    return m_pGamePed->fightingStyle;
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
                              g_pedParachuteZero, g_pedUrinationDirectionY, g_pedParachuteZero, 1, (DWORD*)m_urinationEffect);
    Scripting::ProcessCommand(&g_pedStartUrinationEffectCommand, *(DWORD*)m_urinationEffect);
    m_bUrinating = 1;
}

// 0x000adde0
void CPed::StopUrinating()
{
    if (m_pGamePed && GamePoolPedGetAt(m_nHandle) && m_bUrinating)
    {
        DWORD* effect = (DWORD*)m_urinationEffect;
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
    GtaPed* ped = m_pGamePed;
    GtaVehicle* vehicle = ped->vehicle;
    if (vehicle && (ped->pedFlags & GTA_PED_IN_VEHICLE) && vehicle->driver == ped)
        vehicle->hornState = keys->keys1[18] != 0;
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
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
    if (!m_pGamePed || m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return;
    if (!m_pGamePed->rwObject)
        return;
    DWORD* clump = m_pGamePed->rwObject;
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
    const GtaNamedAnimationTask* data = (const GtaNamedAnimationTask*)task;
    WORD index = GameFindAnimation(data->library, data->animation);
    BYTE speed = (BYTE)(int)data->blendSpeed;
    DWORD flags = data->flags;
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
    time = data->time;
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
    void* task = m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY];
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!m_pGamePed->rwObject)
        return 0;
    void* task = FindAnimationTask();
    return task ? PackAnimationTask(task) : PackQueuedAnimation();
}

// 0x000ae3d0
void CPed::ApplyPackedAnimation(DWORD packed)
{
    if (!m_pGamePed || m_pGamePed->vtable == GTA_VTABLE_DELETED || !m_pGamePed->rwObject)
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!m_pGamePed->rwObject)
        return 0;
    DWORD* clump = m_pGamePed->rwObject;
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!m_pGamePed->rwObject)
        return 0;
    DWORD* clump = m_pGamePed->rwObject;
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!m_pGamePed->rwObject)
        return 0;
    DWORD* clump = m_pGamePed->rwObject;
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
    if (!m_pGamePed || m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return;
    if (!m_pGamePed->rwObject)
        return;
    DWORD* clump = m_pGamePed->rwObject;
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
    if (!m_pGamePed || m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return;
    if (!m_pGamePed->rwObject)
        return;
    DWORD* clump = m_pGamePed->rwObject;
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
    if (m_pGamePed->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!m_pGamePed->rwObject)
        return 0;
    DWORD* clump = m_pGamePed->rwObject;
    RpHAnimHierarchy* hierarchy = 0;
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
    RtAnimInterpolator* animation = hierarchy->animation;
    return (BYTE*)animation + sizeof(RtAnimInterpolator) + animation->keyFrameSize * bone;
}

// 0x000ae810
__forceinline void CPed::GetBoneMatrix(CMatrix* out, int bone)
{
    bone = bone;  // keeps the parameter in memory for the assembly below, as samp.dll does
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
    GtaPed* ped = m_pGamePed;
    // GTA SA virtual address: excluded vtable0x00863c40.
    if (!ped)
        return 0;
    if (ped->vtable == GTA_VTABLE_DELETED)
        return 0;
    if (!ped->rwObject)
        return 0;
    return ped->aimedPed;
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
void CPed::DrawAnimationFrameIds()
{
    int bone = 0;
    if (!g_deviceLabel)
        return;
    CMatrix matrix;
    GetMatrix(&matrix);
    g_deviceLabel->Begin();
    for (; bone != 30; bone++)
    {
        // The label position is copied inside the frame check, below the bone
        // lookup's locals in the stack frame.
        CVector world;
        BYTE* frame = (BYTE*)GetBoneQuaternion(bone);
        if (frame)
        {
            GameTransformPoint(&world, &matrix, (CVector*)(frame + 0x10));
            CVector position = world;
            char text[256];
            sprintf(text, g_pedBoneIdFormat, bone);
            g_deviceLabel->Draw(&position, text, 0xffffffff, 1, 0);
        }
    }
    g_deviceLabel->End();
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
        m_bHasBulletData = 0;
        memset(&m_bulletData, 0, sizeof(m_bulletData));
        return;
    }
    m_bHasBulletData = 1;
    m_bulletData.entity = data->entity;
    m_bulletData.origin = data->origin;
    m_bulletData.target = data->target;
    m_bulletData.offset = data->offset;
    if (!m_nPlayerNumber && g_pNetGame)
    {
        if (g_pNetGame->GetPlayerPool())
            g_pNetGame->GetPlayerPool()->GetLocalPlayer()->SendBullet(data);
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
    if (m_pGamePed && (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) && (mask & 1))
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
    if ((mask & 1) && !(m_pGamePed && !(m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE) && m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY] && m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY]->vtable == GTA_VTABLE_TASK_JETPACK))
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

#define IN_VEHICLE(ped) (((ped)->pedFlags & GTA_PED_IN_VEHICLE) >> 8)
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
    if (m_pGamePed && !IN_VEHICLE(m_pGamePed) && m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY] && m_pGamePed->intelligence->primaryTasks[GTA_TASK_PRIMARY]->vtable == GTA_VTABLE_TASK_JETPACK)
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
        GtaWeaponSlot* slot = (GtaWeaponSlot*)GetCurrentWeaponSlot();
        if (slot)
        {
            if (slot->type > 15 && slot->type != 46 && !slot->totalAmmo)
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
void* CPed::GetAimHit(CVector* position)
{
    void* entity = 0;
    if (!m_pGamePed)
        return 0;
    if (GetCameraMode() != 4)
        return 0;
    CMatrix unused;
    GetMatrix(&unused);
    CameraAim* aim = AimStuff::GetInternalAim();
    CVector bone;
    GetBonePosition(8, &bone);
    CVector origin, target;
    // The ray starts a fifth of a unit along the aim from the head bone and
    // ends 50 units along it (float constants at RVAs 0011bcc8 and 0011c664).
    float x = aim->front.x * 0.2f;
    origin.x = x + bone.x;
    float y = aim->front.y * 0.2f;
    origin.y = y + bone.y;
    float z = aim->front.z * 0.2f;
    origin.z = z + bone.z;
    target.x = aim->front.x * 50.0f + bone.x;
    target.y = aim->front.y * 50.0f + bone.y;
    target.z = aim->front.z * 50.0f + bone.z;
    GtaCollisionPoint collision;
    GameProcessLineOfSightRaw(&origin, &target, &collision, &entity, 1, 1, 1, 1, 0, 1, 0, 1);
    // Native ignores AL and tests the returned entity pointer instead.
    if (entity)
    {
        position->x = collision.position.x;
        position->y = collision.position.y;
        position->z = collision.position.z;
    }
    return entity;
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
    PedBulletData* data;
    if (m_bHasBulletData)
        data = &m_bulletData;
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
        GetBoneMatrixById(&matrix, m_pGamePed->bones[4]->boneId);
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
    if (m_pGamePed && (m_pGamePed->gogglesState || m_bGogglesOn))
        return;
    if (!GetWeaponSlot(44) && !GetWeaponSlot(45))
        GiveWeapon(44, 1);
    CTaskUseGoggles* task = new CTaskUseGoggles;
    // The native allocation/constructor path does not handle a null result here.
    task->ApplyToPed(this);
    m_bGogglesOn = 1;
}

// 0x000afb10
void CPed::ClearAimTarget()
{
    if (!m_pGamePed)
        return;
    if (!m_pGamePed->gogglesState && !m_bGogglesOn)
        return;
    m_bGogglesOn = 0;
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
    ExtinguishFires();
    CMatrix matrix;
    GetMatrix(&matrix);
    Teleport(matrix.position.x, matrix.position.y, matrix.position.z);
    m_pGamePed->health = 0.0f;
    *g_clientCrashPedContext = m_nPlayerNumber;
    Scripting::ProcessCommand(&g_pedKillCommand, m_nHandle);
    *g_clientCrashPedContext = 0;
}

// 0x000afc80
void CPed::SetWeaponAmmo(BYTE weapon, WORD ammo)
{
    if (m_pGamePed)
    {
        GtaWeaponSlot* slot = (GtaWeaponSlot*)GetWeaponSlot(weapon);
        if (slot)
            slot->totalAmmo = ammo;
    }
}

// 0x000afcb0
void CPed::ProcessDancing()
{
    if (!m_bDancing || !m_pGamePed || !CEntity::DoesExist() || m_nPlayerNumber)
        return;
    KeyPad* keys = KeyStuff::GetInternalKeys();
    short vertical = (short)keys->keys2[1], horizontal = (short)keys->keys2[0];
    if (!PerformingCustomAnimation())
        ApplyAnimation(g_pedDanceNames[m_danceStyle], g_pedDanceLibraries[m_danceStyle], 4.0f, 1, 0, 0, 0, 0);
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
    if (move == m_danceMove)
        return;
    m_danceMove = move;
    const char* animation = GetAnimationForDance(move);
    if (animation)
        ApplyAnimation(animation, g_pedDanceLibraries[m_danceStyle], 4.0f, 0, 0, 0, 0, 0);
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
            DWORD* vtable = (DWORD*)((CEntity*)m_accessoryObjects[i])->m_pGameEntity->vtable;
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
    if (!m_pGamePed || m_pGamePed->vtable == GTA_VTABLE_DELETED || !m_pGamePed->rwObject)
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
    m_pGamePed = (GtaPed*)GamePoolPedGetAt(handle);
    m_pGameEntity = m_pGamePed;
    m_nPlayerNumber = (BYTE)player;
    GameAssignPlayerPed((BYTE)player, m_pGamePed);
    Scripting::ProcessCommand(&g_pedWeaponDroppableCommand, m_nHandle, 1);
    Scripting::ProcessCommand(&g_pedImmunitiesCommand, m_nHandle, 0, 0, 1, 0, 0);
    Scripting::ProcessCommand(&g_pedCanBeDecapitatedCommand, m_nHandle, 0);
    if (g_pNetGame)
    {
        DWORD setting = g_pNetGame->settings->deathDropMoney;
        Scripting::ProcessCommand(&g_pedSetMoneyCommand, m_nHandle, 0);
        Scripting::ProcessCommand(&g_pedSetMoneyCommand, m_nHandle, setting);
    }
    unknown2a8 = 1;
    unknown2ac = 1;
    m_arrow = 0;
    m_parachuteObject = 0;
    m_bUsingCellphone = 0;
    m_bGogglesOn = 0;
    m_bDancing = 0;
    m_bUrinating = 0;
    m_dancePose = 0;
    m_secondaryPose = 0;
    SetModelIndex(model);
    ForceRotation(rotation);
    KeyStuff::ResetKeys(m_nPlayerNumber);
    m_stuffType = 0;
    m_stuffObject = 0;
    m_drunkLevel = 0;
    m_bBlockJumpKey = 0;
    m_bBlockCrouchKey = 0;
    m_bBlockSprintKey = 0;
    m_bHasBulletData = 0;
    memset(&m_bulletData, 0, sizeof(m_bulletData));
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
    m_aimMarkerObject = 0;
    m_bHasBulletData = 0;
    memset(&m_bulletData, 0, sizeof(m_bulletData));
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
        if (m_pGamePed->pedFlags & GTA_PED_IN_VEHICLE)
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
    GtaCollisionPoint collision;
    GameProcessLineOfSightRaw(&origin, &target, &collision, &entity, 0, 1, 1, 1, 0, 0, 0, 0);
    if (entity)
    {
        position->x = collision.position.x;
        position->y = collision.position.y;
        position->z = collision.position.z;
    }
    return entity;
}

// 0x000b0d90
void CPed::ProcessAimMarker()
{
    CVector position;
    if (GetAimHit(&position))
    {
        if (!m_aimMarkerObject)
        {
            CVector rotation = {0, 0, 0};
            srand((unsigned)time(0));
            CObject* object = g_pGame->NewObject(19282, 0, 0, 0, rotation, 200.0f, 0, 0);
            m_aimMarkerObject = object;
            object->SetCollisionFlag(0);
            m_aimMarkerObject->Add();
        }
        m_aimMarkerObject->Teleport(position.x, position.y, position.z);
    }
    else if (m_aimMarkerObject)
    {
        delete m_aimMarkerObject;
        m_aimMarkerObject = 0;
    }
}

// 0x000b0e70
void CPed::ProcessAnimationPose()
{
    if (m_dancePose)
        ApplyDancePose();
    if (m_secondaryPose)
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
        if (!m_aimMarkerObject)
        {
            CVector rotation = {0, 0, 0};
            srand((unsigned)time(0));
            CObject* object = g_pGame->NewObject(3065, 0, 0, 0, rotation, 200.0f, 0, 0);
            m_aimMarkerObject = object;
            object->SetCollisionFlag(0);
            m_aimMarkerObject->Add();
        }
        m_aimMarkerObject->Teleport(position.x, position.y, position.z);
    }
    else if (m_aimMarkerObject)
    {
        delete m_aimMarkerObject;
        m_aimMarkerObject = 0;
    }
}
