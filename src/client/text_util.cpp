#include <windows.h>
#include <string.h>
#include <tlhelp32.h>
#include "text_util.h"
#include "NetworkTypes.h"

// 64 digits followed by the padding character at index 64.
char* base64Digits = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/=";

// Filled by locateD3d9Module. The address is kept masked.
__declspec(selectany) DWORD d3d9MaskedBase;
__declspec(selectany) DWORD d3d9Size;

// 0x00017690
int wrapText(char* text, int width, int maxGap)
{
	int remaining = strlen(text);
	int length = 0; // of the current line
	int lineStart = 0;
	int lineEnd = width;
	int lines = 1;
	char tail[513];

	memset(tail, 0, sizeof(tail));
	if (strlen(text) > 512)
		return -1;

	while (remaining > width)
	{
		length = width;
		while (text[lineStart + length] != ' ' && length)
			length--;

		if (lineEnd - lineStart - length > maxGap)
		{
			// No useful space on this line: insert the break inside the word.
			strcpy(tail, &text[lineEnd]);
			text[lineEnd] = '\n';
			text[lineEnd + 1] = 0;
			strcat(text, tail);
			remaining -= width;
			lineStart = lineEnd + 1;
			lineEnd = lineStart + width;
		}
		else
		{
			lineStart += length;
			text[lineStart] = '\n';
			remaining -= length;
			lineEnd = lineStart + width;
		}
		lines++;
	}
	return lines;
}

// 0x000177d0
void decodeUrl(char* text)
{
	char* out = text;

	while (*text)
	{
		if (*text == '%')
		{
			text++;
			// Two hex digits, upper case only.
			int high = ((*text > '/' && *text < ':') ? *text - '0' : *text - 'A' + 10) << 4;
			text++;
			*out = high;
			*out = high | ((*text > '/' && *text < ':') ? *text - '0' : *text - 'A' + 10);
		}
		else if (*text == '+')
			*out = ' ';
		else
			*out = *text;
		out++;
		text++;
	}
	*out = 0;
}

// 0x00017850
char upperChar(char c)
{
	return (c > '`' && c < '{') ? c - ('a' - 'A') : c;
}

// 0x00017870
char* findNoCase(char* text, char* wanted)
{
	while (*text)
	{
		// Skip to the first character that could start a match. When there is none
		// this stops on the terminator, and text++ below then steps past it.
		while (*text && upperChar(*text) != upperChar(*wanted))
			text++;

		char* next = wanted;
		char* at = text;
		while (upperChar(*at) == upperChar(*next))
		{
			next++;
			at++;
			if (!*next)
				return text;
		}
		text++;
	}
	return 0;
}

// 0x00017930
void upperText(char* text)
{
	while (*text)
	{
		*text = upperChar(*text);
		text++;
	}
}

// 0x00017960
int matchWildcard(char* pattern, char* text)
{
	char* retryPattern;
	char* retryText;

	// Everything before the first '*' has to match one to one.
	while (*text && *pattern != '*')
	{
		if (*pattern != *text && *pattern != '?')
			return 0;
		pattern++;
		text++;
	}

	while (*text)
	{
		if (*pattern == '*')
		{
			pattern++;
			if (!*pattern)
				return 1;
			retryPattern = pattern;
			retryText = text + 1;
		}
		else if (*pattern == *text || *pattern == '?')
		{
			pattern++;
			text++;
		}
		else
		{
			// Let the last '*' take one more character and try again.
			pattern = retryPattern;
			text = retryText++;
		}
	}

	while (*pattern == '*')
		pattern++;
	return !*pattern;
}

// 0x00017a00
int compareNoCase(char* left, char* right, int count)
{
	if (!count)
		return 0;
	do
	{
		if (upperChar(*left) != upperChar(*right++))
		{
			right--;
			return upperChar(*left) - upperChar(*right);
		}
		if (!*left++)
			break;
	} while (--count);
	return 0;
}

// 0x00017aa0
char* reverseText(char* text)
{
	if (!text || !*text)
		return text;

	char* front = text;
	char* back = text + strlen(text) - 1;
	while (back > front)
	{
		*front ^= *back;
		*back ^= *front;
		*front ^= *back;
		front++;
		back--;
	}
	return text;
}

// 0x00017af0
char* numberToText(int value, char* out, int base)
{
	int negative = 0;
	char* end = out;

	if (base < 0 || base > 35)
	{
		*out = 0;
		return out;
	}
	if (!base)
		base = 10;
	if (!value)
	{
		*end++ = '0';
		*end = 0;
		return out;
	}
	if (value < 0)
	{
		negative = 1;
		value = -value;
	}

	// The digits come out lowest first and are turned around below.
	while (value > 0)
	{
		int digit = value % base;
		value /= base;
		if (digit > 9)
			digit += 'A' - '9' - 1;
		*end++ = digit + '0';
	}
	if (negative)
		*end++ = '-';
	*end-- = 0;

	char* front = out;
	while (end > front)
	{
		int swapped = *front;
		*front++ = *end;
		*end-- = swapped;
	}
	return out;
}

