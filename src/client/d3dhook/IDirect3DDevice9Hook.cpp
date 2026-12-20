#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/hooks.h"
#include "main.h"
#include "net/playerpool.h"
#include "net/remoteplayer.h"
#include "net/vehiclepool.h"
#include "gui.h"
#include "game/playerped.h"
#include "RakClientInterface.h"
#include "chatwindow.h"
#include "cmdwindow.h"
#include "NetworkTypes.h"
// multimon.h (through DXUT) maps it to its stub; samp.dll calls the import.
#ifdef GetSystemMetrics
#undef GetSystemMetrics
#endif
// 0x0017ec00
__declspec(selectany) D3DMATRIX g_deviceViewMatrix;
// 0x0017ec40
__declspec(selectany) D3DMATRIX g_deviceProjectionMatrix;
// 0x0017ec80
__declspec(selectany) D3DMATRIX g_deviceWorldMatrix;
// 0x001e0490
__declspec(selectany) BOOL g_deviceMaterialOverrideEnabled;
// 0x001e0494
__declspec(selectany) BYTE* g_deviceMaterialOverrides;
// 0x0017ebf0
__declspec(selectany) DWORD g_deviceMaterialIndex;
// 0x002aca30
__declspec(selectany) BYTE* g_devicePlateManager;
// 0x002aca1c
__declspec(selectany) CAudioStream* g_renderAudioStream;
// 0x002aca08
__declspec(selectany) CChatBubble* g_renderChatBubble;
// 0x002ac9e0
__declspec(selectany) CDialog* g_renderDialog;
// 0x002ac9e4
__declspec(selectany) CRenderPanel* g_renderPanel;
// 0x002ac9e8
__declspec(selectany) CDownloadWindow* g_renderDownloadWindow;
// 0x002ac9f4
__declspec(selectany) CObjectSelection* g_renderObjectSelection;
// 0x002ac9f8
__declspec(selectany) CTextDrawSelection* g_renderTextDrawSelection;
// 0x002ac9fc
__declspec(selectany) CNetStats* g_renderNetStats;
// 0x002aca00
__declspec(selectany) CSrvNetStats* g_renderServerNetStats;
// 0x002aca04
__declspec(selectany) CHelpDialog* g_renderHelp;
// 0x002acab4
__declspec(selectany) CDXUTDialog* g_renderFirstDialog;
// 0x002acabc
__declspec(selectany) CDXUTDialog* g_renderSecondDialog;
// 0x0016be7c
__declspec(selectany) DWORD g_renderScreenshotRequested;
// 0x002aca48
__declspec(selectany) BYTE g_renderShowVehicleInfo;
// 0x00140bdc
GroundHeightFunction g_renderGroundHeight = (GroundHeightFunction)0x00569660;
// 0x0011bbd4
extern __declspec(selectany) const int g_renderMapClickRpc = 119;
// 0x0017ebe0
__declspec(selectany) BYTE g_renderMenuWasVisible;
int ClientFindScreenshotFilename(std::string* path);
int ClientSaveRenderTarget(IDirect3DDevice9* device, const char* filename);
void ClientCaptureScreenshot();
// 0x0011c7dc
extern __declspec(selectany) const char g_screenshotTakenMessage[] = "Screenshot Taken - sa-mp-%03i.png";
// 0x0011c7c0
extern __declspec(selectany) const char g_screenshotFailureMessage[] = "Unable to save screenshot.";

// 0x000739e0
void __cdecl ObjectEditBuildCursorRay(float rayLength, CVector* origin, CVector* end)
{
    IDirect3DSurface9* surface = 0;
    D3DSURFACE_DESC description;
    g_gameD3DDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surface);
    surface->GetDesc(&description);
    surface->Release();
    POINT point;
    GetCursorPos(&point);
    ScreenToClient(g_inputGameWindow, &point);
    D3DXVECTOR3 v;
    v.x = ((float)point.x * 2.0f / (float)description.Width - 1.0f) / ((const float*)&g_deviceProjectionMatrix)[0];
    v.y = -(((float)point.y * 2.0f / (float)description.Height - 1.0f) / ((const float*)&g_deviceProjectionMatrix)[5]);
    v.z = 1.0f;
    D3DXMATRIX product, copy, inverse;
    D3DXMatrixMultiply(&product, (const D3DXMATRIX*)&g_deviceWorldMatrix, (const D3DXMATRIX*)&g_deviceViewMatrix);
    copy = D3DXMATRIX((const D3DMATRIX&)product);
    // Native ignores singular-matrix/API failures and leaves untouched output bytes.
    D3DXMatrixInverse(&inverse, 0, &copy);
    end->x = v.x * inverse._11 + v.y * inverse._21 + inverse._31;
    end->y = v.x * inverse._12 + v.y * inverse._22 + inverse._32;
    end->z = v.x * inverse._13 + v.y * inverse._23 + inverse._33;
    origin->x = inverse._41;
    origin->y = inverse._42;
    origin->z = inverse._43;
    end->x = rayLength * end->x + origin->x;
    end->y = rayLength * end->y + origin->y;
    end->z = rayLength * end->z + origin->z;
}

// 0x00073b80
int ClientSaveRenderTarget(IDirect3DDevice9* device, const char* filename)
{
    IDirect3DSurface9 *target = 0, *surface = 0;
    POINT origin = {0, 0};
    RECT rect;
    ClientToScreen(g_inputGameWindow, &origin);
    GetClientRect(g_inputGameWindow, &rect);
    rect.left += origin.x;
    rect.right += origin.x;
    rect.top += origin.y;
    rect.bottom += origin.y;
    if (FAILED(device->GetRenderTarget(0, &target)))
        return 1;
    D3DSURFACE_DESC desc;
    if (FAILED(target->GetDesc(&desc)))
        return 2;
    if (FAILED(device->CreateOffscreenPlainSurface(desc.Width, desc.Height, desc.Format, D3DPOOL_SYSTEMMEM, &surface, 0)))
        return 3;
    if (FAILED(device->GetRenderTargetData(target, surface)))
        return 4;
    D3DXSaveSurfaceToFileA(filename, D3DXIFF_PNG, surface, 0, &rect);
    target->Release();
    surface->Release();
    return 0;
}

// 0x00073cb0
void ClientDrawPlayerTags()
{
    if (!g_pNetGame || !((CNetGame*)g_pNetGame)->settings->showNameTags)
        return;
    BYTE* pools = *(BYTE**)((BYTE*)g_pNetGame + 0x3de);
    CPlayerPool* players = *(CPlayerPool**)(pools + 8);
    g_pGame->GetPlayerPed()->GetMatrix(&g_nametagLocalMatrix);
    g_devicePlayerTags->BeginHealthBar();
    int highest = *(int*)((BYTE*)players + 0x22);
    for (DWORD counter = 0; (int)counter <= highest; counter++)
    {
        WORD id = (WORD)counter;
        if (id >= 1004 || *(DWORD*)((BYTE*)players + 0xfd6 + id * 4) != 1)
            continue;
        BYTE* entry = *(BYTE**)((BYTE*)players + 0x26 + id * 4);
        if (!entry)
            continue;
        BYTE* remote = *(BYTE**)(entry + 8);
        if (!remote)
            continue;
        CPed* ped = *(CPed**)(remote + 4);
        if (!ped || !remote[0x1a] || !*(DWORD*)(remote + 0x10))
            continue;
        if (!(ped->GetDistanceToCamera() <= ((CNetGame*)g_pNetGame)->settings->nameTagDrawDistance))
            continue;
        if (remote[0x1a] == 0x13 && *(CVehicle**)(remote + 8) && (*(CVehicle**)(remote + 8))->IsRC())
        {
            CVehicle* vehicle = *(CVehicle**)(remote + 8);
            vehicle->GetMatrix(&g_nametagVehicleMatrix);
            memcpy(&g_nametagBone, &g_nametagVehicleMatrix.position, 12);
        }
        else
        {
            if (!ped->DoesExist())
                continue;
            memset(&g_nametagBone, 0, 12);
            ped->GetBonePosition(8, &g_nametagBone);
        }
        memcpy(&g_nametagDrawPosition, &g_nametagBone, 12);
        CameraAim* aim = AimStuff::GetInternalAim();
        DWORD visible = 0;
        if (((CNetGame*)g_pNetGame)->settings->nameTagLineOfSight)
            visible = Scripting::ProcessCommand(&g_nametagLineOfSightCommand, g_nametagDrawPosition.x, g_nametagDrawPosition.y, g_nametagDrawPosition.z, aim->source.x,
                                                aim->source.y, aim->source.z, 1, 0, 0, 1, 0);
        if (((CNetGame*)g_pNetGame)->settings->nameTagLineOfSight && !visible)
            continue;
        if (*(DWORD*)(remote + 0x1c))
            continue;
        float armour = ((CRemotePlayer*)remote)->GetReportedArmour();
        float health = ((CRemotePlayer*)remote)->GetReportedHealth();
        g_devicePlayerTags->DrawHealthBar(&g_nametagDrawPosition, health, armour, ped->GetDistanceToCamera());
    }
    g_devicePlayerTags->EndHealthBar();
}

// 0x00073f10
void ClientProcessMenuTransition()
{
    if (g_pGame)
    {
        if (g_pGame->IsMenuVisible() && !g_renderMenuWasVisible)
        {
            g_renderMenuWasVisible = 1;
            GameReleaseRenderResource();
            return;
        }
        if (!g_pGame->IsMenuVisible() && g_renderMenuWasVisible)
        {
            g_renderMenuWasVisible = 0;
            GameReleaseRenderResource();
        }
    }
}

// 0x00073f60
HRESULT __stdcall IDirect3DDevice9Hook::QueryInterface(REFIID riid, void** ppvObj)
{
    return g_gameD3DDevice->QueryInterface(riid, ppvObj);
}

// 0x00073f70
ULONG __stdcall IDirect3DDevice9Hook::AddRef()
{
    return g_gameD3DDevice->AddRef();
}

// 0x00073f80
ULONG __stdcall IDirect3DDevice9Hook::Release()
{
    return g_gameD3DDevice->Release();
}

// 0x00073f90
HRESULT __stdcall IDirect3DDevice9Hook::TestCooperativeLevel()
{
    return g_gameD3DDevice->TestCooperativeLevel();
}

// 0x00073fa0
UINT __stdcall IDirect3DDevice9Hook::GetAvailableTextureMem()
{
    return g_gameD3DDevice->GetAvailableTextureMem();
}

// 0x00073fb0
HRESULT __stdcall IDirect3DDevice9Hook::EvictManagedResources()
{
    return g_gameD3DDevice->EvictManagedResources();
}

// 0x00073fc0
HRESULT __stdcall IDirect3DDevice9Hook::GetDirect3D(IDirect3D9** ppD3D9)
{
    return g_gameD3DDevice->GetDirect3D(ppD3D9);
}

// 0x00073fd0
HRESULT __stdcall IDirect3DDevice9Hook::GetDeviceCaps(D3DCAPS9* pCaps)
{
    return g_gameD3DDevice->GetDeviceCaps(pCaps);
}

// 0x00073fe0
HRESULT __stdcall IDirect3DDevice9Hook::GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode)
{
    return g_gameD3DDevice->GetDisplayMode(iSwapChain, pMode);
}

// 0x00073ff0
HRESULT __stdcall IDirect3DDevice9Hook::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters)
{
    return g_gameD3DDevice->GetCreationParameters(pParameters);
}

