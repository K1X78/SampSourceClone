#include "game/custommodels.h"
#include "game/modelfile.h"
#include "main.h"
#include <stdlib.h>
#include <string.h>
// 0x00117cd8
extern __declspec(selectany) const char g_customDeleteDffPattern[] = "%s\\0x%X.dff";
// 0x00117ce4
extern __declspec(selectany) const char g_customDeleteTxdPattern[] = "%s\\0x%X.txd";
// 0x00117cf0
extern __declspec(selectany) const char g_customDeleteTempPattern[] = "%s\\%s";
// 0x00117d24
extern __declspec(selectany) const char g_customFindTempPattern[] = "%s/*.temp";
// 0x00117d18
extern __declspec(selectany) const char g_customFindDffPattern[] = "%s/*.dff";
// 0x00117d0c
extern __declspec(selectany) const char g_customFindTxdPattern[] = "%s/*.txd";
DWORD __cdecl CustomModelDownloadWrite(void* data, DWORD size, DWORD count, void* download);
BOOL __cdecl CustomModelFetchUrl(CustomModelWorker* worker, const char* proxy);
void __cdecl CustomModelDownloadThread(void* argument);
DWORD __cdecl CustomModelCrc(DWORD seed, const void* data, DWORD length);
DWORD __cdecl CustomModelFileCrc(const char* filename);
BOOL GamePatchModelInfoReferences();
BOOL GameInitializeCustomModelInfo();
void* GameClonePedModelInfo(int base, int model);
void* GameCloneObjectModelInfo(int base, int model);
bool GameAttachModelTxd(int model, const char* name, const char* path);
BOOL GameRegisterCustomPed(int base, int model, const char* name, const char* dff, const char* txd);
BOOL GameRegisterCustomObject(int base, int model, const char* name, const char* dff, const char* txd);
DWORD __cdecl GameReadCustomCollision(void* stream, DWORD length);
void GameRegisterCustomCollisionPlugin();
void* GameRwStreamOpen(int type, int access, const void* data);
BOOL GameRwStreamClose(void* stream, void* data);
BOOL GameRwFindChunk(void* stream, DWORD type, DWORD* length, DWORD* version);
void* GameRwReadClump(void* stream);
void* GameLoadPedDff(const char* path);
DWORD GameLoadAtomicStream(void* stream, int model);
BOOL GameLoadObjectDff(const char* path, int model);
int GameTxdAdd(const char* name);
DWORD GameTxdLoad(int index, const char* path);
BOOL __stdcall GameIsObjectModelInfo(void* info);
void __stdcall GamePublishPedClump(int model, void* clump);
void __stdcall GameSetModelTxd(int model, int index);
void __stdcall GameSetModelField8(int model, WORD value);
void* __cdecl GameCreateCollisionModel();
BOOL __cdecl GameLoadCollisionData(const void* data, DWORD available, void* collision);
const char* CustomModelGetProxy();
// 0x002aca28
__declspec(selectany) CCustomModels* g_customModels;
// The reference entry is exactly RET4; this empty behavior is native.

#include "chatwindow.h"
#include "game/custommodels.h"
#include "game/game.h"
#include "game/hooks.h"
#include "game/util.h"
#include "net/netgame.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
// 0x00117c30
extern __declspec(selectany) const char g_customServerCachePattern[] = "%s\\%s.%d";
// 0x00117c3c
extern __declspec(selectany) const char g_customLocalCachePattern[] = "%s\\local";
#include "Alloc.h"
#include "BitStream.h"
#include "LzmaDec.h"
#include "LzmaLib.h"
#include "RakClientInterface.h"
#include "config.h"
#include "gui.h"
#include "net/netgame.h"
#include <curl/curl.h>
#include <process.h>
typedef char NativeLzmaSizeExtent[(sizeof(SizeT) == 4) ? 1 : -1];
// 0x00117e1c
extern __declspec(selectany) const char g_customDownloadSizeError[] = "[error] file 0x%X bad length got:%u expected:%u. Deleting..";
// 0x00117de8
extern __declspec(selectany) const char g_customDownloadCrcError[] = "[error] file 0x%X bad checksum (0x%X). Deleting..";
// 0x002ac390
__declspec(selectany) char g_customProxy[261];
// 0x00117e58
extern __declspec(selectany) const char g_customUserAgent[] = "SAMP/0.3";
// 0x00117e9c
extern __declspec(selectany) const char g_customLogUrlsOption[] = "logurls";
// 0x00117e8c
extern __declspec(selectany) const char g_customUrlLogFormat[] = "[url 0x%X]: %s";
// 0x00117e64
extern __declspec(selectany) const char g_customNoFreeWorkerError[] = "[error] AddURLRequest: No free slots!";
// 0x00117ed8
extern __declspec(selectany) const char g_customUrlInfoError[] = "DownloadRedirect: Can't fill download info!";
// 0x00117ea4
extern __declspec(selectany) const char g_customUrlOpenError[] = "DownloadRedirect: Can't open temp file for writing!";
// 0x00140378
extern DWORD g_customCrcTable[256];
// 0x00156b44
__declspec(selectany) CCustomModels* g_customDownloadManager;
// 0x00117cfc
extern __declspec(selectany) const char g_customTemporaryPathPattern[] = "%s/%05d_%X.temp";
// 0x00117d30
extern __declspec(selectany) const char g_customDownloadWriteMode[] = "wb";
// 0x00117d34
extern __declspec(selectany) const char g_customFillDownloadError[] = "Can't fill download info for CRC: 0x%X";
// 0x00117c48
extern __declspec(selectany) const char g_customDffCachePattern[] = "%s/0x%X.dff";
// 0x00117c54
extern __declspec(selectany) const char g_customTxdCachePattern[] = "%s/0x%X.txd";
// 0x00117d60
extern __declspec(selectany) const int g_customRequestDffRpc = 181;
// 0x00117d5c
extern __declspec(selectany) const int g_customRequestTxdRpc = 182;
// 0x00117d64
extern __declspec(selectany) const int g_customRequestsCompleteRpc = 184;

