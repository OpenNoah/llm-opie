/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor binary (ctor 0x49460 / 0x49f00, createAllPushButton
 * 0x4a9a0, speakerBtnProcess 0x49200). Geometry and picture names are read from the vendor
 * call sequence; see the RE: notes below and np1501/notes/14-scical-libs.md.
 */
#include <iostream>
#include "nk2simplecal.h"

#include <qpe/qpeapplication.h>
#include <qfont.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qpixmap.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include <qpainter.h>
#include <qevent.h>

MyPushButton::MyPushButton( const QString &text, QWidget *parent, const char *name )
    : QPushButton( text, parent, name )
{
    // RE: fixed size 30x23 (setFixedSize(0x1e, 0x17) in both constructor copies).
    setFixedSize( 30, 23 );
}

NMTagButton::NMTagButton( const QIconSet &icon, const QPixmap &pixmap, const QPixmap &clkPixmap,
                          const QString &text, QWidget *parent, const char *name )
    : QPushButton( icon, text, parent, name )
{
    setFocusPolicy( NoFocus );
    this->pixmap = pixmap;
    this->clkPixmap = clkPixmap;
    tag = 0;
}

NMTagButton::NMTagButton( const QIconSet &icon, const QString &text, QWidget *parent,
                          const char *name )
    : QPushButton( icon, text, parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::NMTagButton( const QString &text, QWidget *parent, const char *name )
    : QPushButton( text, parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::NMTagButton( QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    setFocusPolicy( NoFocus );
    tag = 0;
}

NMTagButton::~NMTagButton()
{
}

int NMTagButton::getTag() const
{
    return tag;
}

void NMTagButton::setTag( int t )
{
    tag = t;
}

void NMTagButton::setPixmapData( const QPixmap &p )
{
    pixmap = p;
}

void NMTagButton::setPixmapPath( const QString &path )
{
    pixmap.load( path, 0, QPixmap::Auto );   // vendor: the ColorMode overload
}

void NMTagButton::setClkPixmapData( const QPixmap &p )
{
    clkPixmap = p;
}

void NMTagButton::setClkPixmapPath( const QString &path )
{
    clkPixmap.load( path, 0, QPixmap::Auto );   // vendor: the ColorMode overload
}

void NMTagButton::drawButtonPixmap()
{
    QPainter p;
    p.begin( this );
    if ( !pixmap.isNull() ) {
        if ( tag == 0 ) {
            p.drawPixmap( 0, 0, pixmap, 0, 0, -1, -1 );
        } else if ( tag == 1 ) {
            // The clicked picture at (1,1); the normal picture stands in when it is empty.
            if ( clkPixmap.isNull() )
                p.drawPixmap( 1, 1, pixmap, 0, 0, -1, -1 );
            else
                p.drawPixmap( 1, 1, clkPixmap, 0, 0, -1, -1 );
        }
    }
    p.end();
}

void NMTagButton::mousePressEvent( QMouseEvent *e )
{
    qDebug( "mousePressEvent" );
    // RE: the vendor tests the button word of the event (offset 0x1c), not the state.
    if ( !( e->button() & Qt::LeftButton ) )
        return;
    tag = 1;
    drawButtonPixmap();
    QButton::mousePressEvent( e );
}

void NMTagButton::mouseReleaseEvent( QMouseEvent *e )
{
    qDebug( "mouseReleaseEvent" );
    if ( !( e->button() & Qt::LeftButton ) )
        return;
    tag = 0;
    drawButtonPixmap();
    QButton::mouseReleaseEvent( e );
}

void NMTagButton::paintEvent( QPaintEvent * )
{
    drawButtonPixmap();
}

// createAllPushButton (vendor 0x4a9a0, 28044 B) writes every button out:
// btn[i] is this+0xd8+4*i. Creation order 2, 3, 0, 1, 4..26: new (btn[2]
// with the plain (QWidget*, const char*) ctor, btn[22] with tr(""), the rest
// QString("")) then setGeometry; then 27 setPixmapData and 27
// setClkPixmapData in the same order, each with qpeDir() + a full literal
// path. Generated from the vendor disassembly (2026-12-19).

NK2SimpleCal::NK2SimpleCal( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    // The vendor ctor does not store iSpeakerOn (+0xc8); NK2SimpleCalImpl's
    // simplecalImplInit -> loadCalcSpeakerSet sets it before the page is shown.

    // Background picture (qpeDir + path, as the vendor).
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_simple.png", 0, QPixmap::Auto ) );

    // Display line edit.
    display = new NK2LineEdit( QString( "" ), this, 0 );
    display->setMaxLength( 20 );
    display->setInputMethodEnable( FALSE );
    display->setGeometry( 37, 8, 262, 48 );
    display->setAlignment( Qt::AlignCenter );
    display->setFrame( FALSE );
    display->setReadOnly( FALSE );
    display->setFont( QFont( QString( "Helvetica" ), 32, 75, FALSE ) );
    display->setEdited( TRUE );
    display->setText( QString( "0" ) );
    display->setFocus();
    display->setAlignment( Qt::AlignRight );

    // Mode label 1 ("M").
    lblMode1 = new QLabel( tr( "M" ), this, 0, 0 );
    lblMode1->setFont( QFont( QString( "Helvetica" ), 16, 75, FALSE ) );
    lblMode1->setAlignment( Qt::AlignCenter );
    QPalette pal1( lblMode1->palette() );   // both palettes live to the end (vendor)
    pal1.setColor( QColorGroup::Foreground, QColor( 0x31, 0x57, 0xbf ) );
    lblMode1->setPalette( pal1 );
    lblMode1->setText( QString( "" ) );
    lblMode1->setGeometry( 21, 8, 16, 24 );

    // Mode label 2 (" ").
    lblMode2 = new QLabel( tr( " " ), this, 0, 0 );
    lblMode2->setFont( QFont( QString( "Helvetica" ), 16, 75, FALSE ) );
    lblMode2->setAlignment( Qt::AlignCenter );
    QPalette pal2( lblMode2->palette() );
    pal2.setColor( QColorGroup::Foreground, QColor( 0x31, 0x57, 0xbf ) );
    lblMode2->setPalette( pal2 );
    lblMode2->setText( QString( "" ) );
    lblMode2->setGeometry( 21, 32, 16, 24 );

    connect( this, SIGNAL( singalCreatePushButton() ), this, SLOT( createAllPushButton() ) );
    singalCreatePushButton();
#ifdef NOAH_HOST_RESIZE
    noahStretch = new NoahStretch( this, QSize( 320, 214 ), QSize( 320, 240 ) );
    // Nothing scales: the display's panel grows (its inside repeated, the
    // display with it); the skinned key grid keeps its size, at the bottom,
    // centred, the edge columns repeated beside it.
    noahStretch->stretch( display );
    noahStretch->repeatRow( 45 );
    noahStretch->repeatColumn( 0, 58, 160 );
    noahStretch->repeatColumn( 58, 214, 0 );
    noahStretch->repeatColumn( 58, 214, 319 );
#endif
}

#ifdef NOAH_HOST_RESIZE
// Host resize: anchor and stretch over the 320x214 background (the page
// is 320x240 on the device, its foot off the screen); the display
// stretches.
void NK2SimpleCal::resizeEvent( QResizeEvent * )
{
    noahStretch->apply();
}
#endif

NK2SimpleCal::~NK2SimpleCal()
{
}

// Creates the 27 buttons (ctor args and geometry as the vendor), then sets the normal
// pictures, then the clicked pictures.
void NK2SimpleCal::createAllPushButton()
{
    btn[2] = new NMTagButton( this, 0 );
    btn[2]->setGeometry( 21, 80, 30, 23 );
    btn[3] = new NMTagButton( QString( "" ), this, 0 );
    btn[3]->setGeometry( 21, 110, 30, 23 );
    btn[0] = new NMTagButton( QString( "" ), this, 0 );
    btn[0]->setGeometry( 21, 140, 30, 23 );
    btn[1] = new NMTagButton( QString( "" ), this, 0 );
    btn[1]->setGeometry( 21, 170, 30, 23 );
    btn[4] = new NMTagButton( QString( "" ), this, 0 );
    btn[4]->setGeometry( 69, 80, 30, 23 );
    btn[5] = new NMTagButton( QString( "" ), this, 0 );
    btn[5]->setGeometry( 69, 110, 30, 23 );
    btn[6] = new NMTagButton( QString( "" ), this, 0 );
    btn[6]->setGeometry( 69, 140, 30, 23 );
    btn[7] = new NMTagButton( QString( "" ), this, 0 );
    btn[7]->setGeometry( 69, 170, 30, 23 );
    btn[8] = new NMTagButton( QString( "" ), this, 0 );
    btn[8]->setGeometry( 105, 80, 30, 23 );
    btn[9] = new NMTagButton( QString( "" ), this, 0 );
    btn[9]->setGeometry( 105, 110, 30, 23 );
    btn[10] = new NMTagButton( QString( "" ), this, 0 );
    btn[10]->setGeometry( 105, 140, 30, 23 );
    btn[11] = new NMTagButton( QString( "" ), this, 0 );
    btn[11]->setGeometry( 105, 170, 30, 23 );
    btn[12] = new NMTagButton( QString( "" ), this, 0 );
    btn[12]->setGeometry( 141, 80, 30, 23 );
    btn[13] = new NMTagButton( QString( "" ), this, 0 );
    btn[13]->setGeometry( 141, 110, 30, 23 );
    btn[14] = new NMTagButton( QString( "" ), this, 0 );
    btn[14]->setGeometry( 141, 140, 30, 23 );
    btn[15] = new NMTagButton( QString( "" ), this, 0 );
    btn[15]->setGeometry( 141, 170, 30, 23 );
    btn[16] = new NMTagButton( QString( "" ), this, 0 );
    btn[16]->setGeometry( 178, 80, 30, 23 );
    btn[17] = new NMTagButton( QString( "" ), this, 0 );
    btn[17]->setGeometry( 178, 110, 30, 23 );
    btn[18] = new NMTagButton( QString( "" ), this, 0 );
    btn[18]->setGeometry( 178, 140, 30, 23 );
    btn[19] = new NMTagButton( QString( "" ), this, 0 );
    btn[19]->setGeometry( 178, 170, 30, 23 );
    btn[20] = new NMTagButton( QString( "" ), this, 0 );
    btn[20]->setGeometry( 227, 80, 30, 23 );
    btn[21] = new NMTagButton( QString( "" ), this, 0 );
    btn[21]->setGeometry( 227, 110, 30, 23 );
    btn[22] = new NMTagButton( tr( "" ), this, 0 );   // vendor: tr("") text
    btn[22]->setGeometry( 227, 140, 30, 23 );
    btn[23] = new NMTagButton( QString( "" ), this, 0 );
    btn[23]->setGeometry( 227, 170, 30, 23 );
    btn[24] = new NMTagButton( QString( "" ), this, 0 );
    btn[24]->setGeometry( 263, 80, 30, 23 );
    btn[25] = new NMTagButton( QString( "" ), this, 0 );
    btn[25]->setGeometry( 263, 110, 30, 23 );
    btn[26] = new NMTagButton( QString( "" ), this, 0 );
    btn[26]->setGeometry( 263, 140, 30, 51 );

    btn[2]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_mc.png" ) );
    btn[3]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_mr.png" ) );
    btn[0]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_madd.png" ) );
    btn[1]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_msub.png" ) );
    btn[4]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_7.png" ) );
    btn[5]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_4.png" ) );
    btn[6]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_1.png" ) );
    btn[7]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_0.png" ) );
    btn[8]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_8.png" ) );
    btn[9]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_5.png" ) );
    btn[10]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_2.png" ) );
    btn[11]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_point.png" ) );
    btn[12]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_9.png" ) );
    btn[13]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_6.png" ) );
    btn[14]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_3.png" ) );
    btn[15]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_minus.png" ) );
    btn[16]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_add.png" ) );
    btn[17]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_sub.png" ) );
    btn[18]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_mul.png" ) );
    btn[19]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_div.png" ) );
    btn[20]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_ce.png" ) );
    btn[21]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_percent.png" ) );
    btn[22]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_sqr.png" ) );
    btn[23]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_inv.png" ) );
    btn[24]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_del.png" ) );
    btn[25]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_ac.png" ) );
    btn[26]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_equ.png" ) );

    btn[2]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_mcs.png" ) );
    btn[3]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_mrs.png" ) );
    btn[0]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_madds.png" ) );
    btn[1]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_msubs.png" ) );
    btn[4]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_7s.png" ) );
    btn[5]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_4s.png" ) );
    btn[6]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_1s.png" ) );
    btn[7]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_0s.png" ) );
    btn[8]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_8s.png" ) );
    btn[9]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_5s.png" ) );
    btn[10]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_2s.png" ) );
    btn[11]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_points.png" ) );
    btn[12]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_9s.png" ) );
    btn[13]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_6s.png" ) );
    btn[14]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_3s.png" ) );
    btn[15]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_minuss.png" ) );
    btn[16]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_adds.png" ) );
    btn[17]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_subs.png" ) );
    btn[18]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_muls.png" ) );
    btn[19]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_divs.png" ) );
    btn[20]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_ces.png" ) );
    btn[21]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_percents.png" ) );
    btn[22]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_sqrs.png" ) );
    btn[23]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_invs.png" ) );
    btn[24]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_dels.png" ) );
    btn[25]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_acs.png" ) );
    btn[26]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_equs.png" ) );
}

// Toggles the speaker flag and signals the new state.
void NK2SimpleCal::speakerBtnProcess()
{
    if ( iSpeakerOn != 0 )
        iSpeakerOn = 0;
    else
        iSpeakerOn = 1;
    calcSpeakerChange( iSpeakerOn );
}