// 0x00074000
HRESULT __stdcall IDirect3DDevice9Hook::SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap)
{
    return g_gameD3DDevice->SetCursorProperties(XHotSpot, YHotSpot, pCursorBitmap);
}

// 0x00074010
void __stdcall IDirect3DDevice9Hook::SetCursorPosition(int X, int Y, DWORD Flags)
{
    g_gameD3DDevice->SetCursorPosition(X, Y, Flags);
}

// 0x00074020
BOOL __stdcall IDirect3DDevice9Hook::ShowCursor(BOOL bShow)
{
    return g_gameD3DDevice->ShowCursor(bShow);
}

// 0x00074030
HRESULT __stdcall IDirect3DDevice9Hook::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** pSwapChain)
{
    return g_gameD3DDevice->CreateAdditionalSwapChain(pPresentationParameters, pSwapChain);
}

// 0x00074040
HRESULT __stdcall IDirect3DDevice9Hook::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** pSwapChain)
{
    return g_gameD3DDevice->GetSwapChain(iSwapChain, pSwapChain);
}

// 0x00074050
UINT __stdcall IDirect3DDevice9Hook::GetNumberOfSwapChains()
{
    return g_gameD3DDevice->GetNumberOfSwapChains();
}

// 0x00074060
HRESULT __stdcall IDirect3DDevice9Hook::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    ClientDeviceObjectsLost();
    HRESULT result = g_gameD3DDevice->Reset(pPresentationParameters);
    if (SUCCEEDED(result))
        ClientDeviceObjectsReset();
    return result;
}

// 0x00074090
HRESULT __stdcall IDirect3DDevice9Hook::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    return g_gameD3DDevice->GetBackBuffer(iSwapChain, iBackBuffer, Type, ppBackBuffer);
}

// 0x000740a0
HRESULT __stdcall IDirect3DDevice9Hook::GetRasterStatus(UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus)
{
    return g_gameD3DDevice->GetRasterStatus(iSwapChain, pRasterStatus);
}

// 0x000740b0
HRESULT __stdcall IDirect3DDevice9Hook::SetDialogBoxMode(BOOL bEnableDialogs)
{
    return g_gameD3DDevice->SetDialogBoxMode(bEnableDialogs);
}

// 0x000740c0
void __stdcall IDirect3DDevice9Hook::SetGammaRamp(UINT iSwapChain, DWORD Flags, CONST D3DGAMMARAMP* pRamp)
{
    g_gameD3DDevice->SetGammaRamp(iSwapChain, Flags, pRamp);
}

// 0x000740d0
void __stdcall IDirect3DDevice9Hook::GetGammaRamp(UINT iSwapChain, D3DGAMMARAMP* pRamp)
{
    g_gameD3DDevice->GetGammaRamp(iSwapChain, pRamp);
}

// 0x000740e0
HRESULT __stdcall IDirect3DDevice9Hook::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture,
                                                      HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateTexture(Width, Height, Levels, Usage, Format, Pool, ppTexture, pSharedHandle);
}

// 0x000740f0
HRESULT __stdcall IDirect3DDevice9Hook::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
                                                            IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateVolumeTexture(Width, Height, Depth, Levels, Usage, Format, Pool, ppVolumeTexture, pSharedHandle);
}

// 0x00074100
HRESULT __stdcall IDirect3DDevice9Hook::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture,
                                                          HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateCubeTexture(EdgeLength, Levels, Usage, Format, Pool, ppCubeTexture, pSharedHandle);
}

// 0x00074110
HRESULT __stdcall IDirect3DDevice9Hook::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateVertexBuffer(Length, Usage, FVF, Pool, ppVertexBuffer, pSharedHandle);
}

// 0x00074120
HRESULT __stdcall IDirect3DDevice9Hook::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateIndexBuffer(Length, Usage, Format, Pool, ppIndexBuffer, pSharedHandle);
}

// 0x00074130
HRESULT __stdcall IDirect3DDevice9Hook::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable,
                                                           IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateRenderTarget(Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pSharedHandle);
}

// 0x00074140
HRESULT __stdcall IDirect3DDevice9Hook::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality,
                                                                  BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateDepthStencilSurface(Width, Height, Format, D3DMULTISAMPLE_NONE, MultisampleQuality, Discard, ppSurface, pSharedHandle);
}

// 0x00074160
HRESULT __stdcall IDirect3DDevice9Hook::UpdateSurface(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, CONST POINT* pDestPoint)
{
    return g_gameD3DDevice->UpdateSurface(pSourceSurface, pSourceRect, pDestinationSurface, pDestPoint);
}

// 0x00074170
HRESULT __stdcall IDirect3DDevice9Hook::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
{
    return g_gameD3DDevice->UpdateTexture(pSourceTexture, pDestinationTexture);
}

// 0x00074180
HRESULT __stdcall IDirect3DDevice9Hook::GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface)
{
    return g_gameD3DDevice->GetRenderTargetData(pRenderTarget, pDestSurface);
}

// 0x000741a0
HRESULT __stdcall IDirect3DDevice9Hook::GetFrontBufferData(UINT iSwapChain, IDirect3DSurface9* pDestSurface)
{
    return g_gameD3DDevice->GetFrontBufferData(iSwapChain, pDestSurface);
}

// 0x000741c0
HRESULT __stdcall IDirect3DDevice9Hook::StretchRect(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestSurface, CONST RECT* pDestRect,
                                                    D3DTEXTUREFILTERTYPE Filter)
{
    return g_gameD3DDevice->StretchRect(pSourceSurface, pSourceRect, pDestSurface, pDestRect, Filter);
}

// 0x000741e0
HRESULT __stdcall IDirect3DDevice9Hook::ColorFill(IDirect3DSurface9* pSurface, CONST RECT* pRect, D3DCOLOR color)
{
    return g_gameD3DDevice->ColorFill(pSurface, pRect, color);
}

// 0x00074200
HRESULT __stdcall IDirect3DDevice9Hook::CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
{
    return g_gameD3DDevice->CreateOffscreenPlainSurface(Width, Height, Format, Pool, ppSurface, pSharedHandle);
}

// 0x00074220
HRESULT __stdcall IDirect3DDevice9Hook::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget)
{
    return g_gameD3DDevice->SetRenderTarget(RenderTargetIndex, pRenderTarget);
}

// 0x00074240
HRESULT __stdcall IDirect3DDevice9Hook::GetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget)
{
    return g_gameD3DDevice->GetRenderTarget(RenderTargetIndex, ppRenderTarget);
}

// 0x00074260
HRESULT __stdcall IDirect3DDevice9Hook::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil)
{
    return g_gameD3DDevice->SetDepthStencilSurface(pNewZStencil);
}

// 0x00074280
HRESULT __stdcall IDirect3DDevice9Hook::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface)
{
    return g_gameD3DDevice->GetDepthStencilSurface(ppZStencilSurface);
}

// 0x000742a0
HRESULT __stdcall IDirect3DDevice9Hook::BeginScene()
{
    return g_gameD3DDevice->BeginScene();
}

// 0x000742c0
HRESULT __stdcall IDirect3DDevice9Hook::EndScene()
{
    GameDeviceIntegrityCycle();
    HRESULT result = g_gameD3DDevice->EndScene();
    GameDeviceIntegrityCycle();
    return result;
}

// 0x000742f0
HRESULT __stdcall IDirect3DDevice9Hook::Clear(DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    return g_gameD3DDevice->Clear(Count, pRects, Flags, Color, Z, Stencil);
}

// 0x00074310
HRESULT __stdcall IDirect3DDevice9Hook::SetTransform(D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* mat)
{
    switch (State)
    {
        case D3DTS_VIEW:
            memcpy(&g_deviceViewMatrix, mat, 64);
            break;
        case D3DTS_PROJECTION:
            memcpy(&g_deviceProjectionMatrix, mat, 64);
            break;
        case D3DTS_WORLD:
            memcpy(&g_deviceWorldMatrix, mat, 64);
            break;
    }
    return g_gameD3DDevice->SetTransform(State, mat);
}

// 0x00074360
HRESULT __stdcall IDirect3DDevice9Hook::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* mat)
{
    return g_gameD3DDevice->GetTransform(State, mat);
}

// 0x00074380
HRESULT __stdcall IDirect3DDevice9Hook::MultiplyTransform(D3DTRANSFORMSTATETYPE argument0, CONST D3DMATRIX* argument1)
{
    return g_gameD3DDevice->MultiplyTransform(argument0, argument1);
}

// 0x000743a0
HRESULT __stdcall IDirect3DDevice9Hook::SetViewport(CONST D3DVIEWPORT9* pViewport)
{
    return g_gameD3DDevice->SetViewport(pViewport);
}

// 0x000743c0
HRESULT __stdcall IDirect3DDevice9Hook::GetViewport(D3DVIEWPORT9* pViewport)
{
    return g_gameD3DDevice->GetViewport(pViewport);
}

// 0x000743e0
HRESULT __stdcall IDirect3DDevice9Hook::SetMaterial(CONST D3DMATERIAL9* pMaterial)
{
    return g_gameD3DDevice->SetMaterial(pMaterial);
}

// 0x00074400
HRESULT __stdcall IDirect3DDevice9Hook::GetMaterial(D3DMATERIAL9* pMaterial)
{
    return g_gameD3DDevice->GetMaterial(pMaterial);
}

// 0x00074420
HRESULT __stdcall IDirect3DDevice9Hook::SetLight(DWORD Index, CONST D3DLIGHT9* argument1)
{
    return g_gameD3DDevice->SetLight(Index, argument1);
}

// 0x00074440
HRESULT __stdcall IDirect3DDevice9Hook::GetLight(DWORD Index, D3DLIGHT9* argument1)
{
    return g_gameD3DDevice->GetLight(Index, argument1);
}

// 0x00074460
HRESULT __stdcall IDirect3DDevice9Hook::LightEnable(DWORD Index, BOOL Enable)
{
    return g_gameD3DDevice->LightEnable(Index, Enable);
}

// 0x00074480
HRESULT __stdcall IDirect3DDevice9Hook::GetLightEnable(DWORD Index, BOOL* pEnable)
{
    return g_gameD3DDevice->GetLightEnable(Index, pEnable);
}

// 0x000744a0
HRESULT __stdcall IDirect3DDevice9Hook::SetClipPlane(DWORD Index, CONST float* pPlane)
{
    return g_gameD3DDevice->SetClipPlane(Index, pPlane);
}

// 0x000744c0
HRESULT __stdcall IDirect3DDevice9Hook::GetClipPlane(DWORD Index, float* pPlane)
{
    return g_gameD3DDevice->GetClipPlane(Index, pPlane);
}

// 0x000744e0
HRESULT __stdcall IDirect3DDevice9Hook::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    return g_gameD3DDevice->SetRenderState(State, Value);
}

// 0x00074500
HRESULT __stdcall IDirect3DDevice9Hook::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue)
{
    return g_gameD3DDevice->GetRenderState(State, pValue);
}

// 0x00074520
HRESULT __stdcall IDirect3DDevice9Hook::CreateStateBlock(D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB)
{
    return g_gameD3DDevice->CreateStateBlock(Type, ppSB);
}

// 0x00074540
HRESULT __stdcall IDirect3DDevice9Hook::BeginStateBlock()
{
    return g_gameD3DDevice->BeginStateBlock();
}

// 0x00074560
HRESULT __stdcall IDirect3DDevice9Hook::EndStateBlock(IDirect3DStateBlock9** ppSB)
{
    return g_gameD3DDevice->EndStateBlock(ppSB);
}

