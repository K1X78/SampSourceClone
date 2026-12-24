// Byte streams: an abstract base, one over a C runtime file and one over a memory block.
#ifndef ARCHIVE_STREAM_H
#define ARCHIVE_STREAM_H

#include <windows.h>
#include <stdio.h>

#pragma pack(push, 1)

class ByteStream
{
public:
	ByteStream();                                                       // 0x000643F0
	virtual ~ByteStream();                                              // slot 0, 0x00064400 (deleting: 0x00064460)
	// The "Items" variants move itemCount items of itemSize bytes; the result is in the unit of the
	// stream (bytes here, whole items for a FileStream).
	virtual DWORD readItems(void *buffer, DWORD itemSize, DWORD itemCount);         // slot 1, 0x00064410
	virtual DWORD read(void *buffer, DWORD size) = 0;                               // slot 2
	virtual DWORD writeItems(const void *buffer, DWORD itemSize, DWORD itemCount);  // slot 3, 0x00064430
	virtual DWORD write(const void *buffer, DWORD size) = 0;                        // slot 4
	virtual void seekTo(long position);                                 // slot 5, 0x00064450
	virtual void seek(long offset, int origin) = 0;                     // slot 6, origin is a SEEK_ constant
	virtual DWORD tell() = 0;                                           // slot 7
};

class FileStream : public ByteStream
{
public:
	enum Format { TEXT_FORMAT, BINARY_FORMAT };
	enum Mode { READ_MODE, UPDATE_MODE, APPEND_MODE, WRITE_MODE };

	FileStream(const char *fileName, int format, int mode);             // 0x00065170
	virtual ~FileStream();                                              // slot 0, 0x000652D0 (deleting: 0x000652B0)
	virtual DWORD readItems(void *buffer, DWORD itemSize, DWORD itemCount);         // slot 1, 0x00065220
	virtual DWORD read(void *buffer, DWORD size);                                   // slot 2, 0x00065200
	virtual DWORD writeItems(const void *buffer, DWORD itemSize, DWORD itemCount);  // slot 3, 0x00065260
	virtual DWORD write(const void *buffer, DWORD size);                            // slot 4, 0x00065240
	virtual void seek(long offset, int origin);                         // slot 6, 0x00065280
	virtual DWORD tell();                                               // slot 7, 0x000652A0
	virtual bool open(const char *fileName, int format, int mode);      // slot 8, 0x00064480
	virtual BOOL isOpen();                                              // slot 9, 0x000651D0
	virtual void close();                                               // slot 10, 0x000651E0

private:
	FILE *file;                                                         // +0x04
};                                                                      // 0x08 bytes

class MemoryStream : public ByteStream
{
public:
	// With copyData the stream works on (and later frees) its own copy, else on the caller's block.
	MemoryStream(BYTE *source, DWORD sourceSize, bool copyData);        // 0x00064530
	virtual ~MemoryStream();                                            // slot 0, 0x000646A0 (deleting: 0x00064680)
	virtual DWORD read(void *buffer, DWORD byteCount);                  // slot 2, 0x00064590
	virtual DWORD write(const void *buffer, DWORD byteCount);           // slot 4, 0x000645E0
	virtual void seek(long offset, int origin);                         // slot 6, 0x00064630
	virtual DWORD tell();                                               // slot 7, 0x00064670

private:
	BYTE *data;                                                         // +0x04
	DWORD position;                                                     // +0x08
	DWORD size;                                                         // +0x0C
	bool ownsData;                                                      // +0x10
};                                                                      // 0x11 bytes

#pragma pack(pop)

#endif
