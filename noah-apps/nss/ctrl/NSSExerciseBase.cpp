#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <qlayout.h>
#include <qstringlist.h>
#include "NSSAnswerDom.h"
#include "NSSDriver.h"
#include "NSSErrorBookWindget.h"
#include "NSSErrorFile.h"
#include "NSSExerciseBase.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSScoreWidget.h"
#include "NSSStateWidget.h"
#include "NSSThemeHandle.h"

NSSExerciseBase::NSSExerciseBase( QWidget *parent )
    : QWidget( parent )
{
    m_bSaveError = true;
    m_bCollected = false;
    m_pState = 0;
    m_pScore = 0;
    m_state = NOTDONE;
    m_mode = 0;
    m_fullScore = 0;
    m_score = 0;
    m_bookId = 0;
    m_type = 0;
    initUI();
    connect( this, SIGNAL( needSaveAnswer() ), this, SLOT( questionNeedAnswer() ) );
    m_parseType = 0;
}

NSSExerciseBase::~NSSExerciseBase()
{
    delete m_pScore;
}

void NSSExerciseBase::initUI()
{
    setBackgroundColor( white );
    m_pCollect = new NSSPushButton( QPixmap( NSS_PIC( "collect.png" ) ), QPixmap( NSS_PIC( "collect.png" ) ), this );
    connect( m_pCollect, SIGNAL( clicked() ), this, SLOT( clickedcollect() ) );
    m_pCollect->setBackgroundColor( white );
    m_pContent = new QWidget( this );
    m_pContent->setBackgroundColor( white );
    m_pContent->installEventFilter( this );
    m_pState = CreateStateWidget();
    m_pState->hide();

    QHBoxLayout *row = new QHBoxLayout();
    row->addWidget( m_pCollect, 0, AlignLeft | AlignTop );
    row->addSpacing( 6 );
    row->addWidget( m_pContent, 0, AlignLeft | AlignTop );
    row->addStretch();
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->setMargin( 5 );
    layout->addLayout( row );
    layout->addSpacing( 5 );
    layout->addWidget( m_pState, 0, AlignLeft );
    layout->addStretch();
}

NSSStateWidget *NSSExerciseBase::CreateStateWidget()
{
    if ( !m_pState ) {
        m_pState = new NSSStateWidget( this );
        connect( m_pState, SIGNAL( getScore(int,int) ), this, SLOT( getSubjectiveScore(int,int) ) );
    }
    return m_pState;
}

void NSSExerciseBase::setFileaName( const QString &file )
{
    m_fileName = file;
    NSSDriver driver( m_fileName );
    if ( driver.isOpen() ) {
        m_bookId = driver.bookId();
        m_subject = driver.subject();
    }
    if ( m_catalog.length() == 0 )
        return;
}

// Vendor bug: compares without the name of the package.
void NSSExerciseBase::setCatalog( const QString &catalog )
{
    m_catalog = catalog;
    if ( m_fileName.length() ) {
        NSSErrorFile file;
        if ( file.open( QString( NSS_ERRORBOOK_DIR ) + NSS_FAVORITES_FILE, NSSErrorFile::FAVORITES ) ) {
            ErrorSubject item;
            item.subjectId = m_bookId;
            item.typeId = m_subject;
            QStringList list = QStringList::split( "/", m_catalog );
            for ( int i = 0; i < 10; i++ ) {
                if ( i >= (int)list.count() )
                    break;
                item.path[i] = list[i].toInt();
            }
            changeCollectBtState( file.existItem( item ) );
        }
    }
}

void NSSExerciseBase::clickedcollect()
{
    addToCollect();
}

void NSSExerciseBase::addToCollect()
{
    if ( !m_bSaveError )
        return;
    NSSErrorFile file;
    if ( file.open( QString( NSS_ERRORBOOK_DIR ) + NSS_FAVORITES_FILE, NSSErrorFile::FAVORITES ) ) {
        ErrorSubject item;
        item.subjectId = m_bookId;
        item.typeId = m_subject;
        strcpy( item.fileName, m_fileName.latin1() );
        QStringList list = QStringList::split( "/", m_catalog );
        for ( int i = 0; i < 10; i++ ) {
            if ( i >= (int)list.count() )
                break;
            item.path[i] = list[i].toInt();
        }
        if ( !m_bCollected ) {
            int ret = file.AddItem( item, true );
            changeCollectBtState( ret == 0 ? true : ret == errorSubject_WT::Exist );
        } else {
            int ret = file.DelItem( item, true );
            changeCollectBtState( ret == 0 ? false : ret != 4 );
        }
    }
}

