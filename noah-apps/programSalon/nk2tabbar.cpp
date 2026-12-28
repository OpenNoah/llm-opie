#include <qfont.h>
#include <qpainter.h>
#include <qlabel.h>             // not needed; with it the compiler makes the same code as the vendor's
#include <qevent.h>
#include "nk2tabbar.h"

extern QPixmap nk2LoadPixmap(const QString&);   /* nk2pub.cpp */

/* ------------------------------------------------------------------ */
/* NK2TabBar                                                           */

NK2TabBar::NK2TabBar(bool b1, bool b2, QWidget* parent, const char* name)
    : QWidget(parent, name, WResizeNoErase)
{

    m_x212 = 0;                 /* +212 */
    m_b160 = true;              /* +160 */
    m_b161 = true;              /* +161 */
    m_b163 = b2;                /* +163 — C1 arg 3 */
    m_b162 = b1;                /* +162 — C1 arg 2 */
    m_btnW184 = 63;             /* +184 */
    m_btnH188 = 25;             /* +188 */
    m_gate168 = 4;              /* +168 */
    m_x176 = 0;                 /* +176 */
    m_x180 = 0;                 /* +180 */
    m_x164 = 1;                 /* +164 */
    m_count208 = 0;             /* +208 */
    m_edge192 = 0;              /* +192 */
    m_cur240 = 0;               /* +240 */
    m_map.clear();

    initUI();

    m_pt216 = QPoint(-1, 0);
    m_pt224 = QPoint(m_x176 + 30 + m_x164, m_x180);
    if (m_b162)
        m_left200->reparent(this, 0, m_pt216, TRUE);

    m_scroll204 = new QScrollView(this, "scroll", 2064);

    m_scroll204->setVScrollBarMode(QScrollView::AlwaysOff);

    m_scroll204->setHScrollBarMode(QScrollView::AlwaysOff);

    m_scroll204->setResizePolicy(QScrollView::Manual);

    m_pt232 = QPoint((m_btnW184 + 1 + m_x164) * m_gate168
                     + m_pt224.x(), 0);
    m_scroll204->setFrameStyle(QFrame::NoFrame);
    if (parentWidget()) {
        QColorGroup cg = parentWidget()->colorGroup();
        m_scroll204->viewport()->setBackgroundColor(cg.background());
    }

    if (m_b163) {
        /* horizontal strip: 259 x 29 */
        m_scroll204->setFixedWidth((m_x164 + m_btnW184) * m_gate168
                                   + m_x164 + 2);

        m_scroll204->setFixedHeight(m_btnH188 + 4);

    } else {

        m_scroll204->setFixedHeight((m_x164 + m_btnW184) * m_gate168
                                    + m_x164 + 2);
        m_scroll204->setFixedWidth(m_btnW184 + 2);
    }
    m_scroll204->reparent(this, 0, m_pt224, TRUE);

}

void NK2TabBar::initUI()
{

    m_left200 = new NK2TabButton(QString("nk2tableft"),
                                 QString("nk2tableft_clk"),
                                 QString("nk2tableft_gry"), this, 0);

    connect(m_left200, SIGNAL(clicked()), this, SLOT(leftbtnClicked()));

    m_right196 = new NK2TabButton(QString("nk2tabright"),
                                  QString("nk2tabright_clk"),
                                  QString("nk2tabright_gry"), this, 0);

    connect(m_right196, SIGNAL(clicked()), this, SLOT(rightbtnClicked()));

}

NK2TabBar::~NK2TabBar()
{

}

void NK2TabBar::insertItem(NK2TabItem* item)
{

    long key = m_count208;
    m_count208 = key + 1;
    m_map[key] = item;
}

void NK2TabBar::setCurrentItem(int item)
{

    m_map[m_cur240]->setActive(false);
    m_map[item]->setActive(true);
    m_cur240 = item;
    selected(item);
}

