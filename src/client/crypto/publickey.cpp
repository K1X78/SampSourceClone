#include "crypto.h"
#include "imports.h"

// Key length in bits.
DWORD PublicKey::generatedKeyBits = 1024;

// 0x000658E0
PublicKey::PublicKey(CryptoContext *context)
{
	this->context = context;
	handle = 0;
}

// 0x00065900
void PublicKey::destroy()
{
	destroyKey(handle);
	handle = 0;
}

// 0x00065920
void PublicKey::import(DWORD size, const BYTE *blob, BYTE mask)
{
	BYTE *plainBlob;
	if (mask)
	{
		plainBlob = new BYTE[size];
		for (DWORD i = 0; i < size; i++)
			plainBlob[i] = blob[i] ^ mask;
	}
	else
	{
		plainBlob = (BYTE *)blob;
	}

	ULONG_PTR contextHandle = context->getHandle();
	importKey(contextHandle, plainBlob, size, 0, 0, &handle);

	if (mask)
		delete[] plainBlob;
}

// 0x000659A0
ULONG_PTR PublicKey::getHandle()
{
	return handle;
}

// 0x000659B0
PublicKey::~PublicKey()
{
	if (handle)
		destroy();
}
