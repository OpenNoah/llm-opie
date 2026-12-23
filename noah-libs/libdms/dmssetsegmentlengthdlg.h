#ifndef DMSSETSEGMENTLENGTHDLG_H
#define DMSSETSEGMENTLENGTHDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qstring.h>

class QKeyEvent;
class QLabel;
class QLineEdit;
class QPushButton;
class QWidget;

class DMSSetSegmentLengthDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSSetSegmentLengthDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSSetSegmentLengthDlg();
    virtual void keyPressEvent(QKeyEvent *);
    void initUI();
    void setLineEditDefault(double);
    void setDispInfoLabel(QString &);

public slots:
    void enterBtnClicked();

public:
    QLabel *                m_212;
    QLineEdit *             m_216;
    QPushButton *           m_220;
    QPushButton *           m_224;
    int                     m_228;    // not seen in use
    double                  m_232;
    int                     m_240;
    int                     m_244;    // not seen in use
};

#endif
