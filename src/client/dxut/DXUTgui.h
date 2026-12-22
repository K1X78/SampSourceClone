//--------------------------------------------------------------------------------------
// File: DXUTgui.h
//
// Desc: 
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------
#pragma once
#ifndef DXUT_GUI_H
#define DXUT_GUI_H

#include <usp10.h>
#include <dimm.h>


//--------------------------------------------------------------------------------------
// Defines and macros 
//--------------------------------------------------------------------------------------
#define EVENT_BUTTON_CLICKED                0x0101
#define EVENT_COMBOBOX_SELECTION_CHANGED    0x0201
#define EVENT_RADIOBUTTON_CHANGED           0x0301
#define EVENT_CHECKBOX_CHANGED              0x0401
#define EVENT_SLIDER_VALUE_CHANGED          0x0501
#define EVENT_EDITBOX_STRING                0x0601
// EVENT_EDITBOX_CHANGE is sent when the listbox content changes
// due to user input.
#define EVENT_EDITBOX_CHANGE                0x0602
#define EVENT_LISTBOX_ITEM_DBLCLK           0x0701
// EVENT_LISTBOX_SELECTION is fired off when the selection changes in
// a single selection list box.
#define EVENT_LISTBOX_SELECTION             0x0702


//--------------------------------------------------------------------------------------
// Forward declarations
//--------------------------------------------------------------------------------------
class CDXUTDialogResourceManager;
class CDXUTControl;
class CDXUTButton;
class CDXUTStatic;
class CDXUTCheckBox;
class CDXUTRadioButton;
class CDXUTComboBox;
class CDXUTSlider;
class CDXUTEditBox;
class CDXUTIMEEditBox;
class CDXUTListBox;
class CDXUTScrollBar;
struct CDXUTStaticDL;
class CDXUTListBoxDL;
class CDXUTElement;
struct DXUTElementHolder;
struct DXUTTextureNode;
struct DXUTFontNode;
typedef VOID (CALLBACK *PCALLBACKDXUTGUIEVENT) ( UINT nEvent, int nControlID, CDXUTControl* pControl, void* pUserContext );
void ClientRefreshGuiFonts();


//--------------------------------------------------------------------------------------
// Enums for pre-defined control types
//--------------------------------------------------------------------------------------
enum DXUT_CONTROL_TYPE 
{ 
    DXUT_CONTROL_BUTTON, 
    DXUT_CONTROL_STATIC, 
    DXUT_CONTROL_CHECKBOX,
    DXUT_CONTROL_RADIOBUTTON,
    DXUT_CONTROL_COMBOBOX,
    DXUT_CONTROL_SLIDER,
    DXUT_CONTROL_EDITBOX,
    DXUT_CONTROL_IMEEDITBOX,
    DXUT_CONTROL_LISTBOX,
    DXUT_CONTROL_SCROLLBAR,
};

enum DXUT_CONTROL_STATE
{
    DXUT_STATE_NORMAL = 0,
    DXUT_STATE_DISABLED,
    DXUT_STATE_HIDDEN,
    DXUT_STATE_FOCUS,
    DXUT_STATE_MOUSEOVER,
    DXUT_STATE_PRESSED,
};

#define MAX_CONTROL_STATES 6

struct DXUTBlendColor
{
    // 0x00085E90
    void Init( D3DCOLOR defaultColor, D3DCOLOR disabledColor = D3DCOLOR_ARGB(200, 128, 128, 128), D3DCOLOR hiddenColor = 0 );
    // 0x00085F40
    void Blend( UINT iState, float fElapsedTime, float fRate = 0.7f );
    
    D3DCOLOR  States[ MAX_CONTROL_STATES ]; // Modulate colors for all possible control states
    D3DXCOLOR Current;
};


//-----------------------------------------------------------------------------
// Contains all the display tweakables for a sub-control
//-----------------------------------------------------------------------------
class CDXUTElement
{
public:
    // 0x00086010
    void SetTexture( UINT iTexture, RECT* prcTexture, D3DCOLOR defaultTextureColor = D3DCOLOR_ARGB(255, 255, 255, 255) );
    // 0x00086060
    void SetFont( UINT iFont, D3DCOLOR defaultFontColor = D3DCOLOR_ARGB(255, 255, 255, 255), DWORD dwTextFormat = DT_CENTER | DT_VCENTER );

    
    void Refresh();
    
    UINT iTexture;          // Index of the texture for this Element 
    UINT iFont;             // Index of the font for this Element
    DWORD dwTextFormat;     // The format argument to DrawText 

    RECT rcTexture;         // Bounding rect of this element on the composite texture
    
    DXUTBlendColor TextureColor;
    DXUTBlendColor FontColor;
};


//-----------------------------------------------------------------------------
// All controls must be assigned to a dialog, which handles
// input and rendering for the controls.
//-----------------------------------------------------------------------------
class CDXUTDialog
{
public:
    CDXUTDialog();
    ~CDXUTDialog();

    // Need to call this now
    void Init( CDXUTDialogResourceManager* pManager );

