#ifndef DMSINEQUALDIALOG_H
#define DMSINEQUALDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qlist.h>
#include <qstring.h>

class QComboBox;
class QLineEdit;
class QListBox;
class QWidget;

class DMSInequalDialog : public NMQDialog
{
    Q_OBJECT
public:
    DMSInequalDialog(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSInequalDialog();
    QString getExpression();
    void initUI();
    void clearConff();
    void displayMessageBox();
    void postKeyEvent(int, int, const QString &);
    void EnterBtnClicked();
    QList<DMSCoffList> inequalities() { return m_232; }

private slots:
    void clickedAddBt();
    void clickedDelBt();
    void clickedOKBt();
    void clickedsignal();

public:
    QListBox *              m_212;
    QLineEdit *             m_216;
    QLineEdit *             m_220;
    QLineEdit *             m_224;
    QComboBox *             m_228;
    QList<DMSCoffList>      m_232;
    int                     m_264;
};

#endif
