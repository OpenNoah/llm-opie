#ifndef NSSBOOKTAGS_H
#define NSSBOOKTAGS_H

#include <qpixmap.h>
#include <qstring.h>
#include <qwidget.h>

// The picture of a book with its name in two lines
class NSSBookTags : public QWidget
{
    Q_OBJECT
public:
    NSSBookTags( QWidget *parent = 0 );
    ~NSSBookTags();

    void setTagsPixmap( const QPixmap &pm, const QString &text );
    void setDown( bool on );
    void setId( int id ) { m_id = id; }

signals:
    void clicked( int );
    void enter( int );
    void current( int );

protected:
    virtual void focusOutEvent( QFocusEvent *e );
    virtual void focusInEvent( QFocusEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void paintEvent( QPaintEvent *e );

private:
    void initUI();
    void adjustText();

    QPixmap m_picture;
    QString m_text;
    QPixmap m_selected;
    bool    m_bDown;
    int     m_id;
};

#endif
