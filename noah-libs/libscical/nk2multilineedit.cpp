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

// Formula-entry line: digits replace an initial "0"; the arrows and Prior/Next pass through;
// Backspace on one character leaves "0"; '.' only once; Return/Enter is '='; every other
// key is swallowed. The widget is read-only except while a key is handled.
// Not identical: two registers swapped, and one ~QString block is placed at the end.
void NK2MultiLineEdit::keyPressEvent( QKeyEvent *e )
{
    setReadOnly( FALSE );

    if ( e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter ) {
        emit calculator_equ_process_signal();
        setReadOnly( TRUE );
        return;
    }

#ifdef NOAH_HOST_PORT
    // The vendor edits the text alone, and the next button shows the
    // calculator's buffer again, without what was typed: the page takes the
    // keys as clicks of its buttons (NK2ScicalImpl::keyPressEvent).
    if ( e->key() != Qt::Key_Up && e->key() != Qt::Key_Down &&
         e->key() != Qt::Key_Prior && e->key() != Qt::Key_Next ) {
        setReadOnly( TRUE );
        e->ignore();
        return;
    }
#endif

    QString txt = text();
    if ( e->key() == Qt::Key_0 ||
         e->key() == Qt::Key_1 ||
         e->key() == Qt::Key_2 ||
         e->key() == Qt::Key_3 ||
         e->key() == Qt::Key_4 ||
         e->key() == Qt::Key_5 ||
         e->key() == Qt::Key_6 ||
         e->key() == Qt::Key_7 ||
         e->key() == Qt::Key_8 ||
         e->key() == Qt::Key_9 ) {
        if ( txt.compare( QString( "0" ) ) == 0 )      // a digit over the initial "0"
            backspace();
    } else if ( e->key() == Qt::Key_Up || e->key() == Qt::Key_Down ||
                e->key() == Qt::Key_Prior || e->key() == Qt::Key_Next ) {
    } else if ( e->key() == Qt::Key_Backspace ) {
        if ( (int)txt.length() < 2 ) {
            setText( QString( "0" ) );
            setReadOnly( TRUE );
            return;
        }
    } else if ( e->key() == Qt::Key_Period ) {
        if ( txt.find( QString::fromLatin1( "." ), 0, TRUE ) != -1 ) {
            setReadOnly( TRUE );
            return;
        }
    } else {
        setReadOnly( TRUE );
        return;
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
