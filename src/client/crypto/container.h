// Base class of the file containers: a table of named entries read from one file.
#ifndef CRYPTO_CONTAINER_H
#define CRYPTO_CONTAINER_H

#include <windows.h>

#pragma pack(push, 1)

// One record of the entry table, as stored in the file.
struct ContainerEntry
{
	BYTE unknown00[8];                                      // +0x00, never read here
	char name[24];                                          // +0x08
	DWORD size;                                             // +0x20
	WORD unknown24;                                         // +0x24, never read here
};

class FileContainer
{
public:
	FileContainer();                                        // 0x00060500
	virtual ~FileContainer();                               // slot 0, 0x00060690 (deleting: 0x00060780)
	virtual bool open(const char *fileName);                // slot 1, 0x000606B0
	virtual void close();                                   // slot 2, 0x00060520
	virtual DWORD findEntry(const char *entryName);         // slot 3, 0x00060580, 0xFFFFFFFF if missing
	virtual DWORD getEntrySize(DWORD index);                // slot 4, 0x000605E0
	virtual BYTE *getEntryData(DWORD index);                // slot 5, 0x00060610

protected:
	bool opened;                                            // +0x04
	DWORD entryCount;                                       // +0x05
	WORD tableKey;                                          // +0x09
	ContainerEntry *entries;                                // +0x0B
	BYTE **entryData;                                       // +0x0F, one loaded block per entry

	void decryptTable(BYTE *data, DWORD size, WORD key);    // 0x00060640
};                                                          // 0x13 bytes

#pragma pack(pop)

#endif
