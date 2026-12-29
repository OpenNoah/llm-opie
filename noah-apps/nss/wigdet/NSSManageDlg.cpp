#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qfontmetrics.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qregexp.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSAnswerDom.h"
#include "NSSDriver.h"
#include "NSSLabel.h"
#include "NSSMainWindow.h"
#include <qpe/noahfileops.h>       // host builds
#include "NSSManageDlg.h"
#include "NSSMedalDom.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSStateWidget.h"

#define MAXCOUNT  15
#define ROWCOUNT  5

NSSTrainBtn::NSSTrainBtn( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_index = -1;
    m_state = -1;
    m_bPressed = false;
    m_back = getLocalPixmap( "manage_box" );
    setFixedSize( m_back.width(), m_back.height() );
}

void NSSTrainBtn::drawContents( QPainter *p )
{
    if ( !p || m_index == -1 )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    p->drawPixmap( 0, 0, m_back );
    if ( m_bPressed )
        p->fillRect( 5, 4, s.width() - 10, s.height() - 8, QBrush( black ) );
    if ( m_state != -1 ) {
        QFontMetrics fm( font() );
        int y = ( height() - fm.height() ) / 2;
        int x = 8;
        QString text( "" );
        p->setPen( QPen( white, 2 ) );
        if ( m_index < 10 ) {
            text = QString::number( 0 );
            p->drawText( x, y, fm.width( text ), fm.height(), AlignVCenter, text );
            x += fm.width( text );
        }
        text = QString::number( m_index );
        p->drawText( x, y, fm.width( text ), fm.height(), AlignVCenter, text );
        fm.width( text );
        if ( m_state != -1 ) {
            QPixmap pm = getStateToPix( m_state );
            if ( !pm.isNull() ) {
                x = width() - pm.width() - 5;
                if ( pm.height() < 30 )
                    p->drawPixmap( x, y, pm );
                else
                    p->drawPixmap( x, 3, pm );
            }
        }
    }
}

QPixmap NSSTrainBtn::getStateToPix( int state )
{
    QPixmap pm;
    switch ( state ) {
    case RIGHT:
        pm = getLocalPixmap( "manage_right" );
        break;
    case HALFRIGHT:
        pm = getLocalPixmap( "manage_half right" );
        break;
    case WRONG:
        pm = getLocalPixmap( "manage_wrong" );
        break;
    default:
        pm = getLocalPixmap( "manage_notdo" );
        break;
    }
    return pm;
}

void NSSTrainBtn::mousePressEvent( QMouseEvent *e )
{
    if ( m_state == -1 )
        return;
    m_bPressed = true;
    QWidget::mousePressEvent( e );
    update();
}

void NSSTrainBtn::setIndexAndState( int index, int state )
{
    m_index = index;
    m_state = state;
    update();
}

void NSSTrainBtn::mouseReleaseEvent( QMouseEvent *e )
{
    if ( m_state == -1 )
        return;
    emit clicked();
    m_bPressed = false;
    QWidget::mouseReleaseEvent( e );
    update();
}

NSSManageDlg::NSSManageDlg( int mode, NSSDriver *driver, int reserved, QWidget *parent, const char *name )
    : NSSQDialog( parent, name )
{
    if ( mode == NSSTester::EXERCISE )
        setName( "managedlg" );
    else
        setName( "managedlgmoreq" );
    setBackgroundPixmap( QPixmap( NSS_PIC( "manage_bg.png" ) ) );
    m_mode = mode;
    m_pDriver = driver;
    setCaption( tr( "题目管理" ) );
    m_buttons.setAutoDelete( true );
    m_state = reserved;
    m_count = 0;
    m_fullScore = 0;
    m_pStates = 0;
    readlibInfo();
    readAnswerInfo();
    initUI();
}

