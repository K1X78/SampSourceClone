#ifndef SAMP_CUSTOM_MODEL_ADDRESS_INTERFACE_H
#define SAMP_CUSTOM_MODEL_ADDRESS_INTERFACE_H
#include <stddef.h>
#include <windows.h>
#include "recordarray.h"
#pragma pack(push, 1)
struct CustomModelDownload
{
    void* file;
    BYTE type;
    DWORD downloaded, total, crc, hash, index;
    char temporaryPath[261];
};
struct CustomModelWorker
{
    DWORD id;
    BYTE active, paused, enabled, stop;
    DWORD thread;
    char url[257];
    BYTE failed;
    DWORD result;
    CustomModelDownload download;
};
// One entry of the server's model manifest.
struct CustomModelRecord
{
    BYTE dffCached, txdCached;
    BYTE dffPending, txdPending;
    BYTE dffRequested, txdRequested;
    BYTE failed;
    // 1 is a ped, 2 an object.
    BYTE type;
    DWORD virtualWorld;
    int baseModel, model;
    char opaque14[50];
    DWORD dffHash, txdHash, dffSize, txdSize;
    BYTE firstHour, lastHour;
    BYTE loaded, releasePending;
    DWORD releaseDelay;
};
#pragma pack(pop)
typedef char NativeCustomRecordExtent[(sizeof(CustomModelRecord) == 94) ? 1 : -1];
typedef char NativeCustomRecordHashOffset[(offsetof(CustomModelRecord, dffHash) == 0x46) ? 1 : -1];
typedef char NativeCustomDownloadExtent[(sizeof(CustomModelDownload) == 0x11e) ? 1 : -1];
typedef char NativeCustomWorkerExtent[(sizeof(CustomModelWorker) == 0x230) ? 1 : -1];
typedef char NativeCustomWorkerDownloadOffset[(offsetof(CustomModelWorker, download) == 0x112) ? 1 : -1];
typedef char NativeCustomWorkerFailureOffset[(offsetof(CustomModelWorker, failed) == 0x10d) ? 1 : -1];
#pragma pack(push, 1)
class CCustomModels : public CRecordArray<CustomModelRecord*>
{
public:
    // Reloads the live record count after each entry; null entries are unchecked.
    void ProcessDelayedReleases();
    // First matching type-2 record, skipping null records; raw DFF hash at +46.
    DWORD GetObjectDffHash(int model);
    // 0x0000cf90
    DWORD CountEnabledActiveWorkers();
    DWORD CountEnabledPausedWorkers();

    // 0x00008200
    DWORD GetActiveVirtualWorld() { return m_nActiveVirtualWorld; }
    // Unchanged worlds retain both completion/stop flags.
    // 0x00017820
    void SetActiveVirtualWorld(DWORD world);
    // 0x00008210
    BYTE GetStopFlag() { return m_bStop; }
    // 0x0000e400
    void RequestStop()
    {
        m_bStop = 1;
        StopWorkers();
    }

