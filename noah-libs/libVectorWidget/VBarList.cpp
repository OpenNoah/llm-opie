#include "VBarList.h"

#include <qpainter.h>
#include <qtimer.h>

#define PICS "/opt/QtPalmtop/pics/np1000/pocketlistening/"

static const char levelPics[12][50] = {
    "pl_small_d_minus.png", "pl_small_d.png", "pl_small_d_plus.png",
    "pl_small_c_minus.png", "pl_small_c.png", "pl_small_c_plus.png",
    "pl_small_b_minus.png", "pl_small_b.png", "pl_small_b_plus.png",
    "pl_small_a_minus.png", "pl_small_a.png", "pl_small_a_plus.png",
};

static const char trendPics[3][50] = {
    "pl_deco_uparrow.png", "pl_deco_rightarrow.png", "pl_deco_downarrow.png",
};

class VBarListPrivate
{
    public:
    VBarListPrivate() : pix(0) {}
    ~VBarListPrivate()
    {
        if (pix) {
            delete pix;
            pix = 0;
        }
    }

    QPixmap *pix;       // the visible lines, one more above and below
    QTimer *timer;
    int step;           // 0..6 while scrolling
    bool newPix;        // throw pix away
    bool up;
    bool dirty;         // paint pix again
    bool reserved;      // RE: only set
    int pressed;        // line under the pen, -1: none
    int helpPressed;    // the same for its help button
};

void VBarList::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    if (!d->timer->isActive()) {
        if (!d->pix)
            d->pix = new QPixmap(QSize(r.width(), r.height() * 2 + 84));
        if (d->newPix) {
            if (d->pix)
                delete d->pix;
            d->pix = 0;
            d->newPix = false;
            return;
        }
        if (d->dirty) {
            if (m_count == 0) {
                d->pix->fill(Qt::white);
                bitBlt(this, r.x(), r.y() - 42, d->pix);
                return;
            }
            d->pix->fill(Qt::white);
            QPainter p(d->pix);
            p.translate(-r.x(), -r.y());
            int y = 0;
            for (int i = 0; i < m_visible + 2; i++, y = i * 42) {
                int n = m_first + i - 1;
                if (n >= m_count)
                    break;
                int x = 0;
                int dy = 0;
                if (d->pressed >= 0 && d->pressed == i - 1) {
                    x = 3;
                    dy = 3;
                }
                if (n >= 0) {
                    if (d->helpPressed != -1 && m_items.at(n)->m_type == VBarListItem::Help) {
                        x = 0;
                        p.drawPixmap(x, y, *m_itemBg);
                    } else {
                        y += dy;
                        p.drawPixmap(x, y, *m_itemBg);
                    }
                    if (n < m_count) {
                        p.fillRect(x + 8, y + 5, 201, 24, QBrush(m_items.at(n)->color()));
                        if (m_items.at(n)->m_ratio != 0)
                            p.fillRect(x + 8, y + 5, (int)(m_items.at(n)->m_ratio * 201), 24, QBrush(m_items.at(n)->barColor()));
                        QRect box(x + 36, y + 8, 164, 18);
                        QString text = m_items.at(n)->m_text;
                        {
                            int bw = box.width();
                            QFontMetrics fm(font());
                            int w = fm.width(text + "...");
                            // a long text shows its end
                            if (w > bw - 15)
                                text = "..." + text.right(text.length() * (bw - 15) / w);
                        }
                        p.drawText(box, AlignLeft, text);
                        if (m_icons) {
                            int icon = m_items.at(n)->m_icon;
                            if (icon >= 0 && icon < m_icons->count())
                                p.drawPixmap(x + 10, y + 7, *m_icons->at(icon));
                        }
                        if (m_items.at(n)->m_type == VBarListItem::Help) {
                            p.drawPixmap(x + 184, y + 8, QPixmap(QString(PICS "pl_listitem_deco_helpbg.png")));
                            p.drawPixmap(x + 192, y + 11, QPixmap(QString(n == m_first + d->helpPressed
                                    ? PICS "pl_listitem_iconhelp_on.png" : PICS "pl_listitem_iconhelp.png")));
                        } else if (m_items.at(n)->m_type == VBarListItem::Level) {
                            p.drawPixmap(x + 163, y + 7, QPixmap(QString(PICS "pl_test_grplevelbg.png")));
                            int trend = m_items.at(n)->m_trend;
                            if (trend >= 0) {
                                uint level = m_items.at(n)->m_level;
                                if (level < 12)
                                    p.drawPixmap(x + 167, y + 10, QPixmap(QString("%1/%2").arg(PICS).arg(levelPics[level])));
                                if (trend >= 1 && trend <= 3)
                                    p.drawPixmap(x + 188, y + 10, QPixmap(QString("%1/%2").arg(PICS).arg(trendPics[trend - 1])));
                            } else {
                                p.drawText(QRect(x + 177, y + 10, 15, 15), AlignCenter, tr("空"));
                            }
                        }
                    }
                } else
                    p.drawPixmap(x, y + dy, *m_itemBg);
            }
            p.end();
            d->dirty = false;
        }
        bitBlt(this, 0, -42, d->pix);
    } else {
        if (d->step < 7) {
            int y = r.y() - 42;
            int dy = (d->step + 1) * 6;
            if (!d->up)
                dy = -dy;
            bitBlt(this, r.x(), y + dy, d->pix);
            d->step++;
        } else {
            d->step = 0;
            d->timer->stop();
            d->dirty = true;
            update();
        }
    }
}