void NSSManageDlg::initUI()
{
    QPixmap back( NSS_PIC( "manage_bg.png" ) );
    QWidget *content = new QWidget( this );
    content->setBackgroundPixmap( back );
    content->setBackgroundOrigin( WindowOrigin );
    content->setFixedSize( 320, 170 );
    m_pCue = new QLabel( content );
    m_pCue->setTextFormat( RichText );
    m_pCue->setBackgroundPixmap( back );
    m_pCue->setBackgroundOrigin( WindowOrigin );
    m_pCue->setMinimumHeight( 30 );
    m_pCue->setFixedWidth( 280 );
    m_pMedal = new MyShowLabel( content );
    QPixmap medal( NSS_PIC( "manage_medal.png" ) );
    m_pMedal->setBackgroundPixmap( medal );
    m_pMedal->setFixedSize( medal.size() );
    m_pMedal->hide();
    int rows = 1;
    int cells = m_count;
    if ( m_count >= 1 && m_count <= 5 ) {
        cells = 5;
        rows = 1;
    }
    else if ( m_count >= 6 && m_count <= 10 ) {
        cells = 10;
        rows = 2;
    }
    else if ( m_count >= 11 && m_count <= 15 ) {
        cells = 15;
        rows = 3;
    }
    for ( int i = 0; i < cells; i++ ) {
        int state = -1;
        if ( i < m_count )
            state = m_pStates[i];
        NSSTrainBtn *button = new NSSTrainBtn( content );
        button->setIndexAndState( i + 1, state );
        m_buttons.append( button );
        connect( button, SIGNAL( clicked() ), this, SLOT( loadSubInfo() ) );
        if ( m_mode == NSSTester::MOREEXERCISE )
            button->hide();
    }
    if ( m_mode == NSSTester::MOREEXERCISE )
        m_pMedal->hide();
    QVBoxLayout *grid = new QVBoxLayout();
    grid->setSpacing( 0 );
    grid->addStretch();
    int index = 0;
    for ( int i = 0; i < rows; i++ ) {
        QHBoxLayout *row = new QHBoxLayout();
        row->setSpacing( 1 );
        row->addStretch();
        for ( int j = 0; j < ROWCOUNT; j++ ) {
            if ( index < (int)m_buttons.count() )
                row->addWidget( m_buttons.at( index ) );
            index++;
        }
        row->addStretch();
        grid->addLayout( row );
    }
    grid->addStretch();
    QPixmap normal( NSS_PIC( "manage_help.png" ) );
    QPixmap hit( NSS_PIC( "manage_help_hit.png" ) );
    NSSPushButton *helpButton = new NSSPushButton( normal, hit, this );
    helpButton->setFixedSize( hit.size() );
    connect( helpButton, SIGNAL( clicked() ), this, SLOT( help() ) );
    normal = QPixmap( NSS_PIC( "manage_close.png" ) );
    hit = QPixmap( NSS_PIC( "manage_close_hit.png" ) );
    NSSPushButton *closeButton = new NSSPushButton( normal, hit, this );
    closeButton->setFixedSize( hit.size() );
    connect( closeButton, SIGNAL( clicked() ), this, SLOT( closeDlg() ) );
    helpButton->move( NSSPublic::getDesktopSize().width() - 86, 0 );
    closeButton->move( NSSPublic::getDesktopSize().width() - 48, 0 );
    normal = QPixmap( NSS_PIC( "answer.png" ) );
    hit = QPixmap( NSS_PIC( "answer_hit.png" ) );
    m_pStart = new NSSPushButton( normal, hit, this );
    normal = QPixmap( NSS_PIC( "clear.png" ) );
    hit = QPixmap( NSS_PIC( "clear_hit.png" ) );
    m_pClear = new NSSPushButton( normal, hit, this );
    m_pClear->hide();
    m_pClear->setFixedSize( hit.size() );
    connect( m_pClear, SIGNAL( clicked() ), this, SLOT( clearExerciseNote() ) );
    connect( m_pStart, SIGNAL( clicked() ), this, SLOT( startDoExercise() ) );
    m_pClear->move( 5, NSSPublic::getDesktopSize().height() - 32 );
    m_pStart->move( NSSPublic::getDesktopSize().width() - 100, NSSPublic::getDesktopSize().height() - 32 );
    content->move( 0, 26 );
    QHBoxLayout *cueRow = new QHBoxLayout();
    cueRow->addStretch();
    cueRow->setSpacing( 30 );
    cueRow->addWidget( m_pCue );
    cueRow->setSpacing( 30 );
    cueRow->addStretch();
    QVBoxLayout *layout = new QVBoxLayout( content );
    layout->addStretch();
    layout->addLayout( cueRow );
    layout->addStretch();
    layout->addLayout( grid );
    layout->addStretch();
    layout->setSpacing( 10 );
    initState();
}