    // Windows message handler
    bool MsgProc( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

    // Control creation
    HRESULT AddStatic( int ID, const char* strText, int x, int y, int width, int height, bool bIsDefault=false, CDXUTStaticDL** ppCreated=NULL );
    HRESULT AddButton( int ID, LPCWSTR strText, int x, int y, int width, int height, UINT nHotkey=0, bool bIsDefault=false, CDXUTButton** ppCreated=NULL );
    HRESULT AddCheckBox( int ID, const char* strText, int x, int y, int width, int height, bool bChecked=false, UINT nHotkey=0, bool bIsDefault=false, CDXUTCheckBox** ppCreated=NULL );
    HRESULT AddRadioButton( int ID, UINT nButtonGroup, const char* strText, int x, int y, int width, int height, bool bChecked=false, UINT nHotkey=0, bool bIsDefault=false, CDXUTRadioButton** ppCreated=NULL );
    HRESULT AddComboBox( int ID, int x, int y, int width, int height, UINT nHotKey=0, bool bIsDefault=false, CDXUTComboBox** ppCreated=NULL );
    HRESULT AddSlider( int ID, int x, int y, int width, int height, int min=0, int max=100, int value=50, bool bIsDefault=false, CDXUTSlider** ppCreated=NULL );
    HRESULT AddEditBox( int ID, const char* strText, int x, int y, int width, int height, bool bIsDefault=false, CDXUTEditBox** ppCreated=NULL );
    HRESULT AddIMEEditBox( int ID, LPCWSTR strText, int x, int y, int width, int height, bool bIsDefault=false, CDXUTIMEEditBox** ppCreated=NULL );
    // 0x00090b30
    HRESULT AddIMEEditBox(int ID, const char* strText, int x, int y, int width, int height, bool bIsDefault = false, CDXUTIMEEditBox** ppCreated = NULL);
    HRESULT AddListBox( int ID, int x, int y, int width, int height, DWORD dwStyle=0, CDXUTListBoxDL** ppCreated=NULL );
    HRESULT AddControl( CDXUTControl* pControl );
    HRESULT InitControl( CDXUTControl* pControl );

    // Control retrieval
    // No standalone native entry in samp.dll.
    CDXUTStatic*      GetStatic( int ID ) { return (CDXUTStatic*) GetControl( ID, DXUT_CONTROL_STATIC ); }
    // No standalone native entry in samp.dll.
    CDXUTButton*      GetButton( int ID ) { return (CDXUTButton*) GetControl( ID, DXUT_CONTROL_BUTTON ); }
    // No standalone native entry in samp.dll.
    CDXUTCheckBox*    GetCheckBox( int ID ) { return (CDXUTCheckBox*) GetControl( ID, DXUT_CONTROL_CHECKBOX ); }
    // No standalone native entry in samp.dll.
    CDXUTRadioButton* GetRadioButton( int ID ) { return (CDXUTRadioButton*) GetControl( ID, DXUT_CONTROL_RADIOBUTTON ); }
    // No standalone native entry in samp.dll.
    CDXUTComboBox*    GetComboBox( int ID ) { return (CDXUTComboBox*) GetControl( ID, DXUT_CONTROL_COMBOBOX ); }
    // 0x000710b0
    // samp.dll 0x100710B0 is outside the reference inventory; no standalone native entry.
    CDXUTSlider*      GetSlider( int ID ) { return (CDXUTSlider*) GetControl( ID, DXUT_CONTROL_SLIDER ); }
    // No standalone native entry in samp.dll.
    CDXUTEditBox*     GetEditBox( int ID ) { return (CDXUTEditBox*) GetControl( ID, DXUT_CONTROL_EDITBOX ); }
    // No standalone native entry in samp.dll.
    CDXUTIMEEditBox*  GetIMEEditBox( int ID ) { return (CDXUTIMEEditBox*) GetControl( ID, DXUT_CONTROL_IMEEDITBOX ); }
    // No standalone native entry in samp.dll.
    CDXUTListBox*     GetListBox( int ID ) { return (CDXUTListBox*) GetControl( ID, DXUT_CONTROL_LISTBOX ); }

    CDXUTControl* GetControl( int ID );
    CDXUTControl* GetControl( int ID, UINT nControlType );
    CDXUTControl* GetControlAtPoint( POINT pt );

    bool GetControlEnabled( int ID );
    void SetControlEnabled( int ID, bool bEnabled );

    void ClearRadioButtonGroup( UINT nGroup );
    void ClearComboBox( int ID );

    // Access the default display Elements used when adding new controls
    HRESULT       SetDefaultElement( UINT nControlType, UINT iElement, CDXUTElement* pElement );
    CDXUTElement* GetDefaultElement( UINT nControlType, UINT iElement );

    // Methods called by controls
    void SendEvent( UINT nEvent, bool bTriggeredByUser, CDXUTControl* pControl );
    void RequestFocus( CDXUTControl* pControl );

    // Render helpers
    HRESULT DrawRect( RECT* pRect, D3DCOLOR color );
    HRESULT DrawPolyLine( POINT* apPoints, UINT nNumPoints, D3DCOLOR color );
    HRESULT DrawSprite( CDXUTElement* pElement, RECT* prcDest );
    HRESULT CalcTextRect( const char* strText, CDXUTElement* pElement, RECT* prcDest, int nCount = -1 );
    HRESULT CalcTextRect( LPCWSTR strText, CDXUTElement* pElement, RECT* prcDest, int nCount = -1 );
    HRESULT DrawText( LPCWSTR strText, CDXUTElement* pElement, RECT* prcDest, bool bShadow = false, int nCount = -1 );
    // 0x0008cae0
    HRESULT DrawTextA(const char* text, CDXUTElement* element, RECT* rect, bool shadow = false, int count = -1);

    // Attributes
    // 0x00060d10
    // samp.dll 0x10060D10 is outside the reference inventory; no standalone native entry.
    bool GetVisible() { return m_bVisible; }
    // 0x00002cb0
    // samp.dll 0x10002CB0 is outside the reference inventory; no standalone native entry.
    void SetVisible( bool bVisible ) { m_bVisible = bVisible; }
    // No standalone native entry in samp.dll.
    bool GetMinimized() { return m_bMinimized; }
    // No standalone native entry in samp.dll.
    void SetMinimized( bool bMinimized ) { m_bMinimized = bMinimized; }
    // No standalone native entry in samp.dll.
    void SetBackgroundColors( D3DCOLOR colorAllCorners ) { SetBackgroundColors( colorAllCorners, colorAllCorners, colorAllCorners, colorAllCorners ); }
    void SetBackgroundColors( D3DCOLOR colorTopLeft, D3DCOLOR colorTopRight, D3DCOLOR colorBottomLeft, D3DCOLOR colorBottomRight );
    // 0x0006a100
    // samp.dll 0x1006A100 is outside the reference inventory; no standalone native entry.
    void EnableCaption( bool bEnable ) { m_bCaption = bEnable; }
    // 0x0006a110
    // samp.dll 0x1006A110 is outside the reference inventory; no standalone native entry.
    int GetCaptionHeight() const { return m_nCaptionHeight; }
    // 0x0006a120
    // samp.dll 0x1006A120 is outside the reference inventory; no standalone native entry.
    void SetCaptionHeight( int nHeight ) { m_nCaptionHeight = nHeight; }
    // samp.dll RVA: unknown (SDK wide compatibility facade; no standalone native entry)
    // No standalone native entry in samp.dll.
    void SetCaptionText( const WCHAR * text ) {
        m_wszCaption[0] = 0;
        WideCharToMultiByte(CP_ACP, 0, text, -1, m_wszCaption, 256, 0, 0);
        m_wszCaption[255] = 0;
    }
    // 0x0006a130
    void SetCaptionText( const char* text ) { strcpy( m_wszCaption, text ); }
    // No standalone native entry in samp.dll.
    void GetLocation( POINT &Pt ) const { Pt.x = m_x; Pt.y = m_y; }
    // 0x00002cc0
    // samp.dll 0x10002CC0 is outside the reference inventory; no standalone native entry.
    void SetLocation( int x, int y ) { m_x = x; m_y = y; }
    // No standalone native entry in samp.dll.
    void SetSize( int width, int height ) { m_width = width; m_height = height;  }
    // 0x00002ce0
    // samp.dll 0x10002CE0 is outside the reference inventory; no standalone native entry.
    int GetWidth() { return m_width; }
    // 0x00002cf0
    // samp.dll 0x10002CF0 is outside the reference inventory; no standalone native entry.
    int GetHeight() { return m_height; }

    void SetNextDialog( CDXUTDialog* pNextDialog );

    // No standalone native entry in samp.dll.
    static void SetRefreshTime( float fTime ){ s_fTimeRefresh = fTime; }

    static CDXUTControl* GetNextControl( CDXUTControl* pControl );
    static CDXUTControl* GetPrevControl( CDXUTControl* pControl );

    void RemoveControl( int ID );
    void RemoveAllControls();

    // Sets the callback used to notify the app of control events
    void SetCallback( PCALLBACKDXUTGUIEVENT pCallback, void* pUserContext = NULL );
    // No standalone native entry in samp.dll.
    void EnableNonUserEvents( bool bEnable ) { m_bNonUserEvents = bEnable; }
    // 0x0006a150
    // samp.dll 0x1006A150 is outside the reference inventory; no standalone native entry.
    void EnableKeyboardInput( bool bEnable ) { m_bKeyboardInput = bEnable; }
    // 0x0006a160
    // samp.dll 0x1006A160 is outside the reference inventory; no standalone native entry.
    void EnableMouseInput( bool bEnable ) { m_bMouseInput = bEnable; }

    // Device state notification
    void Refresh();
    HRESULT OnRender( float fElapsedTime );    

    // Shared resource access. Indexed fonts and textures are shared among
    // all the controls.
    HRESULT       SetFont( UINT index, LPCWSTR strFaceName, LONG height, LONG weight );
    HRESULT SetFont(UINT index, const char* face, LONG height, LONG weight);
    DXUTFontNode* GetFont( UINT index );

    HRESULT          SetTexture( UINT index, LPCWSTR strFilename );
    HRESULT SetTexture(UINT index, const char* filename);
    DXUTTextureNode* GetTexture( UINT index );

    // No standalone native entry in samp.dll.
    CDXUTDialogResourceManager* GetManager() { return m_pManager; }

    static void ClearFocus();
    void FocusDefaultControl();

    bool m_bNonUserEvents;
    bool m_bKeyboardInput;
    bool m_bMouseInput;

private:
    int m_nDefaultControlID;

    static double s_fTimeRefresh;
    double m_fTimeLastRefresh;

    // Initialize default Elements
    void InitFont();
    friend void ClientRefreshGuiFonts();
    void InitDefaultElements();

    // Windows message handlers
    void OnMouseMove( POINT pt );
    void OnMouseUp( POINT pt );

    // Control events
    bool OnCycleFocus( bool bForward );

    static CDXUTControl* s_pControlFocus;        // The control which has focus
    static CDXUTControl* s_pControlPressed;      // The control currently pressed

    CDXUTControl* m_pControlMouseOver;           // The control which is hovered over

    bool m_bVisible;
    bool m_bCaption;
    bool m_bMinimized;
    char m_wszCaption[256]; // Native ANSI caption at +0x16.

    int m_x;
    int m_y;
    int m_width;
    int m_height;
    int m_nCaptionHeight;

    D3DCOLOR m_colorTopLeft;
    D3DCOLOR m_colorTopRight;
    D3DCOLOR m_colorBottomLeft;
    D3DCOLOR m_colorBottomRight;

    CDXUTDialogResourceManager* m_pManager;
    PCALLBACKDXUTGUIEVENT m_pCallbackEvent;
    void* m_pCallbackEventUserContext;

    friend class NativeTextureProbe;

    CGrowableArray< int > m_Textures;   // Index into m_TextureCache;
    friend class NativeDialogProbe;
    friend class NativeFontManagerProbe;
    CGrowableArray< int > m_Fonts;      // Index into m_FontCache;

    CGrowableArray< CDXUTControl* > m_Controls;
    friend class NativeThemeProbe;
    CGrowableArray< DXUTElementHolder* > m_DefaultElements;

    CDXUTElement m_CapElement;  // Element for the caption

    CDXUTDialog* m_pNextDialog;
    CDXUTDialog* m_pPrevDialog;
};


//--------------------------------------------------------------------------------------
// Structs for shared resources
//--------------------------------------------------------------------------------------
struct DXUTTextureNode
{
    char strFilename[MAX_PATH]; // Native texture node +0x104 pointer.
    IDirect3DTexture9* pTexture;
    DWORD dwWidth;
    DWORD dwHeight;
};

struct DXUTFontNode
{
    char strFace[MAX_PATH]; // Native font node is ANSI even with UTF-16 edit buffers.
    ID3DXFont* pFont;
    LONG  nHeight;
    LONG  nWeight;
};


//-----------------------------------------------------------------------------
// Manages shared resources of dialogs
//-----------------------------------------------------------------------------
class CDXUTDialogResourceManager
{
public:
    CDXUTDialogResourceManager();
    ~CDXUTDialogResourceManager();

