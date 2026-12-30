/*
 * LIST.H
 *
 * CPointList class declaration
 * List of values and ordinals
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
#ifndef pointer_list_h_andr
#define pointer_list_h_andr
//---------------------------------------------------------------------------
#include <windows.h>

typedef struct FifoData {
          DWORD Data;
          DWORD ord;
          LPVOID next;
}TFifoData, *PFifoData;

//---------------------------------------------------------------------------
class CPointList {
  public:
   CPointList(void);
   ~CPointList(void);
   DWORD Data(int index);
   DWORD Ord(int index);
   int Add(DWORD dt);
   int Add(DWORD dt, DWORD ord);
   void Clear(void);
   int Count;
  private:
   PFifoData first;
   PFifoData last;
};
//---------------------------------------------------------------------------
#endif

