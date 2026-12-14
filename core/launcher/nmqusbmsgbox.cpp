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
    QPixmap pix( QPEApplication::qpeDir() +
                 QString::fromLatin1( "pics/np1000/systemsettings/usb.png", -1 ),
                 0, 0 );
    setBackgroundPixmap( pix );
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
    // np1000 vendor (show @ 0x475ed8): center on the desktop, then show.
    // The vendor reads the raw crect fields (x@0x4c, w@0x54 / y@0x50,
    // h@0x58): move((desk.w - desk.x + 1)/2 - (this.w - this.x + 1)/2, ...)
    // per axis; move() is virtual (qwidget.h:350) so the vendor's vtable[47]
    // call is our move().
    QRect dg = qApp->desktop()->geometry();
    QRect rg = geometry();
    move( (dg.width() - dg.x() + 1) / 2 - (rg.width() - rg.x() + 1) / 2,
          (dg.height() - dg.y() + 1) / 2 - (rg.height() - rg.y() + 1) / 2 );
    QWidget::show();
}

void NMQUSBMsgBox::hide()
{
    // np1000 vendor (hide @ 0x475e7c): a pure base-class hide (tail call).
    QWidget::hide();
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
