/*
 * nk2messagebox.cpp: NK2MessageBox, the QMessageBox of Qt 2.3 with a time after which it
 * closes itself and backgrounds of its own.
 *
 * Reconstructed from the vendor binary, on the base of qmessagebox.cpp of Qt 2.3.10:
 *
 * Copyright (C) 1992-2000 Trolltech AS.  All rights reserved.
 *
 * This file is part of the dialogs module of the Qt GUI Toolkit.
 *
 * This file may be distributed under the terms of the Q Public License
 * as defined by Trolltech AS of Norway and appearing in the file
 * LICENSE.QPL included in the packaging of this file.
 *
 * This file may be distributed and/or modified under the terms of the
 * GNU General Public License version 2 as published by the Free Software
 * Foundation and appearing in the file LICENSE.GPL included in the
 * packaging of this file.
 *
 * Licensees holding valid Qt Enterprise Edition or Qt Professional Edition
 * licenses may use this file in accordance with the Qt Commercial License
 * Agreement provided with the Software.
 *
 * This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
 * WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See http://www.trolltech.com/pricing.html or email sales@trolltech.com for
 *   information about Qt Commercial License Agreements.
 * See http://www.trolltech.com/qpl/ for QPL licensing information.
 * See http://www.trolltech.com/gpl/ for GPL licensing information.
 *
 * Contact info@trolltech.com if any conditions of this licensing are
 * not clear to you.
 *
 * This is an older version than the one of the VL programs. Not used in CourseTable:
 * what the header marks so. The #line numbers are the vendor's (in the CHECK_PTR messages).
 */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qimage.h>
#include <qfile.h>          /* not needed; see ctmainwindow.cpp */
#include <qtimer.h>
#include <qapplication.h>
#include "nk2messagebox.h"

// Message box icons, from page 210 of the Windows style guide.

// Hand-drawn to resemble Microsoft's icons, but in the Mac/Netscape
// palette.  The "question mark" icon, which Microsoft recommends not
// using but a lot of people still use, is left out.

