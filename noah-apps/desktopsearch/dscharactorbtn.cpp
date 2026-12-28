// desktopsearch (np1501): a flat button, a blue underlined text or a black one. np1501/notes/60-system-programs.md
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include "dscharactorbtn.h"

DSCharactorBtn::DSCharactorBtn(t_dsBtnStyle style, const QString &text, QWidget *parent, const char *name)
    : QPushButton(text, parent, name)
{
    setFocusPolicy(NoFocus);
    m_style = style;
}

DSCharactorBtn::~DSCharactorBtn()
{
}

void DSCharactorBtn::setStyle(t_dsBtnStyle style)
{
    if (m_style != style) {
        m_style = style;
        update();
    }
}

void DSCharactorBtn::drawButton(QPainter *p)
{
    int w = width();
    int h = height();
    QString s = text();
    QFontMetrics fm(font());
    fm.height();                        // RE: the vendor does not use the height
    int tw = fm.width(s);
    QPixmap pix(w, h);
    pix.fill(parentWidget(), x(), y());
    p->drawPixmap(0, 0, pix);
    int space = w - tw;
    int left;
    if (space < 0)
        left = 0;
    else
        left = space / 2;
    if (m_style == DS_BTN_LINK) {
        p->setPen(blue);
        int from, len;
        if (space < 8) {
            from = 0;
            len = w;
        } else {
            from = space / 2 - 3;
            len = tw + 6;
        }
        p->drawLine(from, h - 1, len + from, h - 1);
    } else
        p->setPen(black);
    if (!isEnabled()) {
        p->setPen(gray);
        p->drawText(left, h - 2, s);
    } else if (isDown())
        p->drawText(left, h, s);
    else
        p->drawText(left, h - 2, s);
}
