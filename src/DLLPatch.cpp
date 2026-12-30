/*
 * DLLPATCH.CPP
 *
 * CDLLPatch class implementation
 * Patch DLL for protection
 *
 * BOWall 1.21 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
//---------------------------------------------------------------------------
#include "DLLPatch.h"

//---------------------------------------------------------------------------
#define INJECT_PART_CODE_SIZE1            220
#define INJECT_PART_JMPTABLE_SIZE         10

// Injected code for protection by vulnerable functions monitoring
BYTE InjectPartCode[INJECT_PART_CODE_SIZE1] = {
                               0x60, 0xe8,  0x0,  0x0,  0x0,  0x0, 0x5a, 0x81,
                               0xea,  0x0,  0x0,  0x0, 0x10,  0x1, 0x54, 0x24,
                               0x20, 0x8b, 0x5c, 0x24, 0x28, 0x64, 0x67, 0x3b,
                               0x1e,  0x4,  0x0,  0xf, 0x87, 0x89,  0x0,  0x0,
                                0x0, 0x64, 0x67, 0x3b, 0x1e,  0x8,  0x0,  0xf,
                               0x82, 0x7d,  0x0,  0x0,  0x0, 0x64, 0x67, 0x3b,
                               0x2e,  0x4,  0x0, 0x77, 0x75, 0x64, 0x67, 0x3b,
                               0x2e,  0x8,  0x0, 0x72, 0x6d, 0x8b, 0x45,  0x0,
                               0x64, 0x67, 0x3b,  0x6,  0x4,  0x0, 0x77, 0x62,
                               0x64, 0x67, 0x3b,  0x6,  0x8,  0x0, 0x72, 0x5a,
                               0x3b, 0xdd, 0x72,  0x8, 0x3b, 0xe8, 0x74, 0x52,
                               0x8b, 0xe8, 0xeb, 0xd1, 0xb8, 0x77, 0x77, 0x77,
                               0x77, 0x64, 0x67, 0x8b, 0x1e, 0x18,  0x0, 0x81,
                               0xc3, 0xd0,  0x0,  0x0,  0x0, 0x3b,  0x3, 0x74,
                                0xe, 0xc7,  0x3, 0x77, 0x77, 0x77, 0x77, 0xb8,
                                0x8,  0x0,  0x0,  0x0, 0x89, 0x43,  0x4, 0x83,
                               0x7b,  0x4, 0x70, 0x77, 0x25, 0xb8,  0xc,  0x0,
                                0x0,  0x0,  0x1, 0x43,  0x4,  0x3, 0x5b,  0x4,
                               0x89, 0x6b, 0xfc, 0x8b, 0x45,  0x0, 0x89, 0x43,
                               0xf8, 0x8b, 0x44, 0x24, 0x24, 0x89, 0x43, 0xf4,
                               0x81, 0xc2,  0x0,  0x0,  0x0, 0x10, 0x89, 0x54,
                               0x24, 0x24, 0x61, 0xc3, 0x50, 0x60, 0x64, 0x67,
                               0x8b, 0x1e, 0x18,  0x0, 0x81, 0xc3, 0xd0,  0x0,
                                0x0,  0x0, 0x8b, 0xd3,  0x3, 0x5b,  0x4, 0x8b,
                               0x6b, 0xfc, 0x8b, 0x43, 0xf8, 0x3b, 0x45,  0x0,
                               0x74,  0x1, 0xf4, 0x8b, 0x43, 0xf4, 0x89, 0x44,
                               0x24, 0x20, 0xb8,  0xc,  0x0,  0x0,  0x0, 0x29,
                               0x42,  0x4, 0x61, 0xc3};
//---------------------------------------------------------------------------

#define INJECT_PART_CODE_SIZE2            59+7+1

// Injected code for protection by obstacle to execution of dynamic libraries
// functions from data and stack memory
BYTE InjectPartCode2[INJECT_PART_CODE_SIZE2] = {
                       0x60, 0xe8, 0x00, 0x00, 0x00, 0x00, 0x58, 0x2d, 0x00, 0x00,
                       0x00, 0x00, 0x01, 0x44, 0x24, 0x20, 0x8b, 0x5c, 0x24, 0x24,
                       0x05, 0x00, 0x00, 0x00, 0x00, 0x50, 0x64, 0xff, 0x35, 0x00,
                       0x00, 0x00, 0x00, 0x64, 0x89, 0x25, 0x00, 0x00, 0x00, 0x00,
                       0x89, 0x1b, 0x31, 0xc0, 0x67, 0x64, 0x89, 0x06, 0x00, 0x00,
                       0xf4, 0x8b, 0x44, 0x24, 0x08, 0x89, 0xc4, 0x64, 0x8f, 0x05,
                       0x00, 0x00, 0x00, 0x00, 0x58, 0x61, 0xc3};

//---------------------------------------------------------------------------
//
// CDLLPatch::CDLLPatch
// Constructor, initialize data class members and map file for read
// Parameters:
//     in  FileName - file name
//
CDLLPatch::CDLLPatch(LPCSTR FileName) : CPEHead(FileName)
{
  lpNewFile = NULL;
}
//---------------------------------------------------------------------------
//
// CDLLPatch::CDLLPatch
// Constructor, initialize data class members and map files for read and write
// writeble file is created for save patched copy
// Parameters:
//     in  FileName - readable file name
//     in  NewFileName - new writeble file name
//
CDLLPatch::CDLLPatch(LPCSTR FileName, LPCSTR NewFileName) : CPEHead(FileName)
{
   lpNewFile = NULL;

   lpNewFile = MapFile(NewFileName, WRITE_MAP_MODE, FileSizeLow+0xffff, hNewFile);
}
//---------------------------------------------------------------------------
//
// CDLLPatch::~CDLLPatch
// Destructor, unmap file
//
CDLLPatch::~CDLLPatch(void)
{
   if (lpNewFile != NULL) UnmapViewOfFile(lpNewFile);
}
//---------------------------------------------------------------------------
//
// CDLLPatch::PatchExport
// Patch DLL exportable functions that there are in RVAList
// Parameters:
//     in  pFile - pointer to original PE file image
//     in  pNewFile - pointer to created patched copy file image
//     out InjectSize - result size of injected code
//     in  FileSize - original file size
//     in  RVAList - list of RVA and ordinals patched functions
//     in  AdjustCode - function that adjust main handler injected code
//
int CDLLPatch::PatchExport(LPVOID pFile, LPVOID pNewFile, LONG &InjectSize, LONG FileSize,
                 CPointList *RVAList, pAdjustCode AdjustCode)
{
    DWORD InjectCodeSize,          // injected code size
          InjectPartCodeSize,      // main handler code size
          InjectCodeRVA;           // current injected code RVA
    LPBYTE InjectCode;             // pointer to current injected code
    PIMAGE_FILE_HEADER pFileHeader;
    PIMAGE_OPTIONAL_HEADER pOptionalHeader;
    PIMAGE_SECTION_HEADER pInjectSectionHeader;
    DWORD crva, temp, OurHandlerRVA, pr;

    // copy original image to created
    memcpy(pNewFile, pFile, FileSize);
    if (GetImageStructure(pNewFile, pFileHeader, pOptionalHeader)) {
        // Get last section
        pInjectSectionHeader = PIMAGE_SECTION_HEADER(
                                 (LPBYTE)pOptionalHeader +
                                 pFileHeader->SizeOfOptionalHeader+
                                 pFileHeader->NumberOfSections*IMAGE_SIZEOF_SECTION_HEADER);
        temp = (LPBYTE)pInjectSectionHeader - (LPBYTE)pNewFile;
        if ((pOptionalHeader->FileAlignment-(temp%pOptionalHeader->FileAlignment)) <
            IMAGE_SIZEOF_SECTION_HEADER)
            return SMALL_SECTION_HEADER_SPACE;
        pSectionHeader = pInjectSectionHeader - 1;
        pInjectSectionHeader = pSectionHeader;
        crva = FileSize;
        if ( temp = (FileSize % pOptionalHeader->FileAlignment))
           crva += pOptionalHeader->FileAlignment-temp;
        // adjust last section parameters
        pInjectSectionHeader->Characteristics |= IMAGE_SCN_MEM_EXECUTE |
                                                 IMAGE_SCN_MEM_READ;
        pInjectSectionHeader->Characteristics &= ~IMAGE_SCN_MEM_DISCARDABLE;

        // calc OffsetFunctionsAddress
        OffsetFunctionsAddress = (DWORD *)((LPBYTE)pNewFile +
                                 ((LPBYTE)OffsetFunctionsAddress - (LPBYTE)pFile));

        // calc injected code RVAs
        InjectCodeSize = pOptionalHeader->FileAlignment-temp;
        InjectCode = (LPBYTE)pNewFile + crva;
        InjectCodeRVA = pInjectSectionHeader->VirtualAddress +
                        crva-pInjectSectionHeader->PointerToRawData;
        OurHandlerRVA = InjectCodeRVA;
        // adjust injected main handler code
        InjectPartCodeSize = AdjustCode(InjectCode, InjectCodeRVA);

        InjectCode += InjectPartCodeSize;
        InjectCodeRVA += InjectPartCodeSize;
        InjectCodeSize += InjectPartCodeSize;
        // function patch loop
        for (int i=0; i<RVAList->Count; i++) {
             // exclude functions without RVA
             if (RVAList->Data(i) == 0) continue;
             // exclude forwarded functions
             if ((RVAList->Data(i) >= ESectionBegin) &&
                 (RVAList->Data(i) <= ESectionEnd)) continue;
             // insert jmp table element
             // push ExportFunctionAddress
             // jmp  our_handler
             InjectCode[0] = 0x68;
             (int)*((int *)(InjectCode+1)) = RVAList->Data(i);
             InjectCode[5] = 0xe9;
             (int)*((int *)(InjectCode+6)) = OurHandlerRVA - (InjectCodeRVA+10);

             //patch OffsetFunctionsAddress
             OffsetFunctionsAddress[RVAList->Ord(i)] = InjectCodeRVA;

             InjectCode += INJECT_PART_JMPTABLE_SIZE;
             InjectCodeRVA += INJECT_PART_JMPTABLE_SIZE;
             InjectCodeSize += INJECT_PART_JMPTABLE_SIZE;
        }
        // adjust modified section parameters
        pInjectSectionHeader->Misc.VirtualSize = InjectCodeRVA -
                                                 pInjectSectionHeader->VirtualAddress;
        if ( temp = (FileSize % pOptionalHeader->FileAlignment))
            pr = pOptionalHeader->FileAlignment - temp;
        else
            pr = 0;
        if ( temp = (InjectCodeSize % pOptionalHeader->FileAlignment))
            InjectCodeSize += pOptionalHeader->FileAlignment-temp+pr;
        pInjectSectionHeader->SizeOfRawData = FileSize + InjectCodeSize -
                                              pInjectSectionHeader->PointerToRawData;
        crva = InjectCodeRVA;
        if (crva > InjectCodeSize) {
            if ( temp = (crva % pOptionalHeader->SectionAlignment))
                crva += pOptionalHeader->SectionAlignment-temp;
            pOptionalHeader->SizeOfImage = crva;
        }
        InjectSize = InjectCodeSize;
        // calc checksum
        pOptionalHeader->CheckSum = 0;
        pOptionalHeader->CheckSum = checksum((LPWORD)pNewFile, FileSize+InjectSize);
    }
    else {
      return INVALID_PE_HEADER;
    }

    UnmapViewOfFile(lpNewFile);
    SetFilePointer(hNewFile, FileSize + InjectSize,
                   &(LONG)FileSizeHigh, FILE_BEGIN);
    SetEndOfFile(hNewFile);
    CloseHandle(hNewFile);

    return PROCESSED;
}
//---------------------------------------------------------------------------
//
// CDLLPatch::FirstExportFunction
// Call CPEHead::FirstExportFunction with current image
// Parameters:
//    out Ordinal - exported function ordinal
//    out FuncRVA - exported function RVA
//
LPCSTR CDLLPatch::FirstExportFunction(DWORD &Ordinal, DWORD &FuncRVA)
{
   return CPEHead::FirstExportFunction(lpFile, Ordinal, FuncRVA);
}
//---------------------------------------------------------------------------
//
// CDLLPatch::NextExportFunction
// Call CPEHead::NextExportFunction with current image
// Parameters:
//    out Ordinal - exported function ordinal
//    out FuncRVA - exported function RVA
//
LPCSTR CDLLPatch::NextExportFunction(DWORD &Ordinal, DWORD &FuncRVA)
{
   return CPEHead::NextExportFunction(lpFile, Ordinal, FuncRVA);
}
//---------------------------------------------------------------------------
//
// CDLLPatch::ProcessPatch1
// Patch DLL for protection by vulnerable functions monitoring
// Parameters:
//    in  RVAList - list of RVA and ordinals patched functions
//
int CDLLPatch::ProcessPatch1(CPointList *RVAList)
{
   LONG InjectSize;

   return PatchExport(lpFile, lpNewFile, InjectSize, FileSizeLow, RVAList, AdjustCode1);
}
//---------------------------------------------------------------------------
//
// CDLLPatch::ProcessPatch2
// Patch DLL for protection by obstacle to execution of dynamic
// libraries functions from data and stack memory
// Parameters:
//    in  RVAList - list of RVA and ordinals patched functions
//
int CDLLPatch::ProcessPatch2(CPointList *RVAList)
{
   LONG InjectSize;

   return PatchExport(lpFile, lpNewFile, InjectSize, FileSizeLow, RVAList, AdjustCode2);
}
//---------------------------------------------------------------------------
//
// friend AdjustCode1
// adjusting injected code for method 1 protection
//
int AdjustCode1(LPBYTE InjectCode, DWORD InjectCodeRVA)
{
     for (int j=0;j<INJECT_PART_CODE_SIZE1;j++)
            InjectCode[j] = InjectPartCode[j];
     // adjusting code
     (int)*((int *)(InjectCode+9)) = InjectCodeRVA+6;
     (int)*((int *)(InjectCode+0xa2)) = InjectCodeRVA+0xac;

     return INJECT_PART_CODE_SIZE1;
}
//---------------------------------------------------------------------------
//
// friend AdjustCode2
// adjusting injected code for method 2 protection
//
int AdjustCode2(LPBYTE InjectCode, DWORD InjectCodeRVA)
{
     for (int j=0;j<INJECT_PART_CODE_SIZE2;j++)
           InjectCode[j] = InjectPartCode2[j];
     // adjusting code
     (int)*((int *)(InjectCode+8)) = InjectCodeRVA+6;
     (int)*((int *)(InjectCode+0x15)) = InjectCodeRVA+0x33;

     return INJECT_PART_CODE_SIZE2;
}
//---------------------------------------------------------------------------

