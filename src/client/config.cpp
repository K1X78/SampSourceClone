#include "config.h"
#include "game/custommodels.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// 0x002aca0c
__declspec(selectany) CConfig* g_pConfig;

const char* ClientGetDataDirectory();
const char* ClientGetCacheDirectory();
void ClientInitializeCacheDirectory();
void ClientInitializePaths();

// 0x002abe78
__declspec(selectany) ClientSettings g_clientSettings;

// 0x002ac7a8
__declspec(selectany) char g_clientDataDirectory[261];

// 0x002ac8b0
__declspec(selectany) char g_clientCacheDirectory[261];

// 0x002ac498
__declspec(selectany) char g_clientConfigFilename[520];

// 0x002ac6a0
__declspec(selectany) char g_clientChatFilename[264];

// Native parsers have no destination bound; missing opening quotes also have
// no terminator guard. Retain that behavior instead of silently truncating.

// The scanner keeps walking through argument values, including quoted paths.
// Later -c/-d occurrences overwrite earlier debug/online selection.

// 0x00065c00
CConfig::~CConfig()
{
    for (int i = 0; i < MAX_ENTRIES; ++i)
    {
        if (occupied[i] && entries[i].stringValue)
            free(entries[i].stringValue);
        occupied[i] = FALSE;
    }
}

// 0x00065c40
void CConfig::FindFirstFree()
{
    int last = 0;
    for (int i = 0; i < MAX_ENTRIES; ++i)
        if (occupied[i])
            last = i;
    upperBound = last + 1;
}

// 0x00065c90
int CConfig::GetIndex(const char* name)
{
    // Native mutates the supplied key despite the const signature in references.
    _strlwr((char*)name);
    for (int i = 0; i < upperBound; ++i)
        if (occupied[i] && !strcmp(name, entries[i].name))
            return i;
    return -1;
}

// 0x00065d30
bool CConfig::DoesExist(const char* name)
{
    return (GetIndex(name) >= 0) ? true : false;
}

// 0x00065d50
int CConfig::CreateEntry(const char* name)
{
    int index = 0;
    for (int i = 0; i < MAX_ENTRIES; i++)
    {
        if (!occupied[i])
            break;
        index++;
    }
    if (index == MAX_ENTRIES)
        return -1;
    if (strlen(name) > 40)
        return -1;
    _strlwr((char*)name);
    strcpy(entries[index].name, name);
    entries[index].readOnly = FALSE;
    entries[index].type = VALUE_TYPE_NONE;
    occupied[index] = TRUE;
    FindFirstFree();
    return index;
}

// 0x00065e10
int CConfig::GetIntValue(const char* name)
{
    int i = GetIndex(name);
    if (i < 0)
        return 0;
    if (entries[i].type != VALUE_TYPE_INT)
        return 0;
    return entries[i].intValue;
}

// 0x00065e40
const char* CConfig::GetStringValue(const char* name)
{
    int i = GetIndex(name);
    if (i < 0)
        return 0;
    if (entries[i].type != VALUE_TYPE_STRING)
        return 0;
    return entries[i].stringValue;
}

// 0x00065e70
float CConfig::GetFloatValue(const char* name)
{
    int i = GetIndex(name);
    if (i < 0)
        return 0.0f;
    if (entries[i].type != VALUE_TYPE_FLOAT)
        return 0.0f;
    return entries[i].floatValue;
}

// 0x00065ea0
BOOL CConfig::Free(const char* name)
{
    int i = GetIndex(name);
    if (i < 0)
        return FALSE;
    if (entries[i].stringValue)
        free(entries[i].stringValue);
    memset(&entries[i], 0, sizeof(ConfigEntry));
    occupied[i] = FALSE;
    FindFirstFree();
    return TRUE;
}

// 0x00065f00
int CConfig::GetValueType(const char* name)
{
    int i = GetIndex(name);
    return i < 0 ? VALUE_TYPE_NONE : entries[i].type;
}

// 0x00065f30
CConfig::ConfigEntry* CConfig::GetEntry(int index)
{
    return index >= 0 && index < MAX_ENTRIES && occupied[index] ? &entries[index] : 0;
}

// 0x00065f60
int CConfig::GetType(const char* text)
{
    if (!text || !strlen(text))
        return VALUE_TYPE_NONE;
    if (text[0] == '"' && text[strlen(text) - 1] == '"')
        return VALUE_TYPE_STRING;
    return strchr(text, '.') ? VALUE_TYPE_FLOAT : VALUE_TYPE_INT;
}