    HRESULT     OnCreateDevice( LPDIRECT3DDEVICE9 pd3dDevice );
    HRESULT     OnResetDevice();
    void        OnLostDevice();
    void        OnDestroyDevice();
    bool        MsgProc( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );
    
    int AddFont( LPCWSTR strFaceName, LONG height, LONG weight );
    int AddFont(const char* face, LONG height, LONG weight);
    // Descriptive name; the original lexical name is unknown.
    int UpdateFont(UINT index, const char* face, LONG height, LONG weight);
    friend class NativeFontManagerProbe;
    friend class NativeDialogProbe;
    friend class CDXUTDialog;
    int AddTexture( LPCWSTR strFilename );
    int AddTexture(const char* filename);
    friend class NativeTextureProbe;

    // No standalone native entry in samp.dll.
    DXUTFontNode*     GetFontNode( int iIndex )     { return m_FontCache.GetAt( iIndex ); };
    // No standalone native entry in samp.dll.
    DXUTTextureNode*  GetTextureNode( int iIndex )  { return m_TextureCache.GetAt( iIndex ); };
    // No standalone native entry in samp.dll.
    IDirect3DDevice9* GetD3DDevice()                { return m_pd3dDevice; }

    // Shared between all dialogs
    IDirect3DStateBlock9* m_pStateBlock;
    ID3DXSprite*          m_pSprite;          // Sprite used for drawing

protected:
    CGrowableArray< DXUTTextureNode* > m_TextureCache;   // Shared textures
    CGrowableArray< DXUTFontNode* > m_FontCache;         // Shared fonts
    
    IDirect3DDevice9* m_pd3dDevice;

    // Resource creation helpers
    HRESULT CreateFont( UINT index );
    HRESULT CreateTexture( UINT index );
};


//-----------------------------------------------------------------------------
// Base class for controls
//-----------------------------------------------------------------------------
class CDXUTControl
{
public:
    // 0x0008DCC0
    CDXUTControl( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTControl();

    // 0x0008DD10

    // samp.dll 0x1008DD10 is outside the reference inventory; no standalone native entry.
    virtual HRESULT OnInit() { return S_OK; }
    virtual void Refresh();
    // 0x0008DD20
    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime ) { };

    // Windows message handler
    // 0x0008DD30
    // samp.dll 0x1008DD30 is outside the reference inventory; no standalone native entry.
    virtual bool MsgProc( UINT uMsg, WPARAM wParam, LPARAM lParam ) { return false; }

    // 0x0008DD40

    // samp.dll 0x1008DD40 is outside the reference inventory; no standalone native entry.
    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam ) { return false; }
    // 0x0008DD50
    // samp.dll 0x1008DD50 is outside the reference inventory; no standalone native entry.
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam ) { return false; }

    // 0x0008DD60

    // samp.dll 0x1008DD60 is outside the reference inventory; no standalone native entry.
    virtual bool CanHaveFocus() { return false; }
    // 0x000840D0
    // samp.dll 0x100840D0 is outside the reference inventory; no standalone native entry.
    virtual void OnFocusIn() { m_bHasFocus = true; }
    // 0x000840E0
    // samp.dll 0x100840E0 is outside the reference inventory; no standalone native entry.
    virtual void OnFocusOut() { m_bHasFocus = false; }
    // 0x0008DD70
    // samp.dll 0x1008DD70 is outside the reference inventory; no standalone native entry.
    virtual void OnMouseEnter() { m_bMouseOver = true; }
    // 0x0008DD80
    // samp.dll 0x1008DD80 is outside the reference inventory; no standalone native entry.
    virtual void OnMouseLeave() { m_bMouseOver = false; }
    // 0x0008DD90
    // samp.dll 0x1008DD90 is outside the reference inventory; no standalone native entry.
    virtual void OnHotkey() {}

    // 0x0008DDA0

    // samp.dll 0x1008DDA0 is outside the reference inventory; no standalone native entry.
    virtual BOOL ContainsPoint( POINT pt ) { return PtInRect( &m_rcBoundingBox, pt ); }

    // 0x0008DDC0

    // samp.dll 0x1008DDC0 is outside the reference inventory; no standalone native entry.
    virtual void SetEnabled( bool bEnabled ) { m_bEnabled = bEnabled; }
    // 0x0008DDD0
    // samp.dll 0x1008DDD0 is outside the reference inventory; no standalone native entry.
    virtual bool GetEnabled() { return m_bEnabled; }
    // 0x0008DDE0
    // samp.dll 0x1008DDE0 is outside the reference inventory; no standalone native entry.
    virtual void SetVisible( bool bVisible ) { m_bVisible = bVisible; }
    // 0x0008DDF0
    // samp.dll 0x1008DDF0 is outside the reference inventory; no standalone native entry.
    virtual bool GetVisible() { return m_bVisible; }

    // samp.dll RVA: unknown (inline field accessor; standalone DL type binding not established)

    // No standalone native entry in samp.dll.
    UINT GetType() const { return m_Type; }

    // samp.dll RVA: unknown (inline field accessor; standalone DL type binding not established)

    // No standalone native entry in samp.dll.
    int  GetID() const { return m_ID; }
    // samp.dll RVA: unknown (identical entries 0x00049ED0/0x00084110; typed native entry not uniquely established)
    // No standalone native entry in samp.dll.
    void SetID( int ID ) { m_ID = ID; }

    // 0x000848A0
    // 0x00066B00

    // samp.dll 0x10066B00 is outside the reference inventory; no standalone native entry.
    void SetLocation( int x, int y ) { m_x = x; m_y = y; UpdateRects(); }
    // 0x00066B20
    // samp.dll 0x10066B20 is outside the reference inventory; no standalone native entry.
    void SetSize( int width, int height ) { m_width = width; m_height = height; UpdateRects(); }

    // 0x00084120

    // samp.dll 0x10084120 is outside the reference inventory; no standalone native entry.
    void SetHotkey( UINT nHotkey ) { m_nHotkey = nHotkey; }
    // samp.dll RVA: unknown (inline field accessor; standalone DL type binding not established)
    // No standalone native entry in samp.dll.
    UINT GetHotkey() { return m_nHotkey; }

    // samp.dll RVA: unknown (inline SDK accessor; standalone native entry not established)

    // No standalone native entry in samp.dll.
    void SetUserData( void *pUserData ) { m_pUserData = pUserData; }
    // samp.dll RVA: unknown (inline SDK accessor; standalone native entry not established)
    // No standalone native entry in samp.dll.
    void *GetUserData() const { return m_pUserData; }


    virtual void SetTextColor( D3DCOLOR Color );
    // 0x00069270
    // samp.dll 0x10069270 is outside the reference inventory; no standalone native entry.
    CDXUTElement* GetElement( UINT iElement ) { return m_Elements[iElement]; }
    HRESULT SetElement( UINT iElement, CDXUTElement* pElement);

    bool m_bVisible;                // Shown/hidden flag
    bool m_bMouseOver;              // Mouse pointer is above control
    bool m_bHasFocus;               // Control has input focus
    bool m_bIsDefault;              // Is the default control

    // Size, scale, and positioning members
    int m_x, m_y;
    int m_width, m_height;

    // These members are set by the container
    CDXUTDialog* m_pDialog;    // Parent container
    UINT m_Index;              // Index within the control list
    
    CGrowableArray< CDXUTElement* > m_Elements;  // All display elements

protected:
    virtual void UpdateRects();

    int  m_ID;                 // ID number
    DXUT_CONTROL_TYPE m_Type;  // Control type, set once in constructor  
    UINT m_nHotkey;            // Virtual key code for this control's hotkey
    void *m_pUserData;         // Data associated with this control that is set by user.
    
    bool m_bEnabled;           // Enabled/disabled flag
    
    RECT m_rcBoundingBox;      // Rectangle defining the active region of the control
};


//-----------------------------------------------------------------------------
// Contains all the display information for a given control type
//-----------------------------------------------------------------------------
struct DXUTElementHolder
{
    UINT nControlType;
    UINT iElement;

    CDXUTElement Element;
};


//-----------------------------------------------------------------------------
// Static control
//-----------------------------------------------------------------------------
class CDXUTStatic : public CDXUTControl
{
public:
    CDXUTStatic( CDXUTDialog *pDialog = NULL );

    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    // No standalone native entry in samp.dll.
    virtual BOOL ContainsPoint( POINT pt ) { return false; }

    HRESULT GetTextCopy( LPSTR strDest, UINT bufferCount );
    // No standalone native entry in samp.dll.
    LPCSTR GetText() { return m_strText; }
    HRESULT SetText( LPCSTR strText );


protected:
    CHAR m_strText[MAX_PATH * 2];   // Window text
};


