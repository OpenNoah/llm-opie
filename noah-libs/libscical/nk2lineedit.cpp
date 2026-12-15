/*
 * NK2LineEdit -- see nk2lineedit.h.
 *
 * RE: PARTIAL. keyPressEvent reconstructs the vendor's entry checks that the decompile
 * shows clearly: the mouseInputFlag switch, Return/Enter, and the early exit to
 * QLineEdit::keyPressEvent. The rest of the vendor function (about 560 lines of the
 * decompile: a 17-entry key table, QString temporaries, the marked-text (input method)
 * hooks, and the signal emission for the mouse-input keys) is NOT reconstructed. Those
 * keys currently reach QLineEdit::keyPressEvent unchanged.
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
        QLineEdit::keyPressEvent( e );
        return;
    }
    if ( e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter ) {
        mouseInputFlag = 0;
        QLineEdit::keyPressEvent( e );
        return;
    }
    // RE: partial. The vendor's key table and input-method path are not reconstructed;
    // the key goes to the base class unchanged.
    QLineEdit::keyPressEvent( e );
}

#include "nk2lineedit.moc"