/* XPM */
static const char * const information_xpm[]={
"32 32 5 1",
". c None",
"c c #000000",
"* c #999999",
"a c #ffffff",
"b c #0000ff",
"...........********.............",
"........***aaaaaaaa***..........",
"......**aaaaaaaaaaaaaa**........",
".....*aaaaaaaaaaaaaaaaaa*.......",
"....*aaaaaaaabbbbaaaaaaaac......",
"...*aaaaaaaabbbbbbaaaaaaaac.....",
"..*aaaaaaaaabbbbbbaaaaaaaaac....",
".*aaaaaaaaaaabbbbaaaaaaaaaaac...",
".*aaaaaaaaaaaaaaaaaaaaaaaaaac*..",
"*aaaaaaaaaaaaaaaaaaaaaaaaaaaac*.",
"*aaaaaaaaaabbbbbbbaaaaaaaaaaac*.",
"*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
"*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
"*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
"*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
"*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
"..*aaaaaaaaaabbbbbaaaaaaaaac***.",
"...caaaaaaabbbbbbbbbaaaaaac****.",
"....caaaaaaaaaaaaaaaaaaaac****..",
".....caaaaaaaaaaaaaaaaaac****...",
"......ccaaaaaaaaaaaaaacc****....",
".......*cccaaaaaaaaccc*****.....",
"........***cccaaaac*******......",
"..........****caaac*****........",
".............*caaac**...........",
"...............caac**...........",
"................cac**...........",
".................cc**...........",
"..................***...........",
"...................**..........."};
/* XPM */
static const char* const warning_xpm[]={
"32 32 4 1",
". c None",
"a c #ffff00",
"* c #000000",
"b c #999999",
".............***................",
"............*aaa*...............",
"...........*aaaaa*b.............",
"...........*aaaaa*bb............",
"..........*aaaaaaa*bb...........",
"..........*aaaaaaa*bb...........",
".........*aaaaaaaaa*bb..........",
".........*aaaaaaaaa*bb..........",
"........*aaaaaaaaaaa*bb.........",
"........*aaaa***aaaa*bb.........",
".......*aaaa*****aaaa*bb........",
".......*aaaa*****aaaa*bb........",
"......*aaaaa*****aaaaa*bb.......",
"......*aaaaa*****aaaaa*bb.......",
".....*aaaaaa*****aaaaaa*bb......",
".....*aaaaaa*****aaaaaa*bb......",
"....*aaaaaaaa***aaaaaaaa*bb.....",
"....*aaaaaaaa***aaaaaaaa*bb.....",
"...*aaaaaaaaa***aaaaaaaaa*bb....",
"...*aaaaaaaaaa*aaaaaaaaaa*bb....",
"..*aaaaaaaaaaa*aaaaaaaaaaa*bb...",
"..*aaaaaaaaaaaaaaaaaaaaaaa*bb...",
".*aaaaaaaaaaaa**aaaaaaaaaaa*bb..",
".*aaaaaaaaaaa****aaaaaaaaaa*bb..",
"*aaaaaaaaaaaa****aaaaaaaaaaa*bb.",
"*aaaaaaaaaaaaa**aaaaaaaaaaaa*bb.",
"*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
"*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
".*aaaaaaaaaaaaaaaaaaaaaaaaa*bbbb",
"..*************************bbbbb",
"....bbbbbbbbbbbbbbbbbbbbbbbbbbb.",
".....bbbbbbbbbbbbbbbbbbbbbbbbb.."};
/* XPM */
static const char* const critical_xpm[]={
"32 32 4 1",
". c None",
"a c #999999",
"* c #ff0000",
"b c #ffffff",
"...........********.............",
".........************...........",
".......****************.........",
"......******************........",
".....********************a......",
"....**********************a.....",
"...************************a....",
"..*******b**********b*******a...",
"..******bbb********bbb******a...",
".******bbbbb******bbbbb******a..",
".*******bbbbb****bbbbb*******a..",
"*********bbbbb**bbbbb*********a.",
"**********bbbbbbbbbb**********a.",
"***********bbbbbbbb***********aa",
"************bbbbbb************aa",
"************bbbbbb************aa",
"***********bbbbbbbb***********aa",
"**********bbbbbbbbbb**********aa",
"*********bbbbb**bbbbb*********aa",
".*******bbbbb****bbbbb*******aa.",
".******bbbbb******bbbbb******aa.",
"..******bbb********bbb******aaa.",
"..*******b**********b*******aa..",
"...************************aaa..",
"....**********************aaa...",
"....a********************aaa....",
".....a******************aaa.....",
"......a****************aaa......",
".......aa************aaaa.......",
".........aa********aaaaa........",
"...........aaaaaaaaaaa..........",
".............aaaaaaa............"};

