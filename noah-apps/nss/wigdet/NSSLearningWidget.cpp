#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "../../noah-libs/libvideodecryptkey/videodecryptkey.h"
#include "NSSCalendarDom.h"
#include "NSSDriver.h"
#include <qpe/noahfileops.h>       // host builds
#include <qpe/noahrootfs.h>
#include "NSSLearningWidget.h"
#include "NSSManageDlg.h"
#include "NSSMedalDom.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSZhihongTextWindow.h"
#include "mycdqlabel.h"

#define NSS_TMP   QString( "/tmp/nss" )
#define NSS_MULT  ( NSS_TMP + "/mult/" )

#define NEEDED_SIZE   0x2346000

bool NSSLearningWidget::m_runap = false;

NSSLearningWidget::NSSLearningWidget( NSSDriver *driver, int type, int big, QWidget *parent )
    : QWidget( parent )
{
    m_pDriver = driver;
    m_big = big;
    m_type = type;
    m_subject = 0;
    m_kind = "0";
    m_key = "";
    m_caption = "";
    initUI();
}

NSSLearningWidget::~NSSLearningWidget()
{
    m_runap = false;
}

void NSSLearningWidget::setBtnSign()
{
    m_pButtonTimer->stop();
    m_pButtonTimer->start( 500, TRUE );
}

void NSSLearningWidget::initUI()
{
    m_pButton = new NSSPushButton( this );
    m_pName = new MyCDQLabel( this );
    m_pName->setTextFormat( RichText );
    m_pName->setFrameShape( QFrame::NoFrame );
    QPalette pal( m_pName->palette() );
    pal.setColor( QColorGroup::Text, QColor( 34, 155, 255 ) );
    m_pName->setPalette( pal );
    m_pDescribe = new MyCDQLabel( this );
    m_pDescribe->setTextFormat( RichText );
    m_pDescribe->setFrameShape( QFrame::NoFrame );
    QPalette pal2( m_pDescribe->palette() );
    pal2.setColor( QColorGroup::Text, QColor( 80, 80, 80 ) );
    m_pDescribe->setPalette( pal2 );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addSpacing( 10 );
    layout->addWidget( m_pButton );
    layout->addSpacing( 10 );
    layout->addWidget( m_pName );
    layout->addSpacing( 20 );
    layout->addWidget( m_pDescribe );
    m_pProgramTimer = new QTimer( this );
    connect( m_pProgramTimer, SIGNAL( timeout() ), this, SLOT( JifenFun() ) );
    m_pButtonTimer = new QTimer( this );
    connect( m_pButtonTimer, SIGNAL( timeout() ), this, SLOT( loadProject() ) );
}

// RE: not called. The texts between begin and end.
QStringList NSSLearningWidget::getParts( QString text, const QString &begin, const QString &end )
{
    QStringList list;
    QString rest( text );
    int from = rest.find( begin );
    int to = rest.find( end );
    while ( from != -1 && to != -1 ) {
        list.append( rest.mid( from + begin.length(), to - from - begin.length() ) );
        rest = rest.right( rest.length() - to - end.length() );
        from = rest.find( begin );
        to = rest.find( end );
    }
    return list;
}

// RE: not called.
QString NSSLearningWidget::breakText( const QString &text, int count )
{
    QString result( "" );
    QFont f = font();
    QFontMetrics fm( f );
    int w = fm.width( text );
    float lines = w / count;
    if ( w % count )
        lines += 1.0f;
    if ( lines > 1.0f ) {
        for ( int i = 0; i < lines; i++ ) {
            if ( text.mid( i * count, count - 1 ) != "" )
                result = result + text.mid( i * count, count - 1 ) + "<br>";
        }
    }
    else
        result = text;
    return result;
}

