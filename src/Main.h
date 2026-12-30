/*
 * MAIN.H
 *
 * TfrmMain class declaration
 * Main form
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
//---------------------------------------------------------------------------
#ifndef MainH
#define MainH
//---------------------------------------------------------------------------
#include <vcl\Classes.hpp>
#include <vcl\Controls.hpp>
#include <vcl\StdCtrls.hpp>
#include <vcl\Forms.hpp>
#include <vcl\Buttons.hpp>
#include <vcl\Dialogs.hpp>
#include <vcl\ExtCtrls.hpp>
#include "RXCtrls.hpp"
#include "ToolEdit.hpp"
#include <vcl\Mask.hpp>
#include "RXSplit.hpp"
#include <vcl\ComCtrls.hpp>
#include "SpeedBar.hpp"
#include <vcl\Menus.hpp>
#include "Placemnt.hpp"
//---------------------------------------------------------------------------
#define MAX_SYSTEM_ROOT_LENGTH      200
#define METHOD1_TAG                 1
#define METHOD2_TAG                 2

class TfrmMain : public TForm
{
__published:	// IDE-managed Components
        TPanel *Panel1;
        TGroupBox *GroupBox1;
        TMemo *Log;
        TRxSplitter *RxSplitter1;
        TPageControl *PageControl;
        TTabSheet *TabSheet1;
        TTabSheet *TabSheet2;
        TRxCheckListBox *clbMethod1List;
        TRxCheckListBox *clbMethod2List;
        TPanel *Panel2;
        TPanel *Panel3;
        TDirectoryEdit *deSearchDirectory;
        TPanel *Panel5;
        TSpeedBar *Toolbar;
        TSpeedbarSection *SpeedbarSection1;
        TSpeedbarSection *SpeedbarSection2;
        TSpeedbarSection *SpeedbarSection4;
        TSpeedItem *siExit;
        TSpeedItem *siAbout;
        TSpeedItem *siFindDLL;
        TSpeedItem *siProtectDLL;
        TPanel *Panel4;
        TLabel *Label1;
        TMainMenu *MainMenu1;
        TMenuItem *File1;
        TMenuItem *Protection1;
        TMenuItem *Help1;
        TMenuItem *miExit;
        TMenuItem *miFindDLL;
        TMenuItem *miProtectDLL;
        TMenuItem *miAbout;
        TFormPlacement *FormPlacement1;
	void __fastcall ProtectDLLClick(TObject *Sender);
        void __fastcall FindDLLClick(TObject *Sender);
        void __fastcall PageControlChange(TObject *Sender);
        void __fastcall FormCreate(TObject *Sender);
        void __fastcall ExitClick(TObject *Sender);
        void __fastcall AboutClick(TObject *Sender);
private:	// User declarations
        AnsiString GetNewFileName(AnsiString FileName);
public:		// User declarations
	__fastcall TfrmMain(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern TfrmMain *frmMain;
extern HANDLE hFile, hFileMap, hNewFile, hNewFileMap;
extern LPVOID lpFile, lpNewFile;
extern AnsiString ErrorMessage(void);
//---------------------------------------------------------------------------
#endif
