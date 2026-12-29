// The error book and the favourites: files of fixed records.
#include <iostream>
#include <qfileinfo.h>
#include <qfile.h>
#include <qobject.h>
#include <qtextcodec.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSErrorFile.h"
#include "NSSPublic.h"
#include "NSSDriver.h"
#include "NSSErrorBookWindget.h"

#define HEADER_LEN   0x40
#define ITEM_LEN     sizeof( ErrorSubjectItem )
#define PREV_OFFSET  1
#define NEXT_OFFSET  ( sizeof( ErrorSubjectItem ) - sizeof( int ) )

enum { FileOk, FileNoCreate, FileNotOpen, ItemExists, ItemNotFound };

static inline QList<errorTypeList> createChangedList()
{
    QList<errorTypeList> list;
    list.setAutoDelete( true );
    return list;
}

QList<errorTypeList> NSSErrorFile::ChangedList = createChangedList();

NSSErrorFile::NSSErrorFile()
{
    m_fp = 0;
    m_changed = false;
    initData();
}

NSSErrorFile::~NSSErrorFile()
{
    closefile();
}

void NSSErrorFile::initData()
{
    m_count = 0;
    m_first = -1;
    m_length = HEADER_LEN;
    m_last = -1;
}

bool NSSErrorFile::open( const QString &name, FILETYPE type )
{
    if ( name == m_name && type == m_type ) {
        if ( m_fp )
            return true;
    } else if ( m_fp ) {
        closefile();
        initData();
    }
    m_name = name;
    m_type = type;
    QTextCodec *codec = QTextCodec::codecForName( "GBK" );
    CREATEDIR( codec->fromUnicode( QFileInfo( QObject::tr( name.latin1() ) ).dirPath( TRUE ) ) );

    FILE *fp = fopen( NOAH_PATH_C( name.latin1() ), "rb+" );
    if ( !fp ) {
        NSSLOG( 0x93, ( "open file %s failed \n", name.latin1() ) );
#ifdef NOAH_HOST_ROOTFS
        if ( QFile::exists( QObject::tr( name.latin1() ) ) )
            nssKeepBad( name );
#else
        remove( name.latin1() );
#endif
        fp = fopen( NOAH_PATH_C( name.latin1() ), "wb+" );
        if ( !fp ) {
            perror( "create file " );
            NSSLOG( 0x9d, ( "create file %s failed \n", name.latin1() ) );
            return false;
        }
        setvbuf( fp, m_buffer, _IOFBF, sizeof( m_buffer ) );
        writeFileHeader( type, fp );
        m_fp = fp;
        return true;
    }
    setvbuf( fp, m_buffer, _IOFBF, sizeof( m_buffer ) );
    fseek( fp, 0, SEEK_END );
    int length = ftell( fp );
    fseek( fp, 0, SEEK_SET );
    char logo[16] = "";
    memset( logo, 0, sizeof( logo ) );
    fread( logo, 1, 15, fp );
    if ( type == ERRORBOOK ) {
        if ( strcmp( logo, "ERRORBOOK" ) != 0 ) {
            fclose( fp );
            NSSLOG( 0xb0, ( "create file %s failed  : Logo error \n", name.latin1() ) );
#ifdef NOAH_HOST_ROOTFS     // host: else the book stays unusable
            nssKeepBad( name );
            return open( name, type );
#endif
            return false;
        }
    } else if ( type == FAVORITES ) {
        if ( strcmp( logo, "FAVORITES" ) != 0 ) {
            fclose( fp );
            NSSLOG( 0xb8, ( "create file %s failed : Logo error  \n", name.latin1() ) );
#ifdef NOAH_HOST_ROOTFS
            nssKeepBad( name );
            return open( name, type );
#endif
            return false;
        }
    }
    fread( &m_length, 1, 4, fp );
    if ( length != m_length ) {
        fclose( fp );
        NSSLOG( 0xc1, ( "create file %s failed : filelen error \n", name.latin1() ) );
#ifdef NOAH_HOST_ROOTFS
        initData();
        nssKeepBad( name );
        return open( name, type );
#endif
        return false;
    }
    fseek( fp, 4, SEEK_CUR );
    fread( &m_count, 1, 4, fp );
    fread( &m_first, 1, 4, fp );
    fread( &m_last, 1, 4, fp );
    m_fp = fp;
    return true;
}

