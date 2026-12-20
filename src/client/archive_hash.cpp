#include <string.h>
#include "ArchiveFS.h"

// 0x00140778
DWORD g_archiveHashSeed = 0x0ccf225c;

// Bob Jenkins' lookup2 mix.
#define ARCHIVE_HASH_MIX(a, b, c)     {         a -= b; a -= c; a ^= (c >> 13);         b -= c; b -= a; b ^= (a << 8);         c -= a; c -= b; c ^= (b >> 13);         a -= b; a -= c; a ^= (c >> 12);         b -= c; b -= a; b ^= (a << 16);         c -= a; c -= b; c ^= (b >> 5);         a -= b; a -= c; a ^= (c >> 3);         b -= c; b -= a; b ^= (a << 10);         c -= a; c -= b; c ^= (b >> 15);     }

// 0x00064300
DWORD CArchiveFS::HashString(const char* name)
{
    const unsigned char* k = (const unsigned char*)name;
    DWORD length = (DWORD)strlen(name);
    DWORD a, b, c, len;
    len = length;
    a = b = ((g_archiveHashSeed ^ 0x3d3e7) << 13) | ((g_archiveHashSeed ^ 0xc107ffff) >> 19);
    c = 0x12345678;
    while (len >= 12)
    {
        a += (k[0] + ((DWORD)k[1] << 8) + ((DWORD)k[2] << 16) + ((DWORD)k[3] << 24));
        b += (k[4] + ((DWORD)k[5] << 8) + ((DWORD)k[6] << 16) + ((DWORD)k[7] << 24));
        c += (k[8] + ((DWORD)k[9] << 8) + ((DWORD)k[10] << 16) + ((DWORD)k[11] << 24));
        ARCHIVE_HASH_MIX(a, b, c);
        k += 12;
        len -= 12;
    }
    c += length;
    switch (len)
    {
    case 11: c += ((DWORD)k[10] << 24);
    case 10: c += ((DWORD)k[9] << 16);
    case 9: c += ((DWORD)k[8] << 8);
    case 8: b += ((DWORD)k[7] << 24);
    case 7: b += ((DWORD)k[6] << 16);
    case 6: b += ((DWORD)k[5] << 8);
    case 5: b += k[4];
    case 4: a += ((DWORD)k[3] << 24);
    case 3: a += ((DWORD)k[2] << 16);
    case 2: a += ((DWORD)k[1] << 8);
    case 1: a += k[0];
    }
    ARCHIVE_HASH_MIX(a, b, c);
    return c;
}
