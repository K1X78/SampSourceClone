#include "text_util.h"
#include "include/samp/client/render/colour_tags.hpp"
#include <cstddef>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
// 0x000b5900
BOOL GameFileExists(const char* path)
{
    struct _stat state;
    return _stat(path, &state) == 0;
}
// 0x000b5950
int ChatIsHexDigit(char value)
{
    if ((value >= '0' && value <= '9') || (value >= 'A' && value <= 'F') ||
        (value >= 'a' && value <= 'f'))
        return 1;
    return 0;
}
// 0x000b59c0
unsigned long ChatParseColorTag(char* text)
{
    if (text[0] && text[0] == '{' && text[1] && ChatIsHexDigit(text[1]) && text[2] &&
        ChatIsHexDigit(text[2]) && text[3] && ChatIsHexDigit(text[3]) && text[4] &&
        ChatIsHexDigit(text[4]) && text[5] && ChatIsHexDigit(text[5]) && text[6] &&
        ChatIsHexDigit(text[6]) && text[7] && text[7] == '}')
    {
        char digits[17];
        memset(digits, 0, sizeof(digits));
        strncpy(digits, text + 1, 6);
        return strtoul(digits, 0, 16);
    }
    return 0xffffffff;
}
// 0x000b5c00
void ChatStripColorTags(char* text)
{
    while (*text)
    {
        if (ChatParseColorTag(text) != 0xffffffff)
            strcpy(text, text + 8);
        else
            ++text;
    }
    *text = 0;
}
// 0x000b5980
int FontIsWideHexDigit(unsigned short value)
{
    return (value >= '0' && value <= '9') || (value >= 'A' && value <= 'F') ||
           (value >= 'a' && value <= 'f');
}
// 0x000b5ad0
std::uint32_t samp::client::render::parse_colour_tag(const void* text)
{
    const wchar_t* tag = static_cast<const wchar_t*>(text);
    if (tag[0] && tag[0] == L'{' && tag[1] && FontIsWideHexDigit(tag[1]) && tag[2] &&
        FontIsWideHexDigit(tag[2]) && tag[3] && FontIsWideHexDigit(tag[3]) && tag[4] &&
        FontIsWideHexDigit(tag[4]) && tag[5] && FontIsWideHexDigit(tag[5]) && tag[6] &&
        FontIsWideHexDigit(tag[6]) && tag[7] && tag[7] == L'}')
    {
        wchar_t digits[17];
        memset(digits, 0, sizeof(digits));
        wcsncpy(digits, tag + 1, 6);
        return wcstoul(digits, 0, 16);
    }
    return 0xffffffff;
}

