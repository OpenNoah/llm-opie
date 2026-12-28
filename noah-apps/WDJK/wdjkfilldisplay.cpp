#include <qpixmap.h>
#include <qtextcodec.h>
#include "wdjkfilldisplay.h"
#include "wdjkglobal.h"

WDJKFillDisplay::WDJKFillDisplay(const QString &english, const QString &chinese, DY_TYPE type, QWidget *parent,
                                 const char *name)
    : NMQDialog(parent, name, TRUE)
{
    setCaption(QTextCodec::codecForName("gbk")->toUnicode("句子填空"));
    qt_vendor_reserved = TRUE;
    setBackgroundPixmap(QPixmap(DATAPATH + "/pics/np1000/wdjk/" + "bg_1.png"));
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(1);
    m_type = type;
    m_chinese = chinese;
    m_english = english;
    m_pFirst = 0;
    m_pSecond = 0;
    m_all = 0;
    m_right = 0;
    m_unused = 0;
    createItemWidget();
    setDisplay();
    showMaximized();
}

WDJKFillDisplay::~WDJKFillDisplay()
{
    if (m_pFirst)
        delete m_pFirst;
    if (m_pSecond)
        delete m_pSecond;
}

void WDJKFillDisplay::setAllAndRight(int all, int right)
{
    m_all = all;
    m_right = right;
}

void WDJKFillDisplay::createItemWidget()
{
    m_pFirst = new QLabel(this);
    m_pFirst->setGeometry(10, 8, 300, 100);
    m_pFirst->setTextFormat(RichText);
    QPalette firstPal(m_pFirst->palette());
    firstPal.setColor(QColorGroup::Text, Qt::black);
    m_pFirst->setPalette(firstPal);
    m_pFirst->setAlignment(AlignLeft | AlignTop);
    m_pFirst->setBackgroundOrigin(ParentOrigin);
    m_pFirst->setBackgroundPixmap(*backgroundPixmap());

    m_pSecond = new QLabel(this);
    m_pSecond->setGeometry(10, 112, 300, 80);
    m_pSecond->setTextFormat(RichText);
    QPalette secondPal(m_pSecond->palette());
    secondPal.setColor(QColorGroup::Text, Qt::black);
    m_pSecond->setPalette(secondPal);
    m_pSecond->setAlignment(AlignLeft | AlignTop);
    m_pSecond->setBackgroundOrigin(ParentOrigin);
    m_pSecond->setBackgroundPixmap(*backgroundPixmap());
}

void WDJKFillDisplay::setDisplay()
{
    switch (m_type) {
    case DY_CHINESE:
        m_pFirst->setText(m_chinese);
        break;
    case DY_ENGLISH:
        m_pFirst->setText(m_english);
        break;
    case DY_BOTH:
        m_pFirst->setText(QTextCodec::codecForName("gbk")->toUnicode(m_english.latin1()));
        m_pSecond->setText(QTextCodec::codecForName("gbk")->toUnicode(m_chinese.latin1()));
        break;
    default:
        break;
    }
}

void WDJKFillDisplay::paintEvent(QPaintEvent *e)
{
#ifndef NOAH_HOST_PORT
    setFixedSize(320, 222);
#endif
    QWidget::paintEvent(e);
}

void WDJKFillDisplay::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter || e->key() == Key_Return)
        return;
    else if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void WDJKFillDisplay::closeEvent(QCloseEvent *e)
{
    emit displayClose();
    close();
    QDialog::closeEvent(e);
}

// The pictures were once built in; now the name is that of a file.
QString qembed_findData(const char *name)
{
    return QString(name);
}
