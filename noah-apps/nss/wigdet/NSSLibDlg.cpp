#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qapplication.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qobjectlist.h>
#include <qregexp.h>
#include <qscrollview.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSCalendarDom.h"
#include "NSSDriver.h"
#include "NSSLibDlg.h"
#include "NSSManageDlg.h"
#include "NSSMedalDom.h"
#include "NSSMultiListDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSSelectBook.h"
#include "NSSZhihongTextWindow.h"

#define NSS_MULT  ( QString( "/tmp/nss" ) + "/mult/" )

NSSLibDlg::NSSLibDlg( QString file, QWidget *parent, const char *, int subject )
    : NSSQDialog( parent, "libdialog" ), m_reserved( false )
{
    m_file = file;
    m_pDriver = new NSSDriver( file );
    if ( !m_pDriver ) {
        printf( "set file fail and return---------------\n" );
        return;
    }
    if ( subject >= 0 && subject < 9 )
        m_id = subject;
    m_chapterNames.setAutoDelete( true );
    m_chapters.setAutoDelete( true );
    m_sections.setAutoDelete( true );
    setBackgroundPixmap( QPixmap( NSS_PIC( "chapter_bg.bmp" ) ) );
    m_chapter = -1;
    m_section = -1;
    m_button = -1;
    m_pContent = 0;
    initUI();
    qApp->installEventFilter( this );
}

NSSLibDlg::~NSSLibDlg()
{
    DELETEDIR( NSS_MULT );
    if ( m_pDriver ) {
        delete m_pDriver;
        m_pDriver = 0;
    }
    m_sectionNames.clear();
    m_sectionCounts.clear();
    m_chapterNames.clear();
    m_sections.clear();
    m_chapters.clear();
    qApp->removeEventFilter( this );
}

void NSSLibDlg::closeDlg()
{
#ifdef NOAH_HOST_PORT
    // host: also while the program it started runs, in its own window
    if ( m_pTimer->isActive() ) {
        m_pTimer->stop();
        addIntegral( m_time.elapsed() / 60000, 0 );
        m_bBusy = false;
    }
#endif
    if ( !m_bBusy )
        close();
}

void NSSLibDlg::initChapter()
{
    int sections = m_sectionNames.size();
    int chapters = m_chapterNames.count();
    if ( !m_pContent ) {
        printf( "set viewport fail!!!!!!!!\n" );
        return;
    }
    int first = 0;
    QVBoxLayout *layout = new QVBoxLayout( m_pContent );
    for ( int i = 0; i < chapters; i++ ) {
        NSSChapterBtn *button = new NSSChapterBtn( tr( m_chapterNames.at( i )->latin1() ), m_pContent );
        m_chapters.append( button );
        connect( button, SIGNAL( clicked() ), this, SLOT( chapterBtnClicked() ) );
        int count = m_sectionCounts.at( i );
        layout->addWidget( button );
        button->show();
        m_pDriver->cdDir( i );
        if ( count > 0 ) {
            for ( int j = 0; j < count; j++ ) {
                if ( first + j < sections && m_sectionNames.at( first + j ) != "" ) {
                    NSSSectionBtn *section = new NSSSectionBtn( tr( m_sectionNames.at( first + j ).latin1() ), m_pContent );
                    connect( section, SIGNAL( clicked() ), this, SLOT( sectionBtnClicked() ) );
                    m_sections.append( section );
                    QVBoxLayout *row = new QVBoxLayout();
                    row->addWidget( section, 1, AlignRight );
                    row->setSpacing( 5 );
                    layout->addLayout( row );
                    section->hide();
                    QString key = "/" + QString::number( i ) + "/" + QString::number( m_pDriver->getOriginIndex( m_sectionNames.at( first + j ) ) );
                    NSSMedalDom medals;
                    NSSMedal medal = medals.getMedalItem( m_bookId, key );
                    section->setShowFlag( 0 );
                    if ( medal.awardCount > 0 ) {
                        if ( medal.readCount > 0 )
                            section->setShowFlag( 3 );
                        else
                            section->setShowFlag( 1 );
                    }
                    else if ( medal.readCount > 0 )
                        section->setShowFlag( 2 );
                }
            }
        }
        else {
            // The medal of the chapter itself; with lessons the button shows its arrow
            NSSMedalDom medals;
            NSSMedal medal = medals.getMedalItem( m_bookId, "/" + QString::number( i ) );
            button->setShowFlag( 0 );
            if ( medal.awardCount > 0 )
                button->setShowFlag( 3 );
            else if ( medal.readCount > 0 )
                button->setShowFlag( 4 );
        }
        first += count;
        layout->addSpacing( 5 );
        m_pDriver->backDir();
    }
}

