/*
 * nmcategorylist.cpp: NMCategoryList. The current item (keys, or a pen
 * release over the pressed item) carries the hand picture; Enter or the
 * pen release emits pressed(current).
 */
#include "nmcategorylist.h"
#include "nmcommondefs.h"

#include <qpainter.h>

void NMCategoryList::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        if (m_current != -1)
            emit pressed(m_current);
    } else
        e->ignore();
}

/* Not identical: the operand order of three instructions. */
void NMCategoryList::mouseReleaseEvent(QMouseEvent *e)
{
    QRect cr = contentsRect();
    int w = cr.width() / m_cols;
    if (m_current != -1) {
        int c = m_current;
        m_current = -1;
        update(cr.x() + w * (c % m_cols), cr.y() + (c / m_cols) * 25, w, 25);
    }
    for (int i = 0; i < m_items.count(); i++) {
        QRect r(cr.x() + w * (i % m_cols), cr.y() + (i / m_cols) * 25, w, 25);
        if (i == m_pressed && r.contains(e->pos())) {
            m_current = i;
            update(r);
            break;
        }
    }
    if (m_pressed != -1) {
        int c = m_pressed;
        m_pressed = -1;
        update(cr.x() + w * (c % m_cols), cr.y() + (c / m_cols) * 25, w, 25);
    }
    if (m_current != -1)
        emit pressed(m_current);
}

void NMCategoryList::mousePressEvent(QMouseEvent *e)
{
    QRect cr = contentsRect();
    int w = cr.width() / m_cols;
    if (m_pressed != -1)
        update(cr.x() + w * (m_pressed % m_cols), cr.y() + (m_pressed / m_cols) * 25, w, 25);
    /* Vendor quirk: no break, the last item under the pen wins. */
    for (int i = 0; i < m_items.count(); i++) {
        QRect r(cr.x() + w * (i % m_cols), cr.y() + (i / m_cols) * 25, w, 25);
        if (r.contains(e->pos())) {
            m_pressed = i;
            update(r);
        }
    }
}

void NMCategoryList::keyPressEvent(QKeyEvent *e)
{
    int cur = m_current;
    QRect cr = contentsRect();
    int w = cr.width() / m_cols;
    if (m_current != -1) {
        int c = m_current;
        m_current = -1;
        update(cr.x() + w * (c % m_cols), cr.y() + (c / m_cols) * 25, w, 25);
    }
    if (e->key() == Key_Up) {
        if (cur == -1)
            cur = m_items.count() - 1;
        else if (cur >= m_cols)
            cur = (cur - m_cols) % m_items.count();
    } else if (e->key() == Key_Left) {
        if (cur == -1)
            cur = m_items.count() - 1;
        else if (cur > 0)
            cur = (cur - 1) % m_items.count();
    } else if (e->key() == Key_Down) {
        if (cur == -1) {
            if (m_items.count())
                cur = 0;
        } else if (cur < m_items.count() - m_cols)
            cur = (cur + m_cols) % m_items.count();
    } else if (e->key() == Key_Right) {
        if (cur == -1) {
            if (m_items.count())
                cur = 0;
        } else if (cur < m_items.count() - 1)
            cur = (cur + 1) % m_items.count();
    } else
        e->ignore();
    if (cur != -1)
        m_current = cur;
    if (m_current == -1)
        return;
    update(cr.x() + w * (m_current % m_cols), (m_current / m_cols) * 25 + cr.y(), w, 25);
}

void NMCategoryList::append(const QString &text)
{
    m_items.append(text);
}

NMCategoryList::NMCategoryList(QWidget *parent, const char *name, WFlags f)
    : QFrame(parent, name, f), m_cols(2), m_current(-1), m_pressed(-1)
{
    setFocusPolicy(StrongFocus);
    setMargin(20);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_CATEGORY_BG.png")));
    m_hand = QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png"));
}

NMCategoryList::~NMCategoryList()
{
}

void NMCategoryList::clear()
{
    m_items.clear();
}

/* Not identical: the vendor adds the 2 to off once, before the loop; the rest is registers. */
void NMCategoryList::drawContents(QPainter *p)
{
    QRect cr = contentsRect();
    int w = cr.width() / m_cols;
    int off = m_hand.isNull() ? 20 : m_hand.width() + 2;
    if (m_current != -1 && !m_hand.isNull())
        p->drawPixmap(cr.x() + w * (m_current % m_cols), (m_current / m_cols) * 25 + cr.y(),
                      m_hand);
    for (int i = 0; i < m_items.count(); i++) {
        int y = (i / m_cols) * 25 + cr.y();
        int x = w * (i % m_cols) + cr.x();
        QFont old(p->font());
        QFont f(old);
        f.setWeight(QFont::Bold);
        p->setFont(f);
        if (m_pressed == i)
            p->drawPixmap(x + off, y,
                          QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_big_on.png")));
        else
            p->drawPixmap(x + off, y,
                          QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_big.png")));
        p->drawText(x + off + 2, y, w - off, 25, AlignLeft | AlignVCenter, m_items[i]);
        p->setFont(old);
    }
}