//-----------------------------------------------------------------------------
// Button control
//-----------------------------------------------------------------------------
class CDXUTButton : public CDXUTStatic
{
public:
    CDXUTButton( CDXUTDialog *pDialog = NULL );

    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    // No standalone native entry in samp.dll.
    virtual void OnHotkey() { m_pDialog->RequestFocus( this ); m_pDialog->SendEvent( EVENT_BUTTON_CLICKED, true, this ); }
    
    // No standalone native entry in samp.dll.
    virtual BOOL ContainsPoint( POINT pt ) { return PtInRect( &m_rcBoundingBox, pt ); }
    // No standalone native entry in samp.dll.
    virtual bool CanHaveFocus() { return (m_bVisible && m_bEnabled); }

    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );

protected:
    bool m_bPressed;
};

// Native ANSI controls share the established packed SDK base, not its wide text.
struct CDXUTStaticDL : CDXUTControl
{
    char text[260];
    CDXUTStaticDL(CDXUTDialog* parent);
#if _MSC_VER >= 1400
    virtual ~CDXUTStaticDL();
#endif
    virtual void Render(IDirect3DDevice9* device, float elapsed);
    virtual BOOL ContainsPoint(POINT point);
    HRESULT SetText(const char* text);
};
class CDXUTButtonDL : public CDXUTStaticDL
{
    friend class CDXUTDialogDL;

protected:
    // samp.dll's ANSI check box, radio button and combo box derive from this button.
    CDXUTButtonDL(CDXUTDialog* parent);

public:
    bool pressed;
#if _MSC_VER >= 1400
    virtual ~CDXUTButtonDL();
#endif
    virtual void Render(IDirect3DDevice9* device, float elapsed);
    virtual bool HandleKeyboard(UINT message, WPARAM wparam, LPARAM lparam);
    virtual bool HandleMouse(UINT message, POINT point, WPARAM wparam, LPARAM lparam);
    virtual bool CanHaveFocus();
    virtual void OnHotkey();
    virtual BOOL ContainsPoint(POINT point);
};


//-----------------------------------------------------------------------------
// CheckBox control
//-----------------------------------------------------------------------------
class CDXUTCheckBox : public CDXUTButtonDL
{
public:
    CDXUTCheckBox( CDXUTDialog *pDialog = NULL );
    // The SDK leaves this destructor implicit; samp.dll emits it as jmp ~CDXUTControl.
    // 0x0008e180 thunk to 0x0008de00
    // 0x00090d00 scalar deleting destructor
#if _MSC_VER >= 1400
    virtual ~CDXUTCheckBox() {}
#endif

    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    // 0x0008e150
    virtual void OnHotkey() { m_pDialog->RequestFocus( this ); SetCheckedInternal( !m_bChecked, true ); }

    virtual BOOL ContainsPoint( POINT pt ); 
    virtual void UpdateRects(); 

    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );

    // No standalone native entry in samp.dll.
    bool GetChecked() { return m_bChecked; }
    // No standalone native entry in samp.dll.
    void SetChecked( bool bChecked ) { SetCheckedInternal( bChecked, false ); }
    
protected:
    virtual void SetCheckedInternal( bool bChecked, bool bFromInput );

    bool m_bChecked;
    RECT m_rcButton;
    RECT m_rcText;
};


//-----------------------------------------------------------------------------
// RadioButton control
//-----------------------------------------------------------------------------
class CDXUTRadioButton : public CDXUTCheckBox
{
public:
    CDXUTRadioButton( CDXUTDialog *pDialog = NULL );
    // The SDK leaves this destructor implicit; samp.dll emits it as jmp ~CDXUTControl.
    // 0x00090d40 thunk to 0x0008de00
    // 0x00090d20 scalar deleting destructor
#if _MSC_VER >= 1400
    virtual ~CDXUTRadioButton() {}
#endif

    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    // 0x0008e2b0
    virtual void OnHotkey() { m_pDialog->RequestFocus( this ); SetCheckedInternal( true, true, true ); }
    
    // No standalone native entry in samp.dll.
    void SetChecked( bool bChecked, bool bClearGroup=true ) { SetCheckedInternal( bChecked, bClearGroup, false ); }
    // No standalone native entry in samp.dll.
    void SetButtonGroup( UINT nButtonGroup ) { m_nButtonGroup = nButtonGroup; }
    // No standalone native entry in samp.dll.
    UINT GetButtonGroup() { return m_nButtonGroup; }
    
protected:
    virtual void SetCheckedInternal( bool bChecked, bool bClearGroup, bool bFromInput );
    UINT m_nButtonGroup;
};


//-----------------------------------------------------------------------------
// Scrollbar control
//-----------------------------------------------------------------------------
class CDXUTScrollBar : public CDXUTControl
{
    friend class CDXUTListBoxDL;
public:
    // 0x0008E750
    CDXUTScrollBar( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTScrollBar();


    virtual bool    HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool    HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );


    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    virtual void    UpdateRects();


    void SetTrackRange( int nStart, int nEnd );
    // 0x00066B40
    // samp.dll 0x10066B40 is outside the reference inventory; no standalone native entry.
    int GetTrackPos() { return m_nPosition; }
    // 0x00066B50
    // 0x00084DA0
    // samp.dll emits this inline once, in chatwindow.cpp's object, for CChat::PageUp and PageDown.
    void SetTrackPos( int nPosition ) { m_nPosition = nPosition; Cap(); UpdateThumbRect(); }
    // 0x00084190
    // samp.dll 0x10084190 is outside the reference inventory; no standalone native entry.
    int GetPageSize() { return m_nPageSize; }
    // 0x00066B70
    // samp.dll 0x10066B70 is outside the reference inventory; no standalone native entry.
    void SetPageSize( int nPageSize ) { m_nPageSize = nPageSize; Cap(); UpdateThumbRect(); }


    void Scroll( int nDelta );    // Scroll by nDelta items (plus or minus)
    void ShowItem( int nIndex );  // Ensure that item nIndex is displayed, scroll if necessary

protected:
    // ARROWSTATE indicates the state of the arrow buttons.
    // CLEAR            No arrow is down.
    // CLICKED_UP       Up arrow is clicked.
    // CLICKED_DOWN     Down arrow is clicked.
    // HELD_UP          Up arrow is held down for sustained period.
    // HELD_DOWN        Down arrow is held down for sustained period.
    enum ARROWSTATE { CLEAR, CLICKED_UP, CLICKED_DOWN, HELD_UP, HELD_DOWN };

    void UpdateThumbRect();
    void Cap();  // Clips position at boundaries. Ensures it stays within legal range.

    bool m_bShowThumb;
    RECT m_rcUpButton;
    RECT m_rcDownButton;
    RECT m_rcTrack;
    RECT m_rcThumb;
    int m_nPosition;  // Position of the first displayed item
    int m_nPageSize;  // How many items are displayable in one page
    int m_nStart;     // First item
    int m_nEnd;       // The index after the last item
    POINT m_LastMouse;// Last mouse position
    ARROWSTATE m_Arrow; // State of the arrows
    double m_dArrowTS;  // Timestamp of last arrow event.
};


//-----------------------------------------------------------------------------
// ListBox control
//-----------------------------------------------------------------------------
struct DXUTListBoxItem
{
    WCHAR strText[256];
    void*  pData;

    RECT  rcActive;
    bool  bSelected;
};

class CDXUTListBox : public CDXUTControl
{
public:
    CDXUTListBox( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTListBox();

    // No standalone native entry in samp.dll.
    virtual HRESULT OnInit() { return m_pDialog->InitControl( &m_ScrollBar ); }
    // No standalone native entry in samp.dll.
    virtual bool    CanHaveFocus() { return (m_bVisible && m_bEnabled); }
    virtual bool    HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool    HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );

    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    virtual void    UpdateRects();

    // No standalone native entry in samp.dll.
    DWORD GetStyle() const { return m_dwStyle; }
    // No standalone native entry in samp.dll.
    int GetSize() const { return m_Items.GetSize(); }
    // No standalone native entry in samp.dll.
    void SetStyle( DWORD dwStyle ) { m_dwStyle = dwStyle; }
    // No standalone native entry in samp.dll.
    void SetScrollBarWidth( int nWidth ) { m_nSBWidth = nWidth; UpdateRects(); }
    // No standalone native entry in samp.dll.
    void SetBorder( int nBorder, int nMargin ) { m_nBorder = nBorder; m_nMargin = nMargin; }
    HRESULT AddItem( const WCHAR *wszText, void *pData );
    HRESULT InsertItem( int nIndex, const WCHAR *wszText, void *pData );
    void RemoveItem( int nIndex );
    void RemoveItemByText( WCHAR *wszText );
    void RemoveItemByData( void *pData );
    void RemoveAllItems();

    DXUTListBoxItem *GetItem( int nIndex );
    int GetSelectedIndex( int nPreviousSelected = -1 );
    // No standalone native entry in samp.dll.
    DXUTListBoxItem *GetSelectedItem( int nPreviousSelected = -1 ) { return GetItem( GetSelectedIndex( nPreviousSelected ) ); }
    void SelectItem( int nNewIndex );

