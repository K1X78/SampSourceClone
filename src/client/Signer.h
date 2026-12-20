//----------------------------------------------------------
//
//   SA:MP Multiplayer Modification For GTA:SA
//   Copyright 2004-2006 SA:MP team
//
//----------------------------------------------------------

#pragma once

#include "Hasher.h"
#include "KeyPair.h"
#include <windows.h>

class CSigner
{
private:
    BYTE* m_pbSignature;
    DWORD m_dwLength;

public:
    CSigner(void);
    ~CSigner(void);

#ifdef ARCTOOL
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void SignHash(CHasher* pHasher);
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    BYTE* GetSignature();
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    DWORD GetSignatureLength();
#endif

    void SetSignature(DWORD dwLength, BYTE* pbSignature);
    BOOL VerifySignature(CHasher* pHasher, CKeyPair* pKeyPair);
};