// Cuts the text at a width, a letter takes 8, others 16.
QString NSSLibDlg::handleCaptionText( QString text, int width )
{
    if ( !( "" == text ) && text.length() > 8 ) {
        text = tr( text.latin1() );
        QString result( "" );
        int length = text.length();
        int w = 0;
        int i = 0;
        while ( i < length ) {
            uint c = text[i].unicode();
            if ( c == 0 ) {
                result += text[i];
                break;
            }
            if ( c < 0x80 ) {
                result += text[i];
                w += 8;
            }
            else {
                result += text[i];
                w += 16;
            }
            i++;
            if ( w >= width && i < length && i + 1 != length ) {
                result += "...";
                break;
            }
        }
        return QTextCodec::codecForName( "GBK" )->fromUnicode( result );
    }
    return text;
}

// Keeps what is to go into the calendar when the program has ended.
void NSSLibDlg::addCalendarContent( QString type, QString text )
{
    if ( !m_pDriver )
        return;
    QString key = m_pDriver->getIndexPwd();
    key = key.replace( QRegExp( "\\/" ), "#" );
    key = QString::number( m_bookId ) + key;
    QString name( "" );
    QStringList list = QStringList::split( "/", " " + m_pDriver->getPwd() + " " );
    if ( list.count() == 3 ) {
        name = list[0] + "《";
        name += list[1] + "》 ";
        name += list[2];
        name = name.stripWhiteSpace();
    }
    else
        name = m_pDriver->getPwd();
    name = "学习 " + name;
    if ( m_text != "" )
        m_text = text;
    else
        m_text = name;
    m_subject = m_pDriver->m_iSubject;
    m_key = key;
    m_kind = type;
    m_text = m_text;
}