// Cache mutation and manifest completion stay with the same manager class.

// 0x0000b990
void CCustomModels::ClearTransferStorage()
{
    memset(&m_Download, 0, sizeof(m_Download));
    for (int i = 0; i != 6; ++i)
        memset(&m_Workers[i], 0, sizeof(CustomModelWorker));
}

// 0x0000b9c0
DWORD CCustomModels::SanitizeCacheHost(char* output, DWORD capacity, const char* host)
{
    DWORD length = (DWORD)strlen(host);
    DWORD i = 0, written = 0;
    for (; i != length && capacity; ++i)
    {
        char c = host[i];
        if (c == '.' || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
        {
            output[written] = c;
            --capacity;
            ++written;
        }
    }
    output[written] = 0;
    return written;
}

// 0x0000ba40
void CCustomModels::Initialize()
{
    if (m_bInitialized)
        return;
    GameInitializeCustomModelInfo();
    GameRegisterCustomCollisionPlugin();
    _snprintf(m_szLocalCache, 260, g_customLocalCachePattern, ClientGetCacheDirectory());
    char host[26];
    memset(host, 0, sizeof(host));
    SanitizeCacheHost(host, 25, (const char*)((CNetGame*)g_pNetGame)->nativeState + 0x30);
    _snprintf(m_szServerCache, 260, g_customServerCachePattern, ClientGetCacheDirectory(), host, *(int*)(((CNetGame*)g_pNetGame)->nativeState + 0x235));
    if (!GameFileExists(m_szServerCache))
        CreateDirectoryA(m_szServerCache, 0);
    m_bInitialized = 1;
    m_nTransferState = 2;
}

// 0x0000bb10
bool CCustomModels::IsDffCached(DWORD hash)
{
    char path[264];
    _snprintf(path, 260, g_customDffCachePattern, m_szServerCache, hash);
    if (GameFileExists(path))
        return true;
    _snprintf(path, 260, g_customDffCachePattern, m_szLocalCache, hash);
    if (GameFileExists(path))
        return true;
    return false;
}

// 0x0000bba0
bool CCustomModels::IsTxdCached(DWORD hash)
{
    char path[264];
    _snprintf(path, 260, g_customTxdCachePattern, m_szServerCache, hash);
    if (GameFileExists(path))
        return true;
    _snprintf(path, 260, g_customTxdCachePattern, m_szLocalCache, hash);
    if (GameFileExists(path))
        return true;
    return false;
}

// 0x0000bc30
void CCustomModels::WriteDownload(CustomModelDownload* download, const void* data, DWORD length)
{
    if (!download)
        download = &m_Download;
    if (!download->file)
        return;
    download->crc = CustomModelCrc(download->crc, data, length);
    fwrite(data, 1, length, (FILE*)download->file);
    download->downloaded += length;
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 1, download->downloaded, 0, -1, 0);
}

// 0x0000bca0
int CCustomModels::FindWorkerByFile(void* file)
{
    for (int i = 0; i != 6; ++i)
        if (m_Workers[i].download.file == file)
            return i;
    return -1;
}

// 0x0000bcd0
DWORD __cdecl CustomModelDownloadWrite(void* data, DWORD size, DWORD count, void* download)
{
    CCustomModels* manager = g_customDownloadManager;
    if (manager && download)
        manager->WriteDownload((CustomModelDownload*)download, data, size * count);
    return size * count;
}

