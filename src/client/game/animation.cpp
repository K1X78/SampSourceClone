#include "game/animation.h"
#include "text_util.h"
#include <stdio.h>
#include <string.h>
#include "NetworkTypes.h"
// 0x001039e8
char g_animationNames[1812][36] = {
#include "game/animation_names.inc"
};
// 0x00149318
__declspec(selectany) DWORD g_animationKeys[1812];

// 0x0009cdf0
WORD GameFindAnimation(const char* library, const char* name)
{
    int i = 0;
    if (!library || !name)
        return 0xffff;
    if (strlen(library) + strlen(name) > 36)
        return 0xffff;
    char combined[40];
    sprintf(combined, "%s:%s", library, name);
    upperText(combined);
    for (; i != 1812; i++)
        if (!strcmp(combined, g_animationNames[i]))
            return (WORD)(i + 1);
    return 0xffff;
}

// 0x0009ced0
char* GameGetAnimationName(short index)
{
    if (index > 1812 || index < 1)
        return 0;
    return g_animationNames[index - 1];
}

// 0x0009cf00
void GameInitializeAnimationKeys()
{
    char library[32], name[32];
    for (int i = 0; i != 1812; i++)
    {
        memset(library, 0, sizeof(library));
        memset(name, 0, sizeof(name));
        char* separator = strchr(g_animationNames[i], ':');
        if (separator)
        {
            strncpy(library, g_animationNames[i], separator - g_animationNames[i]);
            strcpy(name, separator + 1);
            g_animationKeys[i] = GameAnimationKey(name);
        }
    }
}

// 0x0009cfd0
WORD GameFindAnimationByKey(DWORD key)
{
    for (int i = 0; i != 1812; i++)
        if (g_animationKeys[i] == key)
            return (WORD)(i + 1);
    return 0xffff;
}
