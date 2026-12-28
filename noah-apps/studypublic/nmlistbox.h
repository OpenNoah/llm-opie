// nmlistbox.h: a list box with a number for each entry, and an icon view entry that colours its text when current.
// NEStudy has this copy; libNMCommonWidget has a later one (no GetItemFromID(), other signals order), libNeplayerCommonWidget
// the one of flash and gameplatform (event() gives the result of QListBox).
#ifndef STUDY_NMLISTBOX_H
#define STUDY_NMLISTBOX_H

#include <qiconview.h>
#include <qlistbox.h>
#include <qmap.h>

class NMIconViewItem : public QIconViewItem
{
public:
    NMIconViewItem( QIconView *parent );
    NMIconViewItem( QIconView *parent, QIconViewItem *after );
    NMIconViewItem( QIconView *parent, const QString &text );
    NMIconViewItem( QIconView *parent, QIconViewItem *after, const QString &text );
    NMIconViewItem( QIconView *parent, const QString &text, const QPixmap &icon );
    NMIconViewItem( QIconView *parent, QIconViewItem *after, const QString &text, const QPixmap &icon );
    ~NMIconViewItem();

protected:
    void paintItem( QPainter *p, const QColorGroup &cg );
};

class NMListBox : public QListBox
{
    Q_OBJECT
public:
    NMListBox( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMListBox();

    QListBoxItem *GetSelectedItem();
    void insertItem( int id, const QString &text, int index = -1 );
    int ID( const QListBoxItem *item );
    QListBoxItem *GetItemFromID( int id );
    void clear();

signals:
    void releasedKeyDownAtBottomItem( QListBoxItem * );
    void releasedKeyUpAtTopItem( QListBoxItem * );
    void releasedKeyEnter( QListBoxItem * );

protected:
    bool event( QEvent *e );

private:
    QMap<QListBoxItem *, int> *m_ids;
};

#endif
