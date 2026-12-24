// The entries of one day.
#ifndef FINDRESULT_H
#define FINDRESULT_H

#include <nmqdialog.h>
#include "mydate.h"

class QListViewItem;
class QVBoxLayout;
class RecordList;

class FindResult : public NMQDialog
{
    Q_OBJECT
public:
    FindResult( QWidget *parent = 0, char *name = 0 );
    ~FindResult();
    void setDBName( const char *name );
    // Number of entries
    int listSomeDayRecord( MyDate date );
    // Shows the entries of a day, for other programs.
    static void showOneDayTravel( QWidget *parent, QDate date );

private slots:
    void toPreviewRecord( QListViewItem *item );

private:
    bool createChildWindow( unsigned int id, bool edit, QString caption );
    void setRecordTitle( char **row );

    RecordList *m_list;
    QVBoxLayout *m_layout;
};

#endif
