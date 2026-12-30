/*
 * VULNERABLE.H
 *
 * CVulnFunc class declaration
 * List of vulnerable function names
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */

#ifndef vulnerable_h
#define vulnerable_h

//---------------------------------------------------------------------------
#include <vcl\vcl.h>

#define VulnFuncQuant 27

class CVulnFunc {
    protected:
       TList *FuncList;
    public:
       CVulnFunc(void);
       virtual ~CVulnFunc(void);
       LPCSTR GetFunc(int ind);
       virtual int Add(LPCSTR FuncName);
       virtual void Delete(int ind);
       int Count(void);
       virtual BOOL IsVulnFunc(LPCSTR FuncName);
};
//---------------------------------------------------------------------------

extern CVulnFunc VulnFunc;
//---------------------------------------------------------------------------
#endif