    enum STYLE { MULTISELECTION = 1 };

protected:
    RECT m_rcText;      // Text rendering bound
    RECT m_rcSelection; // Selection box bound
    CDXUTScrollBar m_ScrollBar;
    int m_nSBWidth;
    int m_nBorder;
    int m_nMargin;
    int m_nTextHeight;  // Height of a single line of text
    DWORD m_dwStyle;    // List box style
    int m_nSelected;    // Index of the selected item for single selection list box
    int m_nSelStart;    // Index of the item where selection starts (for handling multi-selection)
    bool m_bDrag;       // Whether the user is dragging the mouse to select

    CGrowableArray< DXUTListBoxItem* > m_Items;
};

#include <stddef.h>
#pragma pack(push, 1)
struct DXUTListBoxItemDL
{
    char text[257];
    char subitems[3][129];
    void* data;
    RECT activeRect;
    bool selected;
    DWORD color;
    bool flag;
};

class CDXUTListBoxDL : public CDXUTControl
{
    typedef char ScrollPositionOffset[(offsetof(CDXUTScrollBar, m_nPosition) == 0x8e) ? 1 : -1];
    typedef char ScrollArrowOffset[(offsetof(CDXUTScrollBar, m_dArrowTS) == 0xaa) ? 1 : -1];
    friend class CDialog;

public:
    int columnCount;
    int columnWidths[3];
    CDXUTScrollBar scrollBar;
    RECT textRect, selectionRect;
    int scrollBarWidth, border, margin, textHeight;
    DWORD style;
    int selected, selectionStart;
    bool drag;
    CGrowableArray<DXUTListBoxItemDL*> items;
    // Native column accessors are unchecked, including negative indices.
    void SetColumnCount(int value) { columnCount = value; }
    // 0x0006ee80
    int GetColumnCount() { return columnCount; }
    void SetColumnWidth(int column, int value) { columnWidths[column] = value; }
    // 0x0006ee90
    int GetColumnWidth(int column) { return columnWidths[column]; }
    // 0x0006ee70
    int GetBorder() { return border; }
    CDXUTListBoxDL(CDXUTDialog* parent);
    virtual ~CDXUTListBoxDL();
    virtual void Render(IDirect3DDevice9* device, float elapsed);
    virtual bool HandleKeyboard(UINT message, WPARAM wparam, LPARAM lparam);
    virtual bool HandleMouse(UINT message, POINT point, WPARAM wparam, LPARAM lparam);
    virtual void UpdateRects();
    virtual HRESULT OnInit();
    virtual bool CanHaveFocus();
    HRESULT AddItem(const char* text, void* data, int row);
    // Unlike AddItem, native insertion leaves subitems and the final flag untouched.
    HRESULT InsertItem(int index, const char* text, void* data, DWORD color);
    void SetSubItemText(int row, int column, const char* text);
    DXUTListBoxItemDL* GetItem(int row);
    void RemoveAllItems();
    void RemoveItem(int index);
    void SelectItem(int index);
    // 0x000888f0
    int GetSelectedIndex(int previous = -1);
    // 0x0006e240
    DXUTListBoxItemDL* GetSelectedItem(int previous = -1) { return GetItem(GetSelectedIndex(previous)); }
    // 0x0006e260
    // samp.dll 0x1006E260 is outside the reference inventory; no standalone native entry.
    CDXUTScrollBar* GetScrollBar() { return &scrollBar; }
    void SetStyle( DWORD dwStyle ) { style = dwStyle; }
};
#pragma pack(pop)


//-----------------------------------------------------------------------------
// ComboBox control
//-----------------------------------------------------------------------------
struct DXUTComboBoxItem
{
    char strText[256];      // samp.dll stores ANSI item text (0x115-byte item).
    void*  pData;

    RECT  rcActive;
    bool  bVisible;
};


class CDXUTComboBox : public CDXUTButtonDL
{
public:
    CDXUTComboBox( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTComboBox();
    
    virtual void SetTextColor( D3DCOLOR Color );
    // No standalone native entry in samp.dll.
    virtual HRESULT OnInit() { return m_pDialog->InitControl( &m_ScrollBar ); }

    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    virtual void OnHotkey();

    // No standalone native entry in samp.dll.
    virtual bool CanHaveFocus() { return (m_bVisible && m_bEnabled); }
    virtual void OnFocusOut();
    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );

    virtual void UpdateRects(); 

    HRESULT AddItem( const char* strText, void* pData );
    void    RemoveAllItems();
    void    RemoveItem( UINT index );
    bool    ContainsItem( const char* strText, UINT iStart=0 );
    int     FindItem( const char* strText, UINT iStart=0 );
    void*   GetItemData( const char* strText );
    void*   GetItemData( int nIndex );
    // No standalone native entry in samp.dll.
    void    SetDropHeight( UINT nHeight ) { m_nDropHeight = nHeight; UpdateRects(); }
    // No standalone native entry in samp.dll.
    void    SetScrollBarWidth( int nWidth ) { m_nSBWidth = nWidth; UpdateRects(); }

    void*   GetSelectedData();
    DXUTComboBoxItem* GetSelectedItem();

    // No standalone native entry in samp.dll.
    UINT    GetNumItems() { return m_Items.GetSize(); }
    // No standalone native entry in samp.dll.
    DXUTComboBoxItem* GetItem( UINT index ) { return m_Items.GetAt( index ); }

    HRESULT SetSelectedByIndex( UINT index );
    HRESULT SetSelectedByText( const char* strText );
    HRESULT SetSelectedByData( void* pData );  

protected:
    int     m_iSelected;
    int     m_iFocused;
    int     m_nDropHeight;
    CDXUTScrollBar m_ScrollBar;
    int     m_nSBWidth;

    bool    m_bOpened;

    RECT m_rcText;
    RECT m_rcButton;
    RECT m_rcDropdown;
    RECT m_rcDropdownText;

    
    CGrowableArray< DXUTComboBoxItem* > m_Items;
};


//-----------------------------------------------------------------------------
// Slider control
//-----------------------------------------------------------------------------
class CDXUTSlider : public CDXUTControl
{
public:
    CDXUTSlider( CDXUTDialog *pDialog = NULL );
    // The SDK leaves this destructor implicit; samp.dll emits it as jmp ~CDXUTControl.
    // 0x00090e40 thunk to 0x0008de00
    // 0x00090e20 scalar deleting destructor
#if _MSC_VER >= 1400
    virtual ~CDXUTSlider() {}
#endif

    virtual BOOL ContainsPoint( POINT pt );
    // 0x0008e730 
    // samp.dll 0x1008E730 is outside the reference inventory; no standalone native entry.
    virtual bool CanHaveFocus() { return (m_bVisible && m_bEnabled); }
    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    
    virtual void UpdateRects(); 

    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );

    // No standalone native entry in samp.dll.
    void SetValue( int nValue ) { SetValueInternal( nValue, false ); }
    // No standalone native entry in samp.dll.
    int  GetValue() const { return m_nValue; };
    // samp.dll extension: draw the button in this color instead of the blended one.
    void SetButtonColor( D3DXCOLOR color ) { m_bButtonColor = true; m_ButtonColor = color; }

    // No standalone native entry in samp.dll.
    void GetRange( int &nMin, int &nMax ) const { nMin = m_nMin; nMax = m_nMax; }
    void SetRange( int nMin, int nMax );

protected:
    void SetValueInternal( int nValue, bool bFromInput );
    int  ValueFromPos( int x ); 

    int m_nValue;

    int m_nMin;
    int m_nMax;

    int m_nDragX;      // Mouse position at start of drag
    int m_nDragOffset; // Drag offset from the center of the button
    int m_nButtonX;

    bool m_bPressed;
    RECT m_rcButton;

    // samp.dll can draw the button in a fixed color instead of the blended one
    bool m_bButtonColor;
    D3DXCOLOR m_ButtonColor;
};


//-----------------------------------------------------------------------------
// CUniBuffer class for the edit control
//-----------------------------------------------------------------------------
class CUniBuffer
{
    // CDXUTEditBox::SetPasswordMode sets the mask flag directly.
    friend class CDXUTEditBox;
public:
    // 0x0009bbb0
    CUniBuffer( int nInitialSize = 1 );
    ~CUniBuffer();


