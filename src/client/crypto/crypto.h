// Small wrappers around the Windows CryptoAPI, plus a 64-bit block cipher.
// ADVAPI32 is never imported by name: the wrappers in imports.cpp look the functions up at run time.
#ifndef CRYPTO_CRYPTO_H
#define CRYPTO_CRYPTO_H

#include <windows.h>

// Owns a CryptoAPI provider handle. All objects share one key container, which goes away with the last object.
class CryptoContext
{
public:
	CryptoContext();                                        // 0x00065030, throws int 1 on failure
	~CryptoContext();                                       // 0x000650A0
	ULONG_PTR getHandle();                                  // 0x000650E0

private:
	ULONG_PTR handle;                                       // +0x00

	static int liveObjects;
	static const char *providerName;
	static DWORD providerType;
	static const char *containerName;
};

// SHA-1 over any number of data blocks.
class DataHash
{
public:
	DataHash(CryptoContext *context);                       // 0x000652F0
	~DataHash();                                            // 0x00065320
	void add(DWORD size, const BYTE *data);                 // 0x00065330
	ULONG_PTR getHandle();                                  // 0x00065350

private:
	ULONG_PTR handle;                                       // +0x00
	CryptoContext *context;                                 // +0x04

	static DWORD algorithm;
};

// A public key loaded from a CryptoAPI key blob.
class PublicKey
{
public:
	PublicKey(CryptoContext *context);                      // 0x00065360
	~PublicKey();                                           // 0x00065430
	// Not inlined, because the destructor jumps to it in the DLL.
	__declspec(noinline) void destroy();                    // 0x00065380
	// A non-zero mask means that every byte of the blob is stored XORed with it.
	void import(DWORD size, const BYTE *blob, BYTE mask);   // 0x000653A0
	ULONG_PTR getHandle();                                  // 0x00065420

private:
	ULONG_PTR handle;                                       // +0x00
	CryptoContext *context;                                 // +0x04

	static DWORD generatedKeyBits;                         // nothing reads it, but the DLL contains it
};

// Holds a copy of a signature and checks it against a hash.
class Signature
{
public:
	Signature();                                            // 0x00065440
	~Signature();                                           // 0x00065450
	void set(DWORD newSize, const BYTE *source);            // 0x00065460
	BOOL verify(DataHash *hash, PublicKey *key);            // 0x000654B0

private:
	BYTE *data;                                             // +0x00
	DWORD size;                                             // +0x04
};

// 64-bit block cipher (XTEA rounds) whose key is mixed with every ciphertext block it has processed.
class BlockCipher
{
public:
	BlockCipher();                                          // 0x000654E0
	~BlockCipher();                                         // 0x00065530
	// A non-zero mask means that the 16 key bytes are stored XORed with it.
	void setKey(const BYTE *newKey, BYTE mask);             // 0x00065540
	void decryptBlock(DWORD *left, DWORD *right);           // 0x00065580
	void decrypt(DWORD size, DWORD *data);                  // 0x00065640, size in bytes

private:
	DWORD key[4];                                           // +0x00

	static DWORD rounds;
	static DWORD delta;
	static DWORD startSum;
	static int constantsReady;
};

#endif
