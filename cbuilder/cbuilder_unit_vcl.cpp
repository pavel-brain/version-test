//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "cbuilder_unit_vcl.h"
#include "..\ver-test.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TfmVerTest *fmVerTest;
//---------------------------------------------------------------------------
__fastcall TfmVerTest::TfmVerTest(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfmVerTest::FormCreate(TObject *Sender)
{
	Caption = APP_NAME " v" APP_VERSION;
	
	VersionTest::Result info = VersionTest::info();
	for (VersionTest::Result::const_iterator it = info.begin(); it != info.end(); it++)
    {
		mLog->Lines->Add(it->c_str());
	}
}
//---------------------------------------------------------------------------


void __fastcall TfmVerTest::bCloseClick(TObject *Sender)
{
	Close();
}
//---------------------------------------------------------------------------

void __fastcall TfmVerTest::FormResize(TObject *Sender)
{
	bClose->Left = (pBottom->Width - bClose->Width) / 2;
}
//---------------------------------------------------------------------------

