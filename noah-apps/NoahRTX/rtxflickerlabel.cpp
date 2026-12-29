#include "nk2pub.h"
#include "rtxflickerlabel.h"

#include <qpainter.h>

RTXFlickerLabel::RTXFlickerLabel(QImage &img, QWidget *parent, const char *name)
    : QWidget(parent, name),
      m_image(img)
{
    setFixedSize(m_image.width(), m_image.height());
    setFocusPolicy(NoFocus);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(flicker()));
    m_step = -1;
    setBackgroundMode(NoBackground);
}

RTXFlickerLabel::~RTXFlickerLabel()
{
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
}

bool RTXFlickerLabel::isFlicking()
{
    return m_step != -1;
}

void RTXFlickerLabel::startFlicker()
{
    if (!m_timer->isActive())
        m_timer->start(600);
}

void RTXFlickerLabel::stopFlicker()
{
    m_timer->stop();
    m_step = -1;
    repaint();
}

void RTXFlickerLabel::flicker()
{
    if (++m_step == 2)
        m_step = 0;
    repaint();
}

void RTXFlickerLabel::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    if (!m_background.isNull())
        p.drawPixmap(0, 0, m_background);
    if (m_step != 0)
        p.drawImage(0, 0, m_image);
}

void RTXFlickerLabel::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    if (parentWidget()) {
        m_background.resize(width(), height());
        m_background.fill(parentWidget(), x(), y());
    } else {
        m_background.resize(width(), height());
        m_background.fill(colorGroup().background());
    }
}