    static void Initialize();
    static void Uninitialize();

    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)

    // No standalone native entry in samp.dll.
    int  GetBufferSize() { return m_nBufferSize; }
    bool SetBufferSize( int nSize );
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    int  GetTextSize()  { return lstrlenW( m_pwszBuffer ); }
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    const WCHAR* GetBuffer() { return m_pwszBuffer; }
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    const WCHAR& operator[]( int n ) const { return m_pwszBuffer[n]; }
    WCHAR& operator[]( int n );
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    DXUTFontNode* GetFontNode() { return m_pFontNode; }
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    void SetFontNode( DXUTFontNode *pFontNode ) { m_pFontNode = pFontNode; }
    // 0x0006eea0
    // 0x0006eea0
    void SetMaskText( bool bMask ) { m_nativeMaskText = bMask; }
    void Clear();


    bool InsertChar( int nIndex, WCHAR wChar ); // Inserts the char at specified index. If nIndex == -1, insert to the end.
    // Native ANSI/DBCS path: only the first lead byte returns false.
    bool InsertChar(int nIndex, char ch);
    // Preserves native whole-object assignment in the single-byte path.
    bool OverwriteAnsiChar(int nIndex, char ch);
    bool RemoveChar( int nIndex );  // Removes the char at specified index. If nIndex == -1, remove the last char.
    // 0x0009b630
    bool InsertString( int nIndex, const WCHAR *pStr, int nCount = -1 );  // Inserts the first nCount characters of the string pStr at specified index.  If nCount == -1, the entire string is inserted. If nIndex == -1, insert to the end.
    bool SetText( LPCWSTR wszText );
    bool SetText(const char* text);

    // Uniscribe
    HRESULT CPtoX( int nCP, BOOL bTrail, int *pX );
    HRESULT XtoCP( int nX, int *pCP, int *pnTrail );
    void GetPriorItemPos( int nCP, int *pPrior );
    void GetNextItemPos( int nCP, int *pPrior );

private:
    HRESULT Analyse();      // Uniscribe -- Analyse() analyses the string in the buffer

    WCHAR* m_pwszBuffer;    // Buffer to hold text
    int    m_nBufferSize;   // Size of the buffer allocated, in characters

    // Uniscribe-specific
    BYTE m_pendingLeadByte;    // Native +8 caches the first ANSI/DBCS byte, not a bool.
    DXUTFontNode* m_pFontNode;          // Font node for the font that this buffer uses
    bool m_bAnalyseRequired;            // True if the string has changed since last analysis.
    SCRIPT_STRING_ANALYSIS m_Analysis;
    bool m_nativeMaskText; // Native field +18; selects masked analysis text.
    friend class CDXUTEditBox;
    friend class NativeDxutLayoutProbe;  // Analysis for the current string

private:
    // Empty implementation of the Uniscribe API
    // 0x000841e0
    static HRESULT WINAPI Dummy_ScriptApplyDigitSubstitution( const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*, SCRIPT_STATE* ) { return E_NOTIMPL; }
    // 0x000841f0
    static HRESULT WINAPI Dummy_ScriptStringAnalyse( HDC, const void *, int, int, int, DWORD, int, SCRIPT_CONTROL*, SCRIPT_STATE*, const int*, SCRIPT_TABDEF*, const BYTE*, SCRIPT_STRING_ANALYSIS* ) { return E_NOTIMPL; }
    // 0x00084200
    static HRESULT WINAPI Dummy_ScriptStringCPtoX( SCRIPT_STRING_ANALYSIS, int, BOOL, int* ) { return E_NOTIMPL; }
    // 0x00084210
    static HRESULT WINAPI Dummy_ScriptStringXtoCP( SCRIPT_STRING_ANALYSIS, int, int*, int* ) { return E_NOTIMPL; }
    // 0x00084220
    static HRESULT WINAPI Dummy_ScriptStringFree( SCRIPT_STRING_ANALYSIS* ) { return E_NOTIMPL; }
    // 0x00084230
    static const SCRIPT_LOGATTR* WINAPI Dummy_ScriptString_pLogAttr( SCRIPT_STRING_ANALYSIS ) { return NULL; }
    // 0x00084240
    static const int* WINAPI Dummy_ScriptString_pcOutChars( SCRIPT_STRING_ANALYSIS ) { return NULL; }

    // Function pointers
    static HRESULT (WINAPI *_ScriptApplyDigitSubstitution)( const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*, SCRIPT_STATE* );
    static HRESULT (WINAPI *_ScriptStringAnalyse)( HDC, const void *, int, int, int, DWORD, int, SCRIPT_CONTROL*, SCRIPT_STATE*, const int*, SCRIPT_TABDEF*, const BYTE*, SCRIPT_STRING_ANALYSIS* );
    // 0x00140c04
    static HRESULT (WINAPI *_ScriptStringCPtoX)( SCRIPT_STRING_ANALYSIS, int, BOOL, int* );
    // 0x00140c08
    static HRESULT (WINAPI *_ScriptStringXtoCP)( SCRIPT_STRING_ANALYSIS, int, int*, int* );
    // 0x00140c0c
    static HRESULT (WINAPI *_ScriptStringFree)( SCRIPT_STRING_ANALYSIS* );
    static const SCRIPT_LOGATTR* (WINAPI *_ScriptString_pLogAttr)( SCRIPT_STRING_ANALYSIS );
    static const int* (WINAPI *_ScriptString_pcOutChars)( SCRIPT_STRING_ANALYSIS );

    // 0x00180618

    static HINSTANCE s_hDll;  // Uniscribe DLL handle

};

typedef char NativeUniBufferExtent[(sizeof(CUniBuffer) == 0x13) ? 1 : -1];

