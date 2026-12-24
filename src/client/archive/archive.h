// Read-only archive whose entry table and entry data are encrypted and whose content is signed.
// Entries are known by the hash of their name only.
#ifndef ARCHIVE_ARCHIVE_H
#define ARCHIVE_ARCHIVE_H

#include "../crypto/container.h"
#include "stream.h"

#pragma pack(push, 1)

// Undoes the scrambling used for 32-bit constants and for the table records: XOR, then rotate left by 13.
// This and the macros below are not functions because the DLL has no functions for them.
#define UNSCRAMBLE(value) ((((value) ^ 0xC103D3E7) << 13) | (((value) ^ 0xC103D3E7) >> 19))

// Start of the archive file. On disk the filler length varies: fillerUnits * 2 + 8 bytes.
struct ArchiveHeader
{
	BYTE filler[0xF8];                                      // +0x00
	DWORD identity;                                         // +0xF8, stored XORed with the next field
	DWORD layout;                                           // +0xFC, bits 5..12: see HEADER_END_MARKER
	DWORD fillerUnits;                                      // +0x100, not in the file

	ArchiveHeader();                                        // 0x000646D0
	DWORD getStoredSize();                                  // 0x000646E0
	BOOL isValid();                                         // 0x000646F0
	void decode();                                          // 0x00064720
	void read(ByteStream *stream);                          // 0x00064740
};                                                          // 0x104 bytes

// Table index that ends every chain of entries.
#define HEADER_END_MARKER(header) (((header).layout >> 5) & 0xFF)

// One record of the entry table. The records are linked in the order of their data in the file.
struct ArchiveEntry
{
	DWORD nameHash;                                         // +0x00
	DWORD link;                                             // +0x04, scrambled, see DECODE_LINK
};                                                          // 0x08 bytes

// A decoded link holds the index of the entry stored before this one (low byte) and the data size.
// The mask is zero when the signature did not match, which leaves garbage in both.
#define DECODE_LINK(entry, mask) (UNSCRAMBLE((entry).link) ^ ((entry).nameHash & (mask)))
#define LINK_PREVIOUS(link) ((link) & 0xFF)
#define LINK_SIZE(link) ((link) >> 8)

// Binary search tree over the table, ordered by name hash.
class EntryNode
{
public:
	EntryNode();                                            // 0x00064770
	EntryNode(ArchiveEntry *newEntry);                      // 0x00064780
	~EntryNode();                                           // 0x00065300 (deleting: 0x00064860)
	void insert(ArchiveEntry *newEntry);                    // 0x000647A0
	EntryNode *find(DWORD nameHash);                        // 0x00064830

	ArchiveEntry *entry;                                    // +0x00
	EntryNode *lower;                                       // +0x04
	EntryNode *upper;                                       // +0x08
	BYTE *data;                                             // +0x0C, decrypted content once loaded
};                                                          // 0x10 bytes

// The "index" of the base class is an opaque handle here: the address of the entry's node.
class SignedArchive : public FileContainer
{
public:
	SignedArchive();                                        // 0x00065350
	SignedArchive(DWORD tableEntries, DWORD fillerUnits);   // 0x000653A0
	virtual ~SignedArchive();                               // slot 0, 0x00065400 (deleting: 0x00065590)
	virtual bool open(const char *fileName);                // slot 1, 0x000654A0
	virtual void close();                                   // slot 2, 0x00064E10
	virtual DWORD findEntry(const char *entryName);         // slot 3, 0x00064EC0, 0xFFFFFFFF if missing
	virtual DWORD getEntrySize(DWORD handle);               // slot 4, 0x00064F20
	virtual BYTE *getEntryData(DWORD handle);               // slot 5, 0x00064F60
	virtual bool openMemory(BYTE *data, DWORD size);        // slot 6, 0x00064D30
	virtual DWORD findEntryByHash(DWORD nameHash);          // slot 7, 0x00064E40
	virtual void freeEntryData(DWORD handle);               // slot 8, 0x00065150

private:
	bool streamOpen;                                        // +0x13
	ByteStream *stream;                                     // +0x14
	bool tableLoaded;                                       // +0x18
	ArchiveHeader header;                                   // +0x19
	ArchiveEntry table[256];                                // +0x11D
	EntryNode root;                                         // +0x91D
	DWORD keyMask;                                          // +0x92D, all ones if the signature is good, else 0
	DWORD tableCount;                                       // +0x931

	DWORD hashName(const char *text);                       // 0x00064880
	void loadTable();                                       // 0x00064AD0
};                                                          // 0x935 bytes

#pragma pack(pop)

// samp.saa, opened when the DLL is loaded (dllmain.cpp).
extern SignedArchive *g_pArchive;

#endif
