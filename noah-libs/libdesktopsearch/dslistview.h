// libdesktopsearch.so (np1501): a list view with a signal for the second click on an item. np1501/notes/60-system-programs.md
#ifndef DSLISTVIEW_H
#define DSLISTVIEW_H

#include <qlistview.h>
#include <qstring.h>

class DSListView : public QListView
{
    Q_OBJECT
public:
    DSListView(QWidget *parent = 0, const char *name = 0);
    ~DSListView();

public slots:
    void doubleClicked(int button, QListViewItem *item, const QPoint &pos, int col);

signals:
    void clickTwo();

private:
    int m_count;
    QString m_text;
};

#endif
