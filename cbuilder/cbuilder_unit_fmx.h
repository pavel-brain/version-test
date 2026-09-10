//---------------------------------------------------------------------------

#ifndef cbuilder_unit_fmxH
#define cbuilder_unit_fmxH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.Memo.hpp>
#include <FMX.Memo.Types.hpp>
#include <FMX.ScrollBox.hpp>
#include <FMX.Types.hpp>
#include <FMX.StdCtrls.hpp>
//---------------------------------------------------------------------------
class TfmVerTestFmx : public TForm
{
__published:	// IDE-managed Components
	TMemo *mLog;
	TPanel *pBottom;
	TButton *bClose;
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall bCloseClick(TObject *Sender);
	void __fastcall FormResize(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TfmVerTestFmx(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TfmVerTestFmx *fmVerTestFmx;
//---------------------------------------------------------------------------
#endif
