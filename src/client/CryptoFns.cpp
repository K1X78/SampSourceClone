//----------------------------------------------------------
//
//   SA:MP Multiplayer Modification For GTA:SA
//   Copyright 2004-2006 SA:MP team
//
//----------------------------------------------------------

#include "CryptoFns.h"

#ifndef ARCTOOL

#include <string.h>

// A named namespace, not an anonymous one: an anonymous namespace's symbol names carry a hash of
// the source path, which would make samp.order depend on where the repository is checked out.
namespace CryptoFnsDetail
{
// CryptoAPI export names are XOR-encoded in the original DLL.
// 0x0011bb0c
extern __declspec(selectany) const char advapiName[] = {0x34, 0x31, 0x23, 0x34, 0x25, 0x3c, 0x66, 0x67, 0x55};
// 0x0011bb18
extern __declspec(selectany) const char acquireContextName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x14, 0x36, 0x24, 0x20, 0x3c, 0x27,
                                       0x30, 0x16, 0x3a, 0x3b, 0x21, 0x30, 0x2d, 0x21, 0x14, 0x55};
// 0x0011bb30
extern __declspec(selectany) const char releaseContextName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x07, 0x30, 0x39, 0x30, 0x34, 0x26, 0x30,
                                       0x16, 0x3a, 0x3b, 0x21, 0x30, 0x2d, 0x21, 0x55};
// 0x0011bb48
extern __declspec(selectany) const char createHashName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x16, 0x27, 0x30, 0x34, 0x21, 0x30, 0x1d, 0x34, 0x26, 0x3d, 0x55};
// 0x0011bb58
extern __declspec(selectany) const char destroyHashName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x11, 0x30, 0x26, 0x21, 0x27, 0x3a, 0x2c, 0x1d, 0x34, 0x26, 0x3d, 0x55};
// 0x0011bb70
extern __declspec(selectany) const char hashDataName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x1d, 0x34, 0x26, 0x3d, 0x11, 0x34, 0x21, 0x34, 0x55};
// 0x0011bb80
extern __declspec(selectany) const char destroyKeyName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x11, 0x30, 0x26, 0x21, 0x27, 0x3a, 0x2c, 0x1e, 0x30, 0x2c, 0x55};
// 0x0011bb90
extern __declspec(selectany) const char importKeyName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x1c, 0x38, 0x25, 0x3a, 0x27, 0x21, 0x1e, 0x30, 0x2c, 0x55};
// 0x0011bba0
extern __declspec(selectany) const char verifySignatureName[] = {0x16, 0x27, 0x2c, 0x25, 0x21, 0x03, 0x30, 0x27, 0x3c, 0x33, 0x2c, 0x06,
                                        0x3c, 0x32, 0x3b, 0x34, 0x21, 0x20, 0x27, 0x30, 0x14, 0x55};

// 0x000650f0
FARPROC xCryptGetFunction(const char* name)
{
    char* module = new char[9];
    module[0] = 'a';
    module[1] = 'd';
    module[2] = 'v';
    module[3] = 'a';
    module[4] = 'p';
    module[5] = 'i';
    module[6] = '3';
    module[7] = '2';
    module[8] = 0;

    size_t length = strlen(name);
    char* decodedName = new char[length];
    for (size_t i = 0; i < length; i++)
        decodedName[i] = name[i] ^ 0x55;

    HMODULE advapi = GetModuleHandleA(module);
    return GetProcAddress(advapi, decodedName);
}

// 0x1016c388
__declspec(selectany) FARPROC acquireContextFunction;
__declspec(selectany) FARPROC releaseContextFunction;
__declspec(selectany) FARPROC createHashFunction;
__declspec(selectany) FARPROC destroyHashFunction;
__declspec(selectany) FARPROC hashDataFunction;
__declspec(selectany) FARPROC destroyKeyFunction;
__declspec(selectany) FARPROC importKeyFunction;
__declspec(selectany) FARPROC verifySignatureFunction;
}
using namespace CryptoFnsDetail;

// Resolves the export on first use, then tail-jumps to it with the caller's arguments.
#define XCRYPT_FORWARD(function, name) \
    if (!function) \
    { \
        __asm lea eax, name \
        __asm push eax \
        __asm call xCryptGetFunction \
        __asm add esp, 4 \
        __asm mov function, eax \
    } \
    __asm mov eax, function \
    __asm jmp eax

// 0x00065170
__declspec(naked) BOOL WINAPI xCryptCallAcquireContext(HCRYPTPROV* provider, LPCSTR containerName, LPCSTR providerName, DWORD providerType, DWORD flags)
{
    XCRYPT_FORWARD(acquireContextFunction, acquireContextName);
}

// 0x000651a0
__declspec(naked) BOOL WINAPI xCryptCallReleaseContext(HCRYPTPROV provider, DWORD flags)
{
    XCRYPT_FORWARD(releaseContextFunction, releaseContextName);
}

// 0x000651d0
__declspec(naked) BOOL WINAPI xCryptCallCreateHash(HCRYPTPROV provider, ALG_ID algorithm, HCRYPTKEY key, DWORD flags, HCRYPTHASH* hash)
{
    XCRYPT_FORWARD(createHashFunction, createHashName);
}

// 0x00065200
__declspec(naked) BOOL WINAPI xCryptCallDestroyHash(HCRYPTHASH hash)
{
    XCRYPT_FORWARD(destroyHashFunction, destroyHashName);
}

// 0x00065230
__declspec(naked) BOOL WINAPI xCryptCallHashData(HCRYPTHASH hash, const BYTE* data, DWORD dataLength, DWORD flags)
{
    XCRYPT_FORWARD(hashDataFunction, hashDataName);
}

// 0x00065260
__declspec(naked) BOOL WINAPI xCryptCallDestroyKey(HCRYPTKEY key)
{
    XCRYPT_FORWARD(destroyKeyFunction, destroyKeyName);
}

// 0x00065290
__declspec(naked) BOOL WINAPI xCryptCallImportKey(HCRYPTPROV provider, const BYTE* data, DWORD dataLength, HCRYPTKEY publicKey, DWORD flags, HCRYPTKEY* key)
{
    XCRYPT_FORWARD(importKeyFunction, importKeyName);
}

// 0x000652c0
__declspec(naked) BOOL WINAPI xCryptCallVerifySignature(HCRYPTHASH hash, const BYTE* signature, DWORD signatureLength, HCRYPTKEY publicKey, LPCSTR description, DWORD flags)
{
    XCRYPT_FORWARD(verifySignatureFunction, verifySignatureName);
}

#endif
