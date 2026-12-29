#ifndef DMSSTATTABLE_H
#define DMSSTATTABLE_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmstypes.h"
#include "myqtable.h"
#include "nmqmainwindow.h"
#include <qlist.h>
#include <qstring.h>
#include <qstringlist.h>
#include <string.h>

class DMSGraphicWidget;
class DMSNumTable;
class DMSStatPalettedlg;
class DMSStatResultdlg;
class NMSaveFileDialog;
class QCloseEvent;
class QEvent;
class QObject;
class QPopupMenu;
class QTabWidget;
class QWidget;

class DMSStatTable;

// a function of one column or row of numbers, for ComputeData() (name ours)
typedef QString (DMSStatTable::*ComputeFunction)(double *, int);

// result of getselectedData() (name ours)
struct tag_SelectedData
{
    tag_SelectedData()
    {
        m_0 = 0;
        m_4 = 0;
        m_8 = 0;
    }

    double *m_0;
    int m_4;            // rows
    int m_8;            // columns
    QStringList m_12;   // their labels
};

class DMSStatTable : public NMQMainWindow
{
    Q_OBJECT
public:
#ifndef __mips__
    // The vendor's constructor leaves members unset that are read later. They are 0 here.
    static void *operator new(size_t size) { return memset(::operator new(size), 0, size); }
#endif
    DMSStatTable(QWidget *parent = 0, char *name = 0, WFlags f = 0);
    DMSStatTable(bool, QWidget *parent = 0, char *name = 0, WFlags f = 0);
    virtual ~DMSStatTable();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void closeEvent(QCloseEvent *);
    void statHelp();
    void showTable(bool);
    void ReadDataFromDms(bool);
    void StatParameterSetting();
    void ComputeData(int, int);
    void TableOperate();
    void PutOutData();
    void saveDataToFile(const QString &, QList<tag_tableList>);
    void ShowDataMap();
    void PutInData();
    void ReadDataFromFile(const QString &);
    void DrawImageDistributing(tag_StatPalette);
    void QuickSort(SortStruct *, int, int);
    int partition(SortStruct *, int, int);
    void SortThread();
    void BubbleSort(SortStruct *, int, int);
    static int Compare(const char *, const char *);
    static int Separate(const char *);
    void updateCompute(int, int);
    QString changeValue(QString);
    void swap(SortStruct &, SortStruct &);
    tag_SelectedData getselectedData();
    void showRowData(tag_StatResult);
    void ShowOption(int, char);
    void DrawImage(int, int, double, double, int, bool, bool, int, int, int, int);
    void StataddQuestion();
    void showStatResult(int, QString);
    void fillTableData(QList<tag_tableList>);
    tag_TableSelected getSelected();
    void FindData();
    tag_TableSelected getAlldata();
    QString ComputePlural(double *, int);
    void StatSetting();
    QList<tag_tableList> getTableInfo();
    QList<tag_RowInfo> getRowInfo();
    void initUI();
    void initTableOPMenu();
    void InsertRow(bool);
    void InsertCol(bool);
    void DelRow();
    void DelCol();
    int getTableChage();
    void cleanGraphicWidget();
    void cleanStatPalette();
    void cleanStatParameter();
    void RemoveTab(QWidget *);
    void DelCurrentGraphic();
    QString getPageLable(QWidget *);
    QString ComputeSum(double *, int);
    QString ComputeMax(double *, int);
    QString ComputeMin(double *, int);
    QString ComputeArithAverage(double *, int);
    QString ComputeWeightAverage(double *, int);
    QString ComputeMedian(double *, int);
    QString ComputeVariance(double *, int);
    QString ComputeStdDeviation(double *, int);
    QString ComputePoor(double *, int);
    QString ComputeStylebook(double *, int);
    QString ComputeSquareSum(double *, int);
    static QString doubleTostring(double);
    void resizeAllCol();
    void clearAllCells();
    void initFunctionMenu();
    double bigValue(double *, double);
    MyQTable *getTable();

private slots:
    void ItemChanged(int, int);
    void endOpenFile();
    void sortCol(int);

signals:
    void threadEnd();
    void TableChanged(int);

public:
    DMSNumTable *           m_204;
    signed char             m_208;
    bool                    m_209;
    int                     m_212;
    QTabWidget *            m_216;
    QList<DMSStatPalettedlg> m_220;
    QList<DMSStatResultdlg> m_252;
    QList<DMSGraphicWidget> m_284;
    int                     m_316;
    bool                    m_320;
    int                     m_324;
    signed char             m_328;
    bool                    m_329;    // only written
    ComputeFunction *       m_332;
    NMSaveFileDialog *      m_336;
    int                     m_340;    // not seen in use
    QPopupMenu *            m_344;
    QPopupMenu *            m_348;
    int                     m_352;    // not seen in use
};

#endif
