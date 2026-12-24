#include "crypto.h"
#include "imports.h"

DWORD DataHash::algorithm = 0x8004;                             // CALG_SHA1

// 0x000652F0
DataHash::DataHash(CryptoContext *context)
{
	this->context = context;
	ULONG_PTR contextHandle = context->getHandle();
	createHash(contextHandle, algorithm, 0, 0, &handle);
}

// 0x00065320
DataHash::~DataHash()
{
	destroyHash(handle);
}

// 0x00065330
void DataHash::add(DWORD size, const BYTE *data)
{
	hashData(handle, data, size, 0);
}

// 0x00065350
ULONG_PTR DataHash::getHandle()
{
	return handle;
}
