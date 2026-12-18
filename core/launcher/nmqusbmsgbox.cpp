/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add51):
** the Opie::Ui::NMQUSBMsgBox implementation — see nmqusbmsgbox.h.
**********************************************************************/

#include "nmqusbmsgbox.h"

#include <qtopia/qpeapplication.h>
#include <qapplication.h>   // qApp->desktop() returns QWidget* (no QDesktop
                            // class in vanilla Qt 2.3.10)
#include <qevent.h>

namespace Opie {
namespace Ui {

NMQUSBMsgBox::NMQUSBMsgBox( QWidget *parent, const char *name,
                            bool modal, WFlags f )
    : QDialog( parent, name, TRUE, (WFlags)( f | WStyle_Customize ) )
{
    // np1000 vendor (ctor @ 0x475fd8): the base call FORCES modal=TRUE
    // (`li a3,1` @0x476008) and passes f|0x10 (WStyle_Customize — `ori
    // v0,v0,0x10` @0x476004, spilled as the o32 5th arg) regardless of the
    // incoming modal/f. Then: the np1000 USB background image
    // (qpeDir() + "pics/np1000/systemsettings/usb.png" — the exact string),
    // StrongFocus (the vendor's setFocusPolicy(3)), setFocus, full screen,
    // and the SELF event filter that consumes ESC.
    // vendor: one full-expression of temporaries -- the pixmap and strings
    // die before setFocusPolicy (2026-12-18; was a named pix).
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir()
                                  + "pics/np1000/systemsettings/usb.png" ) );
    setFocusPolicy( StrongFocus );
    setFocus();
    showFullScreen();
    installEventFilter( this );
}

NMQUSBMsgBox::~NMQUSBMsgBox()
{
}

void NMQUSBMsgBox::show()
{
    // np1000 vendor (show @ 0x475ed8, add83 RE — the earlier transcription
    // was WRONG): center on the desktop, then show:
    // move( desktop.width()/2 - this->width()/2, desktop.height()/2 -
    // this->height()/2 ). The vendor calls qApp->desktop() TWICE (once per
    // axis — NO QRect local: the x-axis reads [dg+0x4C]/[dg+0x54] = x1/x2,
    // the y-axis [dg+0x50]/[dg+0x58] = y1/y2 — the inline width()/
    // height() = x2-x1+1 (qwidget.h:691/qrect.h:233) on the cached crect;
    // the this-side fields come from s1 = this+0x4C, captured in the FIRST
    // desktop() call's DELAY SLOT (a0 was still `this` — static desktop()
    // needs no a0). width()/2 is the SIGNED division — gcc's srl-31+addu+
    // sra dance. The old "(w - x + 1)/2" transcription misread x2-x1 as
    // width-x (wrong for non-origin geometries). move() = vtable slot 47
    // (0xbc, preloaded); QDialog::show() is the tail call (jr t9; the
    // 2026-12-18 call sweep: it was QWidget::show(), which skips QDialog's
    // modal handling).
    move( qApp->desktop()->width() / 2 - width() / 2,
          qApp->desktop()->height() / 2 - height() / 2 );
    QDialog::show();
}

void NMQUSBMsgBox::hide()
{
    // np1000 vendor (hide @ 0x475e7c): a pure base-class hide (tail call) to
    // QDialog::hide() (the 2026-12-18 call sweep; was QWidget::hide()).
    QDialog::hide();
}

bool NMQUSBMsgBox::eventFilter( QObject *o, QEvent *e )
{
    // np1000 vendor (eventFilter @ 0x475e98): CONSUME the ESC key
    // (Qt::Key_Escape = 0x1000 — QKeyEvent stores the key as a ushort; the
    // vendor compares *(short*)(e+0x10) == 0x1000) on KeyPress(6)/
    // KeyRelease(7); everything else passes through (returns false).
    if ( o == this && ( e->type() == QEvent::KeyPress ||
                        e->type() == QEvent::KeyRelease ) )
        return ((QKeyEvent*)e)->key() == Qt::Key_Escape;
    return false;
}

}
}
