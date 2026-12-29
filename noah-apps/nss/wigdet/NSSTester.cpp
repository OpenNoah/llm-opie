#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qbitmap.h>
#include <qimage.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSAnswerDom.h"
#include "NSSCalendarDom.h"
#include "NSSDriver.h"
#include "NSSErrorBookWindget.h"
#include "NSSErrorFile.h"
#include "NSSExerciseBase.h"
#include "NSSFillTest.h"
#include "NSSManuscriptDlg.h"
#include "NSSMedalDom.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include <qpe/noahfileops.h>       // host builds
#include "NSSTester.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"
#include "mynmqtextview.h"

#define NSS_TMP     QString( "/tmp/nss" )
#define NSS_TESTER  ( NSS_TMP + "/tester/" )

NSSTipsDlg::NSSTipsDlg( QWidget *parent, const char *name )
    : NSSQDialog( parent, name, true, WType_TopLevel )
{
    initUI();
}

void NSSTipsDlg::initUI()
{
    m_back = QPixmap( NSS_PIC( "tester_tips_back.png" ) );
    QBitmap mask;
    setBackgroundPixmap( m_back );
    mask.convertFromImage( m_back.convertToImage().createAlphaMask() );
    setMask( QBitmap( mask ) );
    setFixedSize( m_back.size() );
    m_x = ( NSSPublic::getDesktopSize().width() - m_back.width() ) / 2;
    m_y = ( NSSPublic::getDesktopSize().height() - m_back.height() ) / 2;
    move( m_x, m_y );
    m_pView = new MyNMQTextView( this );
    m_pView->setLineWidth( 0 );
    m_pView->setMargin( 0 );
    m_pView->setTextFormat( RichText );
    m_pView->setBackgroundColor( white );
    m_pView->setFixedSize( m_back.width() - 18, m_back.height() - 45 );
    m_pView->move( 10, 10 );
    m_pView->setHScrollBarMode( QScrollView::AlwaysOff );
    m_pView->setPaper( QBrush( white ) );
    m_pOk = new NSSPushButton( this );
    QPixmap ok( NSS_PIC( "tester_tips_ok.png" ) );
    m_pOk->setNormalPixmap( ok );
    m_pOk->setHitPixmap( QPixmap( NSS_PIC( "tester_tips_ok_hit.png" ) ) );
    m_pOk->setFixedSize( ok.size() );
    m_pOk->move( ( m_back.width() - ok.width() ) / 2, m_back.height() - ok.height() - 6 );
    connect( m_pOk, SIGNAL( clicked() ), this, SLOT( close() ) );
}

void NSSTipsDlg::setText( QString text )
{
    text.replace( QRegExp( QChar( '\r' ) ), tr( "<br>" ) );
    m_pView->setText( tr( NSSPublic::setImageContent( QTextCodec::codecForName( "GBK" )->fromUnicode( text ), m_pView ).latin1() ) );
    m_pView->show();
}

void NSSTipsDlg::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape || e->key() == Key_Enter )
        QDialog::close();
}

bool NSSTipsDlg::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

NSSTipsDlg::~NSSTipsDlg()
{
    releaseKeyboard();
}

NSSTester::NSSTester( int mode, NSSDriver *driver, QWidget *parent, const char *name )
    : NSSQDialog( parent, name )
{
    if ( mode == EXERCISE )
        setName( "testwindow" );
    else
        setName( "testmorewindow" );
    m_errors.setAutoDelete( true );
    m_pDriver = driver;
    DELETEDIR( NSS_TESTER );
    initUI();
}

