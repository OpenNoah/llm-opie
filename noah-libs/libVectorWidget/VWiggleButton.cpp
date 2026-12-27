#include "VWiggleButton.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <qtimer.h>

class VWiggleButtonPrivate
{
public:
    VWiggleButtonPrivate() : phase(0), timer(0) {}

    int phase;          // 0: left, 1 and 3: middle, 2: right
    QTimer *timer;
};

void VWiggleButton::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap buf(r.size());
    if (parentWidget())
        buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
    else
        buf.fill(Qt::white);
    QPainter p(&buf);
    p.translate(-r.x(), -r.y());
    QPixmap *pix;
    if (m_pressed)
        pix = m_pressedPix;
    else if (d->phase % 2 == 1)
        pix = m_middlePix;
    else if (d->phase == 2)
        pix = m_rightPix;
    else
        pix = m_leftPix;
    if (pix)
        p.drawPixmap((width() - pix->width()) / 2, (height() - pix->height()) / 2, *pix);
    p.end();
    bitBlt(this, r.x(), r.y(), &buf);
}

VWiggleButton::VWiggleButton(QString middle, QString left, QString right, QString pressed,
                             QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_pressed(false), m_middlePix(0), m_leftPix(0),
      m_rightPix(0), m_pressedPix(0), d(0)
{
    m_middlePix = new QPixmap(middle);
    m_leftPix = new QPixmap(left);
    m_rightPix = new QPixmap(right);
    m_pressedPix = new QPixmap(pressed);
    setBackgroundMode(NoBackground);
    setFixedSize(m_middlePix->width(), m_middlePix->height());
    d = new VWiggleButtonPrivate;
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(wiggle()));
    d->phase = 1;
    d->timer->start(400);
}

// vendor: d is not deleted
VWiggleButton::~VWiggleButton()
{
    if (m_middlePix) {
        delete m_middlePix;
        m_middlePix = 0;
    }
    if (m_leftPix) {
        delete m_leftPix;
        m_leftPix = 0;
    }
    if (m_rightPix) {
        delete m_rightPix;
        m_rightPix = 0;
    }
    if (m_pressedPix) {
        delete m_pressedPix;
        m_pressedPix = 0;
    }
}

void VWiggleButton::mousePressEvent(QMouseEvent *)
{
    d->timer->stop();
    m_pressed = true;
    update();
}

void VWiggleButton::mouseReleaseEvent(QMouseEvent *)
{
    emit clicked();
    m_pressed = false;
    update();
    d->timer->start(400);
}

void VWiggleButton::wiggle()
{
    d->phase = (d->phase + 1) % 4;
    // vendor: skips the phases 1 and 3, so the middle picture shows only at the start
    if (d->phase == 1)
        d->phase = 2;
    else if (d->phase == 3)
        d->phase = 0;
    update();
}
