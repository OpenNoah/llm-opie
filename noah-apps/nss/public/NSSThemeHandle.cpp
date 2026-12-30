// The texts of the questions, taken apart for the widgets.
#include <stdlib.h>
#include <iostream>
#include <vector>
#include <qregexp.h>
#include <qtextcodec.h>
#include "NSSThemeHandle.h"

void NSSThemeHandle::getThemeParse( int type, QString text, void *data )
{
    m_text = text;
    switch ( type ) {
    case TEST_NONE:
    case TEST_JUDGE:
        break;
    case TEST_SINGLE:
    case TEST_MULTI:
        getChooseParse( (STChoose *)data );
        break;
    case TEST_FILL:
        getFillInParse( (STFillTest *)data );
        break;
    case TEST_SUBJECTIVE:
        getMoreFillInParse( (STSubjectiveTest *)data );
        break;
    case TEST_ANSWER:
        getTranslateExerciseParse( (STSubjectiveTest *)data );
        break;
    case TEST_CORRECTION:
        getCorrectionParse( (STCorrectionTest *)data );
        break;
    case TEST_LINE:
    case TEST_LINE_MULTI:
        getLineParse( (STLineTest *)data );
        break;
    case TEST_CLOZE:
        ParseCloze( (STClozeTest *)data );
        break;
    case TEST_WORDSORTING:
        getWordSortingParse( (STWordSorting *)data );
        break;
    case TEST_SENTENCESORTING:
        getSentenceSortingParse( (STWordSorting *)data );
        break;
    }
}

// Where the answer with this letter begins: "B." but not the name of a picture "B.jpg".
#define FIND_OPTION( pos, text, letter )                                                                       \
    int pos = text.find( letter "." );                                                                         \
    {                                                                                                          \
        int pic = text.find( letter ".jpg" );                                                                  \
        if ( pic == -1 )                                                                                       \
            pic = text.find( letter ".gif" );                                                                  \
        if ( pic == -1 )                                                                                       \
            pic = text.find( letter ".png" );                                                                  \
        while ( pic != -1 && pic == pos ) {                                                                    \
            pos++;                                                                                             \
            pic = text.find( letter ".jpg", pos );                                                             \
            if ( pic == -1 )                                                                                   \
                pic = text.find( letter ".gif", pos );                                                         \
            if ( pic == -1 )                                                                                   \
                pic = text.find( letter ".png", pos );                                                         \
            pos = text.find( letter ".", pos );                                                                \
        }                                                                                                      \
    }                                                                                                          \
    if ( pos == -1 )                                                                                           \
        pos = text.find( letter "．" );

void NSSThemeHandle::getChooseParse( STChoose *data )
{
    QString text = m_text;
    QString first = QChar( '\r' );
    first += QString( "A." );
    int pos = text.find( first );
    if ( pos == -1 ) {
        first.replace( 2, 1, QString( "．" ) );
        pos = text.find( first );
    }
    if ( pos == -1 || pos >= (int)text.length() ) {
        data->title = text;
        return;
    }
    data->title = text.left( pos );
    text = text.right( text.length() - pos - 1 );
    QStringList list;
    if ( text.find( "A." ) == -1 )
        text.find( "A．" );
    FIND_OPTION( b, text, "B" )
    if ( b != -1 ) {
        list.append( text.mid( 0, b ) );
        text = text.right( text.length() - b );
        FIND_OPTION( c, text, "C" )
        if ( c != -1 ) {
            list.append( text.mid( 0, c ) );
            text = text.right( text.length() - c );
            FIND_OPTION( d, text, "D" )
            if ( d != -1 ) {
                list.append( text.mid( 0, d ) );
                text = text.right( text.length() - d );
                FIND_OPTION( e, text, "E" )
                if ( e != -1 ) {
                    list.append( text.mid( 0, e ) );
                    text = text.right( text.length() - e );
                    FIND_OPTION( f, text, "F" )
                    if ( f != -1 ) {
                        list.append( text.mid( 0, f ) );
                        list.append( text.right( text.length() - f ) );
                    } else
                        list.append( text );
                } else
                    list.append( text );
            } else
                list.append( text );
        } else
            list.append( text );
    }
    data->options = list;
}

// The words in brackets go into a list, %1 stands for them.
void NSSThemeHandle::getFillInParse( STFillTest *data )
{
    QString text = m_text;
    data->title = "";
    QString rest = text;
    QString begin( "[" );
    QString end( "]" );
    QStringList list = getSplit( text, begin, end );
    int from = rest.find( begin );
    int to = rest.find( end );
    QString str = "";
    while ( from != -1 && to != -1 ) {
        str = str + rest.left( to + 1 ).replace( QRegExp( "\\[" + rest.mid( from + begin.length(), to - from - begin.length() ) + "\\]" ), "%1" );
        rest = rest.right( rest.length() - to - end.length() );
        from = rest.find( begin );
        to = rest.find( end );
    }
    data->text = str + rest;
    data->words = list;
}

void NSSThemeHandle::getMoreFillInParse( STSubjectiveTest *data )
{
    QString s = " " + m_text + " ";
    QStringList list = QStringList::split( "_", s );
    QString text = list.join( "%1" );
    data->text = text.stripWhiteSpace();
    data->count = text.contains( "%1" );
}

void NSSThemeHandle::getTranslateExerciseParse( STSubjectiveTest *data )
{
    data->text = m_text;
}

void NSSThemeHandle::getCorrectionParse( STCorrectionTest *data )
{
    QString text = m_text;
    QStringList list = QStringList::split( QChar( '\r' ), text + " " );
    data->lines = list;
}