void NSSLibDlg::initUI()
{
    m_bBusy = false;
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( JifenFun() ) );
    m_chapterNames.clear();
    m_sectionNames.clear();
    m_sectionCounts.clear();
    m_sections.clear();
    m_chapters.clear();
    m_chapter = -1;
    m_section = -1;
    m_button = -1;
    bool ok = true;
    if ( !getChaptersList( m_pDriver, m_chapterNames ) ) {
        m_chapterNames.clear();
        printf( "read chapter fail---------------\n" );
        ok = false;
    }
    int chapters = m_chapterNames.count();
    int count = 0;
    QList<QString> list;
    list.setAutoDelete( true );
    for ( int i = 0; i < chapters; i++ ) {
        if ( !getSectionList( m_pDriver, i, list ) ) {
            list.clear();
            printf( "read section fail----------\n" );
            continue;
        }
        count = list.count();
        if ( m_pDriver->m_pDir->getDirContentSign( i ) == 0x90 || m_pDriver->m_pDir->getDirMark( i ) == 2 ) {
            list.clear();
            m_opened.push_back( 0 );
            m_sectionCounts.push_back( 0 );
            continue;
        }
        for ( int j = 0; j < count; j++ )
            m_sectionNames.push_back( *list.at( j ) );
        m_sectionCounts.push_back( count );
        list.clear();
        m_opened.push_back( 0 );
    }
    QString grade = m_pDriver->m_strGrade;
    QString press = m_pDriver->m_strPress;
    QString subject = m_pDriver->getSubjectInfo();
    QString title = grade + "-" + subject + "(" + press + ")";
    if ( title.length() < 4 )
        title = "无效资源包";
    m_bookId = m_pDriver->m_iBookId;
    QLabel *label = new QLabel( tr( handleCaptionText( title, 130 ).latin1() ), this );
    label->show();
    label->setBackgroundOrigin( WindowOrigin );
    label->setAlignment( AlignVCenter );
    label->setBackgroundPixmap( QPixmap( NSS_PIC( "list_title_back.png" ) ) );
    QHBoxLayout *top = new QHBoxLayout();
    top->setMargin( 5 );
    top->addSpacing( 25 );
    top->addWidget( label );
    top->addStretch();
    QPixmap normal( NSS_PIC( "change_nor.png" ) );
    QPixmap hit( NSS_PIC( "change_hit.png" ) );
    NSSPushButton *change = new NSSPushButton( normal, hit, this );
    change->setFixedSize( normal.size() );
    change->setGrayPixmap( QPixmap( NSS_PIC( "change_gry.png" ) ) );
    connect( change, SIGNAL( clicked() ), this, SLOT( changeBook() ) );
    normal = QPixmap( NSS_PIC( "manage_help.png" ) );
    hit = QPixmap( NSS_PIC( "manage_help_hit.png" ) );
    NSSPushButton *helpButton = new NSSPushButton( normal, hit, this );
    helpButton->setFixedSize( normal.size() );
    connect( helpButton, SIGNAL( clicked() ), this, SLOT( help() ) );
    normal = QPixmap( NSS_PIC( "manage_close.png" ) );
    hit = QPixmap( NSS_PIC( "manage_close_hit.png" ) );
    NSSPushButton *closeButton = new NSSPushButton( normal, hit, this );
    closeButton->setFixedSize( normal.size() );
    connect( closeButton, SIGNAL( clicked() ), this, SLOT( closeDlg() ) );
    change->move( 178, 0 );
    helpButton->move( NSSPublic::getDesktopSize().width() - 86, 0 );
    closeButton->move( NSSPublic::getDesktopSize().width() - 48, 0 );
    change->show();
    helpButton->show();
    closeButton->show();
    QScrollView *view = new QScrollView( this );
    view->setBackgroundColor( white );
    view->viewport()->setBackgroundColor( white );
    view->setFrameStyle( 0 );
    m_pContent = new QWidget( view->viewport() );
    m_pContent->setBackgroundColor( white );
    view->addChild( m_pContent );
    view->show();
    QHBoxLayout *middle = new QHBoxLayout();
    middle->addSpacing( 15 );
    middle->addWidget( view );
    middle->addSpacing( 15 );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addLayout( top );
    layout->addSpacing( 10 );
    layout->addLayout( middle );
    layout->addSpacing( 15 );
    if ( ok )
        initChapter();
}

void NSSLibDlg::changeBook()
{
    std::cout << "changeBook  id = " << m_id << ";;;;;" << NSSPublic::LibBookidTosurfaceBookid( m_id ) << std::endl;
    QString file;
    NSSSelectBook *dlg = new NSSSelectBook( m_id, this, "nss_selectbook" );
    if ( dlg->exec() == QDialog::Accepted )
        file = dlg->getSelectedBook();
    delete dlg;
    if ( !file.isEmpty() ) {
        if ( m_file != file ) {
            if ( m_pDriver )
                delete m_pDriver;
            m_pDriver = new NSSDriver( file );
            if ( !m_pDriver ) {
                printf( "set file fail and return---------------\n" );
                return;
            }
            m_sections.clear();
            m_chapters.clear();
            QObjectListIt it( *children() );
            QObject *o;
            while ( ( o = it.toFirst() ) ) {
                delete o;
                ++it;
            }
            m_file = file;
            initUI();
        }
    }
}

void NSSLibDlg::addIntegral( int minutes, int integral )
{
    if ( minutes > 0 ) {
        NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addTime( minutes );
        int type;
        if ( m_kind == "6" )
            type = 9;
        else if ( m_kind == "9" )
            type = 9;
        else if ( m_kind == "10" )
            type = 9;
        else if ( m_kind == "8" )
            type = 10;
        else if ( m_kind == "7" )
            type = 11;
        else
            type = 6;
        NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes + integral, type, integral );
        if ( m_pDriver && minutes >= 3 ) {
            NSSMedalDom medal;
            QString path = "/" + QString::number( m_chapter ) + "/" + QString::number( m_section );
            if ( !medal.addMedalItem( m_bookId, path, NSSMedalDom::READ, 1 ) )
                printf( "add medal failed!" );
        }
    }
    else if ( integral > 0 ) {
        NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes + integral, 6, integral );
    }
    if ( minutes + integral > 0 ) {
        RZCalendarContent item;
        item.subject = m_subject;
        item.path = m_key;
        item.showType = m_kind;
        item.showContent = m_text;
        NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addCalendarItem( item );
    }
}

