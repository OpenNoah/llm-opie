#include <kapp.h>
#include <klocale.h>
#include <kaboutdata.h>
#include <kdebug.h>
#include <dcopclient.h>
#include <qlabel.h>
#include <qpainter.h>
#include <string.h>

#include <khtml_part.h>
#include <khtmlview.h>
#include <kconfig.h>

#include "kflashpart.h"
#include "kflashpart.moc"

#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include "swfplayer.h"

// vendor: films are played by libplayer (swf_...) instead of the flashlib of this directory, which stays linked in

#ifdef NOAH_HOST_PORT
#include "hostswf.h"
#include <qpe/noahrootfs.h>
#define g_ui m_ui               // the vendor has one for all films
#else
swf_ui *g_ui;
#endif
KFlashWidget *p_widget;
QImage *g_image;                        // vendor: never set, so paintEvent() draws nothing
int key_status[42];                     // by the numbers of Flash; never set
int down;                               // the pen is down

static void nothing1( swf_ui * )
{
}

static void nothing2( swf_ui * )
{
}

static int isKeyDown( swf_ui *, int key )
{
    if ( ( key >= 37 && key <= 40 ) || key == 13 )
	return key_status[key];
    return 0;
}

static int readFilm( swf_ui *, int, unsigned char *, int )
{
#ifndef __mips__ // vendor: returns no value
    return 0;
#endif
}

static void openUrl( swf_ui *, const char *, const char * )
{
}

#ifdef NOAH_HOST_PORT
class HostFilm
{
public:
    static void draw( swf_ui *ui, char *picture )
    {
	KFlashWidget *w = (KFlashWidget *)ui->unknown7;
	w->m_picture = QImage( (uchar *)picture, ui->width, ui->height, 32, 0, 0, QImage::IgnoreEndian ).copy();
	w->repaint( FALSE );
    }
};
#endif
static void drawPicture( swf_ui *ui, char *picture )
{
#ifdef NOAH_HOST_PORT
    HostFilm::draw( ui, picture );
    return;
#endif
    QImage image( (uchar *)picture, ui->width, ui->height, 32, 0, 0, QImage::IgnoreEndian );
    QPainter p( p_widget );
    p.drawImage( ui->x, ui->y, image );
}

static bool s_soundEnabled = false;

// Flash library specific callback functions
static void getUrl( char *url, char *target, void *client_data )
{
    if ( client_data )
	((KFlashPart*)client_data)->cbGetUrl( url, target );
}

static void getSwf( char *url, int level, void *client_data )
{
    if ( client_data )
	((KFlashPart*)client_data)->cbGetSwf( url, level );
}

static void cursorOnOff( int on, void *client_data )
{
    if ( client_data )
	((KFlashWidget*)client_data)->cbCursorOnOff( on );
}

class KFlashBrowserExtension : public KParts::BrowserExtension
{
    friend class KFlashPart;
public:
    KFlashBrowserExtension( KParts::ReadOnlyPart *parent,
                          const char *name = 0L )
        : KParts::BrowserExtension( parent, name ) {}
    ~KFlashBrowserExtension() {}
};



KInstance*  KFlashFactory::s_instance = 0L;
KAboutData* KFlashFactory::s_about = 0L;

KFlashFactory::KFlashFactory()
    : KParts::Factory()
{
    kdDebug(1432) << "KFlashFactory::KFlashFactory" << endl;
}

KFlashFactory::~KFlashFactory()
{
   kdDebug(1432) << "KFlashFactory::~KFlashFactory" << endl;

   if ( s_instance ) {
       delete s_instance;
       delete s_about;
   }
   s_instance = 0;
}

KParts::Part *KFlashFactory::createPartObject(QWidget *parentWidget, const char *widgetName, 
		                              QObject *parent, const char *name, 
					      const char * /*className*/, 
					      const QStringList &args )
{
  return new KFlashPart( parentWidget, widgetName, parent, name, args );
}

KParts::Part * KFlashFactory::createPart(QWidget *parentWidget, const char *widgetName,
                                         QObject *parent, const char *name,
                                         const char * /*classname*/, const QStringList &args)
{
    kdDebug(1432) << "KFlashFactory::createPart" << endl;
    KParts::Part *obj = new KFlashPart(parentWidget, widgetName, parent, name, args);
    emit objectCreated(obj);
    return obj;
}


