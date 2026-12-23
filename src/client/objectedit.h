#ifndef SAMP_OBJECT_EDIT_H
#define SAMP_OBJECT_EDIT_H
#include <d3dx9.h>
#include "game/entity.h"
enum ObjectEditTarget
{
    OBJECT_EDIT_TARGET_NONE,
    OBJECT_EDIT_TARGET_OBJECT,
    OBJECT_EDIT_TARGET_ATTACHED
};
enum ObjectEditMode
{
    OBJECT_EDIT_MODE_POSITION,
    OBJECT_EDIT_MODE_ROTATION,
    OBJECT_EDIT_MODE_SCALE
};
enum ObjectEditButton
{
    OBJECT_EDIT_BUTTON_NONE = -1,
    OBJECT_EDIT_BUTTON_X_AXIS = 0,
    OBJECT_EDIT_BUTTON_Y_AXIS = 1,
    OBJECT_EDIT_BUTTON_Z_AXIS = 2,
    OBJECT_EDIT_BUTTON_POSITION = 3,
    OBJECT_EDIT_BUTTON_ROTATION = 4,
    OBJECT_EDIT_BUTTON_SCALE = 5,
    OBJECT_EDIT_BUTTON_SAVE = 10
};
#pragma pack(push, 1)
class CObjectEdit
{
public:
    // 0x00017d40
    WORD GetObjectId();
    SIZE buttonSize;
    // Screen areas of the buttons, in the order they are tested against the cursor.
    RECT xAxisButton, yAxisButton, zAxisButton;
    RECT positionButton, rotationButton, scaleButton, saveButton;
    DWORD target; // OBJECT_EDIT_TARGET_...
    DWORD mode;   // OBJECT_EDIT_MODE_...
    BOOL enabled;
    BOOL controlsVisible;
    WORD objectId;
    int attachedIndex;
    BOOL isPlayerObject;
    CVector rotation;
    DWORD lastTick;
    bool attached;
    bool dragging;
    // How mouse movement maps to each axis: inverted, and up/down instead of left/right.
    BYTE axisReversed[3];
    POINT mouse;
    POINT dragStart;
    DWORD axisVertical[3];
    CMatrix dragMatrix;
    IDirect3DDevice9* device;
    ID3DXLine* line;
    ID3DXFont *smallFont, *largeFont;
    DWORD hoveredButton; // OBJECT_EDIT_BUTTON_...
    // 0x00002e70
    BOOL IsEnabled() { return enabled; }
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