/* XPM */
static const char * const qtlogo_xpm[] = {
/* width height ncolors chars_per_pixel */
"50 50 17 1",
/* colors */
"  c #000000",
". c #495808",
"X c #2A3304",
"o c #242B04",
"O c #030401",
"+ c #9EC011",
"@ c #93B310",
"# c #748E0C",
"$ c #A2C511",
"% c #8BA90E",
"& c #99BA10",
"* c #060701",
"= c #181D02",
"- c #212804",
"; c #61770A",
": c #0B0D01",
"/ c None",
/* pixels */
"/$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$/",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$+++$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$@;.o=::=o.;@$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$+#X*         **X#+$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$#oO*         O  **o#+$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$&.* OO              O*.&$$$$$$$$$$$$$",
"$$$$$$$$$$$$@XOO            * OO    X&$$$$$$$$$$$$",
"$$$$$$$$$$$@XO OO  O  **:::OOO OOO   X@$$$$$$$$$$$",
"$$$$$$$$$$&XO      O-;#@++@%.oOO      X&$$$$$$$$$$",
"$$$$$$$$$$.O  :  *-#+$$$$$$$$+#- : O O*.$$$$$$$$$$",
"$$$$$$$$$#*OO  O*.&$$$$$$$$$$$$+.OOOO **#$$$$$$$$$",
"$$$$$$$$+-OO O *;$$$$$$$$$$$&$$$$;*     o+$$$$$$$$",
"$$$$$$$$#O*  O .+$$$$$$$$$$@X;$$$+.O    *#$$$$$$$$",
"$$$$$$$$X*    -&$$$$$$$$$$@- :;$$$&-    OX$$$$$$$$",
"$$$$$$$@*O  *O#$$$$$$$$$$@oOO**;$$$#    O*%$$$$$$$",
"$$$$$$$;     -+$$$$$$$$$@o O OO ;+$$-O   *;$$$$$$$",
"$$$$$$$.     ;$$$$$$$$$@-OO OO  X&$$;O    .$$$$$$$",
"$$$$$$$o    *#$$$$$$$$@o  O O O-@$$$#O   *o$$$$$$$",
"$$$$$$+=    *@$$$$$$$@o* OO   -@$$$$&:    =$$$$$$$",
"$$$$$$+:    :+$$$$$$@-      *-@$$$$$$:    :+$$$$$$",
"$$$$$$+:    :+$$$$$@o* O    *-@$$$$$$:    :+$$$$$$",
"$$$$$$$=    :@$$$$@o*OOO      -@$$$$@:    =+$$$$$$",
"$$$$$$$-    O%$$$@o* O O    O O-@$$$#*   OX$$$$$$$",
"$$$$$$$. O *O;$$&o O*O* *O      -@$$;    O.$$$$$$$",
"$$$$$$$;*   Oo+$$;O*O:OO--      Oo@+=    *;$$$$$$$",
"$$$$$$$@*  O O#$$$;*OOOo@@-O     Oo;O*  **@$$$$$$$",
"$$$$$$$$X* OOO-+$$$;O o@$$@-    O O     OX$$$$$$$$",
"$$$$$$$$#*  * O.$$$$;X@$$$$@-O O        O#$$$$$$$$",
"$$$$$$$$+oO O OO.+$$+&$$$$$$@-O         o+$$$$$$$$",
"$$$$$$$$$#*    **.&$$$$$$$$$$@o      OO:#$$$$$$$$$",
"$$$$$$$$$+.   O* O-#+$$$$$$$$+;O    OOO:@$$$$$$$$$",
"$$$$$$$$$$&X  *O    -;#@++@#;=O    O    -@$$$$$$$$",
"$$$$$$$$$$$&X O     O*O::::O      OO    Oo@$$$$$$$",
"$$$$$$$$$$$$@XOO                  OO    O*X+$$$$$$",
"$$$$$$$$$$$$$&.*       **  O      ::    *:#$$$$$$$",
"$$$$$$$$$$$$$$$#o*OO       O    Oo#@-OOO=#$$$$$$$$",
"$$$$$$$$$$$$$$$$+#X:* *     O**X#+$$@-*:#$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$%;.o=::=o.#@$$$$$$@X#$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$+++$$$$$$$$$$$+$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"/$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$/",
};

struct NK2MBData {
    NK2MBData(NK2MessageBox* parent) :
	iconLabel( parent, "icon" )
    {
    }

    int			numButtons;		// number of buttons
    NK2MessageBox::Icon	icon;			// message box icon
    QLabel		iconLabel;		// label holding any icon
    int			button[3];		// button types
    int			defButton;		// default button (index)
    int			escButton;		// escape button (index)
    QSize		buttonSize;		// button size
    QPushButton	       *pb[3];			// buttons
};

static const int LastButton = NK2MessageBox::Ignore;

/*
  NOTE: The table of button texts correspond to the button enum.
*/

static const char *mb_texts[] = {
    0,
    QT_TRANSLATE_NOOP("NK2MessageBox","OK"),
    QT_TRANSLATE_NOOP("NK2MessageBox","Cancel"),
    QT_TRANSLATE_NOOP("NK2MessageBox","Yes"),
    QT_TRANSLATE_NOOP("NK2MessageBox","No"),
    QT_TRANSLATE_NOOP("NK2MessageBox","Abort"),
    QT_TRANSLATE_NOOP("NK2MessageBox","Retry"),
    QT_TRANSLATE_NOOP("NK2MessageBox","Ignore"),
    0
};

static QString * translatedTextAboutQt = 0;

static int s_closeTime = 0;             // ms; 0: the box stays
static QPixmap *s_background = 0;

/* The next box closes itself after so many ms, and by any key or click. */
void NK2MessageBox::setCloseTime( int ms )
{
    s_closeTime = ms;
}

/* The background of the next box. Not used (vendor); the name is ours. */
void NK2MessageBox::setBoxBackground( const QPixmap &pixmap )
{
    if ( s_background ) {
	delete s_background;
	s_background = 0;
    }
    s_background = new QPixmap( pixmap );
}

