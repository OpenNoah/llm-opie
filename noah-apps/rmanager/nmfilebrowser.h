/*
 * NMFileBrowser -- the file manager dialog (rmanager). PARTIAL: only the members that the
 * NMFileItem code calls are declared here; the full class is reconstructed in a later batch.
 */
#ifndef NMFILEBROWSER_H
#define NMFILEBROWSER_H

#include <qstring.h>
#include "nmqdialog.h"

class NMFileBrowser : public NMQDialog
{
    Q_OBJECT

public:
    NMFileBrowser( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMFileBrowser();

    void showTip( const QString & tip );
    void hideTip();
};

#endif /* NMFILEBROWSER_H */