// RE: not called.
int NSSErrorFile::reset()
{
    ChangedList.clear();
    if ( !m_fp )
        return FileNotOpen;
    initData();
    closefile();
    remove( NOAH_PATH_C( m_name.latin1() ) );
    m_fp = fopen( NOAH_PATH_C( m_name.latin1() ), "wb+" );
    if ( !m_fp ) {
        perror( "create file " );
        return FileNoCreate;
    }
    writeFileHeader( m_type, m_fp );
    return FileOk;
}

void NSSErrorFile::closefile()
{
    if ( !m_fp )
        return;
    fseek( m_fp, 0, SEEK_END );
    int length = ftell( m_fp );
    if ( length != m_length ) {
        NSSLOG( 0x2b4, ( "error file's length is error;ok=%d now=%d ", m_length, length ) );
        m_changed = true;
        m_length = length;
    }
    if ( m_changed ) {
        fseek( m_fp, 15, SEEK_SET );
        fwrite( &m_length, 1, 4, m_fp );
        fseek( m_fp, 23, SEEK_SET );
        fwrite( &m_count, 1, 4, m_fp );
        fwrite( &m_first, 1, 4, m_fp );
        fwrite( &m_last, 1, 4, m_fp );
        fflush( m_fp );
    }
    fclose( m_fp );
    m_fp = 0;
}

void NSSErrorFile::writeFileHeader( FILETYPE type, FILE *fp )
{
    if ( !fp )
        return;
    char logo[16] = "";
    int n = HEADER_LEN;
    memset( logo, 0, sizeof( logo ) );
    if ( type == ERRORBOOK )
        strcpy( logo, "ERRORBOOK" );
    else if ( type == FAVORITES )
        strcpy( logo, "FAVORITES" );
    fwrite( logo, 1, 15, fp );
    fwrite( &n, 1, 4, fp );
    n = 0;
    fwrite( &n, 1, 4, fp );
    fwrite( &m_count, 1, 4, fp );
    fwrite( &m_first, 1, 4, fp );
    fwrite( &m_last, 1, 4, fp );
    int rest = HEADER_LEN - ftell( fp );
    unsigned char fill = 0xff;
    for ( int i = 0; i < rest; i++ )
        fwrite( &fill, 1, 1, fp );
}

bool NSSErrorFile::compareItem( ErrorSubject a, ErrorSubject b )
{
    if ( a.subjectId == b.subjectId )
        return memcmp( a.path, b.path, sizeof( a.path ) ) == 0;
    return false;
}

errorTypeList *NSSErrorFile::CreateerrorTypeList( const QString &name, int type )
{
    for ( unsigned int i = 0; i < ChangedList.count(); i++ ) {
        errorTypeList *list = ChangedList.at( i );
        if ( list->name == name && list->type == type )
            return list;
    }
    errorTypeList *list = new errorTypeList( name, type );
    ChangedList.append( list );
    return list;
}

errorSubject_WT *NSSErrorFile::existInCache( ErrorSubject *item )
{
    errorTypeList *list = CreateerrorTypeList( m_name, m_type );
    for ( unsigned int i = 0; i < list->list.count(); i++ )
        if ( compareItem( *item, *(ErrorSubject *)list->list.at( i ) ) )
            return list->list.at( i );
    return 0;
}

// The item is filled up from the file when it is there.
bool NSSErrorFile::existItem( ErrorSubject &item, bool cache )
{
    if ( cache ) {
        errorSubject_WT *p = existInCache( &item );
        if ( p )
            return p->state != (char)errorSubject_WT::Del;
    }
    fseek( m_fp, HEADER_LEN, SEEK_SET );
    while ( true ) {
        if ( ftell( m_fp ) >= m_length )
            break;
        ErrorSubjectItem rec;
        fread( &rec, 1, ITEM_LEN, m_fp );
        if ( rec.valid == 1 && compareItem( item, rec.subject ) ) {
            item = rec.subject;
            if ( cache ) {
                errorTypeList *list = CreateerrorTypeList( m_name, m_type );
                errorSubject_WT *p = new errorSubject_WT;
                *(ErrorSubject *)p = item;
                p->state = errorSubject_WT::Exist;
                list->list.append( p );
            }
            return true;
        }
    }
    return false;
}