KInstance *KFlashFactory::instance()
{
    kdDebug(1432) << "KFlashFactory::instance" << endl;

    if ( !s_instance )
    {
	s_about = new KAboutData( "kflashpart", I18N_NOOP("KFlashPart"),
				  PLUGIN_NAME " - " FLASH_VERSION_STRING );
	s_about->addAuthor( "Paul Chitescu", 0, "paulc-devel@null.ro" );
        s_instance = new KInstance( s_about );
    }
    return s_instance;
}

/**************************************************************************/

KFlashPart::KFlashPart(QWidget *parentWidget, const char *widgetName, QObject *parent,
                       const char *name, const QStringList &args)
    : KParts::ReadOnlyPart(parent, name), m_job(0)
{
    kdDebug(1432) << "KFlashPart::KFlashPart" << endl;
    setInstance( KFlashFactory::instance() );

    // we have to keep the class name of KParts::KFlashBrowserExtension
    // to let khtml find it
    QObject *ishtml = parentWidget;
    for ( ; ishtml; ishtml=ishtml->parent() ) {
	if ( ishtml->inherits( "KHTMLPart" ) )
	    break;
	if ( ishtml->inherits( "KHTMLView" ) ) {
	    ishtml=((KHTMLView *)ishtml)->part();
	    break;
	}
    }
    if ( ishtml )
	m_extension = ((KHTMLPart *)ishtml)->browserExtension();
    else
	m_extension = new KFlashBrowserExtension( this );

    // handle arguments
    int settings = PLAYER_LOOP;
    QStringList::ConstIterator it = args.begin();
    for ( ; it != args.end(); it++ ) {

        int equalPos = (*it).find("=");
        if ( equalPos > 0 ) {

            QString name = (*it).left( equalPos ).stripWhiteSpace().lower();
            QString value = (*it).mid( equalPos+1 ).stripWhiteSpace();

	    if ( value.left( 1 ) == "\"" && value.right( 1 ) == "\"" )
		value = value.mid( 1, value.length()-2 );

            kdDebug(1432) << "name=" << name << " value=" << value << endl;

            if ( !name.isEmpty() ) {
		if ( name == "movie" ) {
		    // TODO: store this url for further processing
		}

		value = value.lower();
                if ( name == "quality" ) {
                    if ( value == "high" ||
			 value == "autohigh" ) settings |= PLAYER_QUALITY;
                    if ( value == "low" ) settings &= ~PLAYER_QUALITY;
                } else if ( name == "loop" ) {
                    if ( value == "true" ) settings |= PLAYER_LOOP;
                    if ( value == "false" ) settings &= ~PLAYER_LOOP;
                } else if ( name == "menu" ) {
                    if ( value == "true" ) settings |= PLAYER_MENU;
                    if ( value == "false" ) settings &= ~PLAYER_MENU;
                }
            }
        }
    }

    // create a canvas to insert our widget
    m_widget = new KFlashWidget( parentWidget, widgetName );
    m_widget->setFocusPolicy( QWidget::ClickFocus );
    m_widget->setBackgroundMode( QWidget::NoBackground );
    setWidget( m_widget );
    m_widget->setPart( this );
    m_widget->setSettings( settings );
    QObject::connect( m_widget, SIGNAL( resized(int,int) ),
                      this, SLOT( pluginResized(int,int) ) );
}


KFlashPart::~KFlashPart()
{
    kdDebug(1432) << "KFlashPart::~KFlashPart" << endl;
    m_widget->setPart( 0 );
    if ( m_job )
	m_job->kill();
}


