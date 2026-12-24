#include "crypto.h"
#include "imports.h"

// Key length in bits.
DWORD PublicKey::generatedKeyBits = 1024;

// 0x00065360
PublicKey::PublicKey(CryptoContext *context)
{
	this->context = context;
	handle = 0;
}

// 0x00065380
void PublicKey::destroy()
{
	destroyKey(handle);
	handle = 0;
}

// 0x000653A0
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

// 0x00065420
ULONG_PTR PublicKey::getHandle()
{
	return handle;
}

// 0x00065430
PublicKey::~PublicKey()
{
	if (handle)
		destroy();
}
