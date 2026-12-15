/*
 * NMSearchResult -- the search-result window (rmanager). PARTIAL: only the members that the
 * NMResultItem and NMFileSearch code calls are declared here; the full class is
 * reconstructed in a later batch.
 */
#ifndef NMSEARCHRESULT_H
#define NMSEARCHRESULT_H

#include <qstring.h>
#include "nmqdialog.h"
#include "nmtreattype.h"

class NMSearchResult : public NMQDialog
{
    Q_OBJECT

public:
    NMSearchResult( QWidget * parent = 0, const char * name = 0, bool modal = FALSE, WFlags f = 0 );
    ~NMSearchResult();

    void showTip( const QString & tip );
    void hideTip();
    void insertItem( QString & name );
    void selectedFirstItem();

signals:
    void clickDirItem( QString );
    void fileChanged( E_TreatType, QString );
};

#endif /* NMSEARCHRESULT_H */
