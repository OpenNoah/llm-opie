/*
 * libimemodule.so.1 (NP1501): the input-method manager (imemodule.h).
 * Reconstructed from the vendor binary; the two debug printf()s report __LINE__ 70
 * and 91, so the function bodies keep the vendor's line positions.
 */
#include "imemodule.h"

#include <qpe/qpeapplication.h>
#include <qdir.h>
#include <qtimer.h>
#include <stdio.h>

imeInputModeManager::imeInputModeManager( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    curInputMode = 0;
    setGeometry( QRect( -1, -1, 1, 1 ) );
    QTimer::singleShot( 10, this, SLOT(loadInputMode()) );
    puts( "-----imemodule constructor completely!!!~ " );
}

extern "C" imeInputModeManager *createIME( QWidget *parent )
{
    return new imeInputModeManager( parent, 0, 0 );
}

// Releases every plugin; the list keeps the records (with library = 0) until the
// destructor clears it.
void imeInputModeManager::unloadInputMode()
{
    QValueList<InputMethod>::Iterator it;
    for ( it = inputModeList.begin(); it != inputModeList.end(); ++it )
        (*it).releaseInterface();
}

// Called by nobody in the firmware (qpe's destroyIMEGUI() is empty).
imeInputModeManager::~imeInputModeManager()
{
    unloadInputMode();
    inputModeList.clear();
}

// The plugin files: plugins/nminputmethod/lib*.so, sorted by name.
QStringList imeInputModeManager::inputModeLibary()
{
    QString path = QPEApplication::qpeDir() + "plugins/nminputmethod";
    QDir dir( path, "lib*.so" );
    return dir.entryList();
}

// libName empty: load every plugin whose name contains "-mode" (the vendor ships one,
// libtouch-mode.so); otherwise load libName. The current input method is the first
// one in the list. Vendor quirks kept: the plugin is queried twice (once for the
// debug line), InputMethod::newIM is left uninitialised, and only the "-mode" branch
// resets iface before each query.
void imeInputModeManager::loadInputMode( QString libName )
{
    QString name( "" );
    QString path = QPEApplication::qpeDir() + "plugins/nminputmethod";
    InputMethodInterface *iface = 0;

    if ( !libName.isEmpty() )
        name = libName;

    if ( name.isEmpty() ) {
        QStringList list = inputModeLibary();
        QStringList::Iterator it;
        for ( it = list.begin(); it != list.end(); ++it ) {
            if ( (*it).find( "-mode", 0, TRUE ) != -1 ) {
                printf( "------ %s: %s , line %d\n", __FUNCTION__, (*it).ascii(), __LINE__ );
                iface = 0;
                QLibrary *lib = new QLibrary( path + "/" + *it );
                QString fullpath = path + "/" + *it;
                printf( "----fullpath=%s result=0x%8x\n", fullpath.ascii(),
                        lib->queryInterface( IID_InputMethod, (QUnknownInterface**)&iface ) );
                if ( lib->queryInterface( IID_InputMethod, (QUnknownInterface**)&iface ) == QS_OK ) {
                    InputMethod input;
                    input.library = lib;
                    input.libName = *it;
                    input.interface = iface;
                    input.widget = iface->inputMethod( 0, WStyle_Customize | WStyle_StaysOnTop
                                                          | WGroupLeader | WStyle_Tool );
                    inputModeList.append( input );
                } else {
                    delete lib;
                }
            }
        }
    } else {
        // a library named by the caller
        printf( "------ %s: line %d \n", __FUNCTION__, __LINE__ );
        QLibrary *lib = new QLibrary( path + "/" + libName );
        if ( lib->queryInterface( IID_InputMethod, (QUnknownInterface**)&iface ) == QS_OK ) {
            printf( "------ %s: %s \n", __FUNCTION__, libName.ascii() );
            InputMethod input;
            input.library = lib;
            input.libName = libName;
            input.interface = iface;
            input.widget = iface->inputMethod( 0, WStyle_Customize | WStyle_StaysOnTop
                                                  | WGroupLeader | WStyle_Tool );
            inputModeList.append( input );
        } else {
            delete lib;
        }
    }

    if ( inputModeList.count() )
        curInputMode = &inputModeList.first();
}

void imeInputModeManager::loadInputMode()
{
    loadInputMode( "" );
}
