#include "crypto.h"
#include "imports.h"

__declspec(selectany) int CryptoContext::liveObjects = 0;
__declspec(selectany) const char *CryptoContext::providerName = NULL;                 // the system's default provider
DWORD CryptoContext::providerType = 1;                          // PROV_RSA_FULL
const char *CryptoContext::containerName = "SAMP";

// 0x000655B0
CryptoContext::CryptoContext()
{
	// Open the key container, or create it (CRYPT_NEWKEYSET) when it does not exist yet.
	if (!acquireContext(&handle, containerName, providerName, providerType, 0) &&
		!acquireContext(&handle, containerName, providerName, providerType, 8))
		throw 1;
	liveObjects++;
}

// 0x00065620
CryptoContext::~CryptoContext()
{
	releaseContext(handle, 0);
	// The last object deletes the container (CRYPT_DELETEKEYSET).
	if (--liveObjects == 0)
		acquireContext(&handle, containerName, providerName, providerType, 0x10);
}

// 0x00065660
ULONG_PTR CryptoContext::getHandle()
{
	return handle;
}
