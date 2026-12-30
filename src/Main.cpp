/*
 * MAIN.CPP
 *
 * TfrmMain class implementation
 * Main form
 * It's used additional components from RXLib (http://www.rxlib.com)
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
//---------------------------------------------------------------------------
#include <vcl\vcl.h>
#pragma hdrstop

#include "Main.h"
#include "about.h"
#include "DLLPatch.h"
#include "list.h"
#include "Search.h"
#include "Vulnerable.h"
//---------------------------------------------------------------------------
#pragma link "RXCtrls"
#pragma link "ToolEdit"
#pragma link "RXSplit"
#pragma link "SpeedBar"
#pragma link "Placemnt"
#pragma resource "*.dfm"
TfrmMain *frmMain;


//---------------------------------------------------------------------------
//
// TfrmMain::TfrmMain
// Constructor
//
__fastcall TfrmMain::TfrmMain(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
//
// TfrmMain::ProtectDLLClick
// Handler of Protect DLL command
//
//
void __fastcall TfrmMain::ProtectDLLClick(TObject *Sender)
{
      int i,j;
      DWORD Ordinal;
      DWORD RVA;
      AnsiString FuncName, NewFileName;

      if (PageControl->ActivePage->Tag == 1) {
         Log->Lines->Add("Protect marked vulnerable DLLs");

         for (j=0;j<clbMethod1List->Items->Count;j++) {
            if (clbMethod1List->Checked[j] == false) continue;

            CPointList *RVAList = new CPointList;
            //
            NewFileName = GetNewFileName(clbMethod1List->Items->Strings[j]);

            CDLLPatch *DLLPatch = new CDLLPatch(clbMethod1List->Items->Strings[j].c_str(),
                                                NewFileName.c_str());

            // Find and mark vulnerable functions
            FuncName = DLLPatch->FirstExportFunction(Ordinal, RVA);
            i = 0;
            while (Ordinal != 0) {
              i++;
              if (VulnFunc.IsVulnFunc(FuncName.c_str()) == TRUE) {
                 RVAList->Add(RVA, i-1);
              }
              FuncName = DLLPatch->NextExportFunction(Ordinal, RVA);
            }
            // patch DLL by method 1
            if (DLLPatch->ProcessPatch1(RVAList) != PROCESSED)
                Log->Lines->Add(clbMethod1List->Items->Strings[j]+" intrude error");
            else
              Log->Lines->Add(clbMethod1List->Items->Strings[j]+" patched to "+NewFileName);

            delete RVAList;
            delete DLLPatch;
         }
         ShowMessage("Protection marked vulnerable DLLs complited, see result window");
      } else if (PageControl->ActivePage->Tag == 2) {
         Log->Lines->Add("Block marked DLL from exploit calls");

         for (j=0;j<clbMethod2List->Items->Count;j++) {
              if (clbMethod2List->Checked[j] == false) continue;
              //
              CPointList *RVAList = new CPointList;

              NewFileName = GetNewFileName(clbMethod2List->Items->Strings[j]);

              CDLLPatch *DLLPatch = new CDLLPatch(clbMethod2List->Items->Strings[j].c_str(),
                                                  NewFileName.c_str());

              // Find expeorted functions
              FuncName = DLLPatch->FirstExportFunction(Ordinal, RVA);
              i = 0;
              while (Ordinal != 0) {
                i++;
                RVAList->Add(RVA, i-1);
                FuncName = DLLPatch->NextExportFunction(Ordinal, RVA);
              }

              // patch DLL by method 2
              if (DLLPatch->ProcessPatch2(RVAList) != PROCESSED)
                  Log->Lines->Add(clbMethod2List->Items->Strings[j]+" intrude error");
              else
                  Log->Lines->Add(clbMethod2List->Items->Strings[j]+" patched to "+NewFileName);

              delete RVAList;
              delete DLLPatch;
         }
         ShowMessage("Block marked DLL from exploit calls comleted, see result window");
      }
}
//---------------------------------------------------------------------------
//
// TfrmMain::FindDLLClick
// Handler of Find DLL command
//
void __fastcall TfrmMain::FindDLLClick(TObject *Sender)
{
      int ind;
      DWORD Ordinal;
      DWORD RVA;
      AnsiString FuncName;
      WIN32_FIND_DATA FindFileData;
      HANDLE hFindFile;

      siProtectDLL->Enabled = false;
      miProtectDLL->Enabled = false;
      siFindDLL->Enabled = false;
      miFindDLL->Enabled = false;
      clbMethod1List->Items->Clear();
      clbMethod2List->Items->Clear();

      if ((hFindFile = FindFirstFile(AnsiString(deSearchDirectory->Text + "\\*.dll").c_str(),
          &FindFileData)) == INVALID_HANDLE_VALUE) {
          return;
      }
      do {
          if (AnsiString(FindFileData.cFileName).SubString(1,4) == "new_") continue;
          Log->Lines->Add("Analyzing: " +
                          deSearchDirectory->Text + "\\" +
                          FindFileData.cFileName);
          Application->ProcessMessages();

          CDLLPatch *DLLPatch = new CDLLPatch(AnsiString(deSearchDirectory->Text + "\\" +
                                          FindFileData.cFileName).c_str());
          try
          {
             FuncName = DLLPatch->FirstExportFunction(Ordinal, RVA);
          }
          __except(TRUE)
          {
             Ordinal = 0;
          }
          // add DLL to the method 1 list
          ind = clbMethod2List->Items->Add(deSearchDirectory->Text + "\\" +
                                            FindFileData.cFileName);
          clbMethod2List->Checked[ind] = false;

          bool FirstVulnFunc = false;
          while (Ordinal != 0) {
            FuncName = DLLPatch->NextExportFunction(Ordinal, RVA);
            if (VulnFunc.IsVulnFunc(FuncName.c_str()) && (FirstVulnFunc == false)) {
                // add DLL to the method 2 list
                ind = clbMethod1List->Items->Add(deSearchDirectory->Text + "\\" +
                                                  FindFileData.cFileName);
                clbMethod1List->Checked[ind] = true;
                Log->Lines->Add("found vulnerable functions:");
                FirstVulnFunc = true;
            }
            // log vulnerable function name
            if (VulnFunc.IsVulnFunc(FuncName.c_str())) Log->Lines->Add(FuncName);
          }
      } while (FindNextFile(hFindFile, &FindFileData));

      siProtectDLL->Enabled = true;
      miProtectDLL->Enabled = true;
      siFindDLL->Enabled = true;
      miFindDLL->Enabled = true;

}
//---------------------------------------------------------------------------
//
// TfrmMain::PageControlChange
// Handler of PageControl change event
//
void __fastcall TfrmMain::PageControlChange(TObject *Sender)
{
    switch (PageControl->ActivePage->Tag) {
       case METHOD1_TAG:
                siProtectDLL->Hint = "Protect DLLs";
                miProtectDLL->Caption = "&Protect DLLs";
                break;
       case METHOD2_TAG:
                siProtectDLL->Hint = "Block DDL calls";
                miProtectDLL->Caption = "&Block DDL calls";
                break;
    }
}
//---------------------------------------------------------------------------
//
// TfrmMain::FormCreate
// Handler of create form event
//
void __fastcall TfrmMain::FormCreate(TObject *Sender)
{
   char buf[MAX_SYSTEM_ROOT_LENGTH];

   GetEnvironmentVariable("systemroot", buf, MAX_SYSTEM_ROOT_LENGTH);
   deSearchDirectory->Text = AnsiString(buf) + "\\SYSTEM32";
   deSearchDirectory->Align = alBottom;
}
//---------------------------------------------------------------------------
//
// TfrmMain::ExitClick
// Handler of Exit command
//
void __fastcall TfrmMain::ExitClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------
//
// TfrmMain::AboutClick
// Handler of About command
//
void __fastcall TfrmMain::AboutClick(TObject *Sender)
{
   Application->CreateForm(__classid(TfrmAbout), &frmAbout);
   frmAbout->ShowModal();
}
//---------------------------------------------------------------------------
//
// TfrmMain::GetNewFileName
// Forms new patched file name
//
AnsiString TfrmMain::GetNewFileName(AnsiString FileName)
{
   int i;
   AnsiString NewFileName = FileName;

   for (i=NewFileName.Length(); i>=1; i--)
        if (NewFileName[i] == '\\') break;
   NewFileName.Insert("new_", i+1);
   
   return NewFileName;
}
//---------------------------------------------------------------------------
