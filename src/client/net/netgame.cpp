#include "net/netgame.h"
#include "main.h"
#include "BitStream.h"
#include "GetTime.h"
#include "NetworkTypes.h"
#include "PacketEnumerations.h"
#include "RakClientInterface.h"
#include "RakNetworkFactory.h"
#include "SocketLayer.h"
#include "anticheat.h"
#include "ArchiveFS.h"
#include "chatwindow.h"
#include "config.h"
#include "filechecks.h"
#include "game/aimstuff.h"
#include "game/camera.h"
#include "game/custommodels.h"
#include "game/patches.h"
#include "game/playerped.h"
#include "game/quaternion.h"
#include "game/util.h"
#include "gui.h"
#include "net/actorpool.h"
#include "net/gangzonepool.h"
#include "net/labelpool.h"
#include "net/localplayer.h"
#include "net/menupool.h"
#include "net/netrpc.h"
#include "net/objectpool.h"
#include "net/pickuppool.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/scriptrpc.h"
#include "net/textdrawpool.h"
#include "net/vehiclepool.h"
#include <stdlib.h>
#include <string.h>
// A macro: VC7.1 would emit an inline function's body, which samp.dll lacks.
#define NetLocalName(pool)     (*(DWORD*)((BYTE*)(pool) + 0x1a) >= 16 ? *(const char**)((BYTE*)(pool) + 6) : (const char*)(pool) + 6)
// Source-only wrapper for the two native BitStream<float> instantiations.
// No fields or virtual interface are added: native ECX remains the base stream.
class NativeSyncBitStream : public RakNet::BitStream
{
public:
    static void AsmEhOnfootSync();  // exception-handling funclets and stub of Packet_OnfootSync (asm)
    static void AsmEhIncarSync();  // exception-handling funclets and stub of Packet_IncarSync (asm)
    // 0x00009370
    bool ReadQuaternion(float& w, float& x, float& y, float& z)
    {
        bool wNegative, xNegative, yNegative, zNegative;
        unsigned short cx, cy, cz;
        Read(wNegative);
        Read(xNegative);
        Read(yNegative);
        Read(zNegative);
        Read(cx);
        Read(cy);
        if (!Read(cz))
            return false;
        x = (float)(cx * (1.0 / 65535.0));
        y = (float)(cy * (1.0 / 65535.0));
        z = (float)(cz * (1.0 / 65535.0));
        if (xNegative)
            x = -x;
        if (yNegative)
            y = -y;
        if (zNegative)
            z = -z;
        float difference = 1.0f - x * x - y * y - z * z;
        if (difference < g_objectScaleLowerBound)
            difference = g_objectScaleLowerBound;
        w = (float)sqrt(difference);
        if (wNegative)
            w = -w;
        return true;
    }
    // 0x0000a0a0
    bool ReadVelocity(float& x, float& y, float& z);
    // VC7.1 emits this inline member's body: samp.dll's copy
    // 0x00009530
    bool ReadUnitFloat(float& value)
    {
        unsigned short compressed;
        if (Read(compressed))
        {
            value = (float)compressed * (1.0f / 32767.5f) - 1.0f;
            return true;
        }
        return false;
    }
};
typedef char NativeSyncStreamExtent[(sizeof(NativeSyncBitStream) == sizeof(RakNet::BitStream)) ? 1 : -1];
typedef char NativePacketLengthOffset[(offsetof(Packet, length) == 8) ? 1 : -1];
typedef char NativePacketDataOffset[(offsetof(Packet, data) == 16) ? 1 : -1];
// 0x00156b2c
__declspec(selectany) DWORD g_netVehicleProcessCounter;
// 0x00156b30
__declspec(selectany) DWORD g_netPickupProcessCounter;
// 0x00117a39
extern __declspec(selectany) const char g_netEmptyShoppingSubsection[] = "";
// 0x001179c8
extern __declspec(selectany) const Scripting::OpcodeInfo g_netRemoveMapIconCommand = {0x164, "i"}
;
// 0x00156b38
__declspec(selectany) DWORD g_netPlayersInfoTick;
struct OfficialUnusedStream : public RakNet::BitStream
{
    bool ReadLong(long& value);
};

// 0x00008220
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_00008220(const BYTE* object)
{
    return *(const DWORD*)(object + 0x30);
}

// 0x00008230
void CNetGame::InitializePools()
{
    pools = (CNetGamePools*)calloc(1, sizeof(CNetGamePools));
    CObjectPool* objects = new CObjectPool;
    pools->objects = objects;
    CMenuPool* menus = new CMenuPool;
    pools->menus = menus;
    CLabelPool* labels = new CLabelPool;
    pools->labels = labels;
    CTextDrawPool* textDraws = new CTextDrawPool;
    pools->textDraws = textDraws;
    CGangZonePool* gangZones = new CGangZonePool;
    pools->gangZones = gangZones;
    CPlayerPool* players = new CPlayerPool;
    pools->players = players;
    CVehiclePool* vehicles = new CVehiclePool;
    pools->vehicles = vehicles;
    CPickupPool* pickups = new CPickupPool;
    pools->pickups = pickups;
    CActorPool* actors = new CActorPool;
    pools->actors = actors;
}

// 0x00008450
void CNetGame::InitialNotification()
{
    if (g_pChat)
        g_pChat->AddDebugMessage("{FFFFFF}SA-MP {B9C9BF}0.3.DL-R1 {FFFFFF}Started");
}

// 0x00008590
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
BYTE __stdcall OfficialUnused_00008590(const Packet* packet)
{
    if (!packet)
        return 0xff;
    if (packet->data[0] == ID_TIMESTAMP)
        return packet->data[5];
    return packet->data[0];
}

// 0x000085b0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
bool __stdcall OfficialUnused_000085b0(const Packet* packet)
{
    if (!packet)
        return false;
    if (packet->data[0] == ID_TIMESTAMP)
        return true;
    return false;
}

// 0x000085d0
__declspec(naked) __int64 CNetGame::GetCounter()
{
    // clang-format off
    // Do not zero-extend a typed32-bit return: native forwards both registers.
    __asm jmp RakNet::GetTime
    // clang-format on
}