NK2MessageBox::NK2MessageBox( QWidget *parent, const char *name )
    : QDialog( parent, name, TRUE, WStyle_Customize | WStyle_DialogBorder | WStyle_Title | WStyle_SysMenu )
{
    if ( parent && parent->icon() && !parent->icon()->isNull() )
	QDialog::setIcon( *parent->icon() );
    else if ( qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull() )
	QDialog::setIcon( *qApp->mainWidget()->icon() );

    init( Ok, 0, 0 );
}

NK2MessageBox::NK2MessageBox( const QString& caption,
			  const QString &text, Icon icon,
			  int button0, int button1, int button2,
			  QWidget *parent, const char *name,
			  bool modal, WFlags f )
    : QDialog( parent, name, modal, (caption.isNull() ? f & ~WStyle_DialogBorder : f)
	       | WStyle_Customize | WStyle_Title | WStyle_SysMenu )
{
    if ( parent && parent->icon() && !parent->icon()->isNull() )
	QDialog::setIcon( *parent->icon() );
    else if ( qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull() )
	QDialog::setIcon( *qApp->mainWidget()->icon() );

    init( button0, button1, button2 );
    setCaption( caption );
    setText( text );
    setIcon( icon );
}

NK2MessageBox::~NK2MessageBox()
{
    delete mbd;
    if ( s_background ) {
	delete s_background;
	s_background = 0;
    }
    s_closeTime = 0;
}

void NK2MessageBox::init( int button0, int button1, int button2 )
{
    if ( !translatedTextAboutQt ) {
	translatedTextAboutQt = new QString;

	*translatedTextAboutQt
	    = tr( "<h3>About Qt</h3>"
		  "<p>This program uses Qt version %1, a multiplatform C++ "
		  "GUI toolkit from Trolltech. Qt provides single-source "
		  "portability across Windows 95/98/NT4/Me/2000, Linux, Solaris, "
		  "HP-UX and many other versions of Unix with X11.</p>"
		  "<p>See <tt>http://www.trolltech.com/qt/</tt> for more "
		  "information.</p>" ).arg( QT_VERSION_STR );

    }
    label = new QLabel( this, "text" );
#line 702
    CHECK_PTR( label );

    label->setAlignment( AlignLeft );

    if ( (button2 && !button1) || (button1 && !button0) ) {
	qWarning( "NK2MessageBox: Inconsistent button parameters" );
	button0 = button1 = button2 = 0;
    }
    mbd = new NK2MBData(this);
#line 717
    CHECK_PTR( mbd );
    mbd->numButtons = 0;
    mbd->button[0] = button0;
    mbd->button[1] = button1;
    mbd->button[2] = button2;
    mbd->defButton = -1;
    mbd->escButton = -1;
    int i;
    for ( i=0; i<3; i++ ) {
	int b = mbd->button[i];
	if ( (b & Default) ) {
	    if ( mbd->defButton >= 0 ) {
		qWarning( "NK2MessageBox: There can be at most one "
			   "default button" );
	    } else {
		mbd->defButton = i;
	    }
	}
	if ( (b & Escape) ) {
	    if ( mbd->escButton >= 0 ) {
		qWarning( "NK2MessageBox: There can be at most one "
			   "escape button" );
	    } else {
		mbd->escButton = i;
	    }
	}
	b &= ButtonMask;
	if ( b == 0 ) {
	    ;					// not the Ok button of Qt here
	} else if ( b < 0 || b > LastButton ) {
	    qWarning( "NK2MessageBox: Invalid button specifier" );
	    b = Ok;
	} else {
	    if ( i > 0 && mbd->button[i-1] == 0 ) {
		qWarning( "NK2MessageBox: Inconsistent button parameters; "
			   "button %d defined but not button %d",
			   i+1, i );
		b = 0;
	    }
	}
	mbd->button[i] = b;
	if ( b )
	    mbd->numButtons++;
    }
    for ( i=0; i<3; i++ ) {
	if ( i >= mbd->numButtons ) {
	    mbd->pb[i] = 0;
	} else {
	    QCString buttonName;
	    buttonName.sprintf( "button%d", i+1 );
	    mbd->pb[i] = new QPushButton(
		tr(mb_texts[mbd->button[i]]),
	        this, buttonName );
	    if ( mbd->defButton == i ) {
		mbd->pb[i]->setDefault( TRUE );
		mbd->pb[i]->setFocus();
	    }
	    mbd->pb[i]->setAutoDefault( TRUE );
	    mbd->pb[i]->setFocusPolicy( QWidget::StrongFocus );
	    connect( mbd->pb[i], SIGNAL(clicked()), SLOT(buttonClicked()) );
	}
    }
    resizeButtons();
    reserved1 = reserved2 = 0;
    setFontPropagation( SameFont );
    setPalettePropagation( SamePalette );
    label->setBackgroundOrigin( ParentOrigin );
    mbd->iconLabel.setBackgroundOrigin( ParentOrigin );
    if ( s_background )
	setBackgroundPixmap( *s_background );
    if ( s_closeTime > 0 ) {
	QTimer *timer = new QTimer( this );
	connect( timer, SIGNAL(timeout()), this, SLOT(close()) );
	timer->start( s_closeTime, TRUE );
    }
}

