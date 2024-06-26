//---------------------------------------------------------------------------

#include <fmx.h>
#pragma hdrstop

#include "cbuilder_unit_fmx.h"
#include "..\ver-test.hpp"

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
	std::vector<std::string> lst;

	crosslib_Version::test(lst);

    mLog->Lines->Clear();

	for(std::vector<std::string>::iterator it = lst.begin(); it != lst.end(); it++) {
		mLog->Lines->Add(it->c_str());
	}
}
//---------------------------------------------------------------------------