// 0x0000bd10
void CCustomModels::StopWorkers()
{
    for (int i = 0; i < 6; ++i)
        m_Workers[i].stop = 1;
    m_bWorkersStarted = 0;
}

// 0x0000bd40
bool CCustomModels::PauseReadyWorker()
{
    if (!m_bWorkersStarted)
        return false;
    for (int i = 0; i < 6; ++i)
    {
        if (m_Workers[i].enabled && !m_Workers[i].active && !m_Workers[i].paused)
        {
            m_Workers[i].paused = 1;
            return true;
        }
    }
    return false;
}

// 0x0000bd90
void CCustomModels::ResumeReadyWorker()
{
    if (!m_bWorkersStarted)
        return;
    for (int i = 0; i < 6; ++i)
    {
        if (m_Workers[i].enabled && !m_Workers[i].active && m_Workers[i].paused)
        {
            m_Workers[i].paused = 0;
            return;
        }
    }
}

// 0x0000bde0
int CCustomModels::CountReadyWorkers()
{
    int count = 0;
    for (int i = 0; i < 6; ++i)
        if (m_Workers[i].enabled && !m_Workers[i].active && !m_Workers[i].paused)
            ++count;
    return count;
}

// 0x0000beb0
DWORD CCustomModels::CountEnabledActiveWorkers()
{
    DWORD count = 0;
    for (int i = 0; i < 6; ++i)
        if (m_Workers[i].enabled && m_Workers[i].active)
            ++count;
    return count;
}

// 0x0000bf40
DWORD CCustomModels::CountEnabledPausedWorkers()
{
    DWORD count = 0;
    for (int i = 0; i < 6; ++i)
        if (m_Workers[i].enabled && m_Workers[i].paused)
            ++count;
    return count;
}

// 0x0000bfd0
bool CCustomModels::VerifyTxd(const char* filename, DWORD hash)
{
    CTxdFile file;
    if (!file.LoadFile(filename))
    {
        g_pChat->AddInfoMessage(g_customTxdVerifyError, hash, file.GetError());
        return false;
    }
    if (file.GetTextureCount() > 1024)
    {
        g_pChat->AddInfoMessage(g_customTxdCountError, hash, file.GetTextureCount());
        return false;
    }
    return true;
}

// 0x0000c0b0
DWORD CCustomModels::ParseCacheHash(const char* filename)
{
    if (filename[0] != '0' || filename[1] != 'x')
        return 0;
    char digits[12];
    strncpy(digits, filename + 2, 8);
    return strtoul(digits, 0, 16);
}

// 0x0000c100
BOOL CCustomModels::DeleteCachedDff(DWORD hash)
{
    char path[264];
    _snprintf(path, 260, g_customDeleteDffPattern, m_szServerCache, hash);
    return DeleteFileA(path);
}

// 0x0000c140
BOOL CCustomModels::DeleteCachedTxd(DWORD hash)
{
    char path[264];
    _snprintf(path, 260, g_customDeleteTxdPattern, m_szServerCache, hash);
    return DeleteFileA(path);
}

// 0x0000c180
BOOL CCustomModels::DeleteTemporaryFile(const char* filename)
{
    char path[264];
    _snprintf(path, 260, g_customDeleteTempPattern, m_szServerCache, filename);
    return DeleteFileA(path);
}

// 0x0000c1c0
BOOL CCustomModels::LoadPedModel(DWORD base, DWORD model, DWORD dffHash, DWORD txdHash)
{
    char name[28], txd[264], dff[264];
    sprintf(name, "%X", txdHash);
    sprintf(dff, "%s\\0x%X.dff", m_szServerCache, dffHash);
    if (!GameFileExists(dff))
    {
        sprintf(dff, "%s\\0x%X.dff", m_szLocalCache, dffHash);
        if (!GameFileExists(dff))
            return FALSE;
    }
    sprintf(txd, "%s\\0x%X.txd", m_szServerCache, txdHash);
    if (!GameFileExists(txd))
    {
        sprintf(txd, "%s\\0x%X.txd", m_szLocalCache, txdHash);
        if (!GameFileExists(txd))
            return FALSE;
    }
    if (GameRegisterCustomPed(base, model, name, dff, txd))
        return TRUE;
    return FALSE;
}

// 0x0000c2e0
BOOL CCustomModels::LoadObjectModel(DWORD base, DWORD model, DWORD dffHash, DWORD txdHash)
{
    char name[28], txd[264], dff[264];
    sprintf(name, "%X", txdHash);
    sprintf(dff, "%s\\0x%X.dff", m_szServerCache, dffHash);
    if (!GameFileExists(dff))
    {
        sprintf(dff, "%s\\0x%X.dff", m_szLocalCache, dffHash);
        if (!GameFileExists(dff))
            return FALSE;
    }
    sprintf(txd, "%s\\0x%X.txd", m_szServerCache, txdHash);
    if (!GameFileExists(txd))
    {
        sprintf(txd, "%s\\0x%X.txd", m_szLocalCache, txdHash);
        if (!GameFileExists(txd))
            return FALSE;
    }
    if (GameRegisterCustomObject(base, model, name, dff, txd))
        return TRUE;
    return FALSE;
}