// Waits for the end of the program and then adds the time and the medals.
void NSSLibDlg::JifenFun()
{
    if ( !NSSPublic::program_exists( m_desktop ) ) {
        addIntegral( m_time.elapsed() / 60000, 0 );
        if ( m_button != -1 && m_button < (int)m_sections.count() ) {
            NSSSectionBtn *button = m_sections.at( m_button );
            NSSMedalDom medals;
            NSSMedal medal = medals.getMedalItem( m_bookId, "/" + QString::number( m_chapter ) + "/" + QString::number( m_section ) );
            button->setShowFlag( 0 );
            if ( medal.awardCount > 0 ) {
                if ( medal.readCount > 0 )
                    button->setShowFlag( 3 );
                else
                    button->setShowFlag( 1 );
            }
            else if ( medal.readCount > 0 )
                button->setShowFlag( 2 );
        }
        else if ( m_chapter != -1 && m_button == -1 ) {
            NSSChapterBtn *button = m_chapters.at( m_chapter );
            NSSMedalDom medals;
            NSSMedal medal = medals.getMedalItem( m_bookId, "/" + QString::number( m_chapter ) );
            button->setShowFlag( 0 );
            if ( medal.awardCount > 0 )
                button->setShowFlag( 3 );
            else if ( medal.readCount > 0 )
                button->setShowFlag( 4 );
        }
        m_bBusy = false;
    } else
        m_pTimer->start( 500, true );
}

