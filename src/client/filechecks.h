#ifndef SAMP_FILECHECKS_H
#define SAMP_FILECHECKS_H
#include <windows.h>
#pragma pack(push, 1)
// Compiled-reference match: Paul E. Jones SHA-1 family; exact release unknown.
// Distinct from RakNet's CSHA1. Native output consists of five host-order
// DWORDs; this is not a 20-byte big-endian SHA-1 serialization.
class ArchiveNameSha1
{
public:
    DWORD state[5], lengthLow, lengthHigh;
    BYTE block[64];
    int blockIndex;
    bool computed, corrupted;
    ArchiveNameSha1();
    virtual ~ArchiveNameSha1();
    void Reset();
    void Input(const BYTE* data, DWORD length);
    void Input(const char* data, DWORD length);
    void Input(BYTE value);
    void Input(char value);
    // String forms stop before NUL; single-byte forms also consume zero.
    ArchiveNameSha1& operator<<(const char* text);
    ArchiveNameSha1& operator<<(const BYTE* text);
    ArchiveNameSha1& operator<<(char value);
    ArchiveNameSha1& operator<<(BYTE value);
    // Native SHL/SHR mask counts modulo32, including zero/negative inputs.
    DWORD CircularShift(int bits, DWORD word);
    bool Result(DWORD* digest);
    void Pad();
    void ProcessBlock();
};
#pragma pack(pop)
typedef char ArchiveNameSha1Extent[(sizeof(ArchiveNameSha1) == 102) ? 1 : -1];
// Three independent native digest comparisons: handling.cfg, weapon.dat,
// melee.dat. Publication increments CGame's observed DWORD at offset 0x55.
extern DWORD g_archiveTrackedNameDigests[3][5];
void ArchivePublishNameDigest(const DWORD* digest);
// Leaves output zero on allocation/open failure; failed open leaks the32K buffer.
void ArchiveComputeFileDigest(const char* filename, DWORD* digest);
void ArchiveComputeNameDigest(const void* data, DWORD length, DWORD* digest);
#endif