// 0x00074580
HRESULT __stdcall IDirect3DDevice9Hook::SetClipStatus(CONST D3DCLIPSTATUS9* pClipStatus)
{
    return g_gameD3DDevice->SetClipStatus(pClipStatus);
}

// 0x000745a0
HRESULT __stdcall IDirect3DDevice9Hook::GetClipStatus(D3DCLIPSTATUS9* pClipStatus)
{
    return g_gameD3DDevice->GetClipStatus(pClipStatus);
}

// 0x000745c0
HRESULT __stdcall IDirect3DDevice9Hook::GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture)
{
    return g_gameD3DDevice->GetTexture(Stage, ppTexture);
}

// 0x000745e0
#pragma inline_depth(0)
HRESULT __stdcall IDirect3DDevice9Hook::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture)
{
    if (g_deviceMaterialOverrideEnabled && g_deviceMaterialOverrides)
    {
        for (g_deviceMaterialIndex = 0; g_deviceMaterialIndex != 16; ++g_deviceMaterialIndex)
        {
            DWORD index = g_deviceMaterialIndex;
            if (*(IDirect3DBaseTexture9**)(g_deviceMaterialOverrides + 0x110b + index * 4) == pTexture && *(DWORD*)(g_deviceMaterialOverrides + 0x114b + index * 4))
                return g_gameD3DDevice->SetTexture(Stage, *(IDirect3DBaseTexture9**)(g_deviceMaterialOverrides + 0x114b + index * 4));
        }
    }
    void* plate = GameGetVehiclePlateTexture();
    if (plate && plate == pTexture && g_pNetGame)
    {
        CVehiclePool* pool = *(CVehiclePool**)(*(BYTE**)((BYTE*)g_pNetGame + 0x3de) + 0xc);
        if (pool)
        {
            BYTE* vehicle = (BYTE*)pool->Get(pool->Find((void*)g_hookSavedEsi));
            // Additional observed texture field; the full vehicle layout is open.
            if (vehicle && *(DWORD*)(vehicle + 0x8f))
            {
                ClientSetRenderState(9, 2);
                return g_gameD3DDevice->SetTexture(Stage, *(IDirect3DBaseTexture9**)(vehicle + 0x8f));
            }
            if (*(DWORD*)(g_devicePlateManager + 0x20))
            {
                ClientSetRenderState(9, 2);
                return g_gameD3DDevice->SetTexture(Stage, *(IDirect3DBaseTexture9**)(g_devicePlateManager + 0x20));
            }
        }
    }
    return g_gameD3DDevice->SetTexture(Stage, pTexture);
}
#pragma inline_depth()

// 0x00074720
HRESULT __stdcall IDirect3DDevice9Hook::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
{
    return g_gameD3DDevice->GetTextureStageState(Stage, Type, pValue);
}

// 0x00074740
HRESULT __stdcall IDirect3DDevice9Hook::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    return g_gameD3DDevice->SetTextureStageState(Stage, Type, Value);
}

// 0x00074760
HRESULT __stdcall IDirect3DDevice9Hook::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
{
    return g_gameD3DDevice->GetSamplerState(Sampler, Type, pValue);
}

// 0x00074780
HRESULT __stdcall IDirect3DDevice9Hook::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    return g_gameD3DDevice->SetSamplerState(Sampler, Type, Value);
}

// 0x000747a0
HRESULT __stdcall IDirect3DDevice9Hook::ValidateDevice(DWORD* pNumPasses)
{
    return g_gameD3DDevice->ValidateDevice(pNumPasses);
}

// 0x000747c0
HRESULT __stdcall IDirect3DDevice9Hook::SetPaletteEntries(UINT PaletteNumber, CONST PALETTEENTRY* pEntries)
{
    return g_gameD3DDevice->SetPaletteEntries(PaletteNumber, pEntries);
}

// 0x000747e0
HRESULT __stdcall IDirect3DDevice9Hook::GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries)
{
    return g_gameD3DDevice->GetPaletteEntries(PaletteNumber, pEntries);
}

// 0x00074800
HRESULT __stdcall IDirect3DDevice9Hook::SetCurrentTexturePalette(UINT PaletteNumber)
{
    return g_gameD3DDevice->SetCurrentTexturePalette(PaletteNumber);
}

// 0x00074820
HRESULT __stdcall IDirect3DDevice9Hook::GetCurrentTexturePalette(UINT* PaletteNumber)
{
    return g_gameD3DDevice->GetCurrentTexturePalette(PaletteNumber);
}

// 0x00074840
HRESULT __stdcall IDirect3DDevice9Hook::SetScissorRect(CONST RECT* pRect)
{
    return g_gameD3DDevice->SetScissorRect(pRect);
}

// 0x00074860
HRESULT __stdcall IDirect3DDevice9Hook::GetScissorRect(RECT* pRect)
{
    return g_gameD3DDevice->GetScissorRect(pRect);
}

// 0x00074880
HRESULT __stdcall IDirect3DDevice9Hook::SetSoftwareVertexProcessing(BOOL bSoftware)
{
    return g_gameD3DDevice->SetSoftwareVertexProcessing(bSoftware);
}

// 0x000748a0
BOOL __stdcall IDirect3DDevice9Hook::GetSoftwareVertexProcessing()
{
    return g_gameD3DDevice->GetSoftwareVertexProcessing();
}

// 0x000748c0
HRESULT __stdcall IDirect3DDevice9Hook::SetNPatchMode(float nSegments)
{
    return g_gameD3DDevice->SetNPatchMode(nSegments);
}

// 0x000748e0
float __stdcall IDirect3DDevice9Hook::GetNPatchMode()
{
    return g_gameD3DDevice->GetNPatchMode();
}

// 0x00074900
HRESULT __stdcall IDirect3DDevice9Hook::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    return g_gameD3DDevice->DrawPrimitive(PrimitiveType, StartVertex, PrimitiveCount);
}

// 0x00074920
HRESULT __stdcall IDirect3DDevice9Hook::DrawIndexedPrimitive(D3DPRIMITIVETYPE argument0, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex,
                                                             UINT primCount)
{
    return g_gameD3DDevice->DrawIndexedPrimitive(argument0, BaseVertexIndex, MinVertexIndex, NumVertices, startIndex, primCount);
}

// 0x00074940
HRESULT __stdcall IDirect3DDevice9Hook::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return g_gameD3DDevice->DrawPrimitiveUP(PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride);
}

// 0x00074960
HRESULT __stdcall IDirect3DDevice9Hook::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData,
                                                               D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return g_gameD3DDevice->DrawIndexedPrimitiveUP(PrimitiveType, MinVertexIndex, NumVertices, PrimitiveCount, pIndexData, IndexDataFormat, pVertexStreamZeroData,
                                                   VertexStreamZeroStride);
}

// 0x00074980
HRESULT __stdcall IDirect3DDevice9Hook::ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestBuffer,
                                                        IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags)
{
    return g_gameD3DDevice->ProcessVertices(SrcStartIndex, DestIndex, VertexCount, pDestBuffer, pVertexDecl, Flags);
}

// 0x000749a0
HRESULT __stdcall IDirect3DDevice9Hook::CreateVertexDeclaration(CONST D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl)
{
    return g_gameD3DDevice->CreateVertexDeclaration(pVertexElements, ppDecl);
}

// 0x000749c0
HRESULT __stdcall IDirect3DDevice9Hook::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl)
{
    return g_gameD3DDevice->SetVertexDeclaration(pDecl);
}

// 0x000749e0
HRESULT __stdcall IDirect3DDevice9Hook::GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl)
{
    return g_gameD3DDevice->GetVertexDeclaration(ppDecl);
}

// 0x00074a00
HRESULT __stdcall IDirect3DDevice9Hook::SetFVF(DWORD FVF)
{
    return g_gameD3DDevice->SetFVF(FVF);
}

// 0x00074a20
HRESULT __stdcall IDirect3DDevice9Hook::GetFVF(DWORD* pFVF)
{
    return g_gameD3DDevice->GetFVF(pFVF);
}

// 0x00074a40
HRESULT __stdcall IDirect3DDevice9Hook::CreateVertexShader(CONST DWORD* pFunction, IDirect3DVertexShader9** ppShader)
{
    return g_gameD3DDevice->CreateVertexShader(pFunction, ppShader);
}

// 0x00074a60
HRESULT __stdcall IDirect3DDevice9Hook::SetVertexShader(IDirect3DVertexShader9* pShader)
{
    return g_gameD3DDevice->SetVertexShader(pShader);
}

// 0x00074a80
HRESULT __stdcall IDirect3DDevice9Hook::GetVertexShader(IDirect3DVertexShader9** ppShader)
{
    return g_gameD3DDevice->GetVertexShader(ppShader);
}

// 0x00074aa0
HRESULT __stdcall IDirect3DDevice9Hook::SetVertexShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    return g_gameD3DDevice->SetVertexShaderConstantF(StartRegister, pConstantData, Vector4fCount);
}

// 0x00074ac0
HRESULT __stdcall IDirect3DDevice9Hook::GetVertexShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return g_gameD3DDevice->GetVertexShaderConstantF(StartRegister, pConstantData, Vector4fCount);
}

// 0x00074ae0
HRESULT __stdcall IDirect3DDevice9Hook::SetVertexShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return g_gameD3DDevice->SetVertexShaderConstantI(StartRegister, pConstantData, Vector4iCount);
}

// 0x00074b00
HRESULT __stdcall IDirect3DDevice9Hook::GetVertexShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return g_gameD3DDevice->GetVertexShaderConstantI(StartRegister, pConstantData, Vector4iCount);
}

// 0x00074b20
HRESULT __stdcall IDirect3DDevice9Hook::SetVertexShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return g_gameD3DDevice->SetVertexShaderConstantB(StartRegister, pConstantData, BoolCount);
}

// 0x00074b40
HRESULT __stdcall IDirect3DDevice9Hook::GetVertexShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return g_gameD3DDevice->GetVertexShaderConstantB(StartRegister, pConstantData, BoolCount);
}

// 0x00074b60
HRESULT __stdcall IDirect3DDevice9Hook::SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    return g_gameD3DDevice->SetStreamSource(StreamNumber, pStreamData, OffsetInBytes, Stride);
}

// 0x00074b80
HRESULT __stdcall IDirect3DDevice9Hook::GetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* OffsetInBytes, UINT* pStride)
{
    return g_gameD3DDevice->GetStreamSource(StreamNumber, ppStreamData, OffsetInBytes, pStride);
}

// 0x00074ba0
HRESULT __stdcall IDirect3DDevice9Hook::SetStreamSourceFreq(UINT StreamNumber, UINT Divider)
{
    return g_gameD3DDevice->SetStreamSourceFreq(StreamNumber, Divider);
}

// 0x00074bc0
HRESULT __stdcall IDirect3DDevice9Hook::GetStreamSourceFreq(UINT StreamNumber, UINT* Divider)
{
    return g_gameD3DDevice->GetStreamSourceFreq(StreamNumber, Divider);
}

// 0x00074be0
HRESULT __stdcall IDirect3DDevice9Hook::SetIndices(IDirect3DIndexBuffer9* pIndexData)
{
    return g_gameD3DDevice->SetIndices(pIndexData);
}

// 0x00074c00
HRESULT __stdcall IDirect3DDevice9Hook::GetIndices(IDirect3DIndexBuffer9** ppIndexData)
{
    return g_gameD3DDevice->GetIndices(ppIndexData);
}

