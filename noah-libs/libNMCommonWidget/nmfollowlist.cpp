/*
 * nmfollowlist.cpp: NMFollowList. Column 0 holds the left widget, column 1
 * the scroll bar (16 pixels), column 2 the right widget.
 */
#include "nmfollowlist.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qscrollbar.h>

void NMFollowList::setWaitingText(const QString &text)
{
    m_waitLabel->setText(text);
}

void NMFollowList::setWaitingTextVisble(bool visible)
{
    if (!visible) {
        m_waitLabel->hide();
        if (m_left)
            m_left->show();
        if (m_right)
            m_right->show();
    } else {
        m_waitLabel->show();
        if (m_left)
            m_left->hide();
        if (m_right)
            m_right->hide();
    }
}

NMFollowList::~NMFollowList()
{
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_waitLabel) {
        delete m_waitLabel;
        m_waitLabel = 0;
    }
}

void NMFollowList::initScrollBar(int max, int pageStep)
{
    if (!m_scrollBar)
        return;
    m_scrollBar->setRange(1, max);
    m_scrollBar->setSteps(1, pageStep);
    m_scrollBar->setValue(1);
}

void NMFollowList::setScrollBarValue(int value)
{
    if (m_scrollBar)
        m_scrollBar->setValue(value);
}

int NMFollowList::getScrollBarValue()
{
    if (!m_scrollBar)
        return -1;
    return m_scrollBar->value();
}

void NMFollowList::setWidget(QWidget *w, E_FollowlistLayoutFlag flag)
{
    if (flag == FOLLOWLIST_LEFT) {
        m_left = w;
        w->setFixedWidth(width() / 2 - m_scrollBar->width());
        m_layout->addWidget(m_left, 0, 0);
    } else {
        m_right = w;
        w->setFixedWidth(width() / 2);
        m_layout->addWidget(m_right, 0, 2);
    }
}

NMFollowList::NMFollowList(QWidget *parent, int, int, const char *name, WFlags f)
    : QWidget(parent, name, f), m_left(0), m_right(0)
{
    setFixedSize(320, 186);
    m_layout = new QGridLayout(this, 1, 3);
    m_waitLabel = new QLabel(this);
    m_waitLabel->setGeometry(0, 0, width(), height());
    m_waitLabel->setAlignment(AlignCenter);
    m_waitLabel->setText(QString("search..."));
    m_waitLabel->hide();
    m_scrollBar = new QScrollBar(QScrollBar::Vertical, this);
    m_scrollBar->setFixedSize(16, height());
    m_layout->addWidget(m_scrollBar, 0, 1);
    connect(m_scrollBar, SIGNAL(valueChanged(int)), this, SIGNAL(scrollBarValueChanged(int)));
}
