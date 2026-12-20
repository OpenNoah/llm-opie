/*
 * qpettasklist.h: QPetTaskList, the task book: a list of the tasks (keys
 * "task<n>" of QMyDatabase) and the hints of the selected task
 * ("task<n>_hint<m>"); clicking a hint plays its .nwf movie
 * ("task<n>_hint<m>_nwf"). Vendor TU 0x632780..0x633fb0, moc TU
 * 0x6b4da0..0x6b5518.
 */
#ifndef QPETTASKLIST_H
#define QPETTASKLIST_H

#include <qwidget.h>

class GraphListView;
class GraphListViewItem;

/* size 164 */
class QPetTaskList : public QWidget
{
    Q_OBJECT
public:
    QPetTaskList(QWidget *parent, const char *name);
    ~QPetTaskList();
    void RefreshHintList();
    void InitUI();

protected slots:
    void keyReleaseEvent(QKeyEvent *e);
    void selectedTaskHint(GraphListViewItem *item, int row, int column);
    void selectedTaskList(GraphListViewItem *item, int row, int column);
    void ExitBtnClick();

private:
    GraphListView *task_list;   /* +0x9c */
    GraphListView *hint_list;   /* +0xa0 */
};

#endif