// 0x00074c20
HRESULT __stdcall IDirect3DDevice9Hook::CreatePixelShader(CONST DWORD* pFunction, IDirect3DPixelShader9** ppShader)
{
    return g_gameD3DDevice->CreatePixelShader(pFunction, ppShader);
}

// 0x00074c40
HRESULT __stdcall IDirect3DDevice9Hook::SetPixelShader(IDirect3DPixelShader9* pShader)
{
    return g_gameD3DDevice->SetPixelShader(pShader);
}

// 0x00074c60
HRESULT __stdcall IDirect3DDevice9Hook::GetPixelShader(IDirect3DPixelShader9** ppShader)
{
    return g_gameD3DDevice->GetPixelShader(ppShader);
}

// 0x00074c80
HRESULT __stdcall IDirect3DDevice9Hook::SetPixelShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    return g_gameD3DDevice->SetPixelShaderConstantF(StartRegister, pConstantData, Vector4fCount);
}

// 0x00074ca0
HRESULT __stdcall IDirect3DDevice9Hook::GetPixelShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return g_gameD3DDevice->GetPixelShaderConstantF(StartRegister, pConstantData, Vector4fCount);
}

// 0x00074cc0
HRESULT __stdcall IDirect3DDevice9Hook::SetPixelShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return g_gameD3DDevice->SetPixelShaderConstantI(StartRegister, pConstantData, Vector4iCount);
}

// 0x00074ce0
HRESULT __stdcall IDirect3DDevice9Hook::GetPixelShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return g_gameD3DDevice->GetPixelShaderConstantI(StartRegister, pConstantData, Vector4iCount);
}

// 0x00074d00
HRESULT __stdcall IDirect3DDevice9Hook::SetPixelShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return g_gameD3DDevice->SetPixelShaderConstantB(StartRegister, pConstantData, BoolCount);
}

// 0x00074d20
HRESULT __stdcall IDirect3DDevice9Hook::GetPixelShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return g_gameD3DDevice->GetPixelShaderConstantB(StartRegister, pConstantData, BoolCount);
}

// 0x00074d40
HRESULT __stdcall IDirect3DDevice9Hook::DrawRectPatch(UINT Handle, CONST float* pNumSegs, CONST D3DRECTPATCH_INFO* pRectPatchInfo)
{
    return g_gameD3DDevice->DrawRectPatch(Handle, pNumSegs, pRectPatchInfo);
}

// 0x00074d60
HRESULT __stdcall IDirect3DDevice9Hook::DrawTriPatch(UINT Handle, CONST float* pNumSegs, CONST D3DTRIPATCH_INFO* pTriPatchInfo)
{
    return g_gameD3DDevice->DrawTriPatch(Handle, pNumSegs, pTriPatchInfo);
}

// 0x00074d80
HRESULT __stdcall IDirect3DDevice9Hook::DeletePatch(UINT Handle)
{
    return g_gameD3DDevice->DeletePatch(Handle);
}

// 0x00074da0
HRESULT __stdcall IDirect3DDevice9Hook::CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery)
{
    return g_gameD3DDevice->CreateQuery(Type, ppQuery);
}

// 0x00074dc0
extern "C" char asm_d_2e8c2a07b8[];
#pragma comment(linker, "/alternatename:_asm_d_2e8c2a07b8=?g_nametagNameFormat@@3QBDB") // @0x1011c7b8
extern "C" char asm_d_4b508807da[];
#pragma comment(linker, "/alternatename:_asm_d_4b508807da=?g_nametagBone@@3UCVector@@A") // @0x1017ebcc
extern "C" char asm_d_4fdc36f7ea[];
#pragma comment(linker, "/alternatename:_asm_d_4fdc36f7ea=?g_devicePlayerTags@@3PAVCPlayerTags@@A") // @0x102ac9d8
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_7d58083fcc[];
#pragma comment(linker, "/alternatename:_asm_d_7d58083fcc=?g_nametagName@@3PADA") // @0x1017eb08
extern "C" char asm_d_85d506cd4a[];
#pragma comment(linker, "/alternatename:_asm_d_85d506cd4a=?g_nametagVehicleMatrix@@3VCMatrix@@A") // @0x1017e988
extern "C" char asm_d_8ba3ff54ea[];
#pragma comment(linker, "/alternatename:_asm_d_8ba3ff54ea=?g_nametagDrawPosition@@3UCVector@@A") // @0x1017ebf4
extern "C" char asm_d_d4d5133605[];
#pragma comment(linker, "/alternatename:_asm_d_d4d5133605=?g_nametagLocalMatrix@@3VCMatrix@@A") // @0x1017eb88
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" char asm_d_ffaa743e3f[];
#pragma comment(linker, "/alternatename:_asm_d_ffaa743e3f=?g_nametagLineOfSightCommand@@3UOpcodeInfo@Scripting@@B") // @0x1011c7a4
extern "C" void asm_f_091c7dc5e9();
#pragma comment(linker, "/alternatename:_asm_f_091c7dc5e9=?GetStatus@CRemotePlayer@@QAEHXZ")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_1b16966d6f();
#pragma comment(linker, "/alternatename:_asm_f_1b16966d6f=?GetBonePosition@CPed@@QAEKHPAUCVector@@@Z")
extern "C" void asm_f_2bf2193ddf();
#pragma comment(linker, "/alternatename:_asm_f_2bf2193ddf=?ProcessCommand@Scripting@@YAKPBUOpcodeInfo@1@ZZ")
extern "C" void asm_f_2cb4f56b05();
#pragma comment(linker, "/alternatename:_asm_f_2cb4f56b05=?DoesExist@CEntity@@QAEHXZ")
extern "C" void asm_f_5db59c0fa2();
#pragma comment(linker, "/alternatename:_asm_f_5db59c0fa2=?IsRC@CVehicle@@QAEHXZ")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_88d60e8259();
#pragma comment(linker, "/alternatename:_asm_f_88d60e8259=_sprintf")
extern "C" void asm_f_a3dbba76e0();
#pragma comment(linker, "/alternatename:_asm_f_a3dbba76e0=?BeginLabel@CPlayerTags@@QAEXXZ")
extern "C" void asm_f_ba449d2c63();
#pragma comment(linker, "/alternatename:_asm_f_ba449d2c63=?GetDistanceToCamera@CEntity@@QAEMXZ")
extern "C" void asm_f_e067c015a0();
#pragma comment(linker, "/alternatename:_asm_f_e067c015a0=?GetInternalAim@AimStuff@@YGPAUCameraAim@@XZ")
extern "C" void asm_f_e37ac465e4();
#pragma comment(linker, "/alternatename:_asm_f_e37ac465e4=?EndLabel@CPlayerTags@@QAEXXZ")
extern "C" void asm_f_e4a6e16ee1();
#pragma comment(linker, "/alternatename:_asm_f_e4a6e16ee1=?GetColorAsARGB@CRemotePlayer@@QAEKXZ")
extern "C" void asm_f_eb5ab76064();
#pragma comment(linker, "/alternatename:_asm_f_eb5ab76064=?GetName@CPlayerPool@@QAEPBDG@Z")
extern "C" void asm_f_f02eeed355();
#pragma comment(linker, "/alternatename:_asm_f_f02eeed355=?DrawLabel@CPlayerTags@@QAEXPBUCVector@@PBDKMEH@Z")
__declspec(naked) void ClientDrawLabels()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x58 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10075032
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x48 __asm _emit 0x38  ; mov cl, byte ptr [eax + 0x38]
    __asm _emit 0x84 __asm _emit 0xc9  ; test cl, cl
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x47 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10075032
    __asm mov ecx, dword ptr [asm_d_4fdc36f7ea]  ; 8b0dd8c92a10
    __asm call asm_f_a3dbba76e0
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3de]
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x8b __asm _emit 0x5a __asm _emit 0x08  ; mov ebx, dword ptr [edx + 8]
    __asm push offset asm_d_d4d5133605  ; 6888eb1710
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_6975d070f0
    __asm _emit 0x8b __asm _emit 0x43 __asm _emit 0x22  ; mov eax, dword ptr [ebx + 0x22]
    __asm _emit 0x33 __asm _emit 0xff  ; xor edi, edi
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0xfa __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x10075027
    __asm _emit 0x8d __asm _emit 0x49 __asm _emit 0x00  ; lea ecx, [ecx]
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0xff __asm _emit 0xec __asm _emit 0x03  ; cmp di, 0x3ec
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0xdf __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1007501a
    __asm _emit 0x0f __asm _emit 0xb7 __asm _emit 0xc7  ; movzx eax, di
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x83 __asm _emit 0xd6 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [ebx + eax*4 + 0xfd6]
    __asm _emit 0x83 __asm _emit 0xf9 __asm _emit 0x01  ; cmp ecx, 1
    __asm _emit 0x8d __asm _emit 0x04 __asm _emit 0x83  ; lea eax, [ebx + eax*4]
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xc9 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1007501a
    __asm _emit 0x8b __asm _emit 0x40 __asm _emit 0x26  ; mov eax, dword ptr [eax + 0x26]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xbe __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x08  ; mov esi, dword ptr [eax + 8]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xb3 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x8b __asm _emit 0x6e __asm _emit 0x04  ; mov ebp, dword ptr [esi + 4]
    __asm _emit 0x85 __asm _emit 0xed  ; test ebp, ebp
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xa8 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x8a __asm _emit 0x46 __asm _emit 0x1a  ; mov al, byte ptr [esi + 0x1a]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9d __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x10  ; mov eax, dword ptr [esi + 0x10]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x92 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_ba449d2c63
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x91 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [ecx + 0x3d5]
    __asm _emit 0xd8 __asm _emit 0x5a __asm _emit 0x27  ; fcomp dword ptr [edx + 0x27]
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x8a __asm _emit 0x71 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jp 0x1007501a
    __asm _emit 0x80 __asm _emit 0x7e __asm _emit 0x1a __asm _emit 0x13  ; cmp byte ptr [esi + 0x1a], 0x13
    __asm _emit 0x75 __asm _emit 0x41  ; jne 0x10074ef0
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x3a  ; je 0x10074ef0
    __asm call asm_f_5db59c0fa2
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x31  ; je 0x10074ef0
    __asm _emit 0x8b __asm _emit 0x4e __asm _emit 0x08  ; mov ecx, dword ptr [esi + 8]
    __asm push offset asm_d_85d506cd4a  ; 6888e91710
    __asm call asm_f_6975d070f0
    __asm mov eax, dword ptr [asm_d_85d506cd4a+48]  ; a1b8e91710
    __asm mov ecx, dword ptr [asm_d_85d506cd4a+52]  ; 8b0dbce91710
    __asm mov edx, dword ptr [asm_d_85d506cd4a+56]  ; 8b15c0e91710
    __asm mov dword ptr [asm_d_4b508807da], eax  ; a3cceb1710
    __asm mov dword ptr [asm_d_4b508807da+4], ecx  ; 890dd0eb1710
    __asm mov dword ptr [asm_d_4b508807da+8], edx  ; 8915d4eb1710
    __asm _emit 0xeb __asm _emit 0x2e  ; jmp 0x10074f1e
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_2cb4f56b05
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x1b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007501a
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm mov dword ptr [asm_d_4b508807da], eax  ; a3cceb1710
    __asm push offset asm_d_4b508807da  ; 68cceb1710
    __asm mov dword ptr [asm_d_4b508807da+4], eax  ; a3d0eb1710
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm mov dword ptr [asm_d_4b508807da+8], eax  ; a3d4eb1710
    __asm call asm_f_1b16966d6f
    __asm mov ecx, dword ptr [asm_d_4b508807da]  ; 8b0dcceb1710
    __asm mov edx, dword ptr [asm_d_4b508807da+4]  ; 8b15d0eb1710
    __asm mov eax, dword ptr [asm_d_4b508807da+8]  ; a1d4eb1710
    __asm mov dword ptr [asm_d_8ba3ff54ea], ecx  ; 890df4eb1710
    __asm mov dword ptr [asm_d_8ba3ff54ea+4], edx  ; 8915f8eb1710
    __asm mov dword ptr [asm_d_8ba3ff54ea+8], eax  ; a3fceb1710
    __asm call asm_f_e067c015a0
    __asm mov edx, dword ptr [asm_d_6bb765ddf4]  ; 8b1524ca2a10
    __asm _emit 0x8b __asm _emit 0x92 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [edx + 0x3d5]
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x38 __asm _emit 0x4a __asm _emit 0x2f  ; cmp byte ptr [edx + 0x2f], cl
    __asm _emit 0x74 __asm _emit 0x4b  ; je 0x10074fa3
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x14  ; fld dword ptr [eax + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x30  ; sub esp, 0x30
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; fstp qword ptr [esp + 0x28]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x10  ; fld dword ptr [eax + 0x10]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp qword ptr [esp + 0x20]
    __asm _emit 0xd9 __asm _emit 0x40 __asm _emit 0x0c  ; fld dword ptr [eax + 0xc]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm fld dword ptr [asm_d_8ba3ff54ea+8]  ; d905fceb1710
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm fld dword ptr [asm_d_8ba3ff54ea+4]  ; d905f8eb1710
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm fld dword ptr [asm_d_8ba3ff54ea]  ; d905f4eb1710
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm push offset asm_d_ffaa743e3f  ; 68a4c71110
    __asm call asm_f_2bf2193ddf
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x48  ; add esp, 0x48
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x8b __asm _emit 0x90 __asm _emit 0xd5 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + 0x3d5]
    __asm _emit 0x8a __asm _emit 0x42 __asm _emit 0x2f  ; mov al, byte ptr [edx + 0x2f]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x10074fb9
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x61  ; je 0x1007501a
    __asm _emit 0x57  ; push edi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x8b __asm _emit 0xcb  ; mov ecx, ebx
    __asm call asm_f_eb5ab76064
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_2e8c2a07b8  ; 68b8c71110
    __asm push offset asm_d_7d58083fcc  ; 6808eb1710
    __asm call asm_f_88d60e8259
    __asm _emit 0x8b __asm _emit 0x46 __asm _emit 0x1c  ; mov eax, dword ptr [esi + 0x1c]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x10  ; add esp, 0x10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x75 __asm _emit 0x3e  ; jne 0x1007501a
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_091c7dc5e9
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x33 __asm _emit 0xc9  ; xor ecx, ecx
    __asm _emit 0x8a __asm _emit 0x88 __asm _emit 0x34 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov cl, byte ptr [eax + 0x234]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xcd  ; mov ecx, ebp
    __asm call asm_f_ba449d2c63
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xd9 __asm _emit 0x1c __asm _emit 0x24  ; fstp dword ptr [esp]
    __asm call asm_f_e4a6e16ee1
    __asm mov ecx, dword ptr [asm_d_4fdc36f7ea]  ; 8b0dd8c92a10
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_7d58083fcc  ; 6808eb1710
    __asm push offset asm_d_8ba3ff54ea  ; 68f4eb1710
    __asm call asm_f_f02eeed355
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x47  ; inc edi
    __asm _emit 0x3b __asm _emit 0xf8  ; cmp edi, eax
    __asm _emit 0x0f __asm _emit 0x8e __asm _emit 0x09 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jle 0x10074e30
    __asm mov ecx, dword ptr [asm_d_4fdc36f7ea]  ; 8b0dd8c92a10
    __asm call asm_f_e37ac465e4
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc3  ; ret 
}

