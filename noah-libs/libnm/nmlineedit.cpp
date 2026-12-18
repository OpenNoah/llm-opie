/*
 * NMLineEdit -- see nmlineedit.h.
 */
#include "nmlineedit.h"

#include <qevent.h>

NMLineEdit::NMLineEdit( QWidget *parent, const char *name )
    : QLineEdit( parent, name )
{
    m_showComment = FALSE;
}

NMLineEdit::~NMLineEdit()
{
}

QString NMLineEdit::comment() const
{
    QString result;
    if ( m_comment.length() != 0 )
        result = m_comment.mid( 1, m_comment.length() - 2 );
    return result;
}

QString NMLineEdit::text() const
{
    // Audit 2026-12-15 (libnm 2): while the comment is shown the vendor returns a null
    // string (a copy of an empty local), not the comment; it calls QLineEdit::text() only
    // when the flag is clear.
    QString str;
    if ( m_showComment )
        return str;
    return QLineEdit::text();
}

void NMLineEdit::setComment( const QString &comment )
{
    if ( comment.length() == 0 ) {
        m_comment = comment;
    } else {
        QString wrapped;
        wrapped += '<';
        wrapped += comment;
        QString copy( wrapped );
        copy += '>';
        m_comment = copy;
    }

    if ( !hasFocus() ) {
        bool show = text().length() == 0 || m_showComment;
        if ( show ) {
            m_showComment = TRUE;
            setText( m_comment );
        }
    }
}

void NMLineEdit::mousePressEvent( QMouseEvent *e )
{
    QLineEdit::mousePressEvent( e );
}

void NMLineEdit::focusInEvent( QFocusEvent *e )
{
    if ( m_showComment )
        clear();
    m_showComment = FALSE;
    QLineEdit::focusInEvent( e );
}

void NMLineEdit::focusOutEvent( QFocusEvent *e )
{
    bool show = text().length() == 0 && m_comment.length() != 0;
    if ( show ) {
        m_showComment = TRUE;
        setText( m_comment );
    }
    QLineEdit::focusOutEvent( e );
}

#include "nmlineedit.moc"