void NSSLearningWidget::setContent( void *data )
{
    if ( !data )
        return;
    MLLearningContent *item = (MLLearningContent *)data;
    QString name( item->name );
    if ( item->title != "" ) {
        name = item->title;
        m_title = item->title;
    }
    QString describe( item->describe );
    m_path = item->path;
    m_addr = item->addr;
    m_name = item->name;
    m_labFile = item->labFile;
    if ( m_pDriver ) {
        m_bookId = m_pDriver->m_iBookId;
        m_subject = m_pDriver->m_iSubject;
        QString key( m_path );
        key = key.replace( QRegExp( "\\/" ), "#" );
        m_key = QString::number( m_pDriver->m_iBookId ) + key;
    }
    QString pic( "test" );
    switch ( m_type ) {
    case VIDEO:
        m_name = m_name.stripWhiteSpace();
        m_film = NSSPublic::getAVXfFileNameById( m_name );
        if ( m_film.isEmpty() )
            pic = "video_play_none";
        else
            pic = "video_play";
        m_kind = "2";
        break;
    case FLASH:
        pic = "flash_play";
        m_kind = "3";
        break;
    case COURSEWARE:
        pic = "courseware_play";
        m_kind = "4";
        break;
    case TEXTBOOK:
        m_kind = "5";
        if ( m_labFile.compare( "典例精析" ) == 0 )
            pic = "analysis_typical";
        else if ( m_labFile.compare( "语法讲解" ) == 0 )
            pic = "grammar_say";
        else
            pic = "photo_text";
        break;
    case SKETCHPAD:
        pic = "mathematics_sketchpad";
        m_kind = "6";
        break;
    case WORDGAME:
        pic = "word_games";
        m_kind = "7";
        break;
    case REPEATER:
        pic = "text_repeater";
        m_kind = "8";
        break;
    case PHYSICS:
        pic = "laboratory_physicics";
        m_kind = "9";
        break;
    case CHEMISTRY:
        pic = "laboratory_chemical";
        m_kind = "10";
        break;
    case EXERCISE:
        if ( name.compare( "语法训练" ) == 0 )
            pic = "grammar";
        else
            pic = "synchronous_training";
        break;
    case EXAMINATION:
        pic = "simulation_examination";
        break;
    case NOPICTURE:
        pic = "";
        break;
    case MOREEXERCISE:
        pic = "more_exercises";
        break;
    case GUIDE:
        pic = "guide_play";
        m_kind = "11";
        break;
    }
    QPixmap normal( NSS_PIC( pic + ".png" ) );
    QPixmap hit( NSS_PIC( pic + ".png" ) );
    if ( m_big == 1 ) {
        normal = QPixmap( NSS_PIC( pic + "_big.png" ) );
        hit = QPixmap( NSS_PIC( pic + "_big.png" ) );
    }
    m_pButton->setNormalPixmap( normal );
    m_pButton->setHitPixmap( hit );
    m_pName->setFixedWidth( normal.width() );
    m_pDescribe->setFixedWidth( normal.width() );
    QString text = QTextCodec::codecForName( "GBK" )->fromUnicode( NSSPublic::getShortString(
        QTextCodec::codecForName( "GBK" )->toUnicode( name.latin1() ), m_pButton->width() * 2 - 10, m_pButton->font() ) );
    m_pName->setText( tr( text.latin1() ) );
    if ( describe != "" ) {
        m_pDescribe->setText( tr( describe.latin1() ) );
        m_pDescribe->show();
    }
    else
        m_pDescribe->hide();
    connect( m_pButton, SIGNAL( clicked() ), this, SLOT( setBtnSign() ) );
}

// RE: not called. The film of a name, beside the package and on the disks.
QString NSSLearningWidget::getAVXFile()
{
    m_name = m_name.stripWhiteSpace();
    m_caption = "学习 《" + m_name + "》海淀名师";
    QString file = QFileInfo( m_pDriver->getFile() ).dirPath() + "/" + m_name;
    QString result( "" );
    if ( QFile::exists( tr( ( file + ".avx" ).latin1() ) ) )
        result = file + ".avx";
    else if ( QFile::exists( tr( ( file + ".avy" ).latin1() ) ) )
        result = file + ".avy";
    else if ( QFile::exists( tr( ( "/mnt/UsrDisk/" + m_name + ".avx" ).latin1() ) ) )
        result = "/mnt/UsrDisk/" + m_name + ".avx";
    else if ( QFile::exists( tr( ( "/mnt/UsrDisk/" + m_name + ".avy" ).latin1() ) ) )
        result = "/mnt/UsrDisk/" + m_name + ".avy";
    else if ( QFile::exists( tr( ( "/mnt/UsrDisk/同步/" + m_name + ".avx" ).latin1() ) ) )
        result = "/mnt/UsrDisk/同步/" + m_name + ".avx";
    else if ( QFile::exists( tr( ( "/mnt/UsrDisk/同步/" + m_name + ".avy" ).latin1() ) ) )
        result = "/mnt/UsrDisk/同步/" + m_name + ".avy";
    else if ( QFile::exists( tr( ( "/mnt/mmc/" + m_name + ".avx" ).latin1() ) ) )
        result = "/mnt/mmc/" + m_name + ".avx";
    else if ( QFile::exists( tr( ( "/mnt/mmc/" + m_name + ".avy" ).latin1() ) ) )
        result = "/mnt/mmc/" + m_name + ".avy";
    else if ( QFile::exists( tr( ( "/mnt/mmc/同步/" + m_name + ".avx" ).latin1() ) ) )
        result = "/mnt/mmc/同步/" + m_name + ".avx";
    else if ( QFile::exists( tr( ( "/mnt/mmc/同步/" + m_name + ".avy" ).latin1() ) ) )
        result = "/mnt/mmc/同步/" + m_name + ".avy";
    return result;
}