bool KFlashPart::openURL(const KURL &url)
{
    kdDebug(1432) << "-> KFlashPart::openURL " << url.url() << endl;
    QString error;

    // TODO: handle dummy URL which appears when only OBJECT but no EMBED
    m_url = url;
    QString surl = m_url.url();
    if ( surl.isEmpty() ) {
        kdDebug(1432) << "<- KFlashPart::openURL - false (no url passed to pluginpart)" << endl;
        return false;
    }


    // status messages
    emit setWindowCaption( m_url.prettyURL() );
    emit setStatusBarText( i18n( "Loading KFlash plugin for %1" ).arg( m_url.prettyURL() ) );

    // verify widget
    if ( m_widget ) {
	closeURL();
	widget()->show();
	// vendor: libplayer opens the address itself
	memset( m_widget->m_file, 0, 300 );
#ifdef NOAH_HOST_PORT
	if ( m_url.isLocalFile() )      // others cannot be opened by libplayer
	    qstrncpy( m_widget->m_file, NOAH_PATH_C( m_url.path().local8Bit() ), 300 );
	m_widget->start();
#elif defined(__mips__)
	strcpy( m_widget->m_file, m_url.url().ascii() );
#else
	qstrncpy( m_widget->m_file, m_url.url().ascii(), 300 );
#endif
        return true;
    }
    if ( error.isEmpty() ) error = i18n("Unable to initialize %1 plugin for %2").arg( "KFlash" ).arg( m_url.url() );
    QLabel *label = new QLabel( error, widget() );
    label->setAlignment( AlignCenter | WordBreak );
    label->resize( widget()->width(), widget()->height() );
    label->show();
    return true; // don't let the browser go to the download page
}


bool KFlashPart::closeURL()
{
    kdDebug(1432) << "KFlashPart::closeURL" << endl;
    if ( m_job ) {
	m_job->kill();
	m_job = 0;
    }
    return true;
}


void KFlashPart::cbGetUrl( QCString url, QCString target )
{
    kdDebug(1432) << "KFlashPart::cbGetUrl url=" << url
                  << ", target=" << target << endl;

    KURL new_url( this->url(), url );
    if ( new_url.isEmpty() || new_url.isMalformed()
	 || ( new_url.protocol() == "fscommand" )
	 || ( new_url.protocol() == "javascript" ) )
	return;

    KParts::URLArgs args;
    args.frameName = target;
    emit m_extension->openURLRequest( new_url, args );
}


void KFlashPart::cbGetSwf( QCString url, int level )
{
    kdDebug(1432) << "KFlashPart::cbGetSwf url=" << url
                  << ", level=" << level << endl;

// TBD
// Seems to load some other data stream
// Dunno yet how to implement
//    KURL new_url( this->url(), url );
//    emit m_extension->openURLRequest( new_url );
}


void KFlashPart::pluginResized(int w, int h)
{
    kdDebug(1432) << "KFlashPart::pluginResized()" << endl;
    widget()->resize( w, h );
}


void KFlashPart::slotData( KIO::Job* /*kio_job*/, const QByteArray &data )
{
    if ( data.size() == 0 )
	return;

    if ( !m_widget->addData( data ) ) {
	closeURL();
	emit canceled( i18n("Invalid data.") );
    }
}

void KFlashPart::slotFinished( KIO::Job * job )
{
    if ( job->error() )
	emit canceled( job->errorString() );
    else
	emit completed();
    m_job = 0;
}



KFlashWidget::KFlashWidget(QWidget *parent, const char *name)
      : QWidget(parent,name), m_image(0), m_handle(0), m_delay(0), m_settings(0)
{
    // vendor:
    p_widget = this;
    swf_ui *ui = (swf_ui *)malloc( sizeof( swf_ui ) );
    memset( ui, 0, sizeof( swf_ui ) );
    g_ui = ui;
    ui->draw = drawPicture;
    ui->unknown5 = nothing2;
    ui->unknown6 = nothing1;
    ui->isKeyDown = isKeyDown;
    ui->getUrl = openUrl;
#ifndef NOAH_HOST_PORT              // without it our libplayer reads the file itself
    ui->read = readFilm;
#endif
    ui->swf = 0;
#ifdef NOAH_HOST_PORT
    ui->unknown7 = this;
#endif
    initFlash();
    m_timer.start( 0 );
    QObject::connect( &m_timer, SIGNAL( timeout() ),
		      this, SLOT( slotTimeout() ) );
}


KFlashWidget::~KFlashWidget()
{
    kdDebug(1432) << "KFlashWidget::~KFlashWidget" << endl;
    m_timer.stop();
    if ( m_image )
        delete m_image;
    swf_reent_free( g_ui->swf );        // vendor:
    free( g_ui );
}


void KFlashWidget::initFlash()
{
    // vendor: empty
}