// 0x00075040
extern "C" char asm_d_0f7cb13c51[];
#pragma comment(linker, "/alternatename:_asm_d_0f7cb13c51=?g_renderScreenshotRequested@@3KA") // @0x1016be7c
extern "C" char asm_d_30e2f4c6ab[];
#pragma comment(linker, "/alternatename:_asm_d_30e2f4c6ab=?g_screenshotFailureMessage@@3QBDB") // @0x1011c7c0
extern "C" void asm_g_116248();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_aaf1c3989f[];
#pragma comment(linker, "/alternatename:_asm_d_aaf1c3989f=?g_gameD3DDevice@@3PAUIDirect3DDevice9@@A") // @0x102ac9d0
extern "C" char asm_d_b66b16524f[];
#pragma comment(linker, "/alternatename:_asm_d_b66b16524f=?g_screenshotTakenMessage@@3QBDB") // @0x1011c7dc
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" void asm_f_4fd143b53a();
#pragma comment(linker, "/alternatename:_asm_f_4fd143b53a=??3@YAXPAX@Z")
extern "C" void asm_f_57732ad8bf();
#pragma comment(linker, "/alternatename:_asm_f_57732ad8bf=_D3DXSaveSurfaceToFileA@20")
extern "C" void asm_f_66ff0325bc();
#pragma comment(linker, "/alternatename:_asm_f_66ff0325bc=?ClientFindScreenshotFilename@@YAHPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z")
extern "C" void asm_f_9d585b9562();
#pragma comment(linker, "/alternatename:_asm_f_9d585b9562=?AddDebugMessage@CChat@@QAAXPBDZZ")
extern "C" void asm_f_d751117ddb();
#pragma comment(linker, "/alternatename:_asm_f_d751117ddb=?AddInfoMessage@CChat@@QAAXPBDZZ")
__declspec(naked) void ClientCaptureScreenshot()
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_116248 + 8  ; 6848621110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x38  ; sub esp, 0x38
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm mov dword ptr [asm_d_0f7cb13c51], ebx  ; 891d7cbe1610
    __asm _emit 0xc7 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44 __asm _emit 0x0f __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x44], 0xf
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x40  ; mov dword ptr [esp + 0x40], ebx
    __asm _emit 0x88 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x30  ; mov byte ptr [esp + 0x30], bl
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x2c  ; lea eax, [esp + 0x2c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], ebx
    __asm call asm_f_66ff0325bc
    __asm mov ecx, dword ptr [asm_d_aaf1c3989f]  ; 8b0dd0c92a10
    __asm mov esi, dword ptr [GetSystemMetrics]  ; 8b3518741110
    __asm _emit 0x8b __asm _emit 0x29  ; mov ebp, dword ptr [ecx]
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; lea edx, [esp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x6a __asm _emit 0x15  ; push 0x15
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8b __asm _emit 0xf8  ; mov edi, eax
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x50  ; push eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x50  ; push eax
    __asm mov eax, dword ptr [asm_d_aaf1c3989f]  ; a1d0c92a10
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x95 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ebp + 0x90]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm mov eax, dword ptr [asm_d_aaf1c3989f]  ; a1d0c92a10
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x91 __asm _emit 0x84 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; call dword ptr [ecx + 0x84]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0xbe __asm _emit 0x10 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov esi, 0x10
    __asm _emit 0x0f __asm _emit 0x8c __asm _emit 0x92 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jl 0x10075167
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; lea eax, [esp + 0x14]
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], ebx
    __asm _emit 0x89 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; mov dword ptr [esp + 0x18], ebx
    __asm _emit 0x8b __asm _emit 0x0d __asm _emit 0x1c __asm _emit 0x7c __asm _emit 0xc9 __asm _emit 0x00  ; mov ecx, dword ptr [0xc97c1c]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x51  ; push ecx
    __asm call dword ptr [ClientToScreen]  ; ff1528741110
    __asm _emit 0xa1 __asm _emit 0x1c __asm _emit 0x7c __asm _emit 0xc9 __asm _emit 0x00  ; mov eax, dword ptr [0xc97c1c]
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x1c  ; lea edx, [esp + 0x1c]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm call dword ptr [GetClientRect]  ; ff1584731110
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov ecx, dword ptr [esp + 0x1c]
    __asm _emit 0x8b __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x24  ; mov ebp, dword ptr [esp + 0x24]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x03 __asm _emit 0xe8  ; add ebp, eax
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x18  ; mov eax, dword ptr [esp + 0x18]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; mov dword ptr [esp + 0x1c], ecx
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov ecx, dword ptr [esp + 0x28]
    __asm _emit 0x03 __asm _emit 0xd0  ; add edx, eax
    __asm _emit 0x03 __asm _emit 0xc8  ; add ecx, eax
    __asm _emit 0x39 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x44  ; cmp dword ptr [esp + 0x44], esi
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; mov eax, dword ptr [esp + 0x30]
    __asm _emit 0x89 __asm _emit 0x6c __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], ebp
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov dword ptr [esp + 0x20], edx
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; mov dword ptr [esp + 0x28], ecx
    __asm _emit 0x73 __asm _emit 0x04  ; jae 0x1007513e
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x30  ; lea eax, [esp + 0x30]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x1c  ; lea ecx, [esp + 0x1c]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x52  ; push edx
    __asm _emit 0x6a __asm _emit 0x03  ; push 3
    __asm _emit 0x50  ; push eax
    __asm call asm_f_57732ad8bf
    __asm mov eax, dword ptr [asm_d_d134332113]  ; a110ca2a10
    __asm _emit 0x57  ; push edi
    __asm push offset asm_d_b66b16524f  ; 68dcc71110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_d751117ddb
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x0c  ; add esp, 0xc
    __asm _emit 0xeb __asm _emit 0x14  ; jmp 0x1007517b
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm push offset asm_d_30e2f4c6ab  ; 68c0c71110
    __asm _emit 0x51  ; push ecx
    __asm call asm_f_9d585b9562
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x44  ; mov eax, dword ptr [esp + 0x44]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x3b __asm _emit 0xc6  ; cmp eax, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x72 __asm _emit 0x0d  ; jb 0x10075194
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x20  ; mov edx, dword ptr [esp + 0x20]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_4fd143b53a
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x04  ; add esp, 4
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x38  ; mov ecx, dword ptr [esp + 0x38]
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x44  ; add esp, 0x44
    __asm _emit 0xc3  ; ret 
}

