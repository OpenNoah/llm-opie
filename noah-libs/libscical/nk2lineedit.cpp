/*
 * NK2LineEdit -- see nk2lineedit.h.
 *
 * keyPressEvent follows the vendor (NK2LineEdit::keyPressEvent, vaddr 0x474a4, 4660
 * bytes): the two key tables and the QString table are local arrays, copied per call as
 * the vendor does (key values read from the vendor .data). Not identical
 * (same size): the place of a few blocks, among them the Backspace-at-the-start test.
 * RE: no runtime test (verified against the disassembly only).
 */
#include "nk2lineedit.h"

#include <qevent.h>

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

#include "nk2lineedit.moc"
