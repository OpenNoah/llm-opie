#ifndef DMSSTATTABLESETDLG_H
#define DMSSTATTABLESETDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qlist.h>
#include <qstring.h>

class DMSStatSpinBox;
class QCloseEvent;
class QLineEdit;
class QSpinBox;
class QWidget;

class DMSStatTablesetdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatTablesetdlg(QList<tag_tableList>, QList<tag_RowInfo>, QWidget *parent = 0);
    virtual ~DMSStatTablesetdlg();
    virtual void closeEvent(QCloseEvent *);
    void initUI();
    void initData();
    void UpdateColTitle(int);
    void UpdateRowTitle(int);
    QList<tag_tableList> getTableInfo();
    QList<tag_RowInfo> getRowInfo();
    int getNumRows();
    int getNumCols();

private slots:
    void rowCountChange(int);
    void colCountChannge(int);
    void currentColChange(int);
    void currentRowChange(int);
    void ColTitleChanged(const QString &);
    void RowTitleChanged(const QString &);
    void clickedOK();
    void clickedNO();

public:
    QSpinBox *              m_212;
    QLineEdit *             m_216;
    QSpinBox *              m_220;
    QLineEdit *             m_224;
    DMSStatSpinBox *        m_228;
    DMSStatSpinBox *        m_232;
    int                     m_236;
    int                     m_240;
    QList<tag_tableList>    m_244;
    QList<tag_RowInfo>      m_276;
};

#endif