int NK2MessageBox::indexOf( int button ) const
{
    int index = -1;
    for ( int i=0; i<mbd->numButtons; i++ ) {
	if ( mbd->button[i] == button ) {
	    index = i;
	    break;
	}
    }
    return index;
}

void NK2MessageBox::resizeButtons()
{
    int i;
    QSize maxSize( 0, 0 );
    for ( i=0; i<mbd->numButtons; i++ ) {
	QSize s = mbd->pb[i]->sizeHint();
	maxSize.setWidth(  QMAX(maxSize.width(), s.width()) );
	maxSize.setHeight( QMAX(maxSize.height(),s.height()) );
    }
    // small buttons hard to hit with stylus
    maxSize.setWidth( QMAX(maxSize.width(), 45) );
    mbd->buttonSize = maxSize;
    for ( i=0; i<mbd->numButtons; i++ )
	mbd->pb[i]->resize( maxSize );
}

QString NK2MessageBox::text() const
{
    return label->text();
}

void NK2MessageBox::setText( const QString &text )
{
    label->setText( text );
}

NK2MessageBox::Icon NK2MessageBox::icon() const
{
    return mbd->icon;
}

//#### Bad API (see QWidget::setIcon). Should be setMessageIcon in 3.0 (same for setIconPixmap and friends)
void NK2MessageBox::setIcon( Icon icon )
{
    setIconPixmap( standardIcon(icon, style()) );
    mbd->icon = icon;
}

QPixmap NK2MessageBox::standardIcon( Icon icon, GUIStyle style )
{
    const char * const * xpm_data;
    switch ( icon ) {
    case Information:
	xpm_data = information_xpm;
	break;
    case Warning:
	xpm_data = warning_xpm;
	break;
    case Critical:
	xpm_data = critical_xpm;
	break;
    default:
	xpm_data = 0;
    }
    QPixmap pm;
    if ( xpm_data ) {
	QImage image( (const char **) xpm_data);
	if ( style == MotifStyle ) {
	    // All that color looks ugly in Motif
	    QColorGroup g = QApplication::palette().normal();
	    switch ( icon ) {
	    case Information:
		image.setColor( 2, 0xff000000 | g.dark().rgb() );
		image.setColor( 3, 0xff000000 | g.base().rgb() );
		image.setColor( 4, 0xff000000 | g.text().rgb() );
		break;
	    case Warning:
		image.setColor( 1, 0xff000000 | g.base().rgb() );
		image.setColor( 2, 0xff000000 | g.text().rgb() );
		image.setColor( 3, 0xff000000 | g.dark().rgb() );
		break;
	    case Critical:
		image.setColor( 1, 0xff000000 | g.dark().rgb() );
		image.setColor( 2, 0xff000000 | g.text().rgb() );
		image.setColor( 3, 0xff000000 | g.base().rgb() );
	        break;
	    default:
		break; // Can't happen
	    }
	}
	// check displaysize, if smaller than say, 8 times current image width,
	// than the 'icon' should be smaller as the text is more important.
	extern Q_EXPORT QRect qt_maxWindowRect;
	if ((image.width() << 3) > qt_maxWindowRect.width()) {
	    image = image.smoothScale(qt_maxWindowRect.width() >> 3, qt_maxWindowRect.width() >> 3);
	}
	pm.convertFromImage(image);
    }
    return pm;
}

