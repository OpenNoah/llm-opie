#include "NSSLineLabel.h"

NSSLineLabel::NSSLineLabel( int type, QWidget *parent, const char *name )
    : MyCDQLabel( parent, name )
{
    setFrameStyle( Box | Raised );
    if ( type == 0 )
        setAlignment( AlignRight | AlignVCenter );
    else
        setAlignment( AlignLeft | AlignVCenter );
    setBackgroundColor( white );
    setTextFormat( RichText );
    setFixedWidth( 120 );
}

NSSLineLabel::~NSSLineLabel()
{
}

void NSSLineLabel::setLabelPoint( int x, int y )
{
    m_point.x = x;
    m_point.y = y;
}

void NSSLineLabel::mouseReleaseEvent( QMouseEvent * )
{
    emit clicked();
}

QString NSSLineLabel::getLabelName()
{
    return m_point.name;
}

// RE: not called.
QString NSSLineLabel::getLabelId()
{
    return m_point.id;
}

void NSSLineLabel::setLabelId( QString id )
{
    m_point.id = id;
}

void NSSLineLabel::setTextColor( const QColor &color )
{
    QPalette pal = palette();
    pal.setColor( QColorGroup::Text, color );
    setPalette( pal );
}

void NSSLineLabel::setLabelName( QString name )
{
    setText( tr( name.latin1() ) );
    m_point.name = name;
}
