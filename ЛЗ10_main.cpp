#include <vcl.h>
#pragma hdrstop

#include "ЛЗ10_main.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

TFormMain *FormMain;

__fastcall EFuncError::EFuncError(const UnicodeString Msg)
    : Exception(Msg)
{
}

TFuncCalculator::TFuncCalculator()
{
    xmin = 1.1;
    xmax = 2.0;
    step = 0.1;
}

TFuncCalculator::TFuncCalculator(double axmin, double axmax, double astep)
{
    SetRange(axmin, axmax);
    SetStep(astep);
}

void TFuncCalculator::SetRange(double axmin, double axmax)
{
    if (axmin == axmax)
        throw EFuncError(L"Порожній проміжок");
    if (axmin > axmax)
    {
        double t = axmin;
        axmin = axmax;
        axmax = t;
    }
    xmin = axmin;
    xmax = axmax;
}

void TFuncCalculator::SetRange(float axmin, float axmax)
{
    SetRange(static_cast<double>(axmin), static_cast<double>(axmax));
}

void TFuncCalculator::SetStep(double astep)
{
    if (astep <= 0.0)
        throw EFuncError(L"Крок має бути > 0");
    step = astep;
}

void TFuncCalculator::SetStep(float astep)
{
    SetStep(static_cast<double>(astep));
}

double TFuncCalculator::GetXMin() const
{
    return xmin;
}

double TFuncCalculator::GetXMax() const
{
    return xmax;
}

double TFuncCalculator::GetStep() const
{
    return step;
}

double TFuncCalculator::Calculate(double x) const
{
    if (x <= 1.0)
        throw EFuncError(L"Функція не визначена для x ≤ 1");
    double lx = log(x);
    if (lx < 0.0)
        throw EFuncError(L"Функція не визначена для ln(x) < 0");
    double root = sqrt(lx);
    if (fabs(1.0 - root) < 1e-12)
        throw EFuncError(L"Функція не визначена: знаменник = 0");
    double v = fabs(1.0 - x);
    if (v <= 0.0)
        throw EFuncError(L"Функція не визначена для ln|1 - x|");
    double c = cos(x);
    if (fabs(c) < 1e-12)
        throw EFuncError(L"Функція не визначена для tg(x)");
    double first = log(v);
    double second = (tan(x) - sin(x) * sin(x)) / (1.0 - root);
    return first + second;
}

double TFuncCalculator::Calculate(float x) const
{
    return Calculate(static_cast<double>(x));
}

__fastcall TFormMain::TFormMain(TComponent* Owner)
    : TForm(Owner), HasData(false), MinY(0.0), MaxY(0.0)
{
}

void __fastcall TFormMain::ButtonExitClick(TObject *Sender)
{
    Close();
}

void __fastcall TFormMain::ButtonClearClick(TObject *Sender)
{
    EditXmin->Clear();
    EditXmax->Clear();
    EditStep->Clear();

    MemoResult->Lines->Clear();
    FX.clear();
    FY.clear();
    HasData = false;

    PaintBoxChart->Repaint();
    EditXmin->SetFocus();
}

void __fastcall TFormMain::ButtonCalcClick(TObject *Sender)
{
    try
    {
        double xmin = StrToFloat(EditXmin->Text);
        double xmax = StrToFloat(EditXmax->Text);
        double step = StrToFloat(EditStep->Text);

        Calculator.SetRange(xmin, xmax);
        Calculator.SetStep(step);

        MemoResult->Lines->Clear();
        FX.clear();
        FY.clear();
        HasData = false;

        double x = Calculator.GetXMin();
        double xMax = Calculator.GetXMax();
        double s = Calculator.GetStep();

        bool hasValue = false;
        double minY = 0.0;
        double maxY = 0.0;

        while (x <= xMax + 1e-9)
        {
            try
            {
                double u = Calculator.Calculate(x);
                UnicodeString line = L"x = " +
                    FloatToStrF(x, ffGeneral, 15, 6) +
                    L"\tu(x) = " +
                    FloatToStrF(u, ffGeneral, 15, 6);
                MemoResult->Lines->Add(line);

                FX.push_back(x);
                FY.push_back(u);

                if (!hasValue)
                {
                    minY = u;
                    maxY = u;
                    hasValue = true;
                }
                else
                {
                    if (u < minY) minY = u;
                    if (u > maxY) maxY = u;
                }
            }
            catch (const EFuncError &e)
            {
                UnicodeString line = L"x = " +
                    FloatToStrF(x, ffGeneral, 15, 6) +
                    L"\t" + e.Message;
                MemoResult->Lines->Add(line);
            }

            x += s;
        }

        if (hasValue)
        {
            HasData = true;
            MinY = minY;
            MaxY = maxY;
        }
        else
        {
            HasData = false;
        }

        PaintBoxChart->Repaint();
    }
    catch (const EConvertError &)
    {
        Application->MessageBox(L"Невірний формат чисел",
            L"Помилка", MB_OK | MB_ICONERROR);
    }
    catch (const EFuncError &e)
    {
        Application->MessageBox(e.Message.c_str(),
            L"Помилка", MB_OK | MB_ICONERROR);
    }
}

void __fastcall TFormMain::PaintBoxChartPaint(TObject *Sender)
{
    TCanvas *c = PaintBoxChart->Canvas;
    TRect r = PaintBoxChart->ClientRect;

    c->Brush->Color = clWhite;
    c->FillRect(r);

    if (!HasData || FX.empty() || FY.empty())
        return;

    int w = PaintBoxChart->ClientWidth;
    int h = PaintBoxChart->ClientHeight;

    if (w <= 20 || h <= 20)
        return;

    double xmin = FX.front();
    double xmax = FX.back();
    double xrange = xmax - xmin;
    double yrange = MaxY - MinY;

    if (xrange == 0.0 || yrange == 0.0)
        return;

    int left = 10;
    int right = w - 10;
    int top = 10;
    int bottom = h - 10;

    bool first = true;
    for (std::size_t i = 0; i < FX.size(); ++i)
    {
        double x = FX[i];
        double y = FY[i];

        int px = left + static_cast<int>((x - xmin) / xrange * (right - left) + 0.5);
        int py = bottom - static_cast<int>((y - MinY) / yrange * (bottom - top) + 0.5);

        if (first)
        {
            c->MoveTo(px, py);
            first = false;
        }
        else
        {
            c->LineTo(px, py);
        }
    }
}

void __fastcall TFormMain::MenuFileExitClick(TObject *Sender)
{
    ButtonExitClick(Sender);
}

void __fastcall TFormMain::MenuCalcDoClick(TObject *Sender)
{
    ButtonCalcClick(Sender);
}

void __fastcall TFormMain::MenuCalcClearClick(TObject *Sender)
{
    ButtonClearClick(Sender);
}

void __fastcall TFormMain::MenuHelpAboutClick(TObject *Sender)
{
    UnicodeString msg =
        L"Програма виконує табулювання функції\n"
        L"u=ln⁡|1-x|+(tg x-sin^2⁡x)/(1-√(ln⁡x ))\n"
        L"на відрізку [Xmin; Xmax] з кроком h,\n"
        L"виводить таблицю значень і будує графік.";
    Application->MessageBox(msg.c_str(), L"Про програму",
        MB_OK | MB_ICONINFORMATION);
}

