/*
 * NMTurnonDisplay -- the turn-on (boot/resume) display controller of the NM device.
 * Singleton; owned by the library (td). Reconstructed from the vendor libnmturnon.so.1
 * (np1501 lib/libnmturnon.so.1, 91 functions). Used by the launcher:
 *   NMTurnonDisplay::instance( FALSE )->exec();
 *   NMTurnonDisplay::instance( TRUE );
 *
 * Object layout (sizeof == 0x48, verified against the vendor constructor's operator new):
 *   +0x00  QObject part (vptr, 36 bytes)
 *   +0x24  bool  m_busy        set in exec() while a turn-on sequence runs; cleared in stopAll()
 *   +0x25  bool  m_mp3         set by playMp3()/showCarton(); cleared by stopMp3()
 *   +0x28  NMTurnonLabel *m_label
 *   +0x2c  QTimer *m_timer     started in exec() (4000 ms, the type 1 and type 3 branches
 *                              share the start at 0x9054); stopped in stopAll. (showText does
 *                              not start it -- audit 2026-12-15.)
 *   +0x30  QTimer *m_check     started by checkStatus() (500 ms); stopped in gotoPlayCarton
 *   +0x34  QTimer *m_stop      started by showCarton() (20000 ms), slot stopAll()
 *   +0x38  QMovie m_movie      embedded
 *   +0x3c  QImage m_image      embedded
 *   +0x40  QString m_file      never assigned in the vendor (showFile compares it with
 *                              operator!= but no code stores to it); kept for layout only.
 *   +0x44  bool  m_carton      set by showCarton(), cleared by exec()
 */
#ifndef NM_TURNONDISPLAY_H
#define NM_TURNONDISPLAY_H

#include <qobject.h>
#include <qstring.h>
#include <qimage.h>
#include <qmovie.h>

class NMTurnonLabel;
class QTimer;
class QEvent;

class NMTurnonDisplay : public QObject
{
    Q_OBJECT
public:
    static NMTurnonDisplay *instance( bool init );
    virtual ~NMTurnonDisplay();

    void exec();
    void showCarton();
    void gotoPlayCarton();
    void showFile( QString file );
    void showImage( const QImage &img );
    void showMovie( const QMovie &movie, bool loop );
    void playMp3( const char *file );
    void stopMp3();
    bool isDefaultStop();
    void init();

public slots:
    void stopAll();
    void checkStatus();

protected:
    virtual bool eventFilter( QObject *, QEvent * );

private:
    NMTurnonDisplay();
    void showText( const QString &text );

    bool m_busy;
    bool m_mp3;
    NMTurnonLabel *m_label;
    QTimer *m_timer;
    QTimer *m_check;
    QTimer *m_stop;
    QMovie m_movie;
    QImage m_image;
    QString m_file;
    bool m_carton;

    static NMTurnonDisplay *td;
};

#endif // NM_TURNONDISPLAY_H
