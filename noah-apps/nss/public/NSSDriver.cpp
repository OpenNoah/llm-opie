// Reader of the packages with the texts, questions, words and films of a school book.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <qapplication.h>
#include <qcstring.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <bookdecode.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSDriver.h"
#include "NSSPublic.h"

#define NSS_TMP_DIR   "/tmp/nss"
#define NSS_WORD_DIR  "/word/"

#define DECODE_KEY    1
#define MAX_ADDR      0xffffffe

int NSSDriver::iDirDepth = 0;

int NewExtract1Char( char *src, char *tab, NSSDriver *driver )
{
    int bit = driver->m_extract.bit;
    char len = 1;
    char *p = tab;
    int code = ( src[bit >> 3] >> ( 7 - ( bit & 7 ) ) ) & 1;
    int min = p[0] + ( p[1] << 8 ) + ( p[2] << 16 ) + ( p[3] << 24 );
    bit++;
    while ( code < min ) {
        int off = bit & 7;
        code = code * 2 + ( ( src[bit >> 3] >> ( 7 - off ) ) & 1 );
        min = p[6] + ( p[7] << 8 ) + ( p[8] << 16 ) + ( p[9] << 24 );
        len++;
        bit++;
        p += 6;
    }
    driver->m_extract.newBit = driver->m_extract.bit + len;
    return tab[code + *(short *)( p + 4 ) - min];
}

void Extract1byte( char *src, char *tab, NSSDriver *driver )
{
    driver->m_extract.ch = NewExtract1Char( driver->m_extract.bytePos + src, tab, driver );
    int bit = driver->m_extract.newBit % 8;
    char len = driver->m_extract.newBit / 8;
    driver->m_extract.bytePos += len;
    driver->m_extract.bit = bit;
    driver->m_extract.bitPos = driver->m_extract.bit - 16 + driver->m_extract.bytePos * 8;
}

int convertCharToInt( char *buf, int size )
{
    unsigned char *p = (unsigned char *)buf;
    int value = p[0];
    if ( size > 1 )
        value += p[1] << 8;
    if ( size > 2 )
        value += p[2] << 16;
    if ( size > 3 )
        value += p[3] << 24;
    return value;
}

int ClearExtractStruct( NSSDriver *driver )
{
    driver->m_extract.bitPos = 0;
    driver->m_extract.bit = 0;
    driver->m_extract.newBit = 0;
    driver->m_extract.bytePos = 0;
    driver->m_extract.ch = 0;
    return 0;
}

QString ExtractByteString( char stop, char *src, int size, bool clear, char *eng, char *chn, NSSDriver *driver )
{
    QString str = "";
    char *buf = (char *)malloc( size );
    for ( int i = 0; i < size; i++ )
        buf[i] = src[i];
    if ( clear )
        ClearExtractStruct( driver );
    bool english = true;
    while ( driver->m_extract.bytePos <= size + 2 ) {
        if ( english )
            Extract1byte( buf, eng, driver );
        else
            Extract1byte( buf, chn, driver );
        if ( driver->m_extract.ch == 2 )
            english = !english;
        else {
            if ( driver->m_extract.ch == stop )
                break;
            str += driver->m_extract.ch;
        }
    }
    free( buf );
    return str;
}

// ---- NSSContentDir

void NSSContentDir::loadContentDir( int addr )
{
    init();
    if ( !m_pFile->at( addr * 3 + m_iTab ) ) {
        m_bOk = false;
        return;
    }
    char *buf = new char[3];
    if ( m_pFile->readBlock( buf, 3 ) != 3 ) {
        if ( buf )
            delete[] buf;
        return;
    }
    int pos = convertCharToInt( buf, 3 );
    if ( buf )
        delete[] buf;
    if ( !m_pFile->at( pos + m_iBase ) ) {
        m_bOk = false;
        return;
    }
    loadLibDetailDir();
    m_bOk = true;
}

void NSSContentDir::loadLibDetailDir()
{
    switch ( m_iSign ) {
    case 0x40:
    case 0x42:
    case 0x43:
    case 0x60: {
        char *buf = new char[2];
        if ( m_pFile->readBlock( buf, 2 ) != 2 ) {
            m_bOk = false;
            if ( buf )
                delete[] buf;
            break;
        }
        int size = convertCharToInt( buf, 2 );
        if ( buf )
            delete[] buf;
        buf = new char[size];
        if ( m_pFile->readBlock( buf, size ) != size )
            m_bOk = false;
        else
            m_strKnow = ExtractByteString( 10, buf, size, true, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
        if ( buf )
            delete[] buf;
        break;
    }
    case 0x64:
    case 0x70: {
        char *buf = new char[4];
        if ( m_pFile->readBlock( buf, 2 ) == 2 ) {
            m_iTestCount = convertCharToInt( buf, 2 );
            m_testAddr.clear();
            for ( int i = 0; i < m_iTestCount; i++ ) {
                if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
                    printf( "---------loadLibDetailDir: read error 17----\n" );
                    m_bOk = false;
                    break;
                }
                m_testAddr.push_back( convertCharToInt( buf, 4 ) );
            }
        }
        else {
            m_bOk = false;
        }
        if ( buf )
            delete[] buf;
        break;
    }
    case 0x44: {
        char *buf = new char[4];
        if ( m_pFile->readBlock( buf, 4 ) == 4 ) {
            m_iStart = convertCharToInt( buf, 4 );
            if ( m_pFile->readBlock( buf, 4 ) == 4 )
                m_iWordNumber = convertCharToInt( buf, 4 );
            else
                m_bOk = false;
        }
        else
            m_bOk = false;
        if ( buf )
            delete[] buf;
        break;
    }
    case 0x41:
    case 0x61:
    case 0x80: {
        char *buf = new char[4];
        if ( m_pFile->readBlock( buf, 2 ) == 2 ) {
            m_iCourseCount = convertCharToInt( buf, 2 );
            m_courseAddr.clear();
            for ( int i = 0; i < m_iCourseCount; i++ ) {
                if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
                    printf( "---------loadLibDetailDir: read course error 17----\n" );
                    m_bOk = false;
                    break;
                }
                m_courseAddr.push_back( convertCharToInt( buf, 4 ) );
            }
        }
        else {
            printf( "---------NSSContentDir: read error----\n" );
            m_bOk = false;
        }
        if ( buf )
            delete[] buf;
        break;
    }
    case 0x45: {
        char *buf = new char[4];
        if ( m_pFile->readBlock( buf, 2 ) == 2 ) {
            m_iMp3Count = convertCharToInt( buf, 2 );
            m_mp3Addr.clear();
            m_lrcAddr.clear();
            for ( int i = 0; i < m_iMp3Count; i++ ) {
                if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
                    printf( "---------loadLibDetailDir: read error----\n" );
                    m_bOk = false;
                    break;
                }
                m_mp3Addr.push_back( convertCharToInt( buf, 4 ) );
                if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
                    printf( "---------loadLibDetailDir: read error 7----\n" );
                    m_bOk = false;
                    break;
                }
                m_lrcAddr.push_back( convertCharToInt( buf, 4 ) );
            }
        }
        else {
            printf( "---------loadLibDetailDir: read error----\n" );
            m_bOk = false;
        }
        if ( buf )
            delete[] buf;
        break;
    }
    }
}

QString NSSContentDir::getKnowContent( const QString &dir, bool raw )
{
    if ( !raw )
        return dealFileAndHtml( m_pDriver, m_strKnow, dir, true );
    return m_strKnow;
}

NSSContentDir::NSSContentDir( NSSDriver *driver, QFile *file, int tab, int base, int sign )
{
    m_pFile = file;
    m_pDriver = driver;
    m_iTab = tab;
    m_iBase = base;
    m_iSign = sign;
    m_iStart = 1;
    m_iWordNumber = 0;
    m_bOk = false;
    m_iTestCount = 0;
    m_iCourseCount = 0;
    m_iSpecialCount = 0;
    m_strKnow = "";
}

