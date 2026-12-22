#ifndef TVBOOKMARKWND_H
#define TVBOOKMARKWND_H

// TVBookmarkWnd: "my bookmark", the general bookmark list (GeneralBookmarkName). It
// lists the files that were opened (group gs_FileId_GroupName: file id = path), or,
// for one file, its bookmarks (group: the file id, key: the character index, value:
// the line's text). Tapping a file lists its bookmarks; tapping a bookmark opens the
// file there. Title buttons: delete (the current item) and clear (all items).

#include <nmqdialog.h>
#include <qlistview.h>

class QListView;

// An item of the list: a file (type 0: value its path, key its file id) or a bookmark
// (type 1: value the file's path, key the character index).
class TVBookMarkItem : public QListViewItem
{
public:
    TVBookMarkItem(QListView *parent, QString value, QString key, int type)
        : QListViewItem(parent)
    {
        m_value = value;
        m_type = type;
        m_key = key;
    }

    int     m_type;
    QString m_value;
    QString m_key;
};

class TVBookmarkWnd : public NMQDialog
{
    Q_OBJECT
public:
    // The list of files.
    TVBookmarkWnd(QWidget *parent = 0, const char *name = 0);
    // The bookmarks of one file (group: its file id).
    TVBookmarkWnd(QString group, QString path, QWidget *parent = 0, const char *name = 0);

    // Run the window (modal, maximised).
    static void showWindow(QWidget *parent);
    static void showWindow(QString group, QString path, QWidget *parent);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

public slots:
    void procItemClicked(QListViewItem *item);

private slots:
    void procDeleteClicked();
    void procClearClicked();

protected:
    virtual void keyPressEvent(QKeyEvent *e);

    void initUI();
    void loadBook();
    void loadMark(QString group, QString path);
    // text cut to fit the list (270 pixels), with "...".
    QString truncateTextWidth(QString &text);
    // Opens the file at path in the reader at character pos (as NK2_TV_OpenLocalFile).
    void openBookmark(const char *path, long pos);

private:
    QListView *m_list;
    QString    m_group;
    QString    m_path;
};

#endif
