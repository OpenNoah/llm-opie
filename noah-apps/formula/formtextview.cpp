// A text of the data file. Reconstructed from the vendor's binary.
#include <iostream>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qapplication.h>
#include <qlayout.h>
#include <qtextbrowser.h>
#include "formtextview.h"
#include "driver.h"

NK2FormTextView::NK2FormTextView(NK2Driver *driver, NK2Dir *dir, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    NOAH_VIEW_SCALED(this)
    m_driver = driver;
    m_dir = dir;
    setCaption(tr("公式学习"));
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(0);
    qt_vendor_reserved = true;
    initUI();
}

NK2FormTextView::~NK2FormTextView()
{
    delete m_browser;
    m_browser = 0;
}

void NK2FormTextView::initUI()
{
    m_browser = new QTextBrowser(this);
    m_browser->setText(tr(m_driver->getTextString()->latin1()));
    m_browser->showMaximized();
    QPalette pal(m_browser->palette());         // not used
    pal.setColor(QColorGroup::Highlight, m_browser->colorGroup().base());
    pal.setColor(QColorGroup::HighlightedText, m_browser->colorGroup().text());
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_browser);
}
