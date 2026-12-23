/*
 * nk2multilineedit.cpp -- NK2LineEdit, NK2MultiLineEdit and NMQTextView (see nk2multilineedit.h).
 */
#include <iostream>
#include "nk2multilineedit.h"

#include <qscrollbar.h>
#include <qevent.h>

/*
 * NK2LineEdit -- see the header.
 *
 * keyPressEvent follows the vendor (NK2LineEdit::keyPressEvent, vaddr 0x474a4, 4660
 * bytes): the two key tables and the QString table are local arrays, copied per call as
 * the vendor does (key values read from the vendor .data). Not identical
 * (same size): the place of a few blocks, among them the Backspace-at-the-start test.
 * RE: no runtime test (verified against the disassembly only).
 */
// RE: global set by the SciCal screens; the vendor exports it. Its writers are not
// reconstructed yet.
int mouseInputFlag = 0;

NK2LineEdit::NK2LineEdit( QWidget *parent, const char *name )
    : QLineEdit( parent, name )
{
}

NK2LineEdit::NK2LineEdit( const QString &text, QWidget *parent, const char *name )
    : QLineEdit( text, parent, name )
{
}

NK2LineEdit::~NK2LineEdit()
{
}

void NK2LineEdit::keyPressEvent( QKeyEvent *e )
{
    if ( mouseInputFlag == 0 ) {
        QWidget::keyPressEvent( e );
        return;
    }
    if ( e->key() == Key_Return || e->key() == Key_Enter ) {
        mouseInputFlag = 0;
        QWidget::keyPressEvent( e );
        return;
    }

    QString str;
    int keys[13] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace,
                     Key_Delete };
    QString texts[13] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "del" };
    int keys1[19] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', Key_Backspace,
                      Key_Delete, Key_Up, Key_Down, Key_Left, Key_Right, Key_Prior, Key_Next };

    if ( e->key() == Key_Escape ) {
        mouseInputFlag = 0;
        QLineEdit::keyPressEvent( e );
        return;
    }
    bool found = false;
    for ( int i = 0; i < 19; i++ ) {
        if ( e->key() == keys1[i] ) {
            found = true;
            break;
        }
    }
    if ( !found ) {                     // not a calculator key
        mouseInputFlag = 0;
        QWidget::keyPressEvent( e );
        return;
    }

    // Editing keys (and Backspace/Delete on a text of two or more characters) go to
    // QLineEdit, except a '.' that is not yet in the unmarked text. Vendor: the Delete
    // test reads the text length twice.
    if ( hasMarkedText() || e->key() == Key_Enter || e->key() == Key_Left ||
         e->key() == Key_Right || e->key() == Key_Up || e->key() == Key_Down ||
         e->key() == Key_Prior || e->key() == Key_Next ||
         ( e->key() == Key_Backspace && text().length() >= 2 ) ||
         ( e->key() == Key_Delete && text().length() >= 2 && text().length() >= 2 ) ) {
        QString t = text();
        if ( e->key() == Key_Backspace ) {
            // Backspace at the start: the cursor moves one right first.
            if ( text().length() >= 2 ) {
                if ( cursorPosition() == 0 && t.length() != 0 )
                    setCursorPosition( cursorPosition() + 1 );
            }
        }
        if ( e->key() == Key_Delete ) {
            // Delete at the end: the cursor moves one left first.
            if ( cursorPosition() == (int)text().length() ) {
                if ( cursorPosition() == (int)t.length() )
                    setCursorPosition( cursorPosition() - 1 );
            }
        }
        int len = text().length();
        QString m;
        m = markedText();
        if ( len == (int)m.length() && e->key() == '.' ) {
            mouseInputFlag = 0;         // '.' over the whole text: dropped
            return;
        }
        if ( !( t.find( QChar( '.' ), 0, TRUE ) != -1 && e->key() == '.' &&
                m.find( QChar( '.' ), 0, TRUE ) == -1 ) ) {
            mouseInputFlag = 0;
            QLineEdit::keyPressEvent( e );
            return;
        }
    }

    // Vendor quirk: the search runs 17 entries, 4 past the end of keys (into the texts'
    // data pointers, never equal to a key); every key that gets here is in keys.
    for ( int i = 0; i < 17; i++ ) {
        if ( e->key() == keys[i] ) {
            str = texts[i];
            break;
        }
    }
    if ( hasFocus() ) {
        // At the start, '0' and '.' are ignored (the mode stays on).
        if ( cursorPosition() == 0 && ( e->key() == '0' || e->key() == '.' ) )
            return;
        int pos = cursorPosition();
        QString t = text();
        if ( str.compare( QString( "-" ) ) == 0 ) {          // never produced by the tables
            t = QString::number( 0 - t.toDouble( 0 ), 'g', 14 );
            pos++;
        } else if ( str.compare( QString( "del" ) ) == 0 ) {
            if ( t.compare( QString( "0" ) ) == 0 ) {
            } else if ( (int)t.length() < 2 ) {
                t = "0";
                pos = 1;
            } else {
                t = t.remove( t.length() - 1, 1 );
                if ( t.compare( QString( "-" ) ) == 0 ) {
                    t = "0";
                    pos = 1;
                }
            }
        } else if ( str.compare( QString( "clr" ) ) == 0 ) {   // never produced by the tables
            t = "0";
            pos = 1;
        } else if ( str.compare( QString( "." ) ) == 0 ) {
            if ( t.find( QChar( '.' ), 0, TRUE ) == -1 && (int)t.length() < 14 ) {
                t = t.insert( cursorPosition(), str );
                pos++;
            }
        } else if ( t.compare( QString( "0" ) ) == 0 ) {
            t = str;                    // a digit replaces a lone "0"
        } else if ( (int)t.length() < 14 ) {
            t = t.insert( cursorPosition(), str );
            pos++;
        }
        setText( t );
        setCursorPosition( pos );
    }
    mouseInputFlag = 0;
}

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

NMQTextView::NMQTextView( QWidget *parent, const char *name )
    : QTextView( parent, name )
{
}

NMQTextView::~NMQTextView()
{
}
