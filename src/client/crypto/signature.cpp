#include "crypto.h"
#include "imports.h"

#include <string.h>

// 0x00065440
Signature::Signature()
{
	size = 0;
	data = NULL;
}

// 0x00065450
Signature::~Signature()
{
	if (data)
		delete[] data;
}

// 0x00065460
void Signature::set(DWORD newSize, const BYTE *source)
{
	if (data)
		delete[] data;
	size = newSize;
	data = new BYTE[size];
	memcpy(data, source, size);
}

// 0x000654B0
BOOL Signature::verify(DataHash *hash, PublicKey *key)
{
	ULONG_PTR hashHandle = hash->getHandle();
	ULONG_PTR keyHandle = key->getHandle();

	// Flag 1 is CRYPT_NOHASHOID: the signature holds the bare hash, without its algorithm identifier.
	return verifySignature(hashHandle, data, size, keyHandle, NULL, 1);
}
