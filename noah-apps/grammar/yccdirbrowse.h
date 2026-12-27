// YccDirBrowse: the points of grammar, two levels.

#ifndef YCCDIRBROWSE_H
#define YCCDIRBROWSE_H

#include <iostream>
#include <qstring.h>
#include <nmqdialog.h>

class MYListView;
class QListViewItem;
class QVBoxLayout;

class YccDirBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccDirBrowse(QWidget *parent = 0, char *title = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccDirBrowse();

public slots:
    void clickListViewItem(QListViewItem *item);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void startFileBrowse(int index, QString title);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void init();
    void initListView();            // shows the level m_top says

    char m_title[1000];             // +210 GBK
    MYListView *m_view;             // +1212
    QVBoxLayout *m_layout;          // +1216
    bool m_top;                     // +1220 the first level
    unsigned int m_dir;             // +1224 the entry that was opened
    bool m_back;                    // +1228 coming back: the caller selects the entry
};

#endif
