/*
 * NMFileSearch -- see nmfilesearch.h. Bodies follow the vendor disassembly and decompile.
 *
 * Fixed sizes and positions (window-size pass: do not change here):
 *   line edit setGeometry(18,32,218,24); OK button setGeometry(240,30,60,28);
 *   prompt "Input:" at (18,26); result page: pixmap pics/np1000/systemsettings/tis_1.png
 *   centred with (320 - width)/2 at y=60; status text at (x+60,88) and (x+60,110);
 *   repaint(0,0,width(),height()).
 * RE: the vendor makes a virtual call on a member of the result window (vtable slot 139)
 * in showResult; not reproduced yet (see notes). The search output lines are accumulated
 * in an unused 100 KB stack buffer in the vendor; not reproduced.
 */
#include "nmfilesearch.h"
#include "gbkstring.h"
#include "nmsearchresult.h"
#include "nmresultview.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif

NMFileSearch::NMFileSearch( QWidget * parent, const char * name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f, TRUE ),     // vendor: hasTaskBar = TRUE
      m_pResult( 0 ), m_searchDir( "." )
{
    m_found = FALSE;
    setName( "FileSearch" );
    setWFlags( getWFlags() | WStyle_ContextHelp );
    // vendor: the byte at +0x30 is libqte's np1500 QWidget::qt_vendor_reserved
    // (the title-bar Close acts as "back to the previous window").
    qt_vendor_reserved = TRUE;

    setCaption( tr( "Search" ) );

    m_pLineEdit = new QLineEdit( this, 0 );
    m_pLineEdit->setFrame( FALSE );
    m_pLineEdit->setGeometry( 18, 32, 218, 24 );
    connect( m_pLineEdit, SIGNAL( returnPressed() ), this, SLOT( showResult() ) );

    m_pOkButton = new QPushButton( this, 0 );
    m_pOkButton->setText( tr( "OK" ) );
    m_pOkButton->setGeometry( 240, 30, 60, 28 );
    connect( m_pOkButton, SIGNAL( clicked() ), this, SLOT( showResult() ) );

    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir()
                                  + "pics/np1000/systemsettings/search_bg.png" ) );
}

NMFileSearch::~NMFileSearch()
{
}

void NMFileSearch::setText( const QString & text )
{
    m_pLineEdit->setText( text );
}

QString NMFileSearch::text() const
{
    return m_pLineEdit->text();
}

QString NMFileSearch::searchDir() const
{
    return m_searchDir;
}

void NMFileSearch::setSearchDir( QString dir )
{
    qDebug( "#%s#\n", "void NMFileSearch::setSearchDir(QString)" );
    m_searchDir = dir;
}

void NMFileSearch::search( QString keyword )
{
    // Quotes are dropped; each letter A..Z becomes a case-insensitive class [Xx].
    keyword = keyword.replace( QRegExp( "\"", TRUE, FALSE ), QString( "" ) );
    QString letter;                                   // vendor: one local, reset per letter
    for ( int c = 'A'; c != 'Z' + 1; c++ ) {
        letter = "";
        letter += (char)c;
        keyword = keyword.replace( QRegExp( letter, FALSE, FALSE ),
                                   QString( "[%1%2]" ).arg( letter, 0 ).arg( letter.lower(), 0 ) );
    }

#ifdef NOAH_HOST_ROOTFS
    QStringList roots;
    if ( m_searchDir.compare( QString( "/mnt" ) ) == 0 )
        roots << "/mnt/mmc/" << "/mnt/UsrDisk/";
    else
        roots << m_searchDir;
    for ( QStringList::Iterator r = roots.begin(); r != roots.end(); ++r ) {
        QStringList found = noahFind( *r, "*" + keyword + "*" );
        for ( QStringList::Iterator f = found.begin(); f != found.end(); ++f ) {
            // The roots of the two storage areas are not results.
            if ( *f == "/mnt/UsrDisk/" || *f == "/mnt/mmc/"
                 || *f == "/mnt/UsrDisk" || *f == "/mnt/mmc" )
                continue;
            m_found = TRUE;
            m_pResult->insertItem( *f );
        }
    }
#else
    QString cmd = QString( "find %1 -name \"*%2*\"" ).arg( m_searchDir, 0 ).arg( keyword, 0 );
    if ( m_searchDir.compare( QString( "/mnt" ) ) == 0 )
        cmd = QString( "find /mnt/mmc/ /mnt/UsrDisk/ -name \"*%1*\"" ).arg( keyword, 0 );

    printf( "search string:%s#\n", QTextCodec::codecForName( "gbk", 0 )->fromUnicode( cmd ).data() );

    // RE vendor 0x42a600 (2026-12-18 recheck; this was left out as "dead"): the
    // vendor zeroes a 102400-byte stack buffer (dynamic frame via subu
    // sp,sp,0x111e0 at 0x42a640; memset at 0x42abd0) and strcat()s every fgets
    // result into it (0x42acd8). The buffer is never read, but the strcat has
    // no bound: more than 100 KB of find output overruns the stack. Reproduced
    // literally, as is the unchecked popen (0x42ac44; fgets(NULL) crashes) and
    // the per-use codecForName("gbk"). The skip set and its order
    // ("/mnt/UsrDisk/", "/mnt/mmc/", "/mnt/UsrDisk", "/mnt/mmc"), m_found (byte
    // +0xfc), m_pResult (+0xe0), insertItem and the per-line memset(line,0,0xff)
    // match the vendor.
    char line[0xff];
#ifdef __mips__
    char all[102400];
    memset( all, 0, sizeof( all ) );
#endif
    memset( line, 0, 0xff );
    FILE * fp = popen( QTextCodec::codecForName( "gbk", 0 )->fromUnicode( cmd ).data(), "r" );
#ifndef __mips__
    if ( !fp )
        return;
#endif
    while ( fgets( line, 0xff, fp ) != 0 ) {
#ifdef __mips__
        strcat( all, line );
#endif
        QString s = QTextCodec::codecForName( "gbk", 0 )->toUnicode( line );
        s = s.stripWhiteSpace();
        // The roots of the two storage areas are not results.
        bool skip = s.compare( QString( "/mnt/UsrDisk/" ) ) == 0
                 || s.compare( QString( "/mnt/mmc/" ) ) == 0
                 || s.compare( QString( "/mnt/UsrDisk" ) ) == 0
                 || s.compare( QString( "/mnt/mmc" ) ) == 0;
        if ( !skip ) {
            if ( !m_found )
                m_found = TRUE;
            m_pResult->insertItem( s );
        }
        memset( line, 0, 0xff );
    }
    pclose( fp );
#endif
}