// 0x000751b0
extern "C" char asm_d_0f7cb13c51[];
#pragma comment(linker, "/alternatename:_asm_d_0f7cb13c51=?g_renderScreenshotRequested@@3KA") // @0x1016be7c
extern "C" char asm_d_14d9e2cedd[];
#pragma comment(linker, "/alternatename:_asm_d_14d9e2cedd=?g_renderDialog@@3PAVCDialog@@A") // @0x102ac9e0
extern "C" char asm_d_263dd77f31[];
#pragma comment(linker, "/alternatename:_asm_d_263dd77f31=?g_renderPanel@@3PAVCRenderPanel@@A") // @0x102ac9e4
extern "C" char asm_d_34bf50d146[];
#pragma comment(linker, "/alternatename:_asm_d_34bf50d146=__real@40000000") // @0x101181a8
extern "C" char asm_d_38e56ac0f6[];
#pragma comment(linker, "/alternatename:_asm_d_38e56ac0f6=__real@41a00000") // @0x10117874
// 0x0011c800
extern __declspec(selectany) const char asm_d_ea0d1e822e[135] = "[id: %d, type: %d subtype: %d Health: %.1f preloaded: %u]\x0a""Distance: %.2fm\x0a""PassengerSeats: %u\x0a""cPos: %.3f,%.3f,%.3f\x0a""sPos: %.3f,%.3f,%.3f";
extern "C" char asm_d_44a16ab2cd[];
#pragma comment(linker, "/alternatename:_asm_d_44a16ab2cd=?g_renderTextDrawSelection@@3PAVCTextDrawSelection@@A") // @0x102ac9f8
extern "C" char asm_d_4c93f40605[];
#pragma comment(linker, "/alternatename:_asm_d_4c93f40605=?g_renderChatBubble@@3PAVCChatBubble@@A") // @0x102aca08
extern "C" char asm_d_5d84cb994c[];
#pragma comment(linker, "/alternatename:_asm_d_5d84cb994c=?g_deviceObjectEdit@@3PAEA") // @0x102ac9f0
extern "C" char asm_d_6bb765ddf4[];
#pragma comment(linker, "/alternatename:_asm_d_6bb765ddf4=?g_pNetGame@@3PAXA") // @0x102aca24
extern "C" char asm_d_6e5ebb5962[];
#pragma comment(linker, "/alternatename:_asm_d_6e5ebb5962=?g_renderGroundHeight@@3P6AMMM@ZA") // @0x10140bdc
extern "C" char asm_d_714c7c2b74[];
#pragma comment(linker, "/alternatename:_asm_d_714c7c2b74=?g_pInput@@3PAVCInput@@A") // @0x102aca14
extern "C" char asm_d_7d5fdc4ed5[];
#pragma comment(linker, "/alternatename:_asm_d_7d5fdc4ed5=?g_renderFirstDialog@@3PAVCDXUTDialog@@A") // @0x102acab4
extern "C" char asm_d_8fd4fbcca7[];
#pragma comment(linker, "/alternatename:_asm_d_8fd4fbcca7=??_C@_01NOFIACDB@w?$AA@") // @0x1011bbd4
extern "C" char asm_d_9028611927[];
#pragma comment(linker, "/alternatename:_asm_d_9028611927=?g_renderHelp@@3PAVCHelpDialog@@A") // @0x102aca04
extern "C" char asm_d_9d35e96150[];
#pragma comment(linker, "/alternatename:_asm_d_9d35e96150=?g_renderServerNetStats@@3PAVCSrvNetStats@@A") // @0x102aca00
extern "C" char asm_d_a8784a2033[];
#pragma comment(linker, "/alternatename:_asm_d_a8784a2033=?g_clientSettings@@3UClientSettings@@A") // @0x102abe78
extern "C" char asm_d_aaf1c3989f[];
#pragma comment(linker, "/alternatename:_asm_d_aaf1c3989f=?g_gameD3DDevice@@3PAUIDirect3DDevice9@@A") // @0x102ac9d0
extern "C" char asm_d_ac144019df[];
#pragma comment(linker, "/alternatename:_asm_d_ac144019df=?g_renderObjectSelection@@3PAVCObjectSelection@@A") // @0x102ac9f4
extern "C" char asm_d_b20ee7a983[];
#pragma comment(linker, "/alternatename:_asm_d_b20ee7a983=?g_renderNetStats@@3PAVCNetStats@@A") // @0x102ac9fc
extern "C" void asm_g_11626b();  // unwind funclets and handler stub, at the end of the file
extern "C" char asm_d_cec89b89de[];
#pragma comment(linker, "/alternatename:_asm_d_cec89b89de=?g_renderShowVehicleInfo@@3EA") // @0x102aca48
extern "C" char asm_d_d134332113[];
#pragma comment(linker, "/alternatename:_asm_d_d134332113=?g_pChat@@3PAVCChat@@A") // @0x102aca10
extern "C" char asm_d_d8b1624cf6[];
#pragma comment(linker, "/alternatename:_asm_d_d8b1624cf6=?g_deviceScoreboard@@3PAVCScoreboard@@A") // @0x102ac9dc
extern "C" char asm_d_d903194c5c[];
#pragma comment(linker, "/alternatename:_asm_d_d903194c5c=?g_deviceDeathWindow@@3PAEA") // @0x102aca18
extern "C" char asm_d_e6d140affd[];
#pragma comment(linker, "/alternatename:_asm_d_e6d140affd=?g_renderAudioStream@@3PAVCAudioStream@@A") // @0x102aca1c
extern "C" char asm_d_e9e0b6b11b[];
#pragma comment(linker, "/alternatename:_asm_d_e9e0b6b11b=?g_deviceLabel@@3PAVCLabel@@A") // @0x102ac9ec
extern "C" char asm_d_f29bfd3b43[];
#pragma comment(linker, "/alternatename:_asm_d_f29bfd3b43=?g_renderSecondDialog@@3PAVCDXUTDialog@@A") // @0x102acabc
extern "C" char asm_d_f8365cd8f7[];
#pragma comment(linker, "/alternatename:_asm_d_f8365cd8f7=?g_renderDownloadWindow@@3PAVCDownloadWindow@@A") // @0x102ac9e8
extern "C" char asm_d_fd4553962f[];
#pragma comment(linker, "/alternatename:_asm_d_fd4553962f=?g_pGame@@3PAVCGame@@A") // @0x102aca3c
extern "C" void asm_f_1242abf3ea();
#pragma comment(linker, "/alternatename:_asm_f_1242abf3ea=?OnRender@CDXUTDialog@@QAEJM@Z")
extern "C" void asm_f_16e6bea4b5();
#pragma comment(linker, "/alternatename:_asm_f_16e6bea4b5=?GetPlayerPed@CGame@@QAEPAVCPed@@XZ")
extern "C" void asm_f_1b6ef00313();
#pragma comment(linker, "/alternatename:_asm_f_1b6ef00313=?ClientDrawLabels@@YAXXZ")
extern "C" void asm_f_1f16ea1d7e();
#pragma comment(linker, "/alternatename:_asm_f_1f16ea1d7e=?GameDeviceIntegrityCycle@@YAXXZ")
extern "C" void asm_f_26a8b4370d();
#pragma comment(linker, "/alternatename:_asm_f_26a8b4370d=?Draw@CDownloadWindow@@QAEXXZ")
extern "C" void asm_f_2d3d9b2f56();
#pragma comment(linker, "/alternatename:_asm_f_2d3d9b2f56=?GameDebugDraw@@YAXXZ")
extern "C" void asm_f_357d0a49f6();
#pragma comment(linker, "/alternatename:_asm_f_357d0a49f6=?Begin@CLabel@@QAEXXZ")
extern "C" void asm_f_3b8c2de9b9();
#pragma comment(linker, "/alternatename:_asm_f_3b8c2de9b9=?ClientDrawPlayerTags@@YAXXZ")
extern "C" void asm_f_47ecd60387();
#pragma comment(linker, "/alternatename:_asm_f_47ecd60387=?Draw@CLabel@@QAEXPBUCVector@@PBDKHE@Z")
extern "C" void asm_f_48267dc318();
#pragma comment(linker, "/alternatename:_asm_f_48267dc318=?Draw@CDeathWindow@@QAEXXZ")
extern "C" void asm_f_4cbc4d0037();
#pragma comment(linker, "/alternatename:_asm_f_4cbc4d0037=?Show@CHelpDialog@@QAEXXZ")
extern "C" void asm_f_4e2a923d68();
#pragma comment(linker, "/alternatename:_asm_f_4e2a923d68=?IsMenuVisible@CGame@@QAEHXZ")
extern "C" void asm_f_54fb1107a6();
#pragma comment(linker, "/alternatename:_asm_f_54fb1107a6=?GetHealth@CVehicle@@QAEMXZ")
extern "C" void asm_f_55d9bbd390();
#pragma comment(linker, "/alternatename:_asm_f_55d9bbd390=?Draw@CRenderPanel@@QAEXXZ")
extern "C" void asm_f_5bcc977b8a();
#pragma comment(linker, "/alternatename:_asm_f_5bcc977b8a=?DrawInfo@CAudioStream@@QAEXXZ")
extern "C" void asm_f_61670ac002();
#pragma comment(linker, "/alternatename:_asm_f_61670ac002=?Draw@CObjectSelection@@QAEXXZ")
extern "C" void asm_f_6712370bef();
#pragma comment(linker, "/alternatename:_asm_f_6712370bef=?WriteBits@BitStream@RakNet@@QAEXPBEH_N@Z")
extern "C" void asm_f_6975d070f0();
#pragma comment(linker, "/alternatename:_asm_f_6975d070f0=?GetMatrix@CEntity@@QAEXPAVCMatrix@@@Z")
extern "C" void asm_f_6d8b50eae7();
#pragma comment(linker, "/alternatename:_asm_f_6d8b50eae7=?Draw@CScoreboard@@QAEXXZ")
extern "C" void asm_f_730f536c65();
#pragma comment(linker, "/alternatename:_asm_f_730f536c65=?Draw@CSrvNetStats@@QAEXXZ")
extern "C" void asm_f_735133384f();
#pragma comment(linker, "/alternatename:_asm_f_735133384f=?GetDistanceToLocalPlayer@CEntity@@QAEMXZ")
extern "C" void asm_f_763192ef71();
#pragma comment(linker, "/alternatename:_asm_f_763192ef71=?Draw@CNetStats@@QAEXXZ")
extern "C" void asm_f_7d31dc8d90();
#pragma comment(linker, "/alternatename:_asm_f_7d31dc8d90=?End@CLabel@@QAEXXZ")
extern "C" void asm_f_83835d7c35();
#pragma comment(linker, "/alternatename:_asm_f_83835d7c35=?ClientProcessMenuTransition@@YAXXZ")
extern "C" void asm_f_88d60e8259();
#pragma comment(linker, "/alternatename:_asm_f_88d60e8259=_sprintf")
extern "C" void asm_f_8986ea64a1();
#pragma comment(linker, "/alternatename:_asm_f_8986ea64a1=??0BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_8e4656a60c();
#pragma comment(linker, "/alternatename:_asm_f_8e4656a60c=?ClientCaptureScreenshot@@YAXXZ")
extern "C" void asm_f_8fbdf96a04();
#pragma comment(linker, "/alternatename:_asm_f_8fbdf96a04=?Render@CObjectEdit@@QAEXXZ")
extern "C" void asm_f_91c1b8d901();
#pragma comment(linker, "/alternatename:_asm_f_91c1b8d901=?Process@CTextDrawSelection@@QAEXXZ")
extern "C" void asm_f_9886734b44();
#pragma comment(linker, "/alternatename:_asm_f_9886734b44=?Draw@CChat@@QAEXXZ")
extern "C" void asm_f_9959ce9cb1();
#pragma comment(linker, "/alternatename:_asm_f_9959ce9cb1=?Draw@CLabelPool@@QAEXXZ")
extern "C" void asm_f_a03a7c9b9b();
#pragma comment(linker, "/alternatename:_asm_f_a03a7c9b9b=?GetModelIndex@CEntity@@QAEHXZ")
extern "C" void asm_f_a2c7e52bac();
#pragma comment(linker, "/alternatename:_asm_f_a2c7e52bac=?Draw@CDialog@@QAEXXZ")
extern "C" void asm_f_b84e6faa19();
#pragma comment(linker, "/alternatename:_asm_f_b84e6faa19=??1BitStream@RakNet@@QAE@XZ")
extern "C" void asm_f_c22a5a2898();
#pragma comment(linker, "/alternatename:_asm_f_c22a5a2898=?Draw@CChatBubble@@QAEXXZ")
extern "C" void asm_f_df92b50974();
#pragma comment(linker, "/alternatename:_asm_f_df92b50974=?GetMaxPassengers@CVehicle@@QAEEXZ")
extern "C" void asm_f_ec2d84a778();
#pragma comment(linker, "/alternatename:_asm_f_ec2d84a778=?GetSubtype@CVehicle@@QAEHXZ")
extern "C" void asm_f_f5ea2e5e22();
#pragma comment(linker, "/alternatename:_asm_f_f5ea2e5e22=?GetDrunkLevel@CPed@@QAEKXZ")
extern "C" void asm_f_fa4f352d3d();
#pragma comment(linker, "/alternatename:_asm_f_fa4f352d3d=?EnableCursor@CInput@@QAEXXZ")
extern "C" void asm_f_fb2ad75655();
#pragma comment(linker, "/alternatename:_asm_f_fb2ad75655=?EnableHUD@CGame@@QAEXH@Z")
__declspec(naked) HRESULT __stdcall IDirect3DDevice9Hook::Present(CONST RECT* source, CONST RECT* dest, HWND window, CONST RGNDATA* dirty)
{
    // Official instructions, transcribed (see tools: asmgen.py).
    __asm _emit 0x55  ; push ebp
    __asm _emit 0x8b __asm _emit 0xec  ; mov ebp, esp
    __asm _emit 0x83 __asm _emit 0xe4 __asm _emit 0xf8  ; and esp, 0xfffffff8
    __asm _emit 0x6a __asm _emit 0xff  ; push -1
    __asm push offset asm_g_11626b + 11  ; 686b621110
    __asm _emit 0x64 __asm _emit 0xa1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr fs:[0]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x25 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], esp
    __asm _emit 0x81 __asm _emit 0xec __asm _emit 0x80 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; sub esp, 0x280
    __asm mov eax, dword ptr [asm_d_0f7cb13c51]  ; a17cbe1610
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x56  ; push esi
    __asm _emit 0x57  ; push edi
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100751e2
    __asm call asm_f_8e4656a60c
    __asm call asm_f_83835d7c35
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_4e2a923d68
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xd1 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100755cb
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x70 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10075477
    __asm _emit 0x8b __asm _emit 0x80 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov eax, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x70 __asm _emit 0x0c  ; mov esi, dword ptr [eax + 0xc]
    __asm call asm_f_3b8c2de9b9
    __asm call asm_f_1b6ef00313
    __asm mov ecx, dword ptr [asm_d_e6d140affd]  ; 8b0d1cca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075229
    __asm call asm_f_5bcc977b8a
    __asm mov al, byte ptr [asm_d_cec89b89de]  ; a048ca2a10
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x78 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100753ae
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075245
    __asm call asm_f_357d0a49f6
    __asm _emit 0x33 __asm _emit 0xc0  ; xor eax, eax
    __asm _emit 0x8d __asm _emit 0xbe __asm _emit 0xd8 __asm _emit 0x1a __asm _emit 0x01 __asm _emit 0x00  ; lea edi, [esi + 0x11ad8]
    __asm _emit 0x81 __asm _emit 0xc6 __asm _emit 0x74 __asm _emit 0x30 __asm _emit 0x00 __asm _emit 0x00  ; add esi, 0x3074
    __asm _emit 0x33 __asm _emit 0xdb  ; xor ebx, ebx
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], esi
    __asm _emit 0x0f __asm _emit 0x83 __asm _emit 0x16 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jae 0x1007537d
    __asm _emit 0x8b __asm _emit 0x06  ; mov eax, dword ptr [esi]
    __asm _emit 0x83 __asm _emit 0xf8 __asm _emit 0x01  ; cmp eax, 1
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0x0b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x1007537d
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x03 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007537d
    __asm _emit 0x8b __asm _emit 0xb6 __asm _emit 0xc0 __asm _emit 0xe0 __asm _emit 0xff __asm _emit 0xff  ; mov esi, dword ptr [esi - 0x1f40]
    __asm _emit 0x85 __asm _emit 0xf6  ; test esi, esi
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xf5 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x1007537d
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_735133384f
    __asm fcomp dword ptr [asm_d_38e56ac0f6]  ; d81d74781110
    __asm _emit 0xdf __asm _emit 0xe0  ; fnstsw ax
    __asm _emit 0xf6 __asm _emit 0xc4 __asm _emit 0x41  ; test ah, 0x41
    __asm _emit 0x0f __asm _emit 0x8a __asm _emit 0xdd __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jp 0x1007537d
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x28  ; lea ecx, [esp + 0x28]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_6975d070f0
    __asm _emit 0xd9 __asm _emit 0x47 __asm _emit 0x04  ; fld dword ptr [edi + 4]
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x60  ; mov ecx, dword ptr [esp + 0x60]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x58  ; mov edx, dword ptr [esp + 0x58]
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x5c  ; mov eax, dword ptr [esp + 0x5c]
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x30  ; sub esp, 0x30
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x28  ; fstp qword ptr [esp + 0x28]
    __asm _emit 0x89 __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x54  ; mov dword ptr [esp + 0x54], ecx
    __asm _emit 0xd9 __asm _emit 0x07  ; fld dword ptr [edi]
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp qword ptr [esp + 0x20]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x4c  ; mov dword ptr [esp + 0x4c], edx
    __asm _emit 0xd9 __asm _emit 0x47 __asm _emit 0xfc  ; fld dword ptr [edi - 4]
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x50  ; mov dword ptr [esp + 0x50], eax
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x18  ; fstp qword ptr [esp + 0x18]
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x90 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0x90]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x10  ; fstp qword ptr [esp + 0x10]
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0x8c]
    __asm _emit 0xdd __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x08  ; fstp qword ptr [esp + 8]
    __asm _emit 0xd9 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x88 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; fld dword ptr [esp + 0x88]
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm call asm_f_df92b50974
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0xd0  ; movzx edx, al
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_735133384f
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm call asm_f_a03a7c9b9b
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x0f __asm _emit 0xb6 __asm _emit 0x94 __asm _emit 0x08 __asm _emit 0xde __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; movzx edx, byte ptr [eax + ecx - 0x122]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_54fb1107a6
    __asm _emit 0x83 __asm _emit 0xec __asm _emit 0x08  ; sub esp, 8
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm _emit 0xdd __asm _emit 0x1c __asm _emit 0x24  ; fstp qword ptr [esp]
    __asm call asm_f_ec2d84a778
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8b __asm _emit 0xce  ; mov ecx, esi
    __asm call asm_f_a03a7c9b9b
    __asm _emit 0x50  ; push eax
    __asm _emit 0x53  ; push ebx
    __asm _emit 0x8d __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xd4 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea eax, [esp + 0x1d4]
    __asm push offset asm_d_ea0d1e822e  ; 6800c81110
    __asm _emit 0x50  ; push eax
    __asm call asm_f_88d60e8259
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x5c  ; add esp, 0x5c
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x68 __asm _emit 0xd4 __asm _emit 0x8b __asm _emit 0x35 __asm _emit 0xff  ; push 0xff358bd4
    __asm _emit 0x8d __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; lea ecx, [esp + 0x18c]
    __asm _emit 0x51  ; push ecx
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm _emit 0x8d __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x2c  ; lea edx, [esp + 0x2c]
    __asm _emit 0x52  ; push edx
    __asm call asm_f_47ecd60387
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x8b __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov esi, dword ptr [esp + 0x10]
    __asm _emit 0x40  ; inc eax
    __asm _emit 0x83 __asm _emit 0xc6 __asm _emit 0x04  ; add esi, 4
    __asm _emit 0x43  ; inc ebx
    __asm _emit 0x83 __asm _emit 0xc7 __asm _emit 0x0c  ; add edi, 0xc
    __asm _emit 0x66 __asm _emit 0x3d __asm _emit 0xd0 __asm _emit 0x07  ; cmp ax, 0x7d0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], eax
    __asm _emit 0x89 __asm _emit 0x74 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], esi
    __asm _emit 0x0f __asm _emit 0x82 __asm _emit 0xc8 __asm _emit 0xfe __asm _emit 0xff __asm _emit 0xff  ; jb 0x10075267
    __asm mov ecx, dword ptr [asm_d_e9e0b6b11b]  ; 8b0decc92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100753ae
    __asm call asm_f_7d31dc8d90
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xbc __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x10075477
    __asm mov eax, dword ptr [asm_d_d8b1624cf6]  ; a1dcc92a10
    __asm _emit 0x83 __asm _emit 0x38 __asm _emit 0x00  ; cmp dword ptr [eax], 0
    __asm _emit 0x74 __asm _emit 0x1d  ; je 0x100753e2
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_fb2ad75655
    __asm mov ecx, dword ptr [asm_d_d8b1624cf6]  ; 8b0ddcc92a10
    __asm call asm_f_6d8b50eae7
    __asm _emit 0xe9 __asm _emit 0x04 __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x100756e6
    __asm mov esi, dword ptr [GetAsyncKeyState]  ; 8b3580731110
    __asm _emit 0x6a __asm _emit 0x74  ; push 0x74
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x74 __asm _emit 0x2e  ; je 0x10075424
    __asm _emit 0x83 __asm _emit 0xb8 __asm _emit 0xcd __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x05  ; cmp dword ptr [eax + 0x3cd], 5
    __asm _emit 0x75 __asm _emit 0x25  ; jne 0x10075424
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_fb2ad75655
    __asm mov ecx, dword ptr [asm_d_b20ee7a983]  ; 8b0dfcc92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xcc __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm call asm_f_763192ef71
    __asm _emit 0xe9 __asm _emit 0xc2 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x100756e6
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x4f  ; je 0x10075477
    __asm _emit 0x6a __asm _emit 0x79  ; push 0x79
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm _emit 0x74 __asm _emit 0x25  ; je 0x10075456
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_fb2ad75655
    __asm mov ecx, dword ptr [asm_d_9d35e96150]  ; 8b0d00ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x9a __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm call asm_f_730f536c65
    __asm _emit 0xe9 __asm _emit 0x90 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x100756e6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x18  ; je 0x10075477
    __asm _emit 0x6a __asm _emit 0x70  ; push 0x70
    __asm _emit 0xff __asm _emit 0xd6  ; call esi
    __asm _emit 0x66 __asm _emit 0x85 __asm _emit 0xc0  ; test ax, ax
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x10075477
    __asm mov ecx, dword ptr [asm_d_9028611927]  ; 8b0d04ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075477
    __asm call asm_f_4cbc4d0037
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x8b __asm _emit 0x41 __asm _emit 0x08  ; mov eax, dword ptr [ecx + 8]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x74 __asm _emit 0x04  ; je 0x1007548e
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0xeb __asm _emit 0x02  ; jmp 0x10075490
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_fb2ad75655
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x2f  ; je 0x100754ce
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x26  ; je 0x100754ce
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_16e6bea4b5
    __asm _emit 0x8b __asm _emit 0xc8  ; mov ecx, eax
    __asm call asm_f_f5ea2e5e22
    __asm _emit 0x3d __asm _emit 0x88 __asm _emit 0x13 __asm _emit 0x00 __asm _emit 0x00  ; cmp eax, 0x1388
    __asm _emit 0x7e __asm _emit 0x0d  ; jle 0x100754ce
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm call asm_f_fb2ad75655
    __asm mov ecx, dword ptr [asm_d_4c93f40605]  ; 8b0d08ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100754dd
    __asm call asm_f_c22a5a2898
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x12  ; je 0x100754f8
    __asm _emit 0x8b __asm _emit 0x90 __asm _emit 0xde __asm _emit 0x03 __asm _emit 0x00 __asm _emit 0x00  ; mov edx, dword ptr [eax + 0x3de]
    __asm _emit 0x8b __asm _emit 0x4a __asm _emit 0x1c  ; mov ecx, dword ptr [edx + 0x1c]
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100754f8
    __asm call asm_f_9959ce9cb1
    __asm mov ecx, dword ptr [asm_d_d134332113]  ; 8b0d10ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075507
    __asm call asm_f_9886734b44
    __asm mov ecx, dword ptr [asm_d_714c7c2b74]  ; 8b0d14ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075516
    __asm call asm_f_fa4f352d3d
    __asm mov ecx, dword ptr [asm_d_d903194c5c]  ; 8b0d18ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075525
    __asm call asm_f_48267dc318
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x3f  ; je 0x1007556d
    __asm mov ecx, dword ptr [asm_d_14d9e2cedd]  ; 8b0de0c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1007553d
    __asm call asm_f_a2c7e52bac
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x27  ; je 0x1007556d
    __asm mov ecx, dword ptr [asm_d_263dd77f31]  ; 8b0de4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x10075555
    __asm call asm_f_55d9bbd390
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x0f  ; je 0x1007556d
    __asm mov ecx, dword ptr [asm_d_f8365cd8f7]  ; 8b0de8c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x1007556d
    __asm call asm_f_26a8b4370d
    __asm mov ecx, dword ptr [asm_d_7d5fdc4ed5]  ; 8b0db4ca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x10075581
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x41  ; push 0x41200000
    __asm call asm_f_1242abf3ea
    __asm mov ecx, dword ptr [asm_d_f29bfd3b43]  ; 8b0dbcca2a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x0a  ; je 0x10075595
    __asm _emit 0x68 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x20 __asm _emit 0x41  ; push 0x41200000
    __asm call asm_f_1242abf3ea
    __asm mov ecx, dword ptr [asm_d_5d84cb994c]  ; 8b0df0c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100755a4
    __asm call asm_f_8fbdf96a04
    __asm mov ecx, dword ptr [asm_d_ac144019df]  ; 8b0df4c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100755b3
    __asm call asm_f_61670ac002
    __asm mov ecx, dword ptr [asm_d_44a16ab2cd]  ; 8b0df8c92a10
    __asm _emit 0x85 __asm _emit 0xc9  ; test ecx, ecx
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x25 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm call asm_f_91c1b8d901
    __asm _emit 0xe9 __asm _emit 0x1b __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; jmp 0x100756e6
    __asm mov ecx, dword ptr [asm_d_fd4553962f]  ; 8b0d3cca2a10
    __asm call asm_f_4e2a923d68
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0x08 __asm _emit 0x01 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm mov eax, dword ptr [asm_d_6bb765ddf4]  ; a124ca2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xfb __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm _emit 0xa1 __asm _emit 0x74 __asm _emit 0x67 __asm _emit 0xba __asm _emit 0x00  ; mov eax, dword ptr [0xba6774]
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xee __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm _emit 0x6a __asm _emit 0x02  ; push 2
    __asm call dword ptr [GetAsyncKeyState]  ; ff1580731110
    __asm _emit 0xa8 __asm _emit 0x01  ; test al, 1
    __asm _emit 0x0f __asm _emit 0x84 __asm _emit 0xde __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; je 0x100756e6
    __asm _emit 0xa0 __asm _emit 0x98 __asm _emit 0x82 __asm _emit 0xba __asm _emit 0x00  ; mov al, byte ptr [0xba8298]
    __asm _emit 0x84 __asm _emit 0xc0  ; test al, al
    __asm _emit 0x0f __asm _emit 0x85 __asm _emit 0xd1 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; jne 0x100756e6
    __asm _emit 0xb8 __asm _emit 0x3d __asm _emit 0x87 __asm _emit 0xba __asm _emit 0x00  ; mov eax, 0xba873d
    __asm _emit 0xb9 __asm _emit 0xaf __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, 0xaf
    __asm _emit 0x90  ; nop 
    __asm _emit 0x66 __asm _emit 0x81 __asm _emit 0x38 __asm _emit 0x03 __asm _emit 0x12  ; cmp word ptr [eax], 0x1203
    __asm _emit 0x75 __asm _emit 0x0e  ; jne 0x10075635
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0xe3  ; mov edx, dword ptr [eax - 0x1d]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov dword ptr [esp + 0x14], edx
    __asm _emit 0x8b __asm _emit 0x50 __asm _emit 0xe7  ; mov edx, dword ptr [eax - 0x19]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov dword ptr [esp + 0x10], edx
    __asm _emit 0x83 __asm _emit 0xc0 __asm _emit 0x28  ; add eax, 0x28
    __asm _emit 0x49  ; dec ecx
    __asm _emit 0x75 __asm _emit 0xe5  ; jne 0x10075620
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm call asm_f_8986ea64a1
    __asm _emit 0x8b __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x14  ; mov eax, dword ptr [esp + 0x14]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x20  ; lea ecx, [esp + 0x20]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0xa0 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr [esp + 0x2a0], 0
    __asm _emit 0x89 __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], eax
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x10  ; mov edx, dword ptr [esp + 0x10]
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm _emit 0x89 __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x24  ; mov dword ptr [esp + 0x24], edx
    __asm call asm_f_6712370bef
    __asm _emit 0x8b __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x10  ; mov ecx, dword ptr [esp + 0x10]
    __asm _emit 0x8b __asm _emit 0x54 __asm _emit 0x24 __asm _emit 0x14  ; mov edx, dword ptr [esp + 0x14]
    __asm _emit 0x51  ; push ecx
    __asm _emit 0x52  ; push edx
    __asm call dword ptr [asm_d_6e5ebb5962]  ; ff15dc0b1410
    __asm fadd dword ptr [asm_d_34bf50d146]  ; d805a8811110
    __asm _emit 0x83 __asm _emit 0xc4 __asm _emit 0x08  ; add esp, 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x6a __asm _emit 0x20  ; push 0x20
    __asm _emit 0xd9 __asm _emit 0x5c __asm _emit 0x24 __asm _emit 0x20  ; fstp dword ptr [esp + 0x20]
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x20  ; lea eax, [esp + 0x20]
    __asm _emit 0x50  ; push eax
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x74  ; lea ecx, [esp + 0x74]
    __asm call asm_f_6712370bef
    __asm mov ecx, dword ptr [asm_d_6bb765ddf4]  ; 8b0d24ca2a10
    __asm _emit 0x8b __asm _emit 0x49 __asm _emit 0x2c  ; mov ecx, dword ptr [ecx + 0x2c]
    __asm _emit 0x8b __asm _emit 0x11  ; mov edx, dword ptr [ecx]
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x00  ; push 0
    __asm _emit 0x6a __asm _emit 0x08  ; push 8
    __asm _emit 0x6a __asm _emit 0x01  ; push 1
    __asm _emit 0x8d __asm _emit 0x44 __asm _emit 0x24 __asm _emit 0x78  ; lea eax, [esp + 0x78]
    __asm _emit 0x50  ; push eax
    __asm push offset asm_d_8fd4fbcca7  ; 68d4bb1110
    __asm _emit 0xff __asm _emit 0x52 __asm _emit 0x64  ; call dword ptr [edx + 0x64]
    __asm _emit 0x8d __asm _emit 0x4c __asm _emit 0x24 __asm _emit 0x68  ; lea ecx, [esp + 0x68]
    __asm _emit 0xc7 __asm _emit 0x84 __asm _emit 0x24 __asm _emit 0x94 __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff __asm _emit 0xff  ; mov dword ptr [esp + 0x294], 0xffffffff
    __asm call asm_f_b84e6faa19
    __asm mov eax, dword ptr [asm_d_a8784a2033]  ; a178be2a10
    __asm _emit 0x85 __asm _emit 0xc0  ; test eax, eax
    __asm _emit 0x74 __asm _emit 0x05  ; je 0x100756f4
    __asm call asm_f_2d3d9b2f56
    __asm call asm_f_1f16ea1d7e
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x18  ; mov edx, dword ptr [ebp + 0x18]
    __asm mov eax, dword ptr [asm_d_aaf1c3989f]  ; a1d0c92a10
    __asm _emit 0x8b __asm _emit 0x08  ; mov ecx, dword ptr [eax]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x14  ; mov edx, dword ptr [ebp + 0x14]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x10  ; mov edx, dword ptr [ebp + 0x10]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x8b __asm _emit 0x55 __asm _emit 0x0c  ; mov edx, dword ptr [ebp + 0xc]
    __asm _emit 0x52  ; push edx
    __asm _emit 0x50  ; push eax
    __asm _emit 0xff __asm _emit 0x51 __asm _emit 0x44  ; call dword ptr [ecx + 0x44]
    __asm _emit 0x8b __asm _emit 0xf0  ; mov esi, eax
    __asm call asm_f_1f16ea1d7e
    __asm _emit 0x8b __asm _emit 0x8c __asm _emit 0x24 __asm _emit 0x8c __asm _emit 0x02 __asm _emit 0x00 __asm _emit 0x00  ; mov ecx, dword ptr [esp + 0x28c]
    __asm _emit 0x5f  ; pop edi
    __asm _emit 0x8b __asm _emit 0xc6  ; mov eax, esi
    __asm _emit 0x5e  ; pop esi
    __asm _emit 0x64 __asm _emit 0x89 __asm _emit 0x0d __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00 __asm _emit 0x00  ; mov dword ptr fs:[0], ecx
    __asm _emit 0x5b  ; pop ebx
    __asm _emit 0x8b __asm _emit 0xe5  ; mov esp, ebp
    __asm _emit 0x5d  ; pop ebp
    __asm _emit 0xc2 __asm _emit 0x14 __asm _emit 0x00  ; ret 0x14
}

