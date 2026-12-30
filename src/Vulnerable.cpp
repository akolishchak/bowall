/*
 * VULNERABLE.CPP
 *
 * CVulnFunc class implementation
 * List of vulnerable function names
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */

#include "Vulnerable.h"
//---------------------------------------------------------------------------
AnsiString vuln_func[VulnFuncQuant] =
                        {"strcpy",
                         "lstrcpy",
                         "lstrcpyA",
                         "lstrcpyW",
                         "lstrcpyn",
                         "lstrcpynA",
                         "lstrcpynW",
                         "wstrcpy",
                         "strncpy",
                         "wstrncpy",
                         "strcat",
                         "lstrcat",
                         "lstrcatA",
                         "lstrcatW",
                         "wcscat",
                         "strncat",
                         "wstrncat",
                         "memcpy",
                         "memmove",
                         "sprintf",
                         "swprintf",
                         "scanf",
                         "wscanf",
                         "gets",
                         "getws",
                         "fgets",
                         "fgetws"};
//---------------------------------------------------------------------------

CVulnFunc VulnFunc;

//---------------------------------------------------------------------------
//
// CVulnFunc::CVulnFunc
// Constructor, create default vulnerable function list
//
CVulnFunc::CVulnFunc(void)
{
   FuncList = new TList;
   AnsiString *FuncName;

   for (int i=0; i<VulnFuncQuant; i++) {
       FuncName = new AnsiString;
       *FuncName = vuln_func[i];
       FuncList->Add(FuncName);
   }
}
//---------------------------------------------------------------------------
//
// CVulnFunc::~CVulnFunc
// Destructor, clear list
//
CVulnFunc::~CVulnFunc(void)
{
  for (int i=0; i<FuncList->Count; i++)
      delete FuncList->Items[i];
  FuncList->Clear();
}
//---------------------------------------------------------------------------
//
// CVulnFunc::GetFunc
// Get vulnerable function name by index
// Parameters:
//     in  ind - index of requared function name
//
LPCSTR CVulnFunc::GetFunc(int ind)
{
  return PAnsiString(FuncList->Items[ind])->c_str();
}
//---------------------------------------------------------------------------
//
// CVulnFunc::Add
// Add new function to list
// Parameters:
//     in  FuncName - function name
//
int CVulnFunc::Add(LPCSTR FuncName)
{
   AnsiString *FunctName = new AnsiString(FuncName);
   return FuncList->Add(FunctName);
}
//---------------------------------------------------------------------------
//
// CVulnFunc::Delete
// Delete function from list by index
// Parameters:
//     in  ind - index of deleted function name
//
void CVulnFunc::Delete(int ind)
{
   FuncList->Delete(ind);
}
//---------------------------------------------------------------------------
//
// CVulnFunc::Count
// return current quantity of functions in list
//
int CVulnFunc::Count(void)
{
   return FuncList->Count;
}
//---------------------------------------------------------------------------
//
// CVulnFunc::IsVulnFunc
// Defines exists of fucntion in list
// Parameters:
//     in  FuncName - function name
//
BOOL CVulnFunc::IsVulnFunc(LPCSTR FuncName)
{
   for (int i=0; i < FuncList->Count; i++) {
        if (AnsiString(FuncName) == *(AnsiString *)(FuncList->Items[i])) return TRUE;
   }
   return FALSE;
}
//---------------------------------------------------------------------------