// Each line with "&&" has a thing of the left and one or more of the right side.
void NSSThemeHandle::getLineParse( STLineTest *data )
{
    QString text = m_text;
    data->title = "";
    QStringList lines = QStringList::split( QChar( '\r' ), text );
    QStringList left;
    QStringList right;
    QStringList::Iterator it;
    for ( it = lines.begin(); it != lines.end(); ++it ) {
        if ( ( *it ).find( "&&" ) == -1 && ( *it ).stripWhiteSpace() != "" )
            data->title = ( *it ).stripWhiteSpace();
        else {                                  // vendor: an empty line too, as an empty pair
            QStringList parts = QStringList::split( "&&", *it );
            int i = 0;
            QString answer = "";
            for ( QStringList::Iterator it2 = parts.begin(); it2 != parts.end(); ++it2, i++ ) {
                if ( i == 0 ) {
                    left.append( ( *it2 ).stripWhiteSpace() );
                    answer = answer + ( *it2 ).stripWhiteSpace() + "\t——\t";
                } else {
                    right.append( ( *it2 ).stripWhiteSpace() );
                    answer = answer + ( *it2 ).stripWhiteSpace() + "\t|\t";
                }
            }
            answer = answer.left( answer.length() - 3 );
            data->answers.append( answer );
            parts.clear();
        }
    }
    int n = 0;
    for ( it = left.begin(); it != left.end(); ++it ) {
        QStringList item;
        item << "<" + QString::number( n ) + ">" << *it;
        data->left.append( item );
        n++;
    }
    QStringList mixed = getNewList( right );
    n = mixed.count() + n;
    for ( it = mixed.begin(); it != mixed.end(); it++ ) {
        n--;
        QStringList item;
        item << "<" + QString::number( n ) + ">" << *it;
        data->right.append( item );
    }
}

void NSSThemeHandle::ParseCloze( STClozeTest *data )
{
    if ( !data )
        return;
    QString text = m_text;
    int pos = text.find( "%%%" );
    if ( pos == -1 )
        return;
    QString main = text.left( pos );
    QString options = text.mid( pos );
    data->text = main.replace( QRegExp( "%%[0-9]+%%" ), "%1" );
    data->text = main.replace( QRegExp( "%%" ), "%" );
    QStringList list = QStringList::split( QString( "%%%" ), QTextCodec::codecForName( "GBK" )->toUnicode( options.stripWhiteSpace().latin1() ) );
    for ( unsigned int i = 0; i < list.count(); i++ ) {
        QStringList item = QStringList::split( QChar( '\r' ), list[i].stripWhiteSpace() );
        data->options.append( item );
    }
}

void NSSThemeHandle::getWordSortingParse( STWordSorting *data )
{
    QString text = m_text;
    data->title = "";
    QStringList list = QStringList::split( QString( " " ), text );
    QStringList words;
    for ( QStringList::Iterator it = list.begin(); it != list.end(); it++ ) {
        QString word = *it;
        word = word.stripWhiteSpace();
        word = word.replace( QRegExp( "\\." ), "" );
        words.append( word );
    }
    data->words = words;
}

void NSSThemeHandle::getSentenceSortingParse( STWordSorting *data )
{
    QString text = m_text;
    data->title = "";
    QStringList list = QStringList::split( QChar( '\r' ), text );
    data->words = list;
}

// What stands between the two marks.
QStringList NSSThemeHandle::getSplit( QString text, QString begin, QString end )
{
    QStringList list;
    QString str = text;
    int from = str.find( begin );
    int to = str.find( end );
    while ( from != -1 && to != -1 ) {
        list.append( str.mid( begin.length() + from, to - from - begin.length() ) );
        str = str.right( str.length() - to - end.length() );
        from = str.find( begin );
        to = str.find( end );
    }
    return list;
}

// The list in another order.
QStringList NSSThemeHandle::getNewList( QStringList list )
{
    int count = list.count();
    QString array[count];
    int i = 0;
    for ( QStringList::Iterator it = list.begin(); it != list.end(); ++it )
        array[i++] = *it;
    QString tmp;
    for ( i = 0; i < count; i++ ) {
        int n = rand() % count;
        tmp = array[i];
        array[i] = array[n];
        array[n] = tmp;
    }
    QStringList result;
    for ( i = 0; i < count; i++ )
        result.append( array[i] );
    return result;
}

// 1: a thing of the left side has several of the right side.
int NSSThemeHandle::getLineType( QString text )
{
    QString content = text;
    QStringList list = QStringList::split( QChar( '\r' ), content );
    for ( QStringList::Iterator it = list.begin(); it != list.end(); it++ ) {
        if ( ( *it ).contains( "&&" ) == 1 )
            break;
        if ( ( *it ).contains( "&&" ) > 1 )
            return 1;
    }
    return 0;
}

// RE: not called. The numbers between two 0x11.
bool NSSThemeHandle::getAddrList( std::vector<int> &addr, QString text )
{
    int start = text.find( QChar( 0x11 ) );
    int end = text.find( QChar( 0x11 ), start + 1 );
    QString str = "";
    if ( start >= 0 && start < end ) {
        QString number;
        while ( start >= 0 && start < end ) {
            int value = atoi( text.mid( start + 1, end - start - 1 ).latin1() );
            addr.push_back( value );
            start = text.find( QChar( 0x11 ), end + 1 );
            end = text.find( QChar( 0x11 ), start + 1 );
        }
        return true;
    }
    return false;
}