// 0x000085e0
void CNetGame::InitializeGameLogic()
{
    if (settings->manualVehicleControl)
        GameApplyManualVehicleControlPatches();
    *(DWORD*)&settings->worldBounds[0] = 0x469c4000;
    *(DWORD*)&settings->worldBounds[1] = 0xc69c4000;
    *(DWORD*)&settings->worldBounds[2] = 0x469c4000;
    *(DWORD*)&settings->worldBounds[3] = 0xc69c4000;
}

// 0x00008630
void CNetGame::Connect()
{
    DWORD(WINAPI * tick)() = GetTickCount;
    if (tick() - lastConnectAttempt > 3000)
    {
        if (g_pChat)
            g_pChat->AddDebugMessage("Connecting to %s:%d...", hostOrIp, serverPort);
        rakClient->Connect(hostOrIp, (WORD)serverPort, 0, 0, 2);
        lastConnectAttempt = tick();
        gameState = StateConnecting;
    }
}

// 0x000086a0
void CNetGame::SpawnScreen()
{
    if (g_pGame->GetPlayerPed()->IsInVehicle())
        g_pGame->GetPlayerPed()->WarpFromVehicle(1093.4000244140625f, -2036.5f, 82.710601806640625f);
    else
    {
        CVector position = {1133.0504150390625f, -2038.4034423828125f, 69.09999847412109375f};
        g_pGame->GetPlayerPed()->Teleport(position.x, position.y, position.z);
    }
    g_pGame->GetCamera()->Set(1093.0f, -2036.0f, 90.0f, 0.0f, 0.0f, 0.0f);
    g_pGame->GetCamera()->PointAt(384.0f, -1557.0f, 20.0f, 2);
    g_pGame->SetWorldWeather(1);
    g_pGame->EnableHUD(FALSE);
}

// 0x00008750
void CNetGame::ProcessCustomModelWait()
{
    if (g_customModels && !modelWaitActive && pools->players->GetLocalPlayer()->GetActiveState() && g_customModels->GetActiveVirtualWorld() && g_customModels->MarkResourceRequests() > 0)
    {
        modelWaitActive = 1;
        g_pGame->GetPlayerPed()->SetControllable(FALSE);
        g_pGame->GetPlayerPed()->SetCollisionFlag(FALSE);
        g_pGame->GetPlayerPed()->SetCollisionProcessed(FALSE);
        g_pGame->GetCamera()->Restore();
    }
    g_pGame->EnableHUD(FALSE);
    if (modelWaitActive)
        modelWaitTick = (DWORD)RakNet::GetTime();
}

// 0x00008810
void CNetGame::ProcessPools()
{
    if (modelWaitActive)
    {
        if ((DWORD)RakNet::GetTime() - modelWaitTick <= 1000)
            return;
        modelWaitActive = 0;
        if (GetPlayerPool()->GetLocalPlayer()->GetActiveState())
        {
            g_pGame->GetPlayerPed()->SetControllable(TRUE);
            g_pGame->GetPlayerPed()->SetCollisionFlag(TRUE);
            g_pGame->GetPlayerPed()->SetCollisionProcessed(TRUE);
        }
    }
    if (settings->disableEnterExits)
    {
        CPed* ped = g_pGame->GetPlayerPed();
        if (ped && !ped->GetBackendShoppingName() && strlen(ped->GetLoadedShoppingDataSubsection()))
            ped->LoadShoppingDataSubsection(g_netEmptyShoppingSubsection);
    }
    CPlayerPool* players = pools->players;
    if (players)
        players->Process();
    if (pools->vehicles && (LONG)g_netVehicleProcessCounter > 2)
    {
        __try
        {
            CVehiclePool* vehicles = pools->vehicles;
            vehicles->Process();
        }
        __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s004"))
        {
            // Native continues to the counter reset after a handled error.
        }
        g_netVehicleProcessCounter = 0;
    }
    else
        ++g_netVehicleProcessCounter;
    if (pools->pickups && (LONG)g_netPickupProcessCounter > 5)
    {
        __try
        {
            CPickupPool* pickups = pools->pickups;
            pickups->Process();
        }
        __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s005"))
        {
            // Native continues to the counter reset after a handled error.
        }
        g_netPickupProcessCounter = 0;
    }
    else
        ++g_netPickupProcessCounter;
    if (pools->menus)
    {
        __try
        {
            CMenuPool* menus = pools->menus;
            menus->Process();
        }
        __except (GameExceptionFilter(GetExceptionCode(), GetExceptionInformation(), "s006"))
        {
            // Native menu handler returns without additional cleanup.
        }
    }
}

// 0x00008a40
void CNetGame::Packet_RSAPublicKeyMismatch(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("Failed to initialize encryption.");
}

// 0x00008a60
void CNetGame::Packet_ConnectionBanned(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("You are banned from this server.");
}

// 0x00008a80
void CNetGame::Packet_ConnectionRequestAccepted(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("Server has accepted the connection.");
}

// 0x00008aa0
void CNetGame::Packet_NoFreeIncomingConnections(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("The server is full. Retrying...");
    gameState = StateWaitingToConnect;
}

// 0x00008ad0
void CNetGame::Packet_DisconnectionNotification(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("Server closed the connection.");
    if (g_renderAudioStream)
        g_renderAudioStream->Stop(true);
    rakClient->Disconnect(2000, 0);
}

// 0x00008b10
void CNetGame::Packet_InvalidPassword(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("Wrong server password.");
    rakClient->Disconnect(0, 0);
}

// 0x00008b40
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
void __stdcall OfficialUnused_00008b40(DWORD)
{
}

// 0x00008b50
void CNetGame::Packet_ConnectionAttemptFailed(Packet* packet)
{
    (void)packet;
    g_pChat->AddDebugMessage("The server didn't respond. Retrying..");
    gameState = StateWaitingToConnect;
}

// 0x00008b80
void CNetGame::ToggleNameTagStatus()
{
    if (!showNameTagStatus)
    {
        g_pChat->AddInfoMessage("NameTag Player Status: ON");
        if (g_pConfig)
            g_pConfig->WriteIntValue("nonametagstatus", 0, FALSE);
        showNameTagStatus = 1;
    }
    else
    {
        g_pChat->AddInfoMessage("NameTag Player Status: OFF");
        if (g_pConfig)
            g_pConfig->WriteIntValue("nonametagstatus", 1, FALSE);
        showNameTagStatus = 0;
    }
}

