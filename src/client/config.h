#ifndef SAMP_RECOVERED_CONFIG_H
#define SAMP_RECOVERED_CONFIG_H
#include <stddef.h>
#include <windows.h>
#pragma pack(push, 1)
class CConfig
{
public:
    enum
    {
        MAX_ENTRIES = 512,
        MAX_ENTRY_NAME = 40
    };
    enum ValueType
    {
        VALUE_TYPE_NONE,
        VALUE_TYPE_INT,
        VALUE_TYPE_STRING,
        VALUE_TYPE_FLOAT
    };
    struct ConfigEntry
    {
        char name[41];
        BOOL readOnly;
        int type;
        int intValue;
        float floatValue;
        char* stringValue;
    };
    ConfigEntry entries[MAX_ENTRIES];
    BOOL occupied[MAX_ENTRIES];
    char filename[261];
    int upperBound; // Native FindFirstFree computes highest occupied index + 1.
    CConfig(const char*);
    ~CConfig();
    void FindFirstFree();
    int GetIndex(const char*);
    bool DoesExist(const char*);
    int CreateEntry(const char*);
    int GetIntValue(const char*);
    const char* GetStringValue(const char*);
    float GetFloatValue(const char*);
    BOOL Free(const char*);
    int GetValueType(const char*);
    ConfigEntry* GetEntry(int);
    int GetType(const char*);
    BOOL Save();
    // 0x00066080
    BOOL WriteIntValue(const char*, int, BOOL = FALSE);
    // 0x000660e0
    BOOL WriteStringValue(const char*, const char*, BOOL = FALSE);
    // 0x00066180
    BOOL WriteFloatValue(const char*, float, BOOL = FALSE);
    void Write(const char*, char*);
    BOOL Load();
};
#pragma pack(pop)
typedef char ConfigEntrySize[(sizeof(CConfig::ConfigEntry) == 0x3d) ? 1 : -1];
typedef char ConfigSize[(sizeof(CConfig) == 0x8309) ? 1 : -1];
typedef char ConfigMapOffset[(offsetof(CConfig, occupied) == 0x7a00) ? 1 : -1];
typedef char ConfigFilenameOffset[(offsetof(CConfig, filename) == 0x8200) ? 1 : -1];
typedef char ConfigBoundOffset[(offsetof(CConfig, upperBound) == 0x8305) ? 1 : -1];
extern CConfig* g_pConfig;

#pragma pack(push, 1)
struct ClientSettings
{
    BOOL debug, online;
    DWORD unknown08;
    char password[257], host[257], port[257], nickname[257], debugScript[257];
};
#pragma pack(pop)
typedef char ClientSettingsExtent[(sizeof(ClientSettings) == 1297) ? 1 : -1];
typedef char ClientSettingsHostOffset[(offsetof(ClientSettings, host) == 0x10d) ? 1 : -1];
typedef char ClientSettingsScriptOffset[(offsetof(ClientSettings, debugScript) == 0x410) ? 1 : -1];
extern ClientSettings g_clientSettings;

namespace Settings
{
void Initialize();
void GetFromCommandLine(const char* line, char* output);
void GetFromQuotes(const char* line, char* output);
} // namespace Settings

// Native start addresses; buffer backing windows are bounded by the next known native buffer.
// Overflow adjacency is not established by these declarations.
extern char g_clientConfigFilename[520];

extern char g_clientChatFilename[264];

// Observed native buffers include the 261st byte cleared by startup.
extern char g_clientDataDirectory[261];

extern char g_clientCacheDirectory[261];

const char* ClientGetDataDirectory();

const char* ClientGetCacheDirectory();

void ClientInitializeCacheDirectory();

void ClientInitializePaths();

#endif
