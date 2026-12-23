#ifndef DMSSTATHELPDLG_H
#define DMSSTATHELPDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QGridLayout;
class QTextView;
class QWidget;

class DMSStatHelpdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatHelpdlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatHelpdlg();
    void initUI();

public:
    QGridLayout *           m_212;
    QTextView *             m_216;
};

#endif
