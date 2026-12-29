#ifndef NSSMANUSCRIPTDLG_H
#define NSSMANUSCRIPTDLG_H

#include <qlist.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpoint.h>
#include "NSSQDialog.h"

class NSSPushButton;
class QScrollBar;

// Paper to write on by hand.
class NSSManuscriptDlg : public NSSQDialog
{
    Q_OBJECT
public:
    enum Paper { PAPER, SMALL, BIG };

    NSSManuscriptDlg( int paper = PAPER, QWidget *parent = 0, const char *name = 0, QWidget *owner = 0 );
    ~NSSManuscriptDlg();

    virtual int exec();
    void setAnswer( const QPixmap &answer );
    QPixmap getAnswer() const { return m_answer; }
    void setDrawEnabled( bool on );

protected:
    virtual void paintEvent( QPaintEvent *e );
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseMoveEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );

private slots:
    void selectedItem( int id );
    void ScrollbarValChange( int value );

private:
    enum Button { BLACK, RED, RUBBER, TRASH, CLOSE, ADDLONG };

    void initUI();
    static QPixmap createTransferPixmap( int w, int h );

    QPixmap              m_back;
    QPixmap              m_answer;
    QPixmap              m_empty;       // for the rubber
    int                  m_x;           // where the paper lies
    int                  m_y;
    int                  m_width;
    int                  m_height;
    int                  m_barHeight;
    int                  m_pen;         // BLACK, RED, RUBBER
    int                  m_reserved[2];
    QList<NSSPushButton> m_buttons;
    QPen                 m_drawPen;
    QPoint               m_last;
    bool                 m_bPressed;
    int                  m_paper;
    QScrollBar          *m_pScrollBar;
    QWidget             *m_pOwner;
    bool                 m_bChanged;
    bool                 m_bDraw;
};

#endif
