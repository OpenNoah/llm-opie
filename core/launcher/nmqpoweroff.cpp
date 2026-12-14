/**********************************************************************
 ** NMQPowerOff — np1000 full-screen "powering off" dialog.
 ** RECONSTRUCTED from the vendor qpe binary (06-opie.md round 27y).
 ** WIP: ctor / timeout / hide / eventFilter decoded from the
 ** disassembly; the pixmap-display call and hide()'s target are marked
 ** RE-FINE (both tail/call through unresolved GOT slots in the vendor
 ** binary). Not yet byte-faithful.
 **********************************************************************/
#include "nmqpoweroff.h"

#include <qtimer.h>
#include <qevent.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>

// vendor local helper @0x46253c (called 5x from timeout()):
//   printf("#%s#\n", cmd);  then  system(cmd);   (tail)
static void nmPowerOffExec( const char *cmd )
{
    printf( "#%s#\n", cmd );
    system( cmd );
}

NMQPowerOff::NMQPowerOff( QWidget *parent, const char *name,
                          bool modal, uint flags )
    : QDialog( parent, name, modal, flags )
{
    // vendor ctor @0x466c78 — order below matches the disassembly:
    installEventFilter( this );                          // 0x466cd4
    QString path = QPEApplication::qpeDir();             // 0x466ce4
    path += "pics/np1000/systemsettings/poweroff.png";   // fromLatin1 0x466d18 + operator+= 0x466d34
    QPixmap pm( path );                                  // 0x466d90
    // RE-FINE: 0x466db4 calls a QWidget method with the pixmap via GOT slot
    //   0x4d36b4 (file value 0, unresolved). setBackgroundPixmap(const
    //   QPixmap&) is the natural fit (qwidget.h:229) for showing the image;
    //   the local pm is then destructed (0x466dcc) — QPixmap is refcounted so
    //   the background keeps it alive. Verify the exact method.
    setBackgroundPixmap( pm );
    showFullScreen();                                    // 0x466e70
    m_timer = new QTimer( this );                        // operator new 0x466e88 + QTimer::QTimer 0x466ea0
    m_timer->start( 3000, FALSE );                       // 0x466ec4 (li a1,3000), singleShot=FALSE
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( timeout() ) ); // 0x466ee0
}

NMQPowerOff::~NMQPowerOff()
{
}

void NMQPowerOff::hide()
{
    // vendor @0x462a54: pure tail-call (`lw t9,GOT; jr t9`) via slot
    //   0x4d2c44, file value 0 with no JUMP_SLOT reloc — an unresolved
    //   vendor stub. RE-FINE: confirm the target (QWidget::hide() assumed).
    QWidget::hide();
}

void NMQPowerOff::timeout()
{
    // vendor @0x46258c: `if (m_timer->id >= 0) m_timer->stop();`
    //   (a0 = member[168] = QTimer*; +36 = QTimer::id; after the ctor's
    //   start(3000) the id is >= 0, so the guard is effectively always true
    //   and stop() runs). Then the np1000 power-off sequence, each command
    //   via the nmPowerOffExec() helper (printf "#%s#\n" + system).
    m_timer->stop();
    nmPowerOffExec( "/sbin/noah_net_power_manager.sh suspend" );
    nmPowerOffExec( "echo  0 > /proc/jz/rtc " );
    nmPowerOffExec( " /opt/QtPalmtop/bin/opiealarm  " );
    nmPowerOffExec( " /bin/sync " );
    nmPowerOffExec( " echo 1 > /proc/sys/pm/poweroff " );
}

bool NMQPowerOff::eventFilter( QObject *, QEvent * )
{
    // vendor @0x462a70: `jr ra; move v0,zero` — return FALSE (eats nothing).
    return FALSE;
}
