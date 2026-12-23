/*
 * NMTurnonDisplay -- see nmturnondisplay.h. Reconstructed from libnmturnon.so.1.
 * Function bodies follow the vendor decompile/disassembly; string literals are the
 * vendor's (GBK bytes written as octal escapes). RE: marks vendor quirks.
 */
#include "nmturnondisplay.h"
#include "nmturnonlabel.h"

#include <qtimer.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qfile.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtopia/applnk.h>
#include <qtopia/config.h>
#include <qtopia/global.h>
#include <qtopia/qpeapplication.h>
#include <stdlib.h>

/* libmadplayer entry points (not reconstructed here; left undefined, as in the vendor). */
extern "C" {
int  InitMp3();
int  IsMp3OnIdle();
void playmp3( const char *file );
void repeatPlaymp3( const char *file, int count );
void StopMp3();
void DestroyMp3();
}

NMTurnonDisplay *NMTurnonDisplay::td = 0;


NMTurnonDisplay::NMTurnonDisplay()
    : QObject( 0, 0 ), m_label( 0 ), m_timer( 0 ), m_check( 0 )
{
    m_carton = FALSE;
    m_busy = FALSE;
    m_mp3 = FALSE;
    m_label = new NMTurnonLabel( 0, 0, 0 );
    m_label->setFocusPolicy( QWidget::StrongFocus );
    m_label->setFocus();
    m_label->setAlignment( AlignHCenter | AlignVCenter );
    m_label->setBackgroundColor( Qt::black );

    m_timer = new QTimer( this, 0 );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(checkStatus()) );
    m_check = new QTimer( this, 0 );
    connect( m_check, SIGNAL(timeout()), this, SLOT(checkStatus()) );
    m_stop = new QTimer( this, 0 );
    connect( m_stop, SIGNAL(timeout()), this, SLOT(stopAll()) );
    init();
}


NMTurnonDisplay::~NMTurnonDisplay()
{
    if ( m_label )
	delete m_label;
    m_label = 0;
    if ( m_timer )
	delete m_timer;
    m_timer = 0;
    if ( m_check )
	delete m_check;
    m_check = 0;
    if ( m_stop )
	delete m_stop;
    m_stop = 0;
}


NMTurnonDisplay *NMTurnonDisplay::instance( bool init )
{
    if ( !td ) {
	td = new NMTurnonDisplay;
    } else if ( init ) {
	td->init();
    }
    return td;
}


void NMTurnonDisplay::init()
{
    Config cfg( QString( "TurnonSetting" ), Config::User );
    cfg.setGroup( QString( "Setting" ) );
}


bool NMTurnonDisplay::isDefaultStop()
{
    Global::Np1000_restartScreenSaver();
    QMovie *mv = m_label->movie();
    if ( !mv || !mv->running() )
	return IsMp3OnIdle() != 0;
    return FALSE;
}


void NMTurnonDisplay::stopMp3()
{
    if ( !m_mp3 )
	return;
    m_mp3 = FALSE;
    StopMp3();
    DestroyMp3();
}


void NMTurnonDisplay::stopAll()
{
    m_busy = FALSE;
    m_timer->stop();
    m_check->stop();
    m_stop->stop();
    m_label->loop = FALSE;
    m_label->close( FALSE );
    stopMp3();
    qApp->removeEventFilter( this );
    Global::Np1000_restartScreenSaver();
}


void NMTurnonDisplay::playMp3( const char *file )
{
    if ( InitMp3() == 1 ) {
	m_mp3 = TRUE;
	playmp3( file );
    }
}


void NMTurnonDisplay::checkStatus()
{
    if ( isDefaultStop() )
	stopAll();
    else
	m_check->start( 500, TRUE );
}


void NMTurnonDisplay::showImage( const QImage &img )
{
    QImage copy( img );
    QPixmap pix;
    pix.convertFromImage( copy.smoothScale( 320, 240 ), QPixmap::Auto );
    m_label->setPixmap( pix );
    m_label->showFullScreen();
}


void NMTurnonDisplay::showMovie( const QMovie &movie, bool loop )
{
    m_label->loop = loop;
    m_label->setMovie( movie );
    m_label->showFullScreen();
}


