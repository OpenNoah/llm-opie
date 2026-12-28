// libdesktopsearch.so (np1501): a list view with a signal for the second click on an item. np1501/notes/60-system-programs.md
#include "dslistview.h"

// vendor: no time limit between the clicks, and items with the same text count as the same item.
void DSListView::doubleClicked(int button, QListViewItem *item, const QPoint &, int)
{
    if (!item)
        return;
    if (item->text(0) == m_text)
        m_count++;
    else {
        m_text = item->text(0);
        m_count = 0;
    }
    if (button == 1 && m_count == 1) {
        emit clickTwo();
        m_count = 0;
        m_text = "";
    }
}

DSListView::DSListView(QWidget *parent, const char *name)
    : QListView(parent, name)
{
    m_count = 0;
    m_text = "";
    connect(this, SIGNAL(mouseButtonClicked(int, QListViewItem *, const QPoint &, int)),
            this, SLOT(doubleClicked(int, QListViewItem *, const QPoint &, int)));
}

DSListView::~DSListView()
{
}
