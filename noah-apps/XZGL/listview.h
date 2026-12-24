/*
 * listview.h: CListView, the list of a catalogue.
 *
 * Reconstructed from the vendor binary (sizeof 196).
 */
#ifndef LISTVIEW_H
#define LISTVIEW_H

#include <qlistview.h>

class CListView : public QListView
{
    Q_OBJECT
public:
    CListView(QWidget *parent);

signals:
    void signal_EnterPress(QListViewItem *item);
    void signal_DelPress(QListViewItem *item);
    void signal_InsertPress();
    void signal_EditPress(QListViewItem *item);     /* never sent (vendor) */

protected:
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
};

#endif