// Writes the drawing for the mathematics program and gives its file name back.
QString NSSLearningWidget::saveDmsFile( QString text )
{
    QString file = NSS_MULT + "dmsfile.dsi";
    QString data( text );
    remove( NOAH_PATH_C( file.latin1() ) );
    FILE *f = fopen( NOAH_PATH_C( file.latin1() ), "w+" );
    if ( f ) {
        fwrite( data.latin1(), 1, strlen( data.latin1() ), f );
        fflush( f );
        fclose( f );
    }
    return file;
}

void NSSLearningWidget::addIntegral( int minutes )
{
    if ( minutes <= 0 )
        return;
    NSSCalendarDom( QString( NSS_SETTINGS ) + "/calendar.cax" ).addTime( minutes );
    int kind;
    if ( m_kind == "6" )
        kind = 9;
    else if ( m_kind == "9" )
        kind = 9;
    else if ( m_kind == "10" )
        kind = 9;
    else if ( m_kind == "8" )
        kind = 10;
    else if ( m_kind == "7" )
        kind = 11;
    else
        kind = 6;
    NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes, kind, 0 );
    if ( m_pDriver && minutes > 2 ) {
        NSSMedalDom medal;
        if ( !medal.addMedalItem( m_bookId, m_path, NSSMedalDom::READ, 1 ) )
            printf( "add medal failed!" );
    }
}

// Asks every half second whether the program is still there; counts the time when it is not.
void NSSLearningWidget::JifenFun()
{
    if ( !NSSPublic::program_exists_1( m_desktop ) ) {
        addIntegral( m_time.elapsed() / 60000 );
        m_runap = false;
    }
    else
        m_pProgramTimer->start( 500, TRUE );
}

