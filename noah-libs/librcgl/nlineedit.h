// NLineEdit: a one line field that sends clicked(); MyLineEdit: the same for QLineEdit.
#ifndef NLINEEDIT_H
#define NLINEEDIT_H

#include <qframe.h>
#include <qlineedit.h>
#include <qstring.h>

class QTimer;

class MyLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyLineEdit( QWidget *parent, const char *name = 0 );
    MyLineEdit( const QString &text, QWidget *parent, const char *name = 0 );
    ~MyLineEdit();

signals:
    void doubleClicked();
    void clicked();

protected:
    void mousePressEvent( QMouseEvent *e );
    void mouseDoubleClickEvent( QMouseEvent *e );
};

class NLineEdit : public QFrame
{
    Q_OBJECT
public:
    NLineEdit( QWidget *parent, const char *name = 0 );
    NLineEdit( const QString &text, QWidget *parent, const char *name = 0 );
    ~NLineEdit();
    QString text();
    void setText( const QString &text );
    void setReadOnly( bool on );

signals:
    void clicked();

protected:
    void drawContents( QPainter *p );
    void drawFrame( QPainter *p );
    void keyPressEvent( QKeyEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );
    void focusInEvent( QFocusEvent *e );
    void focusOutEvent( QFocusEvent *e );

protected slots:
    void FlashCursor();

private:
    void init( const QString &text );

    QTimer *m_timer;
    bool m_readOnly;
    bool m_cursorOn;
    QString m_text;
    int m_cursor;
};

#endif
