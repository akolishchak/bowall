/*
 * PEHEAD.H
 *
 * base CPEHead class declaration
 * Find export functions in PE file
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
#ifndef pehead_h
#define pehead_h

#include <windows.h>
#include <winnt.h>
//---------------------------------------------------------------------------
#define READ_MAP_MODE     2
#define WRITE_MAP_MODE    4
//---------------------------------------------------------------------------
class CPEHead {
    protected:
        LPVOID lpFile;                        // PE file image pointer
        int QuantExportFunc;                  // quantity of exportable functions
        int CurExportFunc;                    // current finded function
        int SectNum;                          // quantity of sections
        DWORD rva,                            // RVA
              *AddressOfFunctions,             
              *AddressOfNames,
              *OffsetFunctionsAddress;
        DWORD ESectionBegin, ESectionEnd;
        DWORD FileSizeLow, FileSizeHigh;
        WORD *AddressOfNameOrdinals;
        PIMAGE_SECTION_HEADER pSectionHeader;
        PIMAGE_EXPORT_DIRECTORY pImageExport;
        DWORD checksum(LPWORD original, DWORD Size);
        virtual void ErrorMessage(LPCSTR ErrHead);
        virtual LPVOID MapFile(LPCSTR FileName, DWORD MapMode, DWORD AddSize, HANDLE &hFile);
    public:
        CPEHead(void);
        CPEHead(LPCSTR FileName);
        virtual ~CPEHead(void);
        int GetImageStructure(LPVOID pFile, PIMAGE_FILE_HEADER &FileHeader,
                              PIMAGE_OPTIONAL_HEADER &OptionalHeader);
        LPVOID RVAToPointer(LPVOID pFile, PIMAGE_SECTION_HEADER pSectionHeader, int SectNum,
                            DWORD rva);
        void GetSectionBounds(DWORD & begin, DWORD & end, DWORD rva);
        LPCSTR FirstExportFunction(LPVOID pFile, DWORD &Ordinal, DWORD &FuncRVA);
        LPCSTR NextExportFunction(LPVOID pFile, DWORD &Ordinal, DWORD &FuncRVA);
};
//---------------------------------------------------------------------------
#endif

