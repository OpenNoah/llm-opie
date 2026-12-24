// A picture of the data file. Reconstructed from the vendor's binary.
#include <iostream>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qscrollview.h>
#include <qvbox.h>
#include "formpictureview.h"
#include "driver.h"

NK2FormPictureView::NK2FormPictureView(NK2Driver *driver, NK2Dir *dir, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    NOAH_VIEW_SCALED(this)
    m_driver = driver;
    m_dir = dir;
    setCaption(tr("公式学习"));
    clearWFlags(WStyle_Minimize);
    qApp->installEventFilter(this);
    SetCustomButtons(0);
    qt_vendor_reserved = true;
    initUI();
}

NK2FormPictureView::~NK2FormPictureView()
{
}

void NK2FormPictureView::initUI()
{
    QPixmap pixmap(*m_driver->getHuaXiePixmap());
    int width = pixmap.width();
    int height = pixmap.height();
    m_scroll = new QScrollView(this);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    QVBox *box = new QVBox(m_scroll->viewport());
    m_scroll->addChild(box);
    box->setMinimumSize(width, height < 212 ? 212 : height);
    m_label = new QLabel(box);
    m_label->setPixmap(pixmap);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_scroll);
}

bool NK2FormPictureView::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *key = (QKeyEvent *)e;
        if (key->key() == Key_Up) {
            m_scroll->scrollBy(0, -12);
            return true;
        } else if (key->key() == Key_Down) {
            m_scroll->scrollBy(0, 12);
            return true;
        } else if (key->key() == Key_Prior) {
            m_scroll->scrollBy(0, -200);
            return true;
        } else if (key->key() == Key_Next) {
            m_scroll->scrollBy(0, 200);
            return true;
        }
    }
    return QObject::eventFilter(o, e);
}