const QPixmap *NK2MessageBox::iconPixmap() const
{
    return mbd->iconLabel.pixmap();
}

void NK2MessageBox::setIconPixmap( const QPixmap &pixmap )
{
    mbd->iconLabel.setPixmap(pixmap);
    mbd->icon = NoIcon;
}

QString NK2MessageBox::buttonText( int button ) const
{
    int index = indexOf(button);
    return index >= 0 && mbd->pb[index]
	    ? mbd->pb[index]->text()
	    : QString::null;
}

void NK2MessageBox::setButtonText( int button, const QString &text )
{
    int index = indexOf(button);
    if ( index >= 0 && mbd->pb[index] ) {
	mbd->pb[index]->setText( text );
	resizeButtons();
    }
}

void NK2MessageBox::buttonClicked()
{
    int reply = 0;
    const QObject *s = sender();
    for ( int i=0; i<mbd->numButtons; i++ ) {
	if ( mbd->pb[i] == s )
	    reply = mbd->button[i];
    }
    done( reply );
}

void NK2MessageBox::adjustSize()
{
    if ( !testWState(WState_Polished) )
	polish();
    resizeButtons();
    label->adjustSize();
    QSize labelSize( label->size() );
    int n  = mbd->numButtons;
    int bw = mbd->buttonSize.width();
    int bh = mbd->buttonSize.height();
    // This is just dumb.  On a small screen this wastes a huge amount
    // of space.
    int border = bh/3 - style().buttonDefaultIndicatorWidth();
    if ( border <= 0 )
	border = 6;
    int btn_spacing = 7;
    if ( style() == MotifStyle )
	btn_spacing = border;
    int buttons = mbd->numButtons * bw + (n-1) * btn_spacing;
    int h = bh;
    if ( labelSize.height() )
	h += labelSize.height() + 3*border;
    else
	h += 2*border;
    int lmargin = 0;
    if ( mbd->iconLabel.pixmap() && mbd->iconLabel.pixmap()->width() )  {
	mbd->iconLabel.adjustSize();
	lmargin += mbd->iconLabel.width() + border;
	if ( h < mbd->iconLabel.height() + 3*border + bh )
	    h = mbd->iconLabel.height() + 3*border + bh;
    }
    int w = QMAX( buttons, labelSize.width() + lmargin ) + 2*border;

    // who commited QMessagebox? It really should use Layout. This way
    // we do not even have a proper minimum size we could take into
    // acount. ####
    extern Q_EXPORT QRect qt_maxWindowRect;
    QSize s( w, h );
    s = s.boundedTo( qt_maxWindowRect.size() );
    if ( s.width() < w && label->sizePolicy().hasHeightForWidth() ) {
	resize( s );
	QApplication::sendPostedEvents( this, QEvent::Resize );
	s.rheight() += label->heightForWidth( label->width() ) - label->height();
	s = s.boundedTo( qt_maxWindowRect.size() );
    }
    resize( s );
    setMinimumSize( size() );
}

void NK2MessageBox::resizeEvent( QResizeEvent * )
{
    int i;
    int n  = mbd->numButtons;
    int bw = mbd->buttonSize.width();
    int bh = mbd->buttonSize.height();
    // This is just dumb.  On a small screen this wastes a huge amount
    // of space.
    int border = bh/3 - style().buttonDefaultIndicatorWidth();
    if ( border <= 0 )
	border = 6;
    int btn_spacing = 7;
    if ( style() == MotifStyle )
	btn_spacing = border;
    int lmargin = 0;
    mbd->iconLabel.adjustSize();
    mbd->iconLabel.move( border, border );
    if ( mbd->iconLabel.pixmap() && mbd->iconLabel.pixmap()->width() )
	lmargin += mbd->iconLabel.width() + border;
    label->setGeometry( lmargin+border,
			border,
			width() - lmargin -2*border,
			height() - 3*border - bh );
    int extra_space = (width() - bw*n - 2*border - (n-1)*btn_spacing);
    if ( style() == MotifStyle )
	for ( i=0; i<n; i++ )
	    mbd->pb[i]->move( border + i*bw + i*btn_spacing + extra_space*(i+1)/(n+1),
			      height() - border - bh );
    else
	for ( i=0; i<n; i++ )
	    mbd->pb[i]->move( border + i*bw + extra_space/2 + i*btn_spacing,
			      height() - border - bh );
}