// Opens what is behind a directory. Films are looked for beside the package and
// on the disk and the card.
void NSSLibDlg::interOtherUI( int sign, int )
{
    switch ( sign ) {
    case 0x40:
    {
        if ( m_bBusy )
            return;
        m_bBusy = true;
        m_pDriver->cdDir( 0 );
        QTime time;
        time.start();
        NSSZhihongTextWindow *dlg = new NSSZhihongTextWindow( m_pDriver, this, "nss_hongzhitext" );
        dlg->setCatalogIndex( m_pDriver->getIndexPwd() );
        dlg->exec();
        delete dlg;
        addCalendarContent( "5", "" );
        addIntegral( time.elapsed() / 60000, 0 );
        m_pDriver->backDir();
        m_bBusy = false;
        break;
    }
    case 0x50:
    {
        if ( m_bBusy )
            return;
        m_bBusy = true;
        NSSMultiListDlg *dlg = new NSSMultiListDlg( m_pDriver, m_pDriver->m_strName, this );
        dlg->exec();
        delete dlg;
        m_bBusy = false;
        break;
    }
    case 0x70:
    {
        if ( m_bBusy )
            return;
        int subject = m_pDriver->m_iSubject;
        m_bBusy = true;
        QTime time;
        time.start();
        int mode = subject != 3 ? NSSTester::STUDY : NSSTester::EXERCISE;
        NSSManageDlg *dlg = new NSSManageDlg( mode, m_pDriver );
        dlg->exec();
        m_result = dlg->m_result;
        delete dlg;
        int minutes = time.elapsed() / 60000;
        if ( mode == NSSTester::EXERCISE ) {
            if ( minutes >= 3 )
                m_result.integral++;
            if ( m_result.full > 0 )
                m_result.type = 8;
            else
                m_result.type = 7;
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, m_result.integral, m_result.type, m_result.captured );
        }
        else {
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes, 7, 0 );
        }
        m_bBusy = false;
        break;
    }
    case 0x80:
    {
        if ( !m_pDriver || !m_pDriver->m_pContentDir || m_pDriver->m_pContentDir->m_iCourseCount != 1 )
            return;
        if ( m_bBusy )
            return;
        m_bBusy = true;
        m_pDriver->setAddrReadOther( m_pDriver->m_pContentDir->getCourseAddr( 0 ), NSS_MULT );
        NSSPublic::runDesktop( "/apps2/undisplay/neplayer.desktop", 4, m_pDriver->getFile().latin1(),
                               QString::number( m_pDriver->m_iOtherPos ).latin1(),
                               QString::number( m_pDriver->m_iOtherSize ).latin1(), "2" );
        m_desktop = "apps2/undisplay/neplayer.desktop";
        m_time.start();
        m_pTimer->start( NSS_FIRST_LOOK, true );
        addCalendarContent( "4", "" );
        break;
    }
    case 0x60:
    {
        if ( m_bBusy )
            return;
        m_bBusy = true;
        QString name = m_pDriver->m_pContentDir->getKnowContent( "/tmp/nss", false );
        if ( name.find( ";" ) == -1 ) {
            QString path = m_pDriver->getFile();
            int pos = path.find( "/" );
            QString dir( "" );
            while ( pos != -1 ) {
                dir = dir + path.left( pos + 1 );
                path = path.right( path.length() - pos - 1 );
                pos = path.find( "/" );
            }
            name = name.stripWhiteSpace();
            QString film = dir + name;
            QString file( "" );
            if ( QFile::exists( tr( ( film + ".avx" ).latin1() ) ) )
                file = film + ".avx";
            else if ( QFile::exists( tr( ( film + ".avy" ).latin1() ) ) )
                file = film + ".avy";
            else if ( QFile::exists( tr( ( "/mnt/UsrDisk/" + name + ".avx" ).latin1() ) ) )
                file = "/mnt/UsrDisk/" + name + ".avx";
            else if ( QFile::exists( tr( ( "/mnt/UsrDisk/" + name + ".avy" ).latin1() ) ) )
                file = "/mnt/UsrDisk/" + name + ".avy";
            else if ( QFile::exists( tr( ( "/mnt/UsrDisk/同步/" + name + ".avx" ).latin1() ) ) )
                file = "/mnt/UsrDisk/同步/" + name + ".avx";
            else if ( QFile::exists( tr( ( "/mnt/UsrDisk/同步/" + name + ".avy" ).latin1() ) ) )
                file = "/mnt/UsrDisk/同步/" + name + ".avy";
            else if ( QFile::exists( tr( ( "/mnt/mmc/" + name + ".avx" ).latin1() ) ) )
                file = "/mnt/mmc/" + name + ".avx";
            else if ( QFile::exists( tr( ( "/mnt/mmc/" + name + ".avy" ).latin1() ) ) )
                file = "/mnt/mmc/" + name + ".avy";
            else if ( QFile::exists( tr( ( "/mnt/mmc/同步/" + name + ".avx" ).latin1() ) ) )
                file = "/mnt/mmc/同步/" + name + ".avx";
            else if ( QFile::exists( tr( ( "/mnt/mmc/同步/" + name + ".avy" ).latin1() ) ) )
                file = "/mnt/mmc/同步/" + name + ".avy";
            else {
                NSSLOG( 982, ( "avx or avy file do not finded:%s", name.latin1() ) );
                QString text = "请从www.noahedu.com网站上下载名师视频文件:";
                text += QFileInfo( film ).fileName();
                text += ".(avx、avy),放在u盘或者tf卡上.";
                NMMessageDialog::information( this, tr( text.latin1() ), tr( "确定" ), QString::null, QString::null );
#ifdef NOAH_HOST_PORT
                m_bBusy = false;
#endif
                return;
            }
            NSSLOG( 991, ( "avx or avy file do finded:%s", file.latin1() ) );
            // Vendor bug: m_bBusy is set already, the film is never started here,
            // and the dialog no longer closes.
#ifdef NOAH_HOST_PORT
            {
#else
            if ( !m_bBusy ) {
#endif
                m_bBusy = true;
                NSSPublic::runDesktop( "/apps2/undisplay/AVTeachplayer.desktop", 1, file.latin1() );
                m_desktop = "/apps2/undisplay/AVTeachplayer.desktop";
                m_time.start();
                m_pTimer->start( NSS_FIRST_LOOK, true );
                addCalendarContent( "2", "学习 《" + name + "》海淀名师" );
#ifdef NOAH_HOST_PORT
                return;
#endif
            }
#ifndef NOAH_HOST_PORT
            else
                return;
#endif
        }
        m_bBusy = false;
        break;
    }
    }
}

