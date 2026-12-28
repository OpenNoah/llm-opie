// AskHelp (see askhelp.h).

#include "askhelp.h"
#include <qlayout.h>
#include <qtextbrowser.h>
#include <qpe/qpeapplication.h>

AskHelp::AskHelp(QWidget *parent, char *name)
    : NMQDialog(parent, name, TRUE, 0, false)
{
    clearWFlags(WStyle_Minimize);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Background, colorGroup().background());
    m_browser = new QTextBrowser(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_browser);
    m_browser->setPalette(pal);
    QString unused = QPEApplication::qpeDir() + "pics/np1000/noahask";
}

AskHelp::~AskHelp()
{
    if (m_browser) {
        delete m_browser;
        m_browser = 0;
    }
}

void AskHelp::setText(const QString &text)
{
    m_browser->setText(text);
}

void AskHelp::help(const QString &text, const QString &title, QWidget *parent, char *name)
{
    AskHelp *w = new AskHelp(parent, name);
    w->setCaption(tr("help-") + title);
    w->setText(text);
    w->showMaximized();
    w->exec(false);
    delete w;
}