void NK2TabBar::appendItem(QString& text)
{

    NK2TabItem* item = new NK2TabItem(text, count(),
                                      QString("nk2tabitem"),
                                      QString("nk2tabitem_clk"),
                                      0, 0, 0);
    insertItem(item);
    reNew();
}

void NK2TabBar::reNew()
{

    if (m_cur240 == 0)
        m_left200->setEnabled(false);
    else
        m_left200->setEnabled(true);
    if (m_cur240 >= m_count208 - 1)
        m_right196->setEnabled(false);
    else
        m_right196->setEnabled(true);

    QMap<long, NK2TabItem*>::Iterator it;
    int i;
    for (it = m_map.begin(); it != m_map.end(); ++it) {
        m_x212 = *it;
        disconnect(m_x212, SIGNAL(clicked(int)),
                   this, SLOT(selectionChanged(int)));
    }

    it = m_map.begin();
    for (i = 0; i < m_edge192; i++)
        ++it;

    for (i = 0; it != m_map.end(); ++it, i++) {
        m_x212 = *it;
        connect(m_x212, SIGNAL(clicked(int)),
                this, SLOT(selectionChanged(int)));
        m_scroll204->addChild(m_x212, i * (m_btnW184 + m_x164), 0);
    }

    if (m_b160)
        m_right196->reparent(this, 0, m_pt232, TRUE);
    update();
}

void NK2TabBar::leftbtnClicked()
{

    leftKeyPress();
}

void NK2TabBar::rightbtnClicked()
{

    rightKeyPress();
}

void NK2TabBar::leftKeyPress()
{
    /* as rightKeyPress: m_cur240 is updated before selected() */
    if (m_cur240 != 0) {
        if (m_cur240 == m_edge192) {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 - 1;
            m_map[n]->setActive(true);
            m_edge192--;
            m_cur240 = n;
            emit selected(n);
            reNew();
        } else {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 - 1;
            m_map[n]->setActive(true);
            m_cur240 = n;
            emit selected(n);
            reNew();
        }
    }
}

void NK2TabBar::rightKeyPress()
{
    if (m_cur240 < m_count208 - 1) {
        if (m_gate168 >= m_count208 || m_gate168 >= m_count208 - m_edge192) {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 + 1;
            m_map[n]->setActive(true);
            m_cur240 = n;
            emit selected(n);
            reNew();
        } else {
            m_map[m_cur240]->setActive(false);
            int n = m_cur240 + 1;
            m_map[n]->setActive(true);
            m_edge192++;
            m_cur240 = n;
            emit selected(n);
            reNew();
        }
    }
}

bool NK2TabBar::flag160() const
{
    return m_b160;
}

bool NK2TabBar::flag161() const
{
    return m_b161;
}

void NK2TabBar::setRightShow(bool b)
{
    m_b160 = b;
    if (b)
        m_right196->show();
    else
        m_right196->hide();
}

void NK2TabBar::setDownShow(bool b)
{
    m_b161 = b;
    if (b)
        m_left200->show();
    else
        m_left200->hide();
}

void NK2TabBar::setSpaccing(int n)
{
    m_x164 = n;
}

void NK2TabBar::focusInEvent(QFocusEvent* e)
{

    QWidget::focusInEvent(e);
}

void NK2TabBar::setMaxShow(int n)
{
    m_gate168 = n;
}

void NK2TabBar::selectionChanged(int item)
{

    setCurrentItem(item);
}

int NK2TabBar::count()
{
    return m_count208;
}

void NK2TabBar::keyPressEvent(QKeyEvent* e)
{

    QWidget::keyPressEvent(e);
}

/* Scrolls so that the current item is the last one shown. */
void NK2TabBar::showLast()
{
    if (m_gate168 < m_count208 && m_gate168 < m_count208 - m_edge192) {
        m_edge192 = m_cur240 - m_gate168 + 1;
        reNew();
    }
}