void NMTurnonDisplay::showCarton()
{
    m_carton = TRUE;
    // Audit 2026-12-15 2f: the vendor builds the path with the inline
    // operator+(const QString&, const char*) inside one full-expression (the
    // temporary is destroyed before showMovie); full-immediate identical.
    QMovie movie( QPEApplication::qpeDir() + "data/system/turnon/carton/bg.gif", 1024 );
    showMovie( movie, TRUE );
    int i = 0;
    do {
	i = i + 1;
	qApp->processEvents();
    } while ( i != 5 );

    QString mp3 = QPEApplication::qpeDir() + "data/system/turnon/carton/bg.mp3";
    if ( InitMp3() == 1 ) {
	m_mp3 = TRUE;
	QCString cs = QTextCodec::codecForName( "gbk", 0 )->fromUnicode( mp3 );
	repeatPlaymp3( cs.data(), -1 );
    }
    m_stop->start( 20000, TRUE );
}


// Not identical: two argument moves in the image path swap places.
void NMTurnonDisplay::showFile( QString file )
{
    // RE: m_file is compared with operator!= but never assigned in the vendor code.
    QString ext = file.mid( file.length() - 4 ).lower();
    if ( ext == ".gif" ) {
	if ( !( m_file != file ) ) {
	    if ( !m_movie.isNull() ) {
		showMovie( m_movie, FALSE );
		return;
	    }
	}
	QMovie mv( file, 1024 );
	if ( mv.isNull() )
	    stopAll();
	else
	    showMovie( mv, FALSE );
    } else {
	if ( !( m_file != file ) ) {
	    if ( !m_image.isNull() ) {
		showImage( m_image );
		return;
	    }
	}
	QImage img( file, 0 );
	if ( img.isNull() )
	    stopAll();
	else
	    showImage( img );
    }
}


void NMTurnonDisplay::showText( const QString &text )
{
    QString out( "" );
    QFontMetrics fm = m_label->fontMetrics();
    int start = 0;
    for ( int end = 0; end < text.length(); end++ ) {
	if ( fm.width( text.mid( start, end - start ) ) > 300 ) {
	    out += text.mid( start, end - start ) + "\n";
	    start = end;
	}
    }
    out += text.mid( start );
    m_label->setBackgroundColor( m_label->colorGroup().background() );
    m_label->setText( out );
    m_label->showFullScreen();
}


// Not identical: stack slots of the string temporaries, and registers.
void NMTurnonDisplay::gotoPlayCarton()
{
    m_stop->stop();
    if ( QFile::exists( QString::fromLocal8Bit( "/mnt/UsrDisk/\271\246\304\334\321\335\312\276.swf", -1 ) ) ) {
	QString opie( getenv( "OPIEDIR" ) );
	// Audit 2026-12-15 2e: the vendor builds the Config path with the inline
	// operator+(const QString&, const char*) (a temporary, not a named copy).
	Config cfg( opie + "/apps/resourcemanager.app", Config::File );
	cfg.setGroup( QString( "MineType" ) );
	// RE: the vendor calls the const readEntryDirect overload here.
	QString app = ((const Config &)cfg).readEntryDirect( QString( "swf" ), QString::null );
	// Audit 2026-12-15 2e: the vendor tests !isNull() && !isEmpty() (logically
	// the same as !isEmpty()).
	if ( !app.isNull() && !app.isEmpty() ) {
	    // 2e: the vendor uses operator+(QString,QString), not QString(..) += app.
	    AppLnk lnk( QPEApplication::qpeDir() + app );
	    // Audit 2026-12-15 2b: the vendor tests lnk.isValid() (!mLinkFile.isNull(),
	    // AppLnk+64; 0x7f4c), not !lnk.exec().isEmpty().
	    if ( lnk.isValid() ) {
		Global::terminate( &lnk );
		// Audit 2026-12-15 2c: the vendor formats lnk.exec() (AppLnk+40), not
		// lnk.name(); 0x7fbc..0x7fc8. 2d: codec name "gbk" (0x8154), and the
		// vendor calls toUnicode(const char*) on the local8Bit() temporary in
		// one expression (the QCString is destroyed after xxExecute).
		QString msg = QString( "%1######%2" ).arg( lnk.exec() ).arg( QString::fromLocal8Bit( "/mnt/UsrDisk/\271\246\304\334\321\335\312\276.swf", -1 ) );
		QTextCodec *codec = QTextCodec::codecForName( "gbk", 0 );
		Global::xxExecute( codec->toUnicode( msg.local8Bit().data() ), QString::null );
	    }
	}
	m_timer->stop();
	m_check->stop();
	stopMp3();
	qApp->removeEventFilter( this );
	QTimer::singleShot( 3500, this, SLOT(stopAll()) );
    } else {
	stopAll();
	QString caption( "\314\341\312\276\320\305\317\242" );
	caption = QTextCodec::codecForName( "GBK", 0 )->toUnicode( "\314\341\312\276\320\305\317\242" );
	QString text( "\261\276\265\330\264\305\305\314\326\320\303\273\323\320\"\271\246\304\334\321\335\312\276\"\266\257\273\255\243\254\012\307\353\265\275www.noahedu.com\317\302\324\330." );
	text = QTextCodec::codecForName( "GBK", 0 )->toUnicode( "\261\276\265\330\264\305\305\314\326\320\303\273\323\320\"\271\246\304\334\321\335\312\276\"\266\257\273\255\243\254\012\307\353\265\275www.noahedu.com\317\302\324\330." );
	QString ok( "\310\267\266\250" );
	ok = QTextCodec::codecForName( "GBK", 0 )->toUnicode( "\310\267\266\250" );
	QMessageBox::warning( 0, caption, text, ok, QString::null, QString::null, 0, -1 );
    }
}


