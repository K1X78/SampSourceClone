// Byte streams: an abstract base, one over a C runtime file and one over a memory block.
#ifndef ARCHIVE_STREAM_H
#define ARCHIVE_STREAM_H

#include <windows.h>
#include <stdio.h>

#pragma pack(push, 1)

class ByteStream
{
public:
	ByteStream();                                                       // 0x00063E70
	virtual ~ByteStream();                                              // slot 0, 0x00063E80 (deleting: 0x00063EE0)
	// The "Items" variants move itemCount items of itemSize bytes; the result is in the unit of the
	// stream (bytes here, whole items for a FileStream).
	virtual DWORD readItems(void *buffer, DWORD itemSize, DWORD itemCount);         // slot 1, 0x00063E90
	virtual DWORD read(void *buffer, DWORD size) = 0;                               // slot 2
	virtual DWORD writeItems(const void *buffer, DWORD itemSize, DWORD itemCount);  // slot 3, 0x00063EB0
	virtual DWORD write(const void *buffer, DWORD size) = 0;                        // slot 4
	virtual void seekTo(long position);                                 // slot 5, 0x00063ED0
	virtual void seek(long offset, int origin) = 0;                     // slot 6, origin is a SEEK_ constant
	virtual DWORD tell() = 0;                                           // slot 7
};

class FileStream : public ByteStream
{
public:
	enum Format { TEXT_FORMAT, BINARY_FORMAT };
	enum Mode { READ_MODE, UPDATE_MODE, APPEND_MODE, WRITE_MODE };

	FileStream(const char *fileName, int format, int mode);             // 0x00064BF0
	virtual ~FileStream();                                              // slot 0, 0x00064D50 (deleting: 0x00064D30)
	virtual DWORD readItems(void *buffer, DWORD itemSize, DWORD itemCount);         // slot 1, 0x00064CA0
	virtual DWORD read(void *buffer, DWORD size);                                   // slot 2, 0x00064C80
	virtual DWORD writeItems(const void *buffer, DWORD itemSize, DWORD itemCount);  // slot 3, 0x00064CE0
	virtual DWORD write(const void *buffer, DWORD size);                            // slot 4, 0x00064CC0
	virtual void seek(long offset, int origin);                         // slot 6, 0x00064D00
	virtual DWORD tell();                                               // slot 7, 0x00064D20
	virtual bool open(const char *fileName, int format, int mode);      // slot 8, 0x00063F00
	virtual BOOL isOpen();                                              // slot 9, 0x00064C50
	virtual void close();                                               // slot 10, 0x00064C60

private:
	FILE *file;                                                         // +0x04
};                                                                      // 0x08 bytes

class MemoryStream : public ByteStream
{
public:
	// With copyData the stream works on (and later frees) its own copy, else on the caller's block.
	MemoryStream(BYTE *source, DWORD sourceSize, bool copyData);        // 0x00063FB0
	virtual ~MemoryStream();                                            // slot 0, 0x00064120 (deleting: 0x00064100)
	virtual DWORD read(void *buffer, DWORD byteCount);                  // slot 2, 0x00064010
	virtual DWORD write(const void *buffer, DWORD byteCount);           // slot 4, 0x00064060
	virtual void seek(long offset, int origin);                         // slot 6, 0x000640B0
	virtual DWORD tell();                                               // slot 7, 0x000640F0

private:
	BYTE *data;                                                         // +0x04
	DWORD position;                                                     // +0x08
	DWORD size;                                                         // +0x0C
	bool ownsData;                                                      // +0x10
};                                                                      // 0x11 bytes

#pragma pack(pop)

#endif
