#ifndef MainUnitH
#define MainUnitH

#include <System.Classes.hpp>
#include <System.SysUtils.hpp>
#include <System.Types.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Graphics.hpp>
#include <Vcl.Menus.hpp>
#include <vector>
#include <math.hpp>

class EFuncError : public Exception
{
public:
    __fastcall EFuncError(const UnicodeString Msg);
};

class TFuncCalculator
{
private:
    double xmin;
    double xmax;
    double step;
public:
    TFuncCalculator();
    TFuncCalculator(double axmin, double axmax, double astep);
    void SetRange(double axmin, double axmax);
    void SetRange(float axmin, float axmax);
    void SetStep(double astep);
    void SetStep(float astep);
    double GetXMin() const;
    double GetXMax() const;
    double GetStep() const;
    double Calculate(double x) const;
    double Calculate(float x) const;
};

class TFormMain : public TForm
{
__published:
    TGroupBox *GroupBoxInput;
    TLabel *LabelXmin;
    TEdit *EditXmin;
    TLabel *LabelXmax;
    TEdit *EditXmax;
    TLabel *LabelStep;
    TEdit *EditStep;
    TButton *ButtonCalc;
    TButton *ButtonClear;
    TButton *ButtonExit;
    TGroupBox *GroupBoxChart;
    TPaintBox *PaintBoxChart;
    TGroupBox *GroupBoxTable;
    TMemo *MemoResult;

    TMainMenu *MainMenu1;
    TMenuItem *MenuFile;
    TMenuItem *MenuFileExit;
    TMenuItem *MenuCalc;
    TMenuItem *MenuCalcDo;
    TMenuItem *MenuCalcClear;
    TMenuItem *MenuHelp;
    TMenuItem *MenuHelpAbout;

    void __fastcall ButtonExitClick(TObject *Sender);
    void __fastcall ButtonClearClick(TObject *Sender);
    void __fastcall ButtonCalcClick(TObject *Sender);
    void __fastcall PaintBoxChartPaint(TObject *Sender);

    void __fastcall MenuFileExitClick(TObject *Sender);
    void __fastcall MenuCalcDoClick(TObject *Sender);
    void __fastcall MenuCalcClearClick(TObject *Sender);
    void __fastcall MenuHelpAboutClick(TObject *Sender);

public:
    __fastcall TFormMain(TComponent* Owner);
private:
    TFuncCalculator Calculator;
    std::vector<double> FX;
    std::vector<double> FY;
    bool HasData;
    double MinY;
    double MaxY;
};

extern PACKAGE TFormMain *FormMain;

#endif