void NSSTester::initUI()
{
    CREATEDIR( NSS_TESTER );
    m_bAllCaptured = false;
    m_dueCount = 0;
    m_state = 0;
    m_pLayout = 0;
    m_handId = 0;
    m_oldScore = 0;
    m_rightCount = 0;
    m_mode = EXERCISE;
    m_single = 0;
    m_captured = 0;
    m_pExercise = 0;
    m_current = 0;
    m_name = "";
    m_score = 0;
    setBackgroundColor( white );
    m_pTime = new QTime;
    m_pTime->start();
    QWidget *top = new QWidget( this );
    top->setBackgroundPixmap( QPixmap( NSS_PIC( "tester_back_top.png" ) ) );
    top->setFixedSize( QPixmap( NSS_PIC( "tester_back_top.png" ) ).size() );
    m_pTitle = new MyCDQLabel( top );
    m_pTitle->setFixedWidth( 200 );
    m_pTitle->setBackgroundPixmap( QPixmap( NSS_PIC( "tester_back_top.png" ) ) );
    m_pTitle->setBackgroundOrigin( WindowOrigin );
    m_pTitle->setTextFormat( RichText );
    m_pTitle->setAlignment( AlignVCenter );
    QPalette pal( m_pTitle->palette() );
    pal.setColor( QColorGroup::Text, white );
    m_pTitle->setPalette( pal );
    m_pHelp = new NSSPushButton( top );
    m_pHelp->setNormalPixmap( QPixmap( NSS_PIC( "tester_help.png" ) ) );
    m_pHelp->setHitPixmap( QPixmap( NSS_PIC( "tester_help_hit.png" ) ) );
    m_pClose = new NSSPushButton( top );
    m_pClose->setNormalPixmap( QPixmap( NSS_PIC( "tester_close.png" ) ) );
    m_pClose->setHitPixmap( QPixmap( NSS_PIC( "tester_close_hit.png" ) ) );
    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->addSpacing( 10 );
    topRow->addWidget( m_pTitle );
    topRow->addStretch();
    topRow->addWidget( m_pHelp );
    topRow->addWidget( m_pClose );
    topRow->addSpacing( 5 );
    QVBoxLayout *topLayout = new QVBoxLayout( top );
    topLayout->addLayout( topRow );
    topLayout->addStretch();
    QWidget *bottom = new QWidget( this );
    bottom->setBackgroundPixmap( QPixmap( NSS_PIC( "tester_back_bot.png" ) ) );
    bottom->setFixedSize( QPixmap( NSS_PIC( "tester_back_bot.png" ) ).size() );
    m_pManuscript = new NSSPushButton( bottom );
    m_pManuscript->setNormalPixmap( QPixmap( NSS_PIC( "tester_manuscript.png" ) ) );
    m_pManuscript->setHitPixmap( QPixmap( NSS_PIC( "tester_manuscript_hit.png" ) ) );
    m_pTips = new NSSPushButton( bottom );
    m_pTips->setNormalPixmap( QPixmap( NSS_PIC( "tester_tips.png" ) ) );
    m_pTips->setHitPixmap( QPixmap( NSS_PIC( "tester_tips_hit.png" ) ) );
    m_pSubmit = new NSSPushButton( bottom );
    m_pNext = new NSSPushButton( bottom );
    m_pComplete = new NSSPushButton( bottom );
    m_pComplete->setNormalPixmap( QPixmap( NSS_PIC( "tester_complete.png" ) ) );
    m_pComplete->setHitPixmap( QPixmap( NSS_PIC( "tester_complete_hit.png" ) ) );
    connect( m_pComplete, SIGNAL( clicked() ), this, SLOT( complete() ) );
    m_pComplete->hide();
    QHBoxLayout *bottomRow = new QHBoxLayout();
    bottomRow->addSpacing( 10 );
    bottomRow->addWidget( m_pManuscript );
    bottomRow->addSpacing( 10 );
    bottomRow->addWidget( m_pTips );
    bottomRow->addStretch();
    bottomRow->addWidget( m_pSubmit );
    bottomRow->addStretch();
    bottomRow->addSpacing( 50 );
    bottomRow->addWidget( m_pComplete );
    bottomRow->addWidget( m_pNext );
    bottomRow->addSpacing( 10 );
    QVBoxLayout *bottomLayout = new QVBoxLayout( bottom );
    bottomLayout->addSpacing( 2 );
    bottomLayout->addLayout( bottomRow );
    connect( m_pHelp, SIGNAL( clicked() ), this, SLOT( help() ) );
    connect( m_pClose, SIGNAL( clicked() ), this, SLOT( close() ) );
    connect( m_pManuscript, SIGNAL( clicked() ), this, SLOT( showManuscript() ) );
    connect( m_pTips, SIGNAL( clicked() ), this, SLOT( showTips() ) );
    connect( m_pSubmit, SIGNAL( clicked() ), this, SLOT( submit() ) );
    connect( m_pNext, SIGNAL( clicked() ), this, SLOT( nextQuestion() ) );
    m_pScrollView = new QScrollView( this );
    m_pScrollView->setFrameShape( QFrame::NoFrame );
    m_pScrollView->setVScrollBarMode( QScrollView::Auto );
    m_pScrollView->setHScrollBarMode( QScrollView::AlwaysOff );
    m_pContent = new QWidget( m_pScrollView->viewport() );
    m_pContent->setMinimumHeight( 40 );
    m_pScrollView->addChild( m_pContent );
    m_pContent->setBackgroundColor( white );
    m_pScrollView->viewport()->setBackgroundColor( white );
    m_pContent->installEventFilter( this );
    m_pContent->setFixedWidth( NSSPublic::getDesktopSize().width() - 16 );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( top );
    layout->addWidget( m_pScrollView );
    layout->addWidget( bottom );
}

