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
