/*
 * NK2LineEdit -- see nk2lineedit.h.
 *
 * keyPressEvent is translated from the vendor disassembly (NK2LineEdit::keyPressEvent,
 * vaddr 0x474a4, 4660 bytes). Block addresses are given in the comments. Literal data was
 * read from the vendor rodata:
 *   T1 (19 keys, copied to the stack by the vendor): 0x30..0x39, 0x2e '.', 0x1003 Backspace,
 *      0x1007 Delete, 0x1013 Up, 0x1015 Down, 0x1012 Left, 0x1014 Right, 0x1016 PageUp,
 *      0x1017 PageDown.
 *   T2 (13 keys, the vendor copies 13 words): 0x30..0x39, 0x2e, 0x1003, 0x1007, with the
 *      texts "0".."9", ".", "del", "del".
 *   Strings: "-", "del", "clr", "0", ".".
 * The vendor's QString temporaries and refcounts are managed by Qt here.
 * RE: no runtime test (Qt cannot be run under qemu-mipsel for the FP paths); verified by
 * reading against the disassembly.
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
    /* 474e0..474f0: mouse-input mode is off: the widget's own handler, flag unchanged */
    if ( mouseInputFlag == 0 ) {
        QWidget::keyPressEvent( e );
        return;
    }
    int key = e->key();

    /* 47500..478ec: Return (0x1004) and Enter (0x1005) end the mouse-input mode */
    if ( key == 0x1004 || key == 0x1005 ) {
        QWidget::keyPressEvent( e );
        mouseInputFlag = 0;
        return;
    }

    /* 47748..47c38: Escape (0x1000) ends the mouse-input mode and goes to QLineEdit */
    if ( key == 0x1000 ) {
        mouseInputFlag = 0;
        QLineEdit::keyPressEvent( e );
        return;
    }

    /* 47758..47778: linear search of T1 (19 words, sp+216..sp+292) */
    static const int kT1[19] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
                                 0x2e, 0x1003, 0x1007, 0x1013, 0x1015, 0x1012, 0x1014,
                                 0x1016, 0x1017 };
    bool inT1 = false;
    for ( int i = 0; i < 19; i++ ) {
        if ( kT1[i] == key ) {
            inT1 = true;
            break;
        }
    }
    if ( !inT1 ) {                       /* 47c18 */
        mouseInputFlag = 0;
        QWidget::keyPressEvent( e );
        return;
    }

    /* 4777c..477d8: selection of the text path (4794c) and of the Backspace (483e0) and
     * Delete (4831c) blocks. Backspace and Delete take the text path when the text has at
     * least two characters (483f8, 48340); otherwise they take the digit path with "del". */
    bool textPath = hasMarkedText();
    if ( !textPath ) {
        /* 47794..477d4: 0x1005 is dead here (handled above); the rest move the cursor */
        textPath = key == 0x1005 || key == 0x1012 || key == 0x1013 || key == 0x1014 ||
                   key == 0x1015 || key == 0x1016 || key == 0x1017;
    }
    if ( !textPath && ( key == 0x1003 || key == 0x1007 ) )
        textPath = text().length() >= 2;

    if ( textPath ) {
        /* 4794c: t104 = text() */
        QString t104 = text();
        if ( key == 0x1003 ) {
            /* 47d34..47dfc: Backspace at the start of a text of two or more characters
             * moves the cursor to 1 (when t104 is not empty) */
            QString t84 = text();
            if ( t84.length() >= 2 && cursorPosition() == 0 && t104.length() != 0 )
                setCursorPosition( cursorPosition() + 1 );
        } else if ( key == 0x1007 ) {
            /* 47c6c..47d2c: Delete with the cursor at the end moves the cursor back one */
            int c = cursorPosition();
            QString t80 = text();
            if ( c == (int)t80.length() && cursorPosition() == (int)t104.length() )
                setCursorPosition( cursorPosition() - 1 );
        }

        /* 4797c..47a70: t76 = text(), M = markedText() */
        QString t76 = text();
        QString m = markedText();
        if ( t76.length() == m.length() && key == 0x2e ) {        /* 47a70 -> 47e04 */
            mouseInputFlag = 0;
            return;
        }

        /* 47ab4..47e2c: '.' with a '.' in t104 and no '.' in M goes to the digit path
         * (47834); everything else goes to QLineEdit (47acc) */
        bool toDigits = t104.find( QChar( '.' ), 0, true ) != -1 && key == 0x2e &&
                        m.find( QChar( '.' ), 0, true ) == -1;
        if ( !toDigits ) {
            mouseInputFlag = 0;
            QLineEdit::keyPressEvent( e );                        /* 47acc */
            return;
        }
    }

    /* 47834..47858: table2 search (vendor loop is 17 iterations; the words past the 13
     * table entries are QString pointers that never equal a key that reaches this point,
     * because every key here is one of the 13 table2 keys) */
    static const int kT2[13] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
                                 0x2e, 0x1003, 0x1007 };
    static const char *kT2Text[13] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
                                       ".", "del", "del" };
    int idx = -1;
    for ( int i = 0; i < 13; i++ ) {
        if ( kT2[i] == key ) {
            idx = i;
            break;
        }
    }
    if ( idx < 0 )
        return;                                                   /* not reached */
    QString txt( kT2Text[idx] );                                  /* 47f04: sp+100 */

    /* 47860..47898: no focus: the mode ends and nothing is entered */
    if ( !hasFocus() ) {
        mouseInputFlag = 0;
        return;
    }

    /* 47f28..47f54: at the start, '0' and '.' are ignored; the flag is unchanged (47b64) */
    if ( cursorPosition() == 0 && ( key == 0x30 || key == 0x2e ) )
        return;

    int s1 = cursorPosition();                                    /* 47f70 */
    QString t = text();                                           /* 47f74: sp+108 */

    /* 47f9c..48058: the sign text (not produced by table2; kept as the vendor has it):
     * t = QString::number(0 - t.toDouble(), 'g', 14), cursor + 1 */
    bool ins = false;
    if ( txt.compare( QString( "-" ) ) == 0 ) {                   /* 4800c */
        double v = t.toDouble( 0 );                               /* 48014 */
        t = QString::number( 0.0 - v, 'g', 14 );                  /* 48034..48058 */
        s1 = s1 + 1;                                              /* 480b0 */
    }
    /* 48150..481b8: "del" (Backspace or Delete on a short text, or the "del" key) */
    else if ( txt.compare( QString( "del" ) ) == 0 ) {
        if ( t.compare( QString( "0" ) ) == 0 ) {                 /* 48230: nothing */
        } else if ( t.length() < 2 ) {                            /* 48248 */
            t = "0";                                              /* 48434 */
            s1 = 1;                                               /* 4844c */
        } else {
            t.remove( t.length() - 1, 1 );                        /* 48254 */
            if ( t.compare( QString( "-" ) ) == 0 ) {             /* 482a8 */
                t = "0";                                          /* 48300 */
                s1 = 1;                                           /* 48318 */
            }
        }
    }
    /* 48450..48448: "clr" (not produced by table2; kept as the vendor has it) */
    else if ( txt.compare( QString( "clr" ) ) == 0 ) {
        t = "0";
        s1 = 1;
    }
    /* 484c4..48568: '.' is inserted only when t has no '.' yet */
    else if ( txt.compare( QString( "." ) ) == 0 ) {
        ins = t.find( QChar( '.' ), 0, true ) == -1;
    }
    /* 4863c..486c4: a digit replaces a lone "0" */
    else if ( t.compare( QString( "0" ) ) == 0 ) {
        t = txt;                                                  /* 486c0 */
    }
    /* 48578..485d0: otherwise the digit is inserted at the cursor */
    else {
        ins = true;
    }

    if ( ins && t.length() < 14 ) {                               /* 48578: fewer than 14 */
        t.insert( s1, txt );                                      /* 485a8..485c0 */
        s1 = s1 + 1;                                              /* 485d0 */
    }

    /* 480b4..480e0: setText(t), setCursorPosition(s1); then 4787c: the mode ends */
    setText( t );
    setCursorPosition( s1 );
    mouseInputFlag = 0;
}

#include "nk2lineedit.moc"
