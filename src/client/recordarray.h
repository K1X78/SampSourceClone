#ifndef SAMP_RECORD_ARRAY_H
#define SAMP_RECORD_ARRAY_H
#include <stdlib.h>
#include <windows.h>
// Pointer array that reuses empty slots; the records themselves belong to the owner.
template <typename TYPE>
class CRecordArray
{
public:
    TYPE* m_pRecords;
    DWORD m_nRecords;
    // 0x0006a410
    CRecordArray()
    {
        m_pRecords = 0;
        m_nRecords = 0;
    }
    // 0x0006aa00
    ~CRecordArray() { FreeRecords(); }
    // 0x0006a420
    TYPE GetRecord(DWORD index)
    {
        if (index >= m_nRecords)
            return 0;
        return m_pRecords[index];
    }
    // 0x0006a440
    DWORD GetRecordCount() { return m_nRecords; }
    bool ResizeRecords(DWORD count);
    void TrimRecords();
    // 0x0006a640
    void FreeRecords() { ResizeRecords(0); }
    int AddRecord(TYPE record);
    bool RemoveRecord(DWORD index);
    bool SetRecord(DWORD index, TYPE record);
};

// 0x0006a450
template <typename TYPE>
bool CRecordArray<TYPE>::ResizeRecords(DWORD count)
{
    if (!count)
    {
        if (m_pRecords)
        {
            free(m_pRecords);
            m_pRecords = 0;
        }
        m_nRecords = 0;
        return true;
    }
    TYPE* records = (TYPE*)realloc(m_pRecords, count * 4);
    if (!records)
        return false;
    m_pRecords = records;
    if (m_nRecords < count)
    {
        DWORD i = m_nRecords;
        do
            m_pRecords[i] = 0;
        while (++i != count);
    }
    m_nRecords = count;
    return true;
}

// 0x0006a4c0
template <typename TYPE>
void CRecordArray<TYPE>::TrimRecords()
{
    DWORD count = m_nRecords;
    DWORD i = 0;
    DWORD last = 0xffffffff;
    for (; i != count; i++)
        if (m_pRecords[i])
            last = i;
    if (last == 0xffffffff)
        ResizeRecords(0);
    else
        ResizeRecords(last + 1);
}

// 0x0006a650
template <typename TYPE>
int CRecordArray<TYPE>::AddRecord(TYPE record)
{
    DWORD count = m_nRecords;
    for (DWORD i = 0; i != count; i++)
        if (!m_pRecords[i])
        {
            if ((LONG)i < 0)
                break;
            m_pRecords[i] = record;
            return (int)i;
        }
    if (!ResizeRecords(count + 1))
        return -1;
    m_pRecords[count] = record;
    return (int)count;
}

// 0x0006a6b0
template <typename TYPE>
bool CRecordArray<TYPE>::RemoveRecord(DWORD index)
{
    if (index >= m_nRecords)
        return false;
    m_pRecords[index] = 0;
    TrimRecords();
    return true;
}

template <typename TYPE>
bool CRecordArray<TYPE>::SetRecord(DWORD index, TYPE record)
{
    if (index >= m_nRecords)
    {
        if (!ResizeRecords(index + 1))
            return false;
    }
    m_pRecords[index] = record;
    return true;
}
#endif
