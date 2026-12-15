/*
 * NMShiftLabel -- see nmshiftlabel.h. Bodies follow the vendor disassembly (callee order
 * checked with cmp-callseq.py). The moc output is included at the end.
 */
#include "nmshiftlabel.h"

#include <qpainter.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qwhatsthis.h>
#include <qevent.h>
#include <qcursor.h>

NMShiftLabel::NMShiftLabel( QWidget * parent, const char * name, WFlags f )
    : QWidget( parent, name, f ), m_text( "" )
{
    m_textWidth = 0;
    m_offset = 0;
}

NMShiftLabel::~NMShiftLabel()
{
}

void NMShiftLabel::setText( const QString & text )
{
    m_text = text;
    m_offset = 0;
    QFontMetrics fm( font() );
    m_textWidth = fm.width( m_text, -1 );
    m_textHeight = fm.height();
    update();
}

void NMShiftLabel::moveText( int dx )
{
    int off = m_offset + dx;
    m_offset = off;
    if ( dx < 1 ) {
        // Scrolled left past the start: wrap to the right edge.
        if ( dx < 0 && off + m_textWidth < 0 )
            m_offset = width();
    } else if ( off - width() > 0 ) {
        // Scrolled right past the widget: wrap to the start (text offset is negative).
        m_offset = -m_textWidth;
    }
    update();
}

void NMShiftLabel::paintEvent( QPaintEvent * e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
    p.drawText( m_offset, m_textHeight, m_text, -1 );
}

void NMShiftLabel::mousePressEvent( QMouseEvent * )
{
    // RE: the vendor takes the cursor position (QCursor::pos), not the event position.
    QWhatsThis::enterWhatsThisMode( TRUE, 0 );
    QPoint p = QCursor::pos();
    QWhatsThis::leaveWhatsThisMode( m_text, p );
}

#include "nmshiftlabel.moc"
