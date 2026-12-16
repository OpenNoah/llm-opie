/*
 * NMRadiosView -- see nmradiosview.h.
 */
#include "nmradiosview.h"
#include "nmradiobutton.h"

#include <qpainter.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qlayout.h>

NMRadiosView::NMRadiosView( QList<QString> names, QWidget *parent, const char *name )
    : QButtonGroup( parent, name )
{
    initRadios( names );
}

NMRadiosView::~NMRadiosView()
{
    // Audit 2026-12-15 (libnm, cosmetic): the vendor's dtor body is EMPTY --
    // ~QList does the clear; the explicit m_radios.clear() was ours (harmless).
}

void NMRadiosView::setAllOff()
{
    QButton *b = selected();
    if ( b )
        ( (NMRadioButton *)b )->setChecked( FALSE );
}

void NMRadiosView::drawFrame( QPainter * )
{
}

void NMRadiosView::initRadios( QList<QString> names )
{
    int n = names.count();
    m_grid = new QGridLayout( this, n / 2 + ( n % 2 ), 2, 0, -1, 0 );
    // Audit 2026-12-15 (libnm 10): the vendor calls setMargin(10) here (QLayout
    // vtable slot 15, 0x338c8), not setSpacing(10) (slot 16).
    m_grid->setMargin( 10 );
    m_radios.clear();

    for ( int i = 0; i < n; i++ ) {
        NMRadioButton *rb = new NMRadioButton( this, 0 );
        rb->setAlignment( 0x21 );
        QPalette pal( rb->palette() );
        pal.setColor( QColorGroup::Foreground, black );
        rb->setPalette( pal );

        QString *name_ = names.at( i );
        if ( name_ )
            rb->setText( *name_ );
        m_grid->addWidget( rb, i / 2, i % 2, 0 );
        m_radios.append( rb );
    }
}

#include "nmradiosview.moc"