int NSSErrorFile::modifyItem( ErrorSubject item, bool now )
{
    if ( !m_fp )
        return FileNotOpen;
    if ( !now ) {
        ErrorSubject old( item );
        if ( !existItem( old, true ) )
            return ItemNotFound;
        errorSubject_WT *p = existInCache( &item );
        if ( !p ) {
            errorTypeList *list = CreateerrorTypeList( m_name, m_type );
            p = new errorSubject_WT;
            *(ErrorSubject *)p = item;
            p->state = errorSubject_WT::Modify;
            list->list.append( p );
        } else {
            *(ErrorSubject *)p = item;
            p->state = errorSubject_WT::Modify;
        }
        return FileOk;
    }
    fseek( m_fp, HEADER_LEN, SEEK_SET );
    while ( true ) {
        if ( ftell( m_fp ) > m_length - (int)ITEM_LEN )
            break;
        ErrorSubjectItem rec;
        fread( &rec, 1, ITEM_LEN, m_fp );
        if ( rec.valid == 1 && compareItem( item, rec.subject ) ) {
            fseek( m_fp, 5 - (int)ITEM_LEN, SEEK_CUR );
            fwrite( &item, 1, sizeof( item ), m_fp );
            return FileOk;
        }
    }
    return ItemNotFound;
}

void NSSErrorFile::writeItem( ErrorSubject item, int pos )
{
    int old = ftell( m_fp );
    ErrorSubjectItem rec;
    memcpy( &rec.subject, &item, sizeof( item ) );
    rec.prev = m_last;
    rec.next = -1;
    rec.valid = 1;
    // Vendor bug: with an empty list (m_last is -1) this writes over byte 0xde of the file.
#ifdef NOAH_HOST_PORT
    if ( m_last != -1 )
#endif
    fseek( m_fp, m_last + HEADER_LEN + NEXT_OFFSET, SEEK_SET );
#ifdef NOAH_HOST_PORT
    const bool first = m_last == -1;
#endif
    m_last = pos - HEADER_LEN;
#ifdef NOAH_HOST_PORT
    if ( !first )
#endif
    fwrite( &m_last, 1, 4, m_fp );
    if ( m_count == 0 )
        m_first = pos - HEADER_LEN;
    m_last = pos - HEADER_LEN;
    fseek( m_fp, pos, SEEK_SET );
    fwrite( &rec, 1, ITEM_LEN, m_fp );
    fseek( m_fp, old, SEEK_SET );
    m_changed = true;
}

int NSSErrorFile::AddItem( ErrorSubject item, bool now )
{
    if ( !m_fp )
        return FileNotOpen;
    if ( !now ) {
        if ( existItem( item, true ) )
            return ItemExists;
        errorSubject_WT *p = existInCache( &item );
        if ( !p ) {
            errorTypeList *list = CreateerrorTypeList( m_name, m_type );
            p = new errorSubject_WT;
            *(ErrorSubject *)p = item;
            p->state = errorSubject_WT::Add;
            list->list.append( p );
        } else
            p->state = errorSubject_WT::Add;
        return FileOk;
    }
    int pos;
    fseek( m_fp, HEADER_LEN, SEEK_SET );
    while ( ftell( m_fp ) < m_length ) {
        unsigned char valid = 0;
        fread( &valid, 1, 1, m_fp );
        if ( valid == 0 ) {
            pos = ftell( m_fp ) - 1;
            writeItem( item, pos );
            m_count++;
            return FileOk;
        }
        fseek( m_fp, ITEM_LEN - 1, SEEK_CUR );
    }
    fseek( m_fp, 0, SEEK_END );
    pos = m_length;
    writeItem( item, pos );
    m_length += ITEM_LEN;
    m_count++;
    m_changed = true;
    return FileOk;
}

QList<ErrorSubject> NSSErrorFile::getErrorSubjects( int start, int n )
{
    QList<ErrorSubject> list;
    if ( start < 0 )
        start = 0;
    if ( n <= 0 )
        n = m_count;
    if ( start + n > m_count )
        n = m_count - start;
    if ( n <= 0 )
        return list;
    int pos = m_first;
    if ( pos < 0 )
        return list;
    ErrorSubjectItem rec;
    if ( pos + ITEM_LEN + HEADER_LEN > (unsigned int)m_length || fseek( m_fp, pos + HEADER_LEN, SEEK_SET ) != 0 )
        return list;
    int i;
    for ( i = 0; i < start; i++ ) {
        if ( fread( &rec, 1, ITEM_LEN, m_fp ) != ITEM_LEN )
            return list;
        pos = rec.next;
        if ( pos + ITEM_LEN + HEADER_LEN > (unsigned int)m_length || fseek( m_fp, pos + HEADER_LEN, SEEK_SET ) != 0 )
            return list;
    }
    for ( i = 0; i < n; i++ ) {
        if ( pos + ITEM_LEN + HEADER_LEN > (unsigned int)m_length )
            return list;
        if ( fseek( m_fp, pos + HEADER_LEN, SEEK_SET ) != 0 )
            return list;
        if ( fread( &rec, 1, ITEM_LEN, m_fp ) != ITEM_LEN )
            return list;
        if ( rec.valid == 1 ) {
            ErrorSubject *p = new ErrorSubject;
            *p = rec.subject;
            list.append( p );
            pos = rec.next;
        }
    }
    return list;
}

