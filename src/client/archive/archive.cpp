#include "archive.h"
#include "../crypto/crypto.h"
#include <stdlib.h>
#include <string.h>

// The streams live in this file too: the compiler inlines the MemoryStream constructor into
// SignedArchive::openMemory, which it can only do within one source file.

// Both keys are stored XORed with this value.
static const BYTE storedKeyMask = 0xAA;

// CryptoAPI blob of the 1024-bit RSA key that signs the archives.
extern __declspec(selectany) const BYTE storedPublicKey[0x94] =
{
	0xAC, 0xA8, 0xAA, 0xAA, 0xAA, 0x8E, 0xAA, 0xAA, 0xF8, 0xF9, 0xEB, 0x9B,
	0xAA, 0xAE, 0xAA, 0xAA, 0xAB, 0xAA, 0xAB, 0xAA, 0x45, 0x7F, 0xED, 0xCD,
	0x03, 0x0A, 0x2A, 0x39, 0xF8, 0xC1, 0xCE, 0xB1, 0x9C, 0xC5, 0x86, 0x5A,
	0xA2, 0x1D, 0x0B, 0xBE, 0xE4, 0xF5, 0xF4, 0xA6, 0xE2, 0x44, 0x12, 0x06,
	0xEE, 0x4C, 0xC7, 0x4A, 0x76, 0xB9, 0xEC, 0xEC, 0x70, 0xC6, 0x22, 0x6A,
	0x3C, 0x9F, 0x30, 0x42, 0x15, 0xCB, 0x97, 0x88, 0xA9, 0x09, 0x1A, 0xA2,
	0xE2, 0x0A, 0x70, 0x5D, 0xDF, 0x71, 0x2E, 0x1E, 0xFF, 0x73, 0x13, 0xB1,
	0xE8, 0xE5, 0x93, 0x9F, 0x74, 0xF3, 0x4C, 0xE9, 0x98, 0xA4, 0x38, 0xD7,
	0x03, 0xC5, 0x88, 0x14, 0x8A, 0x59, 0x30, 0x55, 0xEB, 0x21, 0x4F, 0xDB,
	0xB5, 0xFE, 0x11, 0xEA, 0x7A, 0xBB, 0x2C, 0x94, 0x30, 0x9C, 0x7D, 0xD8,
	0x40, 0x29, 0x6D, 0x4E, 0x1E, 0x1D, 0x35, 0xBE, 0xA0, 0x5C, 0x33, 0x79,
	0xEC, 0xAC, 0x4C, 0x2D, 0x8C, 0x7C, 0x03, 0x02, 0xAA, 0x2F, 0x12, 0x33,
	0x03, 0x5E, 0xC6, 0x17
};

// Key of the entry table.
extern __declspec(selectany) const BYTE storedTableKey[16] =
{
	0xB9, 0xEA, 0x40, 0x0A, 0xA3, 0x1F, 0x01, 0x23, 0xB0, 0xEA, 0x46, 0x64,
	0x78, 0xAF, 0x50, 0x80
};

// Start value of two of the three hash words, scrambled.
static DWORD storedHashSeed = 0x0CCF225C;

static const DWORD dataBlockSize = 0x800;       // entry data is stored in whole blocks
static const DWORD verifyBufferSize = 0x2800;
static const DWORD signatureSize = 0x80;

// ---------------------------------------------------------------- ByteStream

// 0x00063E70
ByteStream::ByteStream()
{
}

// 0x00063E80
ByteStream::~ByteStream()
{
}

// 0x00063E90
DWORD ByteStream::readItems(void *buffer, DWORD itemSize, DWORD itemCount)
{
	return read(buffer, itemSize * itemCount);
}

// 0x00063EB0
DWORD ByteStream::writeItems(const void *buffer, DWORD itemSize, DWORD itemCount)
{
	return write(buffer, itemSize * itemCount);
}

// 0x00063ED0
void ByteStream::seekTo(long position)
{
	seek(position, SEEK_SET);
}

// ---------------------------------------------------------------- FileStream

// 0x00064BF0
FileStream::FileStream(const char *fileName, int format, int mode)
	: file(NULL)
{
	open(fileName, format, mode);
}

// 0x00064D50
FileStream::~FileStream()
{
	close();
}