// 0x00008c00
void CNetGame::UpdatePlayersInfo()
{
    if (GetTickCount() - g_netPlayersInfoTick > 3000)
    {
        g_netPlayersInfoTick = GetTickCount();
        RakNet::BitStream stream;
        if (rakClient)
            rakClient->RPC((int*)"\x9b", &stream, HIGH_PRIORITY, RELIABLE, 0, false);
    }
}

// 0x00008ca0
void CNetGame::RemoveMapIcon(BYTE index)
{
    if (index < 100)
    {
        DWORD* icon = &mapIcons[index];
        Scripting::ProcessCommand(&g_netRemoveMapIconCommand, *icon);
        *icon = 0;
    }
}

// 0x00008cd0
void CNetGame::ResetPlayerPool()
{
    CPlayerPool* old = pools->players;
    if (old)
        delete old;
    CPlayerPool* created = new CPlayerPool;
    pools->players = created;
}

// 0x00008d70
void CNetGame::ResetVehiclePool()
{
    CVehiclePool* old = pools->vehicles;
    if (old)
        delete old;
    CVehiclePool* created = new CVehiclePool;
    pools->vehicles = created;
}

// 0x00008e10
void CNetGame::ResetTextDrawPool()
{
    CTextDrawPool* old = pools->textDraws;
    if (old)
        delete old;
    CTextDrawPool* created = new CTextDrawPool;
    pools->textDraws = created;
}

// 0x00008eb0
void CNetGame::ResetObjectPool()
{
    CObjectPool* old = pools->objects;
    if (old)
        delete old;
    CObjectPool* created = new CObjectPool;
    pools->objects = created;
}

// 0x00008f50
void CNetGame::ResetGangZonePool()
{
    CGangZonePool* old = pools->gangZones;
    if (old)
        delete old;
    CGangZonePool* created = new CGangZonePool;
    pools->gangZones = created;
}

// 0x00008ff0
void CNetGame::ResetPickupPool()
{
    CPickupPool* old = pools->pickups;
    if (old)
        delete old;
    CPickupPool* created = new CPickupPool;
    pools->pickups = created;
}

// 0x00009050
void CNetGame::ResetMenuPool()
{
    CMenuPool* old = pools->menus;
    if (old)
        delete old;
    CMenuPool* created = new CMenuPool;
    pools->menus = created;
}

// 0x000090e0
void CNetGame::ResetLabelPool()
{
    CLabelPool* old = pools->labels;
    if (old)
        delete old;
    CLabelPool* created = new CLabelPool;
    pools->labels = created;
}

// 0x00009180
void CNetGame::ResetActorPool()
{
    CActorPool* old = pools->actors;
    if (old)
        delete old;
    CActorPool* created = new CActorPool;
    pools->actors = created;
}

// 0x000094c0
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
bool OfficialUnusedStream::ReadLong(long& value)
{
    return ReadBits((unsigned char*)&value, 32, true);
}

// 0x00009570
// 0x000c5530 scalar deleting destructor
CNetGame::~CNetGame()
{
    rakClient->Disconnect(0, 0);
    UnRegisterRPCs(rakClient);
    UnRegisterScriptRPCs(rakClient);
    RakNetworkFactory::DestroyRakClientInterface(rakClient);
    CPlayerPool* players = pools->players;
    if (players)
    {
        delete players;
        pools->players = 0;
    }
    CVehiclePool* vehicles = pools->vehicles;
    if (vehicles)
    {
        delete vehicles;
        pools->vehicles = 0;
    }
    CActorPool* actors = pools->actors;
    if (actors)
    {
        delete actors;
        pools->actors = 0;
    }
    CTextDrawPool* textDraws = pools->textDraws;
    if (textDraws)
    {
        delete textDraws;
        pools->textDraws = 0;
    }
    CGangZonePool* gangZones = pools->gangZones;
    if (gangZones)
    {
        delete gangZones;
        pools->gangZones = 0;
    }
    CLabelPool* labels = pools->labels;
    if (labels)
    {
        delete labels;
        pools->labels = 0;
    }
    CPickupPool* pickups = pools->pickups;
    if (pickups)
    {
        delete pickups;
        pools->pickups = 0;
    }
    CObjectPool* objects = pools->objects;
    if (objects)
    {
        delete objects;
        pools->objects = 0;
    }
    CMenuPool* menus = pools->menus;
    if (menus)
    {
        delete menus;
        pools->menus = 0;
    }
    if (pools)
    {
        operator delete(pools);
        pools = 0;
    }
    void* savedSettings = settings;
    if (savedSettings)
    {
        operator delete(savedSettings);
        settings = 0;
    }
}

// 0x00009730
void CNetGame::Packet_UnoccupiedSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    BYTE packetId = 0;
    if (gameState != StateConnected)
        return;
    WORD player;
    UnoccupiedSyncData data;
    memset(&data, 0, sizeof(data));
    stream.Read(packetId);
    stream.Read(player);
    stream.Read((char*)&data, 67);
    CPlayerPool* pool = pools->players;
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
    if (remote)
        remote->UpdateUnoccupied(&data);
}

// 0x00009830
void CNetGame::Packet_BulletSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    if (gameState != StateConnected)
        return;
    BYTE packetId = 0;
    BulletSyncData data;
    DWORD player = 0;
    stream.Read(packetId);
    stream.Read(*(WORD*)&player);
    stream.Read((char*)&data, 40);
    CPlayerPool* players = pools->players;
    if ((WORD)player < 1004 && players->connected[(WORD)player] && pools->players->players[(WORD)player])
    {
        CRemotePlayer* remote = *(CRemotePlayer**)((BYTE*)pools->players->players[(WORD)player] + 8);
        if (remote)
            remote->UpdateBullet(&data);
    }
}

// 0x00009930
void CNetGame::Packet_AimSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    BYTE packetId = 0;
    if (gameState != StateConnected)
        return;
    WORD player;
    LocalAimSyncData data;
    stream.Read(packetId);
    stream.Read(player);
    stream.Read((char*)&data, 31);
    CPlayerPool* pool = pools->players;
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
    if (remote)
        remote->UpdateAim(&data);
}