int NSSContentDir::getWordAddr( int index )
{
    int addr = -1;
    if ( index >= 0 && index < m_iSpecialCount )
        addr = m_wordAddr.at( index );
    return addr;
}

int NSSContentDir::getTestAddr( int index )
{
    int addr = -1;
    if ( index >= 0 && index < m_iTestCount )
        addr = m_testAddr.at( index );
    return addr;
}

int NSSContentDir::getCourseAddr( int index )
{
    int addr = -1;
    if ( index >= 0 && index < m_iCourseCount )
        addr = m_courseAddr.at( index );
    return addr;
}

int NSSContentDir::getMp3Addr( int index )
{
    int addr = -1;
    if ( index >= 0 && index < m_iMp3Count )
        addr = m_mp3Addr.at( index );
    return addr;
}

int NSSContentDir::getLrcAddr( int index )
{
    int addr = -1;
    if ( index >= 0 && index < m_iMp3Count )
        addr = m_lrcAddr.at( index );
    return addr;
}

// The addresses of the words.
void NSSContentDir::loadSpecialDir( int addr )
{
    if ( m_iSpecialCount > 0 )
        return;
    if ( !m_pFile->at( addr ) ) {
        printf( "---------loadSpecialDir: seek error 0----\n" );
        m_bOk = false;
        return;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------loadSpecialDir: read error 2----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    m_iSpecialCount = convertCharToInt( buf, 4 );
    m_wordAddr.clear();
    for ( int i = 0; i < m_iSpecialCount; i++ ) {
        if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
            printf( "---------loadSpecialDir: read error 17----\n" );
            m_bOk = false;
            break;
        }
        m_wordAddr.push_back( convertCharToInt( buf, 4 ) );
    }
    if ( buf )
        delete[] buf;
}

void NSSContentDir::init()
{
    m_bOk = false;
    m_iTestCount = 0;
    m_iCourseCount = 0;
    m_iStart = 1;
    m_iWordNumber = 0;
    m_testAddr.clear();
    m_courseAddr.clear();
    m_mp3Addr.clear();
    m_lrcAddr.clear();
}

// ---- NSSWordClass

NSSWordClass::~NSSWordClass()
{
}

void NSSWordClass::loadWordInfo( int addr, int base )
{
    init();
    if ( !m_pFile->at( addr ) ) {
        printf( "---------NSSWordClass: seek error0----\n" );
        m_bOk = false;
        return;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------NSSWordClass: read error1----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    int size = convertCharToInt( buf, 4 );
    int offset = addr - base;
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------NSSWordClass: read error2----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    DecodePageIndex( offset, DECODE_KEY, (unsigned char *)buf, 4 );
    m_iSound = convertCharToInt( buf, 4 );
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------NSSWordClass: read error3----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    DecodePageIndex( offset, DECODE_KEY, (unsigned char *)buf, 4 );
    m_iEgSound = convertCharToInt( buf, 4 );
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------NSSWordClass: read error4----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    DecodePageIndex( offset, DECODE_KEY, (unsigned char *)buf, 4 );
    m_iPicture = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
#ifdef __mips__
    buf = new char[size];           // Vendor bug: the text has no end of its own
#else
    buf = new char[size + 1];
    buf[size] = 0;
#endif
    if ( m_pFile->readBlock( buf, size ) != size ) {
        printf( "---------NSSWordClass: read error5----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    DecodePageIndex( offset, DECODE_KEY, (unsigned char *)buf, size );
    setValue( buf );
    if ( buf )
        delete[] buf;
    m_bOk = true;
}

void NSSWordClass::setValue( QString value )
{
    QString text = value;
    int pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_iId = text.left( pos ).toInt();
        text = text.right( text.length() - pos - 1 );
    }
    pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strWord = text.left( pos );
        text = text.right( text.length() - pos - 1 );
    }
    pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strSymbol = text.left( pos );
        text = text.right( text.length() - pos - 1 );
    }
    pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strType = text.left( pos );
        text = text.right( text.length() - pos - 1 );
    }
    pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strExplain = text.left( pos );
        text = text.right( text.length() - pos - 1 );
    }
    pos = text.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strExample = text.left( pos );
        m_strEgExplain = text.right( text.length() - pos - 1 );
    }
}

void NSSWordClass::loadNSSWord( NSSWordClass *word )
{
    m_pFile = word->m_pFile;
    m_bOk = word->m_bOk;
    m_iSound = word->m_iSound;
    m_iEgSound = word->m_iEgSound;
    m_iPicture = word->m_iPicture;
    m_iId = word->m_iId;
    m_strWord = word->getWord( 0 );
    m_strSymbol = word->getWordSymbol( 0 );
    m_strType = word->getWordType( 0 );
    m_strExplain = word->getWordExplain( 0 );
    m_strExample = word->getWordExample( 0 );
    m_strEgExplain = word->getWordEgExplain( 0 );
    m_iIndex = word->m_iIndex;
    m_pDriver = word->m_pDriver;
}

QString NSSWordClass::getWord( const QString &dir, bool files )
{
    m_strWord = dealFileAndHtml( m_pDriver, m_strWord, dir, files );
    return m_strWord;
}

QString NSSWordClass::getWordSymbol( const QString &dir, bool files )
{
    m_strSymbol = dealFileAndHtml( m_pDriver, m_strSymbol, dir, files );
    return m_strSymbol;
}

QString NSSWordClass::getWordType( const QString &dir, bool files )
{
    m_strType = dealFileAndHtml( m_pDriver, m_strType, dir, files );
    return m_strType;
}

QString NSSWordClass::getWordExplain( const QString &dir, bool files )
{
    m_strExplain = dealFileAndHtml( m_pDriver, m_strExplain, dir, files );
    return m_strExplain;
}

QString NSSWordClass::getWordExample( const QString &dir, bool files )
{
    m_strExample = dealFileAndHtml( m_pDriver, m_strExample, dir, files );
    return m_strExample;
}

QString NSSWordClass::getWordEgExplain( const QString &dir, bool files )
{
    m_strEgExplain = dealFileAndHtml( m_pDriver, m_strEgExplain, dir, files );
    return m_strEgExplain;
}

NSSWordClass::NSSWordClass( NSSDriver *driver, QFile *file )
{
    m_pDriver = driver;
    m_pFile = file;
    m_bOk = false;
}

void NSSWordClass::init()
{
    m_bOk = false;
    m_iSound = 0;
    m_iEgSound = 0;
    m_iPicture = 0;
    m_iId = 0;
    m_strWord = "";
    m_strSymbol = "";
    m_strType = "";
    m_strExplain = "";
    m_strExample = "";
    m_strEgExplain = "";
    m_iIndex = 0;
}

// ---- NSSTestClass

NSSTestClass::~NSSTestClass()
{
}