// The conquered questions of each subject (n: nine counters).
int NSSErrorFile::getOvercomeCount( unsigned int *n )
{
    memset( n, 0, 9 * sizeof( unsigned int ) );
    if ( !m_fp )
        return 0;
    fseek( m_fp, HEADER_LEN, SEEK_SET );
    while ( ftell( m_fp ) <= m_length - (int)ITEM_LEN ) {
        ErrorSubjectItem rec;
        fread( &rec, 1, ITEM_LEN, m_fp );
        if ( rec.valid == 1 && NSSErrorBookWindget::getRecommend( &rec.subject ) == 1 ) {
            NSSDriver driver( rec.subject.fileName );
            if ( driver.isOpen() )
                n[driver.subject() - 1]++;
        }
    }
    return 1;
}

int NSSErrorFile::DelItem( ErrorSubject item, bool now )
{
    if ( !m_fp )
        return FileNotOpen;
    if ( !now ) {
        if ( !existItem( item, true ) )
            return ItemNotFound;
        errorSubject_WT *p = existInCache( &item );
        if ( !p ) {
            errorTypeList *list = CreateerrorTypeList( m_name, m_type );
            p = new errorSubject_WT;
            *(ErrorSubject *)p = item;
            p->state = errorSubject_WT::Del;
            list->list.append( p );
        } else
            p->state = errorSubject_WT::Del;
        return FileOk;
    }
    int pos = m_first;
    if ( pos < 0 )
        return ItemNotFound;
    ErrorSubjectItem rec;
    do {
        fseek( m_fp, pos + HEADER_LEN, SEEK_SET );
        if ( ftell( m_fp ) >= m_length )
            break;
        if ( fread( &rec, 1, ITEM_LEN, m_fp ) != ITEM_LEN )
            break;
        if ( rec.valid == 1 && compareItem( item, rec.subject ) ) {
            fseek( m_fp, -(int)ITEM_LEN, SEEK_CUR );
            rec.valid = 0;
            fwrite( &rec.valid, 1, 1, m_fp );
            if ( rec.next != -1 ) {
                fseek( m_fp, rec.next + HEADER_LEN + PREV_OFFSET, SEEK_SET );
                fwrite( &rec.prev, 1, 4, m_fp );
            }
            if ( rec.prev != -1 ) {
                fseek( m_fp, rec.prev + HEADER_LEN + NEXT_OFFSET, SEEK_SET );
                fwrite( &rec.next, 1, 4, m_fp );
            }
            if ( rec.prev == -1 )
                m_first = rec.next;
            if ( rec.next == -1 )
                m_last = rec.prev;
            m_changed = true;
            m_count--;
            return FileOk;
        }
        pos = rec.next;
    } while ( pos != -1 );
    return ItemNotFound;
}

void NSSErrorFile::changeItem( errorSubject_WT *item )
{
    if ( item->state == (char)errorSubject_WT::Del )
        DelItem( *(ErrorSubject *)item, true );
    else if ( item->state == (char)errorSubject_WT::Modify )
        modifyItem( *(ErrorSubject *)item, true );
    else if ( item->state == (char)errorSubject_WT::Add )
        AddItem( *(ErrorSubject *)item, true );
}

// Called at the end of the program: the changes go into the files.
void NSSErrorFile::saveErrorList()
{
    for ( unsigned int i = 0; i < ChangedList.count(); i++ ) {
        errorTypeList *list = ChangedList.at( i );
        NSSErrorFile file;
        if ( file.open( list->name, list->type ) ) {
            for ( unsigned int j = 0; j < list->list.count(); j++ )
                file.changeItem( list->list.at( j ) );
        }
    }
    ChangedList.clear();
}
