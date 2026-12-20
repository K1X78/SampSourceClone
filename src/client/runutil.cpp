// Utility procedures derived from the supplied SA-MP 0.2x reference.
// Original copyright (c) 2005 Kye Bitossi.
// Recovered against 0.3.DL-R1 instructions; verification scope is recorded in analysis.

#include "NetworkTypes.h"
void Util_UrlUnencode(char* enc);
char Util_toupper(char c);
char* Util_stristr(const char* String, const char* Pattern);
void Util_strupr(char* text);
int Util_wildcmp(char* wild, char* string);
int Util_strnicmp(const char* first, const char* second, size_t count);
char* Util_strrev(char* str);
char* Util_itoa(int v, char* s, int r);
void Util_Base64Encode(char* cpInput, char* cpOutput);
void K_EncodeString(char* szInput, char* szOutput);
char* K_DecodeString(unsigned char* szInput);
unsigned long Util_RefreshD3D9ModuleInfo();
bool Util_IsDecimal(const char* text);
void Util_SanitizeAscii(char* text);
int ChatPrepareMessage(char* text, int maximumLength);
// 0x00118230
extern __declspec(selectany) const char g_base64Alphabet[66] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";
// 0x0013c4b4
extern __declspec(selectany) const char* g_base64Encoding = g_base64Alphabet;
// Explicit ANSI x86 Toolhelp layout, independent of production UNICODE defines.
// Observed native entry size548, module-name offset32 and base/size offsets20/24.
struct NativeModuleEntry32A
{
    DWORD size, moduleId, processId, globalReferences, processReferences;
    DWORD baseAddress, baseSize, moduleHandle;
    char moduleName[256];
    char executablePath[260];
};
// 0x0018dc3c
__declspec(selectany) unsigned long g_clientD3D9BaseEncoded;
// 0x0018dc40
__declspec(selectany) unsigned long g_clientD3D9ImageSize;

// 0x000171a0

