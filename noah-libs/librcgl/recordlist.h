// The list of entries.
#ifndef RECORDLIST_H
#define RECORDLIST_H

#include <qdatetime.h>
#include <qlistview.h>
#include "mydate.h"

class RecordList : public QListView
{
    Q_OBJECT
public:
    RecordList( QWidget *parent = 0, char *name = 0 );
    ~RecordList();
    void setDBName( const char *name );
    QString currentDBName();
    // The entries with column = value; column 0: all
    void listRecord( const char *column, long value );
    int listSomeDayRecord( MyDate date );
    void deleteOneRecord( QListViewItem *item );

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent *e );
#endif
    void keyPressEvent( QKeyEvent *e );

private slots:
    void clickedSlot( QListViewItem *item );

private:
    int SelectFromDB( char *sql );
    void setRecordTitle( char **row );
    QString determineTypeName( long type, QDate &date );

    QString m_dbName;
    int m_unused;       // ?
};

#endif
