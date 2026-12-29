#ifndef NSSSCOREWIDGET_H
#define NSSSCOREWIDGET_H

#include <qbitmap.h>
#include <qdict.h>
#include <qpixmap.h>
#include <qvaluelist.h>
#include <qwidget.h>

// The result over a question, like a teacher's pen.
class NSSScoreWidget : public QWidget
{
public:
    NSSScoreWidget( QWidget *parent );
    ~NSSScoreWidget();

    void setScore( int result, int score );

protected:
    virtual void paintEvent( QPaintEvent * );

private:
    void initUI();
    static QBitmap CreateMaskBitmap( const QPixmap &pm, const QColor &color );
    QPixmap getPixmap( const char *name );
    void getScorezPixmap( int score, QValueList<QPixmap> &list );

    int            m_result;
    int            m_score;
    QPixmap        m_pixmap;
    QDict<QString> m_files;
};

#endif
