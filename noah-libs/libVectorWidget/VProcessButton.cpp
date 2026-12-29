#include "VProcessButton.h"

#include <qpixmap.h>
#include <qpainter.h>
#include <qtimer.h>

class VProcessButtonPrivate
{
    public:
    VProcessButtonPrivate()
    {}

    int x;              // place of the person
    int y;
    int personSteps;    // width of the person in steps
    int interval;       // ms per step
    int textLen;
    int pos;            // steps done, of
    int total;
    int extra;          // steps left out at a time when accelerated
    bool running;
    bool accel;
    bool blink;
};

void VProcessButton::paintEvent(QPaintEvent *e)
{
    if (rect() == e->rect()) {
        QRect r = e->rect();
        QPixmap buf(r.size());
        if (parentWidget())
            buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
        else
            buf.fill(Qt::white);
        QPainter p(&buf, this);
        p.translate(-r.x(), -r.y());
        p.begin(this);      // vendor: the painter is active already, on buf
        QPixmap water(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_watersink.png"));
        QPixmap person(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_icon_person.png"));
        p.drawPixmap((width() - water.width()) / 2, height() - water.height(), water);
        p.fillRect(5, 3, d->x - 5, height() - d->y * 2, QColor(122, 190, 224));
        if (d->pos + d->personSteps <= d->total)
            p.drawPixmap(d->x, d->y, person);
        p.end();
        bitBlt(this, r.x(), r.y(), &buf);
    } else if (!d->running) {
        QRect r = e->rect();
        QPixmap buf(r.size());
        if (parentWidget())
            buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
        else
            buf.fill(Qt::white);
        QPainter p(&buf, this);
        p.translate(-r.x(), -r.y());
        p.begin(this);
        QPixmap water(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_watersink.png"));
        QPixmap person(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_icon_person.png"));
        p.drawPixmap((width() - water.width()) / 2, height() - water.height(), water);
        if (d->blink) {
            p.fillRect(5, 3, d->x - 5, height() - d->y * 2, QColor(122, 190, 224));
            d->blink = !d->blink;
        }
        p.drawPixmap(d->x, d->y, person);
        p.end();
        bitBlt(this, r.x(), r.y(), &buf);
    } else {
        QPixmap person(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_icon_person.png"));
        if (d->pos < d->total) {
            int w;
            if (d->accel) {
                if (d->pos + d->personSteps < d->total && d->pos + d->personSteps + d->extra < d->total)
                    w = (d->personSteps + d->extra) * 3 + 3;
                else
                    w = (d->total - d->pos) * 3;
            } else {
                if (d->pos + d->personSteps < d->total)
                    w = d->personSteps * 3 + 3;
                else
                    w = 3;
            }
            int x = d->x;
            int y = d->y;
            QRect r(x, y, w, height() - y * 2);
            QPixmap buf(r.size());
            if (parentWidget())
                buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
            else
                buf.fill(Qt::white);
            QPainter p(&buf, this);
            p.translate(-r.x(), -r.y());
            p.begin(this);
            QPoint pt;
            if (d->accel) {
                if (d->pos + d->personSteps < d->total) {
                    if (d->pos + d->personSteps + d->extra < d->total)
                        pt = QPoint(d->x + d->extra * 3 + 3, d->y);
                    else
                        pt = QPoint(d->x + (d->total - d->personSteps - d->pos) * 3, d->y);
                    p.drawPixmap(pt, person);
                }
                if (d->pos + d->extra < d->total) {
                    p.fillRect(d->x, d->y, d->extra * 3 + 3, height() - d->y * 2, QColor(122, 190, 224));
                    d->x += d->extra * 3 + 3;
                    d->pos += d->extra + 1;
                } else {
                    p.fillRect(d->x, d->y, (d->total - d->pos) * 3, height() - d->y * 2, QColor(122, 190, 224));
                    d->x += (d->total - d->pos) * 3;
                    d->pos = d->total;
                }
            } else {
                if (d->pos + d->personSteps < d->total) {
                    pt = QPoint(d->x + 3, d->y);
                    p.drawPixmap(pt, person);
                }
                p.fillRect(d->x, d->y, 3, height() - d->y * 2, QColor(122, 190, 224));
                d->x += 3;
                d->pos++;
            }
            p.end();
            bitBlt(this, r.x(), r.y(), &buf);
        } else {
            d->running = false;
            d->accel = false;
            m_timer->stop();
            QTimer::singleShot(900, this, SLOT(doTimerDelay()));
            return;
        }
    }
    d->accel = false;
}

VProcessButton::VProcessButton(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_timer(0)
{
    QPixmap water(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_watersink.png"));
    QPixmap person(QString("/opt/QtPalmtop/pics/np1000/pocketlistening/pl_test_icon_person.png"));
    setBackgroundMode(NoBackground);
    setFixedSize(water.width(), water.height());
    d = new VProcessButtonPrivate;
    d->y = 3;
    d->x = 5;
    d->interval = 0;
    d->textLen = 0;
    d->pos = 0;
    d->total = 0;
    d->extra = 0;
    d->running = false;
    d->accel = false;
    d->blink = false;
    if (person.width() % 3 == 0)
        d->personSteps = person.width() / 3;
    else
        d->personSteps = person.width() / 3 + 1;
    m_timer = new QTimer(this, "");
    connect(m_timer, SIGNAL(timeout()), this, SLOT(doProcessControl()));
}

void VProcessButton::startTimer(QString text, int msPerChar)
{
    d->total = (width() - 11) / 3;
    convertToAlpha(text);
    // vendor: an empty text gives an interval of 0 and a division by it
#ifndef __mips__
    if (d->total < 1)
        d->total = 1;
#endif
    d->interval = d->textLen * msPerChar / d->total;
#ifndef __mips__
    if (d->interval < 1)
        d->interval = 1;
#endif
    d->extra = msPerChar / d->interval;
    m_timer->start(d->interval);
}

void VProcessButton::convertToAlpha(QString text)
{
    d->textLen = 0;
    text = text.lower();
    for (uint i = 0; i < text.length(); i++) {
        QChar c = text.at(i);   // vendor: every character counts, letter or not
        d->textLen++;
    }
}

void VProcessButton::doProcessControl()
{
    d->running = true;
    update(d->x, d->y, 3, 3);
}

void VProcessButton::refreshProcesser()
{
    d->extra = 0;
    d->running = false;
    d->accel = false;
    d->blink = false;
    d->x = 5;
    d->pos = 0;
    update();
}

VProcessButton::~VProcessButton()
{
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (d)
        delete d;
}

void VProcessButton::stopTimer()
{
    m_timer->stop();
    d->running = false;
}

void VProcessButton::continueTimer()
{
    if (d->pos < d->total) {
        m_timer->start(d->interval);
        d->blink = true;
        d->running = false;
    }
}

void VProcessButton::doTimerDelay()
{
    emit signalTimerStop();
}

void VProcessButton::doAccelProcess()
{
    d->accel = true;
    d->extra = 0;
    d->blink = false;
}
