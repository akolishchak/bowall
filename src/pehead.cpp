/*
 * PEHEAD.CPP
 *
 * base CPEHead class implementation
 * Find export functions in PE file
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */

#include "pehead.h"

//---------------------------------------------------------------------------
//
// CPEHead::CPEHead
// Constructor, initialize data class members
//
CPEHead::CPEHead(void)
{
   QuantExportFunc = -1;
   lpFile = NULL;
}
//---------------------------------------------------------------------------
//
// CPEHead::CPEHead
// Constructor, initialize data class members and map file
// Parameters:
//     in  FileName - file name
//
CPEHead::CPEHead(LPCSTR FileName)
{
   HANDLE hFile;

   QuantExportFunc = -1;
   lpFile = NULL;
   lpFile = MapFile(FileName, READ_MAP_MODE, 0, hFile);
   FileSizeLow = GetFileSize(hFile,&FileSizeHigh);
   CloseHandle(hFile);
}
//---------------------------------------------------------------------------
//
//  CPEHead::~CPEHead
//  Destructor, unmap file
//
CPEHead::~CPEHead(void)
{
   if (lpFile != NULL) UnmapViewOfFile(lpFile);
}
//---------------------------------------------------------------------------
//
// CPEHead::GetImageStructure
// test PE file image and
// return IMAGE_FILE_HEADER, IMAGE_OPTIONAL_HEADER structures pointers
// Parameters:
//     in  pFile - pointer to PE file image
//     out FileHeader - pointer to IMAGE_FILE_HEADER structure
//     out OptionalHeader - pointer to IMAGE_OPTIONAL_HEADER structure
//
int CPEHead::GetImageStructure(LPVOID pFile, PIMAGE_FILE_HEADER &FileHeader,
                              PIMAGE_OPTIONAL_HEADER &OptionalHeader)
{
  PIMAGE_DOS_HEADER pDosHeader;
  PIMAGE_NT_HEADERS pNTHeader;

  pDosHeader = (PIMAGE_DOS_HEADER) pFile;
  if ((SHORT)pDosHeader->e_magic == 0x5a4d) {
    pNTHeader = PIMAGE_NT_HEADERS((LPBYTE)pDosHeader + pDosHeader->e_lfanew);
    if (pNTHeader->Signature != IMAGE_NT_SIGNATURE)
       return 0;

    FileHeader = &pNTHeader->FileHeader;
    OptionalHeader = &pNTHeader->OptionalHeader;
  }
  return 1;
}
//---------------------------------------------------------------------------
//
// CPEHead::RVAToPointer
// Convert PE image RVA to pointer
// Parameters:
//    in  pFile - pointer to PE file image
//    in  pSectionHeader - pointer to IMAGE_SECTION_HEADER structure
//    in  SectNum - quantity of sections
//    in  rva - RVA
//
LPVOID CPEHead::RVAToPointer(LPVOID pFile, PIMAGE_SECTION_HEADER pSectionHeader, int SectNum,
                            DWORD rva)
{
   for (int i=0; i<SectNum; pSectionHeader++, i++)
        if ((pSectionHeader->VirtualAddress <= rva) &&
            ((pSectionHeader->VirtualAddress+pSectionHeader->Misc.VirtualSize) > rva))
              break;

   return (LPBYTE)pFile + pSectionHeader->PointerToRawData +
                          (rva - pSectionHeader->VirtualAddress);
}
//---------------------------------------------------------------------------
//
// CPEHead::GetSectionBounds
// return section bounds by RVA inside this section
// Parameters:
//    out  begin - section begin
//    out  end - section end
//    in   rva - RVA inside some section
//
void CPEHead::GetSectionBounds(DWORD & begin, DWORD & end, DWORD rva)
{
   for (int i=0; i<SectNum; pSectionHeader++, i++)
        if ((pSectionHeader->VirtualAddress <= rva) &&
            ((pSectionHeader->VirtualAddress+pSectionHeader->Misc.VirtualSize) > rva))
              break;
   begin = pSectionHeader->VirtualAddress;
   end = pSectionHeader->VirtualAddress+pSectionHeader->Misc.VirtualSize;
}
//---------------------------------------------------------------------------
//
// CPEHead::FirstExportFunction
// Find first exportable function
// Parameters:
//    in  pFile - pointer to PE file image
//    out Ordinal - exported function ordinal
//    out FuncRVA - exported function RVA
//
LPCSTR CPEHead::FirstExportFunction(LPVOID pFile, DWORD &Ordinal, DWORD &FuncRVA)
{
    PIMAGE_FILE_HEADER pFileHeader;
    PIMAGE_OPTIONAL_HEADER pOptionalHeader;

    if (GetImageStructure(pFile, pFileHeader, pOptionalHeader)) {
       rva = pOptionalHeader->DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
       if (rva == 0) {
         Ordinal = 0;
         return NULL;
       }

       // find section
       pSectionHeader = PIMAGE_SECTION_HEADER(
                                 (LPBYTE)pOptionalHeader +
                                 pFileHeader->SizeOfOptionalHeader);
       SectNum = pFileHeader->NumberOfSections;

       pImageExport = (PIMAGE_EXPORT_DIRECTORY)
                       RVAToPointer(pFile, pSectionHeader, SectNum, rva);
       //---------------------
       // Get export section bounds
       GetSectionBounds(ESectionBegin, ESectionEnd, rva);
       //----------------------------------------
       QuantExportFunc = pImageExport->NumberOfFunctions;
       CurExportFunc = 0;
       AddressOfFunctions = (DWORD *)RVAToPointer(pFile, pSectionHeader, SectNum,
                                                  (DWORD)pImageExport->AddressOfFunctions);
       OffsetFunctionsAddress = AddressOfFunctions;
       AddressOfNames = (DWORD *)RVAToPointer(pFile, pSectionHeader, SectNum,
                                             (DWORD)pImageExport->AddressOfNames);
       AddressOfNameOrdinals = (WORD *)RVAToPointer(pFile, pSectionHeader, SectNum,
                                         (DWORD)pImageExport->AddressOfNameOrdinals);
       if (CurExportFunc >= QuantExportFunc) {
          QuantExportFunc = -1;
          Ordinal = 0;
          return NULL;
       }
       Ordinal = pImageExport->Base + CurExportFunc;
       FuncRVA = AddressOfFunctions[CurExportFunc];
       for (DWORD i=0; i<pImageExport->NumberOfNames; i++)
            if (AddressOfNameOrdinals[i] == CurExportFunc)
                return (LPCTSTR)RVAToPointer(pFile, pSectionHeader, SectNum,
                                             (DWORD)AddressOfNames[i]);
       return NULL;
    }
    else {
      Ordinal = 0;
      return NULL;
    }
}
//---------------------------------------------------------------------------
//
// CPEHead::NextExportFunction
// Find next exportable function
// called in loop after FirstExportFunction
// Parameters:
//    in  pFile - pointer to PE file image
//    out Ordinal - exported function ordinal
//    out FuncRVA - exported function RVA
//
LPCSTR CPEHead::NextExportFunction(LPVOID pFile, DWORD &Ordinal, DWORD &FuncRVA)
{
  CurExportFunc++;
  if (CurExportFunc >= QuantExportFunc) {
      QuantExportFunc = -1;
      Ordinal = 0;
      return NULL;
  }
  Ordinal = pImageExport->Base + CurExportFunc;
  FuncRVA = AddressOfFunctions[CurExportFunc];
  for (DWORD i=0; i<pImageExport->NumberOfNames; i++)
       if (AddressOfNameOrdinals[i] == CurExportFunc)
           return (LPCTSTR)RVAToPointer(pFile, pSectionHeader, SectNum,
                                        (DWORD)AddressOfNames[i]);
  return NULL;
}
//---------------------------------------------------------------------------
//
// CPEHead::checksum
// Calc PE header checksum
// Parameters:
//    in  original - pointer to PE file image
//    in  Size - size of PE file image
//
DWORD CPEHead::checksum(LPWORD original, DWORD Size)
{
  int cur, sum = 0;

  for (DWORD i=0;i<Size/2;i++) {
          cur = original[i];
          sum += cur;
          cur = sum;
          sum &= 0xffff;
          cur >>= 0x10;
          sum += cur;
      }

  return sum+Size;
}
//---------------------------------------------------------------------------
//
// CPEHead::ErrorMessage
// Show cuurent error message
// Parameters:
//    in  ErrHead - error winwow header
//
void CPEHead::ErrorMessage(LPCSTR ErrHead)
{
  PCHAR lpMsgBuf;

  FormatMessage(
    FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
    NULL,
    GetLastError(),
    MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
    (LPTSTR) &lpMsgBuf,
    0,
    NULL
  );
  // Display the string.
  MessageBox( NULL, lpMsgBuf, ErrHead, MB_OK|MB_ICONINFORMATION );

  // Free the buffer.
  LocalFree( lpMsgBuf );
}
//---------------------------------------------------------------------------
//
// CPEHead::MapFile
// Map PE file to memory
// Parameters:
//    in  FileName - mapped file name
//    in  MapMode - mapping mode, there are
//                  READ_MAP_MODE - map for read
//                  WRITE_MAP_MODE - map for wrire and read
//    in  AddSize - intend for calc mapped memory block size
//                  mapped block size = mapped file size + AddSize
//    out hFile - file handler
//
LPVOID CPEHead::MapFile(LPCSTR FileName, DWORD MapMode, DWORD AddSize, HANDLE &hFile)
{
     HANDLE hFileMap;
     LPVOID lpFileImage;
     DWORD dwDesiredAccess, flProtect, dwDesiredMapAccess, dwCreationDistribution;
     DWORD FileSizeLow1, FileSizeHigh1;

     switch (MapMode) {
       case READ_MAP_MODE:
                dwDesiredAccess = GENERIC_READ;
                flProtect = PAGE_READONLY;
                dwDesiredMapAccess = FILE_MAP_READ;
                dwCreationDistribution = OPEN_EXISTING;
                break;
       case WRITE_MAP_MODE:
                dwDesiredAccess = GENERIC_READ | GENERIC_WRITE;
                flProtect = PAGE_READWRITE;
                dwDesiredMapAccess = FILE_MAP_WRITE;
                dwCreationDistribution = CREATE_ALWAYS;
                break;
     }

     hFile = CreateFile(FileName, dwDesiredAccess,
                             FILE_SHARE_READ, 0,
                             dwCreationDistribution, 0, 0);
          if (hFile == INVALID_HANDLE_VALUE) {
            ErrorMessage("open file error");
            return NULL;
          }

    FileSizeLow1 = GetFileSize(hFile,&FileSizeHigh1);
    hFileMap = CreateFileMapping(hFile, 0, flProtect,
                                  FileSizeHigh1, FileSizeLow1 + AddSize, 0);
     if (hFileMap == NULL) {
          ErrorMessage("map file error");
          return NULL;
     }

     lpFileImage = MapViewOfFileEx(hFileMap, dwDesiredMapAccess, 0, 0, 0, 0);
     if (lpFileImage == NULL) {
          ErrorMessage("view map file error");
          return NULL;
     }
     CloseHandle(hFileMap);

     return lpFileImage;
}
//---------------------------------------------------------------------------

