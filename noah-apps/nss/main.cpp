#include <qpe/qpeapplication.h>
#include <qpixmapcache.h>
#include <qtextcodec.h>
#include "NSSMainWindow.h"
#include "NSSPublic.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;      // the PC's Return key
#endif

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahstage.h>

// Every page is a picture of the device's screen: they share one window of
// any size and scale with it.  The small dialogs lie over the page.
class PageScaler : public QObject
{
public:
    PageScaler( QObject *parent ) : QObject( parent ) {}

protected:
    bool eventFilter( QObject *o, QEvent *e )
    {
        if ( e->type() == QEvent::Show && o->isWidgetType() ) {
            QWidget *w = (QWidget *)o;
            if ( w->isTopLevel() && !w->isPopup() && w->width() >= 320 && w->height() >= 240 ) {
                NOAH_VIEW_SCALED( w )
                noah_qws_set_title( w, QRect( 0, 0, w->width(), 26 ) );
            }
        }
        return false;
    }
};
#endif

int main( int argc, char *argv[] )
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app( argc, argv );
    app.setDefaultCodec( QTextCodec::codecForName( "GBK" ) );
#ifdef NOAH_HOST_RESIZE
    NOAH_STAGE( 320, 240 )
    app.installEventFilter( new PageScaler( &app ) );
#endif
    QString file;
    if ( argc > 1 )
        file = argv[1];
    QPixmapCache::setCacheLimit( 2048 );
    NSSMainWindow window( 0, "nss_mainwindow" );
    app.setMainWidget( &window );
    window.resize( NSSPublic::getDesktopSize() );
    window.show();
    if ( argc > 1 )
        window.setPassFile( argv[1] );
    return app.exec();
}
