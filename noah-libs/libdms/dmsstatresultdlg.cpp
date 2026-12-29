// Dialog: the result of a computation as text.

#include <qlayout.h>
#include <qregexp.h>
#include <qtextbrowser.h>

#include "dmsstatresultdlg.h"
#include "nmqdialog.h"

DMSStatResultdlg::DMSStatResultdlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    initUI();
}

DMSStatResultdlg::~DMSStatResultdlg()
{
    if (m_212)
        delete m_212;
    if (m_216)
        delete m_216;
}

void DMSStatResultdlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("统计结果"));
    setFont(QFont("times", 14, 50));
    m_212 = new QGridLayout(this, 1, 1, 0, 0, "MainLayout");
    m_216 = new QTextBrowser(this);
    m_212->addWidget(m_216, 0, 0);
}

void DMSStatResultdlg::showResult(int n, QString str)
{
    m_220.m_36 = n;
    m_220.m_40 = str;
    str = str.replace(QRegExp(","), " , ");
    m_216->setText(tr(str.latin1()), QString::null);
}
