#include "crypto.h"
#include "imports.h"

DWORD DataHash::algorithm = 0x8004;                             // CALG_SHA1

// 0x00065870
DataHash::DataHash(CryptoContext *context)
{
	this->context = context;
	ULONG_PTR contextHandle = context->getHandle();
	createHash(contextHandle, algorithm, 0, 0, &handle);
}

// 0x000658A0
DataHash::~DataHash()
{
	destroyHash(handle);
}

// 0x000658B0
void DataHash::add(DWORD size, const BYTE *data)
{
	hashData(handle, data, size, 0);
}

// 0x000658D0
ULONG_PTR DataHash::getHandle()
{
	return handle;
}
