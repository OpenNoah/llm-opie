// The symbols of the formula (libAskEdit.so).
#ifndef SYMBOLS_H
#define SYMBOLS_H

#include "symbolbox.h"
#include "electronbox.h"

class FLine : public SymbolBox
{
public:
    FLine(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class MLsub : public SymbolBox
{
public:
    MLsub(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class MLsubLsup : public SymbolBox
{
public:
    MLsubLsup(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
};

class MLsup : public SymbolBox
{
public:
    MLsup(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class One1 : public SymbolBox
{
public:
    One1(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class One2 : public SymbolBox
{
public:
    One2(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class One3 : public SymbolBox
{
public:
    One3(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
};

class One4 : public SymbolBox
{
public:
    One4(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class One5 : public SymbolBox
{
public:
    One5(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class One6 : public SymbolBox
{
public:
    One6(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
};

class RadicalSign : public SymbolBox
{
public:
    RadicalSign(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class TRadicalSign : public SymbolBox
{
public:
    TRadicalSign(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Five1 : public SymbolBox
{
public:
    Five1(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    void allotMathML_to_children(QDomNode node);
    QDomNodeList breakNodelist(QDomNode node, const QString &tag, const QString &value, int part);

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class Five10 : public SymbolBox
{
public:
    Five10(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Five11 : public SymbolBox
{
public:
    Five11(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Five2 : public SymbolBox
{
public:
    Five2(InputHandle *handle);
    void setSpace();
    void addBox();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
};

class Five3 : public SymbolBox
{
public:
    Five3(InputHandle *handle);
    void setSpace();
    void addBox();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
};

class Five4 : public SymbolBox
{
public:
    Five4(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class Five5 : public SymbolBox
{
public:
    Five5(InputHandle *handle);
    void setSpace();
    void allotMathML_to_children(QDomNode node);
    void paint(QPainter &p);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
    BBox *box4;             // 156
};

class Five6 : public SymbolBox
{
public:
    Five6(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
};

class Five7 : public SymbolBox
{
public:
    Five7(InputHandle *handle);
    void setSpace();
    void allotMathML_to_children(QDomNode node);
    void paint(QPainter &p);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class Five8 : public SymbolBox
{
public:
    Five8(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
    BBox *box3;             // 152
};

class Five85 : public SymbolBox
{
public:
    Five85(InputHandle *handle);
    void setSpace();
    void allotMathML_to_children(QDomNode node);
    void paint(QPainter &p);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class Five9 : public SymbolBox
{
public:
    Five9(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Six2 : public SymbolBox
{
public:
    Six2(InputHandle *handle, const QString &tag);
    Six2(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void init();
    void addBox();
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class Matrix : public SymbolBox
{
public:
    ~Matrix();
    Matrix(InputHandle *handle, const QString &key);
    long getArraySum(long *a, long n);
    void setMaxWidthAndHeightArray();
    void resetMaxWidthAndHeightArray();
    void setSpace();
    void paint(QPainter &p);
    void addBox(long m, long n);
    void allotMathML_to_children(QDomNode node);

private:
    BBox **boxes;           // 144
    long *widths;           // 148
    long *heights;          // 152
    long rows;               // 156
    long cols;               // 160
};

class BidirectionalPrintingArrowhead : public SymbolBox
{
public:
    BidirectionalPrintingArrowhead(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class BillowLine : public SymbolBox
{
public:
    BillowLine(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class ContortErect : public SymbolBox
{
public:
    ContortErect(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class HaidArc : public SymbolBox
{
public:
    HaidArc(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Arc : public SymbolBox
{
public:
    Arc(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class HrafRightArrowhead : public SymbolBox
{
public:
    HrafRightArrowhead(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class HrefCircularity : public SymbolBox
{
public:
    HrefCircularity(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class HrefLine : public SymbolBox
{
public:
    HrefLine(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class OneDot : public SymbolBox
{
public:
    OneDot(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class RightArrowhead : public SymbolBox
{
public:
    RightArrowhead(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class TwoDot : public SymbolBox
{
public:
    TwoDot(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void addBox();
    MathMLParseTempletList getMathMLParseTemplet();

private:
    BBox *box1;             // 144
};

class Negative1 : public SymbolBox
{
public:
    Negative1(InputHandle *handle);
    static Negative1 *createNegative1(InputHandle *handle);
    void paint(QPainter &p);
};

class Par : public SymbolBox
{
public:
    Par(InputHandle *handle);
    void paint(QPainter &p);
};

class Per : public SymbolBox
{
public:
    Per(InputHandle *handle);
    void paint(QPainter &p);
};

class S1311 : public SymbolBox
{
public:
    S1311(InputHandle *handle);
    void paint(QPainter &p);
};

class YuJi : public SymbolBox
{
public:
    YuJi(InputHandle *handle);
    void paint(QPainter &p);
};

class ZhenBaoHan : public SymbolBox
{
public:
    ZhenBaoHan(InputHandle *handle);
    void paint(QPainter &p);
};

class Arrow : public SymbolBox
{
public:
    Arrow(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class AtomicNucleusnucleus : public SymbolBox
{
public:
    AtomicNucleusnucleus(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class Balance : public SymbolBox
{
public:
    Balance(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class BalanceHaru : public SymbolBox
{
public:
    BalanceHaru(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
    BBox *box2;             // 148
};

class DownArrow : public SymbolBox
{
public:
    DownArrow(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class DownBalance : public SymbolBox
{
public:
    DownBalance(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class DownBalanceHaru : public SymbolBox
{
public:
    DownBalanceHaru(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class ElectronExpression10 : public SymbolBox
{
public:
    ElectronExpression10(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    ElectronBox *addBox(long n);
    void addBox();
    void allot(QDomNodeList list, long n);
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    BBox *box7;             // 148
    ElectronBox *e2;        // 152
    ElectronBox *e3;        // 156
    ElectronBox *e4;        // 160
    ElectronBox *e5;        // 164
    ElectronBox *e6;        // 168
    ElectronBox *e8;        // 172
    ElectronBox *e9;        // 176
    ElectronBox *e10;       // 180
    ElectronBox *e11;       // 184
    ElectronBox *e12;       // 188
    long space;              // 192
};

class ElectronExpression2 : public SymbolBox
{
public:
    ElectronExpression2(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    ElectronBox *addBox(long n);
    void addBox();
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    ElectronBox *e2;        // 148
    ElectronBox *e3;        // 152
    long space;              // 156
};

class ElectronExpression4 : public SymbolBox
{
public:
    ElectronExpression4(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    ElectronBox *addBox(long n);
    void addBox();
    void allotMathML_to_children(QDomNode node);

private:
    long space;              // 144
    BBox *box1;             // 148
    ElectronBox *e4;        // 152
    ElectronBox *e5;        // 156
    ElectronBox *e2;        // 160
    ElectronBox *e3;        // 164
};

class ElectronExpression6 : public SymbolBox
{
public:
    ElectronExpression6(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    ElectronBox *addBox(long n);
    void addBox();
    void allot(QDomNodeList list, long n);
    void allotMathML_to_children(QDomNode node);

private:
    long space;              // 144
    BBox *box1;             // 148
    ElectronBox *e5;        // 152
    ElectronBox *e6;        // 156
    ElectronBox *e7;        // 160
    ElectronBox *e2;        // 164
    ElectronBox *e3;        // 168
    ElectronBox *e4;        // 172
};

class ElectronExpression8 : public SymbolBox
{
public:
    ElectronExpression8(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    ElectronBox *addBox(long n);
    void addBox();
    void allot(QDomNodeList list, long n);
    void allotMathML_to_children(QDomNode node);

private:
    BBox *box1;             // 144
    ElectronBox *e6;        // 148
    ElectronBox *e7;        // 152
    ElectronBox *e8;        // 156
    ElectronBox *e9;        // 160
    ElectronBox *e4;        // 164
    ElectronBox *e5;        // 168
    ElectronBox *e2;        // 172
    ElectronBox *e3;        // 176
    long space;              // 180
};

class ElectronicShell : public SymbolBox
{
public:
    ElectronicShell(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class UpArrow : public SymbolBox
{
public:
    UpArrow(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class UpBalance : public SymbolBox
{
public:
    UpBalance(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class UpBalanceHaru : public SymbolBox
{
public:
    UpBalanceHaru(InputHandle *handle);
    void setSpace();
    void paint(QPainter &p);
    void allotMathML_to_children(QDomNode node);
    void addBox();

private:
    BBox *box1;             // 144
};

class Parallelogram : public SymbolBox
{
public:
    Parallelogram(InputHandle *handle);
    void paint(QPainter &p);
};

#endif