// 0x0000c6e0
bool CCustomModels::IsDffRequested(DWORD hash)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && entry->dffHash == hash && entry->dffRequested)
            return true;
    }
    return false;
}

// 0x0000c720
bool CCustomModels::IsTxdRequested(DWORD hash)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && entry->txdHash == hash && entry->txdRequested)
            return true;
    }
    return false;
}

// 0x0000c760
void CCustomModels::AbortDownload(CustomModelDownload* download, int error, const char* detail)
{
    if (!download)
        download = &m_Download;
    if (download->file)
    {
        fclose((FILE*)download->file);
        download->file = 0;
        DeleteFileA(download->temporaryPath);
    }
    DWORD index = download->index;
    if (index < GetRecordCount())
    {
        CustomModelRecord* record = GetRecord(index);
        if (record)
            record->failed = 1;
    }
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, error, detail);
    m_nTransferState = 2;
}

// 0x0000c7e0
int CCustomModels::FindResourceIndex(BYTE type, DWORD hash)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* record = GetRecord(i);
        if (record)
        {
            if (type == 1)
            {
                if (record->dffHash == hash)
                    return (int)i;
            }
            else if (type == 2)
            {
                if (record->txdHash == hash)
                    return (int)i;
            }
        }
    }
    return -1;
}

// 0x0000c830
bool CCustomModels::FillDownloadInfo(BYTE type, DWORD hash, CustomModelDownload* download)
{
    int index = FindResourceIndex(type, hash);
    if (index < 0)
        return false;
    CustomModelRecord* record = GetRecord(index);
    memset(download, 0, 0x11e);
    download->index = index;
    download->type = type;
    download->downloaded = 0;
    download->crc = 0;
    if (type == 1)
    {
        download->hash = record->dffHash;
        download->total = record->dffSize;
    }
    else if (type == 2)
    {
        download->hash = record->txdHash;
        download->total = record->txdSize;
    }
    _snprintf(download->temporaryPath, 260, g_customTemporaryPathPattern, m_szServerCache, index, download->hash);
    return true;
}

// 0x0000c8e0
int CCustomModels::CountMissingResources()
{
    if (!m_bManifestComplete)
        return -1;
    DWORD count = GetRecordCount();
    DWORD i = 0;
    int missing = 0;
    for (; i != count; ++i)
    {
        CustomModelRecord* record = GetRecord(i);
        if (record && !record->failed)
        {
            if (record->type == 1 || (record->type == 2 && (record->virtualWorld == m_nActiveVirtualWorld || record->virtualWorld == 0xffffffff)))
                if (!record->dffCached || !record->txdCached)
                    ++missing;
        }
    }
    return missing;
}

// 0x0000c950
bool CCustomModels::HasEarlierResourceRequest(int endIndex, DWORD hash)
{
    if (!m_bManifestComplete)
        return false;
    for (int i = 0; i < endIndex; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry)
        {
            if (entry->dffHash == hash && entry->dffPending)
                return true;
            if (entry->txdHash == hash && entry->txdPending)
                return true;
        }
    }
    return false;
}

// 0x0000c9b0
int CCustomModels::MarkResourceRequests()
{
    if (!m_bManifestComplete)
        return -1;
    DWORD index = 0, pending = 0, count = GetRecordCount();
    if (count)
    {
        do
        {
            CustomModelRecord* entry = GetRecord(index);
            if ((entry->type == 1 || (entry->type == 2 && (entry->virtualWorld == m_nActiveVirtualWorld || entry->virtualWorld == 0xffffffff))) && !entry->failed)
            {
                if (!entry->dffCached)
                {
                    entry->dffPending = 1;
                    if (!HasEarlierResourceRequest((int)index, entry->dffHash))
                        ++pending;
                }
                if (!entry->txdCached)
                {
                    entry->txdPending = 1;
                    if (!HasEarlierResourceRequest((int)index, entry->txdHash))
                        ++pending;
                }
            }
            count = GetRecordCount();
        }
        while (++index != count);
    }
    return (int)pending;
}

// 0x0000ca40
bool CCustomModels::HasResourceHash(DWORD hash)
{
    if (!m_bManifestComplete)
        return true;
    int count = GetRecordCount();
    for (int i = 0; i < count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && (entry->dffHash == hash || entry->txdHash == hash))
            return true;
    }
    return false;
}

