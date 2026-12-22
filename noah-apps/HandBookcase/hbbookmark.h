// HBBookmark: the bookmark list. Bookmarks live in the g_strBookmarkName config file,
// one group per book ("offset,size" of the book's file in the pack), one entry per
// bookmark (key: the bookmark's name, value: "position<TAB>font size"). The window shows
// either the books that have bookmarks or one book's bookmarks.
//
// Reconstructed from the HandBookcase binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef HBBOOKMARK_H
#define HBBOOKMARK_H

#include <qpixmap.h>
#include "nk2window.h"
#include "nk2config.h"
#include "nk2noh.h"
#include "hbpublic.h"

class QListView;
class QListViewItem;
class NK2SkinButton;

class HBBookmark : public NK2Window
{
    Q_OBJECT
public:
    // Selection mode: shows the bookmarks of book group.
    HBBookmark(const QString &group, QWidget *parent = 0, const char *name = 0);
    // Shows all books with bookmarks.
    HBBookmark(QWidget *parent = 0, const char *name = 0);
    ~HBBookmark();

    // Adds a bookmark on item at text position pos (font size fontSize). 0: failed.
    static int add(tagFileItemStruct item, const QString &name, ulong pos, ulong fontSize);
    // Shows the bookmark window (modal, maximized).
    static void showWindow(QWidget *parent);
    // Lets the user pick one of book group's bookmarks (the text position goes to
    // HBResult::setTextPosition()); returns the book's file, offset -1 if none.
    static tagFileItemStruct selectFromBook(const QString &group, QWidget *parent);

    void refresh();

private slots:
    void procTitleButtonClicked();
    void procItemClicked(QListViewItem *item);

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initTitleWidgets();
    void loadBookName();
    void loadBookmarks(const QString &group);
    void procDelete();
    void procClear();

    NK2SkinButton *m_titleButtons[3];   // delete, clear, up
    QListView *m_list;
    NK2Config m_config;
    QPixmap m_folderPix;
    QPixmap m_markPix;
    bool m_showingBooks;                // the list shows the books, not one book's marks
    QString m_group;                    // the current book's group
    tagFileItemStruct m_file;           // the current book's file
    bool m_selectMode;

    static HBBookmark *s_pWindow;
};

#endif
