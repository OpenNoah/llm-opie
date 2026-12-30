#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <qstringlist.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSCalendarDlg.h"
#include "NSSDateWidget.h"
#include "NSSErrorBookWindget.h"
#include "NSSErrorFile.h"
#include "NSSLearningLabel.h"
#include "NSSMainWindow.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSTester.h"
#include "mycdqlabel.h"

QString SubjectList[9] = { "数学", "语文", "英语", "物理", "化学", "历史", "地理", "政治", "生物" };

static bool showing = false;    // one error book at a time

NSSCalendarDlg::NSSCalendarDlg( QWidget *parent )
    : NSSQDialog( parent, "calendardlg" )
{
    initUI();
}

NSSCalendarDlg::~NSSCalendarDlg()
{
    if ( m_pCalendar )
        delete m_pCalendar;
    m_data.clear();
    if ( m_pages.count() ) {
        for ( int i = 0; i < (int)m_pages.count(); i++ ) {
            if ( m_pages.at( i ) )
                delete m_pages.at( i );
        }
        m_pages.clear();
    }
    if ( m_loaded.count() )
        m_loaded.clear();
}

void NSSCalendarDlg::back()
{
    reject();
}

bool NSSCalendarDlg::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

void NSSCalendarDlg::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
    else if ( e->key() == Key_Up )
        m_pDays->getScrollViewList().at( m_index )->scrollBy( 0, -20 );
    else if ( e->key() == Key_Down )
        m_pDays->getScrollViewList().at( m_index )->scrollBy( 0, 20 );
}

// RE: not called.
QPixmap NSSCalendarDlg::getPixmap( const QString &name )
{
    return QPixmap( NSS_PIC( name + ".png" ) );
}

QString NSSCalendarDlg::getChangeDate( QDate date )
{
    return QString::number( date.year() ) + "." + QString::number( date.month() ) + "." + QString::number( date.day() );
}