// 0x00063F00
bool FileStream::open(const char *fileName, int format, int mode)
{
	if (file)
		close();

	char modeText[4];
	int length = 0;
	modeText[0] = modeText[1] = modeText[2] = modeText[3] = 0;

	switch (mode)
	{
	case READ_MODE:
		modeText[length++] = 'r';
		break;
	case WRITE_MODE:
		modeText[length++] = 'w';
		break;
	case UPDATE_MODE:
		modeText[length++] = 'r';
		modeText[length++] = '+';
		break;
	case APPEND_MODE:
		modeText[length++] = 'a';
		break;
	}

	switch (format)
	{
	case BINARY_FORMAT:
		modeText[length++] = 'b';
		break;
	case TEXT_FORMAT:
		modeText[length++] = 't';
		break;
	}

	file = fopen(fileName, modeText);
	if (!file)
		return false;
	return true;
}

// 0x00064C50
BOOL FileStream::isOpen()
{
	return file != NULL;
}

// 0x00064C60
void FileStream::close()
{
	if (file)
	{
		fclose(file);
		file = NULL;
	}
}

// 0x00064C80
DWORD FileStream::read(void *buffer, DWORD size)
{
	return fread(buffer, 1, size, file);
}

// 0x00064CA0
DWORD FileStream::readItems(void *buffer, DWORD itemSize, DWORD itemCount)
{
	return fread(buffer, itemSize, itemCount, file);
}

// 0x00064CC0
DWORD FileStream::write(const void *buffer, DWORD size)
{
	return fwrite(buffer, 1, size, file);
}

// 0x00064CE0
DWORD FileStream::writeItems(const void *buffer, DWORD itemSize, DWORD itemCount)
{
	return fwrite(buffer, itemSize, itemCount, file);
}

// 0x00064D00
void FileStream::seek(long offset, int origin)
{
	fseek(file, offset, origin);
}

// 0x00064D20
DWORD FileStream::tell()
{
	return ftell(file);
}

// -------------------------------------------------------------- MemoryStream

// 0x00063FB0
MemoryStream::MemoryStream(BYTE *source, DWORD sourceSize, bool copyData)
{
	ownsData = copyData;
	position = 0;
	size = sourceSize;
	if (copyData)
	{
		data = (BYTE *)malloc(sourceSize);
		memcpy(data, source, sourceSize);
	}
	else
		data = source;
}

// 0x00064120
MemoryStream::~MemoryStream()
{
	if (ownsData && data)
		free(data);
}

// 0x00064010
DWORD MemoryStream::read(void *buffer, DWORD byteCount)
{
	if (position + byteCount > size)
		byteCount = size - position;
	memcpy(buffer, data + position, byteCount);
	position += byteCount;
	return byteCount;
}

// 0x00064060
DWORD MemoryStream::write(const void *buffer, DWORD byteCount)
{
	if (position + byteCount > size)
		byteCount = size - position;
	memcpy(data + position, buffer, byteCount);
	position += byteCount;
	return byteCount;
}

// 0x000640B0
void MemoryStream::seek(long offset, int origin)
{
	switch (origin)
	{
	case SEEK_SET:
		position = offset;
		break;
	case SEEK_CUR:
		position += offset;
		break;
	case SEEK_END:
		position = size + offset;
		break;
	}

	if (position > size)
		position = size;
}

// 0x000640F0
DWORD MemoryStream::tell()
{
	return position;
}

// ------------------------------------------------------------- ArchiveHeader

// 0x00064150
ArchiveHeader::ArchiveHeader()
{
	fillerUnits = 0x78;
}

// 0x00064160
DWORD ArchiveHeader::getStoredSize()
{
	return fillerUnits * 2 + 8 + sizeof(identity) + sizeof(layout);
}

// 0x00064170
BOOL ArchiveHeader::isValid()
{
	// Bits 0..19 identify the format, bits 20..22 hold its version.
	return (identity & 0xFFFFF) == 0x83433 && (identity & 0x700000) == 0x200000;
}

// 0x000641A0
void ArchiveHeader::decode()
{
	identity ^= layout;
}

// 0x000641C0
void ArchiveHeader::read(ByteStream *stream)
{
	stream->read(filler, fillerUnits * 2 + 8);
	stream->read(&identity, sizeof(identity) + sizeof(layout));
}

// ----------------------------------------------------------------- EntryNode

// 0x000641F0
EntryNode::EntryNode()
	: entry(NULL), lower(NULL), upper(NULL), data(NULL)
{
}

// 0x00064200
EntryNode::EntryNode(ArchiveEntry *newEntry)
	: entry(newEntry), lower(NULL), upper(NULL), data(NULL)
{
}

// 0x00064D80
EntryNode::~EntryNode()
{
	delete lower;
	delete upper;
	if (data)
		delete[] data;
}

// 0x00064220
void EntryNode::insert(ArchiveEntry *newEntry)
{
	if (!entry)
	{
		entry = newEntry;
		return;
	}

	if (newEntry->nameHash < entry->nameHash)
	{
		if (lower)
			lower->insert(newEntry);
		else
			lower = new EntryNode(newEntry);
	}
	else
	{
		if (upper)
			upper->insert(newEntry);
		else
			upper = new EntryNode(newEntry);
	}
}

