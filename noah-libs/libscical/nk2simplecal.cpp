/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor binary (ctor 0x49460 / 0x49f00, createAllPushButton
 * 0x4a9a0, speakerBtnProcess 0x49200). Geometry and picture names are read from the vendor
 * call sequence; see the RE: notes below and np1501/notes/14-scical-libs.md.
 */
#include "nk2simplecal.h"

#include <qpe/qpeapplication.h>
#include <qfont.h>
#include <qpalette.h>
#include <qcolor.h>
#include <qpixmap.h>

// Button table, in member order btn[0..26] (vendor this+0xd8 + 4*i).
// name: picture base name (normal "pic_sim_<name>.png", clicked "pic_sim_<name>s.png").
// x, y, w, h: setGeometry arguments (vendor values).
// RE VERIFIED identical 2026-12-15 (fix pass round 2d) against the vendor
// createAllPushButton (0x4a9a0, 28044 B — the vendor inlines qpeDir()+literal+QPixmap+set
// per button; we hoist the dir, codegen only): the creation order, all 27 geometries
// (x=21..263, y=80..170 step 30/..., 30x23, '=' 30x51), the store offsets (+0xd8+4*i in
// creation order), the plain NMTagButton(QWidget*,const char*) for the FIRST created
// button (btn[2], 0x4a9e0) vs the 26 QString-label ctors, the single tr() (btn[22],
// 0x4b940) and the two pixmap loops (27x setPixmapData 0x4bda8..0x4e648, then 27x
// setClkPixmapData 0x4e7d8..0x51078) all match.  The vendor's 54 picture literals
// (full "/pics/np1000/calc/simplecalpic/pic_sim_<name>[s].png" paths, creation order)
// match our dir+name[+"s"]+".png" construction byte-for-byte.
struct SimpleCalBtn { int x, y, w, h; const char *name; };
static const SimpleCalBtn simpleCalBtns[27] = {
    /* 0  +0xd8 */ { 21, 140, 30, 23, "madd" },
    /* 1  +0xdc */ { 21, 170, 30, 23, "msub" },
    /* 2  +0xe0 */ { 21,  80, 30, 23, "mc" },
    /* 3  +0xe4 */ { 21, 110, 30, 23, "mr" },
    /* 4  +0xe8 */ { 69,  80, 30, 23, "7" },
    /* 5  +0xec */ { 69, 110, 30, 23, "4" },
    /* 6  +0xf0 */ { 69, 140, 30, 23, "1" },
    /* 7  +0xf4 */ { 69, 170, 30, 23, "0" },
    /* 8  +0xf8 */ { 105, 80, 30, 23, "8" },
    /* 9  +0xfc */ { 105, 110, 30, 23, "5" },
    /* 10 +0x100 */ { 105, 140, 30, 23, "2" },
    /* 11 +0x104 */ { 105, 170, 30, 23, "point" },
    /* 12 +0x108 */ { 141,  80, 30, 23, "9" },
    /* 13 +0x10c */ { 141, 110, 30, 23, "6" },
    /* 14 +0x110 */ { 141, 140, 30, 23, "3" },
    /* 15 +0x114 */ { 141, 170, 30, 23, "minus" },
    /* 16 +0x118 */ { 178,  80, 30, 23, "add" },
    /* 17 +0x11c */ { 178, 110, 30, 23, "sub" },
    /* 18 +0x120 */ { 178, 140, 30, 23, "mul" },
    /* 19 +0x124 */ { 178, 170, 30, 23, "div" },
    /* 20 +0x128 */ { 227,  80, 30, 23, "ce" },
    /* 21 +0x12c */ { 227, 110, 30, 23, "percent" },
    /* 22 +0x130 */ { 227, 140, 30, 23, "sqr" },
    /* 23 +0x134 */ { 227, 170, 30, 23, "inv" },
    /* 24 +0x138 */ { 263,  80, 30, 23, "del" },
    /* 25 +0x13c */ { 263, 110, 30, 23, "ac" },
    /* 26 +0x140 */ { 263, 140, 30, 51, "equ" },
};

// Creation and picture order of the vendor (the same order for both loops).
static const int simpleCalOrder[27] = {
    2, 3, 0, 1, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26
};

NK2SimpleCal::NK2SimpleCal( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    // RE: the vendor ctor does not store +0xc8; 0 is set here (see the report).
    iSpeakerOn = 0;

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
    {
        QPalette pal( lblMode1->palette() );
        pal.setColor( QColorGroup::Foreground, QColor( 0x31, 0x57, 0xbf ) );
        lblMode1->setPalette( pal );
    }
    lblMode1->setText( QString( "" ) );
    lblMode1->setGeometry( 21, 8, 16, 24 );

    // Mode label 2 (" ").
    lblMode2 = new QLabel( tr( " " ), this, 0, 0 );
    lblMode2->setFont( QFont( QString( "Helvetica" ), 16, 75, FALSE ) );
    lblMode2->setAlignment( Qt::AlignCenter );
    {
        QPalette pal( lblMode2->palette() );
        pal.setColor( QColorGroup::Foreground, QColor( 0x31, 0x57, 0xbf ) );
        lblMode2->setPalette( pal );
    }
    lblMode2->setText( QString( "" ) );
    lblMode2->setGeometry( 21, 32, 16, 24 );

    connect( this, SIGNAL( singalCreatePushButton() ), this, SLOT( createAllPushButton() ) );
    singalCreatePushButton();
}

NK2SimpleCal::~NK2SimpleCal()
{
}

// Creates the 27 buttons (ctor args and geometry as the vendor), then sets the normal
// pictures, then the clicked pictures.
void NK2SimpleCal::createAllPushButton()
{
    for ( int k = 0; k < 27; k++ ) {
        int i = simpleCalOrder[k];
        if ( i == 2 )
            btn[i] = new NMTagButton( this, 0 );
        else if ( i == 22 )
            btn[i] = new NMTagButton( tr( "" ), this, 0 );   // vendor: tr("") text
        else
            btn[i] = new NMTagButton( QString( "" ), this, 0 );
        btn[i]->setGeometry( simpleCalBtns[i].x, simpleCalBtns[i].y,
                             simpleCalBtns[i].w, simpleCalBtns[i].h );
    }

    QString dir = QPEApplication::qpeDir() + "/pics/np1000/calc/simplecalpic/pic_sim_";
    for ( int k = 0; k < 27; k++ ) {
        int i = simpleCalOrder[k];
        btn[i]->setPixmapData( QPixmap( dir + simpleCalBtns[i].name + ".png", 0, QPixmap::Auto ) );
    }
    for ( int k = 0; k < 27; k++ ) {
        int i = simpleCalOrder[k];
        btn[i]->setClkPixmapData( QPixmap( dir + simpleCalBtns[i].name + "s.png", 0, QPixmap::Auto ) );
    }
}

// Toggles the speaker flag and signals the new state.
void NK2SimpleCal::speakerBtnProcess()
{
    if ( iSpeakerOn == 0 ) {
        iSpeakerOn = 1;
        calcSpeakerChange( iSpeakerOn );
        return;
    }
    iSpeakerOn = 0;
    calcSpeakerChange( iSpeakerOn );
}

#include "nk2simplecal.moc"