bool KFlashWidget::addData( const QByteArray &data, int level )
{
    if ( data.size() ) {
	int tmp = m_data.size();
	if ( tmp ) {
	    m_data.resize( tmp + data.size() );
	    memcpy( m_data.data() + tmp, data.data(), data.size() );
	}
	else
	    m_data = data;
    }

    int status = FlashParse( m_handle, level, m_data.data(), m_data.size() );
    if ( ( status == FLASH_PARSE_ERROR ) || ( status & FLASH_PARSE_OOM ) )
	return false;

    if ( status & FLASH_PARSE_START )
	initFlash();

    return true;
}

void KFlashWidget::reCompute()
{
    if ( !m_image ) {
	int bitdepth = QPixmap::defaultDepth();
	switch ( bitdepth ) {
	    // Flashlib only supports 16, 24, 32
	    // QImage   only supports  1,  8, 32
//	    case 16:
//	    case 24:
	    case 32:
		break;
	    default:
		bitdepth=32;
	}
	m_image=new QImage( width(), height(), bitdepth );
	if ( m_image ) {
	    m_image->fill( 0 );
	}
    }
    if ( !m_image ) {
	kdWarning(1432) << "KFlashPart::reCompute(): Failed to create QImage!!!" << endl;
	return;
    }
    memset( &m_disp, 0, sizeof(m_disp) );
    m_disp.width=m_image->width();
    m_disp.height=m_image->height();
    m_disp.bpl=m_image->bytesPerLine();
    m_disp.depth=m_image->depth();
    m_disp.bpp=m_image->depth()/8;
    m_disp.pixels=m_image->bits();
}


void KFlashWidget::resizeEvent( QResizeEvent *ev )
{
    QWidget::resizeEvent( ev );
    if ( m_image )
	*m_image = m_image->smoothScale( width(), height() );
    reCompute();
#ifdef NOAH_HOST_PORT
    if ( g_ui->swf ) {
	g_ui->width = QMAX( width(), 1 );
	g_ui->height = QMAX( height(), 1 );
	swf_set_size( g_ui->swf, g_ui->width, g_ui->height );
    }
#endif
    emit resized( width(), height() );
}


void KFlashWidget::paintEvent ( QPaintEvent * /*ev*/ )
{
#ifdef NOAH_HOST_PORT
    QPainter film( this );
    if ( m_picture.isNull() )
	film.fillRect( rect(), black );
    else
	film.drawImage( 0, 0, m_picture );
    return;
#endif
    m_image = g_image;                  // vendor:
    if ( m_image ) {
        QPainter p( this );
        p.drawImage( 0, 0, *m_image );
    }
}


void KFlashWidget::execFlash( long flag, FlashEvent *fe )
{
    if ( !m_handle )
	return;

    struct timeval tm;
    FlashExec(m_handle, flag, fe, &tm);
    if ( m_disp.flash_refresh )
        update(); // Or repaint() ?
}

// vendor: no value is returned
bool KFlashWidget::event( QEvent *ev )
{
#ifdef __mips__
    QWidget::event( ev );
#else
    return QWidget::event( ev );
#endif
}

void KFlashWidget::mousePressEvent( QMouseEvent *ev )
{
    if ( !g_ui->swf )
	return;
    down = 1;
    QPoint pos;
#ifdef NOAH_HOST_PORT
    pos = ev->pos();
#else
    pos = mapToGlobal( QPoint( ev->x(), ev->y() ) );
#endif
    int n = swf_mouse_down( g_ui->swf, pos.x(), pos.y() );
    if ( n < 0 )
	printf( "nr:%d\n", n );
}

void KFlashWidget::mouseReleaseEvent( QMouseEvent *ev )
{
    if ( !g_ui->swf )
	return;
    down = 0;
    QPoint pos;
#ifdef NOAH_HOST_PORT
    pos = ev->pos();
#else
    pos = mapToGlobal( QPoint( ev->x(), ev->y() ) );
#endif
    int n = swf_mouse_up( g_ui->swf, pos.x(), pos.y() );
    if ( n < 0 )
	printf( "nr:%d\n", n );
}

void KFlashWidget::mouseMoveEvent( QMouseEvent *ev )
{
    if ( !g_ui->swf )
	return;
    QPoint pos;
#ifdef NOAH_HOST_PORT
    pos = ev->pos();
#else
    pos = mapToGlobal( QPoint( ev->x(), ev->y() ) );
#endif
    int n = swf_mouse_move( g_ui->swf, pos.x(), pos.y(), down );
    if ( n < 0 )
	printf( "nr:%d", n );
}