void NSSManageDlg::loadSubInfo()
{
    NSSTrainBtn *button = (NSSTrainBtn *)sender();
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        if ( button == m_buttons.at( i ) ) {
            NSSPublic::PubIntoType = INTO_LEARN;
            if ( m_mode == NSSTester::EXERCISE )
                NSSPublic::PubIntoType = INTO_COLLECTION;
            else
                NSSPublic::PubIntoType = INTO_CALENDAR;
            m_pTester = new NSSTester( m_mode, m_pDriver, this );
            connect( m_pTester, SIGNAL( closeTester() ), this, SLOT( getTesterData() ) );
            m_pTester->loadOneData( m_state, m_mode, m_pDriver->getIndexPwd(), i );
            m_pTester->exec();
            if ( m_pTester )
                delete m_pTester;
            NSSPublic::PubIntoType = INTO_LEARN;
            ExamAnswer answer;
            answer.path = m_path;
            NSSAnswerDom answers( m_file );
            answer.directory = m_path + "/" + QString::number( i );
            if ( answers.getAnswerItem( answer ) ) {
                if ( answer.state == 2 ) {
                    if ( answer.score == 0 )
                        button->setIndexAndState( i + 1, NSSTrainBtn::WRONG );
                    else if ( answer.score == m_scores[i] )
                        button->setIndexAndState( i + 1, NSSTrainBtn::RIGHT );
                    else
                        button->setIndexAndState( i + 1, NSSTrainBtn::HALFRIGHT );
                }
                else
                    button->setIndexAndState( i + 1, NSSTrainBtn::NOTDONE );
            }
            else
                button->setIndexAndState( i + 1, NSSTrainBtn::NOTDONE );
            initState();
            NSSMainWindow::RefreshCount();
        }
    }
}

void NSSManageDlg::startDoExercise()
{
    if ( m_mode == NSSTester::EXERCISE )
        NSSPublic::PubIntoType = INTO_COLLECTION;
    else
        NSSPublic::PubIntoType = INTO_CALENDAR;
    m_pTester = new NSSTester( m_mode, m_pDriver, this );
    connect( m_pTester, SIGNAL( closeTester() ), this, SLOT( getTesterData() ) );
    m_pTester->initData( m_state, m_mode, m_pDriver->getIndexPwd() );
    m_pTester->exec();
    if ( m_pTester )
        delete m_pTester;
    NSSPublic::PubIntoType = INTO_LEARN;
    ExamAnswer answer;
    answer.path = m_path;
    for ( int i = 0; i < m_count; i++ ) {
        answer.directory = m_path + "/" + QString::number( i );
        NSSAnswerDom answers( m_file );
        if ( answers.getAnswerItem( answer ) ) {
            if ( answer.state == 2 ) {
                if ( answer.score == 0 )
                    m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::WRONG );
                else if ( answer.score == m_scores[i] )
                    m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::RIGHT );
                else
                    m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::HALFRIGHT );
            }
            else
                m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::NOTDONE );
        }
        else
            m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::NOTDONE );
    }
    initState();
    NSSMainWindow::RefreshCount();
}

void NSSManageDlg::clearExerciseNote()
{
    if ( NMMessageDialog::information( 0, tr( "现在清空答题记录吗？" ), tr( "确定" ), tr( "取消" ), QString::null ) != 1 )
        return;
    ExamAnswer answer;
    answer.path = m_path;
    NSSAnswerDom answers( m_file );
    if ( answers.delAnswerItemPath( answer ) ) {
        QString key = QString::number( m_bookId ) + m_path;
        key = key.replace( QRegExp( "\\/" ), "#" );
        NSSMedalDom medal;
        medal.delMedalItem( m_bookId, m_path );
#ifdef NOAH_HOST_ROOTFS
        // Vendor bug: "1#1*" is 1#10's too
        noahRemoveAll( QString( NSS_SETTINGS ) + "/imgs/" + key + "#" );
        noahRemoveAll( QString( NSS_SETTINGS ) + "/imgs/" + key + "_" );
#else
        QString cmd = "rm  -rf " + ( QString( NSS_SETTINGS ) + "/imgs/" ) + key + "*";
        system( cmd.latin1() );
#endif
        for ( int i = 0; i < m_count; i++ )
            m_buttons.at( i )->setIndexAndState( i + 1, NSSTrainBtn::NOTDONE );
        m_state = 0;
        initState();
        NSSMainWindow::RefreshCount();
    }
}