VBarList::VBarList(QList<VBarListItem> &items, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_icons(0), m_count(0), m_first(0), m_visible(4), d(0), m_items(items)
{
    setBackgroundMode(NoBackground);
    d = new VBarListPrivate;
    d->timer = new QTimer(this);
    d->step = 0;
    d->reserved = false;
    d->newPix = false;
    d->dirty = true;
    d->pressed = -1;
    d->helpPressed = -1;
    connect(d->timer, SIGNAL(timeout()), this, SLOT(animate()));
    m_itemBg = new QPixmap(QString(PICS "pl_deco_itembg.png"));
    m_count = items.count();
}

void VBarList::mouseReleaseEvent(QMouseEvent *)
{
    int help = d->helpPressed;
    int pressed = d->pressed;
    d->helpPressed = -1;
    d->pressed = -1;
    if (help != -1 && m_items.at(help + m_first)->m_type == VBarListItem::Help) {
        d->dirty = true;
        update();
        emit helpClicked(help + m_first);
    } else if (pressed != -1) {
        d->dirty = true;
        update();
        emit clicked(pressed + m_first);
    }
}

void VBarList::mousePressEvent(QMouseEvent *e)
{
    d->helpPressed = -1;
    d->pressed = -1;
    int y = 0;
    for (int i = 0; i < m_visible; i++, y = i * 42) {
        if (m_count <= m_first + i)
            break;
        QRect help(184, y + 8, 26, 21);
        QRect line(0, y, 216, 35);
        if (help.contains(e->pos()))
            d->helpPressed = i;
        if (line.contains(e->pos())) {
            d->pressed = i;
            break;
        }
    }
    d->dirty = true;
    update();
}

void VBarList::scrollUp()
{
    if (m_first > 0) {
        if (!d->timer->isActive()) {
            m_first--;
            d->up = true;
            d->step = 0;
            d->timer->start(28);
        }
    }
}

void VBarList::scrollDown()
{
    if (m_first + m_visible < m_count) {
        if (!d->timer->isActive()) {
            m_first++;
            d->up = false;
            d->step = 0;
            d->timer->start(28);
        }
    }
}

VBarList::~VBarList()
{
    if (m_itemBg) {
        delete m_itemBg;
        m_itemBg = 0;
    }
    if (d) {
        delete d;
        d = 0;
    }
}

bool VBarList::event(QEvent *e)
{
    if (e->type() == QEvent::Hide) {
        d->newPix = true;
        d->dirty = true;
    }
    return QWidget::event(e);
}

void VBarList::refresh()
{
    m_count = m_items.count();
    m_first = 0;
    d->dirty = true;
    update();
}

void VBarList::animate()
{
    update();
}

void VBarList::setIconList(QList<QPixmap> *icons)
{
    if (m_icons)
        delete m_icons;
    m_icons = icons;
}