// 0x00009a20
void CNetGame::Packet_PassengerSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    BYTE packetId = 0;
    if (gameState != StateConnected)
        return;
    WORD player;
    LocalPassengerSyncData data;
    stream.Read(packetId);
    stream.Read(player);
    stream.Read((char*)&data, 24);
    CPlayerPool* pool = pools->players;
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
    if (remote)
        remote->UpdatePassenger(&data);
}

// 0x00009b10
void CNetGame::Packet_TrailerSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    if (gameState != StateConnected)
        return;
    BYTE packetId = 0;
    LocalTrailerSyncData data;
    WORD player;
    stream.Read(packetId);
    stream.Read(player);
    stream.Read((char*)&data, 54);
    CPlayerPool* pool = pools->players;
    CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, player);
    if (remote)
        remote->UpdateTrailer(&data);
}

// 0x00009c00
void CNetGame::Packet_MarkersSync(Packet* packet)
{
    RakNet::BitStream stream((char*)packet->data, (int)packet->length, false);
    if (gameState != StateConnected)
        return;
    BYTE packetId = 0;
    DWORD count = 0;
    CPlayerPool* players = pools->players;
    DWORD index = 0;
    stream.Read(packetId);
    stream.Read(count);
    WORD player;
    short x, y, z;
    if (count)
        do
        {
            bool active;
            stream.Read(player);
            stream.Read(active);
            if (active)
            {
                stream.Read(x);
                stream.Read(y);
                stream.Read(z);
            }
            if (player < 1004 && players->connected[player])
            {
                CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(players, player);
                if (!active)
                {
                    remote->SetMarkerState(FALSE);
                }
                else
                {
                    remote->SetMarkerPosition(x, y, z);
                }
            }
        }
        while (++index != count);
}

// 0x00009df0
void CNetGame::Packet_AuthKey(Packet* packet)
{
    RakNet::BitStream input((char*)packet->data, (int)packet->length, false);
    BYTE packetId = 0;
    int state = (int)gameState;
    if (state < 1 || state > 6)
        return;
    BYTE length = 0;
    char response[260], challenge[260];
    input.Read(packetId);
    input.Read(length);
    input.Read(challenge, length);
    challenge[length] = 0;
    NetGenerateAuthKey(response, challenge);
    BYTE responseLength = (BYTE)strlen(response);
    RakNet::BitStream output;
    output.Write((BYTE)12);
    output.Write(responseLength);
    output.Write(response, responseLength);
    rakClient->Send(&output, (PacketPriority)0, (PacketReliability)8, 0);
}

