// EZListItem (see ezlistitem.h).

#include "ezlistitem.h"

static int s_current;               // the selected button

EZListItem::EZListItem(bool arrows, bool horizontal, QWidget *parent, const char *name)
    : QWidget(parent, name, WResizeNoErase), m_item(0)
{
    m_itemWidth = 63;
    m_itemHeight = 25;
    m_x = 0;
    m_y = 0;
    m_path = QString::fromLocal8Bit("/opt/QtPalmtop/pics/np1000/MultiLearning/");
    m_flag1 = TRUE;
    m_flag2 = TRUE;
    m_visible = 4;
    m_space = 1;
    m_horizontal = horizontal;
    m_arrows = arrows;
    m_count = 0;
    m_first = 0;
    s_current = 0;
    m_items.clear();
    initUI();
    m_leftPos = QPoint(-1, 0);
    m_scrollPos = QPoint(m_x + 30 + m_space, m_y);
    if (m_arrows)
        m_left->reparent(this, 0, m_leftPos, TRUE);
    m_scroll = new QScrollView(this, "scroll", WStyle_Customize | WStyle_Tool);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setResizePolicy(QScrollView::Manual);
    m_rightPos = QPoint((m_itemWidth + 1 + m_space) * m_visible + m_scrollPos.x(), 0);
    if (m_horizontal) {
        m_scroll->setFixedWidth((m_space + m_itemWidth) * m_visible + m_space + 2);
        m_scroll->setFixedHeight(m_itemHeight + 4);
    } else {
        m_scroll->setFixedHeight((m_space + m_itemWidth) * m_visible + m_space + 2);
        m_scroll->setFixedWidth(m_itemWidth + 2);
    }
    m_scroll->reparent(this, 0, m_scrollPos, TRUE);
}

EZListItem::~EZListItem()
{
}

void EZListItem::initUI()
{
    m_left = new MyButton(QString("left.png"), QString("left_sel.png"), QString("left_gry.png"), this);
    connect(m_left, SIGNAL(clicked()), this, SLOT(leftbtnClicked()));
    m_right = new MyButton(QString("right.png"), QString("right_sel.png"), QString("right_gry.png"), this);
    connect(m_right, SIGNAL(clicked()), this, SLOT(rightbtnClicked()));
}

void EZListItem::leftbtnClicked()
{
    leftKeyPress();
}

void EZListItem::leftKeyPress()
{
    if (s_current == 0)
        return;
    if (s_current == m_first) {
        m_items[s_current]->setActive(FALSE);
        int n = s_current - 1;
        m_items[n]->setActive(TRUE);
        s_current = n;
        m_first--;
        emit isSelected(m_items[s_current]);
        reNew();
    } else {
        m_items[s_current]->setActive(FALSE);
        int n = s_current - 1;
        m_items[n]->setActive(TRUE);
        s_current = n;
        emit isSelected(m_items[s_current]);
        reNew();
        emit isSelected(m_items[s_current]);
    }
}

void EZListItem::rightbtnClicked()
{
    rightKeyPress();
}

void EZListItem::rightKeyPress()
{
    if (s_current < m_count - 1) {
        if (m_visible >= m_count || m_visible >= m_count - m_first) {
            m_items[s_current]->setActive(FALSE);
            int n = s_current + 1;
            m_items[n]->setActive(TRUE);
            s_current = n;
            emit isSelected(m_items[s_current]);
            reNew();
        } else {
            m_items[s_current]->setActive(FALSE);
            int n = s_current + 1;
            m_items[n]->setActive(TRUE);
            s_current = n;
            m_first++;
            emit isSelected(m_items[s_current]);
            reNew();
        }
    }
}

void EZListItem::setCurrentItemVisible()
{
    if (m_visible < m_count && m_visible < m_count - m_first) {
        m_first = s_current - m_visible + 1;
        reNew();
    }
}

void EZListItem::reNew()
{
    if (s_current == 0)
        m_left->setEnabled(FALSE);
    else
        m_left->setEnabled(TRUE);
    if (s_current >= m_count - 1)
        m_right->setEnabled(FALSE);
    else
        m_right->setEnabled(TRUE);
    QMap<long, EZItembtn *>::Iterator it;
    for (it = m_items.begin(); it != m_items.end(); ++it) {
        m_item = it.data();
        disconnect(m_item, SIGNAL(clicked(int)), this, SLOT(selectionChanged(int)));
    }
    it = m_items.begin();
    for (int i = 0; i < m_first; i++)
        ++it;
    for (int n = 0; it != m_items.end(); ++it) {
        m_item = it.data();
        connect(m_item, SIGNAL(clicked(int)), this, SLOT(selectionChanged(int)));
        m_scroll->addChild(m_item, n * (m_itemWidth + m_space), 0);
        n++;
    }
    m_right->reparent(this, 0, m_rightPos, TRUE);
    update();
}

void EZListItem::insertItem(EZItembtn *item)
{
    m_items[m_count++] = item;
}

void EZListItem::selectionChanged(int index)
{
    setCurrentItem(index);
    emit isSelected(m_items[index]);
}

void EZListItem::setCurrentItem(int index)
{
    m_items[s_current]->setActive(FALSE);
    m_items[index]->setActive(TRUE);
    s_current = index;
}

void EZListItem::focusInEvent(QFocusEvent *e)
{
    QWidget::focusInEvent(e);
}

void EZListItem::keyPressEvent(QKeyEvent *e)
{
    QWidget::keyPressEvent(e);
}

int EZListItem::count()
{
    return m_count;
}

void EZListItem::setVisibleCount(int count)
{
    m_visible = count;
}

void EZListItem::setSpace(int space)
{
    m_space = space;
}

void EZListItem::setFlag2(bool on)
{
    m_flag2 = on;
}

void EZListItem::setFlag1(bool on)
{
    m_flag1 = on;
}

bool EZListItem::flag2()
{
    return m_flag2;
}

bool EZListItem::flag1()
{
    return m_flag1;
}
