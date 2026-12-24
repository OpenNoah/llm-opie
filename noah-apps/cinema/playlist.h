#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <qlistview.h>
#include "nmqwidget.h"

class NMFileBrowser;

/* The list of the films */
class playList : public NMQWidget
{
    Q_OBJECT
public:
    playList(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~playList();

    void load_list();
    bool getCurFile(char *file);
    void getmaxnum(int &current, int &max);
    bool first();
    bool next();
    bool previous();

private slots:
    void addItem();
    void play(QListViewItem *);
    void clickplay(QListViewItem *);

protected:
    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonTip(WindowDecorationInterface::Button);
    void keyReleaseEvent(QKeyEvent *);
    void closeEvent(QCloseEvent *);

private:
    void deleteItem();
    void clearItems();
    bool findItem(QString &file);

    QListView *list;            // columns: "Path", "Name", "Sort"
    QListViewItem *clicked;
    NMFileBrowser *browser;
    int maximum;
    int number;                 // of the current file, from 0
};

#endif