void NSSExerciseBase::changeCollectBtState( bool collected )
{
    m_bCollected = collected;
    if ( collected ) {
        m_pCollect->setNormalPixmap( QPixmap( NSS_PIC( "collect_gry.png" ) ) );
        m_pCollect->setHitPixmap( QPixmap( NSS_PIC( "collect_gry.png" ) ) );
    } else {
        m_pCollect->setNormalPixmap( QPixmap( NSS_PIC( "collect.png" ) ) );
        m_pCollect->setHitPixmap( QPixmap( NSS_PIC( "collect.png" ) ) );
    }
}

void NSSExerciseBase::setScore( int score )
{
    m_score = score;
    if ( m_score == 0 ) {
        m_result = WRONG;
        return;
    }
    if ( m_score < m_fullScore ) {
        m_result = HALFRIGHT;
        return;
    }
    if ( m_score == m_fullScore )
        m_result = RIGHT;
}

int NSSExerciseBase::calculateScore()
{
    return m_score;
}

void NSSExerciseBase::setShowCollectButton( bool on )
{
    if ( on )
        m_pCollect->show();
    else
        m_pCollect->hide();
}

void NSSExerciseBase::setSaveError( bool on )
{
    m_bSaveError = on;
    if ( on )
        m_pCollect->show();
    else
        m_pCollect->hide();
}

void NSSExerciseBase::setExamEnabled( bool )
{
}

void NSSExerciseBase::questionNeedAnswer()
{
    saveAnswerFile();
}

void NSSExerciseBase::setParseText( const QString &answer, const QString &parse, int type )
{
    m_parseAnswer = answer;
    m_parse = parse;
    m_parseType = type;
}

void NSSExerciseBase::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void NSSExerciseBase::setExamWidth( int width )
{
    int w = 0;
    if ( !m_pCollect->isHidden() )
        w = m_pCollect->width();
    m_pContent->setFixedWidth( width - w - 12 );
}

bool NSSExerciseBase::eventFilter( QObject *o, QEvent *e )
{
    if ( o == m_pContent && e->type() == QEvent::Resize && m_pScore )
        m_pScore->move( m_pContent->width() * 2 / 3 - m_pScore->width() / 2,
                        m_pContent->height() * 2 / 3 - m_pScore->height() / 2 );
    return QObject::eventFilter( o, e );
}

// The points that the user gives themself.
void NSSExerciseBase::getSubjectiveScore( int score, int type )
{
    if ( NSSPublic::PubIntoType >= INTO_ERRORBOOK && NSSPublic::PubIntoType <= INTO_CALENDAR && m_mode == 1 )
        return;
    setScore( score );
    setStat( FINISHED );
    saveAnswerFile();
    if ( type != 0 )
        addToErrorFile( false );
    emit subjectiveQScore( score );
}

void NSSExerciseBase::setStat( int state )
{
    if ( state < 0 || state >= 3 )
        return;
    if ( state != m_state && state == FINISHED )
        emit stateChanged( FINISHED );
    m_state = (State)state;
    switch ( state ) {
    case NOTDONE:
        if ( m_pState )
            m_pState->hide();
        setExamEnabled( true );
        break;
    case TIPS:
        if ( m_mode == 0 ) {
            setScore( calculateScore() );
            setStat( FINISHED );
            saveAnswerFile();
            setExamEnabled( false );
            addToErrorFile( m_result == RIGHT );
        } else {
            m_pState->setStatMode( 1, m_fullScore, 0, m_parseType );
            m_pState->setParseText( m_parseAnswer, m_parse, m_parseType );
            m_pState->show();
            setExamEnabled( false );
            if ( NSSPublic::PubIntoType >= INTO_ERRORBOOK && NSSPublic::PubIntoType <= INTO_CALENDAR )
                setStat( FINISHED );
            else
                saveAnswerFile();
        }
        break;
    case FINISHED:
        if ( m_mode == 0 )
            m_pState->setStatMode( 0, m_result, 0, m_parseType );
        else {
            if ( NSSPublic::PubIntoType == INTO_ERRORBOOK )
                addToErrorFile( true );
            m_pState->setStatMode( 2, m_fullScore, m_score, m_parseType );
        }
        m_pState->setParseText( m_parseAnswer, m_parse, m_parseType );
        m_pState->show();
        setExamEnabled( false );
        if ( !( NSSPublic::PubIntoType >= INTO_ERRORBOOK && NSSPublic::PubIntoType <= INTO_CALENDAR ) || m_mode != 1 ) {
            if ( !m_pScore )
                m_pScore = new NSSScoreWidget( this );
            m_pScore->setScore( m_result, m_score );
            m_pScore->move( m_pContent->width() * 2 / 3 - m_pScore->width() / 2,
                            m_pContent->height() * 2 / 3 - m_pScore->height() / 2 );
            m_pScore->show();
        }
        if ( NSSPublic::PubIntoType == INTO_ERRORBOOK && m_mode == 1 )
            setScore( m_fullScore );
        break;
    }
}

