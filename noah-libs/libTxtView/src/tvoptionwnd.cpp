// TVOptionWnd (see tvoptionwnd.h): vendor object 6.

#include "tvoptionwnd.h"
#include "tvfontsetwdt.h"
#include "tvpublic.h"
#include <qlayout.h>
#include <qhbox.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

void TVOptionWnd::procCancelClicked()
{
    reject();
}

void TVOptionWnd::procOkClicked()
{
    m_fontSet->saveConfig();
    accept();
}

TVOptionWnd::~TVOptionWnd()
{
}

void TVOptionWnd::initUI()
{
    setCaption(tr("Option"));
    setGeometry(0, 0, 320, 214);
    QVBoxLayout *vbox = new QVBoxLayout(this, 0, -1, 0);
    QHBox *buttons = new QHBox(this, 0, 0, TRUE);
    buttons->setFixedHeight(20);
    // Vendor: the status-bar picture is loaded and never used.
    QPixmap bar = tvLoadPixmap(QString("STATUS_BAR"));
    QPushButton *ok = new QPushButton(tr("Ok"), buttons, 0);
    QPushButton *cancel = new QPushButton(tr("Cancel"), buttons, 0);
    ok->setFixedSize(60, 20);
    cancel->setFixedSize(60, 20);
    connect(ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(cancel, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
    QTabWidget *tab = new QTabWidget(this, 0);
    m_fontSet = new TVFontSetWdt(tab, 0);
    tab->addTab(m_fontSet, tr("Font-Background"));
    vbox->addWidget(tab, 0, 0);
    vbox->addWidget(buttons, 0, 0);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
}

TVOptionWnd::TVOptionWnd(QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, 0, FALSE)
{
    initUI();
}

int TVOptionWnd::showWindow(QWidget *parent)
{
    TVOptionWnd w(parent, "libTxtView_optionwnd");
    return w.exec(TRUE);
}