void NSSManageDlg::initState()
{
    m_pMedal->hide();
    if ( m_mode == NSSTester::MOREEXERCISE ) {
        setPowerText( "这里的题目数量不定，你可以随时按需练习，对错不会记录，请自由训练吧！" );
        return;
    }
    int done = 0;
    int score = 0;
    int freeScore = 0;
    int free = 0;
    for ( int i = 0; i < m_count; i++ ) {
        ExamAnswer answer;
        answer.path = m_path;
        answer.directory = m_path + "/" + QString::number( i );
        NSSAnswerDom answers( m_file );
        if ( answers.getAnswerItem( answer ) && answer.state == 2 ) {
            if ( answer.type == 1 ) {
                free++;
                freeScore += answer.score;
            }
            else
                score += answer.score;
            done++;
        }
    }
    if ( m_count == done )
        m_state = 2;
    else {
        m_state = 0;
        if ( done == 0 ) {
            if ( m_mode == NSSTester::ERRORBOOK )
                setPowerText( "这里的题目由易到难，现在开始学习吧！" );
            else
                setPowerText( "这里的题目由易到难，现在开始挑战吧！" );
        }
        else
            setPowerText( "继续挑战吧！" );
    }
    if ( m_state == 2 ) {
        if ( free < 1 && score >= 0 )
            setGradeCue( score );
        m_pStart->show();
        m_pStart->setNormalPixmap( QPixmap( NSS_PIC( "browsing.png" ) ) );
        m_pStart->setHitPixmap( QPixmap( NSS_PIC( "browsing_hit.png" ) ) );
        m_pClear->show();
        if ( m_fullScore == freeScore + score ) {
            NSSMedalDom medal;
            if ( !medal.addMedalItem( m_bookId, m_path, NSSMedalDom::AWARD, 1 ) )
                printf( "add medal failed!" );
            if ( m_pMedal ) {
                m_pMedal->show();
                m_pMedal->move( 250, 0 );
            }
        }
    }
    else {
        m_pStart->show();
        m_pStart->setNormalPixmap( QPixmap( NSS_PIC( "answer.png" ) ) );
        m_pStart->setHitPixmap( QPixmap( NSS_PIC( "answer_hit.png" ) ) );
        m_pClear->hide();
    }
}

void NSSManageDlg::setGradeCue( int score )
{
    QString text( "" );
    if ( score >= 0 && score < 60 ) {
        QString cue[3] = { "请先打好基础，再来重新挑战吧。", "建议先好好学习本部分知识。", "先好好学习再来挑战吧。" };
        text = cue[rand() % 3];
    }
    else if ( score >= 60 && score < 80 ) {
        QString cue[2] = { "要继续加强巩固哦！", "一般，建议攻克错题查漏补缺。" };
        text = cue[rand() % 2];
    }
    else if ( score >= 80 && score < 100 ) {
        QString cue[3] = { "做得不错，但还可以更好！", "有潜力，记得坚持攻克错题哦！", "再努力一把就完美了！" };
        text = cue[rand() % 3];
    }
    else {
        QString cue[3] = { "完美！", "太棒了！", "非常优秀！" };
        text = cue[rand() % 3];
    }
    m_pCue->setText( tr( ( "&nbsp;<font color=\"#Fde896\" size=\"48\">" + QString::number( score )
                           + "</font><font color=\"#Fde896\">&nbsp;分</font>" + QString( "&nbsp;&nbsp;" ) + "<font color=\"#536f59\">" + text
                           + "</font>" ).latin1() ) );
}

