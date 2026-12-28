#include "msmessage.h"
#include <qpe/qpeapplication.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qfont.h>
#include <qpen.h>
#include <qtimer.h>
#include <iostream>

MSMessage::MSMessage(QWidget *parent, const char *name)
    : QLabel(parent, name), m_iWidth(-1), m_iHeight(-1)
{
    initUI();
    m_strText = "";
}

MSMessage::MSMessage(QString text, QWidget *parent, const char *name)
    : QLabel(parent, name), m_iWidth(-1), m_iHeight(-1)
{
    initUI();
    m_strText = text;
}

QPixmap *MSMessage::getLocalImg(QString name)
{
    return new QPixmap((QPEApplication::qpeDir() += "pics/np1000.bak/mathsyn/") + name + ".png");
}

void MSMessage::drawContents(QPainter *p)
{
    if (!p)
        return;
    QSize sz(m_iWidth, m_iHeight);
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(0, 0, pm);
    }
    if (m_pBackground) {
        QImage img;
        img = *m_pBackground;
        img = img.smoothScale(sz.width() + 4, sz.height() + 4);
        p->setRasterOp(OrROP);
        p->drawImage(2, 2, img);
    }
    if ("" == m_strCaption && "" != m_strText) {
        int iw = m_pBackground->width();
        int ih = m_pBackground->height();
        int x = (iw - (int)m_strText.length() * 16) / 2;
        x = QMAX(x, 2);
        int y = (ih - 16) / 2;
        p->setPen(QPen(white, 2));
        p->setFont(QFont("times", 16, QFont::Bold));
        p->drawText(x, y, iw - x * 2, ih - y * 2, AlignVCenter, m_strText);
    } else if ("" != m_strCaption && "" != m_strText) {
        p->setPen(QPen(white, 2));
        p->setFont(QFont("times", 16, QFont::Bold));
        int w = sz.width();
        int h = sz.height();
        int x = (w - (int)m_strCaption.length() * 16) / 2;
        p->drawText(x, 5, w - x * 2, 26, AlignVCenter, m_strCaption);
        p->drawText((w - (int)m_strText.length() * 16) / 2, h * 2 / 3, m_strText);
    }
}

MSMessage::~MSMessage()
{
    if (m_pBackground) {
        delete m_pBackground;
        m_pBackground = 0;
    }
}

void MSMessage::initUI()
{
    m_iResult = 0;
    m_bInLoop = false;
    m_strCaption = "";
    setMargin(0);
    setLineWidth(0);
    setMidLineWidth(0);
    setFrameStyle(0);
    setFrameStyle(QFrame::Box | QFrame::Plain);
    m_pBackground = getLocalImg("msgdlg_bg0");
    setBaseSize(m_pBackground->width(), m_pBackground->height());
    int w = m_pBackground->width();
    int h = m_pBackground->height();
    m_iHeight = h;
    m_iWidth = w;
    QLabel::resize(w, h);
}

void MSMessage::resize(int w, int h)
{
    m_iWidth = w;
    m_iHeight = h;
    QLabel::resize(w, h);
}

void MSMessage::setShowTime(int sec)
{
    QTimer::singleShot(sec * 1000, this, SLOT(accept()));
}

void MSMessage::done(int result)
{
    hide();
    m_iResult = result;
    if (m_bInLoop)
        qApp->exit_loop();
}

int MSMessage::exec()
{
    show();
    m_bInLoop = true;
    qApp->enter_loop();
    return m_iResult;
}

void MSMessage::accept()
{
    done(0);
}

void MSMessage::reject()
{
    done(1);
}
