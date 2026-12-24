#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>

#include "opiemail.h"

using namespace Opie::Core;

// np1501: a program of its own (was OPIE_EXPORT_APP( OApplicationFactory<OpieMail> ))
int main( int argc, char **argv )
{
    QPEApplication app( argc, argv );

    QTranslator trans( qApp );
    if ( trans.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/email.qm" ) )
        app.installTranslator( &trans );
    QTranslator transWrapper( qApp );
    if ( transWrapper.load( QPEApplication::qpeDir() + QString( "i18n/" ) + QTextCodec::locale() + "/libmailwrapper.qm" ) )
        app.installTranslator( &transWrapper );

    OpieMail mail( 0, 0, 0 );
    app.setMainWidget( &mail );
    mail.setGeometry( 0, 26, 320, 194 );
    mail.show();
    return app.exec();
}