void NSSLearningWidget::loadProject()
{
    switch ( m_type ) {
    case VIDEO:
    {
        QString film( m_film );
        if ( film.isEmpty() ) {
            NSSLOG( 287, ( "avx or avy file do not finded:%s", m_name.latin1() ) );
            QString text( "请从www.noahedu.com网站上下载名师视频文件:" );
            text += m_name;
            text += ".(avx、avy),放在u盘或者tf卡上.";
            NMMessageDialog::information( this, tr( text.latin1() ), tr( "确定" ), QString::null, QString::null );
        }
        else {
            m_caption = "学习 《" + m_name + "》海淀名师";
            if ( m_runap )
                return;
            m_runap = true;
#ifdef NOAH_HOST_ROOTFS     // host: the window goes on living meanwhile
            nssStart( "AVTeachplayer", QStringList( film ) );
            m_time.start();
            m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
#else
            QTime time;
            time.start();
            NSSPublic::execute( "AVTeachplayer", true, film.latin1(), (char *)0 );
            addIntegral( time.elapsed() / 60000 );
            m_runap = false;
#endif
        }
        break;
    }
    case FLASH:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_title + "》 Flash";
        DELETEDIR( NSS_MULT );
        CREATEDIR( NSS_MULT );
        int pos = 0;
        int size = 0;
        if ( !m_pDriver->getOtherFileLibAddr( m_addr.toInt(), pos, size ) ) {
            m_runap = false;
            return;
        }
        unsigned char head[0x10000];
        if ( GetDecryptKey_( m_pDriver->getFile().latin1(), pos, head ) == -1 ) {
            m_runap = false;
            return;
        }
        QString file = getTempFileName( NSS_MULT );
        if ( file.isEmpty() ) {
            m_runap = false;
            return;
        }
        FILE *f = fopen( NOAH_PATH_C( file.latin1() ), "w+" );
        if ( f ) {
            fwrite( head, 1, 0x10000, f );
            fflush( f );
            fclose( f );
#ifdef NOAH_HOST_ROOTFS
            QStringList args( m_pDriver->getFile() );
            args.append( QString::number( pos + 0x2800 ) );
            args.append( QString::number( size - 0x2800 ) );
            args.append( file );
            nssStart( "flash", args );
            m_time.start();
            m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
            break;
#else
            QTime time;
            time.start();
            NSSPublic::execute( "flash", true, m_pDriver->getFile().latin1(), QString::number( pos + 0x2800 ).latin1(),
                                QString::number( size - 0x2800 ).latin1(), file.latin1(), (char *)0 );
            addIntegral( time.elapsed() / 60000 );
            system( ( QString( "rm -rf " ) + NSS_MULT ).latin1() );
            m_runap = false;
#endif
        }
        m_runap = false;
        break;
    }
    case TEXTBOOK:
    {
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_name + "》 志鸿精华辅导";
        QString pwd = m_pDriver->getPwd();
        QTime time;
        time.start();
        NSSZhihongTextWindow *window = new NSSZhihongTextWindow( m_pDriver, this, "nss_hongzhitext" );
        window->setCatalogIndex( m_path );
        window->exec();
        delete window;
        addIntegral( time.elapsed() / 60000 );
        m_pDriver->cdDirAbsPath( pwd );
        m_runap = false;
        break;
    }
    case SKETCHPAD:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_addr + "》 动手做做看";
        DELETEDIR( NSS_MULT );
        if ( !checkDiskSize( "/mnt/UsrDisk", NEEDED_SIZE ) ) {
            m_runap = false;
            return;
        }
        CREATEDIR( NSS_MULT );
        QString pwd = m_pDriver->getPwd();
        m_pDriver->cdDirIndexAbsPath( m_path );
        QString content = m_pDriver->m_pContentDir->getKnowContent( NSS_MULT, false );
        QString file = saveDmsFile( content );
        NSSPublic::runDesktop( "apps2/dynamaths/01dms.desktop", 2, "-nss", file.latin1() );
        m_desktop = "apps2/dynamaths/01dms.desktop";
        m_time.start();
        m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
        m_pDriver->cdDirAbsPath( pwd );
        break;
    }
    case REPEATER:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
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
        m_caption = "学习 " + name;
        DELETEDIR( NSS_MULT );
        if ( !checkDiskSize( "/mnt/UsrDisk", NEEDED_SIZE ) ) {
            m_runap = false;
            return;
        }
        CREATEDIR( NSS_MULT );
        QString pwd = m_pDriver->getPwd();
        m_pDriver->cdDirIndexAbsPath( m_path );
        int mp3 = m_pDriver->m_pContentDir->getMp3Addr( m_addr.toInt() );
        int lrc = m_pDriver->m_pContentDir->getLrcAddr( m_addr.toInt() );
        // Vendor bug: this is the name of the file read before, the new one is known after setAddrReadOther().
        QString title = m_pDriver->getOtherName();
        m_pDriver->setAddrReadOther( mp3, NSS_MULT );
        QString mp3File = m_pDriver->getOtherFile();
        m_pDriver->setAddrReadOther( lrc, NSS_MULT );
        QString lrcFile = m_pDriver->getOtherFile();
#ifdef NOAH_HOST_ROOTFS
        // host: no program here takes the folder; 音乐天地 plays the recording and shows its text
        title = name;
        title.replace( QRegExp( "[/\\\\]" ), " " );
        const QString mp3Name = NSS_MULT + title + ".mp3";
        noahRename( tr( mp3File.latin1() ), tr( mp3Name.latin1() ) );
        noahRename( tr( lrcFile.latin1() ), tr( ( NSS_MULT + title + ".lrc" ).latin1() ) );
        nssStart( "audio", QStringList( mp3Name ) );