__declspec(naked) int FormatChatBubbleText(char* text, int width, int tolerance)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x0c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x20c
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8b __asm _emit 0x9c __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ebx, dword ptr [esp + 0x214]
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x8b __asm _emit 0xc3  ; mov eax, ebx
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8d __asm _emit 0x50 __asm _emit 0x01  ; lea edx, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x100171b6
    __asm _emit 0x8b __asm _emit 0xac __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ebp, dword ptr [esp + 0x224]
    __asm _emit 0x2b __asm _emit 0xc2  ; sub eax, edx
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], eax
    __asm _emit 0x33 __asm _emit 0xd2  ; xor edx, edx
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0xb9 __asm _emit 0x80 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0x80
    __asm _emit 0x8d __asm _emit 0x7c __asm _emit 0x24 __asm _emit 0x18  ; lea edi, [esp + 0x18]
    __asm _emit 0xf3 __asm _emit 0xab  ; rep stosd dword ptr es:[edi], eax
    __asm _emit 0xaa  ; stosb byte ptr es:[edi], al
    __asm _emit 0x8b __asm _emit 0xc3  ; mov eax, ebx
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x14], 1
    __asm _emit 0x8d __asm _emit 0x70 __asm _emit 0x01  ; lea esi, [eax + 1]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x100171e7
    __asm _emit 0x2b __asm _emit 0xc6  ; sub eax, esi
    __asm _emit 0x3d __asm _emit 0x00 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x200
    __asm _emit 0x76 __asm _emit 0x0e  ; jbe 0x10017205
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x83 __asm _emit 0xc8 __asm _emit 0xff  ; or eax, 0xffffffff
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x0c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x20c
    __asm _emit 0xc3  ; ret 
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x224]
    __asm _emit 0x39 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; cmp dword ptr [esp + 0x10], ecx
    __asm _emit 0x0f __asm _emit 0x8e __asm _emit 0xb8 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jle 0x100172ce
    __asm _emit 0x8d __asm _emit 0x34 __asm _emit 0x0b  ; lea esi, [ebx + ecx]
    __asm _emit 0x80 __asm _emit 0x3c __asm _emit 0x16 __asm _emit 0x20  ; cmp byte ptr [esi + edx], 0x20
    __asm _emit 0x8b __asm _emit 0xc1  ; mov eax, ecx
    __asm _emit 0x74 __asm _emit 0x0e  ; je 0x1001722f
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x1001722f
    __asm _emit 0x48  ; dec eax
    __asm _emit 0x8d __asm _emit 0x34 __asm _emit 0x02  ; lea esi, [edx + eax]
    __asm _emit 0x80 __asm _emit 0x3c __asm _emit 0x1e __asm _emit 0x20  ; cmp byte ptr [esi + ebx], 0x20
    __asm _emit 0x75 __asm _emit 0xf2  ; jne 0x10017221
    __asm _emit 0x8b __asm _emit 0xbc __asm _emit 0x24 __asm _emit 0x28 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov edi, dword ptr [esp + 0x228]
    __asm _emit 0x8b __asm _emit 0xf5  ; mov esi, ebp
    __asm _emit 0x2b __asm _emit 0xf2  ; sub esi, edx
    __asm _emit 0x2b __asm _emit 0xf0  ; sub esi, eax
    __asm _emit 0x3b __asm _emit 0xf7  ; cmp esi, edi
    __asm _emit 0x7e __asm _emit 0x66  ; jle 0x100172a6
    __asm _emit 0x8d __asm _emit 0x14 __asm _emit 0x2b  ; lea edx, [ebx + ebp]
    __asm _emit 0x8d __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x18  ; lea esi, [esp + 0x18]
    __asm _emit 0x8b __asm _emit 0xc2  ; mov eax, edx
    __asm _emit 0x2b __asm _emit 0xf2  ; sub esi, edx
    __asm _emit 0xeb __asm _emit 0x03  ; jmp 0x10017250
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x8a __asm _emit 0x08  ; mov cl, byte ptr [eax]
    __asm _emit 0x88 __asm _emit 0x0c __asm _emit 0x06  ; mov byte ptr [esi + eax], cl
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf6  ; jne 0x10017250
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; lea eax, [esp + 0x18]
    __asm _emit 0x88 __asm _emit 0x4c __asm _emit 0x2b __asm _emit 0x01  ; mov byte ptr [ebx + ebp + 1], cl
    __asm _emit 0xc6 __asm _emit 0x02 __asm _emit 0x0a  ; mov byte ptr [edx], 0xa
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8a __asm _emit 0x10  ; mov dl, byte ptr [eax]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x84 __asm _emit 0xd2  ; test dl, dl
    __asm _emit 0x75 __asm _emit 0xf9  ; jne 0x10017267
    __asm _emit 0x8b __asm _emit 0xfb  ; mov edi, ebx
    __asm _emit 0x2b __asm _emit 0xc1  ; sub eax, ecx
    __asm _emit 0x8b __asm _emit 0xf1  ; mov esi, ecx
    __asm _emit 0x4f  ; dec edi
    __asm _emit 0x8a __asm _emit 0x4f __asm _emit 0x01  ; mov cl, byte ptr [edi + 1]
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x75 __asm _emit 0xf8  ; jne 0x10017275
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0xc1 __asm _emit 0xe9 __asm _emit 0x02  ; shr ecx, 2
    __asm _emit 0xf3 __asm _emit 0xa5  ; rep movsd dword ptr es:[edi], dword ptr [esi]
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0x8b __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x24 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [esp + 0x224]
    __asm _emit 0x83 __asm _emit 0xe1 __asm _emit 0x03  ; and ecx, 3
    __asm _emit 0xf3 __asm _emit 0xa4  ; rep movsb byte ptr es:[edi], byte ptr [esi]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x2b __asm _emit 0xc8  ; sub ecx, eax
    __asm _emit 0x8d __asm _emit 0x55 __asm _emit 0x01  ; lea edx, [ebp + 1]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], ecx
    __asm _emit 0x8d __asm _emit 0x2c __asm _emit 0x02  ; lea ebp, [edx + eax]
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm _emit 0xeb __asm _emit 0x13  ; jmp 0x100172b9
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov esi, dword ptr [esp + 0x10]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x2b __asm _emit 0xf0  ; sub esi, eax
    __asm _emit 0xc6 __asm _emit 0x04 __asm _emit 0x1a __asm _emit 0x0a  ; mov byte ptr [edx + ebx], 0xa
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], esi
    __asm _emit 0x8d __asm _emit 0x2c __asm _emit 0x0a  ; lea ebp, [edx + ecx]
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov esi, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x10  ; mov eax, dword ptr [esp + 0x10]
    __asm _emit 0x46  ; inc esi
    __asm _emit 0x3b __asm _emit 0xc1  ; cmp eax, ecx
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], esi
    __asm _emit 0x0f __asm _emit 0x8f __asm _emit 0x48 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; jg 0x10017216
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x81 __asm _emit 0xc4 __asm _emit 0x0c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; add esp, 0x20c
    __asm _emit 0xc3  ; ret 
}