// 0x00065fd0
BOOL CConfig::Save()
{
    FILE* file = fopen(filename, "w");
    if (!file)
        return FALSE;
    for (int i = 0; i < MAX_ENTRIES; ++i)
        if (occupied[i])
        {
            switch (entries[i].type)
            {
                case VALUE_TYPE_INT:
                    fprintf(file, "%s=%d\n", entries[i].name, entries[i].intValue);
                    break;
                case VALUE_TYPE_STRING:
                    if (entries[i].stringValue)
                        fprintf(file, "%s=\"%s\"\n", entries[i].name, entries[i].stringValue);
                    break;
                case VALUE_TYPE_FLOAT:
                    fprintf(file, "%s=%f\n", entries[i].name, entries[i].floatValue);
                    break;
            }
        }
    fclose(file);
    return TRUE;
}

// 0x00066080
BOOL CConfig::WriteIntValue(const char* name, int value, BOOL readOnly)
{
    int i = GetIndex(name);
    if (i < 0)
        i = CreateEntry(name);
    if (i < 0)
        return FALSE;
    if (!readOnly)
    {
        if (entries[i].readOnly)
            return FALSE;
    }
    else
        entries[i].readOnly = TRUE;
    entries[i].intValue = value;
    entries[i].type = VALUE_TYPE_INT;
    Save();
    return TRUE;
}

// 0x000660e0
BOOL CConfig::WriteStringValue(const char* name, const char* value, BOOL readOnly)
{
    int i = GetIndex(name);
    if (i < 0)
        i = CreateEntry(name);
    if (i < 0)
        return FALSE;
    if (!readOnly)
    {
        if (entries[i].readOnly)
            return FALSE;
    }
    else
        entries[i].readOnly = TRUE;
    entries[i].type = VALUE_TYPE_STRING;
    if (entries[i].stringValue)
        free(entries[i].stringValue);
    entries[i].stringValue = (char*)calloc(1, strlen(value) + 1);
    strcpy(entries[i].stringValue, value);
    Save();
    return TRUE;
}

// 0x00066180
BOOL CConfig::WriteFloatValue(const char* name, float value, BOOL readOnly)
{
    int i = GetIndex(name);
    if (i < 0)
        i = CreateEntry(name);
    if (i < 0)
        return FALSE;
    if (!readOnly)
    {
        if (entries[i].readOnly)
            return FALSE;
    }
    else
        entries[i].readOnly = TRUE;
    entries[i].floatValue = value;
    entries[i].type = VALUE_TYPE_FLOAT;
    Save();
    return TRUE;
}

// 0x000661e0
void CConfig::Write(const char* name, char* value)
{
    switch (GetType(value))
    {
        case VALUE_TYPE_INT:
            WriteIntValue(name, atoi(value), FALSE);
            break;
        case VALUE_TYPE_STRING:
        {
            int length = (int)strlen(value);
            strncpy(value, value + 1, length - 1);
            value[length - 2] = 0;
            WriteStringValue(name, value, FALSE);
            break;
        }
        case VALUE_TYPE_FLOAT:
            WriteFloatValue(name, (float)atof(value), FALSE);
            break;
    }
}

// 0x00066270
BOOL CConfig::Load()
{
    FILE* file = fopen(filename, "r");
    if (!file)
        return FALSE;
    char line[260], name[260], value[260];
    while (!feof(file))
    {
        fgets(line, 256, file); // Native ignores the return value, including at EOF.
        char* p = line;
        int nameLength = 0, valueLength = 0;
        while (*p == ' ' || *p == '\t')
            ++p;
        if (!*p || *p == ';' || *p == '\n' || *p == '[')
            continue;
        while (*p && *p != ' ' && *p != '=' && *p != '\n' && *p != '\t' && *p != ';')
        {
            name[nameLength++] = (char)toupper(*p);
            ++p;
        }
        if (!nameLength)
            continue;
        name[nameLength] = 0;
        while (*p == ' ' || *p == '\t')
            ++p;
        if (*p != '=')
            continue;
        do
        {
            ++p;
        }
        while (*p == ' ' || *p == '\t');
        if (!*p)
            continue;
        while (*p && *p != '\n')
            value[valueLength++] = *p++;
        if (!valueLength)
            continue;
        value[valueLength] = 0;
        p = value + valueLength - 1;
        while (*p == ' ' || *p == '\t' || *p == '\r')
            *p-- = 0;
        Write(name, value);
    }
    fclose(file);
    return TRUE;
}

// 0x000663e0
CConfig::CConfig(const char* file)
{
    for (int i = 0; i < MAX_ENTRIES; ++i)
    {
        memset(&entries[i], 0, sizeof(ConfigEntry));
        occupied[i] = FALSE;
    }
    upperBound = 0;
    // Native leaves filename untouched when no nonempty filename is supplied.
    if (file && strlen(file))
    {
        strcpy(filename, file);
        Load();
    }
}








