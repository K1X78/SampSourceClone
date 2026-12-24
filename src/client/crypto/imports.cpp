#include "imports.h"

#include <string.h>

// Function names are stored XORed with this byte, the terminating zero included.
#define NAME_MASK 0x55
#define C(character) ((character) ^ NAME_MASK)

// "advapi32". Nothing reads it: resolveImport() spells the module name out instead, but the DLL contains it.
extern __declspec(selectany) const char maskedModuleName[] = { C('a'), C('d'), C('v'), C('a'), C('p'), C('i'), C('3'), C('2'), C(0) };

__declspec(selectany) FARPROC acquireContextProc;
__declspec(selectany) FARPROC releaseContextProc;
__declspec(selectany) FARPROC createHashProc;
__declspec(selectany) FARPROC destroyHashProc;
__declspec(selectany) FARPROC hashDataProc;
__declspec(selectany) FARPROC destroyKeyProc;
__declspec(selectany) FARPROC importKeyProc;
__declspec(selectany) FARPROC verifySignatureProc;

// 0x000650F0
FARPROC resolveImport(const char *maskedName)
{
	// Spelled out so that the module name never appears as a string. Neither buffer is ever freed.
	char *moduleName = new char[9];
	moduleName[0] = 'a';
	moduleName[1] = 'd';
	moduleName[2] = 'v';
	moduleName[3] = 'a';
	moduleName[4] = 'p';
	moduleName[5] = 'i';
	moduleName[6] = '3';
	moduleName[7] = '2';
	moduleName[8] = 0;

	// The masked terminator counts as a character. If no real zero follows the name, the next name is
	// decoded along with it, which is harmless.
	size_t length = strlen(maskedName);
	char *functionName = new char[length];
	for (size_t i = 0; i < length; i++)
		functionName[i] = maskedName[i] ^ NAME_MASK;

	HMODULE module = GetModuleHandleA(moduleName);
	return GetProcAddress(module, functionName);
}

// The jump keeps the caller's arguments and return address in place, so the API function returns straight to the
// caller. That cannot be written in C++, hence the assembly.
#define FORWARD(proc, name)      \
	__asm cmp proc, 0            \
	__asm jne ready              \
	__asm lea eax, name          \
	__asm push eax               \
	__asm call resolveImport     \
	__asm add esp, 4             \
	__asm mov proc, eax          \
	__asm ready:                 \
	__asm mov eax, proc          \
	__asm jmp eax

extern __declspec(selectany) const char maskedAcquireContext[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('A'), C('c'), C('q'), C('u'), C('i'), C('r'), C('e'),
	C('C'), C('o'), C('n'), C('t'), C('e'), C('x'), C('t'), C('A'), C(0)
};
// 0x00065170
__declspec(naked) BOOL __stdcall acquireContext(ULONG_PTR *context, const char *container, const char *provider,
	DWORD type, DWORD flags)
{
	FORWARD(acquireContextProc, maskedAcquireContext)
}

extern __declspec(selectany) const char maskedReleaseContext[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('R'), C('e'), C('l'), C('e'), C('a'), C('s'), C('e'),
	C('C'), C('o'), C('n'), C('t'), C('e'), C('x'), C('t'), C(0)
};
// 0x000651A0
__declspec(naked) BOOL __stdcall releaseContext(ULONG_PTR context, DWORD flags)
{
	FORWARD(releaseContextProc, maskedReleaseContext)
}

extern __declspec(selectany) const char maskedCreateHash[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('C'), C('r'), C('e'), C('a'), C('t'), C('e'), C('H'),
	C('a'), C('s'), C('h'), C(0)
};
// 0x000651D0
__declspec(naked) BOOL __stdcall createHash(ULONG_PTR context, DWORD algorithm, ULONG_PTR key, DWORD flags,
	ULONG_PTR *hash)
{
	FORWARD(createHashProc, maskedCreateHash)
}

extern __declspec(selectany) const char maskedDestroyHash[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('D'), C('e'), C('s'), C('t'), C('r'), C('o'), C('y'),
	C('H'), C('a'), C('s'), C('h'), C(0)
};
// 0x00065200
__declspec(naked) BOOL __stdcall destroyHash(ULONG_PTR hash)
{
	FORWARD(destroyHashProc, maskedDestroyHash)
}

extern __declspec(selectany) const char maskedHashData[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('H'), C('a'), C('s'), C('h'), C('D'), C('a'), C('t'),
	C('a'), C(0)
};
// 0x00065230
__declspec(naked) BOOL __stdcall hashData(ULONG_PTR hash, const BYTE *data, DWORD size, DWORD flags)
{
	FORWARD(hashDataProc, maskedHashData)
}

extern __declspec(selectany) const char maskedDestroyKey[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('D'), C('e'), C('s'), C('t'), C('r'), C('o'), C('y'),
	C('K'), C('e'), C('y'), C(0)
};
// 0x00065260
__declspec(naked) BOOL __stdcall destroyKey(ULONG_PTR key)
{
	FORWARD(destroyKeyProc, maskedDestroyKey)
}

extern __declspec(selectany) const char maskedImportKey[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('I'), C('m'), C('p'), C('o'), C('r'), C('t'), C('K'),
	C('e'), C('y'), C(0)
};
// 0x00065290
__declspec(naked) BOOL __stdcall importKey(ULONG_PTR context, const BYTE *blob, DWORD size, ULONG_PTR importingKey,
	DWORD flags, ULONG_PTR *key)
{
	FORWARD(importKeyProc, maskedImportKey)
}

extern __declspec(selectany) const char maskedVerifySignature[] = {
	C('C'), C('r'), C('y'), C('p'), C('t'), C('V'), C('e'), C('r'), C('i'), C('f'), C('y'), C('S'),
	C('i'), C('g'), C('n'), C('a'), C('t'), C('u'), C('r'), C('e'), C('A'), C(0)
};
// 0x000652C0
__declspec(naked) BOOL __stdcall verifySignature(ULONG_PTR hash, const BYTE *signature, DWORD size, ULONG_PTR key,
	const char *description, DWORD flags)
{
	FORWARD(verifySignatureProc, maskedVerifySignature)
}