// The first call opens the film, each later one draws a picture and sets the timer for the next.
int KFlashWidget::playFlash( const char *file )
{
    m_timer.stop();
#ifdef NOAH_HOST_PORT
    if ( !g_ui->swf && !*file )         // no address yet
	return -1;
    if ( !g_ui->swf ) {
	g_ui->swf = swf_reent_new();
	if ( !g_ui->swf )
	    return -1;
	swf_set_ui( g_ui->swf, g_ui );
	g_ui->width = QMAX( width(), 1 );
	g_ui->height = QMAX( height(), 1 );
	if ( swf_play_url( g_ui->swf, file ) < 0 ||
	     swf_set_size( g_ui->swf, g_ui->width, g_ui->height ) < 0 )
	    return -1;
	m_timer.start( 20 );
	return 0;
    }
#else
    if ( !g_ui->swf ) {
	char path[256];
	memset( path, 0, 256 );
#ifdef __mips__
	if ( strstr( file, "file://" ) )
	    strcpy( path, file + 7 );
	else
	    strcpy( path, file );
#else                                   // Vendor bug: longer names
	qstrncpy( path, strstr( file, "file://" ) ? file + 7 : file, 256 );
#endif
	g_ui->swf = swf_reent_new();
	swf_set_ui( g_ui->swf, g_ui );  // Vendor bug: before the test
	if ( g_ui->swf ) {
	    char name[256] = {0};
	    memset( name, 0, 256 );
#ifdef __mips__
	    strcpy( name, QTextCodec::codecForName( "gbk" )->fromUnicode( path ) );
#else
	    qstrncpy( name, QTextCodec::codecForName( "gbk" )->fromUnicode( path ), 256 );
#endif
	    if ( swf_play_url( g_ui->swf, name ) >= 0 ) {
		int w, h;
		swf_get_size( g_ui->swf, &w, &h );
		resize( w, h );
		g_ui->unknown2 = 0;
		if ( swf_set_size( g_ui->swf, 321, 241 ) >= 0 ) {
		    m_timer.start( 20 );
		    return 0;
		}
	    }
	}
    } else
#endif
    {
	int n = swf_play( g_ui->swf, 1, 60 );
	if ( n >= 0 ) {
	    if ( n == 0 )
		n = 1;
	    m_timer.start( n );
	    return 0;
	}
    }
    return -1;
}

void KFlashWidget::slotTimeout()
{
    playFlash( m_file );                // vendor:
}

void KFlashWidget::cbCursorOnOff( int on )
{
    kdDebug(1432) << "KFlashWidget::cbSetCursorOnOff on=" << on << endl;

    if ( on ) unsetCursor();
    else setCursor( Qt::blankCursor );
}


extern "C"
{
    void* init_libkflash()
    {
	return new KFlashFactory;
    }
}

#if defined(KONQ_EMBEDDED)
#include <kio/mimehandler.h>

extern "C" void konqe_register_libkflashpart()
{
    kdDebug() << "0konqe_register_libkflashpart...POPSTAR" << endl; // vendor:
    KConfig *config = KGlobal::config();
    kdDebug() << "11konqe_register_libkflashpart...POPSTAR" << endl;
    KConfigGroupSaver saver( config, QString::fromLatin1( "KFlashPart" ) );
    kdDebug() << "1konqe_register_libkflashpart...POPSTAR" << endl;
    if ( config->readBoolEntry( "GlobalEnabled", true ) ) {
	s_soundEnabled = config->readBoolEntry( "SoundEnabled", false );
	QStringList types;
	types << "application/x-shockwave-flash" << ".swf";
	types << "application/x-futuresplash" << ".spl";
	for ( QStringList::Iterator it = types.begin(); it != types.end(); ++it ) // vendor:
	    kdDebug() << *it;
	kdDebug() << endl;
	kdDebug() << "2konqe_register_libkflashpart...POPSTAR" << endl;
	KIO::MimeHandler::AddHandler(new KIO::MimePart(types, new KFlashFactory));
	kdDebug() << "3konqe_register_libkflashpart...POPSTAR" << endl;
    }
}

#endif
