//----------------------------------------------------------
//
//   SA:MP Multiplayer Modification For GTA:SA
//   Copyright 2004-2006 SA:MP team
//
//----------------------------------------------------------

#pragma once

#include <windows.h>
// The context keeps a CryptoAPI provider handle.  That type, and the ones the
// FNS table declares below, come from wincrypt.h; <windows.h> on its own no
// longer pulls it in.
#include <wincrypt.h>

class CCryptoContext
{
private:
    // 0x0012e364
    static DWORD ms_dwRefCount;
    // 0x00102794
    static DWORD ms_dwProviderType;
    // 0x0012e368
    static LPSTR ms_szProviderName;
    // 0x00102798
    static LPSTR ms_szContainerName;

    // samp.dll RVA: unknown (native global not established; unused legacy declaration)
    static HMODULE ms_hAdvApi32;

    HCRYPTPROV m_hCryptProv;

public:
    CCryptoContext(void);
    ~CCryptoContext(void);

    HCRYPTPROV GetProvider();

#ifdef ARCTOOL
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void GenerateRandom(DWORD dwLength, BYTE* pbBuffer);
#endif
};