void NK2MessageBox::keyPressEvent( QKeyEvent *e )
{
    if ( s_closeTime > 0 ) {
	close();
	return;
    }
    if ( e->key() == Key_Escape ) {
	if ( mbd->escButton >= 0 ) {
	    QPushButton *pb = mbd->pb[mbd->escButton];
	    pb->animateClick();
	    e->accept();
	    return;
	}
    }
    QDialog::keyPressEvent( e );
}

void NK2MessageBox::mousePressEvent( QMouseEvent *e )
{
    if ( s_closeTime > 0 )
	close();
    else
	QDialog::mousePressEvent( e );
}

void NK2MessageBox::setBackgroundColor( const QColor &color )
{
    QDialog::setBackgroundColor( color );
    label->setBackgroundColor( color );
    mbd->iconLabel.setBackgroundColor( color );
}

void NK2MessageBox::setBackgroundPixmap( const QPixmap &pixmap )
{
    QDialog::setBackgroundPixmap( pixmap );
    label->setBackgroundPixmap( pixmap );
    mbd->iconLabel.setBackgroundPixmap( pixmap );
}

/*****************************************************************************
  Static NK2MessageBox functions
 *****************************************************************************/

int NK2MessageBox::message( const QString &caption,
			  const QString& text,
			  const QString& buttonText,
			  QWidget    *parent,
			  const char * )
{
    return NK2MessageBox::information( parent, caption, text,
				     buttonText.isEmpty()
				     ? tr("OK") : buttonText ) == 0;
}

bool NK2MessageBox::query( const QString &caption,
			 const QString& text,
			 const QString& yesButtonText,
			 const QString& noButtonText,
			 QWidget *parent, const char * )
{
    return NK2MessageBox::information( parent, caption, text,
				     yesButtonText.isEmpty()
				     ? tr("OK") : yesButtonText,
				     noButtonText ) == 0;
}

int NK2MessageBox::information( QWidget *parent,
			      const QString& caption, const QString& text,
			      int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, Information,
				       button0, button1, button2,
				       parent, "information" );
#line 1263
    CHECK_PTR( mb );
    int reply = mb->exec();
    delete mb;
    return reply;
}

int NK2MessageBox::warning( QWidget *parent,
			  const QString& caption, const QString& text,
			  int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, Warning,
				       button0, button1, button2,
				       parent, "warning" );
#line 1289
    CHECK_PTR( mb );
    int reply = mb->exec();
    delete mb;
    return reply;
}

int NK2MessageBox::critical( QWidget *parent,
			   const QString& caption, const QString& text,
			   int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, Critical,
				       button0, button1, button2,
				       parent, "critical" );
#line 1315
    CHECK_PTR( mb );
    int reply = mb->exec();
    delete mb;
    return reply;
}

void NK2MessageBox::about( QWidget *parent, const QString &caption,
			 const QString& text )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text,
				       Information,
				       Ok + Default, 0, 0,
				       parent, "simple about box" );
    CHECK_PTR( mb );
    QPixmap i;
    if ( parent && parent->icon())
	i = *(parent->icon());
    if ( i.isNull() && parent &&
	 parent->topLevelWidget()->icon() )
	i = *(parent->topLevelWidget()->icon());
    if ( i.isNull() && qApp && qApp->mainWidget() &&
	 qApp->mainWidget()->icon() )
	i = *(qApp->mainWidget()->icon());
    if ( !i.isNull() )
	mb->setIconPixmap( i );
    mb->exec();
    delete mb;
}

void NK2MessageBox::styleChanged( QStyle& )
{
    if ( mbd->icon != NoIcon ) {
	// Reload icon for new style
	setIcon( mbd->icon );
    }
}

