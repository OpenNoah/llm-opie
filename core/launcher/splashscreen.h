/**********************************************************************
** SplashScreen — np1000 boot splash. RECONSTRUCTED from the vendor qpe
** binary (stripped; np1501 RE, 06-opie.md add60). The vendor source does
** not exist in-tree; this is rebuilt from the disassembly.
**
** Vendor symbol evidence: every method is WEAK (W) in the vendor dynsym
** (paintEvent @0x457704, timerEvent @0x4578f0, splash @0x457fc4, D0
** @0x4579ec, D1 @0x457ab8 + the two QPaintDevice thunks @0x4579c8/
** @0x457a94), the vtable is V @0x4cf838, `splash` is B @0x4d38f0 and
** there are NO ctor symbols — the whole class was defined INLINE IN A
** HEADER in the vendor build (the ctor was inlined into
** initApplication @0x456dcc). This file reproduces that.
**
** Flow: initApplication() constructs the SplashScreen, stores it in the
** `splash` global and calls splash(). splash() sets NoBackground, shows
** fullscreen, starts a 3s timer, then fork()s: the PARENT continues
** booting; the CHILD blits progress.gif into the (shared QWS) window via
** DirectMovie until killed or its loop count runs out, then exit(0)s.
** When the 3s timer fires, timerEvent() shows the Server widget
** (m_widget), hides/lowers the splash and deletes itself.
**
** NO Q_OBJECT — the vendor vtable's metaObject slot stays the QLabel
** import (reloc @0x4cf850-region); timerEvent (vendor vtable slot 10,
** statically-filled = local override) and paintEvent are the only own
** slots.
**********************************************************************/
#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include <qlabel.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qfile.h>
#include <qevent.h>      // QPaintEvent / QTimerEvent (Qt2 bundles events)
#include <qapplication.h>
#include <qtopia/qpeapplication.h>

#include <signal.h>   // ::signal, ::kill, SIGTERM, SIG_DFL
#include <sys/wait.h> // waitpid
#include <unistd.h>   // fork

#include "directmovie.h"

class SplashScreen : public QLabel
{
public:
    // Vendor ctor (inlined into initApplication @0x456dcc-0x456de8:
    // operator_new(240), QLabel(0,0,0) [the (QWidget*, const char*,
    // WFlags) overload — all defaults], vptr stores, QImage member ctor
    // @0xE8, m_widget=0). VENDOR QUIRK: m_pid (@0xEC) is NOT initialized
    // — it is only assigned by splash(); the dtor kills/waits on it
    // regardless.
#ifdef __mips__
    SplashScreen( ) : QLabel( 0 ), m_widget( 0 ) { }
#else
    SplashScreen( ) : QLabel( 0 ), m_widget( 0 ), m_pid( 0 ) { }
#endif

    // Vendor D1 @0x457ab8 (vtable slot 0): kill(m_pid, 15), waitpid(m_pid,
    // 0, 0), then the member/base destruction (m_image @0xE8, ~QLabel).
    // D0 @0x4579ec (vtable slot 1) adds the operator delete — reached via
    // `delete this` in timerEvent.
    virtual ~SplashScreen( )
    {
#ifndef __mips__
        if ( m_pid <= 0 )       // no child: 0 and -1 are groups of processes
            return;
#endif
        ::kill( m_pid, SIGTERM );
        ::waitpid( m_pid, 0, 0 );
    }

    // VENDOR QUIRK: the argument is NEVER read — the vendor body
    // @0x457fc4 never touches a1 (Ghidra even mis-typed the signature);
    // the child rebuilds both paths itself. initApplication still passes
    // qpeDir()+"/pics/np1000/system/boot.png" (dead). Left UNNAMED (the
    // tree builds with unused-parameter warnings on).
    void splash( const QString& );

    QWidget* m_widget;   // @0xE4 — the Server; shown+lowered by timerEvent
    QImage  m_image;     // @0xE8 — what paintEvent draws. VENDOR QUIRK:
                         // never written — always a null image (paintEvent
                         // is a no-op in practice).
    int     m_pid;       // @0xEC — animation child pid (uninit until splash())

protected:
    // Vendor @0x457704: QPainter(this) [the QPaintDevice subobject at
    // +0x24 — QWidget : QObject, public QPaintDevice], drawImage(0, 0,
    // m_image) with the default source rect.
    void paintEvent( QPaintEvent* )
    {
        QPainter painter( this );
        painter.drawImage( 0, 0, m_image );
    }

