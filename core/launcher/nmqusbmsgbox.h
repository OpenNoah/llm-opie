/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add51):
**
** The vendor's Opie::Ui::NMQUSBMsgBox — the USB notification dialog of
** the np1000 power/USB flow (ServerApplication::usbChange creates one,
** member @0x64 of ServerApplication; the ctor nulls it; the powerChange/
** apmTimeout gates skip the power flow while it has widget_state bit 2).
**
** Reconstructed from the vendor decompilation (ctor @ 0x475fd8, dtor @
** 0x475dc4, hide @ 0x475e7c, eventFilter @ 0x475e98, show @ 0x475ed8):
**   - a full-screen QDialog (showFullScreen in the ctor) with the np1000
**     USB background image (qpeDir() + "pics/np1000/systemsettings/usb.png"
**     as a setBackgroundPixmap), StrongFocus, setFocus, and a SELF event
**     filter that CONSUMES the ESC key (QKeyEvent key == Qt::Key_Escape =
**     0x1000 — verified via QKeyEvent's ushort k field; the vendor compares
**     *(short*)(e+0x10) == 0x1000 on KeyPress(6)/KeyRelease(7));
**   - show() = center on the desktop (the vendor reads the raw crect
**     fields: (desk.w - desk.x + 1)/2 - (this.w - this.x + 1)/2 per axis —
**     move() is virtual (qwidget.h:350) so the vendor's vtable[47] call ==
**     our move()) + QWidget::show();
**   - hide() = QWidget::hide() (the vendor's hide is a pure tail call).
**   - size 0xcc = 204 (the vendor's usbChange operator_new(0xcc)):
**     QDialog(168) + QPixmap@0xa8 (16) + 20 dead bytes (0xb8-0xcb — the
**     ctor/dtor/ALL methods never touch them; padded to match the vendor's
**     allocation size).
**
** RE-FINE: the .rodata strings adjacent to the vendor's className carry
** 'hide()' + 'eventFilter(QObject*,QEvent*)' — possibly this class's slot
** metadata (hide() as a slot?). The tree's NMQShutDown family pattern
** (nmqshutdown.h — hide() public non-slot, eventFilter protected virtual)
** is followed here; the moc-metadata difference is unresolved.
**********************************************************************/

#ifndef NMQUSBMSGBOX_H
#define NMQUSBMSGBOX_H

#include <qdialog.h>
#include <qpixmap.h>

namespace Opie {
namespace Ui {

class NMQUSBMsgBox : public QDialog
{
    Q_OBJECT
public:
    NMQUSBMsgBox( QWidget *parent = 0, const char *name = 0,
                  bool modal = FALSE, WFlags f = 0 );
    virtual ~NMQUSBMsgBox();

    void show();
    void hide();

protected:
    // the self-installed event filter — consumes ESC (Key_Escape) so the
    // USB dialog cannot be dismissed with the keyboard.
    virtual bool eventFilter( QObject *o, QEvent *e );

private:
    QPixmap m_pixmap;          // vendor @0xa8 (default-constructed in the
                               // ctor, destroyed in the dtor, never used —
                               // the background pixmap is a ctor temporary)
    char    m_np1000Reserved[20];  // vendor @0xb8-0xcb — 20 dead bytes
                               // (never touched; padded so sizeof == 0xcc)
};

}
}

#endif // NMQUSBMSGBOX_H
