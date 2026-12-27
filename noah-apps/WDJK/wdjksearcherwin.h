// The first window: the keyword and the list of the last ten.

#ifndef WDJKSEARCHERWIN_H
#define WDJKSEARCHERWIN_H

#include <nmqdialog.h>
#include <qlistview.h>
#include <qpushbutton.h>
#include "wdjklineedit.h"

class WDJKSearcherWin : public NMQDialog
{
    Q_OBJECT
public:
    WDJKSearcherWin(QWidget *parent = 0, const char *name = 0);
    ~WDJKSearcherWin();
protected:
    void paintEvent(QPaintEvent *e);
    void showEvent(QShowEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);
    void timerEvent(QTimerEvent *e);
private slots:
    void clickedSearch();
    void clickedClearBt();
    void ChildDlgClose();
    void windowsClose();
    void showListView();
    void closeListView();
    void cpStrAndHideListView(QListViewItem *item);
    void clickPixmapForButton();
    void PixmapForButton();
private:
    void initUI();
    void listViewValue(QString &keywords);

    WDJKLineEdit  *m_pLineEdit;
    char          *m_pKeyWord;          // new[], from WDJKLineEdit::getText()
    QListView     *m_pListViewMenu;
    QPushButton   *m_pDownPullButton;
    QListViewItem *m_pItem;
    int            m_timer;
};

#endif // WDJKSEARCHERWIN_H