void NSSLibDlg::sectionBtnHandle( int index, NSSSectionBtn *button )
{
    int chapter = -1;
    int first = 0;
    int count = m_sectionCounts.size();
    for ( int i = 0; i < count; i++ ) {
        if ( i > 0 )
            first += m_sectionCounts.at( i - 1 );
        if ( index < first ) {
            chapter = i - 1;
            break;
        }
        if ( index < first + m_sectionCounts.at( i ) ) {
            chapter = i;
            break;
        }
    }
    if ( chapter < 0 ) {
        printf( "sectionBtnClicked chIndex error----------\n" );
        return;
    }
    m_chapter = chapter;
    int section;
    if ( chapter == 0 )
        section = index;
    else
        section = index - first;
    m_section = section;
    if ( !m_pDriver )
        return;
    m_pDriver->cdDir( chapter );
    if ( m_pDriver->m_pDir ) {
        if ( m_pDriver->m_pDir->m_iCount <= 0 ) {
            printf( "section count error------------\n" );
            return;
        }
        m_pDriver->cdDir( m_sectionNames.at( index ) );
        if ( m_pDriver->m_iSign != 0x90 ) {
            if ( m_pDriver->m_iMark == 1 )
                interOtherUI( m_pDriver->m_pDir->getDirContentSign( 0 ), 0 );
            else
                interOtherUI( m_pDriver->m_iSign, chapter );
        }
        NSSMedalDom medals;
        NSSMedal medal = medals.getMedalItem( m_bookId, m_pDriver->getIndexPwd() );
        if ( !button && m_button != -1 && m_button < (int)m_sections.count() )
            button = m_sections.at( m_button );
        if ( button ) {
            button->setShowFlag( 0 );
            if ( medal.awardCount > 0 ) {
                if ( medal.readCount > 0 )
                    button->setShowFlag( 3 );
                else
                    button->setShowFlag( 1 );
            }
            else if ( medal.readCount > 0 )
                button->setShowFlag( 2 );
        }
        m_pDriver->backDir();
    }
    m_pDriver->backDir();
}

void NSSLibDlg::sectionBtnClicked()
{
    if ( m_bBusy )
        return;
    NSSSectionBtn *button = (NSSSectionBtn *)sender();
    int index = -1;
    int count = m_sections.count();
    for ( int i = 0; i < count; i++ ) {
        if ( button == m_sections.at( i ) ) {
            index = i;
            m_button = i;
            break;
        }
    }
    if ( index < 0 ) {
        printf( "sectionBtnClicked index error----------\n" );
        return;
    }
    sectionBtnHandle( index, button );
}

