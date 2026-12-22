#ifndef SAMP_HELPDIALOG_H
#define SAMP_HELPDIALOG_H
#include <windows.h>
struct IDirect3DDevice9;
class CHelpDialog
{
public:
    IDirect3DDevice9* device;
    CHelpDialog(IDirect3DDevice9* device);
    void Show();
};
extern const char g_helpDialogTitle[12];
extern const char g_helpDialogText[420];
extern const char g_helpDialogButton[3];
#endif