// 0x0000ca90
void CCustomModels::PurgeUnusedCache()
{
    char temp[264], dff[264], txd[264];
    const char* directory = m_szServerCache;
    _snprintf(temp, 260, g_customFindTempPattern, directory);
    _snprintf(dff, 260, g_customFindDffPattern, directory);
    _snprintf(txd, 260, g_customFindTxdPattern, directory);
    WIN32_FIND_DATAA file;
    HANDLE search = FindFirstFileA(temp, &file);
    if (search != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (!(file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                DeleteTemporaryFile(file.cFileName);
        }
        while (FindNextFileA(search, &file));
        FindClose(search);
    }
    search = FindFirstFileA(dff, &file);
    if (search != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (!(file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            {
                DWORD hash = ParseCacheHash(file.cFileName);
                if (hash && !HasResourceHash(hash))
                    DeleteCachedDff(hash);
            }
        }
        while (FindNextFileA(search, &file));
        FindClose(search);
    }
    search = FindFirstFileA(txd, &file);
    if (search != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (!(file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
            {
                DWORD hash = ParseCacheHash(file.cFileName);
                if (hash && !HasResourceHash(hash))
                    DeleteCachedTxd(hash);
            }
        }
        while (FindNextFileA(search, &file));
        FindClose(search);
    }
}

// 0x0000cbf0
void CCustomModels::RefreshCachedResources()
{
    if (!m_bManifestComplete)
        return;
    DWORD count = GetRecordCount(), index = 0;
    if (count)
        do
        {
            CustomModelRecord* entry = GetRecord(index);
            if (entry->type == 1 || (entry->type == 2 && (entry->virtualWorld == m_nActiveVirtualWorld || entry->virtualWorld == 0xffffffff)))
            {
                if (!entry->dffCached && IsDffCached(entry->dffHash))
                    entry->dffCached = 1;
                if (!entry->txdCached && IsTxdCached(entry->txdHash))
                    entry->txdCached = 1;
            }
            count = GetRecordCount();
        }
        while (++index != count);
    PurgeUnusedCache();
}

// 0x0000cc80
bool CCustomModels::IsPedEntry(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; i++)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry->model == model && entry->type == 1)
            return true;
    }
    return false;
}

// 0x0000ccc0
bool CCustomModels::IsObjectEntry(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; i++)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry->model == model && entry->type == 2)
            return true;
    }
    return false;
}

// 0x0000cd00
BYTE CCustomModels::GetLoadedFlag(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; i++)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry->model == model)
            return entry->loaded;
    }
    return 0;
}

// 0x0000cd40
void CCustomModels::ReleaseObjectEntry(int model)
{
    (void)model;
}

// 0x0000cd50
void CCustomModels::ProcessDelayedReleases()
{
    DWORD count = GetRecordCount(), index = 0;
    if (count)
        do
        {
            CustomModelRecord* entry = GetRecord(index);
            if (entry->loaded && entry->releasePending)
            {
                DWORD delay = entry->releaseDelay;
                if (!delay)
                {
                    GameCleanupModelAndTxd(entry->model);
                    entry->releasePending = 0;
                    entry->loaded = 0;
                }
                else
                {
                    entry->releaseDelay = delay - 1;
                }
            }
            count = GetRecordCount();
        }
        while (++index != count);
}

// 0x0000cdb0
DWORD CCustomModels::GetObjectDffHash(int model)
{
    DWORD count = GetRecordCount(), index = 0;
    if (count)
        do
        {
            CustomModelRecord* entry = GetRecord(index);
            if (entry && entry->model == model && entry->type == 2)
                return entry->dffHash;
        }
        while (++index != count);
    return 0;
}

// 0x0000cdf0
DWORD CCustomModels::GetObjectTextureHash(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && entry->model == model && entry->type == 2)
            return entry->txdHash;
    }
    return 0;
}

