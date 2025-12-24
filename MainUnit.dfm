object MainForm: TMainForm
  Left = 0
  Top = 0
  Caption = 'Excel to TMS Grid'
  ClientHeight = 442
  ClientWidth = 628
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 628
    Height = 41
    Align = alTop
    TabOrder = 0
    object btnLoadExcel: TButton
      Left = 8
      Top = 8
      Width = 120
      Height = 25
      Caption = 'Load Excel File'
      TabOrder = 0
      OnClick = btnLoadExcelClick
    end
  end
  object AdvStringGrid1: TAdvStringGrid
    Left = 0
    Top = 41
    Width = 628
    Height = 401
    Align = alClient
    DrawingStyle = gdsClassic
    TabOrder = 1
    ActiveCellFont.Charset = DEFAULT_CHARSET
    ActiveCellFont.Color = clWindowText
    ActiveCellFont.Height = -11
    ActiveCellFont.Name = 'Tahoma'
    ActiveCellFont.Style = [fsBold]
    ControlLook.FixedGradientFrom = clWhite
    ControlLook.FixedGradientTo = clSilver
    ControlLook.FixedGradientMirrorFrom = clWhite
    ControlLook.FixedGradientMirrorTo = clSilver
    Filter = <>
    FilterDropDown.Font.Charset = DEFAULT_CHARSET
    FilterDropDown.Font.Color = clWindowText
    FilterDropDown.Font.Height = -11
    FilterDropDown.Font.Name = 'Tahoma'
    FilterDropDown.Font.Style = []
    Navigation.AlwaysEdit = False
    SearchFooter.FindNextCaption = 'Find &next'
    SearchFooter.FindPrevCaption = 'Find &previous'
    SearchFooter.Font.Charset = DEFAULT_CHARSET
    SearchFooter.Font.Color = clWindowText
    SearchFooter.Font.Height = -11
    SearchFooter.Font.Name = 'Tahoma'
    SearchFooter.Font.Style = []
    SearchFooter.HighLightCaption = 'Highlight'
    SearchFooter.HintClose = 'Close'
    SearchFooter.HintFindNext = 'Find next occurrence'
    SearchFooter.HintFindPrev = 'Find previous occurrence'
    SearchFooter.HintHighlight = 'Highlight occurrences'
    SearchFooter.MatchCaseCaption = 'Match case'
    Version = '8.6.10.0'
  end
  object OpenDialog1: TOpenDialog
    Filter = 'Excel Files (*.xls;*.xlsx)|*.xls;*.xlsx|All Files (*.*)|*.*'
    Left = 536
    Top = 8
  end
  object AdvGridExcelIO1: TAdvGridExcelIO
    AdvStringGrid = AdvStringGrid1
    Options.ImportCellSizes = True
    Options.ImportCellProperties = True
    Left = 440
    Top = 8
  end
end
