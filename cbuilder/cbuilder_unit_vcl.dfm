object fmVerTest: TfmVerTest
  Left = 0
  Top = 0
  Margins.Left = 5
  Margins.Top = 5
  Margins.Right = 5
  Margins.Bottom = 5
  Caption = 'Version test VCL'
  ClientHeight = 878
  ClientWidth = 847
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -21
  Font.Name = 'Segoe UI'
  Font.Style = []
  Position = poScreenCenter
  OnCreate = FormCreate
  OnResize = FormResize
  PixelsPerInch = 168
  TextHeight = 30
  object pBottom: TPanel
    Left = 0
    Top = 832
    Width = 847
    Height = 46
    Margins.Left = 5
    Margins.Top = 5
    Margins.Right = 5
    Margins.Bottom = 5
    Align = alBottom
    Caption = 'pBottom'
    ShowCaption = False
    TabOrder = 0
    ExplicitTop = 567
    object bClose: TButton
      Left = 350
      Top = 1
      Width = 131
      Height = 44
      Margins.Left = 5
      Margins.Top = 5
      Margins.Right = 5
      Margins.Bottom = 5
      Caption = 'Close'
      TabOrder = 0
      OnClick = bCloseClick
    end
  end
  object mLog: TMemo
    Left = 0
    Top = 0
    Width = 847
    Height = 832
    Margins.Left = 5
    Margins.Top = 5
    Margins.Right = 5
    Margins.Bottom = 5
    Align = alClient
    ScrollBars = ssBoth
    TabOrder = 1
    ExplicitHeight = 567
  end
end
