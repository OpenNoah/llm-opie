// WifiControl: one question, "switch the wireless network service on / off
// now?", depending on the state noah_net_power_manager.sh reports; the answer
// 是 runs that script. The task bar is then told to read the state again.
#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/qcopenvelope_qws.h>
#include "nmmessagedialog.h"

static QString toUnicode( const char *text )
{
    QString s( text );
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

int main( int argc, char **argv )
{
    QPEApplication app( argc, argv );

    int result = system( "/sbin/noah_net_power_manager.sh get_status" ) / 256;

    NMMessageDialog dlg( 0, TRUE, 0, 0 );
    app.setMainWidget( &dlg );
    printf( "####result:%d###\n", result );

    if ( result == 0 ) {
        dlg.setText( toUnicode( "您想现在开启无线网络服务?" ) );
        dlg.setButton( (NMMessageDialog::Button)0, toUnicode( "是" ), 0, 0 );
        dlg.setButton( (NMMessageDialog::Button)1, toUnicode( "否" ), 0, 0 );
        dlg.setIcon( (NMMessageDialog::Icon)1 );
        if ( dlg.exec() == 1 ) {
            printf( "#########/sbin/noah_net_power_manager.sh start_service#########\n" );
            system( "/sbin/noah_net_power_manager.sh start_service" );
        }
    } else {
        dlg.setText( toUnicode( "您想现在关闭无线网络服务?" ) );
        dlg.setButton( (NMMessageDialog::Button)0, toUnicode( "是" ), 0, 0 );
        dlg.setButton( (NMMessageDialog::Button)1, toUnicode( "否" ), 0, 0 );
        dlg.setIcon( (NMMessageDialog::Icon)1 );
        if ( dlg.exec() == 1 ) {
            printf( "###########/sbin/noah_net_power_manager.sh stop_service########\n" );
            system( "/sbin/noah_net_power_manager.sh stop_service" );
        }
    }

    QCopEnvelope( "QPE/System", "resetWifiStatus()" );
    qApp->processEvents();
    printf( "###########QCopEnvelope  ( QPE/System, resetWifiStatus() );############\n" );
    return 0;
}