// 0x000642B0
EntryNode *EntryNode::find(DWORD nameHash)
{
	if (nameHash == entry->nameHash)
		return this;

	if (nameHash < entry->nameHash)
	{
		if (lower)
			return lower->find(nameHash);
	}
	else
	{
		if (upper)
			return upper->find(nameHash);
	}
	return NULL;
}

// ------------------------------------------------------------- SignedArchive

// 0x00064DD0
SignedArchive::SignedArchive()
{
	streamOpen = false;
	tableLoaded = false;
	tableCount = 256;
}

// 0x00064E20
SignedArchive::SignedArchive(DWORD tableEntries, DWORD fillerUnits)
{
	tableCount = tableEntries;
	streamOpen = false;
	tableLoaded = false;
	header.fillerUnits = fillerUnits;
}

// 0x00064E80
SignedArchive::~SignedArchive()
{
}

// 0x00064F20
bool SignedArchive::open(const char *fileName)
{
	if (streamOpen)
		close();

	stream = new FileStream(fileName, FileStream::BINARY_FORMAT, FileStream::READ_MODE);
	header.read(stream);
	header.decode();
	streamOpen = true;

	if (!header.isValid())
	{
		close();
		return false;
	}
	return true;
}

// 0x000647B0
bool SignedArchive::openMemory(BYTE *data, DWORD size)
{
	if (streamOpen)
		close();

	stream = new MemoryStream(data, size, true);
	header.read(stream);
	header.decode();
	streamOpen = true;

	if (!header.isValid())
	{
		close();
		return false;
	}
	return true;
}

// 0x00064890
void SignedArchive::close()
{
	if (streamOpen)
	{
		delete stream;
		stream = NULL;
		streamOpen = false;
		tableLoaded = false;
	}
}

// Mixing step of the name hash.
#define MIX_WORDS(first, second, hash) \
	first = (first - second - hash) ^ (hash >> 13); \
	second = (second - hash - first) ^ (first << 8); \
	hash = (hash - first - second) ^ (second >> 13); \
	first = (first - second - hash) ^ (hash >> 12); \
	second = (second - hash - first) ^ (first << 16); \
	hash = (hash - first - second) ^ (second >> 5); \
	first = (first - second - hash) ^ (hash >> 3); \
	second = (second - hash - first) ^ (first << 10); \
	hash = (hash - first - second) ^ (second >> 15)

// 0x00064300
DWORD SignedArchive::hashName(const char *text)
{
	const BYTE *bytes = (const BYTE *)text;
	DWORD length = strlen(text);
	DWORD left = length;
	DWORD first, second, hash;
	first = second = UNSCRAMBLE(storedHashSeed);
	hash = 0x12345678;

	while (left >= 12)
	{
		first += bytes[0] + ((DWORD)bytes[1] << 8) + ((DWORD)bytes[2] << 16) + ((DWORD)bytes[3] << 24);
		second += bytes[4] + ((DWORD)bytes[5] << 8) + ((DWORD)bytes[6] << 16) + ((DWORD)bytes[7] << 24);
		hash += bytes[8] + ((DWORD)bytes[9] << 8) + ((DWORD)bytes[10] << 16) + ((DWORD)bytes[11] << 24);
		MIX_WORDS(first, second, hash);
		bytes += 12;
		left -= 12;
	}

	hash += length;
	switch (left)
	{
	// Every case falls through. The low byte of hash is taken by the length.
	case 11: hash += (DWORD)bytes[10] << 24;
	case 10: hash += (DWORD)bytes[9] << 16;
	case 9: hash += (DWORD)bytes[8] << 8;
	case 8: second += (DWORD)bytes[7] << 24;
	case 7: second += (DWORD)bytes[6] << 16;
	case 6: second += (DWORD)bytes[5] << 8;
	case 5: second += bytes[4];
	case 4: first += (DWORD)bytes[3] << 24;
	case 3: first += (DWORD)bytes[2] << 16;
	case 2: first += (DWORD)bytes[1] << 8;
	case 1: first += bytes[0];
	}
	MIX_WORDS(first, second, hash);
	return hash;
}

