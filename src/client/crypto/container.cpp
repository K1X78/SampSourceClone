#include "container.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NetworkTypes.h"

#pragma pack(push, 1)

struct ContainerHeader
{
	DWORD signature;
	DWORD entryCount;
	WORD tableKey;
};

#pragma pack(pop)

static const DWORD containerSignature = 0x32414153;             // "SAA2"

// 0x00060500
FileContainer::FileContainer()
{
	opened = false;
	entryCount = 0;
	entries = NULL;
	entryData = NULL;
}

// 0x00060690
FileContainer::~FileContainer()
{
	if (opened)
		FileContainer::close();
}

// 0x00060520
void FileContainer::close()
{
	if (!opened)
		return;

	if (entries)
		free(entries);

	// Bug kept from the DLL: this frees the pointer table, not entryData[i]. It never runs, because open() leaves
	// entryCount at zero.
	for (DWORD i = 0; i < entryCount; i++)
	{
		if (entryData[i])
			free(entryData);
	}

	if (entryData)
		free(entryData);

	entryCount = 0;
	opened = false;
}

// 0x00060580
DWORD FileContainer::findEntry(const char *entryName)
{
	if (!opened)
		return 0xFFFFFFFF;

	for (DWORD i = 0; i < entryCount; i++)
	{
		if (!stricmp(entries[i].name, entryName))
			return i;
	}
	return 0xFFFFFFFF;
}

// 0x000605E0
DWORD FileContainer::getEntrySize(DWORD index)
{
	if (!opened || index == 0xFFFFFFFF || index >= entryCount)
		return 0;
	return entries[index].size;
}

// 0x00060610
BYTE *FileContainer::getEntryData(DWORD index)
{
	if (!opened || index == 0xFFFFFFFF || index >= entryCount)
		return NULL;
	return entryData[index];
}

// 0x00060640
void FileContainer::decryptTable(BYTE *data, DWORD size, WORD key)
{
	key ^= 0x92F9;
	for (DWORD i = 0; i < size; i++)
	{
		BYTE value = data[i];
		BYTE encrypted = value;
		value ^= key >> 8;
		key = (encrypted + key) * 0xD629 + 0x664A;
		data[i] = value;
	}
}

// 0x000606B0
bool FileContainer::open(const char *fileName)
{
	if (opened)
		close();

	FILE *file = fopen(fileName, "rb");
	if (file)
	{
		ContainerHeader header;
		fread(&header, 1, sizeof(header), file);
		if (header.signature != containerSignature)
		{
			fclose(file);
			return false;
		}

		entryCount = header.entryCount;
		tableKey = header.tableKey;
		entries = (ContainerEntry *)malloc(entryCount * sizeof(ContainerEntry));
		fread(entries, 1, entryCount * sizeof(ContainerEntry), file);
		decryptTable((BYTE *)entries, entryCount * sizeof(ContainerEntry), tableKey);

		// Entry data is never loaded, so the container reports itself as empty.
		entryCount = 0;
		fclose(file);
		opened = true;
	}
	return opened;
}
