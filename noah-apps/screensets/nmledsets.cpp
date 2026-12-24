#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/resource.h>
#include <opie2/odevice.h>
#include <opie2/odevice_genuineintel.h>
#include "nmledsets.h"
#include "nmslider.h"

using namespace Opie::Core;
using namespace Opie::Core::Internal;

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

static int contrastToIndex( int value );

static inline int indexToContrast( int index )
{
    if ( index < 0 )
        return 10;
    if ( index >= 9 )
        return 255;
    switch ( index ) {
    case 0:
        return 10;
    case 1:
        return 13;
    case 2:
        return 17;
    case 3:
        return 26;
    case 4:
        return 53;
    case 5:
        return 63;
    case 6:
        return 66;
    case 7:
        return 73;
    case 8:
        return 93;
    case 9:
        return 255;
    default:
        return 53;
    }
}

static inline int brightnessToIndex( int value )
{
    switch ( value ) {
    case 5:
        return 0;
    case 20:
        return 1;
    case 30:
        return 2;
    case 100:
        return 3;
    default:
        return 1;
    }
}

static inline int indexToBrightness( int index )
{
    switch ( index ) {
    case 0:
        return 5;
    case 1:
        return 20;
    case 2:
        return 30;
    case 3:
        return 100;
    default:
        return 20;
    }
}
NMLedSets::NMLedSets( QWidget *parent, const char *name, WFlags )
    : QWidget( parent, name )
{
    m_contrast = new NMSlider( this, 0, 1, 10 );
    m_contrast->setLabel( toUnicode( "对比调节" ) );
    m_contrast->setGeometry( 14, 10, 198, 72 );
    connect( m_contrast, SIGNAL( clicked (int) ), this, SLOT( procContrastChanged(int) ) );
    m_brightness = new NMSlider( this, 0, 1, 4 );
    m_brightness->setLabel( toUnicode( "背光调节" ) );
    m_brightness->setGeometry( 14, 102, 198, 72 );
    connect( m_brightness, SIGNAL( clicked (int) ), this, SLOT( procBrightnessChanged(int) ) );
    initConfig();
}

void NMLedSets::initConfig()
{
    Config cfg( "apm" );
    cfg.setGroup( "Light" );
    int contrast = cfg.readNumEntry( "Contrast", 53 );
    m_contrast->setValue( contrastToIndex( contrast ) + 1 );
    cfg.setGroup( "Battery" );
    int brightness = cfg.readNumEntry( "Brightness", 20 );
    int index = brightnessToIndex( brightness ) + 1;
    m_brightness->setValue( index );
}

void NMLedSets::paintEvent( QPaintEvent *e )
{
    QWidget::paintEvent( e );
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    paintContent( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void NMLedSets::paintContent( QPainter &p )
{
    QPixmap line = Resource::loadPixmap( "np1000/systemsettings/separation_line.png" );
    p.drawPixmap( ( width() - line.width() ) / 2, ( height() - line.height() ) / 2, line );
}

void NMLedSets::procContrastChanged( int index )
{
    effectContrast( index, FALSE );
}

// Puts the saved values back
NMLedSets::~NMLedSets()
{
    applyAllChanged( FALSE );
}

void NMLedSets::applyAllChanged( bool save )
{
    if ( save ) {
        effectContrast( m_contrast->value(), TRUE );
        effectBrightness( m_brightness->value(), TRUE );
    } else {
        Config cfg( "apm" );
        cfg.setGroup( "Light" );
        int contrast = cfg.readNumEntry( "Contrast", 53 );
        cfg.setGroup( "Battery" );
        int brightness = cfg.readNumEntry( "Brightness", 20 );
        effectContrast( contrastToIndex( contrast ) + 1, TRUE );
        effectBrightness( brightnessToIndex( brightness ) + 1, TRUE );
    }
}

void NMLedSets::effectContrast( int index, bool save )
{
    Config cfg( "apm" );
    cfg.setGroup( "Light" );
    int old = cfg.readNumEntry( "Contrast", 53 );
    int value = indexToContrast( index - 1 );
    cfg.writeEntry( "Contrast", value );
    ( (GenuineIntel *)ODevice::inst() )->setNp1000Contrast( value );
    if ( !save )
        cfg.writeEntry( "Contrast", old );
    cfg.write();
}

void NMLedSets::procBrightnessChanged( int index )
{
    effectBrightness( index, FALSE );
}

void NMLedSets::effectBrightness( int index, bool save )
{
    Config cfg( "apm" );
    cfg.setGroup( "Battery" );
    int old = cfg.readNumEntry( "Brightness", 20 );
    int value = indexToBrightness( index - 1 );
    cfg.writeEntry( "Brightness", value );
    cfg.setGroup( "AC" );
    cfg.writeEntry( "Brightness", value );
    QCopEnvelope e( "QPE/System", "setBacklight(int)" );
    e << value;
    if ( !save ) {
        cfg.setGroup( "Battery" );
        cfg.writeEntry( "Brightness", old );
        cfg.setGroup( "AC" );
        cfg.writeEntry( "Brightness", old );
    }
    cfg.write();
}

static int contrastToIndex( int value )
{
    if ( value < 11 )
        return 0;
    else if ( value < 14 )
        return 1;
    else if ( value < 18 )
        return 2;
    else if ( value < 27 )
        return 3;
    else if ( value < 54 )
        return 4;
    else if ( value < 64 )
        return 5;
    else if ( value < 67 )
        return 6;
    else if ( value < 74 )
        return 7;
    else if ( value < 94 )
        return 8;
    else if ( value < 256 )
        return 9;
    return 4;
}
