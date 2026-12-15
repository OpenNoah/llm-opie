/*
 * rmanager -- Resource Manager (NP1501 file manager), entry point.
 *
 * Reconstructed from the vendor main (np1501 bin/rmanager, 2912 bytes). It creates the Qt/Opie
 * application, builds the NMFileBrowser dialog, shows it as a document window when the browser
 * has a setDocument(const QString&) slot (otherwise as a plain widget), runs the event loop and
 * deletes the browser.
 *
 * RE: the vendor also derives a program name from argv[0] and keeps a QStringList of arguments
 * (debug path only); not reproduced. The Opie OApplicationFactory<NMFileBrowser> template
 * instances present in the vendor binary are not reproduced (open item in the notes).
 */
#include <qpe/qpeapplication.h>
#include <qstrlist.h>
#include <qmetaobject.h>

#include "nmfilebrowser.h"

int main( int argc, char ** argv )
{
    QPEApplication app( argc, argv, QApplication::GuiClient );

    NMFileBrowser * browser = new NMFileBrowser( 0, 0, 0, 0 );
    QStrList slotList = browser->metaObject()->slotNames( FALSE );
    bool docMode = slotList.contains( "setDocument(const QString&)" );
    if ( docMode )
        app.showMainDocumentWidget( browser, FALSE );
    else
        app.showMainWidget( browser, FALSE );

    int result = app.exec();
    delete browser;
    return result;
}