static int textBox( QWidget *parent, NK2MessageBox::Icon severity,
		    const QString& caption, const QString& text,
		    const QString& button0Text,
		    const QString& button1Text,
		    const QString& button2Text,
		    int defaultButtonNumber,
		    int escapeButtonNumber )
{
    int b[3];
    b[0] = button0Text.isEmpty() ? 0 : 1;
    b[1] = button1Text.isEmpty() ? 0 : 2;
    b[2] = button2Text.isEmpty() ? 0 : 3;

    int i;
    for( i=0; i<3; i++ ) {
	if ( b[i] && defaultButtonNumber == i )
	    b[i] += NK2MessageBox::Default;
	if ( b[i] && escapeButtonNumber == i )
	    b[i] += NK2MessageBox::Escape;
    }

    NK2MessageBox *mb = new NK2MessageBox( caption, text, severity,
				       b[0], b[1], b[2],
				       parent, "information" );
#line 1401
    CHECK_PTR( mb );
    if ( button0Text.isEmpty() )
	mb->setButtonText( 1, NK2MessageBox::tr(mb_texts[NK2MessageBox::Ok]) );
    else
	mb->setButtonText( 1, button0Text );
    if ( b[1] )
	mb->setButtonText( 2, button1Text );
    if ( b[2] )
	mb->setButtonText( 3, button2Text );

    mb->setCursor( Qt::arrowCursor );
    int reply = mb->exec();

    delete mb;
    return reply-1;
}

int NK2MessageBox::information( QWidget *parent, const QString &caption,
			      const QString& text,
			      const QString& button0Text,
			      const QString& button1Text,
			      const QString& button2Text,
			      int defaultButtonNumber,
			      int escapeButtonNumber )
{
    return textBox( parent, Information, caption, text,
		    button0Text, button1Text, button2Text,
		    defaultButtonNumber, escapeButtonNumber );
}

int NK2MessageBox::warning( QWidget *parent, const QString &caption,
				 const QString& text,
				 const QString& button0Text,
				 const QString& button1Text,
				 const QString& button2Text,
				 int defaultButtonNumber,
				 int escapeButtonNumber )
{
    return textBox( parent, Warning, caption, text,
		    button0Text, button1Text, button2Text,
		    defaultButtonNumber, escapeButtonNumber );
}

int NK2MessageBox::critical( QWidget *parent, const QString &caption,
				  const QString& text,
				  const QString& button0Text,
				  const QString& button1Text,
				  const QString& button2Text,
				  int defaultButtonNumber,
				  int escapeButtonNumber )
{
    return textBox( parent, Critical, caption, text,
		    button0Text, button1Text, button2Text,
		    defaultButtonNumber, escapeButtonNumber );
}

void NK2MessageBox::aboutQt( QWidget *parent, const QString &caption )
{
    QString c = caption;
    if ( c.isNull() )
	c = "About Qt";
    NK2MessageBox *mb = new NK2MessageBox( parent, "about qt" );
    mb->setCaption( caption.isNull()?QString::fromLatin1("About Qt"):caption );
    mb->setText( *translatedTextAboutQt );
    QPixmap pm;
    QImage logo( (const char **)qtlogo_xpm);
    if ( qGray(mb->palette().active().text().rgb()) >
         qGray(mb->palette().active().base().rgb()) )
    {
	// light on dark, adjust some colors
	logo.setColor( 0,0xFFffffff);
	logo.setColor( 1,0xFF666666);
	logo.setColor( 2,0xFFcccc66);
	logo.setColor( 4,0xFFcccccc);
	logo.setColor( 6,0xFFffff66);
	logo.setColor( 7,0xFF999999);
	logo.setColor( 8,0xFF3333FF);
	logo.setColor( 9,0xFFffff33);
	logo.setColor(11,0xFFcccc99);
    }
    if ( pm.convertFromImage( logo ) )
	mb->setIconPixmap( pm );
    mb->setButtonText( 0, tr("OK") );
    if ( mb->mbd && mb->mbd->pb[0] ) {
	mb->mbd->pb[0]->setAutoDefault( TRUE );
	mb->mbd->pb[0]->setFocusPolicy( QWidget::StrongFocus );
	mb->mbd->pb[0]->setDefault( TRUE );
	mb->mbd->pb[0]->setFocus();
    }
    mb->exec();
}

void NK2MessageBox::setIcon( const QPixmap &pix )
{
    //reimplemented to avoid compiler warning.
    QDialog::setIcon( pix );
}

Qt::TextFormat NK2MessageBox::textFormat() const
{
    return label->textFormat();
}

void NK2MessageBox::setTextFormat( Qt::TextFormat format )
{
    label->setTextFormat( format );
}