void NSSTester::initData( int state, int mode, QString path )
{
    m_state = state;
    m_mode = (Mode)mode;
    if ( mode == EXERCISE ) {
        m_pTitle->setText( tr( "精选同步训练" ) );
        initBtn( 0 );
    }
    else if ( mode == MOREEXERCISE ) {
        m_pTitle->setText( tr( "更多训练" ) );
        initBtn( 1 );
    }
    else if ( mode == STUDY ) {
        m_pTitle->setText( tr( "同步学习" ) );
        initBtn( 0 );
    }
    m_single = 0;
    QString dir( path );
    if ( m_pDriver ) {
        m_pDriver->cdDirIndexAbsPath( dir );
        int number = m_pDriver->m_iIndex;
        int mark = m_pDriver->m_pDir->getDirMark( number );
        if ( mark == 2 ) {
            if ( m_pDriver->m_pDir->getDirContentSign( number ) == 0x70 ) {
                int count = m_pDriver->m_pContentDir->m_iTestCount;
                for ( int i = 0; i < count; i++ ) {
                    m_pDriver->setReadTest( i );
                    setDataList( m_pDriver->m_pTest, m_pDriver->getFile(), m_pDriver->getIndexPwd(),
                                 m_pDriver->getIndexPwd() + "/" + QString::number( i ), m_pDriver->m_iSubject, getTestScore( count, i ),
                                 100, m_pDriver->m_iBookId, 0 );
                }
            }
        }
        else if ( mark == -1 ) {
            int count = m_pDriver->m_pContentDir->m_iTestCount;
            for ( int i = 0; i < count; i++ ) {
                m_pDriver->setReadTest( i );
                setDataList( m_pDriver->m_pTest, m_pDriver->getFile(), m_pDriver->getIndexPwd(),
                             m_pDriver->getIndexPwd() + "/" + QString::number( i ), m_pDriver->m_iSubject, getTestScore( count, i ), 100,
                             m_pDriver->m_iBookId, 0 );
            }
        }
        m_pDriver->cdDirIndexAbsPath( dir );
    }
    if ( m_data.count() != 0 ) {
        m_current = 0;
        if ( m_single == 0 && m_mode == EXERCISE && m_state == 0 ) {
            ExamAnswer answer;
            NSSAnswerDom answers( m_data.at( 0 )->file );
            m_oldScore = answers.getAnswerScore( m_data.at( 0 )->path );
            for ( int i = 0; i < (int)m_data.count(); i++ ) {
                answer.directory = m_data.at( i )->directory;
                answer.path = m_data.at( i )->path;
                if ( answers.getAnswerItem( answer ) && answer.state == 2 )
                    m_data.at( i )->state = answer.state;
            }
            for ( int i = 0; i < (int)m_data.count(); i++ ) {
                answer.directory = m_data.at( i )->directory;
                answer.path = m_data.at( i )->path;
                if ( !answers.getAnswerItem( answer ) ) {
                    m_current = i;
                    break;
                }
                if ( answer.state != 2 ) {
                    m_current = i;
                    break;
                }
                if ( answer.score == m_data.at( i )->fullScore )
                    m_rightCount++;
            }
        }
        else
            m_current = 0;
        loadData( m_current );
    }
}

void NSSTester::loadOneData( int state, int mode, QString path, int index )
{
    m_state = state;
    m_single = 1;
    m_mode = (Mode)mode;
    m_current = index;
    QString dir( path );
    if ( m_mode == EXERCISE ) {
        m_pTitle->setText( tr( "精选同步训练" ) );
        initBtn( 0 );
    }
    else {
        m_pTitle->setText( tr( "更多训练" ) );
        initBtn( 1 );
    }
    if ( m_pDriver ) {
        m_pDriver->cdDirIndexAbsPath( dir );
        int number = m_pDriver->m_iIndex;
        int mark = m_pDriver->m_pDir->getDirMark( number );
        if ( mark == 2 ) {
            if ( m_pDriver->m_pDir->getDirContentSign( number ) == 0x70 ) {
                int count = m_pDriver->m_pContentDir->m_iTestCount;
                if ( index <= count - 1 && index >= 0 ) {
                    m_pDriver->setReadTest( index );
                    setDataList( m_pDriver->m_pTest, m_pDriver->getFile(), m_pDriver->getIndexPwd(),
                                 m_pDriver->getIndexPwd() + "/" + QString::number( index ), m_pDriver->m_iSubject,
                                 getTestScore( count, index ), 100, m_pDriver->m_iBookId, 0 );
                }
            }
        }
        else if ( mark == -1 ) {
            int count = m_pDriver->m_pContentDir->m_iTestCount;
            if ( index <= count - 1 && index >= 0 ) {
                m_pDriver->setReadTest( index );
                setDataList( m_pDriver->m_pTest, m_pDriver->getFile(), m_pDriver->getIndexPwd(),
                             m_pDriver->getIndexPwd() + "/" + QString::number( index ), m_pDriver->m_iSubject,
                             getTestScore( count, index ), 100, m_pDriver->m_iBookId, 0 );
            }
        }
        m_pDriver->cdDirIndexAbsPath( dir );
    }
    if ( m_state == 0 ) {
        ExamAnswer answer;
        NSSAnswerDom answers( m_data.at( 0 )->file );
        m_oldScore = answers.getAnswerScore( m_data.at( 0 )->path );
    }
    loadData( 0 );
}

void NSSTester::chooseRight()
{
    if ( m_data.count() )
        m_data.at( m_current );
    m_current++;
    if ( m_data.count() ) {
        if ( m_current > (int)m_data.count() - 1 )
            m_current = 0;
        loadData( m_current );
    }
}

void NSSTester::chooseError()
{
    if ( m_data.count() )
        m_data.at( m_current );
    m_current++;
    if ( m_data.count() ) {
        if ( m_current > (int)m_data.count() - 1 )
            m_current = 0;
        loadData( m_current );
    }
}

