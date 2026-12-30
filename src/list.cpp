/*
 * LIST.CPP
 *
 * CPointList class implementation
 * List of values and ordinals 
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */

#include "list.h"

//---------------------------------------------------------------------------
//
// CPointList::CPointList
// Constructor, initialize data class members
//
CPointList::CPointList(void)
{
  Count = 0;
  first = NULL;
  last = NULL;
}
//---------------------------------------------------------------------------
//
// CPointList::~CPointList
// Destructor, clear list
//
CPointList::~CPointList(void)
{
  Clear();
}
//---------------------------------------------------------------------------
//
// CPointList::Data
// Get data field from list by index
// Parameters:
//     in  index - list index
//
DWORD CPointList::Data(int index)
{
   PFifoData sd = first;
   int i = 0;

   if (index >= Count) return NULL;
   while (sd != NULL) {
     if (i == index) break;
     sd = (PFifoData) sd->next;
     i++;
   }
   return sd->Data;
}
//---------------------------------------------------------------------------
//
// CPointList::Ord
// Get ordinal field from list by index
// Parameters:
//     in  index - list index
//
DWORD CPointList::Ord(int index)
{
   PFifoData sd = first;
   int i = 0;

   if (index >= Count) return NULL;
   while (sd != NULL) {
     if (i == index) break;
     sd = (PFifoData) sd->next;
     i++;
   }
   return sd->ord;
}
//---------------------------------------------------------------------------
//
// CPointList::Add
// Add new element in list
// Parameters:
//     in  dt - value of data filed for new list element
//
int CPointList::Add(DWORD dt)
{
   PFifoData sd = new TFifoData;
   sd->Data = dt;
   sd->next = NULL;

   if (last != NULL) {
       last->next = sd;
       last = sd;
   }
   else {
       first = sd;
       last = sd;
   }
   Count++;
   return Count-1;
}
//---------------------------------------------------------------------------
//
// CPointList::Add
// Add new element in list
// Parameters:
//     in  dt - value of data filed for new list element
//     in  ord - value of ordinal field for new list element
//
int CPointList::Add(DWORD dt, DWORD ord)
{
   PFifoData sd = new TFifoData;
   sd->Data = dt;
   sd->ord = ord;
   sd->next = NULL;

   if (last != NULL) {
       last->next = sd;
       last = sd;
   }
   else {
       first = sd;
       last = sd;
   }
   Count++;
   return Count-1;
}
//---------------------------------------------------------------------------
//
// CPointList::Clear
// Clear list
//
//
void CPointList::Clear(void)
{
   PFifoData next, sd = first;

   while (sd != NULL) {
     next = (PFifoData) sd->next;
     delete sd;
     sd = next;
   }
   Count = 0;
   first = NULL;
   last = NULL;
}
//---------------------------------------------------------------------------