// Recovered from native instructions. No callbacks into the reference samp.dll.

// 0x000172e0
void Util_UrlUnencode(char* enc)
{
    char* write_pos = enc;

    while (*enc)
    {
        if (*enc == '%')
        {
            *write_pos = (*++enc > '/' && *enc < ':') ? ((*enc - ('0')) << 4) : ((*enc - ('7')) << 4);
            *write_pos |= (*++enc > '/' && *enc < ':') ? (*enc - '0') : (*enc - '7');
        }
        else if (*enc == '+')
            *write_pos = ' ';
        else
            *write_pos = *enc;

        write_pos++;
        enc++;
    }
    *write_pos = '\0';
}

// 0x00017360
char Util_toupper(char c)
{
    return ((c > (char)0x60) && (c < (char)0x7b)) ? c - 0x20 : c;
}

// 0x00017380
char* Util_stristr(const char* String, const char* Pattern)
{
    char *pptri, *sptri, *starti;

    for (starti = (char*)String; *starti != '\0'; starti++)
    {
        /* find start of pattern in string */
        for (; ((*starti != '\0') && (Util_toupper(*starti) != Util_toupper(*Pattern))); starti++)
            ;

        pptri = (char*)Pattern;
        sptri = (char*)starti;

        while (Util_toupper(*sptri) == Util_toupper(*pptri))
        {
            sptri++;
            pptri++;

            /* if end of pattern then pattern was found */
            if ('\0' == *pptri)
                return (starti);
        }
    }

    return (0);
}

// 0x00017440
void Util_strupr(char* text)
{
    while (*text)
    {
        *text = Util_toupper(*text);
        ++text;
    }
}

// 0x00017470
int Util_wildcmp(char* wild, char* string)
{
    char *cp, *mp;

    while ((*string) && (*wild != '*'))
    {
        if ((*wild != *string) && (*wild != '?'))
        {
            return 0;
        }
        wild++;
        string++;
    }

    while (*string)
    {
        if (*wild == '*')
        {
            if (!*++wild)
            {
                return 1;
            }
            mp = wild;
            cp = string + 1;
        }
        else if ((*wild == *string) || (*wild == '?'))
        {
            wild++;
            string++;
        }
        else
        {
            wild = mp;
            string = cp++;
        }
    }

    while (*wild == '*')
    {
        wild++;
    }

    return !*wild;
}

// 0x00017510
int Util_strnicmp(const char* first, const char* second, size_t count)
{
    if (count == 0)
        return 0;
    do
    {
        if (Util_toupper((unsigned char)*first) != Util_toupper((unsigned char)*second++))
            return (int)Util_toupper((unsigned char)*first) - (int)Util_toupper((unsigned char)*--second);
        if (*first++ == 0)
            break;
    }
    while (--count != 0);
    return 0;
}

// 0x000175b0
char* Util_strrev(char* str)
{
    char *p1, *p2;

    if (!str || !*str)
        return str;
    for (p1 = str, p2 = str + strlen(str) - 1; p2 > p1; ++p1, --p2)
    {
        *p1 ^= *p2;
        *p2 ^= *p1;
        *p1 ^= *p2;
    }
    return str;
}

// 0x00017600
char* Util_itoa(int v, char* s, int r)
{
    int i, neg = 0;
    char* p = s;
    char* q = s;

    if (r < 0 || r > 35)
    {
        *s = 0;
        return (s);
    }
    if (r == 0)
        r = 10;
    if (v == 0)
    {
        *p++ = '0';
        *p = 0;
        return (s);
    }
    if (v < 0)
    {
        neg = 1;
        v = -v;
    }
    while (v > 0)
    {
        i = v % r;
        if (i > 9)
            i += 7;
        *p++ = '0' + i;
        v /= r;
    }
    if (neg)
        *p++ = '-';
    *p-- = 0;
    q = s;
    while (p > q)
    {
        i = *q;
        *q++ = *p;
        *p-- = i;
    }
    return (s);
}