#else
        rename( mp3File.latin1(), ( NSS_MULT + title + ".mp3" ).latin1() );
        rename( lrcFile.latin1(), ( NSS_MULT + title + ".lrc" ).latin1() );
        QString dir = NSS_MULT;
        NSSPublic::runDesktop( "apps/2Improve/04reread.desktop", 2, "-d", dir.latin1() );
#endif
        m_desktop = "apps/2Improve/04reread.desktop";
        m_time.start();
        m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
        m_pDriver->cdDirAbsPath( pwd );
        break;
    }
    case PHYSICS:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_name + "》 物理实验室";
        DELETEDIR( NSS_MULT );
        if ( !checkDiskSize( "/mnt/UsrDisk", NEEDED_SIZE ) ) {
            m_runap = false;
            return;
        }
        CREATEDIR( NSS_MULT );
        m_pDriver->setReadLab( NSS_MULT );
        QString file = m_pDriver->getLabFile( NSS_MULT );
        QString cmd = file + " -p " + m_labFile;
        std::cout << "new PhysicsLaboratory data: " << cmd.latin1() << std::endl;
        NSSPublic::runDesktop( "apps2/virtuallab/00VLP.desktop", 3, file.latin1(), "-p", m_labFile.latin1() );
        m_desktop = "apps2/virtuallab/00VLP.desktop";
        m_time.start();
        m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
        break;
    }
    case CHEMISTRY:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_name + "》 化学实验室";
        DELETEDIR( NSS_MULT );
        if ( !checkDiskSize( "/mnt/UsrDisk", NEEDED_SIZE ) ) {
            m_runap = false;
            return;
        }
        CREATEDIR( NSS_MULT );
        m_pDriver->setReadLab( NSS_MULT );
        QString file = m_pDriver->getLabFile( NSS_MULT );
        QString cmd = file + " -p " + m_labFile;
        std::cout << "new ChemicalLaboratory data: " << cmd.latin1() << std::endl;
        NSSPublic::runDesktop( "/apps2/virtuallab/01VLC.desktop", 3, file.latin1(), "-p", m_labFile.latin1() );
        m_desktop = "/apps2/virtuallab/01VLC.desktop";
        m_time.start();
        m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
        break;
    }
    case EXERCISE:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        QTime time;
        time.start();
        QString pwd = m_pDriver->getPwd();
        m_pDriver->cdDirIndexAbsPath( m_path );
        NSSManageDlg *dlg = new NSSManageDlg( 0, m_pDriver );
        dlg->exec();
        m_result = dlg->m_result;
        delete dlg;
        int minutes = time.elapsed() / 60000;
        if ( minutes >= 3 )
            m_result.integral++;
        if ( m_result.full > 0 )
            m_result.type = 8;
        else
            m_result.type = 7;
        if ( m_result.integral > 0 )
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, m_result.integral, m_result.type, m_result.captured );
        m_pDriver->cdDirAbsPath( pwd );
        m_runap = false;
        break;
    }
    case MOREEXERCISE:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        QTime time;
        time.start();
        QString pwd = m_pDriver->getPwd();
        m_pDriver->cdDirIndexAbsPath( m_path );
        NSSManageDlg *dlg = new NSSManageDlg( 1, m_pDriver );
        dlg->exec();
        delete dlg;
        int minutes = time.elapsed() / 60000;
        if ( minutes > 0 )
            NSSCalendarDom( QString( NSS_SETTINGS ) + "/integral.inx" ).addTimeAddIntegral( minutes, minutes, 7, 0 );
        m_pDriver->cdDirAbsPath( pwd );
        m_runap = false;
        break;
    }
    case GUIDE:
    {
        if ( !m_pDriver )
            return;
        if ( m_runap )
            return;
        m_runap = true;
        m_caption = "学习 《" + m_name + "》 AVI视频";
        int pos = 0;
        int size = 0;
        if ( !m_pDriver->getOtherFileLibAddr( m_addr.toInt(), pos, size ) ) {
            m_runap = false;
            return;
        }
        NSSPublic::runDesktop( "/apps2/undisplay/AVTeachplayer.desktop", 3, m_pDriver->getFile().latin1(),
                               QString::number( pos ).latin1(), QString::number( size ).latin1() );
        m_desktop = "/apps2/undisplay/AVTeachplayer.desktop";
        m_time.start();
        m_pProgramTimer->start( NSS_FIRST_LOOK, TRUE );
        break;
    }
    }
}
