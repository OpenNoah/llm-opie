#ifndef NSSCHAPTERBTN_H
#define NSSCHAPTERBTN_H

#include <qbutton.h>
#include <qcolor.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>

// A chapter in the table of contents, opens and closes.
class NSSChapterBtn : public QButton
{
    Q_OBJECT
public:
    NSSChapterBtn( QString text, QWidget *parent, const char *name = 0 );
    ~NSSChapterBtn();

    virtual void setText( const QString &text );
    void setShowFlag( int flag );
    void setId( int id );

    QPixmap m_back;
    QPixmap m_front;
    QPixmap m_open;
    QPixmap m_close;
    QPixmap m_medal;
    QPixmap m_read;
    QPixmap m_gray;
    QString m_text;
    int     m_showFlag;         // 0: gray, 1: closed, 2: open, 3: medal, 4: read
    int     m_id;
    int     m_noFlag;

    static QList<NSSChapterBtn> m_myAllList;

signals:
    void clicked();

protected:
    virtual void drawButton( QPainter *p );
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );

private:
    void initUI();
};

// A lesson in the table of contents.
class NSSSectionBtn : public QButton
{
    Q_OBJECT
public:
    enum { NORMAL, SELECTED, DISABLED };                    // m_state

    NSSSectionBtn( QString text, QWidget *parent, const char *name = 0 );
    ~NSSSectionBtn();

    virtual void setText( const QString &text );
    virtual void setEnabled( bool on );
    virtual void setDown( bool on );
    void setButtonSatus( int state );
    void setShowFlag( int flag );
    bool isActive() const;

    bool    m_bFocus;           // the pen gives it the focus
    QColor  m_selectedColor;
    QColor  m_disabledColor;
    QColor  m_normalColor;
    QPixmap m_medal;
    QPixmap m_read;
    QPixmap m_gray;
    bool    m_reserved;
    int     m_state;
    QString m_text;
    int     m_showFlag;         // 0: gray, 1: medal, 2: read, 3: both
    int     m_noFlag;
    int     m_reserved1;

    static QList<NSSSectionBtn> m_myAllList;

signals:
    void clicked();

protected:
    virtual void drawButton( QPainter *p );
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void focusInEvent( QFocusEvent *e );
    virtual void focusOutEvent( QFocusEvent *e );

private:
    void initUI();
};

#endif
