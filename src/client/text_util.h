// Small text helpers used by the network and chat code.
#pragma once

// Breaks text into lines of at most `width` characters by writing '\n' into it.
// A line is cut at the last space, unless that would leave more than `maxGap`
// unused characters; then the word itself is split and the text grows by one.
// Returns the number of lines, or -1 when the text is longer than 512 characters.
int wrapText(char* text, int width, int maxGap);

// Decodes %XX and '+' in place.
void decodeUrl(char* text);

// ASCII only, so the result does not depend on the locale.
char upperChar(char c);

// Case-insensitive search. Returns the match inside `text`, or 0.
char* findNoCase(char* text, char* wanted);

void upperText(char* text);

// Matches text against a pattern with '*' and '?'. Returns 1 on a match.
int matchWildcard(char* pattern, char* text);

// Compares at most `count` characters, ignoring case.
int compareNoCase(char* left, char* right, int count);

// Reverses text in place and returns it.
char* reverseText(char* text);

// Writes value in the given base (0 means 10) and returns out.
char* numberToText(int value, char* out, int base);

// Base64 of a zero-terminated string.
void encodeBase64(char* in, char* out);

// Rotates every byte so that the text is not readable in the binary.
void scrambleText(char* in, char* out);

// Undoes scrambleText in place and returns text.
char* unscrambleText(char* text);

// Looks for d3d9.dll among the modules of this process and records where it is
// loaded. Returns how many modules had that name.
int locateD3d9Module();

// In game/util.cpp.
bool Util_IsDecimal(const char* text);
void Util_SanitizeAscii(char* text);
int ChatPrepareMessage(char* text, int maximumLength);

// In chat_colour.cpp.
int ChatIsHexDigit(char value);
unsigned long ChatParseColorTag(char* text);
void ChatStripColorTags(char* text);
