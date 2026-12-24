#include "game/patches.h"
#include "game/game.h"
#include "game/hooks.h"
#include <string.h>
#include "NetworkTypes.h"
// 0x000aa060
void GameWaitUnprotect(BYTE* address, SIZE_T size, BYTE expected)
{
    DWORD oldProtect;
    VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    if (expected != *address)
    {
        do
        {
            Sleep(1);
        }
        while (expected != *address);
        VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    }
}
// 0x000aa0b0
void UnFuck(void* address, SIZE_T size)
{
    DWORD oldProtect;
    VirtualProtect(address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
}
// 0x000aa300
BOOL GameInitializeVersionPatches()
{
    BYTE* version = (BYTE*)0x747483;
    int count = 0;
    while (*version != 0x89 && *version != 0xc8)
    {
        if (*(BYTE*)0xba6831 == 1)
            return FALSE;
        Sleep(10);
        if (++count > 6000)
            return FALSE;
    }
    if (*version == 0x89)
        g_gameVersion = 1;
    else if (*version == 0xc8)
        g_gameVersion = 2;
    DWORD oldProtect;
    if (g_gameVersion == 1)
    {
        VirtualProtect((void*)0x747483, 6, PAGE_EXECUTE_READWRITE, &oldProtect);
        *(BYTE*)0xc8d4c0 = 5;
        memset((void*)0x747483, 0x90, 6);
    }
    else if (g_gameVersion == 2)
    {
        VirtualProtect((void*)0x7474d3, 6, PAGE_EXECUTE_READWRITE, &oldProtect);
        *(BYTE*)0xc8d4c0 = 5;
        memset((void*)0x7474d3, 0x90, 6);
    }
    VirtualProtect((void*)0x866cd8, 10, PAGE_EXECUTE_READWRITE, &oldProtect);
    VirtualProtect((void*)0x866ccc, 10, PAGE_EXECUTE_READWRITE, &oldProtect);
    strcpy((char*)0x866cd8, "title");
    strcpy((char*)0x866ccc, "title");
    VirtualProtect((void*)0x745b87, 0x44, PAGE_EXECUTE_READWRITE, &oldProtect);
    memset((void*)0x745b87, 0x90, 0x44);
    VirtualProtect((void*)0x7459e1, 2, PAGE_EXECUTE_READWRITE, &oldProtect);
    memset((void*)0x7459e1, 0x90, 2);
    GameWaitUnprotect((BYTE*)0x561872, 0x1e, 0x85);
    *(BYTE*)0x561872 = 0x33;
    *(BYTE*)0x561873 = 0xc0;
    memset((void*)0x561874, 0x90, 27);
    MEMORYSTATUSEX memory;
    memory.dwLength = sizeof(memory);
    GlobalMemoryStatusEx(&memory);
    g_gamePhysicalMegabytes = (DWORD)(memory.ullTotalPhys >> 20);
    if (g_gamePhysicalMegabytes > 4000)
        g_gameStreamingBytes = 0x40000000;
    else if (g_gamePhysicalMegabytes > 2000)
        g_gameStreamingBytes = 0x20000000;
    else if (g_gamePhysicalMegabytes > 1000)
        g_gameStreamingBytes = 0x10000000;
    else if (g_gamePhysicalMegabytes > 500)
        g_gameStreamingBytes = 0x8000000;
    else
        g_gameStreamingBytes = 0x6000000;
    VirtualProtect((void*)0x5b8e6a, 4, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(DWORD*)0x5b8e6a = g_gameStreamingBytes;
    GameWaitUnprotect((BYTE*)0x4083c0, 1, 0xb8);
    *(BYTE*)0x4083c0 = 0xc3;
    VirtualProtect((void*)0x590099, 5, PAGE_EXECUTE_READWRITE, &oldProtect);
    memset((void*)0x590099, 0x90, 5);
    VirtualProtect((void*)0x53e94c, 1, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(BYTE*)0x53e94c = 2;
    VirtualProtect((void*)0x731f60, 4, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(DWORD*)0x731f60 = 20000;
    VirtualProtect((void*)0x72fad6, 4, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(DWORD*)0x72fad6 = (DWORD)GameFrameNodeNameHook;
    VirtualProtect((void*)0x6fa996, 4, PAGE_EXECUTE_READWRITE, &oldProtect);
    *(DWORD*)0x6fa996 = (DWORD)GameDataReadHook;
    return TRUE;
}
// 0x002a9278
__declspec(selectany) DWORD g_gameVehicleControlPatched;
// 0x002a927c
__declspec(selectany) DWORD g_gameManualVehicleControl;
// 0x000aa800
void GameApplyManualVehicleControlPatches()
{
    if (g_gameVehicleControlPatched)
        return;
    BOOL(WINAPI * protect)(LPVOID, SIZE_T, DWORD, PDWORD) = VirtualProtect;
    DWORD oldProtection;
    // GTA SA virtual addresses. Native leaves these pages writable.
    protect((void*)0x6e1be3, 37, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1be3, 0x90, 37);
    protect((void*)0x6e1c38, 8, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1c38, 0x90, 8);
    protect((void*)0x6e1d98, 15, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1d98, 0x90, 15);
    protect((void*)0x6e1dbc, 8, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1dbc, 0x90, 8);
    protect((void*)0x6e1ba0, 6, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1ba0, 0x90, 6);
    protect((void*)0x6e1bb1, 6, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1bb1, 0x90, 6);
    protect((void*)0x6e1bd2, 7, PAGE_EXECUTE_READWRITE, &oldProtection);
    memset((void*)0x6e1bd2, 0x90, 7);
    const BYTE branch[] = {0x8a, 0x86, 0x28, 0x04, 0, 0, 0xa8, 0x40, 0x74, 0x28};
    memcpy((void*)0x6e1be5, branch, sizeof(branch));
    g_gameVehicleControlPatched = 1;
    g_gameManualVehicleControl = 1;
}
extern BYTE g_gamePatchStreamBytes[7];
extern DWORD g_gameCount44OperandSites[7];
// 0x0018f498
__declspec(selectany) DWORD g_gameVersionAddressA;
// 0x0018f49c
__declspec(selectany) DWORD g_gameVersionAddressB;
// 0x000aaad0
void GameApplyInGamePatches()
{
    DWORD* patch;
    int remaining;

    if (g_gameVersion == 1)
    {
        g_gameVersionAddressA = 0x7ee2a0;
        g_gameVersionAddressB = 0x7ee2a9;
    }
    else
    {
        g_gameVersionAddressA = 0x7ee2e0;
        g_gameVersionAddressB = 0x7ee2e9;
    }
    GameRelocateScanList();
    GameRelocatePedModels();
    GameRelocateModelFlags();
    GameRelocateModelRecords();
    GameIncreasePoolLimits();
    UnFuck((void*)0x004df7e2, 2);
    memset((void*)0x004df7e2, 0x90, 5);
    UnFuck((void*)0x005b8fe4, 1);
    *(BYTE*)0x005b8fe4 = 0x7f;
    UnFuck((void*)0x005720a5, 5);
    memset((void*)0x005720a5, 0x90, 5);
    UnFuck((void*)0x0053c159, 5);
    memset((void*)0x0053c159, 0x90, 5);
    UnFuck((void*)0x0053c136, 5);
    memset((void*)0x0053c136, 0x90, 5);
    if (g_gameVersion == 1)
    {
        UnFuck((void*)0x00748063, 5);
        memset((void*)0x00748063, 0x90, 5);
    }
    else
    {
        UnFuck((void*)0x007480b3, 5);
        memset((void*)0x007480b3, 0x90, 5);
    }
    UnFuck((void*)0x0058fbe9, 5);
    memset((void*)0x0058fbe9, 0x90, 5);
    UnFuck((void*)0x0086d1ec, 1);
    *(BYTE*)0x0086d1ec = 0;
    UnFuck((void*)0x0053c090, 5);
    memset((void*)0x0053c090, 0x90, 5);
    UnFuck((void*)0x00440833, 8);
    memset((void*)0x00440833, 0x90, 8);
    UnFuck((void*)0x0053ea08, 10);
    memset((void*)0x0053ea08, 0x90, 10);
    UnFuck((void*)0x0071162c, 1);
    *(BYTE*)0x0071162c = 0x50;
    UnFuck((void*)0x00609c08, 0x27);
    memset((void*)0x00609c08, 0x90, 39);
    UnFuck((void*)0x0056e0fa, 0x12);
    memset((void*)0x0056e0fa, 0x90, 18);
    UnFuck((void*)0x006bc9eb, 2);
    memset((void*)0x006bc9eb, 0x90, 2);
    UnFuck((void*)0x004bc6c1, 3);
    *(BYTE*)0x004bc6c1 = 0xb0;
    *(BYTE*)0x004bc6c2 = 0;
    *(BYTE*)0x004bc6c3 = 0x90;
    UnFuck((void*)0x0044ac75, 5);
    memset((void*)0x0044ac75, 0x90, 5);
    *(BYTE*)0x0044ac75 = 0xb0;
    *(BYTE*)0x0044ac76 = 1;
    UnFuck((void*)0x005b47b0, 1);
    memset((void*)0x005b47b0, 0xc3, 1);
    UnFuck((void*)0x005e63a6, 0x13);
    memset((void*)0x005e63a6, 0x90, 19);
    UnFuck((void*)0x00621aea, 0xc);
    memset((void*)0x00621aea, 0x90, 12);
    UnFuck((void*)0x0062d331, 0xb);
    memset((void*)0x0062d331, 0x90, 11);
    UnFuck((void*)0x00741fff, 0x1b);
    memset((void*)0x00741fff, 0x90, 27);
    UnFuck((void*)0x00704e8a, 5);
    memset((void*)0x00704e8a, 0x90, 5);
    UnFuck((void*)0x004090a0, 1);
    *(BYTE*)0x004090a0 = 0xc3;
    UnFuck((void*)0x00441482, 5);
    memset((void*)0x00441482, 0x90, 5);
    UnFuck((void*)0x00588be0, 1);
    *(BYTE*)0x00588be0 = 0xc3;
    UnFuck((void*)0x0053c06a, 5);
    memset((void*)0x0053c06a, 0x90, 5);
    UnFuck((void*)0x00434272, 5);
    memset((void*)0x00434272, 0x90, 5);
    UnFuck((void*)0x60d64d, 2);
    *(BYTE*)0x0060d64e = 0x84;
    UnFuck((void*)0x00542485, 0xb);
    memset((void*)0x00542485, 0x90, 11);
    UnFuck((void*)0x00612710, 3);
    *(BYTE*)0x00612710 = 0x33;
    *(BYTE*)0x00612711 = 0xc0;
    *(BYTE*)0x00612712 = 0xc3;
    UnFuck((void*)0x00613ba7, 5);
    memset((void*)0x00613ba7, 0x90, 5);
    UnFuck((void*)0x00609a4e, 6);
    memset((void*)0x00609a4e, 0x90, 6);
    UnFuck((void*)0x006f8cf8, 0xc);
    memset((void*)0x006f8cf8, 0x90, 5);
    memcpy((void*)0x6f8cfd, g_gamePatchStreamBytes, 7);
    UnFuck((void*)0x0053c1c1, 5);
    memset((void*)0x0053c1c1, 0x90, 5);
    UnFuck((void*)0x00540040, 10);
    memset((void*)0x00540040, 0x90, 6);
    *(BYTE*)0x00540046 = 0x85;
    *(BYTE*)0x00540047 = 0xc9;
    *(BYTE*)0x00540048 = 0x74;
    UnFuck((void*)0x0056e5ad, 5);
    memset((void*)0x0056e5ad, 0x90, 5);
    UnFuck((void*)0x00541df5, 5);
    UnFuck((void*)0x00609cb4, 5);
    memset((void*)0x00609cb4, 0x90, 5);
    UnFuck((void*)0x0060f2c4, 0x19);
    memset((void*)0x0060f2c4, 0x90, 25);
    UnFuck((void*)0x006b18f1, 5);
    memset((void*)0x006b18f1, 0x90, 5);
    UnFuck((void*)0x006b9298, 5);
    memset((void*)0x006b9298, 0x90, 5);
    UnFuck((void*)0x006f1793, 5);
    memset((void*)0x006f1793, 0x90, 5);
    UnFuck((void*)0x006f86b6, 5);
    memset((void*)0x006f86b6, 0x90, 5);
    UnFuck((void*)0x0047c477, 1);
    *(BYTE*)0x0047c477 = 0xeb;
    UnFuck((void*)0x0053a984, 2);
    *(BYTE*)0x0053a984 = 0xeb;
    *(BYTE*)0x0053a985 = 0x77;
    UnFuck((void*)0x0060f289, 8);
    memset((void*)0x0060f289, 0x90, 8);
    UnFuck((void*)0x0060f29d, 0x13);
    memset((void*)0x0060f29d, 0x90, 19);
    UnFuck((void*)0x0058db5f, 9);
    *(BYTE*)0x0058db5f = 0xbd;
    *(BYTE*)0x0058db60 = 0;
    *(BYTE*)0x0058db61 = 0;
    *(BYTE*)0x0058db62 = 0;
    *(BYTE*)0x0058db63 = 0;
    *(BYTE*)0x0058db64 = 0x90;
    *(BYTE*)0x0058db65 = 0x90;
    *(BYTE*)0x0058db66 = 0x90;
    *(BYTE*)0x0058db67 = 0x90;
    UnFuck((void*)0x00575b0e, 5);
    memset((void*)0x00575b0e, 0x90, 5);
    UnFuck((void*)0x0063adc8, 6);
    memset((void*)0x0063adc8, 0x90, 6);
    UnFuck((void*)0x0058fc2e, 0x1e);
    memset((void*)0x0058fc2e, 0x90, 30);
    UnFuck((void*)0x005e1e70, 2);
    *(BYTE*)0x005e1e70 = 0x33;
    *(BYTE*)0x005e1e71 = 0xc0;
    UnFuck((void*)0x006a8500, 0x77);
    memset((void*)0x006a8500, 0xc3, 119);
    UnFuck((void*)0x00593d7c, 5);
    memset((void*)0x00593d7c, 0x90, 5);
    if (g_gameVersion == 1)
    {
        UnFuck((void*)0x007469af, 2);
        *(BYTE*)0x007469af = 0x33;
        *(BYTE*)0x007469b0 = 0xc0;
    }
    else
    {
        UnFuck((void*)0x007469ff, 2);
        *(BYTE*)0x007469ff = 0x33;
        *(BYTE*)0x00746a00 = 0xc0;
    }
    UnFuck((void*)0x0061e0c2, 4);
    *(DWORD*)0x0061e0c2 = (DWORD)&g_gameTimeScaleFactor;
    UnFuck((void*)0x00454cc9, 4);
    *(DWORD*)0x00454cc9 = (DWORD)&g_gameExtendedRange;
    UnFuck((void*)0x005952a6, 5);
    memset((void*)0x005952a6, 0x90, 5);
    UnFuck((void*)0x006884c4, 6);
    UnFuck((void*)0x00688200, 6);
    memset((void*)0x006884c4, 0x90, 6);
    memset((void*)0x00688200, 0x90, 6);
    UnFuck((void*)0x00570535, 0xf);
    memset((void*)0x00570535, 0x90, 15);
    UnFuck((void*)0x005e7847, 0x11);
    memset((void*)0x005e7847, 0x90, 17);
    UnFuck((void*)0x00570546, 0xaf);
    memset((void*)0x00570546, 0x90, 175);
    UnFuck((void*)0x006d1874, 0x18);
    *(DWORD*)0x006d1874 = 0x6d17d5;
    *(DWORD*)0x006d1878 = 0x6d17d5;
    *(DWORD*)0x006d187c = 0x6d17d5;
    *(DWORD*)0x006d1880 = 0x6d17d5;
    *(DWORD*)0x006d1884 = 0x6d17d5;
    *(DWORD*)0x006d1888 = 0x6d17d5;
    UnFuck((void*)0x0064db49, 9);
    memset((void*)0x0064db49, 0x90, 9);
    UnFuck((void*)0x0064bc9f, 9);
    memset((void*)0x0064bc9f, 0x90, 9);
    UnFuck((void*)0x0064b872, 9);
    memset((void*)0x0064b872, 0x90, 9);
    UnFuck((void*)0x005e7d62, 5);
    *(BYTE*)0x005e7d62 = 0x5e;
    *(BYTE*)0x005e7d63 = 0x5d;
    *(BYTE*)0x005e7d64 = 0xc2;
    *(BYTE*)0x005e7d65 = 0x1c;
    *(BYTE*)0x005e7d66 = 0;
    UnFuck((void*)0x006348f6, 4);
    *(DWORD*)0x006348f6 = 0xffffffff;
    UnFuck((void*)0x00634de2, 4);
    *(DWORD*)0x00634de2 = 0xffffffff;
    UnFuck((void*)0x71a220, 0x400);
    *(BYTE*)0x0071a223 = 3;
    *(BYTE*)0x0071a5d5 = 3;
    *(BYTE*)0x0071a247 = 3;
    *(BYTE*)0x0071a282 = 3;
    *(BYTE*)0x0071a26a = 3;
    *(BYTE*)0x0071a2e5 = 3;
    *(BYTE*)0x0071a3ac = 3;
    *(BYTE*)0x0071a4b9 = 3;
    *(BYTE*)0x0071a53c = 3;
    *(BYTE*)0x0071a37f = 3;
    *(BYTE*)0x0071a518 = 3;
    *(BYTE*)0x0071a525 = 3;
    *(BYTE*)0x0071a54b = 3;
    *(BYTE*)0x0071a5b6 = 3;
    *(BYTE*)0x0071a3bb = 3;
    UnFuck((void*)0x007361b2, 4);
    *(DWORD*)0x007361b2 = (DWORD)&g_gameBulletBoundMin;
    UnFuck((void*)0x007361cb, 4);
    *(DWORD*)0x007361cb = (DWORD)&g_gameBulletBoundMax;
    UnFuck((void*)0x007361e0, 4);
    *(DWORD*)0x007361e0 = (DWORD)&g_gameBulletBoundMin;
    UnFuck((void*)0x007361f5, 4);
    *(DWORD*)0x007361f5 = (DWORD)&g_gameBulletBoundMax;
    UnFuck((void*)0x00524582, 5);
    memset((void*)0x00524582, 0x90, 5);
    UnFuck((void*)0x00712025, 1);
    *(BYTE*)0x00712025 = 1;
    UnFuck((void*)0x858b90, 4);
    UnFuck((void*)0x0053bf28, 5);
    memset((void*)0x0053bf28, 0x90, 5);
    UnFuck((void*)0x00859520, 8);
    UnFuck((void*)0x00c17044, 8);
    UnFuck((void*)0x004c3a5b, 10);
    memset((void*)0x004c3a5b, 0x90, 10);
    UnFuck((void*)0x0047bf54, 4);
    GameInstallEventOpcodes();
    return;
}
#include "game/limit_values.inc"
// 0x001e04b0
__declspec(selectany) DWORD g_gameScanList[40000];
// 0x002075b0
__declspec(selectany) GamePedModelRecord g_gamePedModels[319];
// 0x0020ca70
__declspec(selectany) GameModelRecord32 g_gameModelRecords[20000];
// 0x002a8e70
__declspec(selectany) BYTE g_gameModelFlags[1024];
// 0x000aa6a0
void GameRelocateScanList()
{
    DWORD old;
    memset(g_gameScanList, 0, sizeof(g_gameScanList));
    for (int i = 0; i != 14; i++)
    {
        if (g_gameVersion == 1)
        {
            VirtualProtect((void*)g_gameScanDirectUSA[i], 4, PAGE_EXECUTE_READWRITE, &old);
            *(DWORD*)g_gameScanDirectUSA[i] = (DWORD)g_gameScanList;
        }
        else if (g_gameVersion == 2)
        {
            VirtualProtect((void*)g_gameScanDirectEU[i], 4, PAGE_EXECUTE_READWRITE, &old);
            *(DWORD*)g_gameScanDirectEU[i] = (DWORD)g_gameScanList;
        }
    }
    for (int j = 0; j != 56; j++)
    {
        if (g_gameVersion == 1)
        {
            VirtualProtect((void*)g_gameScanOperandUSA[j], 8, PAGE_EXECUTE_READWRITE, &old);
            *(DWORD*)(g_gameScanOperandUSA[j] + 3) = (DWORD)g_gameScanList;
        }
        else if (g_gameVersion == 2)
        {
            VirtualProtect((void*)g_gameScanOperandEU[j], 8, PAGE_EXECUTE_READWRITE, &old);
            *(DWORD*)(g_gameScanOperandEU[j] + 3) = (DWORD)g_gameScanList;
        }
    }
    for (int k = 0; k != 11; k++)
    {
        VirtualProtect((void*)g_gameScanSecondSites[k], 8, PAGE_EXECUTE_READWRITE, &old);
        *(DWORD*)(g_gameScanSecondSites[k] + 3) = (DWORD)(g_gameScanList + 1);
    }
    // In the native DLL the ped store begins exactly one-past the 40000-DWORD scan list.
    // These four operands terminate scan traversal; they do not reference ped records.
    for (int p = 0; p != 4; p++)
    {
        VirtualProtect((void*)g_gamePedReferenceSites[p], 4, PAGE_EXECUTE_READWRITE, &old);
        *(DWORD*)g_gamePedReferenceSites[p] = (DWORD)(g_gameScanList + 40000);
    }
    VirtualProtect((void*)0x564dc7, 4, PAGE_EXECUTE_READWRITE, &old);
    *(DWORD*)0x564dc7 = (DWORD)((BYTE*)g_gameScanList + 0x1c200);
    VirtualProtect((void*)0x40936a, 4, PAGE_EXECUTE_READWRITE, &old);
    *(DWORD*)0x40936a = (DWORD)(g_gameScanList + 1);
    memset((void*)0xb7d0b8, 0, 0x1c200);
}
// 0x000aa5e0
void GameRelocatePedModels()
{
    for (int i = 0; i != 319; i++)
    {
        g_gamePedModels[i].vtable = 0x85bdc0;
        memset(g_gamePedModels[i].data, 0, 64);
    }
    UnFuck((void*)0x4c67ad, 4);
    *(DWORD*)0x4c67ad = (DWORD)g_gamePedModels;
}
// 0x000aa630
void GameRelocateModelRecords()
{
    for (int i = 0; i != 20000; i++)
    {
        g_gameModelRecords[i].vtable = 0x85bbf0;
        memset(g_gameModelRecords[i].data, 0, 28);
    }
    for (int j = 0; j != 14; j++)
    {
        UnFuck((void*)g_gameModelReferenceSites[j], 4);
        *(DWORD*)g_gameModelReferenceSites[j] = (DWORD)g_gameModelRecords;
    }
}
// 0x000aa980
void GameRelocateModelFlags()
{
    memcpy(g_gameModelFlags, g_gameDefaultModelFlags, 1024);
    UnFuck((void*)0x44b1c1, 4);
    *(DWORD*)0x44b1c1 = (DWORD)g_gameModelFlags;
    UnFuck((void*)0x4c8390, 4);
    *(DWORD*)0x4c8390 = (DWORD)g_gameModelFlags;
    UnFuck((void*)0x4c8399, 4);
    *(DWORD*)0x4c8399 = (DWORD)(g_gameModelFlags + 1);
    UnFuck((void*)0x4c83a3, 4);
    *(DWORD*)0x4c83a3 = (DWORD)(g_gameModelFlags + 2);
    UnFuck((void*)0x5817cc, 4);
    *(DWORD*)0x5817cc = (DWORD)g_gameModelFlags;
    UnFuck((void*)0x582176, 4);
    *(DWORD*)0x582176 = (DWORD)g_gameModelFlags;
    UnFuck((void*)0x6a6ffa, 4);
    *(DWORD*)0x6a6ffa = (DWORD)g_gameModelFlags;
}
// 0x000aa180
void GameIncreasePoolLimits()
{
    GameWaitUnprotect((BYTE*)0x551024, 7, 0x68);
    memcpy((void*)0x551024, g_gamePoolPatchOne, 7);
    UnFuck((void*)0x55105f, 4);
    *(DWORD*)0x55105f = 20000;
    UnFuck((void*)0x5510cf, 4);
    *(DWORD*)0x5510cf = 16000;
    UnFuck((void*)0x550f46, 4);
    *(DWORD*)0x550f46 = 300000;
    UnFuck((void*)0x550f82, 4);
    *(DWORD*)0x550f82 = 210000;
    UnFuck((void*)0x550fba, 4);
    *(DWORD*)0x550fba = 50000;
    UnFuck((void*)0x551097, 4);
    *(DWORD*)0x551097 = 0xc1c;
    UnFuck((void*)0x550ff2, 1);
    *(BYTE*)0x550ff2 = 0xf0;
    UnFuck((void*)0x551283, 1);
    *(BYTE*)0x551283 = 0xf0;
    UnFuck((void*)0x551140, 1);
    *(BYTE*)0x551140 = 5;
    UnFuck((void*)0x551178, 1);
    *(BYTE*)0x551178 = 1;
    UnFuck((void*)0x54f3a1, 4);
    *(DWORD*)0x54f3a1 = 20000;
    UnFuck((void*)0x551106, 5);
    memcpy((void*)0x551106, g_gamePoolPatchTwo, 5);
}
#include <stdlib.h>
// Writes over game code or data, whatever its page protection. Failures are ignored.
// 0x000A9D10
void GameWriteCode(DWORD address, const void *data, int size)
{
    DWORD protection[2];                                        // the original one, then the one we set (unused)

    VirtualProtect((void *)address, size, PAGE_EXECUTE_READWRITE, &protection[0]);
    memcpy((void *)address, data, size);
    VirtualProtect((void *)address, size, protection[0], &protection[1]);
}

// A macro on purpose: an inline helper would leave a standalone copy, which the DLL does not have.
#define STORE_BYTES(target, value) \
    (target)[0] = LOBYTE(((WORD *)&(value))[0]); \
    (target)[1] = HIBYTE(((WORD *)&(value))[0]); \
    (target)[2] = LOBYTE(((WORD *)&(value))[1]); \
    (target)[3] = HIBYTE(((WORD *)&(value))[1])

// Moves the IPL table to a new block of the given size.
// 0x000A9D60
void GameRelocateIplTable(int tableSize, int gameVersion)
{
    BYTE address[4];
    BYTE *table = (BYTE *)malloc(tableSize + 4);
    if (table)
    {
        memset(table, 0, tableSize + 4);
        STORE_BYTES(address, table);
        if (gameVersion == 1)
        {
            GameWriteCode(0x1569777, address, 4);
            GameWriteCode(0x15649FA, address, 4);
            GameWriteCode(0x1561160, address, 4);
        }
        else
        {
            GameWriteCode(0x1569717, address, 4);
            GameWriteCode(0x156495A, address, 4);
            GameWriteCode(0x156115C, address, 4);
        }
        GameWriteCode(0x40619B, address, 4);
        GameWriteCode(0x405C3D, address, 4);
    }
}

// Moves the timed object records to a new block with room for recordCount of them.
// 0x000A9E70
void GameRelocateTimedObjects(int recordCount)
{
    DWORD table = (DWORD)malloc(0x24 * (DWORD)recordCount + 4);
    if (table)
    {
        memset((void *)table, 0, 0x24 * (DWORD)recordCount + 4);
        // Every 36-byte record starts out empty: the low bytes of its vtable address, and -1 for its two indices.
        for (DWORD record = table + 4; record < table + 4 + 0x24 * (DWORD)recordCount; record += 0x24)
        {
            *(BYTE *)record = 0xB0;
            *(BYTE *)(record + 1) = 0xBC;
            *(BYTE *)(record + 2) = 0x85;
            *(BYTE *)(record + 10) = 0xFF;
            *(BYTE *)(record + 11) = 0xFF;
            *(BYTE *)(record + 34) = 0xFF;
            *(BYTE *)(record + 35) = 0xFF;
        }
        char *bytes = (char *)&table;
        BYTE address[] = { bytes[0], bytes[1], bytes[2], bytes[3] };
        GameWriteCode(0x4C66B1, address, sizeof(address));
        GameWriteCode(0x4C66C2, address, sizeof(address));
        GameWriteCode(0x84BC51, address, sizeof(address));
        GameWriteCode(0x856261, address, sizeof(address));
        GameWriteCode(0x4C683B, address, sizeof(address));

        // The records themselves start after the 4-byte count.
        table += 4;
        bytes = (char *)&table;
        for (int i = 0; i < 4; i++)
            address[i] = bytes[i];
        GameWriteCode(0x4C6464, address, sizeof(address));
        GameWriteCode(0x4C66BD, address, sizeof(address));

        bytes = (char *)&recordCount;
        BYTE pushCount[] = { 0x68, bytes[0], bytes[1], bytes[2], bytes[3] };
        GameWriteCode(0x4C58A5, pushCount, sizeof(pushCount));
    }
}
// 0x000aa0d0
void GamePatchCount44(DWORD count)
{
    UnFuck((void*)0x411458, 4);
    *(DWORD*)0x411458 = count;
    for (int index = 0; index != 7; ++index)
    {
        UnFuck((void*)(g_gameCount44OperandSites[index] + 2), 4);
        // Original reloads the mutable table entry after VirtualProtect.
        *(DWORD*)(g_gameCount44OperandSites[index] + 2) = count * 44;
    }
}
// 0x000aa130
void GameSetFontPatchBytes3()
{
    // GTA SA virtual addresses; native does not call VirtualProtect here.
    *(BYTE*)0x71a223 = 3;
    *(BYTE*)0x71a5d5 = 3;
    *(BYTE*)0x71a247 = 3;
    *(BYTE*)0x71a282 = 3;
    *(BYTE*)0x71a26a = 3;
    *(BYTE*)0x71a2e5 = 3;
    *(BYTE*)0x71a3ac = 3;
    *(BYTE*)0x71a4b9 = 3;
    *(BYTE*)0x71a53c = 3;
    *(BYTE*)0x71a37f = 3;
    *(BYTE*)0x71a518 = 3;
    *(BYTE*)0x71a525 = 3;
    *(BYTE*)0x71a54b = 3;
    *(BYTE*)0x71a5b6 = 3;
    *(BYTE*)0x71a3bb = 3;
}
// 0x000aaa50
void GameApplyDebugInitializationPatches()
{
    BOOL(WINAPI * protect)(LPVOID, SIZE_T, DWORD, PDWORD) = VirtualProtect;
    DWORD ignoredProtection;
    protect((void*)0x704e8a, 5, PAGE_EXECUTE_READWRITE, &ignoredProtection);
    memset((void*)0x00704e8a, 0x90, 5);
    protect((void*)0x609a4e, 6, PAGE_EXECUTE_READWRITE, &ignoredProtection);
    memset((void*)0x00609a4e, 0x90, 6);
    GamePrepareHooks();
    GameRelocateScanList();
    GameRelocatePedModels();
    GameRelocateModelFlags();
    GameRelocateModelRecords();
    GameIncreasePoolLimits();
    protect((void*)0x47bf54, 4, PAGE_EXECUTE_READWRITE, &ignoredProtection);
    GameInstallEventOpcodes();
}


