unit MainUnit;

interface

uses
  Winapi.Windows, Winapi.Messages, System.SysUtils, System.Variants, System.Classes, Vcl.Graphics,
  Vcl.Controls, Vcl.Forms, Vcl.Dialogs, Vcl.StdCtrls, Vcl.ExtCtrls,
  // TMS Units
  AdvGrid, AdvObj, BaseGrid, Grids, AdvGridExcel;

type
  TMainForm = class(TForm)
    Panel1: TPanel;
    btnLoadExcel: TButton;
    AdvStringGrid1: TAdvStringGrid;
    OpenDialog1: TOpenDialog;
    AdvGridExcelIO1: TAdvGridExcelIO;
    procedure btnLoadExcelClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  MainForm: TMainForm;

implementation

{$R *.dfm}

procedure TMainForm.btnLoadExcelClick(Sender: TObject);
begin
  if OpenDialog1.Execute then
  begin
    // Validate file existence
    if FileExists(OpenDialog1.FileName) then
    begin
      // Ensure the IO component is linked to the grid
      AdvGridExcelIO1.AdvStringGrid := AdvStringGrid1;

      try
        // Clear the grid before loading (optional but good practice)
        AdvStringGrid1.Clear;

        // Import the Excel file
        // Note: XLSImport automatically handles .xls and .xlsx if the underlying library supports it (e.g. FlexCel or OLE)
        AdvGridExcelIO1.XLSImport(OpenDialog1.FileName);

        // Auto-size columns for better visibility
        AdvStringGrid1.AutoSizeColumns(False);

        ShowMessage('Excel file loaded successfully!');
      except
        on E: Exception do
          ShowMessage('Error loading Excel file: ' + E.Message);
      end;
    end;
  end;
end;

end.
