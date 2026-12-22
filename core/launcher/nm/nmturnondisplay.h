/**********************************************************************
 ** NM turn-on display controller — header RECONSTRUCTED from the vendor
 ** libnmturnon.so export table + qpe import signatures (np1501 bin/qpe
 ** RE, 06-opie.md round 27y). The vendor libnmturnon.so is a binary-only
 ** dependency; this header declares the surface qpe links against so the
 ** reconstructed NMQ / Launcher sources compile + link. Base class and the
 ** exact semantics of exec()/td are inferred (no vendor source); refine
 ** against the libnmturnon.so disassembly if a byte/behaviour mismatch.
 **********************************************************************/
#ifndef NM_TURNONDISPLAY_H
#define NM_TURNONDISPLAY_H

#include <qobject.h>
#include <qstring.h>
#include <qimage.h>
#include <qmovie.h>

class NMTurnonDisplay : public QObject
{
    Q_OBJECT
public:
    // singleton accessor (qpe: Launcher::makeVisible calls instance(bool)+exec)
    static NMTurnonDisplay *instance( bool create = TRUE );
    virtual ~NMTurnonDisplay();

    // qpe-used surface
    int  exec();

    // np1000 vendor (np1501 RE, 06-opie round 27z-add54): the vendor's
    // powerChange gate reads the FIRST member of NMTurnonDisplay (QObject
    // part = 0x24) — a "TurnonDisplay busy" flag owned by
    // libnmturnon.so. Declared here so qpe-side code can gate on it (qpe
    // never constructs NMTurnonDisplay — instance() allocates in the
    // library; the declaration only fixes the compile-time layout).
    // bool (2026-12-22): the vendor reads it with lbu, and the library's
    // own header has `bool m_busy` at +0x24 (noah-libs/libnmturnon).
    bool m_np1000Busy;   // @0x24 — first member after the QObject part

    // full libnmturnon.so surface (for faithfulness / other vendor callers)
    void showCarton();
    void gotoPlayCarton();
    void playMp3( const char *file );
    void stopMp3();
    void stopAll();
    void showFile( QString file );
    void showImage( const QImage &img );
    void showMovie( const QMovie &movie, bool loop = TRUE );
    void showText( const QString &text );
    void checkStatus();
    bool isDefaultStop();
    void init();

protected:
    virtual bool eventFilter( QObject *, QEvent * );

private:
    NMTurnonDisplay();

    static NMTurnonDisplay *td;   // the singleton instance (libnmturnon BSS)
};

#endif // NM_TURNONDISPLAY_H
