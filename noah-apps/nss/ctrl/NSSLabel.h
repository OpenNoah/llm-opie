#ifndef NSSLABEL_H
#define NSSLABEL_H

#include <qcolor.h>
#include <qlabel.h>
#include <qlist.h>
#include <qpixmap.h>

QString getIntToQString( int c );
QPixmap getLocalPixmap( QString name );

// The chosen answer in the text of a question, the frame shows the result.
class NSSAnswerLabel : public QLabel
{
    Q_OBJECT
public:
    NSSAnswerLabel( QWidget *parent, const char *name = 0 );
    ~NSSAnswerLabel();

    void setLabelState( int state );

protected:
    virtual void drawContents( QPainter *p );

private:
    QColor m_color;
    int    m_state;
};

// Text over a picture.
class MyShowLabel : public QLabel
{
    Q_OBJECT
public:
    MyShowLabel( const QString &text, QWidget *parent, const char *name = 0 );
    MyShowLabel( QWidget *parent, const char *name = 0 );

    void setBackgroundPixmap( QPixmap pm );

protected:
    virtual void drawContents( QPainter *p );

private:
    QPixmap m_pixmap;
};

// Text that can be clicked.
class MyLabel : public QLabel
{
    Q_OBJECT
public:
    MyLabel( int type, const QString &text, QWidget *parent, const char *name = 0 );
    MyLabel( int type, QWidget *parent, const char *name = 0 );

    virtual void setEnabled( bool on );

signals:
    void clicked();

protected:
    virtual void mousePressEvent( QMouseEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void drawContents( QPainter *p );

private:
    int    m_reserved;      // RE: not used
    int    m_type;          // 1: a link
    QColor m_color;
};

// The points in large figures.
class ScoreLabel : public QLabel
{
    Q_OBJECT
public:
    enum { FULLSCORE, SCORE };

    ScoreLabel( int type, QWidget *parent, const char *name = 0 );
    ScoreLabel( QWidget *parent, const char *name = 0 );

    void setScore( int score );
    void setFullScore( int score, int reserved );
    QList<int> getIntToPixmapSup( int number );

protected:
    virtual void drawContents( QPainter *p );

private:
    int     m_fullScore;
    int     m_reserved;
    int     m_score;
    int     m_type;
    QPixmap m_figures[10];
    QPixmap m_line;
};

#endif