// Opens or closes a chapter, or starts what is directly behind it.
bool NSSLibDlg::chapterBtnHandle( int index, NSSChapterBtn *button )
{
    m_opened.at( index ) = !m_opened.at( index );
    bool search = !button;
    if ( !m_pDriver->m_pDir )
        return search;
    int sign = m_pDriver->m_pDir->getDirContentSign( index );
    switch ( sign ) {
    case 0x70: {
        int subject = m_pDriver->m_iSubject;
        m_pDriver->cdDir( index );
        QTime time;
        time.start();
        int mode = subject != 3 ? NSSTester::STUDY : NSSTester::EXERCISE;
        NSSManageDlg *dlg = new NSSManageDlg( mode, m_pDriver );
        dlg->exec();
        m_result = dlg->m_result;
        delete dlg;
        int minutes = time.elapsed() / 60000;
        if ( mode == NSSTester::EXERCISE ) {
            if ( minutes >= 3 )
                m_result.integral++;
            if ( m_result.full > 0 )
                m_result.type = 8;
            else
                m_result.type = 7;
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, m_result.integral, m_result.type, m_result.captured );
        }
        else {
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes, 7, 0 );
        }
        break;
    }
    case 0x80: {
        m_pDriver->cdDir( index );
        if ( m_pDriver->m_pContentDir && !m_bBusy ) {
            m_bBusy = true;
            m_pDriver->setAddrReadOther( m_pDriver->m_pContentDir->getCourseAddr( 0 ), NSS_MULT );
            NSSPublic::runDesktop( "/apps2/undisplay/neplayer.desktop", 4, m_pDriver->getFile().latin1(),
                                   QString::number( m_pDriver->m_iOtherPos ).latin1(),
                                   QString::number( m_pDriver->m_iOtherSize ).latin1(), "2" );
            // Vendor bug: waits for the end of another program than the one it started.
#ifdef __mips__
            m_desktop = "apps/2Improve/04reread.desktop";
#else
            m_desktop = "apps2/undisplay/neplayer.desktop";
#endif
            m_time.start();
            m_pTimer->start( NSS_FIRST_LOOK, true );
            addCalendarContent( "4", "" );
        }
        break;
    }
    default: {
        int first = 0;
        for ( int i = 0; i < index; i++ )
            first += m_sectionCounts.at( i );
        int count = m_sectionCounts.at( index );
        if ( m_opened.at( index ) == 1 ) {
            if ( first >= (int)m_sections.count() ) {
                printf( "chapterBtnClicked set show error----------\n" );
                return search;
            }
            for ( int i = 0; i < count; i++ )
                m_sections.at( first + i )->show();
        }
        else {
            if ( first >= (int)m_sections.count() ) {
                printf( "chapterBtnClicked set hide error----------\n" );
                return search;
            }
            for ( int i = 0; i < count; i++ )
                m_sections.at( first + i )->hide();
        }
        return search;
    }
    }
    NSSMedalDom medals;
    NSSMedal medal = medals.getMedalItem( m_bookId, m_pDriver->getIndexPwd() );
    if ( !button && m_chapter != -1 )
        button = m_chapters.at( m_chapter );
    if ( button ) {
        button->setShowFlag( 0 );
        if ( medal.awardCount > 0 )
            button->setShowFlag( 3 );
        else if ( medal.readCount > 0 )
            button->setShowFlag( 4 );
    }
    m_pDriver->backDir();
    return search;
}

void NSSLibDlg::enterClicked()
{
    for ( int i = 0; i < m_chapters.count(); i++ ) {
        if ( m_chapters.at( i )->hasFocus() ) {
            m_chapter = i;
            if ( !chapterBtnHandle( i, 0 ) ) {
                if ( m_chapter != -1 ) {
                    NSSChapterBtn *button = m_chapters.at( m_chapter );
                    switch ( button->m_showFlag ) {
                    case 1:
                        button->setShowFlag( 2 );
                        break;
                    case 2:
                        button->setShowFlag( 1 );
                        break;
                    }
                }
            }
            return;
        }
    }
    for ( int i = 0; i < m_sections.count(); i++ ) {
        if ( m_sections.at( i )->hasFocus() ) {
            m_button = i;
            int chapter = -1;
            int first = 0;
            for ( int j = 0; j < (int)m_sectionCounts.size(); j++ ) {
                if ( j > 0 )
                    first += m_sectionCounts.at( j - 1 );
                if ( (int)i < first ) {
                    chapter = j - 1;
                    break;
                }
                if ( (int)i < first + m_sectionCounts.at( j ) ) {
                    chapter = j;
                    break;
                }
            }
            if ( chapter < 0 ) {
                printf( "enterClicked chIndex error----------\n" );
                return;
            }
            m_chapter = chapter;
            sectionBtnHandle( i, 0 );
            return;
        }
    }
}

bool NSSLibDlg::eventFilter( QObject *o, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress && ( (QKeyEvent *)e )->key() == Key_Enter )
        enterClicked();
    return QObject::eventFilter( o, e );
}

void NSSLibDlg::chapterBtnClicked()
{
    NSSChapterBtn *button = (NSSChapterBtn *)sender();
    int index = -1;
    int count = m_chapters.count();
    for ( int i = 0; i < count; i++ ) {
        if ( button == m_chapters.at( i ) ) {
            index = i;
            m_chapter = i;
            break;
        }
    }
    if ( index < 0 ) {
        printf( "chapterBtnClicked index error----------\n" );
        return;
    }
    chapterBtnHandle( index, button );
}
