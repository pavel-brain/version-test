//---------------------------------------------------------------------------

#include <fmx.h>
#pragma hdrstop

#include "cbuilder_unit_fmx.h"
#include "..\ver-test.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"
TfmVerTestFmx *fmVerTestFmx;
//---------------------------------------------------------------------------
__fastcall TfmVerTestFmx::TfmVerTestFmx(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TfmVerTestFmx::FormCreate(TObject *Sender)
{
	Caption = APP_NAME " v" APP_VERSION;

	VersionTest::Result info = VersionTest::info();
	for (VersionTest::Result::const_iterator it = info.begin(); it != info.end(); it++)
    {
		mLog->Lines->Add(it->c_str());
	}
}
//---------------------------------------------------------------------------
void __fastcall TfmVerTestFmx::bCloseClick(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------

void __fastcall TfmVerTestFmx::FormResize(TObject *Sender)
{
	bClose->Position->X = (pBottom->Width - bClose->Width) / 2;
}
//---------------------------------------------------------------------------

