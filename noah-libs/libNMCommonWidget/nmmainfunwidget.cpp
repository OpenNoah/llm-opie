/*
 * nmmainfunwidget.cpp: NMMainfunWidget. Four items, each an icon, a button
 * picture and a text; a press highlights the item, a release over the same
 * item emits clicked(item).
 */
#include "nmmainfunwidget.h"

#include <qpixmap.h>
#include <qpainter.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include <stdio.h>
#include <string.h>

NMMainfunWidget::~NMMainfunWidget()
{
    for (int i = 0; i < 4; i++) {
        if (m_iconsOn[i]) {
            delete m_iconsOn[i];
            m_iconsOn[i] = 0;
        }
        if (m_icons[i]) {
            delete m_icons[i];
            m_icons[i] = 0;
        }
    }
}

/* Not identical: the operand order of one branch (also in the destructor). */
NMMainfunWidget::NMMainfunWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_itemSize(114, 25), m_origin(43, 5), m_pressed(-1)
{
    setFixedSize(320, 186);
    memset(m_icons, 0, sizeof(m_icons));
    memset(m_iconsOn, 0, sizeof(m_iconsOn));
}

void NMMainfunWidget::mouseReleaseEvent(QMouseEvent *e)
{
    int w = m_itemSize.width();
    int h = m_itemSize.height();
    for (int i = 0; i < 4; i++) {
        int x = m_origin.x();
        int y = i * m_itemSize.height() + m_origin.y();
        if (i)
            y += 2;
        QRect r(x, y, w, h);
        if (i == m_pressed && r.contains(e->pos()))
            emit clicked(i);
    }
    if (m_pressed != -1) {
        int x = m_origin.x();
        int y = m_pressed * m_itemSize.height() + m_origin.y();
        /* Vendor quirk: item 0 is repainted 2 pixels taller instead of
           2 pixels lower. */
        if (m_pressed != 0)
            y += 2;
        else
            h += 2;
        m_pressed = -1;
        repaint(x, y, w, h);
    }
}

void NMMainfunWidget::mousePressEvent(QMouseEvent *e)
{
    for (int i = 0; i < 4; i++) {
        int x = m_origin.x();
        int w = m_itemSize.width();
        int h = m_itemSize.height();
        int y = i * h + m_origin.y();
        if (i)
            y += 2;
        QRect r(x, y, w, h);
        if (m_pressed != i && r.contains(e->pos())) {
            /* Vendor quirk: the old item's rectangle lacks the 2-pixel
               offset of items 1-3. */
            if (m_pressed != -1)
                repaint(QRect(x, m_pressed * m_itemSize.height() + m_origin.y(), w, h));
            m_pressed = i;
            repaint(r);
            return;
        }
    }
}

void NMMainfunWidget::drawBackground(QPainter &p)
{
    for (int i = 0; i < 4; i++) {
        int x = m_origin.x();
        int y = i * m_itemSize.height() + m_origin.y();
        if (i)
            y += 2;
        /* Vendor quirk: m_iconsOn is checked but m_icons is drawn. */
        if (!m_iconsOn[i] || m_iconsOn[i]->isNull())
            puts("icon is null");
        else
            p.drawPixmap(x, y + 3, *m_icons[i]);
        if (i == m_pressed)
            p.drawPixmap(x + 24, y,
                         QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        else
            p.drawPixmap(x + 24, y,
                         QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
        p.drawText(x + 24, y, m_itemSize.width() - 24, 24, AlignCenter, m_texts[i]);
    }
}

void NMMainfunWidget::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap pix(r.size());
    pix.fill(this, r.topLeft());
    QPainter p(&pix, this);
    p.translate(-r.x(), -r.y());
    drawBackground(p);
    p.end();
    bitBlt(this, r.x(), r.y(), &pix);
}

void NMMainfunWidget::setFunction(E_MainfunFlag flag, int index, const QString &text,
                                  const char *icon, const char *iconOn)
{
    if (flag == MAINFUN_NONE)
        return;
    m_ids[flag] = index;
    m_texts[flag] = text;
    if (icon)
        m_icons[flag] = new QPixmap(Dict_qembed_findData(icon));
    if (iconOn)
        m_iconsOn[flag] = new QPixmap(Dict_qembed_findData(iconOn));
}

#ifdef NOAH_HOST_RESIZE
/* The background picture stretches; the items keep their size, with the
   centre of the block where it falls in the stretched picture. */
class NMMainfunStretch : public QObject
{
public:
    NMMainfunStretch(QWidget *w) : QObject(w, "stretch"), s(w, QSize(320, 186)) {}
    NoahStretch s;
};

void NMMainfunWidget::resizeEvent(QResizeEvent *)
{
    NMMainfunStretch *s = (NMMainfunStretch *)child("stretch");
    if (!s) {
        if (width() == 320 && height() == 186)
            return;     /* the app may not have set the picture yet */
        s = new NMMainfunStretch(this);
    }
    s->s.apply();
    m_origin = QPoint(100 * width() / 320 - 57, 56 * height() / 186 - 51);
}
#endif
