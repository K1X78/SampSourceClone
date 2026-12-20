#include "filechecks.h"
#include <string.h>
// 0x00063550
// 0x000635d0 scalar deleting destructor
ArchiveNameSha1::~ArchiveNameSha1() {}
// 0x00063560
void ArchiveNameSha1::Reset()
{
    lengthLow = 0;
    lengthHigh = 0;
    blockIndex = 0;
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    state[4] = 0xc3d2e1f0;
    computed = false;
    corrupted = false;
}

// 0x000635a0
inline DWORD ArchiveNameSha1::CircularShift(int bits, DWORD word)
{
    return ((word << bits) & 0xFFFFFFFF) | ((word & 0xFFFFFFFF) >> (32 - bits));
}

// 0x000635c0
ArchiveNameSha1::ArchiveNameSha1()
{
    Reset();
}

// 0x000635f0
void ArchiveNameSha1::ProcessBlock()
{
    const DWORD K[] = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
    int t;
    DWORD temp;
    DWORD W[80];
    DWORD A, B, C, D, E;

    for (t = 0; t < 16; t++)
    {
        W[t] = ((DWORD)block[t * 4]) << 24;
        W[t] |= ((DWORD)block[t * 4 + 1]) << 16;
        W[t] |= ((DWORD)block[t * 4 + 2]) << 8;
        W[t] |= ((DWORD)block[t * 4 + 3]);
    }

    for (t = 16; t < 80; t++)
        W[t] = CircularShift(1, W[t - 3] ^ W[t - 8] ^ W[t - 14] ^ W[t - 16]);

    A = state[0];
    B = state[1];
    C = state[2];
    D = state[3];
    E = state[4];

    for (t = 0; t < 20; t++)
    {
        temp = CircularShift(5, A) + ((B & C) | ((~B) & D)) + E + W[t] + K[0];
        temp &= 0xFFFFFFFF;
        E = D;
        D = C;
        C = CircularShift(30, B);
        B = A;
        A = temp;
    }

    for (t = 20; t < 40; t++)
    {
        temp = CircularShift(5, A) + (B ^ C ^ D) + E + W[t] + K[1];
        temp &= 0xFFFFFFFF;
        E = D;
        D = C;
        C = CircularShift(30, B);
        B = A;
        A = temp;
    }

    for (t = 40; t < 60; t++)
    {
        temp = CircularShift(5, A) + ((B & C) | (B & D) | (C & D)) + E + W[t] + K[2];
        temp &= 0xFFFFFFFF;
        E = D;
        D = C;
        C = CircularShift(30, B);
        B = A;
        A = temp;
    }

    for (t = 60; t < 80; t++)
    {
        temp = CircularShift(5, A) + (B ^ C ^ D) + E + W[t] + K[3];
        temp &= 0xFFFFFFFF;
        E = D;
        D = C;
        C = CircularShift(30, B);
        B = A;
        A = temp;
    }

    state[0] = (state[0] + A) & 0xFFFFFFFF;
    state[1] = (state[1] + B) & 0xFFFFFFFF;
    state[2] = (state[2] + C) & 0xFFFFFFFF;
    state[3] = (state[3] + D) & 0xFFFFFFFF;
    state[4] = (state[4] + E) & 0xFFFFFFFF;

    blockIndex = 0;
}

// 0x00063c20
void ArchiveNameSha1::Pad()
{
    if (blockIndex > 55)
    {
        block[blockIndex++] = 0x80;
        while (blockIndex < 64)
            block[blockIndex++] = 0;

        ProcessBlock();

        while (blockIndex < 56)
            block[blockIndex++] = 0;
    }
    else
    {
        block[blockIndex++] = 0x80;
        while (blockIndex < 56)
            block[blockIndex++] = 0;
    }

    block[56] = (BYTE)((lengthHigh >> 24) & 0xFF);
    block[57] = (BYTE)((lengthHigh >> 16) & 0xFF);
    block[58] = (BYTE)((lengthHigh >> 8) & 0xFF);
    block[59] = (BYTE)((lengthHigh) & 0xFF);
    block[60] = (BYTE)((lengthLow >> 24) & 0xFF);
    block[61] = (BYTE)((lengthLow >> 16) & 0xFF);
    block[62] = (BYTE)((lengthLow >> 8) & 0xFF);
    block[63] = (BYTE)((lengthLow) & 0xFF);

    ProcessBlock();
}

// 0x00063ce0
bool ArchiveNameSha1::Result(DWORD* digest)
{
    if (corrupted)
        return false;
    if (!computed)
    {
        Pad();
        computed = true;
    }
    for (int i = 0; i < 5; i++)
        digest[i] = state[i];
    return true;
}

// 0x00063d30
void ArchiveNameSha1::Input(const BYTE* data, DWORD length)
{
    if (!length)
        return;

    if (computed || corrupted)
    {
        corrupted = true;
        return;
    }

    while (length-- && !corrupted)
    {
        block[blockIndex++] = (*data & 0xFF);

        lengthLow += 8;
        lengthLow &= 0xFFFFFFFF;
        if (lengthLow == 0)
        {
            lengthHigh++;
            lengthHigh &= 0xFFFFFFFF;
            if (lengthHigh == 0)
                corrupted = true;
        }

        if (blockIndex == 64)
            ProcessBlock();

        data++;
    }
}

// 0x00063da0
void ArchiveNameSha1::Input(const char* data, DWORD length)
{
    Input((const BYTE*)data, length);
}

// 0x00063db0
void ArchiveNameSha1::Input(BYTE value)
{
    Input(&value, 1);
}

// 0x00063dc0
void ArchiveNameSha1::Input(char value)
{
    Input((const BYTE*)&value, 1);
}

// 0x00063dd0
ArchiveNameSha1& ArchiveNameSha1::operator<<(const char* text)
{
    while (*text)
    {
        Input(*text);
        ++text;
    }
    return *this;
}

// 0x00063e00
ArchiveNameSha1& ArchiveNameSha1::operator<<(const BYTE* text)
{
    while (*text)
    {
        Input(*text);
        ++text;
    }
    return *this;
}

// 0x00063e30
ArchiveNameSha1& ArchiveNameSha1::operator<<(char value)
{
    Input((const BYTE*)&value, 1);
    return *this;
}

// 0x00063e50
ArchiveNameSha1& ArchiveNameSha1::operator<<(BYTE value)
{
    Input(&value, 1);
    return *this;
}

