//---------------------------------------------------------------------------

#ifndef cbuilder_unit_vclH
#define cbuilder_unit_vclH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TfmVerTest : public TForm
{
__published:	// IDE-managed Components
	TMemo *mLog;
	void __fastcall FormCreate(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfmVerTest(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfmVerTest *fmVerTest;
//---------------------------------------------------------------------------
#endif
