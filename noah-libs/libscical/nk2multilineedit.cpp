/*
 * NK2MultiLineEdit -- see nk2multilineedit.h.
 */
#include "nk2multilineedit.h"

#include <qscrollbar.h>
#include <qevent.h>
#include <qstring.h>

NK2MultiLineEdit::NK2MultiLineEdit( QWidget *parent, const char *name )
    : QMultiLineEdit( parent, name )
{
    connect( this, SIGNAL(textChanged ()), this, SLOT(textChangeEvent()) );
}

NK2MultiLineEdit::~NK2MultiLineEdit()
{
}

void NK2MultiLineEdit::focusInEvent( QFocusEvent * )
{
    // RE: the vendor body is empty (a plain return).
}

void NK2MultiLineEdit::keyPressEvent( QKeyEvent *e )
{
    /* RE VERIFIED identical 2026-12-15 (fix pass round 2d) against the vendor
     * (0x470f4, 944 B vs our 872 B — the delta is codegen: the vendor tests the ten
     * digits with a beq chain while we use the (key-48)<10 range check, and keeps
     * separate QString-temporary release blocks).  Same call-for-call: setReadOnly
     * (vtable 568, 0); key read as ushort @16 (lhu); Return/Enter (0x1004/0x1005) ->
     * signal + setReadOnly(568,1) + return; text(); digits 0x30..0x39 -> compare
     * ("0") == 0 -> backspace (vtable 612); Up/Down/Prior/Next (0x1013/0x1015/
     * 0x1016/0x1017) straight to the base; Backspace (0x1003) -> txt.length()
     * (QStringData len @+12, slti 2) < 2 -> setText ("0", vtable 564) +
     * setReadOnly(568,1) + return (NO base call); '.' -> fromLatin1(".") +
     * find(".",0,TRUE) != -1 -> setReadOnly + return, else base; every other key ->
     * setReadOnly(568,1) + return (vendor 0x471e4 bne -> 0x47358, also no base call);
     * tail: QMultiLineEdit::keyPressEvent + setReadOnly(568,1). */
    setReadOnly( FALSE );

    if ( e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter ) {
        emit calculator_equ_process_signal();
        setReadOnly( TRUE );
        return;
    }

    QString txt = text();
    int key = e->key();
    if ( key >= 0x30 && key <= 0x39 ) {
        // A digit typed over the initial "0" replaces it.
        if ( txt.compare( QString( "0" ) ) == 0 )
            backspace();
    } else if ( key != Qt::Key_Up && key != Qt::Key_Down &&
                key != Qt::Key_Prior && key != Qt::Key_Next ) {
        if ( key == Qt::Key_Backspace ) {
            if ( txt.length() < 2 ) {
                setText( QString( "0" ) );
                setReadOnly( TRUE );
                return;
            }
        } else {
            // Only the decimal point gets through, and only once.
            if ( key != '.' ) {
                setReadOnly( TRUE );
                return;
            }
            if ( txt.find( QString::fromLatin1( "." ), 0, TRUE ) != -1 ) {
                setReadOnly( TRUE );
                return;
            }
        }
    }
    QMultiLineEdit::keyPressEvent( e );
    setReadOnly( TRUE );
}

void NK2MultiLineEdit::mouseReleaseEvent( QMouseEvent *e )
{
    QMultiLineEdit::mouseReleaseEvent( e );
    deselect();
}

void NK2MultiLineEdit::textChangeEvent()
{
    QScrollBar *sb = verticalScrollBar();
    sb->setValue( verticalScrollBar()->maxValue() );
}

#include "nk2multilineedit.moc"
