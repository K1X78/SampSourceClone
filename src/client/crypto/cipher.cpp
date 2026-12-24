#include "crypto.h"

#include <string.h>
#include "NetworkTypes.h"

DWORD BlockCipher::rounds = 32;
DWORD BlockCipher::delta = 0x0CCF225C;                          // scrambled until the first object is created
__declspec(selectany) DWORD BlockCipher::startSum = 0;
__declspec(selectany) int BlockCipher::constantsReady = 0;

// 0x000654E0
BlockCipher::BlockCipher()
{
	if (!constantsReady)
	{
		// Unscrambling gives 0x9E3779B9, the usual constant of this cipher.
		delta = ((delta ^ 0xC103D3E7) << 13) | ((delta ^ 0xC103D3E7) >> 19);
		startSum = delta * rounds;
		constantsReady = 1;
	}
}

// 0x00065530
BlockCipher::~BlockCipher()
{
}

// 0x00065540
void BlockCipher::setKey(const BYTE *newKey, BYTE mask)
{
	memcpy(key, newKey, sizeof(key));

	if (mask)
	{
		for (DWORD i = 0; i < sizeof(key); i++)
			((BYTE *)key)[i] ^= mask;
	}
}

// 0x00065580
void BlockCipher::decryptBlock(DWORD *left, DWORD *right)
{
	DWORD sum = startSum;
	DWORD encryptedLeft = *left;
	DWORD encryptedRight = *right;

	for (DWORD i = 0; i < rounds; i++)
	{
		*right -= (((*left << 4) ^ (*left >> 5)) + *left) ^ (sum + key[(sum >> 11) & 3]);
		sum -= delta;
		*left -= (((*right << 4) ^ (*right >> 5)) + *right) ^ (sum + key[sum & 3]);
	}

	key[0] ^= encryptedLeft;
	key[1] ^= encryptedRight;
	key[2] ^= encryptedLeft;
	key[3] ^= encryptedRight;
}

// 0x00065640
void BlockCipher::decrypt(DWORD size, DWORD *data)
{
	size /= 4;
	for (DWORD i = 0; i < size; i += 2)
		decryptBlock(&data[i], &data[i + 1]);
}
