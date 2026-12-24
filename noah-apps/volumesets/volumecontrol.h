// The volume page: a slider with ten steps, OK and Cancel.
#ifndef VOLUMECONTROL_H
#define VOLUMECONTROL_H

#include <qframe.h>
#include <qpixmap.h>

class QPainter;
class NMPushButton;

class VolumeControl : public QFrame
{
    Q_OBJECT
public:
    static QString appName() { return QString::fromLatin1( "VolumeControl" ); }
    VolumeControl( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~VolumeControl();

protected:
    void paintEvent( QPaintEvent *e );
    void mouseMoveEvent( QMouseEvent *e );
    void mousePressEvent( QMouseEvent *e );
    void mouseReleaseEvent( QMouseEvent *e );
    void keyReleaseEvent( QKeyEvent *e );
    bool eventFilter( QObject *o, QEvent *e );

protected slots:
    void volumeChanged( bool );

private slots:
    void volMoved( int index );
    void procCancel();
    void procOK();

private:
    int volume();
    void readConfig( bool );
    void writeConfigEntry( const char *key, int value );
    void paintContent( QPainter &p );
    int volIndex( int x );

    NMPushButton *m_ok;
    NMPushButton *m_cancel;
    QPixmap m_barBackground;    // these two are loaded, but not drawn
    QPixmap m_barPosition;
    int m_percent;
    int m_oldPercent;
    int m_index;            // 0..9
};

#endif