void NSSExerciseBase::saveAnswerFile()
{
    if ( m_type == TEST_READING || m_type == TEST_LISTENING )
        return;
    if ( NSSPublic::PubIntoType >= INTO_ERRORBOOK && NSSPublic::PubIntoType <= INTO_COLLECTION && m_mode == 1 )
        return;
    if ( NSSPublic::PubIntoType == INTO_EXAM )
        return;
    if ( NSSPublic::PubIntoType == INTO_ERRORBOOK ) {
        NSSErrorFile file;
        if ( file.open( QString( NSS_ERRORBOOK_DIR ) + NSS_ERRORBOOK_FILE, NSSErrorFile::ERRORBOOK ) ) {
            ErrorSubject item;
            item.subjectId = m_bookId;
            item.typeId = m_subject;
            strcpy( item.fileName, m_fileName.latin1() );
            QStringList list = QStringList::split( "/", m_catalog );
            for ( int i = 0; i < 10; i++ ) {
                if ( i >= (int)list.count() )
                    break;
                item.path[i] = list[i].toInt();
            }
            if ( file.existItem( item ) && NSSErrorBookWindget::getRecommend( &item ) == 0 )
                return;
        }
    }
    NSSAnswerDom dom( m_fileName );
    ExamAnswer answer;
    setScore( calculateScore() );
    answer.directory = m_catalog;
    answer.path = m_path;
    answer.type = NSSPublic::PubIntoType;
    answer.answer = m_userAnswer;
    answer.state = m_state;
    answer.score = m_score;
    if ( !dom.addAnswerItem( answer ) )
        NSSLOG( 580, ( "save answer file failed!" ) );
}

void NSSExerciseBase::addToErrorFile( bool right )
{
    if ( !m_bSaveError )
        return;
    if ( ( NSSPublic::PubIntoType == INTO_LEARN || NSSPublic::PubIntoType == INTO_COLLECTION ) && right )
        return;
    if ( NSSPublic::PubIntoType == INTO_CALENDAR || NSSPublic::PubIntoType == INTO_EXAM )
        return;
    if ( NSSPublic::PubIntoType >= INTO_EXAM && NSSPublic::PubIntoType <= INTO_CALENDAR && m_mode == 1 )
        return;
    NSSErrorFile file;
    if ( file.open( QString( NSS_ERRORBOOK_DIR ) + NSS_ERRORBOOK_FILE, NSSErrorFile::ERRORBOOK ) ) {
        ErrorSubject item;
        item.subjectId = m_bookId;
        item.typeId = m_subject;
        strcpy( item.fileName, m_fileName.latin1() );
        QStringList list = QStringList::split( "/", m_catalog );
        for ( int i = 0; i < 10; i++ ) {
            if ( i >= (int)list.count() )
                break;
            item.path[i] = list[i].toInt();
        }
        if ( !file.existItem( item ) ) {
            if ( file.AddItem( item, true ) != 0 )
                NSSLOG( 387, ( "add item to errof file failed" ) );
        } else {
            int recommend = NSSErrorBookWindget::getRecommend( &item );
            if ( recommend == 0 )
                return;
            if ( recommend == 2 && NSSPublic::PubIntoType != INTO_ERRORBOOK && !right ) {
                strcpy( item.fileName, m_fileName.latin1() );
                item.year = QDate::currentDate().year();
                item.month = QDate::currentDate().month();
                item.day = QDate::currentDate().day();
                item.right = 0;
                item.wrong = 0;
                if ( file.modifyItem( item, true ) != 0 )
                    NSSLOG( 418, ( "modify item faild" ) );
            } else if ( recommend == 1 && NSSPublic::PubIntoType == INTO_ERRORBOOK && right ) {
                strcpy( item.fileName, m_fileName.latin1() );
                item.year = QDate::currentDate().year();
                item.month = QDate::currentDate().month();
                item.day = QDate::currentDate().day();
                item.right++;
                item.wrong++;
                if ( file.modifyItem( item, true ) != 0 )
                    NSSLOG( 431, ( "modify item faild" ) );
            }
        }
    }
}