void NMFileSearch::showResult()
{
    if ( m_pResult == 0 ) {
        qDebug( "####here####\n" );
        m_pResult = new NMSearchResult( 0, 0, 0, 0 );
        connect( m_pResult, SIGNAL( fileChanged(E_TreatType ,QString ) ),
                 this, SIGNAL( fileChanged(E_TreatType ,QString ) ) );
        connect( m_pResult, SIGNAL( clickDirItem(QString ) ),
                 this, SIGNAL( entryDir(QString ) ) );
        connect( m_pResult, SIGNAL( clickDirItem(QString ) ),
                 this, SLOT( accept() ) );
    }
    // Vendor 0x42bf40: the result list is cleared every time (QListView::clear,
    // vtable slot 139, via m_pResult+0xd8) -- also right after creating the
    // dialog (the create path jumps back to this call at 0x42c924).
    m_pResult->m_pView->clear();
#ifdef NOAH_HOST_ROOTFS
    m_pResult->m_pView->noahForgetClick();
#endif
    m_found = FALSE;

    QPainter p( this );
    QPixmap pix( QPEApplication::qpeDir() + "pics/np1000/systemsettings/tis_1.png", 0, QPixmap::Auto );
#ifdef NOAH_HOST_RESIZE
    int x = ( width() - pix.width() ) / 2;
#else
    int x = ( 320 - pix.width() ) / 2;
#endif
    p.drawPixmap( x, 60, pix, 0, 0, -1, -1 );
    p.drawText( x + 60, 88, gbkString( "\xcb\xd1\xcb\xf7\xd6\xd0..." ), -1 );        // 搜索中...
    p.drawText( x + 60, 110, gbkString( "\xc7\xeb\xc9\xd4\xba\xf2..." ), -1 );      // 请稍候...

    search( m_pLineEdit->text() );

    if ( m_found ) {
        m_pResult->showMaximized();
        hide();
        m_pResult->selectedFirstItem();
        m_pResult->setActiveWindow();
    } else {
        Global::hideInputMethod();
        repaint( 0, 0, width(), height(), TRUE );
        QMessageBox::warning( this,
            gbkString( "\xcb\xd1\xcb\xf7\xcd\xea\xb1\xcf" ),              // 搜索完毕
            gbkString( "\xc3\xbb\xd3\xd0\xd5\xd2\xb5\xbd\xcf\xe0\xd3\xa6\xb5\xc4\xce\xc4\xbc\xfe!" ), // 没有找到相应的文件!
            gbkString( "\xc8\xb7\xb6\xa8" ) );                               // 确定
    }
}

void NMFileSearch::closeEvent( QCloseEvent * e )
{
    Global::hideInputMethod();
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

void NMFileSearch::paintEvent( QPaintEvent * e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
#ifdef NOAH_HOST_RESIZE
    p.drawText( m_pLineEdit->x(), m_pLineEdit->y() - 6, tr( "Input:" ), -1 );   // above the field
#else
    p.drawText( 18, 26, tr( "Input:" ), -1 );
#endif
}

#include "nmfilesearch.moc"