    // Vendor @0x4578f0: killTimers(); if the Server isn't up yet, retry
    // in 200ms; else show it, hide+lower... (vendor order: widget->show()
    // [vtable 39], this->hide() [vtable 40], widget->lower() — NON-
    // virtual PLT call), then `delete this`.
    void timerEvent( QTimerEvent* )
    {
        killTimers( );
        if ( m_widget == 0 ) {
            startTimer( 200 );
            return;
        }
        m_widget->show( );
        hide( );
        m_widget->lower( );
        delete this;
    }
};

// np1000 vendor (add60 RE): the child's decode loop, decoded from
// @0x457fc4-0x458670. Structure notes:
//  - The boot.png path is a PURE TEMPORARY (released right after the
//    QPixmap statement @0x45825c-region), while dir/gifPath are NAMED
//    locals — their releases happen at scope end AFTER ~QFile (cleanup
//    block @0x4583ac: ~QFile, ~gifPath, ~dir, then the inlined
//    ~DirectMovie deleting painter+pixmap, then exit(0)).
//  - decoder is NEVER deleted on any exit path (vendor leak).
//  - EOF handling (raw @0x45856c): killed || looping < 0 -> stop;
//    looping == 0 -> restart WITHOUT decrementing (infinite); else
//    --looping, 0 -> stop, else restart (signal SIG_DFL, at(0) via
//    virtual QFile::at, fresh QImageDecoder; NO gettimeofday re-run —
//    the deadline persists across restarts).
inline void SplashScreen::splash( const QString& )
{
    setBackgroundMode( NoBackground );   // virtual vtable[19]; 2 = NoBackground
    startTimer( 3000 );
    showFullScreen( );
    qApp->processEvents( );

    m_pid = fork( );
    if ( m_pid != 0 )
        return;                     // parent: keep booting

    // ===== child: play the boot movie into the shared window =====
    {
        DirectMovie dm( this );
        dm.pixmap = new QPixmap( QPEApplication::qpeDir( )
                                 + "/pics/np1000/system/boot.png" );

        QString dir = QPEApplication::qpeDir( );
        QString gifPath = dir + "/pics/np1000/system/progress.gif";

        // Vendor order (raw @0x458354-0x45837c): signal() FIRST, then the
        // two -1 stores (the compiler kept them below the call).
        ::signal( SIGTERM, DirectMovie::splashsig );
        dm.m_looping = -1;   // -1: stop after the first play unless the
                             // decoder's setLooping() sets a count
        dm.m_dx = -1;        // -1: size from the first decoded frame

        QFile file( gifPath );
        if ( file.open( IO_ReadOnly ) ) {
            // np1000 vendor (add105 RE): the decoder is stored in the
            // DirectMovie member (@0x14), which frameDone() reads. The old
            // local `decoder` shadowed it, so frameDone() dereferenced an
            // uninitialized pointer on the first frame and the child
            // segfaulted (found by the runtime boot test).
            dm.decoder = new QImageDecoder( &dm );
            gettimeofday( &dm.deadline, 0 );
            uchar buf[2048];
            for ( ;; ) {
                int n = file.readBlock( (char*)buf, sizeof(buf) );
                if ( n > 0 ) {
                    // Drain the block (vendor inner loop @0x45853c: two
                    // exits — used <= 0 or n exhausted — both go to the
                    // next readBlock).
                    uchar* p = buf;
                    for ( ;; ) {
                        int used = dm.decoder->decode( p, n );
                        if ( used <= 0 )
                            break;
                        n -= used;
                        if ( n <= 0 )
                            break;
                        p += used;
                    }
                }
                else {
                    // EOF (or error)
                    if ( DirectMovie::killed || dm.m_looping < 0 )
                        break;
                    if ( dm.m_looping != 0 && --dm.m_looping == 0 )
                        break;
                    ::signal( SIGTERM, SIG_DFL );
                    // virtual dispatch through the QIODevice base (vendor: a
                    // vtable call, not a direct QFile::at import)
                    QIODevice &dev = file;
                    dev.at( 0 );
                    delete dm.decoder;
                    dm.decoder = new QImageDecoder( &dm );
                }
            }
            // VENDOR QUIRK: `decoder` is never deleted here — leaked on
            // every exit path.
        }
    }   // ~QFile, ~gifPath, ~dir, ~DirectMovie (delete painter/pixmap)
    exit( 0 );
}

// Vendor: B @0x4d38f0 (unmangled `splash`, right before DirectMovie::
// killed @0x4d38f4) — tentative/COMMON definition. Exactly one TU
// (main.cpp) includes this header.
SplashScreen* splash;

#endif // SPLASHSCREEN_H
