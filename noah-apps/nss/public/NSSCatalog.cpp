// The chapters and sections of a package.
#include <iostream>
#include "NSSDriver.h"
#include "NSSPublic.h"

int getChaptersList( NSSDriver *driver, QList<QString> &list )
{
    if ( !driver || !driver->m_bOk )
        return 0;
    NSSDirClass *dir = driver->m_pDir;
    int count = dir->m_iCount;
    for ( int i = 0; i < count; i++ )
        if ( dir->getDirContentSign( i ) != SIGN_NOTES )
            list.append( new QString( dir->getDirName( i ) ) );
    return 1;
}

int getSectionList( NSSDriver *driver, int chapter, QList<QString> &list )
{
    if ( !driver || !driver->m_bOk )
        return 0;
    int total = driver->m_pDir->m_iCount;
    if ( chapter < 0 || chapter >= total )
        return 0;
    driver->cdDir( chapter );
    NSSDirClass *dir = driver->m_pDir;
    int count = dir->m_iCount;
    for ( int i = 0; i < count; i++ ) {
        if ( dir->getDirContentSign( i ) == SIGN_TEST || dir->getDirContentSign( i ) == SIGN_WORD
             || dir->getDirContentSign( i ) == SIGN_LISTEN || dir->getDirContentSign( i ) == SIGN_NOTES )
            continue;
        list.append( new QString( dir->getDirName( i ) ) );
    }
    driver->backDir();
    return 1;
}

// RE: not called.
int getDirList( NSSDriver *driver, QList<QString> &list )
{
    if ( !driver || !driver->m_bOk )
        return 0;
    NSSDirClass *dir = driver->m_pDir;
    int count = dir->m_iCount;
    for ( int i = 0; i < count; i++ ) {
        if ( dir->getDirContentSign( i ) == SIGN_TEST || dir->getDirContentSign( i ) == SIGN_WORD
             || dir->getDirContentSign( i ) == SIGN_LISTEN )
            continue;
        list.append( new QString( dir->getDirName( i ) ) );
    }
    return 1;
}
