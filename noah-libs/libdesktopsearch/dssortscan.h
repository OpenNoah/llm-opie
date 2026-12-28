// libdesktopsearch.so (np1501): all types, then the files without a type. np1501/notes/60-system-programs.md
#ifndef DSSORTSCAN_H
#define DSSORTSCAN_H

#include <qframe.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qstringlist.h>
#include <nmqdialog.h>
#include "nk2skinbutton.h"

class listSomeType;

class DSSortScan : public NMQDialog
{
    Q_OBJECT
public:
    DSSortScan(void (*fn)(const QStringList &), QWidget *parent = 0, const char *name = 0);
    ~DSSortScan();
    void init();
    void createWidget();
    void listType();
    void showListType();
    void resetStatusButton();

public slots:
    void openSomeType(QListViewItem *item);
    void listAllType();
    void pageUp();
    void pageDown();

signals:
    void click(QListViewItem *);

protected:
    bool eventFilter(QObject *, QEvent *);
    void keyPressEvent(QKeyEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void closeEvent(QCloseEvent *);

private:
    QListView *m_list;
    QFrame *m_status;
    listSomeType *m_listSomeType;
    bool m_sd;                  // there was a card when the list was read
    int m_pages;
    int m_total;
    int m_page;
    QLabel *m_label;
    NK2SkinButton *m_up;
    NK2SkinButton *m_down;
    void (*m_fn)(const QStringList &);      // gets the last 30 opened files
};

#endif