bool NMTurnonDisplay::eventFilter( QObject *o, QEvent *e )
{
    if ( m_label == o && e->type() == QEvent::FocusOut ) {
	stopAll();
	return TRUE;
    }
    if ( !m_carton ) {
	if ( e->type() == QEvent::MouseButtonPress ||
	     e->type() == QEvent::MouseButtonRelease ||
	     e->type() == QEvent::MouseButtonDblClick ||
	     e->type() == QEvent::KeyPress ||
	     e->type() == QEvent::KeyRelease ||
	     ( m_label == o && e->type() == QEvent::WindowDeactivate ) ) {
	    stopAll();
	    return TRUE;
	}
    } else {
	if ( e->type() == QEvent::KeyRelease ) {
	    QKeyEvent *ke = (QKeyEvent *)e;
	    if ( ke->key() == Key_Escape ) {
		stopAll();
		return TRUE;
	    }
	    if ( ke->key() == Key_Enter ) {
		gotoPlayCarton();
		return TRUE;
	    }
	}
	if ( e->type() == QEvent::MouseButtonRelease ) {
	    QMouseEvent *me = (QMouseEvent *)e;
	    if ( me->x() >= 136 && me->y() >= 212 && me->x() < 236 && me->y() < 236 ) {
		gotoPlayCarton();
		return TRUE;
	    }
	    if ( me->x() >= 242 && me->y() >= 212 && me->x() < 317 && me->y() < 236 ) {
		stopAll();
		return TRUE;
	    }
	}
    }
    return FALSE;
}


void NMTurnonDisplay::exec()
{
    qApp->processEvents();
    m_carton = FALSE;
    Global::Np1000_restartScreenSaver();
    if ( m_busy )
	return;
    m_busy = TRUE;

    Config cfg( QString( "TurnonSetting" ), Config::User );
    cfg.setGroup( QString( "Setting" ) );
    int type = cfg.readNumEntry( QString( "TYPE" ), 4 );
    QString music = cfg.readEntryDirect( QString( "MUSIC" ), QString::null );
    QString picture = cfg.readEntryDirect( QString( "PICTURE" ), QString::null );
    QString greeting = cfg.readEntryDirect( QString( "GREETING" ), QString::null );

    // vendor: isNull() and isEmpty() are both tested (logically the same as isEmpty())
    switch ( type ) {
    case 1:
	if ( !picture.isNull() && !picture.isEmpty() ) {
	    if ( !music.isNull() && !music.isEmpty() )
		playMp3( QTextCodec::codecForName( "gbk", 0 )->fromUnicode( music ).data() );
	    showFile( QString( QTextCodec::codecForName( "gbk", 0 )->fromUnicode( picture ).data() ) );
	    m_timer->start( 4000, TRUE );
	    break;
	}
	m_busy = FALSE;
	return;
    case 3:
	if ( !greeting.isNull() && !greeting.isEmpty() ) {
	    if ( !music.isNull() && !music.isEmpty() )
		playMp3( QTextCodec::codecForName( "gbk", 0 )->fromUnicode( music ).data() );
	    showText( greeting );
	    m_timer->start( 4000, TRUE );
	    break;
	}
	m_busy = FALSE;
	return;
    case 4:
	showCarton();
	break;
    default:
	m_busy = FALSE;
	return;
    }
    qApp->installEventFilter( this );
    m_label->showFullScreen();
}

// (The moc output is compiled as a separate translation unit, moc_nmturnondisplay.cpp,
// as in the vendor -- audit 2026-12-15 2a; it is no longer #included here.)