// The two groups below belong to Packet_OnfootSync and Packet_IncarSync (written in assembly further down).
// Naming ResetMapIcons, which is defined after them, makes the compiler hold them back to its second
// pass, so they and their tables land right after Packet_AuthKey's, as in the original.
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_g_112bfb();
extern "C" void asm_g_112c1b();
// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
// 00a420: exception handling (unwind funclets, handler stub, tables).
#pragma const_seg(".xdata$x")
#pragma code_seg(".text$x")
#pragma comment(linker, "/alternatename:_asm_g_112bfb=?AsmEhOnfootSync@NativeSyncBitStream@@SAXXZ")
__declspec(naked) void NativeSyncBitStream::AsmEhOnfootSync()
{
    (void)&CNetGame::ResetMapIcons;  // defined below: holds this group back to the compiler's second pass
    static const void* const asm_t_112bfb[9] = {(const void*)0xffffffff, (const void*)asm_g_112bfb, (const void*)0x19930520, (const void*)0x1, asm_t_112bfb, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112bfb + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg()
// 00a6f0: exception handling (unwind funclets, handler stub, tables).
#pragma const_seg(".xdata$x")
#pragma code_seg(".text$x")
#pragma comment(linker, "/alternatename:_asm_g_112c1b=?AsmEhIncarSync@NativeSyncBitStream@@SAXXZ")
__declspec(naked) void NativeSyncBitStream::AsmEhIncarSync()
{
    (void)&CNetGame::ResetMapIcons;  // defined below: holds this group back to the compiler's second pass
    static const void* const asm_t_112c1b[9] = {(const void*)0xffffffff, (const void*)asm_g_112c1b, (const void*)0x19930520, (const void*)0x1, asm_t_112c1b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xe0 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x120]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_112c1b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg()

// 0x00009fb0
void CNetGame::ResetMapIcons()
{
    for (BYTE index = 0; index < 100; index++)
    {
        if (mapIcons[index])
            RemoveMapIcon(index);
    }
}

// 0x00009ff0
void CNetGame::CreateMapIcon(BYTE index, float x, float y, float z, BYTE icon, DWORD color, int type)
{
    if (index < 100)
    {
        DWORD* slot = &mapIcons[index];
        if (*slot)
        {
            Scripting::ProcessCommand(&g_netRemoveMapIconCommand, *slot);
            *slot = 0;
        }
        *slot = g_pGame->CreateMarker(icon, x, y, z, color, type);
    }
}

// 0x0000a0a0
bool NativeSyncBitStream::ReadVelocity(float& x, float& y, float& z)
{
    float magnitude;
    if (!Read(magnitude))
        return false;
    if (magnitude > g_localQuaternionSyncThreshold)
    {
        float cx, cy, cz;
        ReadUnitFloat(cx);
        ReadUnitFloat(cy);
        if (!ReadUnitFloat(cz))
            return false;
        x = cx;
        y = cy;
        z = cz;
        x *= magnitude;
        y *= magnitude;
        z *= magnitude;
    }
    else
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    return true;
}

// 0x0000a1e0
void CNetGame::ResetPools()
{
    ResetVehiclePool();
    ResetActorPool();
    ResetTextDrawPool();
    ResetGangZonePool();
    ResetLabelPool();
    ResetMapIcons();
    ResetPickupPool();
    ResetObjectPool();
    ResetMenuPool();
}

// 0x0000a230
void CNetGame::ShutdownForRestart()
{
    for (WORD id = 0; id < 1004; id++)
    {
        CPlayerPool* pool = pools->players;
        CRemotePlayer* remote = PLAYER_POOL_GET_PLAYER_AT(pool, id);
        if (remote)
        {
            remote->SetTeam(0xff);
            remote->ResetData();
        }
    }
    pools->players->GetLocalPlayer()->ResetData();
    pools->players->GetLocalPlayer()->ToggleSpectating(FALSE);
    AimStuff::ResetLocalSkills();
    gameState = StateRestarting;
    pools->players->Deactivate();
    pools->players->Process();
    ResetVehiclePool();
    ResetActorPool();
    ResetTextDrawPool();
    ResetGangZonePool();
    ResetLabelPool();
    ResetMapIcons();
    ResetPickupPool();
    ResetObjectPool();
    ResetMenuPool();
    settings->disableEnterExits = 0;
    *(DWORD*)&settings->nameTagDrawDistance = 0x42700000;
    settings->worldHour = 12;
    settings->worldMinute = 0;
    settings->weather = 1;
    settings->holdWorldTime = 1;
    settings->nameTagLineOfSight = 1;
    settings->useCJWalk = 0;
    *(DWORD*)&settings->gravity = 0x3c03126f;
    settings->unknown01 = 0;
    *(DWORD*)((BYTE*)g_pGame + 0x4d) = 0;
    *(DWORD*)((BYTE*)g_pGame + 0x29) = 0;
    g_pGame->GetPlayerPed()->LinkToInterior(0, TRUE);
    g_pGame->ResetMoney();
    g_pGame->GetPlayerPed()->Kill();
    g_pGame->GetPlayerPed()->SetArmour(0.0f);
    g_pGame->EnableZoneDisplaying(0);
    settings->zoneNames = 0;
    PlayerColors::Initialize();
    g_pGame->SetWorldGravity(settings->gravity);
    g_pGame->SetWantedLevel(0);
    g_pGame->EnableClock(false);
    g_pChat->AddInfoMessage("The server is restarting..");
}

// 0x0000a420
extern "C" void asm_g_112bfb();  // unwind funclets and handler stub, after this function
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_868a3e8915();
#pragma comment(linker, "/alternatename:_asm_f_868a3e8915=?ReadQuaternion@NativeSyncBitStream@@QAE_NAAM000@Z")
extern "C" void asm_f_b5f49b2e40();
#pragma comment(linker, "/alternatename:_asm_f_b5f49b2e40=?ReadVelocity@NativeSyncBitStream@@QAE_NAAM00@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_ddee35dcfa();
#pragma comment(linker, "/alternatename:_asm_f_ddee35dcfa=?UpdateOnfoot@CRemotePlayer@@QAEXPBXK@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void CNetGame::Packet_OnfootSync(Packet* packet)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112bfb + 11  ; 68fb2b1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x168
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x184]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x08  ; mov eax, dword ptr [esi + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x10  ; mov ecx, dword ptr [esi + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x83 __asm _emit 0xbd __asm _emit 0xcd __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05  ; cmp dword ptr [ebp + 0x3cd], 5
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x17c], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x12  ; mov byte ptr [esp + 0x12], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0f  ; mov byte ptr [esp + 0xf], bl
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; mov byte ptr [esp + 0x10], bl
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x42 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000a6bd
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x10  ; mov edx, dword ptr [esi + 0x10]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x11 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x11
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x20  ; lea edi, [esp + 0x20]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ebx
    __asm _emit 0x80 __asm _emit 0x3a __asm _emit 0x28  ; cmp byte ptr [edx], 0x28
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x75 __asm _emit 0x24  ; jne 0x1000a4ba
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1a  ; lea eax, [esp + 0x1a]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1a  ; lea edx, [esp + 0x1a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0e  ; lea ecx, [esp + 0xe]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0e  ; cmp byte ptr [esp + 0xe], bl
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000a504
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; lea edx, [esp + 0x24]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0e  ; lea eax, [esp + 0xe]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0e  ; cmp byte ptr [esp + 0xe], bl
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000a52a
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x26  ; lea ecx, [esp + 0x26]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x28  ; lea edx, [esp + 0x28]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x26  ; lea eax, [esp + 0x26]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3a  ; lea ecx, [esp + 0x3a]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3a  ; lea edx, [esp + 0x3a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3a  ; lea eax, [esp + 0x3a]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x3a  ; lea ecx, [esp + 0x3a]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x70  ; lea ecx, [esp + 0x70]
    __asm call asm_f_868a3e8915
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1b  ; lea edx, [esp + 0x1b]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x13  ; mov cl, byte ptr [esp + 0x13]
    __asm _emit 0x8a __asm _emit 0xc1  ; mov al, cl
    __asm _emit 0x24 __asm _emit 0x0f  ; and al, 0xf
    __asm _emit 0xc0 __asm _emit 0xe9 __asm _emit 0x04  ; shr cl, 4
    __asm _emit 0x3c __asm _emit 0x0f  ; cmp al, 0xf
    __asm _emit 0xb2 __asm _emit 0x64  ; mov dl, 0x64
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a592
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3f  ; mov byte ptr [esp + 0x3f], dl
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x1000a5a6
    __asm _emit 0x3a __asm _emit 0xc3  ; cmp al, bl
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a59c
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3f  ; mov byte ptr [esp + 0x3f], bl
    __asm _emit 0xeb __asm _emit 0x0a  ; jmp 0x1000a5a6
    __asm _emit 0xb3 __asm _emit 0x07  ; mov bl, 7
    __asm _emit 0xf6 __asm _emit 0xeb  ; imul bl
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3f  ; mov byte ptr [esp + 0x3f], al
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x80 __asm _emit 0xf9 __asm _emit 0x0f  ; cmp cl, 0xf
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a5b1
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x3e  ; mov byte ptr [esp + 0x3e], dl
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x1000a5c5
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a5bb
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x3e  ; mov byte ptr [esp + 0x3e], bl
    __asm _emit 0xeb __asm _emit 0x0a  ; jmp 0x1000a5c5
    __asm _emit 0x8a __asm _emit 0xc1  ; mov al, cl
    __asm _emit 0xb1 __asm _emit 0x07  ; mov cl, 7
    __asm _emit 0xf6 __asm _emit 0xe9  ; imul cl
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3e  ; mov byte ptr [esp + 0x3e], al
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x19  ; lea edx, [esp + 0x19]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1d  ; mov byte ptr [esp + 0x1d], bl
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x40  ; mov al, byte ptr [esp + 0x40]
    __asm _emit 0x8a __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x11  ; mov dl, byte ptr [esp + 0x11]
    __asm _emit 0x8a __asm _emit 0xc8  ; mov cl, al
    __asm _emit 0x32 __asm _emit 0xca  ; xor cl, dl
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x49  ; lea edx, [esp + 0x49]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; mov byte ptr [esp + 0x4c], al
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4a  ; lea eax, [esp + 0x4a]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4a  ; lea ecx, [esp + 0x4a]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4a  ; lea edx, [esp + 0x4a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_b5f49b2e40
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0f  ; lea eax, [esp + 0xf]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0f  ; cmp byte ptr [esp + 0xf], bl
    __asm _emit 0x74 __asm _emit 0x24  ; je 0x1000a652
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x62  ; lea ecx, [esp + 0x62]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x52  ; lea edx, [esp + 0x52]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0xeb __asm _emit 0x07  ; jmp 0x1000a659
    __asm _emit 0x66 __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5a __asm _emit 0xff __asm _emit 0xff  ; mov word ptr [esp + 0x5a], 0xffff
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; lea eax, [esp + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; cmp byte ptr [esp + 0x10], bl
    __asm _emit 0x74 __asm _emit 0x14  ; je 0x1000a681
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0xeb __asm _emit 0x04  ; jmp 0x1000a685
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; mov dword ptr [esp + 0x5c], ebx
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov cx, word ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x77 __asm _emit 0x23  ; ja 0x1000a6bd
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x88 __asm _emit 0x26  ; mov eax, dword ptr [eax + ecx*4 + 0x26]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1000a6bd
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1000a6bd
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_ddee35dcfa
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; lea ecx, [esp + 0x60]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x17c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x174]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x174
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x0000a6f0
extern "C" void asm_g_112c1b();  // unwind funclets and handler stub, after this function
extern "C" void asm_f_1fc908ae3b();
#pragma comment(linker, "/alternatename:_asm_f_1fc908ae3b=?Read@BitStream@RakNet@@QAE_NPADH@Z")
extern "C" void asm_f_38a1725427();
#pragma comment(linker, "/alternatename:_asm_f_38a1725427=?UpdateIncar@CRemotePlayer@@QAEXPBXK@Z")
extern "C" void asm_f_868a3e8915();
#pragma comment(linker, "/alternatename:_asm_f_868a3e8915=?ReadQuaternion@NativeSyncBitStream@@QAE_NAAM000@Z")
extern "C" void asm_f_b5f49b2e40();
#pragma comment(linker, "/alternatename:_asm_f_b5f49b2e40=?ReadVelocity@NativeSyncBitStream@@QAE_NAAM00@Z")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_cc40b4de1c();
#pragma comment(linker, "/alternatename:_asm_f_cc40b4de1c=??0BitStream@RakNet@@QAE@PADI_N@Z")
extern "C" void asm_f_eca8bc8aa6();
#pragma comment(linker, "/alternatename:_asm_f_eca8bc8aa6=?ReadBits@BitStream@RakNet@@QAE_NPAEH_N@Z")
extern "C" void asm_f_ee0debc7a5();
#pragma comment(linker, "/alternatename:_asm_f_ee0debc7a5=??$Read@_N@BitStream@RakNet@@QAE_NAA_N@Z")
__declspec(naked) void CNetGame::Packet_IncarSync(Packet* packet)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_112c1b + 11  ; 681b2c1110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x68 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x168
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xb4 __asm _emit 0x24 __asm _emit 0x84 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, dword ptr [esp + 0x184]
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x08  ; mov eax, dword ptr [esi + 8]
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0xe9  ; mov ebp, ecx
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x10  ; mov ecx, dword ptr [esi + 0x10]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_cc40b4de1c
    __asm _emit 0x83 __asm _emit 0xbd __asm _emit 0xcd __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05  ; cmp dword ptr [ebp + 0x3cd], 5
    __asm _emit 0x89 __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x17c], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0e  ; mov byte ptr [esp + 0xe], bl
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x53 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1000a996
    __asm _emit 0x8b __asm _emit 0x56 __asm _emit 0x10  ; mov edx, dword ptr [esi + 0x10]
    __asm _emit 0x57  ; push edi
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xf
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x24  ; lea edi, [esp + 0x24]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0x66 __asm _emit 0xab  ; stosw word ptr es:[edi], ax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ebx
    __asm _emit 0x80 __asm _emit 0x3a __asm _emit 0x28  ; cmp byte ptr [edx], 0x28
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x75 __asm _emit 0x24  ; jne 0x1000a785
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x16  ; lea eax, [esp + 0x16]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x16  ; lea edx, [esp + 0x16]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x1c  ; lea eax, [esp + 0x1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2a  ; lea edx, [esp + 0x2a]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; lea eax, [esp + 0x2c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x2e  ; lea ecx, [esp + 0x2e]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x34  ; lea eax, [esp + 0x34]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x34  ; lea ecx, [esp + 0x34]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x34  ; lea edx, [esp + 0x34]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x70  ; lea ecx, [esp + 0x70]
    __asm call asm_f_868a3e8915
    __asm _emit 0x6a __asm _emit 0x0c  ; push 0xc
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x3c  ; lea eax, [esp + 0x3c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_1fc908ae3b
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x4c  ; lea ecx, [esp + 0x4c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4c  ; lea edx, [esp + 0x4c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x4c  ; lea eax, [esp + 0x4c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_b5f49b2e40
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x18  ; lea ecx, [esp + 0x18]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; movzx edx, word ptr [esp + 0x10]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], edx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0xdb __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; fild dword ptr [esp + 0x24]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x17  ; lea eax, [esp + 0x17]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x5c  ; fstp dword ptr [esp + 0x5c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0f  ; mov cl, byte ptr [esp + 0xf]
    __asm _emit 0x8a __asm _emit 0xc1  ; mov al, cl
    __asm _emit 0x24 __asm _emit 0x0f  ; and al, 0xf
    __asm _emit 0xc0 __asm _emit 0xe9 __asm _emit 0x04  ; shr cl, 4
    __asm _emit 0xb2 __asm _emit 0x64  ; mov dl, 0x64
    __asm _emit 0x3c __asm _emit 0x0f  ; cmp al, 0xf
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a882
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x55  ; mov byte ptr [esp + 0x55], dl
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x1000a896
    __asm _emit 0x3a __asm _emit 0xc3  ; cmp al, bl
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a88c
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x55  ; mov byte ptr [esp + 0x55], bl
    __asm _emit 0xeb __asm _emit 0x0a  ; jmp 0x1000a896
    __asm _emit 0xb3 __asm _emit 0x07  ; mov bl, 7
    __asm _emit 0xf6 __asm _emit 0xeb  ; imul bl
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x55  ; mov byte ptr [esp + 0x55], al
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x80 __asm _emit 0xf9 __asm _emit 0x0f  ; cmp cl, 0xf
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a8a1
    __asm _emit 0x88 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x54  ; mov byte ptr [esp + 0x54], dl
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x1000a8b5
    __asm _emit 0x3a __asm _emit 0xcb  ; cmp cl, bl
    __asm _emit 0x75 __asm _emit 0x06  ; jne 0x1000a8ab
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x54  ; mov byte ptr [esp + 0x54], bl
    __asm _emit 0xeb __asm _emit 0x0a  ; jmp 0x1000a8b5
    __asm _emit 0x8a __asm _emit 0xc1  ; mov al, cl
    __asm _emit 0xb1 __asm _emit 0x07  ; mov cl, 7
    __asm _emit 0xf6 __asm _emit 0xe9  ; imul cl
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x54  ; mov byte ptr [esp + 0x54], al
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x15  ; lea edx, [esp + 0x15]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x19  ; mov byte ptr [esp + 0x19], bl
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8a __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x56  ; mov al, byte ptr [esp + 0x56]
    __asm _emit 0x8a __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0d  ; mov dl, byte ptr [esp + 0xd]
    __asm _emit 0x8a __asm _emit 0xc8  ; mov cl, al
    __asm _emit 0x32 __asm _emit 0xca  ; xor cl, dl
    __asm _emit 0x80 __asm _emit 0xe1 __asm _emit 0x3f  ; and cl, 0x3f
    __asm _emit 0x32 __asm _emit 0xc1  ; xor al, cl
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x0c  ; lea edx, [esp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm _emit 0x88 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5a  ; mov byte ptr [esp + 0x5a], al
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; cmp byte ptr [esp + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1000a8f9
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x57 __asm _emit 0x01  ; mov byte ptr [esp + 0x57], 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; cmp byte ptr [esp + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1000a912
    __asm _emit 0xc6 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x58 __asm _emit 0x01  ; mov byte ptr [esp + 0x58], 1
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x0c  ; lea ecx, [esp + 0xc]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; cmp byte ptr [esp + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000a938
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x63  ; lea edx, [esp + 0x63]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x0c  ; lea eax, [esp + 0xc]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x64  ; lea ecx, [esp + 0x64]
    __asm call asm_f_ee0debc7a5
    __asm _emit 0x38 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x0c  ; cmp byte ptr [esp + 0xc], bl
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x1000a95e
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x10  ; push 0x10
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x61  ; lea ecx, [esp + 0x61]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x6c  ; lea ecx, [esp + 0x6c]
    __asm call asm_f_eca8bc8aa6
    __asm _emit 0x66 __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x14  ; mov cx, word ptr [esp + 0x14]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xf9 __asm _emit 0xec __asm _emit 0x03  ; cmp cx, 0x3ec
    __asm _emit 0x8b __asm _emit 0x95 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ebp + 0x3de]
    __asm _emit 0x8b __asm _emit 0x42 __asm _emit 0x08  ; mov eax, dword ptr [edx + 8]
    __asm _emit 0x77 __asm _emit 0x23  ; ja 0x1000a996
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc9  ; movzx ecx, cx
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x88 __asm _emit 0x26  ; mov eax, dword ptr [eax + ecx*4 + 0x26]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x1000a996
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x08  ; mov eax, dword ptr [eax + 8]
    __asm _emit 0x3b __asm _emit 0xc3  ; cmp eax, ebx
    __asm _emit 0x74 __asm _emit 0x11  ; je 0x1000a996
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x18  ; mov edx, dword ptr [esp + 0x18]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x24  ; lea ecx, [esp + 0x24]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_38a1725427
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; lea ecx, [esp + 0x60]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x7c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x17c], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x174]
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x74 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x174
    __asm _emit 0xc2 __asm _emit 0x04 __asm _emit 0x00  ; ret 4
}

// 0x0000a9d0
void CNetGame::Packet_ConnectionLost(Packet* packet)
{
    (void)packet;
    if (0)
    {
        float f;
        ((NativeSyncBitStream*)0)->ReadQuaternion(f, f, f, f);
    }
    RakClientInterface* client = rakClient;
    if (client)
        client->Disconnect(0, 0);
    g_pChat->AddDebugMessage("Lost connection to the server. Reconnecting..");
    ShutdownForRestart();
    if (pools->players)
        for (DWORD i = 0; i != 1004; i++)
            if (pools->players->IsConnected((WORD)i))
                pools->players->Delete((WORD)i, 0);
    if (g_renderAudioStream)
        g_renderAudioStream->Stop(true);
    gameState = StateWaitingToConnect;
}

// 0x0000aa60
void CNetGame::Packet_ConnectionSucceeded(Packet* packet)
{
    RakNet::BitStream input((char*)packet->data, (int)packet->length, true);
    char serial[101];
    memset(serial, 0, sizeof(serial));
    BYTE packetId = 0;
    DWORD address = 0, port = 0, player = 0, challenge = 0;
    input.Read(packetId);
    input.Read(address);
    input.Read(*(WORD*)&port);
    input.Read(*(WORD*)&player);
    input.Read(challenge);
    challenge ^= 0xfde;
    if (g_pChat)
        g_pChat->AddDebugMessage("Connected. Joining the game...");
    gameState = StateAwaitingInit;
    BYTE nameLength = (BYTE)strlen(NetLocalName(pools->players));
    RakNet::BitStream output;
    output.Write((DWORD)0xfde);
    output.Write((BYTE)1);
    output.Write(nameLength);
    output.Write(NetLocalName(pools->players), nameLength);
    output.Write(challenge);
    // GTA SA virtual address: 0x00c9236c, original serial seed string.
    NetGenerateGpci(serial, (const char*)0xc9236c, 1001);
    BYTE serialLength = (BYTE)strlen(serial);
    output.Write(serialLength);
    output.Write(serial, serialLength);
    output.Write((BYTE)9);
    output.Write("0.3.DL-R1", 9);
    output.Write(challenge);
    rakClient->RPC((int*)"\x19", &output, (PacketPriority)1, (PacketReliability)8, 0, false);
}


// 0x0000af40
void CNetGame::UpdateNetwork()
{
    Packet* packet;
    while ((packet = rakClient->Receive()) != 0)
    {
        switch (OfficialUnused_00008590(packet))
        {
            case 207:
                Packet_OnfootSync(packet);
                break;
            case 200:
                Packet_IncarSync(packet);
                break;
            case 211:
                Packet_PassengerSync(packet);
                break;
            case 206:
                Packet_BulletSync(packet);
                break;
            case 203:
                Packet_AimSync(packet);
                break;
            case 210:
                Packet_TrailerSync(packet);
                break;
            case 209:
                Packet_UnoccupiedSync(packet);
                break;
            case 208:
                Packet_MarkersSync(packet);
                break;
            case 12:
                Packet_AuthKey(packet);
                break;
            case 36:
                Packet_ConnectionBanned(packet);
                break;
            case 35:
                Packet_RSAPublicKeyMismatch(packet);
                break;
            case 31:
                Packet_NoFreeIncomingConnections(packet);
                break;
            case 32:
                Packet_DisconnectionNotification(packet);
                break;
            case 33:
                Packet_ConnectionLost(packet);
                break;
            case 37:
                Packet_InvalidPassword(packet);
                break;
            case 29:
                Packet_ConnectionAttemptFailed(packet);
                break;
            case 34:
                Packet_ConnectionSucceeded(packet);
                break;
            case 38:
                OfficialUnused_00008b40((DWORD)packet);
                break;
        }
        rakClient->DeallocatePacket(packet);
    }
}

// 0x0000b290
void CNetGame::Process()
{
    ClientGetFrameElapsed();
    DWORD start = ClientIntegrityFrame(1);
    UpdateNetwork();
    CNetGameSettings* settings = this->settings;
    if (settings->holdWorldTime)
        g_pGame->SetWorldTime(settings->worldHour, settings->worldMinute);
    g_pGame->LoadAnimationsAndModels();
    if (gameState == StateConnected)
    {
        if (g_customModels && !g_customModels->GetStopFlag())
        {
            g_customModels->Process();
            ProcessCustomModelWait();
        }
        else
        {
            if (g_renderDownloadWindow && *(DWORD*)(g_renderDownloadWindow->nativeState + 0x28))
                g_renderDownloadWindow->Hide();
            ProcessPools();
        }
    }
    else
        SpawnScreen();
    if (gameState == StateWaitingToConnect)
        Connect();
    if ((int)(ClientIntegrityFrame(0) - start) < 1 && GameIntegrityMismatch(69, 1, 6, 12, 17, 2, 50) != 69)
        exit(0);
    if (g_clientIntegrityFrameMarker == 69 && GameIntegrityMismatch(77, 1, 6, 12, 17, 2, 50) != 69)
        exit(0);
}

// 0x0000b610
CNetGame::CNetGame(const char* host, int port, const char* nickname, const char* password)
{
    settings = (CNetGameSettings*)calloc(1, sizeof(CNetGameSettings));
    memset(hostName, 0, 256);
    memset(hostOrIp, 0, 256);
    memcpy(hostName, "SA-MP", 6);
    strncpy(hostOrIp, host, 257);
    serverPort = port;
    rakClient = RakNetworkFactory::GetRakClientInterface();
    InitializePools();
    pools->players->SetLocalPlayerName(nickname);
    // Native helper RVA 0x0001f1d0 sets the datagram port key to port XOR 0xCCCC.
    SocketLayer::Instance()->SetDatagramPort((unsigned short)port);
    RegisterRPCs(rakClient);
    RegisterScriptRPCs(rakClient);
    rakClient->SetPassword(password);
    for (int i = 0; i < 100; i++)
        mapIcons[i] = 0;
    g_pGame->EnableClock(false);
    g_pGame->EnableZoneDisplaying(0);
    settings->unknown01 = 0;
    settings->spawnsAvailable = 0;
    settings->nameTagLineOfSight = 1;
    settings->holdWorldTime = 1;
    settings->useCJWalk = 0;
    settings->disableEnterExits = 0;
    settings->zoneNames = 0;
    settings->instantKill = 0;
    *(DWORD*)&settings->nameTagDrawDistance = 0x42700000;
    settings->unknown22 = 1;
    settings->worldHour = 12;
    settings->worldMinute = 0;
    settings->weather = 1;
    *(DWORD*)&settings->gravity = 0x3c03126f;
    showNameTagStatus = 1;
    if (g_pConfig && g_pConfig->GetIntValue("nonametagstatus"))
        showNameTagStatus = 0;
    disableVehicleCollisions = 0;
    updateCameraTarget = 0;
    lastConnectAttempt = GetTickCount();
    gameState = StateWaitingToConnect;
    lanMode = 0;
    modelWaitActive = 0;
    if (g_pChat)
        g_pChat->AddDebugMessage("{FFFFFF}SA-MP {B9C9BF}0.3.DL-R1 {FFFFFF}Started");
}

// Out-of-line copies the original keeps (nothing calls them); transcribed (see tools: asmgen.py).
// 0x00017810
__declspec(naked) CGangZonePool* CNetGame::GetGangZonePool()
{
    __asm _emit 0x8b __asm _emit 0x81 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [ecx + 0x3de]
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x18  ; mov eax, dword ptr [eax + 0x18]
    __asm _emit 0xc3  ; ret
}
