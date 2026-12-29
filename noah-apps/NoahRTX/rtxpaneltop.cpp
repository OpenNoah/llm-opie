#include "nk2pub.h"
#include "rtxpaneltop.h"

#include "noahrtx.h"

RTXPanelTop::RTXPanelTop(QString &text, QWidget *parent, const char *name)
    : NK2StyleButton(text, parent, name)
{
    m_title = text;
    setFocusPolicy(NoFocus);
    setNormalImage(rtxLoadImage("button3"));
    setClickImage(rtxLoadImage("button3_clk"));
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(flicker()));
    m_step = -1;
    setColor(Qt::white);
}

RTXPanelTop::~RTXPanelTop()
{
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
}

bool RTXPanelTop::isFlicking()
{
    return m_step != -1;
}

void RTXPanelTop::startFlicker()
{
    if (!m_timer->isActive())
        m_timer->start(400);
}

void RTXPanelTop::stopFlicker()
{
    m_timer->stop();
    m_step = -1;
    setText(m_title);
    repaint(FALSE);
}

void RTXPanelTop::flicker()
{
    if (++m_step == 2)
        m_step = 0;
    if (m_step == 0) {
        setText(m_title);
    } else {
        QString s;
        setText(s);
    }
    repaint(FALSE);
}