// Fills the page of a day.
void NSSCalendarDlg::initData( int index )
{
    if ( m_loaded.count() ) {
        if ( m_loaded[index] == 1 && (int)m_pages.count() - 1 >= index ) {
            m_pages.at( index )->show();
            return;
        }
        m_loaded[index] = 1;
    }
    else if ( index < 0 )
        return;
    if ( (int)m_pages.count() - 1 < index )
        return;
    QLabel *cue = new QLabel( m_pages.at( index ) );
    cue->setTextFormat( RichText );
    cue->setAlignment( AlignVCenter );
    cue->setBackgroundColor( m_color );
    cue->setFixedWidth( m_width - 10 );
    QHBoxLayout *cueRow = new QHBoxLayout();
    cueRow->addSpacing( 10 );
    cueRow->addWidget( cue );
    QWidget *content = new QWidget( m_pages.at( index ) );
    content->setBackgroundColor( m_color );
    content->setFixedWidth( m_width - 10 );
    QHBoxLayout *contentRow = new QHBoxLayout();
    contentRow->addSpacing( 10 );
    contentRow->addWidget( content );
    m_data = m_pCalendar->getCalendarData( m_begin.addDays( index ) );
    int time = m_pCalendar->getCalendarTime( m_begin.addDays( index ) );
    if ( m_today == m_begin.addDays( index ) ) {
        NSSErrorFile file;
        unsigned int counts[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        int due = 0;
        if ( !file.open( QString( NSS_SETTINGS ) + "/errorbook.dat", NSSErrorFile::ERRORBOOK ) )
            printf( "open Error file  failed\n" );
        else if ( !file.getOvercomeCount( counts ) )
            printf( "get Error count  failed\n" );
        else {
            for ( int i = 0; i < 9; i++ ) {
                if ( counts[i] )
                    due += counts[i];
            }
        }
        struct { int done; int left; } state[9];
        QString text( "" );
        memset( state, 0, sizeof( state ) );
        if ( m_data.count() ) {
            for ( uint i = 0; i < m_data.count(); i++ ) {
                if ( m_data.at( i )->captureNum > 0 && m_data.at( i )->subject > 0 && m_data.at( i )->subject < 10 ) {
                    if ( counts[m_data.at( i )->subject - 1] ) {
                        int no = m_data.at( i )->subject - 1;
                        state[no].done = m_data.at( i )->captureNum;
                        state[no].left = counts[no];
                    }
                    else {
                        int no = m_data.at( i )->subject - 1;
                        state[no].done = m_data.at( i )->captureNum;
                        state[no].left = 0;
                    }
                }
            }
            for ( int i = 0; i < 9; i++ ) {
                if ( counts[i] ) {
                    uint j;
                    for ( j = 0; j < m_data.count(); j++ ) {
                        if ( m_data.at( j )->captureNum > 0 && i == m_data.at( j )->subject - 1 )
                            break;
                    }
                    if ( j >= m_data.count() ) {
                        state[i].left = counts[i];
                        state[i].done = 0;
                    }
                }
            }
        }
        else {
            for ( int i = 0; i < 9; i++ ) {
                if ( counts[i] ) {
                    state[i].left = counts[i];
                    state[i].done = 0;
                }
            }
        }
        int done = 0;
        for ( int i = 0; i < 9; i++ )
            done += state[i].done;
        if ( m_data.count() ) {
            if ( due > 0 )
                text = QString( "<font color=\"#0000FF\">你已经学习了" ) + QString::number( time ) + QString( "分钟， 根据遗忘曲线，有以下错题建议你今天攻克</font>" );
            else if ( done > 0 && due == 0 )
                text = QString( "<font color=\"#0000FF\">你已经学习了" ) + QString::number( time ) + QString( "分钟， 并攻克了今天的所有错题</font>" );
            else
                text = QString( "<font color=\"#0000FF\">你已经学习了" ) + QString::number( time )
                       + QString( "分钟， 今天没有推荐的错题， 快去主界面选择科目开始学习吧</font>" );
        }
        else {
            if ( due > 0 )
                text = QString( "<font color=\"#0000FF\">根据遗忘曲线， 有以下错题建议你今天攻克</font>" );
            else if ( done > 0 && due == 0 )
                text = QString( "<font color=\"#0000FF\">" ) + QString( "你已经攻克了今天的所有错题</font>" );
            else
                text = QString( "<font color=\"#0000FF\">" ) + QString( "今天没有推荐的错题， 快去主界面选择科目开始学习吧</font>" );
        }
        QVBoxLayout *list = new QVBoxLayout( content, 0 );
        for ( int i = 0; i < 9; i++ ) {
            if ( state[i].done != 0 ) {
                if ( state[i].left != 0 ) {
                    QHBoxLayout *row = new QHBoxLayout();
                    NSSPushButton *button = new NSSPushButton( content );
                    button->setHideText( true );
                    button->setBackgroundColor( m_color );
                    button->setNormalPixmap( m_icon );
                    button->setHitPixmap( m_iconHit );
                    QVBoxLayout *buttonColumn = new QVBoxLayout();
                    buttonColumn->addSpacing( 20 );
                    buttonColumn->addWidget( button, 0, AlignLeft | AlignTop );
                    row->addLayout( buttonColumn );
                    button->setText( tr( QString::number( i + 1 ).latin1() ) );
                    connect( button, SIGNAL( clicked() ), this, SLOT( showContent() ) );
                    row->addSpacing( 10 );
                    MyCDQLabel *label = new MyCDQLabel( content );
                    label->setTextFormat( RichText );
                    label->setAlignment( AlignVCenter );
                    label->setBackgroundColor( m_color );
                    label->setFixedWidth( 700 );
                    label->setText( tr( ( SubjectList[i] + " : 已完成" + QString::number( state[i].done ) + "题， 还有"
                                          + QString::number( state[i].left ) + "题待完成" ).latin1() ) );
                    label->show();
                    QVBoxLayout *column = new QVBoxLayout();
                    column->addSpacing( 25 );
                    column->addWidget( label );
                    row->addSpacing( 10 );
                    row->addLayout( column );
                    list->addLayout( row );
                }
                else {
                    QHBoxLayout *row = new QHBoxLayout();
                    MyCDQLabel *label = new MyCDQLabel( content );
                    label->setTextFormat( RichText );
                    label->setAlignment( AlignVCenter );
                    label->setBackgroundColor( m_color );
                    label->setFixedWidth( 700 );
                    label->setText( tr( ( SubjectList[i] + " : " + QString::number( state[i].done ) + "题(已完成)" ).latin1() ) );
                    label->show();
                    QVBoxLayout *column = new QVBoxLayout();
                    column->addSpacing( 25 );
                    column->addWidget( label );
                    row->addSpacing( 55 );
                    row->addLayout( column );
                    list->addLayout( row );
                }
            }
            else if ( state[i].left != 0 ) {
                QHBoxLayout *row = new QHBoxLayout();
                NSSPushButton *button = new NSSPushButton( content );
                button->setHideText( true );
                button->setBackgroundColor( m_color );
                button->setNormalPixmap( m_icon );
                button->setHitPixmap( m_iconHit );
                QVBoxLayout *buttonColumn = new QVBoxLayout();
                buttonColumn->addSpacing( 20 );
                buttonColumn->addWidget( button, 0, AlignLeft | AlignTop );
                row->addLayout( buttonColumn );
                button->setText( tr( QString::number( i + 1 ).latin1() ) );
                connect( button, SIGNAL( clicked() ), this, SLOT( showContent() ) );
                row->addSpacing( 10 );
                MyCDQLabel *label = new MyCDQLabel( content );
                label->setTextFormat( RichText );
                label->setAlignment( AlignVCenter );
                label->setBackgroundColor( m_color );
                label->setFixedWidth( 700 );
                label->setText( tr( ( SubjectList[i] + " : " + QString::number( state[i].left ) + "题" ).latin1() ) );
                label->show();
                QVBoxLayout *column = new QVBoxLayout();
                column->addSpacing( 25 );
                column->addWidget( label );
                row->addSpacing( 10 );
                row->addLayout( column );
                list->addLayout( row );
            }
        }
        cue->setText( tr( text.latin1() ) );
        cue->show();
        list->addStretch();
    }
    else {
        if ( time >= 0 ) {
            cue->setText( tr( ( QString( "<font color=\"#0000FF\">学习时间： " ) + QString::number( time ) + QString( "分钟</font>" ) ).latin1() ) );
            cue->show();
        }
        if ( (int)m_data.count() > 0 ) {
            QVBoxLayout *list = new QVBoxLayout( content, 0 );
            int count = m_data.count();
            for ( int i = 0; i < count; i++ ) {
                QHBoxLayout *row = new QHBoxLayout();
                MyCDQLabel *title = new MyCDQLabel( content );
                title->setFixedWidth( 660 );
                title->setTextFormat( RichText );
                title->setAlignment( AlignVCenter );
                title->setBackgroundColor( m_color );
                MyCDQLabel *label = new MyCDQLabel( content );
                label->setTextFormat( RichText );
                label->setAlignment( AlignVCenter );
                label->setBackgroundColor( m_color );
                label->setFixedWidth( 660 );
                if ( m_data.at( i )->showType != "" || m_data.at( i )->showContent != "" ) {
                    struct ShowItem
                    {
                        QString type;
                        QString text;
                    };
                    QStringList types = QStringList::split( ";", m_data.at( i )->showType );
                    QStringList texts = QStringList::split( ";", m_data.at( i )->showContent );
                    ShowItem items[types.count()];
                    for ( int j = 0; j < (int)types.count(); j++ ) {
                        items[j].type = types[j];
                        if ( (uint)j > texts.count() - 1 )      // vendor quirk: never true if there is no text at all (a null string is read then)
                            items[j].text = "";
                        else
                            items[j].text = texts[j];
                    }
                    QString text0( "" );
                    QString text1( "" );
                    QString text2( "" );
                    QString text3( "" );
                    QString text4( "" );
                    QString text5( "" );
                    QString text6( "" );
                    QString text7( "" );
                    QString text8( "" );
                    QString text9( "" );
                    QString text10( "" );
                    QString text11( "" );
                    for ( int j = 0; j < (int)types.count(); j++ ) {
                        if ( items[j].type.compare( "0" ) == 0 ) {
                            if ( items[j].text != "" )
                                text0 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "1" ) == 0 ) {
                            if ( items[j].text != "" )
                                text1 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "2" ) == 0 ) {
                            if ( items[j].text != "" )
                                text2 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "3" ) == 0 ) {
                            if ( items[j].text != "" )
                                text3 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "4" ) == 0 ) {
                            if ( items[j].text != "" )
                                text4 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "5" ) == 0 ) {
                            if ( items[j].text != "" )
                                text5 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "6" ) == 0 ) {
                            if ( items[j].text != "" )
                                text6 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "7" ) == 0 ) {
                            if ( items[j].text != "" )
                                text7 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "8" ) == 0 ) {
                            if ( items[j].text != "" )
                                text8 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "9" ) == 0 ) {
                            if ( items[j].text != "" )
                                text9 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "10" ) == 0 ) {
                            if ( items[j].text != "" )
                                text10 += items[j].text + "; ";
                        }
                        else if ( items[j].type.compare( "11" ) == 0 ) {
                            if ( items[j].text != "" )
                                text11 += items[j].text + "; ";
                        }
                    }
                    QString capture( "" );
                    if ( m_data.at( i )->subject > 0 && m_data.at( i )->subject < 10 )
                        capture = SubjectList[m_data.at( i )->subject - 1] + QString( " : 攻克" ) + QString::number( m_data.at( i )->captureNum )
                                  + QString( "道错题" );
                    title->setText( tr( capture.latin1() ) );
                    if ( text0 + text1 + text2 + text3 + text4 + text5 + text6 + text7
                             + text8 + text9 + text10 + text11 != "" )
                        label->setText( tr( ( text0 + text1 + text2 + text3 + text4 + text5 + text6
                                              + text7 + text8 + text9 + text10 + text11 ).latin1() ) );
                }
                else if ( m_data.at( i )->captureNum > 0 )
                    label->setText( tr( ( SubjectList[m_data.at( i )->subject - 1] + QString( " : 攻克" )
                                          + QString::number( m_data.at( i )->captureNum ) + QString( "道错题" ) ).latin1() ) );
                title->show();
                label->show();
                QVBoxLayout *column = new QVBoxLayout();
                column->addSpacing( 25 );
                column->addWidget( title );
                column->addSpacing( 8 );
                column->addWidget( label );
                row->addSpacing( 40 );
                row->addLayout( column );
                list->addLayout( row );
            }
            list->addStretch();
        }
    }
    m_pages.at( index )->show();
    content->show();
    QVBoxLayout *layout = new QVBoxLayout( m_pages.at( index ), 0 );
    layout->addSpacing( 10 );
    layout->addLayout( cueRow );
    layout->addLayout( contentRow );
    layout->addStretch();
}

