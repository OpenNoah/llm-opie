// The volume window: a slider with ten steps.
#ifndef VOLUMECONTROL_H
#define VOLUMECONTROL_H

#include <qframe.h>
#include <qimage.h>
#include <qpixmap.h>

class QPainter;

class VolumeControl : public QFrame
{
    Q_OBJECT
public:
    static QString appName() { return QString::fromLatin1( "VolumeControl" ); }
    VolumeControl( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    void showMaximized();

protected:
    void paintEvent( QPaintEvent *e );
    void mouseMoveEvent( QMouseEvent *e );
    void mousePressEvent( QMouseEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );
    void keyReleaseEvent( QKeyEvent *e );
    void keyPressEvent( QKeyEvent *e );
    void closeEvent( QCloseEvent *e );

protected slots:
    void volumeChanged( bool );

private slots:
    void volMoved( int index );

private:
    int volume();
    void readConfig( bool );
    void writeConfigEntry( const char *key, int value );
    void paintContent( QPainter &p );
    int xToIndex( int x );

    QPixmap m_background;
    QPixmap m_slider;
    QPixmap m_left;         // left end of the bar
    QPixmap m_ball;
    QImage m_bar;           // the bar, grey
    QImage m_middle;        // its part left of the ball
    int m_percent;
    int m_index;            // 0..9
};

#endif