    BYTE m_bInitialized;
    char m_szServerCache[261], m_szLocalCache[261];
    // 1 while a transfer runs, 2 when the next one may start.
    DWORD m_nTransferState;
    DWORD m_nActiveVirtualWorld;
    DWORD m_nExpectedRecords;
    BYTE m_bManifestComplete, m_bRequestsComplete, m_bStop;
    CustomModelDownload m_Download;
    BYTE m_CompressedData[4096];
    DWORD m_nCompressedLength;
    BYTE m_bWorkersStarted;
    CustomModelWorker m_Workers[6];
    DWORD m_nUnpackedBytes, m_nPackedBytes;
    void ProcessCompressedChunk(BYTE stage, DWORD unpackedLength, const void* data, DWORD length);
    bool VerifyDff(const char* filename, DWORD hash);
    bool VerifyTxd(const char* filename, DWORD hash);
    void FinishDownload(CustomModelDownload* download);
    bool StartWorkers();
    void QueueUrl(CustomModelDownload* download, const char* url);
    void BeginUrlDownload(BYTE type, DWORD hash, const char* url);
    int FindResourceIndex(BYTE type, DWORD hash);
    bool FillDownloadInfo(BYTE type, DWORD hash, CustomModelDownload* download);
    // Null download selects the embedded descriptor at222.
    void WriteDownload(CustomModelDownload* download, const void* data, DWORD length);
    void AbortDownload(CustomModelDownload* download, int error, const char* detail);
    BOOL BeginDirectDownload(BYTE type, DWORD hash);
    // Includes null-file matches; does not check slot flags.
    int FindWorkerByFile(void* file);
    int CountMissingResources();
    DWORD SanitizeCacheHost(char* output, DWORD capacity, const char* host);
    void Initialize();
    // Eight copied digits are deliberately not explicitly terminated.
    DWORD ParseCacheHash(const char* filename);
    BOOL DeleteCachedDff(DWORD hash);
    BOOL DeleteCachedTxd(DWORD hash);
    BOOL DeleteTemporaryFile(const char* filename);
    // Disabled manifests deliberately report every hash as present.
    bool HasResourceHash(DWORD hash);
    void PurgeUnusedCache();
    void RefreshCachedResources();
    void SetExpectedRecordCount(DWORD count);
    CCustomModels();
    // Clears transfer/worker storage only; neither frees nor clears the record array.
    void ClearTransferStorage();
    // Allocates before validation; invalid base IDs deliberately leak that allocation.
    DWORD AddRecord(DWORD index, const CustomModelRecord* record);
    DWORD DeleteRecord(DWORD index);
    // Signals six workers; does not join threads or free their storage.
    void StopWorkers();
    void ResumeReadyWorker();
    bool IsDffCached(DWORD hash);
    bool IsTxdCached(DWORD hash);
    bool PauseReadyWorker();
    int CountReadyWorkers();
    bool IsDffRequested(DWORD hash);
    bool IsTxdRequested(DWORD hash);
    // Index and size are deliberately unused by the native request body.
    BOOL RequestResource(DWORD index, BYTE type, DWORD hash, DWORD size);
    void Process();
    // Descriptive request bookkeeping; neither method starts a transfer itself.
    bool HasEarlierResourceRequest(int endIndex, DWORD hash);
    // Returns-1 while disabled; marks flags and counts resources not requested by earlier entries.
    int MarkResourceRequests();
    // Native is deliberately a bare RET4; no object unload is performed here.
    void ReleaseObjectEntry(int model);
    // Descriptive query names follow observed record type bytes 1 and 2.
    bool IsPedEntry(int model);
    bool IsObjectEntry(int model);
    // Returns the raw record byte, not a normalized boolean.
    BYTE GetLoadedFlag(int model);
    // Native DoesExist has loading side effects for type-1 entries.
    BOOL DoesExist(int model);
    // Raw time bytes of first matching type-2 record; null records skipped.
    BYTE GetObjectFirstHour(int model);
    BYTE GetObjectLastHour(int model);
    // First matching type-2 record, skipping null records; raw TXD hash at +4A.
    DWORD GetObjectTextureHash(int model);
    BOOL LoadObjectEntry(int model);
    // ECX is this; four DWORD stack arguments, callee pops 16 bytes.
    BOOL LoadPedModel(DWORD base, DWORD model, DWORD dffHash, DWORD txdHash);
    BOOL LoadObjectModel(DWORD base, DWORD model, DWORD dffHash, DWORD txdHash);
};
#pragma pack(pop)
typedef char NativeCustomModelsExtent[(sizeof(CCustomModels) == 0x206d) ? 1 : -1];
extern CCustomModels* g_customModels;
extern const char g_customDffCachePattern[];
extern const char g_customTxdCachePattern[];
extern const int g_customRequestDffRpc;
extern const int g_customRequestTxdRpc;
extern const int g_customRequestsCompleteRpc;
extern const char g_customDeleteDffPattern[];
extern const char g_customDeleteTxdPattern[];
extern const char g_customDeleteTempPattern[];
extern const char g_customFindTempPattern[];
extern const char g_customFindDffPattern[];
extern const char g_customFindTxdPattern[];
extern const char g_customServerCachePattern[];
extern const char g_customLocalCachePattern[];
extern DWORD g_customCrcTable[256];
DWORD __cdecl CustomModelCrc(DWORD seed, const void* data, DWORD length);
// Native loops on FILE EOF flag, without an ferror escape.
DWORD __cdecl CustomModelFileCrc(const char* filename);
extern CCustomModels* g_customDownloadManager;
DWORD __cdecl CustomModelDownloadWrite(void* data, DWORD size, DWORD count, void* download);
extern const char g_customTemporaryPathPattern[];
extern const char g_customDownloadWriteMode[];
extern const char g_customFillDownloadError[];
extern const char g_customDownloadReadMode[];
extern const char g_customDownloadSizeError[];
extern const char g_customDownloadCrcError[];
BOOL __cdecl CustomModelFetchUrl(CustomModelWorker* worker, const char* proxy);
void __cdecl CustomModelDownloadThread(void* worker);
const char* CustomModelGetProxy();
extern char g_customProxy[261];
extern const char g_customUserAgent[];
extern const char g_customLogUrlsOption[];
extern const char g_customUrlLogFormat[];
extern const char g_customNoFreeWorkerError[];
extern const char g_customUrlInfoError[];
extern const char g_customUrlOpenError[];
// Descriptive interfaces for observed model-info prefixes; not complete classes.
BOOL GameFileExists(const char* path);
BOOL GameRegisterCustomPed(int base, int model, const char* name, const char* dff, const char* txd);
BOOL GameRegisterCustomObject(int base, int model, const char* name, const char* dff, const char* txd);
void* GameClonePedModelInfo(int base, int model);
void* GameCloneObjectModelInfo(int base, int model);
bool GameAttachModelTxd(int model, const char* name, const char* path);
void* GameLoadPedDff(const char* path);
BOOL GameLoadObjectDff(const char* path, int model);
void __stdcall GamePublishPedClump(int model, void* clump);
int GameTxdAdd(const char* name);
DWORD GameTxdLoad(int index, const char* path);
void __stdcall GameSetModelTxd(int model, int index);
void* GameRwStreamOpen(int type, int access, const void* data);
BOOL GameRwStreamClose(void* stream, void* data);
BOOL GameRwFindChunk(void* stream, DWORD type, DWORD* length, DWORD* version);
void* GameRwReadClump(void* stream);
DWORD GameLoadAtomicStream(void* stream, int model);
void __stdcall GameSetModelField8(int model, WORD value);
BOOL __stdcall GameIsObjectModelInfo(void* info);
extern DWORD g_gameLoadingCustomModel;
#endif