// Exception handling for the transcribed functions (after every function, where the compiler puts its own; see tools: asmeh.py).
extern "C" void __CxxFrameHandler();
extern "C" void asm_f_b4f91126d8();
#pragma comment(linker, "/alternatename:_asm_f_b4f91126d8=??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ")
// 075040: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_116248[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_116248()
{
    __asm _emit 0x8d __asm _emit 0x4d __asm _emit 0xd8  ; lea ecx, [ebp - 0x28]
    __asm jmp asm_f_b4f91126d8
    __asm mov eax, offset asm_t_116248 + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_116248[9] = {(const void*)0xffffffff, (const void*)asm_g_116248, (const void*)0x19930520, (const void*)0x1, asm_t_116248, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
// 0751b0: exception handling (unwind funclets, handler stub, tables).
extern "C" const void* const asm_t_11626b[9];
#pragma code_seg(".text$x")
extern "C" __declspec(naked) void asm_g_11626b()
{
    __asm _emit 0x8d __asm _emit 0x8d __asm _emit 0xd0 __asm _emit 0xfd __asm _emit 0xff __asm _emit 0xff  ; lea ecx, [ebp - 0x230]
    __asm jmp asm_f_b84e6faa19
    __asm mov eax, offset asm_t_11626b + 8
    __asm jmp __CxxFrameHandler
}
#pragma code_seg()
#pragma const_seg(".xdata$x")
extern "C" const void* const asm_t_11626b[9] = {(const void*)0xffffffff, (const void*)asm_g_11626b, (const void*)0x19930520, (const void*)0x1, asm_t_11626b, (const void*)0x0, (const void*)0x0, (const void*)0x0, (const void*)0x0};
#pragma const_seg()