// 0x0000ce30
BOOL CCustomModels::DoesExist(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; i++)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry->model == model && entry->type == 1)
        {
            if (!LoadPedModel(entry->baseModel, entry->model, entry->dffHash, entry->txdHash))
                return FALSE;
            entry->releasePending = 0;
            entry->loaded = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0000ce90
BOOL CCustomModels::LoadObjectEntry(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; i++)
    {
        CustomModelRecord* entry = GetRecord(i);
        // This method alone has the observed null-record guard.
        if (entry && entry->model == model && entry->type == 2)
        {
            if (!entry->dffCached || !entry->txdCached)
                return FALSE;
            if (!LoadObjectModel(entry->baseModel, entry->model, entry->dffHash, entry->txdHash))
                return FALSE;
            entry->releasePending = 0;
            entry->loaded = 1;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0000cf00
BYTE CCustomModels::GetObjectFirstHour(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && entry->model == model && entry->type == 2)
            return entry->firstHour;
    }
    return 0;
}

// 0x0000cf40
BYTE CCustomModels::GetObjectLastHour(int model)
{
    DWORD count = GetRecordCount();
    for (DWORD i = 0; i != count; ++i)
    {
        CustomModelRecord* entry = GetRecord(i);
        if (entry && entry->model == model && entry->type == 2)
            return entry->lastHour;
    }
    return 0;
}

// 0x0000d030
void CCustomModels::SetExpectedRecordCount(DWORD count)
{
    m_nExpectedRecords = count;
    if (GetRecordCount() == count)
    {
        m_bManifestComplete = 1;
        RefreshCachedResources();
        if (!m_nTransferState)
            m_nTransferState = 2;
    }
}

// 0x0000d070
void CCustomModels::ProcessCompressedChunk(BYTE stage, DWORD unpackedLength, const void* data, DWORD length)
{
    BYTE properties[5] = {0x5d, 0, 0, 1, 0}, output[4096];
    DWORD outputLength = 4096;
    if (unpackedLength > 4096)
        return;
    DWORD& compressed = m_nCompressedLength;
    if (compressed + length > 4096)
        return;
    memcpy(m_CompressedData + compressed, data, length);
    compressed += length;
    if (stage == 2)
    {
        int result = LzmaUncompress(output, (size_t*)&outputLength, m_CompressedData, (SizeT*)&compressed, properties, 5);
        if (result != 0 && result != 6)
        {
            AbortDownload(0, 5001, 0);
            compressed = 0;
            return;
        }
        WriteDownload(0, output, unpackedLength);
        m_nUnpackedBytes += unpackedLength;
        m_nPackedBytes += m_nCompressedLength;
        m_nCompressedLength = 0;
    }
    else if (stage != 1)
        AbortDownload(0, 5002, 0);
}

// 0x0000d1c0
BOOL CCustomModels::BeginDirectDownload(BYTE type, DWORD hash)
{
    if (!FillDownloadInfo(type, hash, &m_Download))
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_customFillDownloadError, hash);
        return FALSE;
    }
    m_nCompressedLength = 0;
    m_Download.file = fopen(m_Download.temporaryPath, g_customDownloadWriteMode);
    if (!m_Download.file)
        return FALSE;
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->UpdateRecord(m_Download.type, m_Download.hash, 0, 0, m_Download.total, -1, 0);
    m_nTransferState = 1;
    return TRUE;
}

// 0x0000d270
BOOL CCustomModels::RequestResource(DWORD index, BYTE type, DWORD hash, DWORD size)
{
    (void)index;
    (void)size;
    if (!g_pNetGame)
        return FALSE;
    if (!*(DWORD*)(g_renderDownloadWindow->nativeState + 0x28))
        g_renderDownloadWindow->Show(MarkResourceRequests());
    RakNet::BitStream stream;
    stream.Write(hash);
    if (type == 1)
        (*(RakClientInterface**)(((CNetGame*)g_pNetGame)->nativeState + 0x2c))->RPC(const_cast<int*>(&g_customRequestDffRpc), &stream, (PacketPriority)1, (PacketReliability)9, 0, false);
    else if (type == 2)
        (*(RakClientInterface**)(((CNetGame*)g_pNetGame)->nativeState + 0x2c))->RPC(const_cast<int*>(&g_customRequestTxdRpc), &stream, (PacketPriority)1, (PacketReliability)9, 0, false);
    m_nTransferState = 1;
    PauseReadyWorker();
    return TRUE;
}

// 0x0000d390
void CCustomModels::Process()
{
    if (m_nTransferState != 2 || m_bRequestsComplete || !m_bManifestComplete)
        return;
    if (m_bWorkersStarted && !CountReadyWorkers())
        return;
    DWORD count = GetRecordCount(), index = 0;
    if (count)
        do
        {
            CustomModelRecord* entry = GetRecord(index);
            if (entry && entry->failed != 1 && (entry->type == 1 || (entry->type == 2 && (entry->virtualWorld == m_nActiveVirtualWorld || entry->virtualWorld == 0xffffffff))))
            {
                if (!entry->dffCached)
                {
                    if (IsDffCached(entry->dffHash))
                        entry->dffCached = 1;
                    else if (!IsDffRequested(entry->dffHash))
                    {
                        RequestResource(index, 1, entry->dffHash, entry->dffSize);
                        entry->dffRequested = 1;
                        return;
                    }
                }
                if (!entry->txdCached)
                {
                    if (IsTxdCached(entry->txdHash))
                        entry->txdCached = 1;
                    else if (!IsTxdRequested(entry->txdHash))
                    {
                        RequestResource(index, 2, entry->txdHash, entry->txdSize);
                        entry->txdRequested = 1;
                        return;
                    }
                }
            }
            count = GetRecordCount();
        }
        while (++index != count);
    if (m_bManifestComplete && MarkResourceRequests() <= 0)
    {
        m_bRequestsComplete = 1;
        RakNet::BitStream stream;
        stream.Write(true);
        if (g_pNetGame)
            (*(RakClientInterface**)(((CNetGame*)g_pNetGame)->nativeState + 0x2c))->RPC(const_cast<int*>(&g_customRequestsCompleteRpc), &stream, (PacketPriority)1, (PacketReliability)9, 0, false);
    }
}

