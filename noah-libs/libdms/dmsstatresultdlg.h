#ifndef DMSSTATRESULTDLG_H
#define DMSSTATRESULTDLG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "dmstypes.h"
#include "nmqdialog.h"
#include <qstring.h>

class QGridLayout;
class QTextBrowser;
class QWidget;

class DMSStatResultdlg : public NMQDialog
{
    Q_OBJECT
public:
    DMSStatResultdlg(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSStatResultdlg();
    void initUI();
    void showResult(int, QString);

public:
    QGridLayout *           m_212;
    QTextBrowser *          m_216;
    tag_StatShow            m_220;
};

#endif
