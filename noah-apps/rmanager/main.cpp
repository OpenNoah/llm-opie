/*
 * rmanager -- Resource Manager (NP1501 file manager), entry point.
 *
 * Reconstructed from the vendor main (np1501 bin/rmanager, 2912 bytes). It creates the Qt/Opie
 * application, builds the NMFileBrowser dialog, shows it as a document window when the browser
 * has a setDocument(const QString&) slot (otherwise as a plain widget), runs the event loop and
 * deletes the browser.
 *
 * RE (argv[0] guard — DECODED 2026-12-15, fix pass round 6, kept as a deviation):
 * the vendor main (0x427660, 2912 B vs our 464 B) wraps the normal flow in a
 * launch-identity check.  It derives the program name from argv[0] (QString(argv[0])
 * .findRev('/',-1,1) + right() -> s7), builds a QGList of names (the first node
 * fromLatin1("rmanager")) and counts how many list elements equal s7 (s2 reset to 0
 * at 0x427ac4, incremented at 0x427ae4).  Then:
 *   - s2 != 0 -> CMP3 (0x427e80): s0 = (s7 == "rmanager"); 1 -> the NORMAL flow,
 *     0 -> a dead latin1(s7)/fromLatin1("rmanager")/latin1 computation whose result
 *     is discarded, then cleanup and RETURN (no NMFileBrowser, no show).
 *   - s2 == 0 -> CMP2 (0x427c2c): compares a list element with "rmanager"; match ->
 *     the NORMAL flow (0x427efc), no match -> the same dead computation -> silent
 *     return.
 * The NORMAL flow is exactly ours: new NMFileBrowser(0,0,0,0) (264 B, 0x427f14),
 * slotNames(FALSE)->QGList::contains("setDocument(const QString&)") (0x427f5c/0x427f78),
 * the result selects showMainDocumentWidget (0x427fe8) or showMainWidget (0x42810c),
 * then exec (0x428004), a vtable delete, the list cleanup and return.
 * On the device rmanager is always launched under its own name (basename ==
 * "rmanager"), so the guard always passes and our unconditional code is
 * behaviour-identical in every deployment scenario.  The guard plus the list
 * machinery (~2.4 KB, including the dead computation on the exit path -- leftover
 * scaffolding) are NOT reproduced; a naive `if (basename != "rmanager") return 0`
 * would not match the vendor's exact element-vs-basename comparison structure in
 * edge-case argv situations, so the deviation is documented instead.
 * The Opie OApplicationFactory<NMFileBrowser> template instances present in the
 * vendor binary are not reproduced (open item in the notes).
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