//-----------------------------------------------------------------------------
// EditBox control
//-----------------------------------------------------------------------------
class CDXUTEditBox : public CDXUTControl
{
public:
    // 0x0008ed00
    CDXUTEditBox( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTEditBox();


    virtual bool HandleKeyboard( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    virtual bool MsgProc( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual void UpdateRects();
    // 0x0008ee00
    // samp.dll 0x1008EE00 is outside the reference inventory; no standalone native entry.
    virtual bool CanHaveFocus() { return (m_bVisible && m_bEnabled); }
    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    virtual void OnFocusIn();

    // samp.dll RVA: unknown (SDK compatibility method; standalone native entry not established)

    void SetText( LPCWSTR wszText, bool bSelected = false );
    // 0x00085000
    void SetText(const char* text, bool bSelected = false);
    const char* GetText();
    // Updates both native mask flags, without invalidating cached analysis.
    // 0x0006eeb0
    // 0x0006eeb0
    void SetPasswordMode(bool enabled) { m_nativeFlag126 = enabled; m_Buffer.SetMaskText(enabled); }
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    int GetTextLength() { return m_Buffer.GetTextSize(); }  // Returns text length in chars excluding NULL.
    HRESULT GetTextCopy( LPWSTR strDest, UINT bufferCount );
    void ClearText();
    // 0x0008ee20
    // samp.dll 0x1008EE20 is outside the reference inventory; no standalone native entry.
    virtual void SetTextColor( D3DCOLOR Color ) { m_TextColor = Color; }  // Text color
    // 0x00068dd0
    // samp.dll 0x10068DD0 is outside the reference inventory; no standalone native entry.
    void SetSelectedTextColor( D3DCOLOR Color ) { m_SelTextColor = Color; }  // Selected text color
    // 0x00068de0
    // samp.dll 0x10068DE0 is outside the reference inventory; no standalone native entry.
    void SetSelectedBackColor( D3DCOLOR Color ) { m_SelBkColor = Color; }  // Selected background color
    // 0x00068df0
    // samp.dll 0x10068DF0 is outside the reference inventory; no standalone native entry.
    void SetCaretColor( D3DCOLOR Color ) { m_CaretColor = Color; }  // Caret color
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    void SetBorderWidth( int nBorder ) { m_nBorder = nBorder; UpdateRects(); }  // Border of the window
    // samp.dll RVA: unknown (inline SDK accessor; native standalone entry not established)
    // No standalone native entry in samp.dll.
    void SetSpacing( int nSpacing ) { m_nSpacing = nSpacing; UpdateRects(); }
    void ParseFloatArray( float *pNumbers, int nCount );
    // samp.dll RVA: unknown (SDK compatibility method; standalone native entry not established)
    void SetTextFloatArray( const float *pNumbers, int nCount );

protected:
    void PlaceCaret( int nCP );
    void DeleteSelectionText();
    void ResetCaretBlink();
    void CopyToClipboard();
    void PasteFromClipboard();

    CUniBuffer m_Buffer;     // Buffer to hold text
    int      m_nBorder;      // Border of the window
    int      m_nSpacing;     // Spacing between the text and the edge of border
    RECT     m_rcText;       // Bounding rectangle for the text
    RECT     m_rcRender[9];  // Convenient rectangles for rendering elements
    double   m_dfBlink;      // Caret blink time in milliseconds
    double   m_dfLastBlink;  // Last timestamp of caret blink
    bool     m_bCaretOn;     // Flag to indicate whether caret is currently visible
    int      m_nCaret;       // Caret position, in characters
    bool     m_bInsertMode;  // If true, control is in insert mode. Else, overwrite mode.
    int      m_nSelStart;    // Starting position of the selection. The caret marks the end.
    int      m_nFirstVisible;// First visible character in the edit control
    bool m_nativeFlag126;    // Native constructor writes false before the colors.
    D3DCOLOR m_TextColor;    // Text color
    D3DCOLOR m_SelTextColor; // Selected text color
    D3DCOLOR m_SelBkColor;   // Selected background color
    D3DCOLOR m_CaretColor;   // Caret color

    // Mouse-specific
    bool m_bMouseDrag;       // True to indicate drag in progress

    // Static
    // 0x0017f694
    static bool s_bHideCaret;   // If true, we don't render the caret.
};


//-----------------------------------------------------------------------------
// IME-enabled EditBox control
//-----------------------------------------------------------------------------
#define MAX_CANDLIST 10
#define MAX_COMPSTRING_SIZE 256

class CDXUTIMEEditBox : public CDXUTEditBox
{
    friend bool ChatImeActive();
protected:
    // Empty implementation of the IMM32 API
    // 0x00084250
    static INPUTCONTEXT* WINAPI Dummy_ImmLockIMC( HIMC ) { return NULL; }
    // 0x00084260
    static BOOL WINAPI Dummy_ImmUnlockIMC( HIMC ) { return FALSE; }
    // 0x00084270
    static LPVOID WINAPI Dummy_ImmLockIMCC( HIMCC ) { return NULL; }
    // 0x00084280
    static BOOL WINAPI Dummy_ImmUnlockIMCC( HIMCC ) { return FALSE; }
    // 0x00084290
    static BOOL WINAPI Dummy_ImmDisableTextFrameService( DWORD ) { return TRUE; }
    // 0x000842a0
    static LONG WINAPI Dummy_ImmGetCompositionStringW( HIMC, DWORD, LPVOID, DWORD ) { return IMM_ERROR_GENERAL; }
    // 0x000842b0
    static DWORD WINAPI Dummy_ImmGetCandidateListW( HIMC, DWORD, LPCANDIDATELIST, DWORD ) { return 0; }
    // 0x000842c0
    static HIMC WINAPI Dummy_ImmGetContext( HWND ) { return NULL; }
    // 0x000842d0
    static BOOL WINAPI Dummy_ImmReleaseContext( HWND, HIMC ) { return FALSE; }
    // 0x000842e0
    static HIMC WINAPI Dummy_ImmAssociateContext( HWND, HIMC ) { return NULL; }
    // 0x000842f0
    static BOOL WINAPI Dummy_ImmGetOpenStatus( HIMC ) { return 0; }
    // 0x00084300
    // samp.dll 0x10084300 is outside the reference inventory; no standalone native entry.
    static BOOL WINAPI Dummy_ImmSetOpenStatus( HIMC, BOOL ) { return 0; }
    // 0x00084310
    static BOOL WINAPI Dummy_ImmGetConversionStatus( HIMC, LPDWORD, LPDWORD ) { return 0; }
    // 0x00084320
    // samp.dll 0x10084320 is outside the reference inventory; no standalone native entry.
    static HWND WINAPI Dummy_ImmGetDefaultIMEWnd( HWND ) { return NULL; }
    // 0x00084330
    static UINT WINAPI Dummy_ImmGetIMEFileNameA( HKL, LPSTR, UINT ) { return 0; }
    // 0x00084340
    // samp.dll 0x10084340 is outside the reference inventory; no standalone native entry.
    static UINT WINAPI Dummy_ImmGetVirtualKey( HWND ) { return 0; }
    // 0x00084350
    static BOOL WINAPI Dummy_ImmNotifyIME( HIMC, DWORD, DWORD, DWORD ) { return FALSE; }
    // 0x00084360
    // samp.dll 0x10084360 is outside the reference inventory; no standalone native entry.
    static BOOL WINAPI Dummy_ImmSetConversionStatus( HIMC, DWORD, DWORD ) { return FALSE; }
    // 0x00084370
    // samp.dll 0x10084370 is outside the reference inventory; no standalone native entry.
    static BOOL WINAPI Dummy_ImmSimulateHotKey( HWND, DWORD ) { return FALSE; }
    // 0x00084380
    static BOOL WINAPI Dummy_ImmIsIME( HKL ) { return FALSE; }

    // Traditional Chinese IME
    // 0x00084390
    static UINT WINAPI Dummy_GetReadingString( HIMC, UINT, LPWSTR, PINT, BOOL*, PUINT ) { return 0; }
    // 0x000843a0
    static BOOL WINAPI Dummy_ShowReadingWindow( HIMC, BOOL ) { return FALSE; }

    // Verion library imports
    // 0x000843b0
    static BOOL APIENTRY Dummy_VerQueryValueA( const LPVOID, LPSTR, LPVOID *, PUINT ) { return 0; }
    // 0x000843c0
    static BOOL APIENTRY Dummy_GetFileVersionInfoA( LPSTR, DWORD, DWORD, LPVOID ) { return 0; }
    // 0x000843d0
    static DWORD APIENTRY Dummy_GetFileVersionInfoSizeA( LPSTR, LPDWORD ) { return 0; }

    // Function pointers: IMM32
    // 0x00140c18
    static INPUTCONTEXT* (WINAPI * _ImmLockIMC)( HIMC );
    // 0x00140c1c
    static BOOL (WINAPI * _ImmUnlockIMC)( HIMC );
    // 0x00140c20
    static LPVOID (WINAPI * _ImmLockIMCC)( HIMCC );
    // 0x00140c24
    static BOOL (WINAPI * _ImmUnlockIMCC)( HIMCC );
    // 0x00140c28
    static BOOL (WINAPI * _ImmDisableTextFrameService)( DWORD );
    // 0x00140c2c
    static LONG (WINAPI * _ImmGetCompositionStringW)( HIMC, DWORD, LPVOID, DWORD );
    // 0x00140c30
    static DWORD (WINAPI * _ImmGetCandidateListW)( HIMC, DWORD, LPCANDIDATELIST, DWORD );
    // 0x00140c34
    static HIMC (WINAPI * _ImmGetContext)( HWND );
    // 0x00140c38
    static BOOL (WINAPI * _ImmReleaseContext)( HWND, HIMC );
    // 0x00140c3c
    static HIMC (WINAPI * _ImmAssociateContext)( HWND, HIMC );
    // 0x00140c40
    static BOOL (WINAPI * _ImmGetOpenStatus)( HIMC );
    // 0x00140c44
    static BOOL (WINAPI * _ImmSetOpenStatus)( HIMC, BOOL );
    // 0x00140c48
    static BOOL (WINAPI * _ImmGetConversionStatus)( HIMC, LPDWORD, LPDWORD );
    // 0x00140c4c
    static HWND (WINAPI * _ImmGetDefaultIMEWnd)( HWND );
    // 0x00140c50
    static UINT (WINAPI * _ImmGetIMEFileNameA)( HKL, LPSTR, UINT );
    // 0x00140c54
    static UINT (WINAPI * _ImmGetVirtualKey)( HWND );
    // 0x00140c58
    static BOOL (WINAPI * _ImmNotifyIME)( HIMC, DWORD, DWORD, DWORD );
    // 0x00140c5c
    static BOOL (WINAPI * _ImmSetConversionStatus)( HIMC, DWORD, DWORD );
    // 0x00140c60
    static BOOL (WINAPI * _ImmSimulateHotKey)( HWND, DWORD );
    // 0x00140c64
    static BOOL (WINAPI * _ImmIsIME)( HKL );

    // Function pointers: Traditional Chinese IME
    // 0x00140c68
    static UINT (WINAPI * _GetReadingString)( HIMC, UINT, LPWSTR, PINT, BOOL*, PUINT );
    // 0x00140c6c
    static BOOL (WINAPI * _ShowReadingWindow)( HIMC, BOOL );

    // Function pointers: Verion library imports
    static BOOL (APIENTRY * _VerQueryValueA)( const LPVOID, LPSTR, LPVOID *, PUINT );
    // 0x00140c74
    static BOOL (APIENTRY * _GetFileVersionInfoA)( LPSTR, DWORD, DWORD, LPVOID );
    // 0x00140c78
    static DWORD (APIENTRY * _GetFileVersionInfoSizeA)( LPSTR, LPDWORD );

public:
    // 0x0008F370
    CDXUTIMEEditBox( CDXUTDialog *pDialog = NULL );
    virtual ~CDXUTIMEEditBox();


    static void Initialize();
    static void Uninitialize();


    static  HRESULT StaticOnCreateDevice();
    static  bool StaticMsgProc( UINT uMsg, WPARAM wParam, LPARAM lParam );


    static  void EnableImeSystem( bool bEnable );


    virtual void Render( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    virtual bool MsgProc( UINT uMsg, WPARAM wParam, LPARAM lParam );
    virtual bool HandleMouse( UINT uMsg, POINT pt, WPARAM wParam, LPARAM lParam );
    virtual void UpdateRects();
    virtual void OnFocusIn();
    virtual void OnFocusOut();


    void PumpMessage();


    virtual void RenderCandidateReadingWindow( IDirect3DDevice9* pd3dDevice, float fElapsedTime, bool bReading );
    virtual void RenderComposition( IDirect3DDevice9* pd3dDevice, float fElapsedTime );
    virtual void RenderIndicator( IDirect3DDevice9* pd3dDevice, float fElapsedTime );

protected:
    // samp.dll RVA: unknown (inline language helper; no standalone native entry established)
    // No standalone native entry in samp.dll.
    static WORD GetLanguage() { return LOWORD( s_hklCurrent ); }
    // samp.dll RVA: unknown (inline language helper; no standalone native entry established)
    // No standalone native entry in samp.dll.
    static WORD GetPrimaryLanguage() { return PRIMARYLANGID( LOWORD( s_hklCurrent ) ); }
    // samp.dll RVA: unknown (inline language helper; no standalone native entry established)
    // No standalone native entry in samp.dll.
    static WORD GetSubLanguage() { return SUBLANGID( LOWORD( s_hklCurrent ) ); }
    static void SendKey( BYTE nVirtKey );
    // 0x00085500
    static DWORD GetImeId( UINT uIndex = 0 );
    static void CheckInputLocale();
    static void CheckToggleState();
    static void SetupImeApi();
    static void ResetCompositionString();
    // 0x00085A10
    void TruncateCompString( bool bUseBackSpace = true, int iNewStrLen = 0 );
    void FinalizeString( bool bSend );
    static void GetReadingWindowOrientation( DWORD dwId );
    static void GetPrivateReadingString();


    void SendCompString();

protected:
    enum { INDICATOR_NON_IME, INDICATOR_CHS, INDICATOR_CHT, INDICATOR_KOREAN, INDICATOR_JAPANESE };
    enum IMESTATE { IMEUI_STATE_OFF, IMEUI_STATE_ON, IMEUI_STATE_ENGLISH };

    struct CCandList
    {
        // The SDK leaves this constructor implicit; samp.dll emits it out of line for
        // s_CandList's dynamic initializer, constructing only HoriCand (CUniBuffer(1)).
        // 0x00085400
        CCandList() {}

        WCHAR awszCandidate[MAX_CANDLIST][256];
        CUniBuffer HoriCand; // Candidate list string (for horizontal candidate window)
        int   nFirstSelected; // First character position of the selected string in HoriCand
        int   nHoriSelectedLen; // Length of the selected string in HoriCand
        DWORD dwCount;       // Number of valid entries in the candidate list
        DWORD dwSelection;   // Currently selected candidate entry relative to page top
        DWORD dwPageSize;
        int   nReadingError; // Index of the error character
        bool  bShowWindow;   // Whether the candidate list window is visible
        RECT  rcCandidate;   // Candidate rectangle computed and filled each time before rendered
    };

    struct CInputLocale
    {
        HKL   m_hKL;            // Keyboard layout
        WCHAR m_wszLangAbb[3];  // Language abbreviation
        WCHAR m_wszLang[64];    // Localized language name
    };

    // Application-wide data
    // 0x00180604
    static HINSTANCE s_hDllImm32;         // IMM32 DLL handle
    // 0x0017f6a4
    static HINSTANCE s_hDllVer;           // Version DLL handle
    // 0x0017F6A8
    static HIMC      s_hImcDef;           // Default input context

    // 0x00180600

    static HKL     s_hklCurrent;          // Current keyboard layout of the process
    // 0x0017F6B1
    static bool    s_bVerticalCand;       // Indicates that the candidates are listed vertically
    // 0x00140C9C
    static LPWSTR  s_wszCurrIndicator;    // Points to an indicator string that corresponds to current input locale
    // 0x00140C7C
    static WCHAR   s_aszIndicator[5][3];  // String to draw to indicate current input locale
    // 0x0017F695
    static bool    s_bInsertOnType;       // Insert the character as soon as a key is pressed (Korean behavior)
    // 0x0017f6b4
    static HINSTANCE s_hDllIme;           // Instance handle of the current IME module
    // 0x0018061C
    static IMESTATE  s_ImeState;          // IME global state
    // 0x0017F6B0
    static bool    s_bEnableImeSystem;    // Whether the IME system is active
    // 0x0017F69C
    static POINT   s_ptCompString;        // Composition string position. Updated every frame.
    // 0x0017F690
    static int     s_nCompCaret;          // Caret position of the composition string
    // 0x0017F6AC
    static int     s_nFirstTargetConv;    // Index of the first target converted char in comp string.  If none, -1.
    static CUniBuffer s_CompString;       // Buffer to hold the composition string (we fix its length)
    // 0x0017F6B8
    static BYTE    s_abCompStringAttr[MAX_COMPSTRING_SIZE];
    // 0x0017F7B8
    static DWORD   s_adwCompStringClause[MAX_COMPSTRING_SIZE];
    // 0x001803C0
    static WCHAR   s_wszReadingString[32];// Used only with horizontal reading window (why?)
    // 0x00180640
    static CCandList s_CandList;          // Data relevant to the candidate list
    // 0x0017F696
    static bool    s_bShowReadingWindow;  // Indicates whether reading window is visible
    // 0x001803BA
    static bool    s_bHorizontalReading;  // Indicates whether the reading window is vertical or horizontal
    // 0x001803B9
    static bool    s_bChineseIME;
    // 0x00180620
    static CGrowableArray< CInputLocale > s_Locale; // Array of loaded keyboard layout on system

    // Color of various IME elements
    D3DCOLOR       m_ReadingColor;        // Reading string color
    D3DCOLOR       m_ReadingWinColor;     // Reading window color
    D3DCOLOR       m_ReadingSelColor;     // Selected character in reading string
    D3DCOLOR       m_ReadingSelBkColor;   // Background color for selected char in reading str
    D3DCOLOR       m_CandidateColor;      // Candidate string color
    D3DCOLOR       m_CandidateWinColor;   // Candidate window color
    D3DCOLOR       m_CandidateSelColor;   // Selected candidate string color
    D3DCOLOR       m_CandidateSelBkColor; // Selected candidate background color
    D3DCOLOR       m_CompColor;           // Composition string color
    D3DCOLOR       m_CompWinColor;        // Composition string window color
    D3DCOLOR       m_CompCaretColor;      // Composition string caret color
    D3DCOLOR       m_CompTargetColor;     // Composition string target converted color
    D3DCOLOR       m_CompTargetBkColor;   // Composition string target converted background
    D3DCOLOR       m_CompTargetNonColor;  // Composition string target non-converted color
    D3DCOLOR       m_CompTargetNonBkColor;// Composition string target non-converted background
    D3DCOLOR       m_IndicatorImeColor;   // Indicator text color for IME
    D3DCOLOR       m_IndicatorEngColor;   // Indicator text color for English
    D3DCOLOR       m_IndicatorBkColor;    // Indicator text background color

    // Edit-control-specific data
    int            m_nIndicatorWidth;     // Width of the indicator symbol
    RECT           m_rcIndicator;         // Rectangle for drawing the indicator button

#if defined(DEBUG) | defined(_DEBUG)
    static bool    m_bIMEStaticMsgProcCalled;
#endif
};

extern char g_inputAnsiText[2049];
const char* InputWideToAnsi(const wchar_t*);
void InputBufferAnsiToWide(const char*, wchar_t*, int);

extern wchar_t g_inputMaskedText[256];
const wchar_t* InputMaskWideText(const wchar_t*);

extern DWORD g_inputImeActivityTick;
bool ChatImeActive();


#include <DXUT.h>
#include <DXUTmisc.h>
#include <d3dx9.h>
#include <stddef.h>
#include <windows.h>
class CDXUTDialog;
#pragma pack(push, 1)
class CDXUTDialogDL;
class CDXUTButtonDL;
// ANSI factory view of the same parent, not a separately constructed dialog.
class CDXUTDialogDL
{
public:
    CDXUTButtonDL* GetButton(int id) { return (CDXUTButtonDL*)((CDXUTDialog*)this)->GetControl(id, DXUT_CONTROL_BUTTON); }
    // 0x00090790
    HRESULT AddButton(int id, const char* text, int x, int y, int width, int height, UINT hotkey = 0, bool isDefault = false, CDXUTButtonDL** created = 0);
};
// Observed native storage views. Construction, virtual interfaces and rendering
// remain separate recovery work; these are not the SDK Unicode widget types.
#pragma pack(pop)
typedef char DLListItemExtent[(sizeof(DXUTListBoxItemDL) == 0x29e) ? 1 : -1];
typedef char DLControlExtent[(sizeof(CDXUTControl) == 0x4d) ? 1 : -1];
typedef char DLStaticExtent[(sizeof(CDXUTStaticDL) == 0x151) ? 1 : -1];
typedef char DLButtonExtent[(sizeof(CDXUTButtonDL) == 0x152) ? 1 : -1];
typedef char DLListItemData[(offsetof(DXUTListBoxItemDL, data) == 0x284) ? 1 : -1];
typedef char DLScrollExtent[(sizeof(CDXUTScrollBar) == 0xb2) ? 1 : -1];
typedef char DLListExtent[(sizeof(CDXUTListBoxDL) == 0x158) ? 1 : -1];
typedef char DLListScroll[(offsetof(CDXUTListBoxDL, scrollBar) == 0x5d) ? 1 : -1];
typedef char DLListTextRect[(offsetof(CDXUTListBoxDL, textRect) == 0x10f) ? 1 : -1];
typedef char DLListSelectionRect[(offsetof(CDXUTListBoxDL, selectionRect) == 0x11f) ? 1 : -1];
typedef char DLListArrayOffset[(offsetof(CDXUTListBoxDL, items) == 0x14c) ? 1 : -1];



#endif // DXUT_GUI_H