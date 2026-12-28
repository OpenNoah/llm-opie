#ifndef VPLAYLIST_H
#define VPLAYLIST_H

#include <qlistview.h>
#include <qvector.h>

/* A part of the film: "[00:01:20]", "[00:02:10]", its name */
struct T_LISTCON
{
    QString timeStart;
    QString timeEnd;
    QString name;
};

class VPlayList : public QListView
{
    Q_OBJECT
public:
    VPlayList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VPlayList();

    void set_list(QVector<T_LISTCON> list);
    bool getCurFile(T_LISTCON *file);
    void getmaxnum(int &current, int &max);
    bool previous();
    bool next();
    bool first();
    QListViewItem *findItem(QString &timeStart);
    QString getItemTimeStart(QListViewItem *item);

signals:
    void play();

private slots:
    void play(QListViewItem *);
    void clickplay(QListViewItem *);

protected:
    void closeEvent(QCloseEvent *);
    void keyReleaseEvent(QKeyEvent *);

private:
    QListViewItem *clicked;
    int maximum;
    int number;
};

#endif