// 0x00017b90
void encodeBase64(char* in, char* out)
{
	while (*in)
	{
		int first = (unsigned char)*in >> 2;
		int second = (*in & 3) << 4;
		int third;
		int fourth;

		in++;
		if (*in)
		{
			second |= (unsigned char)*in >> 4;
			third = (*in & 15) << 2;
			in++;
			if (*in)
			{
				third |= (unsigned char)*in >> 6;
				fourth = *in & 63;
				in++;
			}
			else
				fourth = 64;
		}
		else
		{
			third = 64;
			fourth = 64;
		}

		out[0] = base64Digits[first];
		out[1] = base64Digits[second];
		out[2] = base64Digits[third];
		out[3] = base64Digits[fourth];
		out += 4;
	}
	*out = 0;
}

// 0x0009da00
void scrambleText(char* in, char* out)
{
	while (*in)
	{
		char c = *in;
		__asm
		{
			mov bl, c
			ror bl, 3
			mov c, bl
		}
		*out = c;
		in++;
		out++;
	}
	*out = 0;
}

// 0x0009da40
char* unscrambleText(char* text)
{
	char* start = text;

	while (*text)
	{
		char c = *text;
		__asm
		{
			mov bl, c
			rol bl, 3
			mov c, bl
		}
		*text = c;
		text++;
	}
	return start;
}

typedef HANDLE (WINAPI *CreateSnapshotFn)(DWORD flags, DWORD processId);
typedef BOOL (WINAPI *WalkModulesFn)(HANDLE snapshot, MODULEENTRY32* entry);

// 0x0009da80
int locateD3d9Module()
{
	int found = 0;

	// Written with scrambleText; the comments give the plain text.
	char d3d9Name[] = { // d3d9.dll
		'\x8c', '\x66', '\x8c', '\x27', '\xc5', '\x8c', '\x8d', '\x8d', 0 };
	char* wantedModule = unscrambleText(d3d9Name);
	char kernelName[] = { // kernel32.dll
		'\x6d', '\xac', '\x4e', '\xcd', '\xac', '\x8d', '\x66', '\x46', '\xc5', '\x8c', '\x8d', '\x8d',
		0 };
	char* kernelText = unscrambleText(kernelName);
	char snapshotName[] = { // CreateToolhelp32Snapshot
		'\x68', '\x4e', '\xac', '\x2c', '\x8e', '\xac', '\x8a', '\xed', '\xed', '\x8d', '\x0d', '\xac',
		'\x8d', '\x0e', '\x66', '\x46', '\x6a', '\xcd', '\x2c', '\x0e', '\x6e', '\x0d', '\xed', '\x8e',
		0 };
	char firstName[] = { // Module32First
		'\xa9', '\xed', '\x8c', '\xae', '\x8d', '\xac', '\x66', '\x46', '\xc8', '\x2d', '\x4e', '\x6e',
		'\x8e', 0 };
	char nextName[] = { // Module32Next
		'\xa9', '\xed', '\x8c', '\xae', '\x8d', '\xac', '\x66', '\x46', '\xc9', '\xac', '\x0f', '\x8e',
		0 };

	HMODULE kernel = GetModuleHandleA(kernelText);
	CreateSnapshotFn createSnapshot = (CreateSnapshotFn)GetProcAddress(kernel, unscrambleText(snapshotName));
	WalkModulesFn firstModule = (WalkModulesFn)GetProcAddress(kernel, unscrambleText(firstName));
	WalkModulesFn nextModule = (WalkModulesFn)GetProcAddress(kernel, unscrambleText(nextName));

	HANDLE snapshot = createSnapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
	if (snapshot == INVALID_HANDLE_VALUE)
		return 0;

	MODULEENTRY32 entry;
	entry.dwSize = sizeof(entry);
	if (!firstModule(snapshot, &entry))
	{
		CloseHandle(snapshot);
		return 0;
	}

	do
	{
		char moduleName[MAX_PATH + 1];
		strcpy(moduleName, entry.szModule);
		if (!strcmp(wantedModule, moduleName))
		{
			d3d9MaskedBase = (DWORD)entry.modBaseAddr ^ 0xacacacac;
			d3d9Size = entry.modBaseSize;
			found++;
		}
	} while (nextModule(snapshot, &entry));

	CloseHandle(snapshot);
	return found;
}
