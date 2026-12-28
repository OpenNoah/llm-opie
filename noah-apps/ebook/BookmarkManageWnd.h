/*
 * BookmarkManageWnd.h: BookmarkManageWnd, the ten bookmarks of a book.
 *
 * Reconstructed from the vendor binary (312 bytes); member names are ours.
 */
#ifndef BOOKMARKMANAGEWND_H
#define BOOKMARKMANAGEWND_H

#include "AbstractWnd.h"
#include "commonfuncs.h"

class QLabel;

class BookmarkManageWnd : public AbstractWnd
{
    Q_OBJECT
public:
    BookmarkManageWnd(QWidget *parent = 0);
    ~BookmarkManageWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    void SetBookmarkOperationType(T_FileInfo *info, T_Bookmark *bookmarks, T_TextRead *read);
    void TransferBookmark(T_Bookmark *bookmark);
    void SetOK(bool ok);
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button b);
    void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    int AddBookmark();
    int RemoveBookmark();
    int RemoveAllBookmark();
    int RenameBookmark();
    T_Bookmark *GetBookmark(UINT8 i);
    char *GetBookmarkName(UINT32 pos);
    void ReturnFileOperationWnd();
    void procBack();
    void SelectBookmark();

private slots:
    void procAdd();
    void procRead();
    void procDelete();
    void procClear();
    void procRename();

protected:
    int InitConstructData();
    int FreeConstructData();
    void ShowBookmark();
    QListViewItem *LocateListViewItem(T_Bookmark *bookmark);
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e)
    {
        procBack();
        e->accept();
    }

private:
    NMQListView *m_list;
    E_WndFlag m_next;                   /* the window opened from here */
    bool m_ok;                          /* it changed the name */
    int m_row;
    T_FileInfo *m_info;
    char m_name[64];
    T_TextRead *m_read;
    T_Bookmark *m_bookmarks;
    T_Bookmark *m_bookmark;             /* the selected one */
    QListViewItem *m_item;
    QLabel *m_search;                   /* shown while a bookmark of another book is opened */
    QLabel *m_change;
    QLabel *m_wait;
};

#endif
