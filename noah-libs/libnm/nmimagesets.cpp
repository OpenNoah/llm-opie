/*
 * NMImageSets -- see nmimagesets.h.
 */
#include "nmimagesets.h"
#include "nmradiobutton.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qlabel.h>
#include <qbutton.h>
#include <qbuttongroup.h>
#include <qlayout.h>
#include <qtopia/config.h>
#include <qtopia/qpeapplication.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qtopia/resource.h>
#include <stdlib.h>

// RE: exported globals of the vendor library. The three background file names, and the
// directory prefix that the desktop sets (empty here until it does).
char *picName[3] = { "bg1.png", "bg2.png", "bg3.png" };
// Vendor static initialiser 0x34750 (found by its QPEApplication::qpeDir import, 2026-12-18).
// Before, this was an empty string, so the previews were loaded from bare file names.
QString g_BackgroundPath = QPEApplication::qpeDir() + "/data/system/turnon/bg/";

NMImageSets::NMImageSets( QList<QString> names, QWidget *parent, const char *name )
    : QWidget( parent, name, 0 )
{
    initRadios( names );
    LoadConfig();
}

NMImageSets::~NMImageSets()
{
}

void NMImageSets::setAllOff()
{
    // RE: the selected button is a NMRadioButton; the vendor calls its virtual setChecked.
    QButton *b = m_group->selected();
    if ( b )
        ( (NMRadioButton *)b )->setChecked( FALSE );
}

void NMImageSets::initRadios( QList<QString> names )
{
    m_group = new QButtonGroup( this, 0 );
    // Audit 2026-12-15 (libnm 8): the vendor calls setLineWidth(0) here
    // (vtable slot 0x194 = QFrame::setLineWidth, 0x34208), not setExclusive(FALSE)
    // (slot 0x1c4). The group therefore keeps its default exclusivity.
    m_group->setLineWidth( 0 );
    m_group->setGeometry( 0, 0, 0xe0, 0x2a );
    connect( m_group, SIGNAL( clicked(int) ), this, SLOT( SlotProcButtonGroup(int) ) );

    int n = names.count();
    m_grid = new QGridLayout( m_group, n - 2 * ( n / 3 ), 3, 0, -1, 0 );
    m_radios.clear();
    for ( int i = 0; i < 3; i++ ) {
        NMRadioButton *rb = new NMRadioButton( m_group, 0 );
        QPalette pal( rb->palette() );
        pal.setColor( QColorGroup::Foreground, black );
        rb->setPalette( pal );

        // No null check, as in the vendor (a list shorter than 3 dereferences null).
        rb->setText( *names.at( i ) );
        m_grid->addWidget( rb, 0, i % 3, 0 );
        m_radios.append( rb );
    }

    m_preview = new QLabel( this, 0, 0 );
    m_preview->setGeometry( 0x1c, 0x2d, 0xaa, 0x7e );
    m_preview->setBackgroundColor( black );
}

void NMImageSets::SlotProcButtonGroup( int index )
{
    if ( (uint)index >= 3 )
        return;

    QPixmap pm;
    // One full expression: the path, the image and the scaled copy are temporaries.
    pm.convertFromImage( QImage( g_BackgroundPath + picName[index] )
                             .smoothScale( m_preview->width(), m_preview->height() ),
                         QPixmap::Auto );   // vendor: the ColorMode overload
    m_preview->setPixmap( pm );

    m_bgPath = g_BackgroundPath + picName[index];
}

void NMImageSets::SaveConfig()
{
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    cfg.writeEntry( "DesktopBg", m_bgPath );
#ifndef NOAH_NO_SYNC    /* host builds: no file system flush */
    system( "/bin/sync" );
#endif
    QCopEnvelope e( "QPE/System", "desktopBgChanged()" );
}

void NMImageSets::LoadConfig()
{
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    m_bgPath = cfg.readEntryDirect( "DesktopBg", QString::null );

    if ( m_bgPath.length() != 0 ) {
        uint k = m_bgPath.right( 5 ).left( 1 ).toUInt( 0, 10 );
        k--;
        if ( k < 3 ) {
            m_group->setButton( k );
            // Audit 2026-12-15 (libnm 9): the vendor calls setFocus() here
            // (vtable slot 34 = QWidget::setFocus, 0x35208), not show()
            // (slot 39). No null check, as in the vendor (k < 3 is always a valid
            // element; the guard was removed 2026-12-18).
            m_radios.at( k )->setFocus();

            QPixmap pm;
            pm.convertFromImage( QImage( m_bgPath )
                                     .smoothScale( m_preview->width(), m_preview->height() ),
                                 QPixmap::Auto );   // vendor: the ColorMode overload
            m_preview->setPixmap( pm );
        }
    }
}

void NMImageSets::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    int x = r.x();
    int y = r.y();
    int w = r.width();
    int h = r.height();

    QPixmap buffer( QSize( w, h ), -1, QPixmap::DefaultOptim );
    buffer.fill( this, x, y );

    QPainter p( &buffer );
    p.translate( -x, -y );
    paintContent( p );
    p.end();

    bitBlt( this, x, y, &buffer, 0, 0, -1, -1, CopyROP, FALSE );
}

void NMImageSets::paintContent( QPainter &p )
{
    QPixmap frame = Resource::loadPixmap( "/np1000/systemsettings/image_frame.png" );
    p.drawPixmap( m_preview->x() - 7, m_preview->y() - 6, frame, 0, 0, -1, -1 );
}

#include "nmimagesets.moc"
