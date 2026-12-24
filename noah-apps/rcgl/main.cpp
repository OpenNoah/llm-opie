#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "libpassword.h"
#include "mainwindow.h"

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    // The texts of libpassword are GBK.
    QTextCodec *codec = a.defaultCodec();
    a.setDefaultCodec( QTextCodec::codecForName( "gb2312" ) );
    if ( !judgePassword( UserPassword, 0 ) )
        return 0;
    a.setDefaultCodec( codec );
    QTranslator translator( 0 );
    translator.load( "rcgl_cn", QPEApplication::qpeDir() + "i18n/zh_CN" );
    a.installTranslator( &translator );
    MainWindow w;
    a.setMainWidget( &w );
    w.showMaximized();
    w.setFixedSize( 320, 214 );
    return a.exec();
}
