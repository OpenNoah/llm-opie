/* noahrightclick.cpp - a right click as the device's long press, for
 * host-native builds (noah-qws; compiled with -DNOAH_HOST_RIGHT_CLICK).
 *
 * The vendor apps open context menus on a long press: each widget starts
 * its own timer on the press (VLE's canvas 300 ms, libqpe's RightOnHold
 * 1150 ms, ...) and shows the menu if the stylus is still down when it
 * fires.  A mouse has a right button for that.  QPEApplication's
 * qwsEventFilter, which sees every mouse event before Qt dispatches it,
 * hands them to noahRightClick():
 *  - while the right button is down, the app sees the left one (the
 *    stylus);
 *  - its release is held back until the long press has had its effect,
 *    that is until a popup, a modal dialog or another active window
 *    appears (then it goes out at once, as a finger lifted after the menu
 *    opened), or at the latest after NOAH_RIGHT_CLICK_HOLD ms (default
 *    1300, past the longest timer above).
 * A right click on a widget without a long press is a click on its
 * release, as a long press on the device is.
 *
 * Without NOAH_HOST_RIGHT_CLICK (the device build) nothing here is
 * compiled. */
#ifdef NOAH_HOST_RIGHT_CLICK

#include "noahrightclick.h"

#include <qapplication.h>
#include <qdatetime.h>
#include <qwidget.h>
#include <qwsevent_qws.h>

#include <stdlib.h>

namespace {

class Hold : public QObject {
public:
    Hold() : right( FALSE ), pending( FALSE ), replaying( FALSE ), timer( 0 ),
             popup0( 0 ), modal0( 0 ), active0( 0 )
    {
        const char *e = getenv( "NOAH_RIGHT_CLICK_HOLD" );
        holdMs = e && atoi( e ) > 0 ? atoi( e ) : 1300;
    }

    bool filter( QWSMouseEvent *me );

protected:
    void timerEvent( QTimerEvent * );

private:
    bool appeared() const
    {
        return qApp->activePopupWidget() != popup0 ||
               qApp->activeModalWidget() != modal0 ||
               qApp->activeWindow() != active0;
    }
    void flush();

    bool right;                 /* the right button is down, shown as left */
    bool pending;               /* its release is held back */
    bool replaying;
    int timer, holdMs;
    QTime since;                /* the right press */
    QWidget *popup0, *modal0, *active0;     /* at the right press */
    QWSMouseEvent::SimpleData release;
};

bool Hold::filter( QWSMouseEvent *me )
{
    if ( replaying )
        return FALSE;
    int &st = me->simpleData.state;
    const int buttons = Qt::LeftButton | Qt::RightButton | Qt::MidButton;

    if ( pending ) {
        if ( !( st & buttons ) )
            return TRUE;        /* the stylus is still down where it was */
        flush();                /* a new press: the release comes first */
    }
    if ( ( st & buttons ) == Qt::RightButton ) {
        if ( !right ) {
            right = TRUE;
            since.start();
            popup0 = qApp->activePopupWidget();
            modal0 = qApp->activeModalWidget();
            active0 = qApp->activeWindow();
        }
        st = ( st & ~Qt::RightButton ) | Qt::LeftButton;
        return FALSE;
    }
    if ( right && !( st & buttons ) ) {
        right = FALSE;
        if ( appeared() || since.elapsed() >= holdMs )
            return FALSE;       /* the long press has had its effect */
        release = me->simpleData;
        pending = TRUE;
        timer = startTimer( 20 );
        return TRUE;
    }
    right = FALSE;              /* other buttons joined: leave them alone */
    return FALSE;
}

void Hold::timerEvent( QTimerEvent * )
{
    if ( pending && ( appeared() || since.elapsed() >= holdMs ) )
        flush();
}

void Hold::flush()
{
    pending = FALSE;
    if ( timer )
        killTimer( timer );
    timer = 0;
    QWSMouseEvent ev;           /* fresh: its data pointer is its own */
    ev.simpleData = release;
    replaying = TRUE;
    qApp->qwsProcessEvent( &ev );
    replaying = FALSE;
}

}

bool noahRightClick( QWSMouseEvent *me )
{
    static Hold *hold = 0;
    if ( !hold )
        hold = new Hold;
    return hold->filter( me );
}

#endif
