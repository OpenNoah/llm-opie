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

    // np1000 vendor (add79 RE): the vendor's moc meta-object carries TWO
    // SLOTS — staticMetaObject 0x184 vs the tree's 0xb0 for zero entries:
    // hide() (access Public=2) + eventFilter(QObject*,QEvent*) (access
    // Protected=1), i.e. slot_tbl entries + new_metadata(2)/
    // new_metaaccess(2) + new_metaobject(..., slots, 2, NULL, 0, ...) +
    // set_slot_access. Decoded from the vendor's lazy-init codegen
    // (@0x486004): the `move s0,v0` at +0xc4 is the new_metaaccess CALL's
    // DELAY SLOT (captures new_metadata's result BEFORE the call clobbers
    // v0 — MIPS delay-slot semantics; s1 = the access array). The tree's
    // moc + gcc reproduce the vendor's moc codegen exactly (proven:
    // BatteryMeter::staticMetaObject 0x18c = 0x18c), so these two
    // declarations (hide BEFORE eventFilter — moc emits in declaration
    // order) restore the vendor's staticMetaObject. They were plain
    // methods upstream; the vendor simply listed them under slots.
public slots:
    void hide();

protected slots:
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
