// CSViewMenu: the open pack's folder tree, one folder at a time (folders and files with
// their "offset,size" index in a hidden column), with a folder search.
//
// Reconstructed from the ChineseSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef CSVIEWMENU_H
#define CSVIEWMENU_H

#include <qpixmap.h>
#include "nk2window.h"
#include "cspublic.h"

class QListView;
class QListViewItem;
class NK2SkinButton;
struct tagDirContentStruct;

class CSViewMenu : public NK2Window
{
    Q_OBJECT
public:
    CSViewMenu(const QString &title, QWidget *parent = 0, const char *name = 0);
    ~CSViewMenu();

    // Shows the pack's menu (modal, maximized).
    static void showWindow(const QString &title, QWidget *parent);

private slots:
    void procBtnSearchClicked();
    void procBtnUpClicked();
    void procItemClicked(QListViewItem *item);

protected:
    virtual void showEvent(QShowEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    // Lists folder path; the entry named select becomes the current one.
    void enterDir(const QString &path, const QString &select);
    void enterDir(tagDirContentStruct *dir, const QString &select);

    NK2SkinButton *m_btnSearch;
    NK2SkinButton *m_btnUp;
    QListView *m_list;
    QString m_title;
    QString m_curDir;
    QPixmap m_folderPix;
    QPixmap m_filePix;
    int m_unused;                   // RE: +0x11c, set to 0, never used
};

#endif
