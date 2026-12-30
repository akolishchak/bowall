/*
 * DLLPATCH.H
 *
 * CDLLPatch class declaration
 * Patch DLL for protection
 *
 * BOWall 1.2 (C) 2000, Andrey Kolishchak 
 * 
 *
 */
//---------------------------------------------------------------------------
#ifndef DLLPatchH
#define DLLPatchH
//---------------------------------------------------------------------------
#include "list.h"
#include "PEHead.h"

#define PROCESSED                   0
#define INVALID_PE_HEADER           1
#define SMALL_SECTION_HEADER_SPACE  2

#define PREFIX_SIZE                 0
#define POSTFIX_SIZE                5
#define FIX_SIZE                    (PREFIX_SIZE+POSTFIX_SIZE)

typedef int (*pAdjustCode)(LPBYTE, DWORD);

//---------------------------------------------------------------------------
class CDLLPatch : public CPEHead {
    protected:
         LPVOID lpNewFile;
         HANDLE hNewFile;
         virtual int PatchExport(LPVOID pFile, LPVOID pNewFile, LONG &InjectSize, LONG FileSize,
                 CPointList *RVAList, pAdjustCode AdjustCode);
    public:
         CDLLPatch(LPCSTR FileName);
         CDLLPatch(LPCSTR FileName, LPCSTR NewFileName);
         ~CDLLPatch(void);
         LPCSTR FirstExportFunction(DWORD &Ordinal, DWORD &FuncRVA);
         LPCSTR NextExportFunction(DWORD &Ordinal, DWORD &FuncRVA);

         int ProcessPatch1(CPointList *RVAList);
         int ProcessPatch2(CPointList *RVAList);
         
         friend int AdjustCode1(LPBYTE InjectCode, DWORD InjectCodeRVA);
         friend int AdjustCode2(LPBYTE InjectCode, DWORD InjectCodeRVA);
};
//---------------------------------------------------------------------------
#endif