void NSSTester::nextQuestion()
{
    getNewScore();
    m_pManuscript->show();
    m_pTips->show();
    m_pSubmit->show();
    m_pNext->hide();
    m_current++;
    if ( m_current >= (int)m_data.count() )
        return;
    if ( m_data.count() == 0 )
        return;
    if ( m_single == 0 && m_mode == EXERCISE ) {
        if ( m_state == 0 ) {
            int done = 0;
            if ( m_current >= 0 ) {
                ExamAnswer answer;
                NSSAnswerDom answers( m_data.at( m_current )->file );
                for ( done = 0; done < (int)m_data.count(); done++ ) {
                    answer.path = m_data.at( done )->path;
                    answer.directory = m_data.at( done )->directory;
                    if ( !answers.getAnswerItem( answer ) ) {
                        if ( m_current <= done )
                            m_current = done;
                        break;
                    }
                    if ( answer.state != 2 ) {
                        if ( m_current <= done )
                            m_current = done;
                        break;
                    }
                }
            }
            loadData( m_current );
            if ( done == (int)m_data.count() && m_current == done - 1 && m_data.at( m_current )->state == 2 ) {
                m_pSubmit->hide();
                m_pNext->hide();
                m_pComplete->show();
            }
        }
        else {
            loadData( m_current );
            if ( m_current == (int)m_data.count() - 1 ) {
                m_pSubmit->hide();
                m_pNext->hide();
                m_pComplete->show();
            }
        }
    }
    else
        loadData( m_current );
}

