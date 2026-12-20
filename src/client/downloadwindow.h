#ifndef SAMP_DOWNLOAD_WINDOW_H
#define SAMP_DOWNLOAD_WINDOW_H
#include <stdlib.h>
#include <windows.h>
#include "recordarray.h"
struct IDirect3DDevice9;
class CDXUTDialog;
#pragma pack(push, 1)
// Packed native per-download record; semantic names are descriptive.
struct DownloadRecord
{
    DWORD row;
    BYTE type;
    DWORD id;
    BYTE status;
    DWORD downloaded, total;
};
typedef char NativeDownloadRecordExtent[(sizeof(DownloadRecord) == 18) ? 1 : -1];
class CDownloadWindow : public CRecordArray<DownloadRecord*>
{
public:
    BYTE nativeState[0x258];
    int FindRecord(DWORD id);
    void ClearRecords();
    void UpdateRecord(BYTE type, DWORD id, BYTE status, DWORD downloaded, DWORD total, int error, const char* detail);
    void Hide();
    CDownloadWindow(IDirect3DDevice9* device);
    // Native name retained; also lays out the dialog and list control.
    void ResetFonts();
    void GetRect(RECT* out);
    // Descriptive name; parameter is copied verbatim to native state +250.
    void Show(DWORD mode);
    void Draw();
    void ResetDialogControls(CDXUTDialog* dialog);
};
#pragma pack(pop)
typedef char NativeDownloadWindowExtent[(sizeof(CDownloadWindow) == 0x260) ? 1 : -1];
extern const char g_downloadWindowTitle[18];
extern const char g_downloadModel[6];
extern const char g_downloadTexture[8];
extern const char g_downloadIdFormat[5];
extern const char g_downloadZeroFormat[4];
extern const char g_downloadPercentFormat[7];
extern const char g_downloadDetailFormat[21];
extern const char g_downloadErrorFormat[24];
extern const char g_downloadCompleteFormat[15];
extern const char g_downloadCaptionFormat[38];
extern const float g_downloadKilobytesPerByte;
#endif