void NSSTestClass::loadTestInfo( int addr )
{
    init();
    if ( !m_pFile->at( addr ) ) {
        printf( "---------NSSTestClass: seek error0----\n" );
        m_bOk = false;
        return;
    }
    char *buf = new char[2];
    if ( m_pFile->readBlock( buf, 2 ) != 2 ) {
        printf( "---------NSSTestClass: read error1----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    int size = convertCharToInt( buf, 2 );
    if ( buf )
        delete[] buf;
    buf = new char[size];
    if ( m_pFile->readBlock( buf, size ) != size ) {
        printf( "---------NSSTestClass: read error2----\n" );
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    QString text = ExtractByteString( 9, buf, size, true, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 0, text );
    text = ExtractByteString( 9, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 1, text );
    text = ExtractByteString( 9, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 2, text );
    text = ExtractByteString( 9, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 3, text );
    text = ExtractByteString( 9, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 4, text );
    text = ExtractByteString( 9, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 5, text );
    text = ExtractByteString( 10, buf, size, false, m_pDriver->m_pEngCode, m_pDriver->m_pChnCode, m_pDriver );
    setValue( 6, text );
    if ( buf )
        delete[] buf;
    m_bOk = true;
}

QString NSSTestClass::getTestMain( const QString &dir, bool files, bool deal )
{
    if ( deal )
        return dealFileAndHtml( m_pDriver, m_strMain, dir, files );
    return m_strMain;
}

QString NSSTestClass::getTestAnswer( const QString &dir, bool files )
{
    m_strAnswer = dealFileAndHtml( m_pDriver, m_strAnswer, dir, files );
    return m_strAnswer;
}

QString NSSTestClass::getTestParse( const QString &dir, bool files )
{
    m_strParse = dealFileAndHtml( m_pDriver, m_strParse, dir, files );
    return m_strParse;
}

QString NSSTestClass::getTestContent( const QString &dir, bool files )
{
    m_strContent = dealFileAndHtml( m_pDriver, m_strContent, dir, files );
    return m_strContent;
}

NSSTestClass::NSSTestClass( NSSDriver *driver, QFile *file )
{
    m_pDriver = driver;
    m_pFile = file;
    m_bOk = false;
}

void NSSTestClass::setValue( int index, QString value )
{
    switch ( index ) {
    case 0:
        m_iType = value.toInt();
        break;
    case 1:
        m_iId = atoi( value.latin1() );
        break;
    case 2:
        m_iScore = value.toInt();
        break;
    case 3:
        m_strMain = value;
        break;
    case 4:
        m_strAnswer = value;
        break;
    case 5:
        m_strParse = value;
        break;
    case 6:
        m_strContent = value;
        break;
    }
}

void NSSTestClass::init()
{
    m_bOk = false;
    m_iType = 0;
    m_iId = 0;
    m_iScore = 0;
    m_strMain = "";
    m_strAnswer = "";
    m_strParse = "";
    m_strContent = "";
    m_iIndex = 0;
}

// ---- NSSDirClass

void NSSDirClass::loadDirInfo( int addr )
{
    init();
    if ( !m_pFile->at( m_iBase + m_iDirOffset + addr ) ) {
        m_bOk = false;
        return;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        if ( buf )
            delete[] buf;
        m_bOk = false;
        return;
    }
    m_iParent = convertCharToInt( buf, 4 );
    if ( m_pFile->readBlock( buf, 2 ) != 2 ) {
        m_bOk = false;
        if ( buf )
            delete[] buf;
        return;
    }
    m_iCount = convertCharToInt( buf, 2 );
    m_mark.clear();
    for ( int i = 0; i < m_iCount; i++ ) {
        if ( m_pFile->readBlock( buf, 1 ) != 1 ) {
            m_bOk = false;
            if ( buf )
                delete[] buf;
            return;
        }
        m_mark.push_back( convertCharToInt( buf, 1 ) );
    }
    m_nameAddr.clear();
    for ( int i = 0; i < m_iCount; i++ ) {
        if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
            m_bOk = false;
            if ( buf )
                delete[] buf;
            return;
        }
        m_nameAddr.push_back( convertCharToInt( buf, 4 ) );
    }
    m_addr.clear();
    for ( int i = 0; i < m_iCount; i++ ) {
        if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
            m_bOk = false;
            if ( buf )
                delete[] buf;
            return;
        }
        m_addr.push_back( convertCharToInt( buf, 4 ) );
    }
    m_name.clear();
    m_sign.clear();
    for ( int i = 0; i < m_iCount; i++ ) {
        int addr = m_nameAddr.at( i );
        if ( !m_pFile->at( m_iBase + m_iNameOffset + addr ) ) {
            m_bOk = false;
            return;
        }
        m_pFile->readBlock( buf, 2 );
        int size = convertCharToInt( buf, 2 );
        setDirInfo( size );
    }
    if ( buf )
        delete[] buf;
    m_bOk = true;
}

// The name of an entry, its kind and what else the text holds.
void NSSDirClass::setDirInfo( int size )
{
    QString name = "";
    int pos = m_pFile->at();
#ifdef __mips__
    char *buf = new char[size];
#else
    char *buf = new char[size + 1];
    buf[size] = 0;
#endif
    m_pFile->readBlock( buf, size );
    QString text( buf );
    int sign = 0;
    int end = text.find( QChar( '\n' ) );
    if ( end == -1 ) {
        if ( buf )
            delete[] buf;
        return;
    }
    if ( m_pFile->at( pos + end + 1 ) ) {
        name = text.left( end );
        int n = size - end - 1;
        char *num = new char[n];
        m_pFile->readBlock( num, n );
        sign = convertCharToInt( num, n );
        m_sign.push_back( sign );
        if ( num )
            delete[] num;
    }
    QString str = "";
    switch ( sign ) {
    case 0x62: {
        int tab = name.find( QChar( '\t' ) );
        if ( tab != -1 ) {
            m_name.push_back( name.left( tab ) );
            m_brief.push_back( name.right( name.length() - tab - 1 ) );
        }
        if ( buf )
            delete[] buf;
        return;
    }
    case 0x63: {
        int tab = name.find( QChar( '\t' ) );
        if ( tab != -1 ) {
            m_name.push_back( name.left( tab ) );
            QString path = m_pDriver->m_strPath;
            int slash = path.findRev( "/" );
            path = path.left( slash + 1 ) + name.left( tab );
            QString info = name.right( name.length() - tab - 1 );
            if ( !m_info.contains( path ) )
                m_info.insert( path, info );
        }
        break;
    }
    case SIGN_NOTES: {
        int tab = name.find( QChar( '\t' ) );
        int tab2 = name.find( QChar( '\t' ), tab + 1 );
        if ( tab != -1 && tab2 != -1 ) {
            str = name.left( tab );
            m_name.push_back( QString( str ) );
            m_iNoteStart = name.mid( tab + 1, tab2 - tab - 1 ).toInt();
            m_iNoteCount = name.mid( tab2 + 1, end - tab2 - 1 ).toInt();
        }
        break;
    }
    default: {
        name = text.left( end );
        m_name.push_back( QString( name ) );
        break;
    }
    }
    if ( buf )
        delete[] buf;
}

NSSDirClass::~NSSDirClass()
{
    m_info.clear();
}

void NSSDirClass::init()
{
    m_iCount = 0;
    m_mark.clear();
    m_nameAddr.clear();
    m_name.clear();
    m_sign.clear();
    m_addr.clear();
    m_bOk = false;
}

QString NSSDirClass::getDirName( int index )
{
    if ( index < 0 || index >= m_iCount )
        return "";
    int sign = m_sign.at( index );
    QString name = m_name.at( index );
    switch ( sign ) {
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    {
        int pos = name.find( QChar( '\t' ) );
        if ( pos != -1 )
            name = name.left( pos );
        break;
    }
    case SIGN_NOTES:
    {
        int tab = name.find( QChar( '\t' ) );
        int tab2 = name.find( QChar( '\t' ), tab + 1 );
        if ( tab != -1 && tab2 != -1 ) {
            m_iNoteStart = name.mid( tab + 1, tab2 - tab - 1 ).toInt();
            m_iNoteCount = name.mid( tab2 + 1, name.length() - tab2 - 1 ).toInt();
            name = name.left( tab );
        }
        break;
    }
    }
    return name;
}

// RE: not called.
QString NSSDirClass::getInfo( const QString &path )
{
    if ( m_info.contains( path ) )
        return m_info[path];
    return "";
}

NSSDirClass::NSSDirClass( NSSDriver *driver, QFile *file, int base )
{
    char buf[4];
    m_pFile = file;
    m_pDriver = driver;
    m_iBase = base;
    m_bOk = false;
    m_pFile->at( m_iBase );
    m_pFile->readBlock( buf, 4 );
    m_iDirOffset = convertCharToInt( buf, 4 );
    m_pFile->readBlock( buf, 4 );
    m_iNameOffset = convertCharToInt( buf, 4 );
}

int NSSDirClass::getDirMark( int index )
{
    int mark = -1;
    if ( index >= 0 && index < m_iCount )
        mark = m_mark.at( index );
    return mark;
}

int NSSDirClass::getDirContentSign( int index )
{
    int sign = -1;
    if ( index >= 0 && index < m_iCount )
        sign = m_sign.at( index );
    return sign;
}

QString NSSDirClass::getBrief( int index )
{
    if ( index >= 0 && index < (int)m_brief.size() )
        return m_brief.at( index );
    return "";
}

int NSSDirClass::getDirIndex( QString name )
{
    int ret = -1;
    for ( int i = 0; i < m_iCount; i++ ) {
        if ( m_name.at( i ) == name ) {
            ret = i;
            break;
        }
    }
    return ret;
}

QString NSSDirClass::getInitName( int index )
{
    if ( index >= 0 && index < m_iCount )
        return m_name.at( index );
    return "";
}

// ---- NSSDriver

NSSDriver::~NSSDriver()
{
    if ( m_pFile ) {
        m_pFile->close();
        if ( m_pFile )
            delete m_pFile;
        m_pFile = 0;
    }
    if ( m_pDir ) {
        delete m_pDir;
        m_pDir = 0;
    }
    if ( m_pContentDir ) {
        delete m_pContentDir;
        m_pContentDir = 0;
    }
    if ( m_pWord ) {
        delete m_pWord;
        m_pWord = 0;
    }
    if ( m_pEngCode ) {
        delete[] m_pEngCode;
        m_pEngCode = 0;
    }
    if ( m_pChnCode ) {
        delete[] m_pChnCode;
        m_pChnCode = 0;
    }
    m_tmpFiles.clear();
    clearNSSTestList();
    clearNSSWordList();
}

NSSDriver::NSSDriver( QString file )
{
    m_strFile = file;
    m_bOk = true;
    m_bContent = false;
    m_pDir = 0;
    m_pContentDir = 0;
    m_pTest = 0;
    m_pWord = 0;
    m_strPath = "/";
    m_strIndexPath = "/";
    m_iIndex = -1;
    iDirDepth = 1;
    m_pEngCode = 0;
    m_iSign = 0;
    m_iMark = 0;
    m_pChnCode = 0;
    m_strGrade = "";
    m_strPress = "";
    m_iSubject = 0;
    m_strBookName = "";
    m_iBookId = 0;
    m_strOtherFile = "";
    m_strOtherName = "";
    m_pFile = new QFile( QObject::tr( file.latin1() ) );
    if ( !m_pFile->open( IO_ReadOnly ) ) {
        m_bOk = false;
        printf( "---NSSDriver--open file %s  failed error:%s---\n", file.latin1(), strerror( errno ) );
        return;
    }
    if ( m_bOk )
        m_bOk = readLibHeader();
    if ( m_bOk )
        m_bOk = readLibInfo();
    if ( m_bOk )
        m_bOk = readLibIndex();
    if ( m_bOk )
        m_bOk = readExtractTab();
    if ( m_bOk )
        m_bOk = readDirLib( 0 );
}

struct UnalignedInt
{
    int value;
} __attribute__( ( packed ) );

int NSSDriver::cdDirAbsPath( QString path )
{
    iDirDepth = -1;
    QString full = path;
    m_strIndexPath = "/";
    QString name = "";
    int ret = false;
    if ( m_bOk && m_pDir ) {
        if ( "/" == path.left( 1 ) ) {
            readDirLib( 0 );
            path = path.mid( 1 );
            int pos = path.find( "/" );
            while ( pos > 0 ) {
                name = path.left( pos );
                cdDir( name );
                path = path.mid( pos + 1 );
                pos = path.find( "/" );
                iDirDepth++;
            }
            if ( path.length() )
                cdDir( path );
            m_strPath = full;
            ret = true;
        }
    }
    clearNSSTestList();
    clearNSSWordList();
    return ret;
}

// The same with the numbers of the entries.
int NSSDriver::cdDirIndexAbsPath( QString path )
{
    iDirDepth = -1;
    QString full = path;
    m_strIndexPath = "/";
    m_strPath = "/";
    int ret = false;
    if ( m_bOk && m_pDir ) {
        if ( "/" == path.left( 1 ) ) {
            readDirLib( 0 );
            path = path.mid( 1 );
            int pos = path.find( "/" );
            while ( pos > 0 ) {
                int index = path.left( pos ).toInt();
                cdDir( index );
                path = path.mid( pos + 1 );
                pos = path.find( "/" );
                iDirDepth++;
            }
            if ( path.length() )
                cdDir( path.toInt() );
            ret = true;
        }
    }
    clearNSSTestList();
    clearNSSWordList();
    return ret;
}

// RE: not called.
int NSSDriver::getPercent( QString path, int index )
{
    QString old = m_strPath;
    cdDirIndexAbsPath( path );
    if ( m_pContentDir ) {
        int count = m_pContentDir->m_iTestCount;
        if ( index < count - 1 )
            return 100 / count;
        if ( index == count - 1 )
            return 100 - ( count - 1 ) * ( 100 / count );
    }
    return 0;
}

int NSSDriver::backDir()
{
    int ret = false;
    if ( m_bOk && m_pDir ) {
        if ( m_bContent ) {
            m_bContent = false;
            decPwd();
            ret = true;
        } else {
            int parent = m_pDir->m_iParent;
            if ( parent >= 0 ) {
                m_bOk = readDirLib( parent );
                if ( m_bOk ) {
                    decPwd();
                    ret = true;
                }
            }
        }
    }
    clearNSSTestList();
    clearNSSWordList();
    return ret;
}

void NSSDriver::clearNSSWordList()
{
    int count = m_wordMap.count();
    if ( count ) {
        int done = 0;
        for ( int i = 0; done < count && i < 100; i++ ) {
            if ( !m_wordMap.contains( i ) )
                continue;
            NSSWordClass *word = m_wordMap[i];
            if ( word ) {
                delete word;
                done++;
            }
        }
        m_wordMap.clear();
        delWordSportFile();
    }
}

void NSSDriver::delWordSportFile()
{
#ifdef NOAH_HOST_ROOTFS
    DELETEDIR( QString( NSS_TMP_DIR ) + NSS_WORD_DIR );
#else
    system( ( "rm -rf " + ( QString( NSS_TMP_DIR ) + NSS_WORD_DIR ) ).latin1() );
#endif
}

// RE: not called.
void NSSDriver::delTmpFile()
{
#ifdef NOAH_HOST_ROOTFS
    DELETEDIR( NSS_TMP_DIR );
#else
    system( ( "rm -rf " + QString( NSS_TMP_DIR ) ).latin1() );
#endif
}

// The sound of a word.
int NSSDriver::setReadSound( QString &file, int addr )
{
    if ( addr == -1 )
        return false;
    if ( !m_pFile->at( addr + m_iSoundTab ) ) {
        printf( "---------setReadSound: seek error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------setReadSound: read error----\n" );
        if ( buf )
            delete[] buf;
        return false;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    QString dir = QString( NSS_TMP_DIR ) + NSS_WORD_DIR;
    CREATEDIR( dir );
    QString name = getTempFileName( dir );
    if ( name.length() == 0 )
        return false;
    name += QString( ".mp3" );
    FILE *fp = fopen( NOAH_PATH_C( name.latin1() ), "wb" );
    if ( !fp ) {
        printf( "----------create mp3 file error-----\n" );
        return false;
    }
    char *data = new char[size];
    if ( !data ) {
        fclose( fp );
        return false;
    }
    if ( m_pFile->readBlock( data, size ) != size ) {
        delete[] data;
        fclose( fp );
        return false;
    }
    DecodeVoiceData( addr, DECODE_KEY, (unsigned char *)data, size );
    fwrite( data, size, 1, fp );
    fflush( fp );
    fclose( fp );
    delete[] data;
    file = name;
    return true;
}

// Its picture.
int NSSDriver::setReadPicture( QString &file, int addr )
{
    if ( addr == -1 )
        return false;
    if ( !m_pFile->at( addr + m_iPictureTab ) ) {
        printf( "---------setReadSound: seek error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------setReadSound: read error----\n" );
        if ( buf )
            delete[] buf;
        return false;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    QString dir = QString( NSS_TMP_DIR ) + NSS_WORD_DIR;
    CREATEDIR( QString( NSS_TMP_DIR ) + NSS_WORD_DIR );
    QString name = getTempFileName( QString( NSS_TMP_DIR ) + NSS_WORD_DIR );
    if ( name.length() == 0 )
        return false;
    name += QString( ".gif" );
    FILE *fp = fopen( NOAH_PATH_C( name.latin1() ), "wb" );
    if ( !fp ) {
        printf( "----------create gif file error-----\n" );
        return false;
    }
    char *data = new char[size];
    if ( !data ) {
        fclose( fp );
        return false;
    }
    if ( m_pFile->readBlock( data, size ) != size ) {
        delete[] data;
        fclose( fp );
        return false;
    }
    DecodeVoiceData( addr, DECODE_KEY, (unsigned char *)data, size );
    fwrite( data, size, 1, fp );
    fflush( fp );
    fclose( fp );
    delete[] data;
    file = name;
    return true;
}

void NSSDriver::decPwd()
{
    int pos = m_strPath.findRev( "/" );
    if ( pos >= 0 ) {
        m_strPath = m_strPath.left( pos );
        if ( m_strPath.length() < 2 ) {
            m_strPath = "/";
            m_strName = "";
            iDirDepth = 1;
        } else {
            pos = m_strPath.findRev( "/" );
            if ( pos >= 0 ) {
                m_strName = m_strPath.mid( pos + 1 );
                iDirDepth--;
            }
        }
    }
    pos = m_strIndexPath.findRev( "/" );
    if ( pos >= 0 ) {
        m_strIndexPath = m_strIndexPath.left( pos );
        if ( m_strIndexPath.length() < 2 ) {
            m_strIndexPath = "/";
            m_iIndex = -1;
        } else {
            pos = m_strIndexPath.findRev( "/" );
            // Vendor bug: the number is taken from the path of the names.
            if ( pos >= 0 )
                m_iIndex = m_strPath.mid( pos + 1 ).toInt();
        }
    }
}

int NSSDriver::cdDir( QString name )
{
    if ( !m_bOk || !m_pDir )
        return false;
    int index = m_pDir->getDirIndex( name );
    if ( index < 0 )
        return false;
    return cdDir( index );
}

int NSSDriver::cdDir( int index )
{
    m_bContent = false;
    if ( !m_bOk || !m_pDir )
        return false;
    int mark = m_pDir->getDirMark( index );
    QString name = m_pDir->getInitName( index );
    m_iMark = mark;
    if ( mark == 1 ) {
        m_iSign = m_pDir->getDirContentSign( index );
        m_bOk = readDirLib( m_pDir->m_addr.at( index ) );
    } else if ( mark == 2 ) {
        m_iSign = m_pDir->getDirContentSign( index );
        m_bOk = readDirContentLib( m_pDir->m_addr.at( index ) );
        if ( m_bOk )
            m_bContent = true;
    }
    if ( !m_bOk )
        return false;
    if ( !name.isNull() ) {
        if ( m_strIndexPath.right( 1 ) == "/" )
            m_strIndexPath += QString::number( index );
        else
            m_strIndexPath += "/" + QString::number( index );
        m_iIndex = index;
        addPwd( name );
    }
    return true;
}

bool NSSDriver::readDirContentLib( int addr )
{
    if ( m_pContentDir ) {
        delete m_pContentDir;
        m_pContentDir = 0;
    }
    m_pContentDir = new NSSContentDir( this, m_pFile, m_iContentTab, m_iDetailTab, m_iSign );
    if ( m_iSign == SIGN_WORD ) {
        m_pContentDir->loadContentDir( addr );
        m_pContentDir->loadSpecialDir( m_iSpecialTab );
    } else
        m_pContentDir->loadContentDir( addr );
    return m_pContentDir->m_bOk;
}

bool NSSDriver::readDirLib( int addr )
{
    if ( !m_pDir )
        m_pDir = new NSSDirClass( this, m_pFile, m_iDirTab );
    m_pDir->loadDirInfo( addr );
    return m_pDir->m_bOk;
}

void NSSDriver::clearNSSTestList()
{
    int count = m_testMap.count();
    if ( count ) {
        int done = 0;
        for ( int i = 0; done < count && i < 100; i++ ) {
            if ( m_testMap.contains( i ) ) {
                NSSTestClass *test = m_testMap[i];
                if ( test ) {
                    delete test;
                    done++;
                }
            }
        }
        m_testMap.clear();
    }
}

int NSSDriver::setReadTest( int index )
{
    if ( !m_pContentDir )
        return false;
    if ( m_testMap.contains( index ) ) {
        NSSTestClass *test = m_testMap[index];
        if ( test ) {
            m_pTest = test;
            return true;
        }
    }
    int addr = m_pContentDir->getTestAddr( index );
    if ( addr < 0 )
        return false;
    return readTestLib( addr, index );
}

bool NSSDriver::readTestLib( int addr, int index )
{
    int base = m_iTestTab;
    NSSTestClass *test = new NSSTestClass( this, m_pFile );
    m_testMap.insert( index, test );
    test->loadTestInfo( base + addr );
    m_pTest = test;
    test->m_iIndex = index;
    return test->m_bOk;
}

bool NSSDriver::readWordLib( int addr, int index )
{
    int base = m_iWordTab;
    if ( !m_pWord )
        m_pWord = new NSSWordClass;
    NSSWordClass *word = new NSSWordClass( this, m_pFile );
    m_wordMap.insert( index, word );
    word->loadWordInfo( base + addr, m_iWordTab );
    word->m_iIndex = index;
    m_pWord->loadNSSWord( word );
    return word->m_bOk;
}

// RE: not called.
int NSSDriver::setReadWord( int index )
{
    if ( !m_pContentDir )
        return false;
    if ( m_wordMap.count() && m_wordMap.contains( index ) ) {
        NSSWordClass *word = m_wordMap[index];
        if ( word ) {
            word->loadNSSWord( word );
            return true;
        }
    }
    int addr = m_pContentDir->getWordAddr( index );
    if ( addr < 0 )
        return false;
    return readWordLib( addr, index );
}

// RE: not called.
int NSSDriver::setReadWordFrom( int index )
{
    if ( !m_pContentDir )
        return false;
    if ( m_wordMap.count() && m_wordMap.contains( index ) ) {
        NSSWordClass *word = m_wordMap[index];
        if ( word ) {
            m_pWord->loadNSSWord( word );
            return true;
        }
    }
    int addr = m_pContentDir->getWordAddr( m_pContentDir->m_iStart - 1 + index );
    if ( addr < 0 )
        return false;
    return readWordLib( addr, index );
}

bool NSSDriver::readLibHeader()
{
    if ( m_pFile->size() <= 192 ) {
        printf( "---------readLibHeader: 0----\n" );
        return false;
    }
    if ( !m_pFile->at( 0 ) ) {
        printf( "---------readLibHeader: seek----\n" );
        return false;
    }
#ifdef __mips__
    char *buf = (char *)malloc( 64 );
#else
    char *buf = (char *)calloc( 65, 1 );    // the vendor makes a text of the 64 bytes without an end
#endif
    int size = m_pFile->readBlock( buf, 64 );
    if ( size != 64 ) {
        printf( "---------readLibHeader: 1 size=%d ----\n", size );
        return false;
    }
    QString str = buf;
    if ( str.left( 8 ) != ".bin" ) {
        printf( "---------readLibHeader: 2, %s----\n", str.latin1() );
        return false;
    }
    size = ( (UnalignedInt *)( buf + 12 ) )->value;
    m_iBookId = ( (UnalignedInt *)( buf + 60 ) )->value;
    if ( size + 64 != (int)m_pFile->size() ) {
        printf( "---------readLibHeader: 3----\n" );
        return false;
    }
    m_iVersion = buf[30];
    m_cYear = buf[31];
    m_iMonth = buf[34];
    free( buf );
    return true;
}

bool NSSDriver::readLibInfo()
{
    m_pFile->at( 64 );
    char *buf = (char *)operator new( 32 );
    if ( m_pFile->readBlock( buf, 32 ) != 32 ) {
        printf( "---------readLibInfo: 0----\n" );
        return false;
    }
    QString str = buf + 1;
    if ( str != "bin" ) {
        printf( "---------readLibInfo: 1---- %s\n", str.latin1() );
        return false;
    }
    m_iSubject = buf[31];
    operator delete( buf );
    return true;
}

bool NSSDriver::readLibIndex()
{
    m_pFile->at( 96 );
    char *buf = (char *)operator new( 96 );
    if ( m_pFile->readBlock( buf, 96 ) != 96 ) {
        if ( buf )
            operator delete( buf );
        printf( "---------readLibIndex: 0----\n" );
        return false;
    }
    m_iEngTab = convertCharToInt( buf, 3 ) + 64;
    m_iEngSize = convertCharToInt( buf + 3, 2 );
    m_iChnTab = convertCharToInt( buf + 5, 3 ) + 64;
    m_iChnSize = convertCharToInt( buf + 8, 2 );
    m_iContentTab = convertCharToInt( buf + 35, 3 ) + 64;
    m_iSpecialTab = convertCharToInt( buf + 38, 3 ) + 64;
    m_iFileInfoTab = convertCharToInt( buf + 44, 3 ) + 64;
    m_iDirTab = ( (UnalignedInt *)( buf + 56 ) )->value + 64;
    m_iDetailTab = ( (UnalignedInt *)( buf + 60 ) )->value + 64;
    m_iTestTab = ( (UnalignedInt *)( buf + 64 ) )->value + 64;
    m_iWordTab = ( (UnalignedInt *)( buf + 68 ) )->value + 64;
    m_iSoundTab = ( (UnalignedInt *)( buf + 72 ) )->value + 64;
    m_iPictureTab = ( (UnalignedInt *)( buf + 76 ) )->value + 64;
    m_iLabAddr = ( (UnalignedInt *)( buf + 80 ) )->value;
    m_iOtherTab = ( (UnalignedInt *)( buf + 84 ) )->value + 64;
    operator delete( buf );
    readFileInfoLib();
    return true;
}

// The name, the grade and the publisher of the book.
void NSSDriver::readFileInfoLib()
{
    if ( !m_pFile->at( m_iFileInfoTab ) ) {
        printf( "---------readFileInfoLib: seek error----\n" );
        return;
    }
    char *buf = new char[2];
    if ( m_pFile->readBlock( buf, 2 ) != 2 ) {
        printf( "---------read FileInfoLib: read error----\n" );
        if ( buf )
            delete[] buf;
        return;
    }
    int size = convertCharToInt( buf, 2 );
    if ( buf )
        delete[] buf;
#ifdef __mips__
    buf = new char[size];
#else
    buf = new char[size + 1];
    buf[size] = 0;
#endif
    if ( m_pFile->readBlock( buf, size ) != size ) {
        printf( "--------- read fileinfo  error ----\n" );
        if ( buf )
            delete[] buf;
        return;
    }
    QString text = buf;
    if ( buf )
        delete[] buf;
    QString str = text;
    int pos = str.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strBookName = str.left( pos );
        str = str.right( str.length() - pos - 1 );
    }
    pos = str.find( QChar( '\t' ) );
    if ( pos != -1 ) {
        m_strGrade = str.left( pos );
        m_strPress = str.right( str.length() - pos - 1 );
    }
}

int NSSDriver::setAddrReadOther( int addr, const QString &dir )
{
    if ( !m_pContentDir )
        return false;
    return readOtherFileLib( addr, dir );
}

int NSSDriver::setAddrReadName( int addr, const QString &dir )
{
    if ( !m_pContentDir )
        return false;
    return readOtherName( addr, dir );
}

int NSSDriver::setReadLab( const QString &dir )
{
    return readOtherFileLib( m_iLabAddr, dir );
}

QString NSSDriver::getLabFile( const QString &dir )
{
    if ( readOtherFileLib( m_iLabAddr, dir ) )
        return m_strOtherFile;
    return QString::null;
}

int NSSDriver::getOriginIndex( QString name )
{
    if ( m_pDir )
        return m_pDir->getDirIndex( name );
    return -1;
}

void NSSDriver::addPwd( QString name )
{
    if ( m_strPath.right( 1 ) == "/" )
        m_strPath += name;
    else
        m_strPath += "/" + name;
    m_strName = name;
    iDirDepth++;
}

bool NSSDriver::readExtractTab()
{
    if ( !m_pFile->at( m_iEngTab ) ) {
        printf( "---------readExtractTab: seek error----\n" );
        return false;
    }
    m_pEngCode = new char[m_iEngSize];
    if ( m_pFile->readBlock( m_pEngCode, m_iEngSize ) != m_iEngSize ) {
        printf( "---------readExtractTab: read error----\n" );
        return false;
    }
    if ( !m_pFile->at( m_iChnTab ) ) {
        printf( "---------readExtractTab: seek error----\n" );
        return false;
    }
    m_pChnCode = new char[m_iChnSize];
    if ( m_pFile->readBlock( m_pChnCode, m_iChnSize ) != m_iChnSize ) {
        printf( "---------readExtractTab: read error----\n" );
        return false;
    }
    return true;
}

int NSSDriver::getLabType()
{
    if ( m_iLabAddr + m_iOtherTab >= 0xfffffff ) {
        printf( "getLabType------------addr------error------------------\n" );
        return -1;
    }
    char type;
    if ( !m_pFile->at( m_iLabAddr + m_iOtherTab ) ) {
        printf( "---------readOtherFileLib: seek error----\n" );
        return -1;
    }
    if ( m_pFile->readBlock( &type, 1 ) != 1 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        return 0;
    }
    if ( type == 20 )
        return 0;
    else if ( type == 21 )
        return 1;
    return -1;
}

QString NSSDriver::getSubjectInfo()
{
    QString name = "";
    switch ( m_iSubject ) {
    case 0:
        break;
    case 1:
        name = "数学";
        break;
    case 2:
        name = "语文";
        break;
    case 3:
        name = "英语";
        break;
    case 4:
        name = "物理";
        break;
    case 5:
        name = "化学";
        break;
    case 6:
        name = "历史";
        break;
    case 7:
        name = "地理";
        break;
    case 8:
        name = "政治";
        break;
    case 9:
        name = "生物";
        break;
    }
    return name;
}

// Names of the files that come out of the package, by their kind.
#define ADD_EXTENSION( name, type )      \
    if ( type == 1 )                     \
        name += QString( ".gif" );       \
    else if ( type == 2 )                \
        name += QString( ".jpg" );       \
    else if ( type == 3 )                \
        name += QString( ".dms" );       \
    else if ( type == 4 )                \
        name += QString( ".swf" );       \
    else if ( type == 5 )                \
        name += QString( ".nwo" );       \
    else if ( type == 6 )                \
        name += QString( ".nwf" );       \
    else if ( type == 8 )                \
        name += QString( ".vlc" );       \
    else if ( type == 13 )               \
        name += QString( ".avi" );       \
    else if ( type == 14 )               \
        name += QString( ".mp3" );       \
    else if ( type == 15 )               \
        name += QString( ".nwe" );       \
    else if ( type == 16 )               \
        name += QString( ".lrc" );       \
    else if ( type == 17 )               \
        name += QString( ".png" );       \
    else if ( type == 18 )               \
        name += QString( ".bmp" );       \
    else if ( type == 19 )               \
        name += QString( ".vlp" );       \
    else if ( type == 20 )               \
        name += QString( ".wtb" );       \
    else if ( type == 21 )               \
        name += QString( ".htb" );       \
    else if ( type == 22 )               \
        name += QString( ".nwx" );       \
    else if ( type == 23 )               \
        name += QString( ".nwc" );

// The addresses between two 0x11 become pictures and buttons.
QString NSSDriver::findAddressInString( QString text, const QString &dir )
{
    QString str = "";
    QString path = dir;
    if ( path.right( 1 ) != "/" )
        path += QString( "/" );
    int start = text.find( QChar( 0x11 ) );
    int end = text.find( QChar( 0x11 ), start + 1 );
    bool ok = start >= 0 && start < end;
    QString type;
    int pos = 0;
    while ( ok ) {
        str += text.mid( pos, start - pos );
        int addr = atoi( text.mid( start + 1, end - start - 1 ).latin1() );
        pos = end + 1;
        if ( readOtherFileLib( addr, path ) ) {
            QString file = m_strOtherFile;
            type = file.right( 4 );
            if ( type == ".gif" || type == ".jpg" || type == ".png" || type == ".bmp" ) {
                str += QString( "<img src=\"" );
                str += file;
                str += QString( "\"/>" );
            } else {
                str += QString( "<btn src=\"" );
                str += file;
                str += QString( "\"/>" );
                m_tmpFiles.push_back( file );
            }
        } else
            ok = false;
        start = text.find( QChar( 0x11 ), pos );
        end = text.find( QChar( 0x11 ), start + 1 );
        if ( start < 0 || start >= end )
            ok = false;
    }
    str += text.mid( pos );
    return str;
}

// Only its name.
bool NSSDriver::readOtherName( int addr, const QString &dir )
{
    if ( addr + m_iOtherTab > MAX_ADDR ) {
        printf( "readOtherFileLib------------addr------error------------------\n" );
        return false;
    }
    if ( !m_pFile->at( addr + m_iOtherTab ) ) {
        printf( "---------readOtherFileLib: seek error----\n" );
        return false;
    }
    char type;
    if ( m_pFile->readBlock( &type, 1 ) != 1 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        if ( buf )
            delete[] buf;
        return false;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    if ( size > MAX_ADDR ) {
        printf( "readOtherFileLib------------length------error------------------\n" );
        return false;
    }
    QString name;
    if ( dir.length() == 0 )
        name = getTempFileName( QString( NSS_TMP_DIR ) );
    else {
        CREATEDIR( dir );
        name = getTempFileName( dir );
    }
    if ( name.length() == 0 )
        return false;
    ADD_EXTENSION( name, type )
    FILE *fp = fopen( NOAH_PATH_C( name.latin1() ), "wb" );
    if ( !fp ) {
        printf( "----------create file error-----\n" );
        return false;
    }
    char *data = new char[size];
    if ( m_pFile->readBlock( data, size ) != size ) {
        if ( data )
            delete[] data;
        return false;
    }
    if ( type == 1 || type == 2 || type == 4 || type == 13 || type == 14 || type == 16 || type == 17 )
        DecodeVoiceData( addr, DECODE_KEY, (unsigned char *)data, size );
    else if ( type == 18 )
        DecodeTextData( addr, DECODE_KEY, (unsigned char *)data, size );
    m_strOtherName = "";
    for ( int i = 0; i < size; i++ ) {
        if ( data[i] == 0 )
            break;
        m_strOtherName += data[i];
    }
    if ( data )
        delete[] data;
    fclose( fp );
    return true;
}

// RE: not called.
bool NSSDriver::readOtherFileNwf( const QString &file, int addr )
{
    if ( !m_pFile->at( addr + m_iOtherTab + 1 ) ) {
        printf( "---------readOtherFileNwf: seek error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------readOtherFileNwf: read error----\n" );
        if ( buf )
            delete[] buf;
        return false;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    FILE *fp = fopen( NOAH_PATH_C( file.latin1() ), "wb" );
    if ( !fp ) {
        printf( "----------create file error-----\n" );
        return false;
    }
    char *data = new char[0x4000];
    int pos = 0;
    int len;
    do {
        int want = 0x4000;
        if ( pos + 0x4000 > size )
            want = size - pos;
        len = m_pFile->readBlock( data, want );
        fwrite( data, len, 1, fp );
        printf( "NSSDriver::readOtherFileNwf filename = %s\n", file.latin1() );
        fflush( fp );
        pos += 0x4000;
    } while ( len == 0x4000 );
    fclose( fp );
    if ( data )
        delete[] data;
    return true;
}

// A file of the package goes into dir, or into the temporary directory.
bool NSSDriver::readOtherFileLib( int addr, const QString &dir )
{
    if ( addr + m_iOtherTab > MAX_ADDR ) {
        printf( "readOtherFileLib------------addr------error------------------\n" );
        return false;
    }
    if ( !m_pFile->at( addr + m_iOtherTab ) ) {
        printf( "---------readOtherFileLib: seek error----\n" );
        return false;
    }
    char type;
    if ( m_pFile->readBlock( &type, 1 ) != 1 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        if ( buf )
            delete[] buf;
        return false;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    if ( size > MAX_ADDR ) {
        printf( "readOtherFileLib------------length------error------------------\n" );
        return false;
    }
    QString name;
    if ( dir.length() == 0 )
        name = getTempFileName( QString( NSS_TMP_DIR ) );
    else {
        CREATEDIR( dir );
        name = getTempFileName( dir );
    }
    if ( name.length() == 0 )
        return false;
    ADD_EXTENSION( name, type )
    FILE *fp = fopen( NOAH_PATH_C( name.latin1() ), "wb" );
    m_iOtherPos = m_pFile->at();
    if ( fp ) {
        char *data = new char[size];
        if ( !data || m_pFile->readBlock( data, size ) != size ) {
            if ( data )
                delete[] data;
            fclose( fp );
            return false;
        }
        if ( type == 1 || type == 2 || type == 4 || type == 13 || type == 14 || type == 16 || type == 17 )
            DecodeVoiceData( addr, DECODE_KEY, (unsigned char *)data, size );
        else if ( type == 18 )
            DecodeTextData( addr, DECODE_KEY, (unsigned char *)data, size );
        m_strOtherName = "";
        int n = 0;
        for ( int i = 0; i < size; i++ ) {
            if ( data[i] == 0 ) {
                n = i;
                break;
            }
            m_strOtherName += data[i];
        }
        m_iOtherSize = size - n - 1;
        m_iOtherPos = n + m_iOtherPos + 1;
        if ( type != 5 && type != 6 && type != 15 && type != 22 )
            fwrite( data + strlen( m_strOtherName.latin1() ) + 1, size - strlen( m_strOtherName.latin1() ) - 1, 1, fp );
        fflush( fp );
        fclose( fp );
        delete[] data;
        m_strOtherFile = name;
        return true;
    } else {
        printf( "----------create file error-----\n" );
        return false;
    }
}

QString NSSDriver::getOtherNewFileName( int addr )
{
    if ( addr + m_iOtherTab > MAX_ADDR ) {
        printf( "readOtherFileLib------------addr------error------------------\n" );
        return QString::null;
    }
    if ( !m_pFile->at( addr + m_iOtherTab ) ) {
        printf( "---------readOtherFileLib: seek error----\n" );
        return QString::null;
    }
    char type;
    if ( m_pFile->readBlock( &type, 1 ) != 1 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        return QString::null;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        if ( buf )
            delete[] buf;
        return QString::null;
    }
    int size = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    if ( size > MAX_ADDR ) {
        printf( "readOtherFileLib------------length------error------------------\n" );
        return QString::null;
    }
    if ( size > 0x200 )
        size = 0x200;
#ifdef __mips__
    buf = new char[size];
#else
    buf = new char[size + 1];
    buf[size] = 0;
#endif
    int len = m_pFile->readBlock( buf, size );
    if ( len != size ) {
        if ( buf )
            delete[] buf;
        return QString::null;
    }
    if ( type == 1 || type == 2 || type == 14 || type == 16 || type == 17 )
        DecodeVoiceData( addr, DECODE_KEY, (unsigned char *)buf, len );
    else if ( type == 18 )
        DecodeTextData( addr, DECODE_KEY, (unsigned char *)buf, len );
    m_strOtherName = buf;
    if ( buf )
        delete[] buf;
    return m_strOtherName;
}

// Where a film lies in the package.
bool NSSDriver::getOtherFileLibAddr( int addr, int &pos, int &size )
{
    if ( addr + m_iOtherTab > MAX_ADDR ) {
        printf( "readOtherFileLib------------addr------error------------------\n" );
        return false;
    }
    if ( !m_pFile->at( addr + m_iOtherTab ) ) {
        printf( "---------readOtherFileLib: seek error----\n" );
        return false;
    }
    char type;
    if ( m_pFile->readBlock( &type, 1 ) != 1 ) {
        printf( "---------readOtherFileLib: read error----\n" );
        return false;
    }
    char *buf = new char[4];
    if ( m_pFile->readBlock( buf, 4 ) != 4 ) {
        if ( buf )
            delete[] buf;
        return false;
    }
    int length = convertCharToInt( buf, 4 );
    if ( buf )
        delete[] buf;
    if ( length > MAX_ADDR )
        return false;
    int start = m_pFile->at();
    int n = length;
    if ( n >= 0x200 )
        n = 0x200;
    buf = new char[n];
    if ( !buf )
        return false;
    if ( m_pFile->readBlock( buf, n ) != n || ( type != 4 && type != 13 ) ) {
        delete[] buf;
        return false;
    }
    for ( int i = 0; i < n; i++ ) {
        if ( buf[i] == 0 ) {
            pos = i + start + 1;
            size = length - i - 1;
            printf( "swf or avi info:%d   %d \n", pos, size );
            break;
        }
    }
    delete[] buf;
    return true;
}

// ---- texts

QString filterPunctuationCh( QString text )
{
    // Characters of the package that stand for others
    QString chars[5][2] = {
        { QObject::tr( "\x7f" ), "" }, { QObject::tr( "\x1f" ), "" }, { QObject::tr( "\x1c" ), "" },
        { QObject::tr( "\x1d" ), "" }, { QObject::tr( "\x1e" ), "" }
    };
    text = QTextCodec::codecForName( "GBK" )->toUnicode( text.latin1() );
    QChar to;
    for ( int i = 0; i < 5; i++ ) {
        QChar from = chars[i][0].at( 0 );
        to = chars[i][1].at( 0 );
        text.replace( QRegExp( chars[i][0] ), chars[i][1] );
        int pos = text.find( from );
        while ( pos >= 0 ) {
            text = text.replace( pos, 1, &to, 1 );
            pos = text.find( from );
        }
    }
    QString str = QTextCodec::codecForName( "GBK" )->fromUnicode( text );
    return str;
}

QString dealFileAndHtml( NSSDriver *driver, QString text, const QString &dir, bool files )
{
    QString str = text;
    if ( files )
        str = driver->findAddressInString( str, dir );
    str = filterPunctuationCh( str );
    return str;
}

// RE: not called.
QString getABCD( QString text )
{
    if ( text.find( "A" ) >= 0 )
        return "A";
    if ( text.find( "B" ) >= 0 )
        return "B";
    if ( text.find( "C" ) >= 0 )
        return "C";
    if ( text.find( "D" ) >= 0 )
        return "D";
    return "";
}

// Raised and lowered text as a picture.
QString string2img( QString src, QString dir, int flag )
{
    if ( dir.length() != 0 && !QDir( dir ).exists() )
        CREATEDIR( dir );
    QString s = src;
    int start = s.find( "<br" );
    int end = s.find( "/>" );
    QString br = "";
    QString str = "";
    while ( start != -1 && end != -1 && start < end ) {
        str += s.mid( 0, start );
        br += QString( "<br/>" );
        s = s.mid( end + 2 );
        start = s.find( "<br" );
        end = s.find( "/>" );
    }
    str += s;
    s = str;
    s.replace( QRegExp( "&nbsp", true, false ), QString::null );
    s.replace( QRegExp( ";", true, false ), QString::null );
    if ( s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "" )
        return QString::null;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( s.latin1() );
    QString name = "";
    if ( s == "1" || s == "2" || s == "3" ) {
        name = QString( dir ) + "fileNSS" + QString( flag != 0 ? "Sup" : "Sub" ) + s + ".png";
        if ( QFile::exists( QObject::tr( name.latin1() ) ) ) {
            QString r( "<img src = \"" );
            r = r + name + "\" />";
            r += br;
            return r;
        }
    }
    int w = QApplication::fontMetrics().width( s );
    QPixmap pm( w, 24 );
    pm.fill();
    QPainter p( &pm );
    QFont f = p.font();
    f.setPointSize( 12 );
    p.setFont( f );
    if ( !qApp->activeWindow() )
        p.setPen( QColor( 0, 0, 0 ) );
    else
        p.setPen( qApp->activeWindow()->colorGroup().foreground() );
    if ( flag == 0 )
        p.drawText( 0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s );
    else
        p.drawText( 0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s );
    QString path;
    if ( name == "" ) {
        while ( true ) {
            path = dir + "file" + QString::number( (uint)( rand() * 1000000000 ) ) + ".png";
            if ( !( QFile::exists( QObject::tr( path.latin1() ) ) && QFileInfo( QObject::tr( path.latin1() ) ).isFile() ) )
                break;
        }
    } else
        path = name;
    pm.save( path, "PNG" );
    QString r( "<img src = \"" );
    r = r + path + "\" />";
    r += br;
    return r;
}

// RE: not called.
QString dealHtmlSubSup( QString text, QString dir )
{
    QString str = "";
    QString path = dir;
    int start = text.find( "<sub>" );
    int end = text.find( "</sub>" );
    QString sub = "";
    while ( start != -1 && end != -1 && start + 5 < end ) {
        str += text.left( start );
        sub = text.mid( start + 5, end - start - 5 );
        str += string2img( sub, path, 0 );
        text = text.mid( end + 6 );
        start = text.find( "<sub>" );
        end = text.find( "</sub>" );
    }
    str += text;
    text = str;
    str = "";
    start = text.find( "<sup>" );
    end = text.find( "</sup>" );
    while ( start != -1 && end != -1 && start + 5 < end ) {
        str += text.left( start );
        str += string2img( text.mid( start + 5, end - start - 5 ), path, 1 );
        text = text.mid( end + 6 );
        start = text.find( "<sup>" );
        end = text.find( "</sup>" );
    }
    str += text;
    return str;
}
