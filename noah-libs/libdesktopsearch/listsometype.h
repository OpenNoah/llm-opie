// libdesktopsearch.so (np1501): the files of a type. np1501/notes/60-system-programs.md
#ifndef LISTSOMETYPE_H
#define LISTSOMETYPE_H

#include <qframe.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qstringlist.h>
#include <nmqdialog.h>
#include "nk2skinbutton.h"


class listSomeType : public NMQDialog
{
    Q_OBJECT
public:
    listSomeType(QString &type, QWidget *parent = 0, const char *name = 0);
    ~listSomeType();
    void init();
    void createWidget();
    void listType();
    void showListType();
    void resetStatusButton();

public slots:
    void OpenType(QListViewItem *item);
    void listAllType();
    void pageUp();
    void pageDown();

signals:
    void clickS(QListViewItem *);

protected:
    bool eventFilter(QObject *, QEvent *);
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

private:
    QListView *m_list;
    QFrame *m_status;
    QString m_type;
    int m_pages;
    int m_total;
    int m_page;
    QLabel *m_label;
    NK2SkinButton *m_up;
    NK2SkinButton *m_down;
};

#endif
