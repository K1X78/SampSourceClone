//----------------------------------------------------------
//
//   SA:MP Multiplayer Modification For GTA:SA
//   Copyright 2004-2006 SA:MP team
//
//----------------------------------------------------------

#pragma once

#include <windows.h>

#define TEA_KEY_SIZE 16

class CTinyEncrypt
{
private:
    // 0x001027b0
    static DWORD ms_dwRounds;
    // 0x001027b4
    static DWORD ms_dwInitDelta;
    // 0x0012e390
    static DWORD ms_dwInitSum;
    // 0x0012e394
    static BOOL ms_bInitDone;

    DWORD m_pdwKey[TEA_KEY_SIZE / sizeof(DWORD)];

#ifdef ARCTOOL
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void EncryptBlock(DWORD& dwV0, DWORD& dwV1);
#endif

    void DecryptBlock(DWORD& dwV0, DWORD& dwV1);

public:
    CTinyEncrypt(void);
    ~CTinyEncrypt(void);

    void SetKey(BYTE* pbKey, BYTE bytXORKey);

#ifdef ARCTOOL
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void LoadKey(PCHAR szFileName);
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void WriteKey(PCHAR szFileName);
    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void WriteCHeaderFile(PCHAR szFileName);

    // samp.dll RVA: unknown (ARCTOOL-only branch; not established in the client)
    void EncryptData(DWORD dwLength, BYTE* pbData);
#endif

    void DecryptData(DWORD dwLength, BYTE* pbData);
};
