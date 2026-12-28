// GDKViewMenu: the folder tree of the open pack, one folder at a time (with the entries' "offset,size" in a hidden
// column), with a folder search. A folder without folders is shown by GDKProPreview.
//
// Reconstructed from the GDK binary. Function names are the vendor's (dynamic symbols); member and parameter names ours.

#ifndef GDKVIEWMENU_H
#define GDKVIEWMENU_H

#include <qpixmap.h>
#include "nk2window.h"
#include "gdkpublic.h"

class QListView;
class QListViewItem;
class NK2SkinButton;
struct tagDirContentStruct;

class GDKViewMenu : public NK2Window
{
    Q_OBJECT
public:
    GDKViewMenu(const QString &title, QWidget *parent = 0, const char *name = 0);
    ~GDKViewMenu();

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
    // Lists folder path.
    void enterDir(const QString &path);
    void enterDir(tagDirContentStruct *dir);

    NK2SkinButton *m_btnSearch;
    NK2SkinButton *m_btnUp;
    int m_unused;
    QListView *m_list;
    QString m_title;
    QString m_curDir;
    QPixmap m_folderPix;            // never loaded
    QPixmap m_filePix;
    int m_unused2[2];               // the vendor's object is 288 bytes; nothing uses them
};

#endif
