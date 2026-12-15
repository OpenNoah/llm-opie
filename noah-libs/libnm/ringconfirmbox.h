/*
 * RingConfirmBox -- incoming-call confirmation box of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the export list and the moc metadata (base QWidget; signals accepted,
 * rejected and preClose(QCString); slots for the buttons, the ring timer and the QCop system
 * message). It shows an icon, a text and up to two RCBButtons, times out, and can ring.
 *
 * RE open items: the bodies are approximate (the layout in adjustForm and adjustString, the
 * ring playback in setRing/procStopRing, and the event handlers); the interface is the
 * vendor's.
 */
#ifndef NM_RING_CONFIRM_BOX_H
#define NM_RING_CONFIRM_BOX_H

#include <qwidget.h>
#include <qstring.h>
#include <qcstring.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qarray.h>

class RCBButton;
class QLabel;
class QTimer;
class QObject;

class RingConfirmBox : public QWidget
{
    Q_OBJECT
public:
    enum Icon { IconNone = 0, IconInformation, IconWarning, IconCritical, IconQuestion };
    enum Button { ButtonNone = -1, Button0 = 0, Button1, Button2 };

    RingConfirmBox( QWidget *parent, const char *name, uint f );
    ~RingConfirmBox();

    void setAutoClose( bool );
    void setAutoDelete( bool );
    void setAutoStopRing( bool );
    void setButton( Button, const QString &, const QObject *, const char * );
    void setButtons( const QString &, const QString & );
    virtual void setCustomBgPixmap( QPixmap );
    void setIconImage( const QPixmap & );
    void setIconImage( const QString & );
    void setIcon( Icon );
    void setImage( const QString & );
    void setRing( const QString &, bool );
    void setRingTimer( int );
    void setText( const QString & );
    void setTimer( int );
    void show();
    void close();
    bool isGrabable();
    void preShow( bool );

signals:
    void accepted();
    void rejected();
    void preClose( const QCString & );

protected slots:
    void procAppActive();
    void procAppDeactive();
    void procAutoDelete();
    void procButton0Clicked();
    void procButton1Clicked();
    void procButton2Clicked();
    void procButtonEvent( Button );
    void procCancel();
    void procOk();
    void procStopRing();
    void procSystemMsg( const QCString &, const QArray<char> & );
    void procTimeout();

protected:
    bool event( QEvent * );
    void keyPressEvent( QKeyEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );

private:
    void adjustForm();
    QString adjustString( const QString &, QFont, int, int );

    RCBButton *m_buttons[ 3 ];
    QLabel *m_icon;
    QLabel *m_text;
    QTimer *m_timer;
    QTimer *m_ringTimer;
    QPixmap m_bgPixmap;
    QString m_ringPath;
    int m_result;
    bool m_autoClose;
    bool m_autoDelete;
    bool m_autoStopRing;
};

#endif // NM_RING_CONFIRM_BOX_H