void NSSCalendarDlg::showData( int index )
{
    m_index = index;
    initData( index );
}

// Puts a page for each day of the week, change: the tabs are there already.
void NSSCalendarDlg::initTabs( int change )
{
    QDate date;
    QString day;
    QString week;
    int today = 0;
    date = m_begin;
    if ( m_pages.count() ) {
        for ( int i = 0; i < (int)m_pages.count(); i++ ) {
            if ( m_pages.at( i ) )
                delete m_pages.at( i );
        }
        m_pages.clear();
    }
    if ( m_loaded.count() )
        m_loaded.clear();
    for ( int i = 0; i < m_dayCount; i++ ) {
        if ( i > 0 )
            date = date.addDays( 1 );
        if ( date == m_today )
            day = QString::number( date.day() ) + "*";
        else
            day = QString::number( date.day() );
        if ( date.day() > 0 && date.day() < 10 )
            day = "0" + day;
        else
            day = day;
        if ( i == 0 )
            week = "Mon";
        else if ( i == 1 )
            week = "Tue";
        else if ( i == 2 )
            week = "Wed";
        else if ( i == 3 )
            week = "Thu";
        else if ( i == 4 )
            week = "Fri";
        else if ( i == 5 )
            week = "Sat";
        else if ( i == 6 )
            week = "Sun";
        int type;
        if ( date == m_today ) {
            type = 2;
            today = i;
        }
        else if ( date <= m_today && m_pCalendar->getCalendarTime( m_begin.addDays( i ) ) != -1 )
            type = 0;
        else
            type = 3;
        if ( change == 0 )
            m_pDays->addScrollViewList( day + "  " + week, type );
        else
            m_pDays->chageScrollViewList( i, day + "  " + week, type );
        QWidget *page = new QWidget( m_pDays->getScrollViewList().at( i )->viewport() );
        page->setBackgroundColor( m_color );
        m_pDays->getScrollViewList().at( i )->addChild( page );
        m_width = m_pDays->getScrollViewList().at( i )->viewport()->width() - 16;
        page->setFixedWidth( m_width );
        m_pages.append( page );
        m_loaded.append( 0 );
    }
    m_pDays->setshowPage( today );
    m_index = today;
    initData( today );
}

