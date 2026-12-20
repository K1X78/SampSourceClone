//----------------------------------------------------------
//
//   SA:MP Multiplayer Modification For GTA:SA
//   Copyright 2004-2006 SA:MP team
//
//----------------------------------------------------------

#pragma once

#include "CryptoContext.h"
#include <windows.h>

class CKeyPair
{
private:
    // samp.dll RVA: unknown (native global not established; unused legacy declaration)
    static DWORD ms_dwRSAKeySize;

    HCRYPTKEY m_hCryptKey;
    CCryptoContext* m_pContext;

public:
    CKeyPair(CCryptoContext* pContext);
    ~CKeyPair(void);

#ifdef ARCTOOL
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void GenerateKey();
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void LoadFromFile(PCHAR szFileName);
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void WriteToFile(PCHAR szFileName);
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void WriteCHeaderFile(PCHAR szFileName);
#endif

    void LoadFromMemory(DWORD dwPubKeySize, BYTE* pbPubKeyBlob, BYTE bytXORKey);
    void ReleaseKey();

    HCRYPTKEY GetContainer();
};