// 0x00064550
void SignedArchive::loadTable()
{
	CryptoContext context;
	PublicKey publicKey(&context);
	DataHash contentHash(&context);
	Signature signature;
	BlockCipher cipher;

	// The signature is the last thing in the file and covers all that follows the header.
	BYTE *signatureData = new BYTE[signatureSize];
	stream->seek(-(long)signatureSize, SEEK_END);
	DWORD contentEnd = stream->tell();
	stream->read(signatureData, signatureSize);

	stream->seekTo(header.getStoredSize());
	BYTE *buffer = new BYTE[verifyBufferSize];
	DWORD position = header.getStoredSize();
	while (position < contentEnd)
	{
		DWORD bytesRead = stream->read(buffer, verifyBufferSize);
		DWORD nextPosition = position + bytesRead;
		if (nextPosition > contentEnd)
			contentHash.add(contentEnd - position, buffer);
		else
			contentHash.add(bytesRead, buffer);
		position = nextPosition;
	}
	delete[] buffer;

	publicKey.import(sizeof(storedPublicKey), storedPublicKey, storedKeyMask);
	signature.set(signatureSize, signatureData);
	BOOL genuine = signature.verify(&contentHash, &publicKey);
	delete[] signatureData;
	keyMask = (DWORD)-genuine;

	// The entry table sits right before the signature.
	stream->seekTo(contentEnd - tableCount * sizeof(ArchiveEntry));
	stream->tell();
	stream->readItems(table, sizeof(ArchiveEntry), tableCount);
	stream->tell();

	cipher.setKey(storedTableKey, storedKeyMask);
	cipher.decrypt(tableCount * sizeof(ArchiveEntry), (DWORD *)table);

	for (DWORD i = 0; i < tableCount; i++)
		root.insert(&table[i]);
	tableLoaded = true;
}

// 0x00064940
DWORD SignedArchive::findEntry(const char *entryName)
{
	if (!tableLoaded)
		loadTable();

	char lowerName[MAX_PATH];
	strcpy(lowerName, entryName);
	_strlwr(lowerName);
	DWORD nameHash = hashName(lowerName);
	return findEntryByHash(nameHash);
}

// 0x000648C0
DWORD SignedArchive::findEntryByHash(DWORD nameHash)
{
	if (!tableLoaded)
		loadTable();

	EntryNode *node = root.find(nameHash);
	if (!node)
		return 0xFFFFFFFF;

	// Unused table records link to themselves.
	ArchiveEntry entry = *node->entry;
	entry.link = DECODE_LINK(entry, keyMask);
	if (node->entry == &table[LINK_PREVIOUS(entry.link)])
		return 0xFFFFFFFF;

	return (DWORD)node;
}

// 0x000649A0
DWORD SignedArchive::getEntrySize(DWORD handle)
{
	ArchiveEntry entry = *((EntryNode *)handle)->entry;
	entry.link = DECODE_LINK(entry, keyMask);
	return LINK_SIZE(entry.link);
}

// 0x000649E0
BYTE *SignedArchive::getEntryData(DWORD handle)
{
	EntryNode *node = (EntryNode *)handle;
	BlockCipher cipher;
	ArchiveEntry entry = *node->entry;
	entry.link = DECODE_LINK(entry, keyMask);

	if (node->data)
		return node->data;

	DWORD size = LINK_SIZE(entry.link);
	DWORD storedSize = LINK_SIZE(entry.link);
	if (storedSize % dataBlockSize)
		storedSize += dataBlockSize - storedSize % dataBlockSize;
	node->data = new BYTE[storedSize];

	// The data starts after the header and all entries that come before this one.
	DWORD endMarker = HEADER_END_MARKER(header);
	DWORD offset = header.getStoredSize();
	if (LINK_PREVIOUS(entry.link) != endMarker)
	{
		ArchiveEntry current = entry;
		do
		{
			current = table[LINK_PREVIOUS(current.link)];
			current.link = DECODE_LINK(current, keyMask);
			DWORD storedSize = LINK_SIZE(current.link);
			if (storedSize % dataBlockSize)
				storedSize += dataBlockSize - storedSize % dataBlockSize;
			offset += storedSize;
		} while (LINK_PREVIOUS(current.link) != endMarker);
	}
	stream->seekTo(offset);

	// Every entry has its own key: 16 bytes of the decrypted table, picked by the name hash.
	BYTE *key = (BYTE *)table + entry.nameHash % (tableCount * sizeof(ArchiveEntry) - 16);
	cipher.setKey(key, 0);
	for (DWORD done = 0; done < size; done += dataBlockSize)
	{
		stream->read(node->data + done, dataBlockSize);
		cipher.decrypt(dataBlockSize, (DWORD *)(node->data + done));
	}
	return node->data;
}

// 0x00064BD0
void SignedArchive::freeEntryData(DWORD handle)
{
	EntryNode *node = (EntryNode *)handle;
	if (node->data)
	{
		delete[] node->data;
		node->data = NULL;
	}
}
