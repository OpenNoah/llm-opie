/*
 * hintwnd.cpp: hintWnd, a picture and a text that go away after a time.
 */
#include <qpe/qpeapplication.h>
#include <qpainter.h>
#include <string.h>
#include "hintwnd.h"

hintWnd::hintWnd(QWidget *, const QString &text, int time, const QString &background, const QString &icon)
    : QLabel(0, 0, WStyle_Tool | WType_Popup), m_text(text), m_time(time)
{
    m_path = QPEApplication::qpeDir() + "pics/np1000/vainteract/skin1/";
    QString file = m_path;
    file += icon;
    m_icon = QImage(file);
    m_stay = FALSE;
    /* vendor: more than 63 characters are written past the end; not used */
#ifdef __mips__
    strcpy(m_name, text.latin1());
#else
    m_name[0] = 0;
    if (text.latin1())
        strncat(m_name, text.latin1(), sizeof(m_name) - 1);
#endif
    m_unused = 0;
    QPixmap bg;
    file = m_path + background;
    bg.convertFromImage(QImage(file));
    setBackgroundPixmap(bg);
    if (!bg.isNull())
        resize(bg.width(), bg.height());
    else
        resize(150, 80);
    move((320 - width()) / 2, (220 - height()) / 2);
    m_rect.setRect(m_icon.width(), 0, width() - m_icon.width(), height());
}

hintWnd::~hintWnd()
{
}

void hintWnd::exec()
{
    startTimer(m_time);
    show();
    qApp->enter_loop();
}

void hintWnd::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    QFrame::paintEvent(e);
    p.drawImage(5, 5, m_icon);
    p.drawText(m_rect, WordBreak | AlignCenter, m_text);
}

void hintWnd::setText(bool stay, const QString &text)
{
    m_stay = stay;
    m_text = text;
}

void hintWnd::timerEvent(QTimerEvent *)
{
    if (m_stay)
        repaint();
    else {
        killTimers();
        hide();
        if (this == qApp->mainWidget())
            qApp->quit();
        qApp->exit_loop();
    }
}