// 0x000176a0
void Util_Base64Encode(char* cpInput, char* cpOutput)
{
    int nIdx[4];
    while ('\0' != *cpInput)
    {
        nIdx[0] = ((*cpInput) & 0xFC) >> 2;
        nIdx[1] = ((*cpInput) & 0x03) << 4;
        cpInput++;
        if ('\0' != *cpInput)
        {
            nIdx[1] |= ((*cpInput) & 0xF0) >> 4;
            nIdx[2] = ((*cpInput) & 0x0F) << 2;
            cpInput++;
            if ('\0' != (*cpInput))
            {
                nIdx[2] |= ((*cpInput) & 0xC0) >> 6;
                nIdx[3] = (*cpInput) & 0x3F;
                cpInput++;
            }
            else
                nIdx[3] = 64;
        }
        else
        {
            nIdx[2] = 64;
            nIdx[3] = 64;
        }

        *(cpOutput + 0) = *(g_base64Encoding + nIdx[0]);
        *(cpOutput + 1) = *(g_base64Encoding + nIdx[1]);
        *(cpOutput + 2) = *(g_base64Encoding + nIdx[2]);
        *(cpOutput + 3) = *(g_base64Encoding + nIdx[3]);
        cpOutput += 4;
    }

    *cpOutput = '\0';

    return;
}

// 0x0009d840
void K_EncodeString(char* szInput, char* szOutput)
{
    char b;

    while (*szInput)
    {
        b = *szInput;
        // clang-format off
		_asm mov bl, b
		_asm ror bl, 3
		_asm mov b, bl
                // clang-format on
                *szOutput = b;
        szInput++;
        szOutput++;
    }
    *szOutput = 0;
}

// 0x0009d880
char* K_DecodeString(unsigned char* szInput)
{
    char b;
    char* st = (char*)szInput;

    while (*szInput)
    {
        b = *szInput;
        // clang-format off
		_asm mov bl, b
		_asm rol bl, 3
		_asm mov b, bl
                // clang-format on
                *szInput = b;
        szInput++;
    }

    return st;
}

// 0x0009d8c0
unsigned long Util_RefreshD3D9ModuleInfo()
{
    unsigned long matches = 0;
    unsigned char d3d9[] = {0x8c, 0x66, 0x8c, 0x27, 0xc5, 0x8c, 0x8d, 0x8d, 0x0};
    char* d3d9Name = K_DecodeString(d3d9);
    unsigned char kernel[] = {0x6d, 0xac, 0x4e, 0xcd, 0xac, 0x8d, 0x66, 0x46, 0xc5, 0x8c, 0x8d, 0x8d, 0x0};
    char* kernelName = K_DecodeString(kernel);
    unsigned char snapshot[] = {0x68, 0x4e, 0xac, 0x2c, 0x8e, 0xac, 0x8a, 0xed, 0xed, 0x8d, 0xd, 0xac, 0x8d, 0xe, 0x66, 0x46, 0x6a, 0xcd, 0x2c, 0xe, 0x6e, 0xd, 0xed, 0x8e, 0x0};
    unsigned char first[] = {0xa9, 0xed, 0x8c, 0xae, 0x8d, 0xac, 0x66, 0x46, 0xc8, 0x2d, 0x4e, 0x6e, 0x8e, 0x0};
    unsigned char next[] = {0xa9, 0xed, 0x8c, 0xae, 0x8d, 0xac, 0x66, 0x46, 0xc9, 0xac, 0xf, 0x8e, 0x0};
    HMODULE kernelModule = GetModuleHandleA(kernelName);
    char* snapshotName = K_DecodeString(snapshot);
    FARPROC(WINAPI * resolve)(HMODULE, LPCSTR) = GetProcAddress;
    typedef HANDLE(WINAPI * SnapshotFunction)(DWORD, DWORD);
    typedef BOOL(WINAPI * ModuleFunction)(HANDLE, NativeModuleEntry32A*);
    SnapshotFunction createSnapshot = (SnapshotFunction)resolve(kernelModule, snapshotName);
    ModuleFunction firstModule = (ModuleFunction)resolve(kernelModule, K_DecodeString(first));
    ModuleFunction nextModule = (ModuleFunction)resolve(kernelModule, K_DecodeString(next));
    HANDLE handle = createSnapshot(8, GetCurrentProcessId());
    if (handle == INVALID_HANDLE_VALUE)
        return 0;
    NativeModuleEntry32A entry;
    entry.size = 0x224;
    if (!firstModule(handle, &entry))
    {
        CloseHandle(handle);
        return 0;
    }
    char moduleName[MAX_PATH + 1];
    do
    {
        // Native keeps this unbounded intermediate copy before its exact strcmp.
        strcpy(moduleName, entry.moduleName);
        if (!strcmp(d3d9Name, moduleName))
        {
            g_clientD3D9BaseEncoded = entry.baseAddress ^ 0xacacacac;
            g_clientD3D9ImageSize = entry.baseSize;
            ++matches;
        }
    }
    while (nextModule(handle, &entry));
    CloseHandle(handle);
    return matches;
}
