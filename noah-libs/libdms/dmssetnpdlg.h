#ifndef DMSSETNPDLG_H
#define DMSSETNPDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmsnames.h"
#include "nmqdialog.h"
#include <qlineedit.h>
#include <qstring.h>

class QPushButton;
class QWidget;

class DMSSetNPDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetNPDlg(QWidget *parent = 0);
    virtual ~DMSSetNPDlg();
    void iniUI();
    // inline in the vendor's header, name ours
    void setNumberText(QString str) { m_212->setText(str); }

public slots:
    void setNPLineNum();
    void setParameterNum();
    QString getNum() { return m_212->text(); }
    void setNum(QString value) { m_212->setText(value); }
    void setRootFlag(bool value) { m_224 = value; }
    void enterBtnClicked();

public:
    QLineEdit *             m_212;
    QPushButton *           m_216;
    int                     m_220;    // not seen in use
    bool                    m_224;
};

#endif
