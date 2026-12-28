#include "nk2tabbar.h"
#include <qevent.h>
#include <qlayout.h>
#include "nk2pub.h"

NK2TabBar::NK2TabBar(QWidget* parent, const char* name)
    : QWidget(parent, name, WResizeNoErase)
{
    m_spacing = 0;
    m_count = 0;
    m_first = 0;
    m_item = 0;
    m_current = 0;
    m_map.clear();
    initUI();
    m_scroll = new QScrollView(this, "scroll", WStyle_Customize);
    m_scroll->setFrameStyle(QFrame::NoFrame);
    m_scroll->setFrameShape(QFrame::NoFrame);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_scroll->setResizePolicy(QScrollView::Manual);
    m_scroll->viewport()->setBackgroundColor(backgroundColor());
    m_layout = new QHBoxLayout(this);
    m_layout->addWidget(m_left);
    m_layout->addWidget(m_scroll);
    m_layout->addWidget(m_right);
}

NK2TabBar::~NK2TabBar()
{
}

void NK2TabBar::initUI()
{
    m_left = new NK2TabButton("nk2tableft", "nk2tableft_clk", "nk2tableft_gry", this);
    connect(m_left, SIGNAL(clicked()), this, SLOT(leftbtnClicked()));
    m_right = new NK2TabButton("nk2tabright", "nk2tabright_clk", "nk2tabright_gry", this);
    connect(m_right, SIGNAL(clicked()), this, SLOT(rightbtnClicked()));
}

void NK2TabBar::insertItem(NK2TabItem* item)
{
    m_map[m_count++] = item;
}

/* Not called */
void NK2TabBar::appendItem(QString& text)
{
    NK2TabItem* item = new NK2TabItem(text, count(), "nk2tabitem", "nk2tabitem_clk");
    insertItem(item);
    reNew();
}

void NK2TabBar::reNew()
{
    QMap<long, NK2TabItem*>::Iterator it;
    int w = 0;
    for (it = m_map.begin(); it != m_map.end(); ++it) {
        m_item = *it;
        w += m_item->width() + m_spacing;
    }
    if (w <= width()) {
        m_left->hide();
        m_right->hide();
    } else {
        m_left->setFixedSize(height(), height());
        m_left->show();
        m_scroll->show();
        m_right->setFixedSize(height(), height());
        m_right->show();
        if (m_current != 0)
            m_left->setEnabled(true);
        else
            m_left->setEnabled(false);
        if (m_current >= m_count - 1)
            m_right->setEnabled(false);
        else
            m_right->setEnabled(true);
    }
    for (it = m_map.begin(); it != m_map.end(); ++it) {
        m_item = *it;
        disconnect(m_item, SIGNAL(clicked(int)), this, SLOT(selectionChanged(int)));
    }
    it = m_map.begin();
    for (int i = 0; i < m_first; i++)
        ++it;
    int x = 0;
    for (; it != m_map.end(); ++it) {
        m_item = *it;
        connect(m_item, SIGNAL(clicked(int)), this, SLOT(selectionChanged(int)));
        m_scroll->addChild(m_item, x, 0);
        x += m_item->width() + m_spacing;
    }
    update();
}

void NK2TabBar::setCurrentItem(int item)
{
    m_map[m_current]->setActive(false);
    m_map[item]->setActive(true);
    m_current = item;
    emit selected(item);
    if (m_map[m_current]->x() + m_map[m_current]->width() > m_scroll->width()) {
        int w = m_map[m_current]->width();
        while (w > 0) {
            w -= m_map[m_first]->width();
            m_first++;
        }
    }
    reNew();
}

void NK2TabBar::rightKeyPress()
{
    if (m_current >= m_count - 1)
        return;
    m_map[m_current]->setActive(false);
    m_current++;
    m_map[m_current]->setActive(true);
    emit selected(m_current);
    if (m_map[m_current]->x() + m_map[m_current]->width() > m_scroll->width()) {
        int w = m_map[m_current]->width();
        while (w > 0) {
            w -= m_map[m_first]->width();
            m_first++;
        }
    }
    reNew();
}

void NK2TabBar::leftKeyPress()
{
    if (m_current != 0) {
        if (m_current == m_first) {
            m_map[m_current]->setActive(false);
            int n = m_current - 1;
            m_map[n]->setActive(true);
            m_first--;
            m_current = n;
            emit selected(n);
            reNew();
        } else {
            m_map[m_current]->setActive(false);
            int n = m_current - 1;
            m_map[n]->setActive(true);
            m_current = n;
            emit selected(n);
            reNew();
        }
    }
}

void NK2TabBar::leftbtnClicked()
{
    leftKeyPress();
}

void NK2TabBar::rightbtnClicked()
{
    rightKeyPress();
}

void NK2TabBar::selectionChanged(int item)
{
    setCurrentItem(item);
}

int NK2TabBar::count()
{
    return m_count;
}

void NK2TabBar::keyPressEvent(QKeyEvent* e)
{
    QWidget::keyPressEvent(e);
}

void NK2TabBar::focusInEvent(QFocusEvent* e)
{
    QWidget::focusInEvent(e);
}