void NSSManageDlg::setPowerText( QString text )
{
    if ( m_pCue )
        m_pCue->setText( tr( ( "<font color=\"#536f59\">" + QString( "&nbsp;" ) + text + "</font>" ).latin1() ) );
}

// RE: not called.
void NSSManageDlg::setErrorCue( bool errors, bool done )
{
    QString text( "" );
    if ( errors ) {
        if ( done ) {
            QString cue[2] = { "错题全部攻克完毕，恭喜你获得了100分。", "通过几轮错题攻克你已经完全掌握了这些题，做得不错！" };
            text = cue[rand() % 2];
        }
        else
            text = "错题按遗忘轨迹进行了排期，请记得每天去错题本查看应攻克的题。加油！";
    }
    else {
        QString cue[2] = { "还有错题未攻克哦！快去错题本看看吧。", "有错题需要攻克哦，赶快行动吧！" };
        text = cue[rand() % 2];
    }
    setPowerText( text );
}

void NSSManageDlg::readAnswerInfo()
{
    if ( m_count <= 0 )
        return;
    ExamAnswer answer;
    answer.path = m_path;
    NSSAnswerDom answers( m_file );
    if ( !m_pStates ) {
        m_pStates = new int[m_count];
        for ( int i = 0; i < m_count; i++ ) {
            m_pStates[i] = NSSTrainBtn::NOTDONE;
            answer.directory = m_path + "/" + QString::number( i );
            if ( answers.getAnswerItem( answer ) ) {
                if ( answer.state == 2 ) {
                    if ( answer.score == 0 )
                        m_pStates[i] = NSSTrainBtn::WRONG;
                    else if ( answer.score == m_scores[i] )
                        m_pStates[i] = NSSTrainBtn::RIGHT;
                    else
                        m_pStates[i] = NSSTrainBtn::HALFRIGHT;
                }
                else {
                    m_pStates[i] = NSSTrainBtn::NOTDONE;
                }
            }
            else {
                m_pStates[i] = NSSTrainBtn::NOTDONE;
            }
        }
    }
}

NSSManageDlg::~NSSManageDlg()
{
    m_buttons.clear();
    if ( m_pStates ) {
        delete[] m_pStates;
        m_pStates = 0;
    }
}

void NSSManageDlg::readlibInfo()
{
    if ( !m_pDriver )
        return;
    m_file = m_pDriver->getFile();
    m_path = m_pDriver->getIndexPwd();
    m_bookId = m_pDriver->m_iBookId;
    int mark = m_pDriver->m_pDir->getDirMark( m_pDriver->m_iIndex );
    switch ( mark ) {
    case -1:
        m_count = m_pDriver->m_pContentDir->m_iTestCount;
        if ( m_count > MAXCOUNT ) {
            m_count = 0;
            return;
        }
        for ( int i = 0; i < m_count; i++ ) {
            m_pDriver->setReadTest( i );
            int score = 0;
            if ( i < m_count - 1 )
                score = 100 / m_count;
            else if ( i == m_count - 1 )
                score = 100 - i * ( 100 / m_count );
            m_fullScore += score;
            m_scores.append( score );
        }
        break;
    case 2:
        m_count = m_pDriver->m_pContentDir->m_iTestCount;
        if ( m_count > MAXCOUNT ) {
            m_count = 0;
            return;
        }
        for ( int i = 0; i < m_count; i++ ) {
            m_pDriver->setReadTest( i );
            int score = 0;
            if ( i < m_count - 1 )
                score = 100 / m_count;
            else if ( i == m_count - 1 )
                score = 100 - i * ( 100 / m_count );
            m_fullScore += score;
            m_scores.append( score );
        }
        break;
    default:
        std::cout << "readlibInfo error-------" << std::endl;
    }
}

void NSSManageDlg::getTesterData()
{
    NSSExerciseResult result = m_pTester->m_result;
    m_result.type = result.type;
    m_result.time += result.time;
    m_result.integral += result.integral;
    m_result.captured += result.captured;
    m_result.full += result.full;
}

void NSSManageDlg::closeDlg()
{
    close();
}

// Adds what the tester brought up when it closed.
// RE: empty, not called.
void NSSManageDlg::clear()
{
}
