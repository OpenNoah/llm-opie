// YccDirBrowse: the directories and texts of one part of a package.

#ifndef YCCDIRBROWSE_H
#define YCCDIRBROWSE_H

#include <iostream>
#include <qstring.h>
#include <nmqdialog.h>

class QListView;
class QListViewItem;
class QVBoxLayout;

class YccDirBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccDirBrowse(unsigned int offset, QWidget *parent = 0, char *title = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccDirBrowse();

public slots:
    void clickListViewItem(QListViewItem *item);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void startFileBrowse(int index, QString title);
    void closeDialog();

protected:
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void init(unsigned int offset);     // shows the directory at offset
    void initListView();

    char m_path[1000];              // +210 the path that is shown (GBK)
    QListView *m_view;              // +1212
    QVBoxLayout *m_layout;          // +1216
    QString m_last;                 // +1220 the directory that was opened last
};

#endif
