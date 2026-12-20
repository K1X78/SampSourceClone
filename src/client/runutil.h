#ifndef SAMP_RUNUTIL_H
#define SAMP_RUNUTIL_H
#include <stddef.h>
// Signed ASCII comparison; zero length reads neither input.
int Util_strnicmp(const char* first, const char* second, size_t count);
void Util_strupr(char* text);
char* Util_stristr(const char* string, const char* pattern);
// C-string encoder, not a counted binary encoder.
void Util_Base64Encode(char* input, char* output);
extern const char g_base64Alphabet[66];
extern const char* g_base64Encoding;

void Util_UrlUnencode(char* enc);
char Util_toupper(char c);
int Util_wildcmp(char* wild, char* string);
char* Util_strrev(char* str);
char* Util_itoa(int v, char* s, int r);
void K_EncodeString(char* szInput, char* szOutput);
char* K_DecodeString(unsigned char* szInput);

bool Util_IsDecimal(const char* text);
void Util_SanitizeAscii(char* text);

// Last matching D3D9 base is XOR-encoded; unchanged when no module matches.
extern unsigned long g_clientD3D9BaseEncoded;
extern unsigned long g_clientD3D9ImageSize;
// Dynamic ANSI Toolhelp lookup of current process, with native failure behavior.
unsigned long Util_RefreshD3D9ModuleInfo();

// Names are descriptive recovery names, not claims about original source spelling.
int ChatIsHexDigit(char value);
unsigned long ChatParseColorTag(char* text);
void ChatStripColorTags(char* text);
int ChatPrepareMessage(char* text, int maximumLength);

#endif
