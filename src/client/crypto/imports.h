// ADVAPI32 functions resolved on first use, so that they do not show up in the import table.
#ifndef CRYPTO_IMPORTS_H
#define CRYPTO_IMPORTS_H

#include <windows.h>

BOOL __stdcall acquireContext(ULONG_PTR *context, const char *container, const char *provider, DWORD type, DWORD flags);
BOOL __stdcall releaseContext(ULONG_PTR context, DWORD flags);
BOOL __stdcall createHash(ULONG_PTR context, DWORD algorithm, ULONG_PTR key, DWORD flags, ULONG_PTR *hash);
BOOL __stdcall destroyHash(ULONG_PTR hash);
BOOL __stdcall hashData(ULONG_PTR hash, const BYTE *data, DWORD size, DWORD flags);
BOOL __stdcall destroyKey(ULONG_PTR key);
BOOL __stdcall importKey(ULONG_PTR context, const BYTE *blob, DWORD size, ULONG_PTR importingKey, DWORD flags,
	ULONG_PTR *key);
BOOL __stdcall verifySignature(ULONG_PTR hash, const BYTE *signature, DWORD size, ULONG_PTR key,
	const char *description, DWORD flags);

#endif