// 0x0000d550
DWORD CCustomModels::AddRecord(DWORD index, const CustomModelRecord* record)
{
    CustomModelRecord* copy = (CustomModelRecord*)calloc(1, 94);
    int base = record->baseModel;
    if (base < 0 || base > 20000)
        return 0xffffffff;
    memcpy(copy, record, 94);
    SetRecord(index, copy);
    return index;
}

// 0x0000d5a0
DWORD CCustomModels::DeleteRecord(DWORD index)
{
    CustomModelRecord* record = GetRecord(index);
    if (record)
    {
        free(record);
        RemoveRecord(index);
        return index;
    }
    return 0xffffffff;
}

// 0x0000d890
CCustomModels::CCustomModels()
{
    m_bInitialized = 0;
    memset(m_szServerCache, 0, 261);
    m_nTransferState = 0;
    m_bManifestComplete = 0;
    m_bStop = 0;
    m_bRequestsComplete = 0;
    m_nExpectedRecords = 0;
    m_nActiveVirtualWorld = 0;
    ClearTransferStorage();
    m_nUnpackedBytes = 0;
    m_nPackedBytes = 0;
    m_bWorkersStarted = 0;
}

// 0x0000da80
bool CCustomModels::VerifyDff(const char* filename, DWORD hash)
{
    CDffFile file;
    if (!file.LoadFile(filename))
    {
        g_pChat->AddInfoMessage(g_customDffVerifyError, hash, file.error);
        return false;
    }
    if (!file.ReadFrames())
    {
        g_pChat->AddInfoMessage(g_customDffParseError, hash, file.error, file.detail);
        return false;
    }
    if (!file.ReadGeometries())
    {
        g_pChat->AddInfoMessage(g_customDffParseError, hash, file.error, file.detail);
        return false;
    }
    return true;
}

// 0x0000dbd0
void CCustomModels::FinishDownload(CustomModelDownload* download)
{
    if (!download)
        download = &m_Download;
    CustomModelRecord* record = GetRecord(download->index);
    if (download->file)
    {
        fclose((FILE*)download->file);
        download->file = 0;
    }
    if (download->downloaded != download->total)
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_customDownloadSizeError, download->hash, download->downloaded, download->total);
        DeleteFileA(download->temporaryPath);
        record->failed = 1;
        if (g_renderDownloadWindow)
            g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, 100, 0);
        m_nTransferState = 2;
        return;
    }
    if (download->crc != download->hash)
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_customDownloadCrcError, download->hash, download->crc);
        DeleteFileA(download->temporaryPath);
        record->failed = 1;
        if (g_renderDownloadWindow)
            g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, 101, 0);
        m_nTransferState = 2;
        return;
    }
    char destination[264];
    if (download->type == 1)
    {
        if (!VerifyDff(download->temporaryPath, download->hash))
        {
            DeleteFileA(download->temporaryPath);
            record->failed = 1;
            if (g_renderDownloadWindow)
                g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, 102, 0);
            m_nTransferState = 2;
            return;
        }
    }
    else if (download->type == 2)
    {
        if (!VerifyTxd(download->temporaryPath, download->hash))
        {
            DeleteFileA(download->temporaryPath);
            record->failed = 1;
            if (g_renderDownloadWindow)
                g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, 103, 0);
            m_nTransferState = 2;
            return;
        }
    }
    else
    {
        DeleteFileA(download->temporaryPath);
        record->failed = 1;
        if (g_renderDownloadWindow)
            g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 3, download->downloaded, 0, 104, 0);
        m_nTransferState = 2;
        return;
    }
    if (download->type == 1)
        _snprintf(destination, 260, g_customDffCachePattern, m_szServerCache, download->hash);
    else if (download->type == 2)
        _snprintf(destination, 260, g_customTxdCachePattern, m_szServerCache, download->hash);
    MoveFileA(download->temporaryPath, destination);
    if (download->type == 1)
        record->dffCached = 1;
    else if (download->type == 2)
        record->txdCached = 1;
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->UpdateRecord(download->type, download->hash, 4, download->downloaded, 0, -1, 0);
    m_nTransferState = 2;
}

