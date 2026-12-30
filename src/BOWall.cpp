/*
 * BOWALL.CPP
 * Main project file
 *
 * BOWall 1.2 (C) 1999, Andrey Kolishchak 
 * 
 *
 */
//---------------------------------------------------------------------------
#include <vcl\vcl.h>
#pragma hdrstop
//---------------------------------------------------------------------------
USEFORM("Main.cpp", frmMain);
USERES("BOWall.res");
USEUNIT("pehead.cpp");
USEUNIT("list.cpp");
USEUNIT("Vulnerable.cpp");
USEFORM("about.cpp", frmAbout);
USEUNIT("DLLPatch.cpp");
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
	try
	{
		Application->Initialize();
		Application->Title = "BOWall";
                Application->CreateForm(__classid(TfrmMain), &frmMain);
                Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
	return 0;
}
//---------------------------------------------------------------------------