void NSSCalendarDlg::update()
{
    if ( m_pCalendar )
        delete m_pCalendar;
    m_pCalendar = 0;
    m_pCalendar = new NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" );
    initTabs( 1 );
}

// Opens the error book at the subject of the button.
void NSSCalendarDlg::showContent()
{
    if ( showing )
        return;
    showing = true;
    NSSErrorBookWindget *dlg = new NSSErrorBookWindget( this );
    dlg->setSubjectId( ( (NSSPushButton *)sender() )->nameText().toInt() );
    if ( dlg->exec() == QDialog::Accepted ) {
        QList<ErrorSubject> list = dlg->getConquerList();
        delete dlg;
        if ( list.count() ) {
            NSSPublic::PubIntoType = INTO_ERRORBOOK;
            NSSTester *tester = new NSSTester( 0, 0, this );
            tester->setTestList( list );
            tester->exec();
            delete tester;
            NSSPublic::PubIntoType = INTO_LEARN;
            update();
            showing = false;
        }
        else
            showing = false;
    }
    else {
        delete dlg;
        showing = false;
    }
}

// Deletes everything the user has done.
void NSSCalendarDlg::clear()
{
    if ( NMMessageDialog::information( this, tr( "是否清空所有数据？" ), tr( "是" ), tr( "否" ), QString::null ) != 1 )
        return;
    printf( "---------------  delete data--------------------\n" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/medal.mex" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/calendar.cax" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/ans/" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/notes/" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/imgs/" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/errorbook.dat" );
    DELETEDIR( QString( NSS_SETTINGS ) + "/favoritesbook.dat" );
    NSSMainWindow::RefreshCount();
    m_data.clear();
    if ( m_pCalendar )
        delete m_pCalendar;
    m_pCalendar = 0;
    m_pCalendar = new NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" );
    initTabs( 1 );
}