// 0x0000de60
BOOL __cdecl CustomModelFetchUrl(CustomModelWorker* worker, const char* proxy)
{
    CURL* curl = curl_easy_init();
    if (!curl)
        return FALSE;
    worker->failed = 0;
    worker->result = 0;
    curl_easy_setopt(curl, (CURLoption)10002, worker->url);
    curl_easy_setopt(curl, (CURLoption)10102, g_netEmptyShoppingSubsection);
    curl_easy_setopt(curl, (CURLoption)10018, g_customUserAgent);
    curl_easy_setopt(curl, (CURLoption)43, 1L);
    curl_easy_setopt(curl, (CURLoption)20011, CustomModelDownloadWrite);
    curl_easy_setopt(curl, (CURLoption)10001, &worker->download);
    curl_easy_setopt(curl, (CURLoption)45, 1L);
    if (proxy && strlen(proxy))
        curl_easy_setopt(curl, (CURLoption)10004, proxy);
    CURLcode result = curl_easy_perform(curl);
    if (result)
    {
        worker->failed = 1;
        worker->result = result;
    }
    curl_easy_cleanup(curl);
    if (worker->failed)
    {
        const char* detail = curl_easy_strerror(result);
        g_customDownloadManager->AbortDownload(&worker->download, (int)worker->result, detail);
    }
    else
        g_customDownloadManager->FinishDownload(&worker->download);
    return TRUE;
}

// 0x0000df90
void __cdecl CustomModelDownloadThread(void* argument)
{
    const char* proxy = CustomModelGetProxy();
    curl_global_init(3);
    CustomModelWorker* worker = (CustomModelWorker*)argument;
    while (!worker->stop)
    {
        if (worker->active)
        {
            CustomModelFetchUrl(worker, proxy);
            worker->active = 0;
        }
        Sleep(1);
    }
    curl_global_cleanup();
    worker->enabled = 0;
}

// 0x0000dff0
bool CCustomModels::StartWorkers()
{
    for (int i = 0; i < 6; ++i)
    {
        if (m_Workers[i].enabled)
            continue;
        m_Workers[i].thread = (DWORD)_beginthread(CustomModelDownloadThread, 0, &m_Workers[i]);
        if (m_Workers[i].thread == 0xffffffff)
        {
            m_Workers[i].enabled = 0;
            m_Workers[i].failed = 1;
            m_Workers[i].result = 0xffffffff;
            return false;
        }
        m_Workers[i].id = i + 1;
        m_Workers[i].enabled = 1;
        m_Workers[i].stop = 0;
        m_Workers[i].active = 0;
        m_Workers[i].failed = 0;
        m_Workers[i].result = 0xffffffff;
        memset(m_Workers[i].url, 0, 257);
        memset(&m_Workers[i].download, 0, 0x11e);
    }
    m_bWorkersStarted = 1;
    return true;
}

// 0x0000e0a0
void CCustomModels::QueueUrl(CustomModelDownload* download, const char* url)
{
    if (g_pChat && g_pConfig && g_pConfig->GetIntValue(g_customLogUrlsOption))
        g_pChat->AddInfoMessage(g_customUrlLogFormat, download->hash, url);
    g_customDownloadManager = this;
    if (!m_bWorkersStarted)
        StartWorkers();
    for (int i = 0; i < 6; ++i)
    {
        if (m_Workers[i].enabled && !m_Workers[i].active)
        {
            m_Workers[i].download = *download;
            strncpy(m_Workers[i].url, url, 256);
            m_Workers[i].active = 1;
            m_Workers[i].paused = 0;
            return;
        }
    }
    if (g_pChat)
        g_pChat->AddDebugMessage(g_customNoFreeWorkerError);
}

// 0x0000e180
void CCustomModels::BeginUrlDownload(BYTE type, DWORD hash, const char* url)
{
    CustomModelDownload download;
    if (!FillDownloadInfo(type, hash, &download))
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_customUrlInfoError);
        return;
    }
    m_nCompressedLength = 0;
    download.file = fopen(download.temporaryPath, g_customDownloadWriteMode);
    if (!download.file)
    {
        if (g_pChat)
            g_pChat->AddDebugMessage(g_customUrlOpenError);
        return;
    }
    QueueUrl(&download, url);
    if (g_renderDownloadWindow)
        g_renderDownloadWindow->UpdateRecord(download.type, download.hash, 0, 0, download.total, -1, 0);
    m_nTransferState = 1;
    if (CountReadyWorkers() > 0)
        m_nTransferState = 2;
}

// 0x0000e280
// Unreferenced in samp.dll; kept there because it links /OPT:NOREF.
DWORD __fastcall OfficialUnused_0000e280(const BYTE* object)
{
    return *(const DWORD*)(object + 0x48);
}

