/*
 * zjgsdisplay.cpp: ZJGSDisplay (see zjgsdisplay.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include "zjgsglobal.h"
#include "zjgswidget.h"
#include "zjgsdisplay.h"

const char *selectBackgroundPicDisplay[] = {
    "mw_view_bk1.png", "mw_view_bk2.png", "mw_view_bk3.png", "mw_view_bk4.png", "mw_view_bk5.png"
};

ZJGSDisplay::ZJGSDisplay(int background, bool unicode, const QString &eng, const QString &chs, DY_TYPE type,
                         QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    m_type = type;
    m_chs = chs;
    m_eng = eng;
    m_unicode = unicode;
    m_pUp = 0;
    m_pDown = 0;
    m_pUpText = 0;
    m_pDownText = 0;
    QPixmap pixmap(so_qembed_findData(selectBackgroundPicDisplay[background]));
    setBackgroundPixmap(pixmap);
    createSelectWidget();
    createItemWidget();
    setDisplay();
    SetCustomButtons(0);
    showMaximized();
}

ZJGSDisplay::~ZJGSDisplay()
{
    DELETE_PTR(m_pUp)
    DELETE_PTR(m_pDown)
    DELETE_PTR(m_pUpText)
    DELETE_PTR(m_pDownText)
}

void ZJGSDisplay::createSelectWidget()
{
    m_pUp = new ZJGSWidget(this, "m_pUp", WStyle_NormalBorder);
    m_pUp->setGeometry(10, 24, 300, 80);
    m_pUp->drawBackgroundPixmap();
    m_pDown = new ZJGSWidget(this, "m_pDown", WStyle_NormalBorder);
    m_pDown->setGeometry(10, 108, 300, 80);
    m_pDown->drawBackgroundPixmap();
}

void ZJGSDisplay::createItemWidget()
{
    m_pUpText = new QLabel(this);
    m_pUpText->setGeometry(10, 24, 300, 80);
    m_pUpText->setTextFormat(RichText);
    QPalette pal = m_pUpText->palette();
    pal.setColor(QColorGroup::Text, Qt::black);
    m_pUpText->setPalette(pal);
    m_pUpText->setAlignment(AlignLeft | AlignTop);
    m_pUpText->setBackgroundOrigin(ParentOrigin);
    m_pUpText->setBackgroundPixmap(*backgroundPixmap());

    m_pDownText = new QLabel(this);
    m_pDownText->setGeometry(10, 108, 300, 80);
    m_pDownText->setTextFormat(RichText);
    QPalette pal2 = m_pDownText->palette();
    pal2.setColor(QColorGroup::Text, Qt::black);
    m_pDownText->setPalette(pal2);
    m_pDownText->setAlignment(AlignLeft | AlignTop);
    m_pDownText->setBackgroundOrigin(ParentOrigin);
    m_pDownText->setBackgroundPixmap(*backgroundPixmap());
}

void ZJGSDisplay::setDisplay()
{
    switch (m_type) {
    case DY_CHS:
        if (m_unicode)
            m_pUpText->setText(m_chs);
        else
            m_pUpText->setText(QTextCodec::codecForName("gbk")->toUnicode(m_chs.latin1()));
        break;
    case DY_ENG:
        if (m_unicode)
            m_pUpText->setText(m_eng);
        else
            m_pUpText->setText(QTextCodec::codecForName("gbk")->toUnicode(m_eng.latin1()));
        break;
    case DY_BOTH:
        if (m_unicode) {
            m_pUpText->setText(m_eng);
            m_pDownText->setText(m_chs);
        } else {
            m_pUpText->setText(QTextCodec::codecForName("gbk")->toUnicode(m_eng.latin1()));
            m_pDownText->setText(QTextCodec::codecForName("gbk")->toUnicode(m_chs.latin1()));
        }
        break;
    }
}

void ZJGSDisplay::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSDisplay::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyReleaseEvent(e);        // sic (vendor)
}

QString ZJGSDisplay::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return g_ZJGS_Opie_Pic_Path;
}

QString ZJGSDisplay::buttonText(WindowDecorationInterface::Button b, const QString &text)
{
    QString s = "";
    if (b == WindowDecorationInterface::ExtraA)
        s = text;
    return s;
}

void ZJGSDisplay::ButtonClicked(WindowDecorationInterface::Button)
{
}

int ZJGSDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 0;
}
