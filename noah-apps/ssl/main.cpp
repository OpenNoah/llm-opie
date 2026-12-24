// ssl: starts the program a data file belongs to and hands it the file name.
//
// The last 48 bytes of the file begin with a 4 letter mark that names the
// program; two older kinds have an 8 byte mark at the start of the file.
// The program gets "<exec line>######<file>". A running copy is ended first.
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/applnk.h>

int main( int argc, char **argv )
{
    QPEApplication app( argc, argv );
    app.setDefaultCodec( QTextCodec::codecForName( "gbk" ) );

    if ( argc >= 2 ) {
        FILE *fp = fopen( app.argv()[1], "rb" );
        if ( fp ) {
            fseek( fp, -48, SEEK_END );
            if ( ftell( fp ) > 48 ) {
                char mark[5] = {0};
                fread( mark, 1, 4, fp );
                char buf[256];                  // RE: cleared, never used
                memset( buf, 0, sizeof( buf ) );
                if ( strcmp( mark, "TEST" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/2Search/" + "02NoahAsk.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "WIKI" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/2Search/" + "00searchteck.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "BOOK" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/2Search/" + "01searchbook.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "SENT" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps2/engsearch/" + "00searchsentance.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "COMP" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/2Search/" + "04compsearch.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "HIST" ) == 0 || strcmp( mark, "GEOG" ) == 0
                            || strcmp( mark, "POLI" ) == 0 || strcmp( mark, "BIOL" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/2Search/" + "05sdzs.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else if ( strcmp( mark, "DGDK" ) == 0 ) {
                    AppLnk lnk( QPEApplication::qpeDir() + "apps/1Math/" + "04geomdic.desktop" );
                    if ( lnk.isValid() ) {
                        Global::terminate( &lnk );
                        QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                        Global::xxExecute( s );
                    }
                } else {
                    // RE: vendor bug, always true: 0 < 64
                    fseek( fp, 0, SEEK_SET );
                    if ( ftell( fp ) < 64 ) {
                        char name[9] = {0};
                        fread( name, 1, 8, fp );
                        fclose( fp );
                        if ( strcmp( name, "Grarssl" ) == 0 ) {
                            AppLnk lnk( QPEApplication::qpeDir() + "apps2/engsearch/" + "01syntax.desktop" );
                            if ( lnk.isValid() ) {
                                Global::terminate( &lnk );
                                QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                                Global::xxExecute( s );
                            }
                        } else if ( strcmp( name, "YueDussl" ) == 0 ) {
                            AppLnk lnk( QPEApplication::qpeDir() + "apps/3Study/" + "09read.desktop" );
                            if ( lnk.isValid() ) {
                                Global::terminate( &lnk );
                                QString s = QString( "%1######%2" ).arg( lnk.exec() ).arg( QTextCodec::codecForName( "gbk" )->toUnicode( app.argv()[1] ) );
                                Global::xxExecute( s );
                            }
                        } else {
                            QMessageBox::warning( 0, app.tr( "提示信息" ), app.tr( "此文件在此不能打开！" ), app.tr( "确定" ) );
                        }
                    }
                }
            } else {
                QMessageBox::warning( 0, app.tr( "提示信息" ), app.tr( "此文件在此不能打开！" ), app.tr( "确定" ) );
                fclose( fp );
            }
        } else {
            printf( "open file failed:%s\n", app.argv()[1] );
        }
    } else {
        printf( "parameter error!\n" );
        return -1;
    }
    return 0;
}
