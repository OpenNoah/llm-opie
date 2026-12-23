// Dialog: a help text.

#include <qlayout.h>
#include <qtextview.h>

#include "dmsstathelpdlg.h"
#include "nmqdialog.h"

DMSStatHelpdlg::~DMSStatHelpdlg()
{
    if (m_212)
        delete m_212;
    if (m_216)
        delete m_216;
}

void DMSStatHelpdlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("帮助"));
    setFont(QFont("times", 14, 50));
    m_212 = new QGridLayout(this, 1, 1, 0, 0, "MainLayout");
    m_216 = new QTextView(this);
    m_216->setTextFormat(RichText);
    m_212->addWidget(m_216, 0, 0);
}

DMSStatHelpdlg::DMSStatHelpdlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    initUI();
}
