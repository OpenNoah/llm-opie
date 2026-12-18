/*
 * rmanager -- Resource Manager (NP1501 file manager), entry point.
 *
 * The vendor main (0x427660, 2912 B) is Opie's OPIE_EXPORT_APP expansion
 * (include/opie2/oapplicationfactory.h) for OApplicationFactory<NMFileBrowser>
 * (identified 2026-12-18; the 2026-12-15 decode had described it as a hand-made
 * "argv[0] guard" and kept a 464-byte simplified main):
 *   - the program name is argv[0] after the last '/' (fromLatin1, findRev,
 *     right);
 *   - the factory's applications() list is { NMFileBrowser::appName() } =
 *     { "rmanager" };
 *   - createMainWindow(name) is called with the program name when the list
 *     contains it, otherwise with list[0]; it builds an NMFileBrowser(0,0,0,0)
 *     only when the name equals "rmanager" (always true for list[0]);
 *   - its mismatch branch evaluates appName.latin1() and
 *     Product::appName().latin1() for odebug statements that compile to
 *     nothing (OPIE_NO_DEBUG);
 *   - the window is shown with showMainDocumentWidget when it has a
 *     setDocument(const QString&) slot, otherwise with showMainWidget; then
 *     exec, delete and return.
 * The factory's virtual members (queryInterface, createMainWindow,
 * applications, addRef, release) are exported by the vendor too.
 */
#define OPIE_NO_DEBUG
#include <opie2/oapplicationfactory.h>

#include "nmfilebrowser.h"

OPIE_EXPORT_APP( Opie::Core::OApplicationFactory<NMFileBrowser> )
