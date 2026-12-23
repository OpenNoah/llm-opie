#ifndef CMATHPARSER_H
#define CMATHPARSER_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qcanvas.h>

class CStrMap;
class CSymTable;
class PTree;
class QCanvasText;
class QKeyEvent;
class QMouseEvent;
class QPushButton;
class QTimer;
class QTimerEvent;
class QWidget;

class CLexer
{
public:
    CLexer();
    ~CLexer();
    int SetParseString(const char *);
    int GetNextToken();
    void end();
    int GetCurrentPos();

public:
    int                     m_0;
    int                     m_4;
    int                     m_8;
    int                     m_12;
    CSymTable *             m_16;
    int                     m_20;
    int                     m_24;
    int                     m_28;
    double                  m_32;
    int                     m_40;
    int                     m_44;
    int                     m_48;
    int                     m_52;
};

class CMathParser
{
public:
    CMathParser(char *name = 0);
    ~CMathParser();
    int Parse(const char *, double *);
    void *ParseScript(double *);
    void *ParseFormula(double *);
    void *PrepareFormula();
    int CalcToObr();
    void *Calc();
    void mypow(double, double);
    int maxCmd(int, int);
    void decimaltofraction(double, double &, double &);

    static char OpPriorities[31];    // 31 bytes
    static char BrOp[16];    // 16 bytes
    static char NegOp[16];    // 16 bytes
    static char IntFunctions[24];    // 24 bytes
    static char MathSymTable[1028];    // 1028 bytes
    static char errbuf[256];    // 256 bytes
    static int initializations_performed;    // 4 bytes
    static char MathCharTypeTable[1024];    // 1024 bytes

public:
    int                     m_0;
    int                     m_4[383];    // not seen in use
    int                     m_1536;
    int                     m_1540;
    int                     m_1544;
    int                     m_1548;    // not seen in use
    int                     m_1552;    // only its address is used
    int                     m_1556;    // not seen in use
    int                     m_1560;
    int                     m_1564;
    int                     m_1568;
    int                     m_1572;
    int                     m_1576;
    int                     m_1580;
    int                     m_1584;    // not seen in use
    int                     m_1588;    // not seen in use
    int                     m_1592;
    int                     m_1596;    // not seen in use
    int                     m_1600;    // not seen in use
    int                     m_1604;
    int                     m_1608;
    CStrMap *               m_1612;
    int                     m_1616[4];    // not seen in use
    double                  m_1632;
    double                  m_1640;
    int                     m_1648;
    int                     m_1652;
};

class CStrMap
{
public:
    CStrMap(int, int);
    ~CStrMap();
    void CreateFromChain(int, char *, void *);
    void FillFromChain(char *, void *);
    void AddString(char *, void *);
    void AddStrLen(char *, int, void *);
    void TrimClear(int);
    void ShrinkMem();
    void SetCapacity(int);
    void IndexOf(char *, void **);
    void Replace(char *, void *);
    int LenReplace(char *, int, void *);
    int LenIndexOf(char *, int, void **);
    int GetString(int, int *, void **);
    void Trim(int);

public:
    int                     m_0;
    int                     m_4;
    int                     m_8;
    int                     m_12;
    int                     m_16;
    int                     m_20;
};

class CSymTable
{
public:
    CSymTable();
    virtual ~CSymTable();
    void PrepareSymTable(char *);
    int FindSymbol(char *, int *);
};

class DMSPTreeDemo : public QCanvasView
{
    Q_OBJECT
public:
    DMSPTreeDemo(QCanvas *, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSPTreeDemo();
    virtual void viewportMouseMoveEvent(QMouseEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    void setPTree(PTree *);

public slots:
    void ShowDemo();
    void ShowDisk();
    void ShowInfo();
    void SwitchTimer();
    void Close();

public:
    int                     m_196;
    bool                    m_200;
    PTree *                 m_204;
    QCanvas *               m_208;
    QPushButton *           m_212;
    QPushButton *           m_216;
    QCanvasText *           m_220;
    QCanvasText *           m_224;
    QTimer *                m_228;
};

#endif
