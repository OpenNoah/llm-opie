#ifndef NSSZHIHONGTEXTWINDOW_H
#define NSSZHIHONGTEXTWINDOW_H

#include <qlist.h>
#include <qmap.h>
#include <qpoint.h>
#include <qrect.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include "NSSQDialog.h"

class QLabel;
class QTimer;
class QWidget;
class MyCDQScrollBar;
class NSSDriver;
class NSSPushButton;
class NSSZhihongCtrl;

struct ZHihongText
{
    QString title;
    QString text;
};

// A mark on a page
struct NotesPoints
{
    QPoint start;
    QPoint end;
};

// The pages of a book of explanations, with marks and drawings.
class NSSZhihongTextWindow : public NSSQDialog
{
    Q_OBJECT
public:
    NSSZhihongTextWindow( NSSDriver *driver, QWidget *parent, const char *name = 0 );
    ~NSSZhihongTextWindow();

    void setText( QList<ZHihongText> texts );
    void setCatalogIndex( const QString &path );

protected:
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void clickedID( int id );
    void capture( const QString &text, const QRect &rect, const QPoint &pos );
    void selectedChapters( int index );
    void ScrollText();
    void OnclickedType( int type );
    void OnScroll( int dx, int dy );
    void clickedLeft();
    void clickedRight();
    void OnclickedDouble();
    void contentsizechange( int w, int h );
    void vbarValueChange( int value );

private:
    void clear();
    void initUI();
    void setZhihongText();
    void writeCurrentPancilNotes();
    void writeNotes();
    QValueList<NotesPoints> readNotes( int index );
    void readAllNotes();

    int                 m_state;
    NSSPushButton      *m_pStandard;
    NSSPushButton      *m_pSearch;
    NSSPushButton      *m_pNotes;
    NSSPushButton      *m_pPencil;
    NSSPushButton      *m_pSmear;
    QList<NSSPushButton> m_buttons;
    NSSZhihongCtrl     *m_pCtrl;
    QString             m_key;          // place in the package, "#" for "/"
    int                 m_index;        // the page, -1: none
    QList<ZHihongText>  m_texts;
    QTimer             *m_pTimer;
    int                 m_direction;    // 1 up, 2 down
    QMap<int, QValueList<NotesPoints> > m_notes;
    NSSPushButton      *m_pLeft;
    NSSPushButton      *m_pRight;
    QLabel             *m_pTitle;
    QWidget            *m_pTools;
    QStringList         m_titles;
    bool                m_reserved;
    QString             m_catalog;
    NSSDriver          *m_pDriver;
    MyCDQScrollBar     *m_pBar;
    bool                m_ready;
};

#endif
