#ifndef NSSERRORFILE_H
#define NSSERRORFILE_H

#include <stdio.h>
#include <string.h>
#include <qdatetime.h>
#include <qlist.h>
#include <qstring.h>

#define NSS_ERRORBOOK_DIR    "/Settings/nss"
#define NSS_ERRORBOOK_FILE   "/errorbook.dat"
#define NSS_FAVORITES_FILE   "/favoritesbook.dat"

// One question in the error book or in the favourites, as it is in the file.
#pragma pack( push, 1 )
struct ErrorSubject
{
    ErrorSubject()
    {
        memset( path, -1, sizeof( path ) );
        memset( fileName, 0, sizeof( fileName ) );
        typeId = 0;
        right = 0;
        wrong = 0;
        QDate date = QDate::currentDate();
        year = date.year();
        month = date.month();
        day = date.day();
    }

    ErrorSubject &operator=( const ErrorSubject &o )
    {
        strcpy( fileName, o.fileName );
        memcpy( path, o.path, sizeof( path ) );
        subjectId = o.subjectId;
        typeId = o.typeId;
        right = o.right;
        wrong = o.wrong;
        year = o.year;
        month = o.month;
        day = o.day;
        return *this;
    }

    char          fileName[129];     // package (*.nssx)
    int           subjectId;
    int           typeId;
    signed char   path[10];          // place of the question in the package's directories
    unsigned char right : 4;
    unsigned char wrong : 4;
    int           year;
    char          month;
    char          day;
};

// The same with what has to be done to it in the file.
struct errorSubject_WT : public ErrorSubject
{
    enum { Del, Modify, Add, Exist };

    char state;
};

// The record of the file: a list through the offsets of the neighbours.
struct ErrorSubjectItem
{
    ErrorSubjectItem()
    {
        memset( this, -1, sizeof( ErrorSubjectItem ) );
        valid = 0;
    }

    unsigned char valid;
    int          prev;
    ErrorSubject subject;
    int          next;
};
#pragma pack( pop )

class errorTypeList;

class NSSErrorFile
{
public:
    enum FILETYPE { ERRORBOOK, FAVORITES };

    NSSErrorFile();
    ~NSSErrorFile();

    bool open( const QString &name, FILETYPE type );
    int reset();
    void closefile();

    int AddItem( ErrorSubject item, bool now = false );
    int DelItem( ErrorSubject item, bool now = false );
    int modifyItem( ErrorSubject item, bool now = false );
    bool existItem( ErrorSubject &item, bool cache = false );
    QList<ErrorSubject> getErrorSubjects( int start, int n );
    int getOvercomeCount( unsigned int *n );
    static void saveErrorList();

    int count() const { return m_count; }

private:
    void initData();
    static errorTypeList *CreateerrorTypeList( const QString &name, int type );
    errorSubject_WT *existInCache( ErrorSubject *item );
    bool compareItem( ErrorSubject a, ErrorSubject b );
    void writeFileHeader( FILETYPE type, FILE *fp );
    void writeItem( ErrorSubject item, int pos );
    void changeItem( errorSubject_WT *item );

    static QList<errorTypeList> ChangedList;

    int     m_count;
    int     m_first;                 // offsets behind the header, -1: none
    int     m_last;
    int     m_length;                // of the file
    FILE   *m_fp;
    FILETYPE m_type;
    QString m_name;
    bool    m_changed;
    char    m_buffer[0x80000];
};

// The changes of one file that are not written yet.
class errorTypeList
{
public:
    errorTypeList( const QString &n, int t ) { list.setAutoDelete( true ); name = n; type = (NSSErrorFile::FILETYPE)t; }

    QString                name;
    NSSErrorFile::FILETYPE type;
    QList<errorSubject_WT> list;
};

#endif