// Questions from the error book or the favourites, out of many packages.
void NSSTester::setTestList( QList<ErrorSubject> list )
{
    initBtn( 0 );
    if ( NSSPublic::PubIntoType == INTO_ERRORBOOK ) {
        m_mode = ERRORBOOK;
        m_pTitle->setText( tr( "错题训练" ) );
        NSSErrorFile file;
        unsigned int counts[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        if ( !file.open( QString( NSS_SETTINGS ) + "/errorbook.dat", NSSErrorFile::ERRORBOOK ) )
            printf( "open Error file  failed\n" );
        else if ( !file.getOvercomeCount( counts ) )
            printf( "get Error count  failed\n" );
        else {
            for ( int i = 0; i < 9; i++ ) {
                if ( counts[i] )
                    m_dueCount += counts[i];
            }
        }
    }
    else {
        m_mode = COLLECTION;
        m_pTitle->setText( tr( "收藏试题训练" ) );
    }
    m_errors = list;
    for ( int i = 0; i < (int)m_errors.count(); i++ ) {
        NSSDriver driver( m_errors.at( i )->fileName );
        QString path;
        for ( int j = 0; j < 10; j++ ) {
            if ( m_errors.at( i )->path[j] == -1 )
                break;
            path += "/";
            path += QString::number( m_errors.at( i )->path[j] );
        }
        if ( driver.isOpen() ) {
            if ( driver.cdDirIndexAbsPath( path.left( path.length() - 2 ) ) ) {
                int count = driver.m_pContentDir->m_iTestCount;
                int total = 0;
                for ( int j = 0; j < count; j++ ) {
                    driver.setReadTest( j );
                    total += driver.m_pTest->m_iScore;
                }
                int index = path.right( 1 ).toInt();
                driver.setReadTest( index );
                NSSTestClass *test = driver.m_pTest;
                if ( total == 0 )
                    setDataList( test, m_errors.at( i )->fileName, path.left( path.length() - 2 ), path, driver.m_iSubject,
                                 getTestScore( count, index ), 100, driver.m_iBookId, 0 );
                else
                    setDataList( test, m_errors.at( i )->fileName, "/#", path, driver.m_iSubject, test->m_iScore, total, driver.m_iBookId, 1 );
                driver.cdDirIndexAbsPath( path.left( path.length() - 2 ) );
            }
        }
    }
    loadData( 0 );
}

void NSSTester::loadData( int index )
{
    m_pManuscript->show();
    m_pTips->hide();
    m_pSubmit->show();
    m_pNext->hide();
    if ( m_data.count() == 0 )
        return;
    if ( index >= 0 && index < (int)m_data.count() ) {
        int type = m_data.at( index )->type;
        if ( type == TEST_NONE ) {
            m_pSubmit->hide();
            m_pNext->show();
            NMMessageDialog::information( this, tr( ( "题号为" + QString::number( m_current + 1 ) + "的试题类型不存在!" ).latin1() ), 3000,
                                          220, 124 );
            return;
        }
        m_pContent->setUpdatesEnabled( false );
        if ( m_pExercise ) {
            delete m_pExercise;
            m_pExercise = 0;
        }
        m_pContent->resize( NSSPublic::getDesktopSize().width() - 16, m_pScrollView->viewport()->height() );
        m_pExercise = NSSPublic::CreateExerciseByID( type, m_pContent, false );
        m_pExercise->setExamWidth( m_pContent->width() );
        m_pExercise->installEventFilter( this );
        NSSThemeHandle handle;
        if ( type == TEST_SINGLE ) {
            STChoose *data = new STChoose;
            handle.getThemeParse( TEST_SINGLE, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (单选) " + data->title;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_MULTI ) {
            STChoose *data = new STChoose;
            handle.getThemeParse( TEST_MULTI, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (多选) " + data->title;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_LINE || type == TEST_LINE_MULTI ) {
            STLineTest *data = new STLineTest;
            handle.getThemeParse( type, m_data.at( index )->text, data );
            if ( data->title != "" )
                data->title = QString::number( m_current + 1 ) + "." + data->title;
            else
                data->title = QString::number( m_current + 1 ) + ". (连线) " + data->title;
            m_data.at( index )->answer = data->answers.join( "<br>" ) + "<br>";
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_JUDGE ) {
            STJudge *data = new STJudge;
            data->title = QString::number( m_current + 1 ) + ". (判断) " + m_data.at( index )->text;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_FILL ) {
            STFillTest *data = new STFillTest;
            handle.getThemeParse( TEST_FILL, m_data.at( index )->text, data );
            data->text = QString::number( m_current + 1 ) + ". (填空) " + data->text;
            m_data.at( index )->answer = data->words.join( " 、 " );
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_CLOZE ) {
            STClozeTest *data = new STClozeTest;
            handle.getThemeParse( TEST_CLOZE, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (完形填空) " + data->title;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_WORDSORTING ) {
            STWordSorting *data = new STWordSorting;
            handle.getThemeParse( TEST_WORDSORTING, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (排词成句) " + data->title;
            m_data.at( index )->answer = data->words.join( " 、 " );
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_SENTENCESORTING ) {
            STWordSorting *data = new STWordSorting;
            handle.getThemeParse( TEST_SENTENCESORTING, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (排序) " + data->title;
            m_data.at( index )->answer = data->words.join( "<br>" );
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_SUBJECTIVE ) {
            STSubjectiveTest *data = new STSubjectiveTest;
            handle.getThemeParse( TEST_SUBJECTIVE, m_data.at( index )->text, data );
            data->text = QString::number( m_current + 1 ) + ". (填空) " + data->text;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_ANSWER ) {
            STSubjectiveTest *data = new STSubjectiveTest;
            handle.getThemeParse( TEST_ANSWER, m_data.at( index )->text, data );
            data->text = m_data.at( index )->text;
            data->text = QString::number( m_current + 1 ) + ". (解答) " + data->text;
            m_pExercise->setContent( data );
            delete data;
        }
        else if ( type == TEST_CORRECTION ) {
            STCorrectionTest *data = new STCorrectionTest;
            handle.getThemeParse( TEST_CORRECTION, m_data.at( index )->text, data );
            data->title = QString::number( m_current + 1 ) + ". (改错) " + data->title;
            m_pExercise->setContent( data );
            delete data;
        }
        m_pExercise->m_type = type;
        m_pExercise->setFileaName( m_data.at( index )->file );
        m_pExercise->m_path = m_data.at( index )->path;
        m_pExercise->setCatalog( m_data.at( index )->directory );
        m_pExercise->setAnwserstring( m_data.at( index )->answer );
        m_pExercise->setParseText( m_data.at( index )->answer, m_data.at( index )->parse, m_mode );
        m_pExercise->setOriginalScore( m_data.at( index )->fullScore );
        if ( m_mode == STUDY )
            m_pExercise->setExamEnabled( false );
        ExamAnswer answer;
        answer.path = m_data.at( index )->path;
        answer.directory = m_data.at( index )->directory;
        NSSAnswerDom answers( m_data.at( index )->file );
        if ( answers.getAnswerItem( answer ) && m_mode == EXERCISE ) {
            m_pExercise->setUserAnswer( answer.answer );
            m_pExercise->setScore( answer.score );
            m_pExercise->setStat( answer.state );
            m_data.at( index )->state = answer.state;
        }
        m_pExercise->show();
        if ( m_pLayout ) {
            delete m_pLayout;
            m_pLayout = 0;
        }
        m_pLayout = new QVBoxLayout( m_pContent );
        m_pLayout->addWidget( m_pExercise );
        m_pLayout->addStretch();
        if ( m_data.at( index )->tips.stripWhiteSpace() != "" )
            m_pTips->show();
        if ( m_mode == STUDY || m_state == 2 ) {
            m_pTips->hide();
            m_pManuscript->hide();
            m_pSubmit->hide();
            if ( m_data.count() >= 2 ) {
                m_pNext->show();
                if ( index == (int)m_data.count() - 1 ) {
                    m_pNext->hide();
                    m_pComplete->show();
                }
            }
            else
                m_pNext->hide();
        }
        else if ( m_data.at( index )->state == 1 || m_data.at( index )->state == 2 ) {
            m_pTips->hide();
            m_pManuscript->hide();
            m_pSubmit->hide();
            if ( m_data.count() >= 2 ) {
                m_pNext->show();
                int done = 0;
                for ( int i = 0; i < (int)m_data.count(); i++ ) {
                    answer.path = m_data.at( i )->path;
                    answer.directory = m_data.at( i )->directory;
                    NSSAnswerDom each( m_data.at( i )->file );
                    if ( !each.getAnswerItem( answer ) )
                        break;
                    if ( answer.state == 2 )
                        done++;
                }
                if ( (int)m_data.count() - 1 == done ) {
                    m_pNext->hide();
                    m_pComplete->show();
                }
            }
            else
                m_pNext->hide();
        }
        else if ( m_data.at( index )->state == 0 ) {
        }
    }
    m_pContent->setUpdatesEnabled( true );
    m_pContent->update();
}

void NSSTester::setDataList( NSSTestClass *test, QString file, QString path, QString directory, int subject, int fullScore,
                             int totalScore, int bookId, int subQuestion )
{
    int type = test->m_iType;
    TesterData *data = new TesterData;
    data->text = test->getTestMain( NSS_TESTER );
    data->tips = test->getTestContent( NSS_TESTER );
    data->answer = test->getTestAnswer( NSS_TESTER );
    data->parse = test->getTestParse( NSS_TESTER );
    data->fullScore = fullScore;
    data->file = file;
    data->path = path;
    data->directory = directory;
    data->bookId = bookId;
    data->subject = subject;
    data->totalScore = totalScore;
    data->subQuestion = subQuestion;
    NSSThemeHandle handle;
    if ( type == 6 )
        data->type = TEST_SINGLE;
    else if ( type == 12 )
        data->type = TEST_MULTI;
    else if ( type == 33 ) {
        if ( handle.getLineType( data->text ) == 0 )
            data->type = TEST_LINE;
        else
            data->type = TEST_LINE_MULTI;
    }
    else if ( type == 36 )
        data->type = TEST_JUDGE;
    else if ( type == 45 )
        data->type = TEST_FILL;
    else if ( type == 49 )
        data->type = TEST_CLOZE;
    else if ( type == 288 )
        data->type = TEST_CORRECTION;
    else if ( type == 1000 ) {
        data->type = TEST_WORDSORTING;
        data->answer = data->text;
    }
    else if ( type == 1001 )
        data->type = TEST_SENTENCESORTING;
    else if ( type == 1002 )
        data->type = TEST_SUBJECTIVE;
    else if ( type == 39 )
        data->type = TEST_ANSWER;
    else
        data->type = TEST_NONE;
    m_data.append( data );
}

// RE: not called.
QPixmap NSSTester::getPixmap( const QString &name )
{
    return QPixmap( NSS_PIC( name + ".png" ) );
}

NSSTester::~NSSTester()
{
    NSSErrorFile::saveErrorList();
    if ( m_mode == ERRORBOOK || m_mode == COLLECTION ) {
        NSSAnswerDom( "" ).saveAllAnswerList( true );
    }
    else if ( m_state == 0 ) {
        NSSAnswerDom( "" ).saveAllAnswerList( false );
    }
    DELETEDIR( NSS_TESTER );
    if ( m_mode == MOREEXERCISE ) {
        QString key = QString::number( m_pDriver->m_iBookId ) + m_pDriver->getIndexPwd();
        key = key.replace( QRegExp( "\\/" ), "#" );
#ifdef NOAH_HOST_ROOTFS
        // Vendor bug: "1#1*" is 1#10's too
        noahRemoveAll( QString( NSS_SETTINGS ) + "/imgs/" + key + "#" );
        noahRemoveAll( QString( NSS_SETTINGS ) + "/imgs/" + key + "_" );
#else
        QString cmd = "rm  -rf " + ( QString( NSS_SETTINGS ) + "/imgs/" ) + key + "*";
        system( cmd.latin1() );
#endif
    }
    if ( m_mode == ERRORBOOK ) {
        if ( m_data.count() ) {
            for ( int i = 0; i < (int)m_data.count(); i++ ) {
                NSSAnswerDom answers( m_data.at( i )->file );
                int score = answers.getAnswerScore( m_data.at( i )->path );
                if ( score == m_data.at( i )->totalScore ) {
                    NSSMedalDom medal;
                    medal.addMedalItem( m_data.at( i )->bookId, m_data.at( i )->path, NSSMedalDom::AWARD, 1 );
                }
            }
        }
    }
    if ( m_pTime ) {
        int minutes;
        if ( m_pTime->elapsed() >= 30000 && m_pTime->elapsed() < 60000 )
            minutes = 1;
        else
            minutes = m_pTime->elapsed() / 60000;
        getNewScore();
        int integral = calculateIntegral( minutes );
        if ( m_mode == EXERCISE || m_mode == MOREEXERCISE || m_mode == STUDY ) {
            RZCalendarContent item;
            item.time = minutes;
            QString text( "" );
            if ( m_pDriver )
                m_name = m_pDriver->getPwd();
            if ( m_name != "" ) {
                m_name = m_name.replace( QRegExp( "/精选同步训练" ), "" );
                m_name = m_name.replace( QRegExp( "/更多训练" ), "" );
                if ( m_mode == EXERCISE )
                    m_name = m_name.replace( QRegExp( "/同步训练" ), "》 精选同步训练" );
                else
                    m_name = m_name.replace( QRegExp( "/同步训练" ), "》 更多练习" );
            }
            QStringList list = QStringList::split( "/", " " + m_name + " " );
            if ( (int)list.count() >= 2 ) {
                QString name( "" );
                // Vendor bug: with two parts there is no list[2].
#ifndef __mips__
                if ( list.count() < 3 )
                    list.append( "" );
#endif
                if ( list[2].stripWhiteSpace().find( "》" ) == -1 )
                    name = list[2].stripWhiteSpace() + "》 ";
                else
                    name = list[2].stripWhiteSpace();
                if ( m_mode == MOREEXERCISE || m_mode == STUDY )
                    text = "完成 《" + name;
                else if ( m_mode == EXERCISE ) {
                    if ( m_score > 0 )
                        text = "完成 《" + name + "(" + QString::number( m_score ) + "分)";
                    else
                        text = "完成 《" + name;
                }
            }
            else
                text = m_name;
            if ( m_pDriver ) {
                item.subject = m_pDriver->m_iSubject;
                QString key = m_pDriver->getIndexPwd();
                key = key.replace( QRegExp( "\\/" ), "#" );
                item.path = QString::number( m_pDriver->m_iBookId ) + key;
                item.showType = "0";
                item.showContent = text;
            }
            int type = 7;
            if ( m_mode == EXERCISE && m_state == 0 ) {
                if ( m_score + m_oldScore == 100 && m_single == 0 ) {
                    type = 8;
                    m_result.full = 1;
                }
                else
                    type = 7;
            }
            m_result.type = type;
            m_result.captured = m_captured;
            m_result.time = minutes;
            m_result.integral = integral;
            emit closeTester();
            if ( integral > 0 || minutes > 0 ) {
                NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addCalendarItem( item );
            }
        }
        else if ( m_mode == ERRORBOOK || m_mode == COLLECTION ) {
            int type = 4;
            if ( m_mode == ERRORBOOK ) {
                if ( m_bAllCaptured )
                    type = 5;
            }
            else if ( m_mode == COLLECTION )
                type = 6;
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addTime( minutes );
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, integral, type, m_captured );
        }
        delete m_pTime;
        m_pTime = 0;
    }
    if ( m_pExercise )
        delete m_pExercise;
    if ( m_data.count() ) {
        for ( int i = 0; i < (int)m_data.count(); i++ ) {
            TesterData *data = m_data.at( i );
            if ( data )
                delete data;
        }
    }
    m_data.clear();
    releaseKeyboard();
}

// The points for the user: a fifth of what was reached, for errors done again
// more, with a bonus of 5 for everything right
int NSSTester::calculateIntegral( int minutes )
{
    int whole = 0;
    int sub = 0;
    if ( m_data.count() ) {
        for ( int i = 0; i < (int)m_data.count(); i++ ) {
            TesterData *data = m_data.at( i );
            if ( !data )
                continue;
            m_score += data->score;
            if ( m_mode == ERRORBOOK ) {
                NSSErrorFile file;
                if ( file.open( QString( NSS_SETTINGS ) + "/errorbook.dat", NSSErrorFile::ERRORBOOK ) ) {
                    if ( NSSErrorBookWindget::getRecommend( m_errors.at( i ) ) == 1 ) {
                        switch ( data->type ) {
                        case TEST_SUBJECTIVE:
                        case TEST_ANSWER:
                        case TEST_CORRECTION:
                            if ( data->state == 1 ) {
                                if ( data->subQuestion == 0 )
                                    whole += data->score;
                                else
                                    sub += data->score;
                                m_captured++;
                                RZCalendarContent item;
                                item.captureNum = 1;
                                item.subject = data->subject;
                                NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addCalendarItem( item );
                            }
                            break;
                        default:
                            if ( data->score == data->fullScore ) {
                                if ( data->subQuestion == 0 )
                                    whole += data->score;
                                else
                                    sub += data->score;
                                m_captured++;
                                RZCalendarContent item;
                                item.captureNum = 1;
                                item.subject = data->subject;
                                NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addCalendarItem( item );
                            }
                            break;
                        }
                    }
                }
            }
            else if ( m_mode == EXERCISE || m_mode == MOREEXERCISE ) {
                if ( data->score == data->fullScore )
                    m_captured++;
            }
        }
    }
    int integral = 0;
    switch ( m_mode ) {
    case EXERCISE:
        if ( m_state == 2 && m_mode == EXERCISE )
            return 0;
        if ( m_single == 1 ) {
            integral = (int)( m_score / 5.0 + 0.5 );
            if ( m_score + m_oldScore == 100 )
                integral += 5;
            return integral;
        }
        if ( m_score >= 0 )
            integral = (int)( m_score / 5.0 + 0.5 );
        if ( m_score + m_oldScore == 100 )
            integral += 5;
        return integral;
    case MOREEXERCISE:
    case STUDY:
        return minutes;
    case ERRORBOOK:
    {
        if ( whole != 0 )
            integral = (int)( whole / 5.0 + 0.5 );
        if ( sub != 0 )
            integral += (int)( sub * 0.5 + 0.5 );
        NSSErrorFile file;
        unsigned int counts[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        if ( !file.open( QString( NSS_SETTINGS ) + "/errorbook.dat", NSSErrorFile::ERRORBOOK ) )
            printf( "open Error file  failed\n" );
        else if ( !file.getOvercomeCount( counts ) )
            printf( "get Error count  failed\n" );
        else {
            int count = 0;
            for ( int i = 0; i < 9; i++ ) {
                if ( counts[i] )
                    count += counts[i];
            }
            if ( count == 0 && m_dueCount > 0 ) {
                integral += 5;
                m_bAllCaptured = true;
            }
        }
        return integral;
    }
    default:
        if ( m_mode != COLLECTION )
            return 0;
        return minutes;
    }
}

void NSSTester::initBtn( int mode )
{
    if ( mode == 0 ) {
        m_pSubmit->setNormalPixmap( QPixmap( NSS_PIC( "tester_submit.png" ) ) );
        m_pSubmit->setHitPixmap( QPixmap( NSS_PIC( "tester_submit_hit.png" ) ) );
        m_pNext->setNormalPixmap( QPixmap( NSS_PIC( "tester_next.png" ) ) );
        m_pNext->setHitPixmap( QPixmap( NSS_PIC( "tester_next_hit.png" ) ) );
    }
    else {
        m_pSubmit->setNormalPixmap( QPixmap( NSS_PIC( "tester_check_answers.png" ) ) );
        m_pSubmit->setHitPixmap( QPixmap( NSS_PIC( "tester_check_answers_hit.png" ) ) );
        m_pNext->setNormalPixmap( QPixmap( NSS_PIC( "tester_continue.png" ) ) );
        m_pNext->setHitPixmap( QPixmap( NSS_PIC( "tester_continue_hit.png" ) ) );
    }
}

void NSSTester::showTips()
{
    if ( m_data.count() == 0 )
        return;
    NSSTipsDlg *dlg;
    if ( m_single == 1 ) {
        if ( m_data.count() != 1 )
            return;
        if ( m_data.at( 0 )->tips.stripWhiteSpace() != "" ) {
            dlg = new NSSTipsDlg( this );
            dlg->setText( tr( m_data.at( 0 )->tips.latin1() ) );
        }
        else
            return;
    }
    else {
        if ( m_current < 0 || m_current >= (int)m_data.count() )
            return;
        if ( m_data.at( m_current )->tips.stripWhiteSpace() != "" ) {
            dlg = new NSSTipsDlg( this );
            dlg->setText( tr( m_data.at( m_current )->tips.latin1() ) );
        }
        else
            return;
    }
    dlg->exec();
    delete dlg;
}

// The first of the words without a digit goes into the gap.
void NSSTester::setResult( QString &text )
{
    QStringList list = QStringList::split( " ", text );
    for ( int i = 0; i < (int)list.count(); i++ ) {
        if ( list[i].stripWhiteSpace() != "" ) {
            bool ok = true;
            for ( int j = 0; j < (int)list[i].stripWhiteSpace().length(); j++ ) {
                if ( list[i].stripWhiteSpace().mid( j, 1 ) >= "0" && list[i].stripWhiteSpace().mid( j, 1 ) <= "9" ) {
                    ok = false;
                    break;
                }
            }
            if ( ok ) {
                ( (NSSFillTest *)m_pExercise )->setLineEditText( m_handId, list[i].stripWhiteSpace() );
                break;
            }
        }
    }
}

void NSSTester::submit()
{
    m_pManuscript->hide();
    m_pTips->hide();
    m_pSubmit->hide();
    if ( m_data.count() ) {
        TesterData *data;
        if ( m_data.count() < 2 || m_current >= (int)m_data.count() )
            data = m_data.at( 0 );
        else
            data = m_data.at( m_current );
        if ( m_pExercise )
            m_pExercise->setStat( 1 );
        data->state = 1;
    }
    if ( m_data.count() < 2 ) {
        m_pNext->hide();
        if ( m_single )
            return;
    }
    else {
        m_pNext->show();
        if ( m_mode == EXERCISE && m_state == 0 ) {
            ExamAnswer answer;
            NSSAnswerDom answers( m_data.at( 0 )->file );
            int done = 0;
            for ( int i = 0; i < (int)m_data.count(); i++ ) {
                answer.path = m_data.at( i )->path;
                answer.directory = m_data.at( i )->directory;
                if ( !answers.getAnswerItem( answer ) )
                    break;
                if ( answer.state == 2 )
                    done++;
            }
            if ( (int)m_data.count() == done ) {
                m_pNext->hide();
                m_pComplete->show();
            }
            return;
        }
        if ( m_current < (int)m_data.count() - 1 )
            return;
        m_pNext->hide();
    }
    m_pComplete->show();
}

void NSSTester::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
}

void NSSTester::close()
{
    if ( m_data.count() ) {
        int done = 0;
        for ( int i = 0; i < (int)m_data.count(); i++ ) {
            if ( m_data.at( i )->state == 1 || m_data.at( i )->state == 2 )
                done++;
        }
        if ( ( m_mode != EXERCISE || m_state != 2 ) && done < (int)m_data.count() ) {
            if ( NMMessageDialog::information( 0, tr( "答题尚未完成，是否现在退出？" ), tr( "确定" ), tr( "取消" ), QString::null ) != 1 )
                return;
        }
    }
    reject();
}

void NSSTester::getNewScore()
{
    if ( m_data.count() == 0 )
        return;
    TesterData *data;
    if ( m_data.count() < 2 )
        data = m_data.at( 0 );
    else {
        if ( m_current >= (int)m_data.count() )
            return;
        data = m_data.at( m_current );
    }
    if ( data && data->state == 1 )
        data->score = m_pExercise->m_score;
}

bool NSSTester::eventFilter( QObject *o, QEvent *e )
{
    if ( o != m_pContent || e->type() != QEvent::Resize ) {
        if ( o == m_pExercise && ( e->type() == QEvent::Resize || e->type() == QEvent::LayoutHint ) ) {
            if ( e->type() == QEvent::Resize )
                m_pContent->setFixedHeight( ( (QWidget *)o )->height() );
        }
        else if ( o == this ) {
            if ( e->type() == QEvent::WindowDeactivate )
                releaseKeyboard();
            else if ( e->type() == QEvent::WindowActivate )
                grabKeyboard();
        }
    }
    return QObject::eventFilter( o, e );
}

void NSSTester::showManuscript()
{
    m_pPaper = new NSSManuscriptDlg( NSSManuscriptDlg::PAPER, this, 0, this );
    m_pPaper->exec();
    if ( m_pPaper )
        delete m_pPaper;
}

// The points of a question: 100 for all, the last one gets the rest
int NSSTester::getTestScore( int count, int index )
{
    if ( index < count - 1 )
        return 100 / count;
    if ( index == count - 1 )
        return 100 - index * ( 100 / count );
    return 0;
}

void NSSTester::complete()
{
    accept();
}

void NSSTester::showHand( int id )
{
    m_handId = id;
}
