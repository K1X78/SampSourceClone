#ifndef SAMP_OBJECT_EDIT_H
#define SAMP_OBJECT_EDIT_H
#include <d3dx9.h>
class CMatrix;
struct CVector;
#pragma pack(push, 1)
class CObjectEdit
{
public:
    // 0x00017850
    WORD GetObjectId();
    BYTE unknown00[0x78];
    DWORD unknown78, unknown7c, unknown80, unknown84;
    WORD objectId;
    BYTE unknown8a[0x14];
    DWORD lastTick;
    BYTE flags[5], unknowna7[0x5c];
    IDirect3DDevice9* device;
    ID3DXLine* line;
    ID3DXFont *smallFont, *largeFont;
    DWORD unknown113;
    const char* GetMaxSizeChar();
    // Selector is an axis (0..2), not a boolean font selector.
    const char* GetRenderChar(int axis);
    // Descriptive names for native rectangle helpers.
    void CenterButtonRect(RECT* out, const POINT* center);
    void ClearButtonRect(RECT* out);
    void EnterEditObject(WORD id, BOOL playerObject);
    void EnterEditAttachedObject(int index);
    // Descriptive name; rectangle is passed by value (native RET20).
    void DrawButton(int processType, RECT rect);
    BOOL RenderControlsForObject(const CMatrix* matrix, float axisSize);
    // Native forwarding entry to RenderControlsForObject.
    BOOL RenderControls(const CMatrix* matrix, float axisSize);
    float WorldToScreen(const CVector* position, float* screen);
    int RenderAxes(const CMatrix* matrix, float axisSize);
    void TryChangeProcessType();
    void SetEditMode(int mode);
    void ResetMousePos();
    void ApplyChanges(int axis, float difference);
    void ApplyObjectChanges(int axis, float difference);
    void ApplyAttachedChanges(int axis, float difference);
    void ProcessMouseMove();
    void SendAttachedEditEndNotification(int status);
    void SendEditEndNotification(int status);
    BOOL MsgProc(UINT message, WPARAM wparam, LPARAM lparam);
    void Disable(BOOL send);
    CObjectEdit(IDirect3DDevice9* device);
    void Render();
};
#pragma pack(pop)
typedef char ObjectEditExtent[(sizeof(CObjectEdit) == 0x117) ? 1 : -1];
// Descriptive helper name. Output stores may alias, and API failures are ignored.
void __cdecl ObjectEditBuildCursorRay(float rayLength, CVector* origin, CVector* end);
extern const float g_cursorRayUnsignedBias;
extern const char g_objectEditGlyphMax[4];
extern const char g_objectEditGlyphXPosition[4];
extern const char g_objectEditGlyphXRotation[4];
extern const char g_objectEditGlyphXScale[4];
extern const char g_objectEditGlyphYPosition[4];
extern const char g_objectEditGlyphYRotation[4];
extern const char g_objectEditGlyphYScale[4];
extern const char g_objectEditGlyphZPosition[4];
extern const char g_objectEditGlyphZRotation[4];
extern const char g_objectEditGlyphZScale[4];
extern const char g_objectEditGlyphDefault[4];
extern const char g_objectEditGlyphScale[4];
extern const char g_objectEditGlyphSave[4];
extern const float g_objectEditDistanceScale;
extern const int g_objectEditRpc;
extern const int g_objectEditAttachedRpc;
#endif
