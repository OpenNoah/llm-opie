#ifndef NSSSUBJECTIVEBUTTON_H
#define NSSSUBJECTIVEBUTTON_H

#include <qcolor.h>
#include <qlabel.h>
#include <qpixmap.h>

// A small label with a mark for "not written yet" or "written".
class NSSSubjectiveButton : public QLabel
{
    Q_OBJECT
public:
    NSSSubjectiveButton( QWidget *parent, const char *name = 0 );
    ~NSSSubjectiveButton();

    void setState( int state );
    void setFileName( const QString &file );
    void setColor( const QColor &color );

signals:
    void clicked();

protected:
    virtual void mouseReleaseEvent( QMouseEvent *e );
    virtual void drawContents( QPainter *p );

private:
    QColor  m_color;
    QString m_file;
    int     m_state;
    QPixmap m_noPixmap;
    QPixmap m_okPixmap;
};

#endif
