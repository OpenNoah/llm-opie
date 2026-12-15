/*
 * NMResultView -- the list of search results (rmanager). PARTIAL: only the members that
 * NMSearchResult calls are declared here; the full class is reconstructed in a later batch.
 * Base QListView. Constructor: (dir, parent, name, hidden, symlinks, thumbnails).
 */
#ifndef NMRESULTVIEW_H
#define NMRESULTVIEW_H

#include <qlistview.h>
#include <qstring.h>
#include "nmtreattype.h"

class NMResultView : public QListView
{
    Q_OBJECT

public:
    NMResultView( const QString & dir, QWidget * parent = 0, const char * name = 0,
                  bool hidden = FALSE, bool symlinks = FALSE, bool thumbnails = FALSE );
    ~NMResultView();

    void setDir( const QString & dir );
    void setMenuKeepsOpen( bool keepOpen );
    void cut();
    void copy();
    void del();
    void run();

signals:
    void fileChanged( E_TreatType, QString );
    void clickDirItem( QString );
    void endDeleting();
};

#endif /* NMRESULTVIEW_H */
