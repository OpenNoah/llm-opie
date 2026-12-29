#ifndef DMSMOVEDLG_H
#define DMSMOVEDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <iostream>     // vendor: not used
#include "nmqdialog.h"
#include <qstring.h>

class DMSLineEdit;
class QCheckBox;
class QLabel;
class QPushButton;
class QWidget;

class DMSMoveDlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSMoveDlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSMoveDlg();
    void initUI();

public slots:
    void enterBtnClicked();
    void SetMoveArg();

public:
    QLabel *                m_212;
    DMSLineEdit *           m_216;
    QLabel *                m_220;
    DMSLineEdit *           m_224;
    QCheckBox *             m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
    QString                 m_244;
    QString                 m_248;
    int                     m_252;    // not seen in use
    double                  m_256;
    double                  m_264;
};

#endif
