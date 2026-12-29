#include "NSSImgsDlg.h"

NSSImgLabel::NSSImgLabel( QWidget *parent, const char *name )
    : MyCDQLabel( parent, name )
{
    setFrameStyle( Box | Raised );
    setAlignment( AlignCenter );
    setBackgroundColor( white );
}

NSSImgLabel::~NSSImgLabel()
{
}

void NSSImgLabel::setLabelName( QString name )
{
    setBorderColor( blue );
    m_file = name;
}

void NSSImgLabel::setBorderColor( const QColor &color )
{
    setBackgroundColor( white );
    QPalette pal = palette();
    pal.setColor( QColorGroup::Dark, color );
    pal.setColor( QColorGroup::Base, color );
    pal.setColor( QColorGroup::Button, color );
    pal.setColor( QColorGroup::Background, color );
    setPalette( pal );
}

void NSSImgLabel::mouseReleaseEvent( QMouseEvent * )
{
    setBorderColor( red );
    NSSImgsDlg *dlg = new NSSImgsDlg( this );
    dlg->setText( m_file );
    dlg->exec();
    delete dlg;
    setBorderColor( blue );
}
