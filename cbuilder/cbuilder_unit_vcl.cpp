//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "cbuilder_unit_vcl.h"
#include "..\ver-test.hpp"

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
	std::vector<std::string> lst;

	crosslib_Version::test(lst);

    mLog->Clear();

	for(std::vector<std::string>::iterator it = lst.begin(); it != lst.end(); it++) {
		mLog->Lines->Add(it->c_str());
	}
}
//---------------------------------------------------------------------------

