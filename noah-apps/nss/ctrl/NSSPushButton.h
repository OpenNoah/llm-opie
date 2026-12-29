#ifndef NSSPUSHBUTTON_H
#define NSSPUSHBUTTON_H

#include <qbutton.h>
#include <qpixmap.h>
#include <qrect.h>
#include <qstring.h>

class QTimer;

// A button of pictures.
class NSSPushButton : public QButton
{
    Q_OBJECT
public:
    NSSPushButton( const QPixmap &normal, const QPixmap &hit, QWidget *parent = 0, const char *name = 0 );
    NSSPushButton( QWidget *parent = 0, const char *name = 0, uint flags = 0 );
    ~NSSPushButton();

    void setNormalPixmap( const QPixmap &pm );
    void setHitPixmap( const QPixmap &pm );
    void setGrayPixmap( const QPixmap &pm );
    virtual void setBackgroundPixmap( const QPixmap &pm );
    void setTextColor( const QColor &color );
    virtual void setText( const QString &text );
    void setTextRect( int x, int y, int w, int h );
    void setTextRect( QRect rect );
    void setHitTop( int top );
    void setNoFocusFrame( bool on );
    void setButtonId( int id );
    int buttonId() const;
    void setId( int id ) { m_iId = id; }
    void setHideText( bool on ) { m_bHideText = on; }
    QString nameText() const { return m_text; }
    virtual void setToggleButton( bool on );

    static QPixmap getGrayPixmap( const QPixmap &pm );
    static QPixmap getFogPixmap( const QPixmap &pm );
    static void isAlphaPixmap( const QPixmap &pm );
    const QPixmap *currentPixmap() const;

public slots:
    virtual void setOn( bool on );
    void toggle();

signals:
    void play( int );
    void playpressed( int );
    void playreleased( int );

protected:
    virtual void drawButton( QPainter *p );
    virtual void drawButtonLabel( QPainter *p );
    virtual bool hitButton( const QPoint &pos ) const;
    virtual void mouseMoveEvent( QMouseEvent *e );
    virtual void focusInEvent( QFocusEvent *e );
    virtual void focusOutEvent( QFocusEvent *e );
    virtual void keyReleaseEvent( QKeyEvent *e );

private slots:
    void tmpclicked();
    void tmppressed();
    void tmpreleased();
    void showFous();

private:
    int     m_iHitTop;          // the part above does not take the pen, -1: takes it everywhere
    QPixmap m_normal;
    QPixmap m_hit;
    QPixmap m_gray;
    QRect   m_reserved;
    QTimer *m_pTimer;
    QPixmap m_focus;
    bool    m_bNoFrame;         // no moving frame with the focus
    bool    m_bHideText;
    int     m_iId;
    QString m_text;
    QRect   m_textRect;
    QPixmap m_background;
};

#endif
