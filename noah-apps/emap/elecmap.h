// NK2ElecMap: the list of the maps on the disk.
#ifndef ELECMAP_H
#define ELECMAP_H

#include <qlistview.h>
#include <qmainwindow.h>
#include <qtimer.h>

class QLabel;
class NK2ImageView;

class MyListView : public QListView
{
    Q_OBJECT
public:
    MyListView(QWidget *parent = 0, const char *name = 0) : QListView(parent, name) {}

signals:
    void pressEnterKey();

protected:
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
};

class NK2ElecMap : public QMainWindow
{
    Q_OBJECT
public:
    NK2ElecMap(QWidget *parent = 0, const char *name = 0);
    ~NK2ElecMap();

protected:
    void keyPressEvent(QKeyEvent *e);

public slots:
    void loadMap();
    void clickedLoadMap(QListViewItem *item);
    void showTipMessage();

private:
    void initUI();
    void initFileList();

    MyListView *list;
    QLabel *label;
    NK2ImageView *viewer;
    QTimer timer;
    int unused[2];
};

#endif
