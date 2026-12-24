#ifndef DMSLINEARDIALOG_H
#define DMSLINEARDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qlist.h>
#include <qstring.h>

class QComboBox;
class QLineEdit;
class QListBox;
class QWidget;

class DMSLinearDialog : public NMQDialog
{
    Q_OBJECT
public:
    DMSLinearDialog(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSLinearDialog();
    QString getExpression();
    void initUI();
    void clearConff();
    void displayMessageBox();
    void postKeyEvent(int, int, const QString &);

    // inline in the vendor's header, name ours
    QList<DMSCoffList> coffs() { return m_248; }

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
    QLineEdit *             m_232;
    QLineEdit *             m_236;
    QLineEdit *             m_240;
    int                     m_244;    // not seen in use
    QList<DMSCoffList>      m_248;
    DMSCoffList *           m_280;
};

#endif