void NSSCalendarDlg::rightPage()
{
    m_begin = m_begin.addDays( m_dayCount );
    m_end = m_end.addDays( 7 );
    QString begin = QString::number( m_begin.year() ) + "." + QString::number( m_begin.month() ) + "."
        + QString::number( m_begin.day() );
    QString end = QString::number( m_end.year() ) + "." + QString::number( m_end.month() ) + "."
        + QString::number( m_end.day() );
    m_pDate->setText( tr( ( begin + "—" + end ).latin1() ) );
    initTabs( 1 );
}

void NSSCalendarDlg::leftPage()
{
    m_begin = m_begin.addDays( -m_dayCount );
    m_end = m_end.addDays( -m_dayCount );
    QString begin = QString::number( m_begin.year() ) + "." + QString::number( m_begin.month() ) + "."
        + QString::number( m_begin.day() );
    QString end = QString::number( m_end.year() ) + "." + QString::number( m_end.month() ) + "."
        + QString::number( m_end.day() );
    m_pDate->setText( tr( ( begin + "—" + end ).latin1() ) );
    initTabs( 1 );
}

void NSSCalendarDlg::initUI()
{
    m_data.setAutoDelete( true );
    m_pCalendar = 0;
    m_icon = QPixmap( NSS_PIC( "date_icon.png" ) );
    m_iconHit = QPixmap( NSS_PIC( "date_icon_hit.png" ) );
    m_color = QColor( 255, 255, 255 );
    m_dayCount = 7;
    setBackgroundColor( m_color );
    m_pCalendar = new NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" );
    QWidget *top = new QWidget( this );
    QPixmap back( NSS_PIC( "date_back.png" ) );
    top->setBackgroundPixmap( back );
    top->setFixedSize( back.size() );
    m_pDate = new NSSLearningLabel( top );
    m_pDate->setTextFormat( RichText );
    m_pDate->setFrameShape( QFrame::NoFrame );
    m_pDate->setImage( "date_mid" );
    m_pDate->setFixedSize( m_pDate->getImage().size() );
    m_pDate->setLine( 2 );
    m_pDate->setLabelColor( QColor( 0, 0, 0 ) );
    m_today = QDate::currentDate();
    m_begin = m_today.addDays( 1 - m_today.dayOfWeek() );
    m_end = m_today.addDays( m_dayCount - m_today.dayOfWeek() );
    QString begin = getChangeDate( m_begin );
    QString end = getChangeDate( m_end );
    m_pDate->setText( tr( ( begin + "—" + end ).latin1() ) );
    QFont font( "noah", 12, 50 );
    font.setWeight( 75 );
    m_pDate->setFont( font );
    m_pLeft = new NSSPushButton( top );
    m_pLeft->setBackgroundColor( m_color );
    m_pLeft->setNormalPixmap( QPixmap( NSS_PIC( "date_left.png" ) ) );
    m_pLeft->setHitPixmap( QPixmap( NSS_PIC( "date_left_hit.png" ) ) );
    m_pRight = new NSSPushButton( top );
    m_pRight->setBackgroundColor( m_color );
    m_pRight->setNormalPixmap( QPixmap( NSS_PIC( "date_right.png" ) ) );
    m_pRight->setHitPixmap( QPixmap( NSS_PIC( "date_right_hit.png" ) ) );
    m_pClear = new NSSPushButton( top );
    m_pClear->setNormalPixmap( QPixmap( NSS_PIC( "data_clear.png" ) ) );
    m_pClear->setHitPixmap( QPixmap( NSS_PIC( "data_clear_hit.png" ) ) );
    m_pClear->move( NSSPublic::getDesktopSize().width() - 220, 2 );
    m_pHelp = new NSSPushButton( top );
    m_pHelp->setNormalPixmap( QPixmap( NSS_PIC( "manage_help.png" ) ) );
    m_pHelp->setHitPixmap( QPixmap( NSS_PIC( "manage_help_hit.png" ) ) );
    m_pHelp->move( NSSPublic::getDesktopSize().width() - 121, 0 );
    m_pBack = new NSSPushButton( top );
    m_pBack->setNormalPixmap( QPixmap( NSS_PIC( "list_back.png" ) ) );
    m_pBack->setHitPixmap( QPixmap( NSS_PIC( "list_back_hit.png" ) ) );
    m_pBack->move( NSSPublic::getDesktopSize().width() - 63, 0 );
    QHBoxLayout *topLayout = new QHBoxLayout( top );
    topLayout->addSpacing( 5 );
    topLayout->addWidget( m_pLeft );
    topLayout->addWidget( m_pDate );
    topLayout->addWidget( m_pRight );
    topLayout->addStretch();
    m_pDays = new NSSDateWidget( this );
    connect( m_pDays, SIGNAL( showView(int) ), this, SLOT( showData(int) ) );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( top );
    layout->addWidget( m_pDays );
    connect( m_pHelp, SIGNAL( clicked() ), this, SLOT( help() ) );
    connect( m_pBack, SIGNAL( clicked() ), this, SLOT( back() ) );
    connect( m_pLeft, SIGNAL( clicked() ), this, SLOT( leftPage() ) );
    connect( m_pRight, SIGNAL( clicked() ), this, SLOT( rightPage() ) );
    connect( m_pClear, SIGNAL( clicked() ), this, SLOT( clear() ) );
    initTabs( 0 );
}
