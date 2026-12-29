#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <qpe/config.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSCollectionListCtrl.h"
#include <qpe/noahfileops.h>       // host builds
#include "NSSCollectionWindget.h"
#include "NSSDriver.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"

NSSCollectionWindget::NSSCollectionWindget( QWidget *parent )
    : NSSQDialog( parent, "collectionwin" ), m_pFile( 0 )
{
    m_subject = -1;
    m_bChanged = false;
    readBook();
    initUI();
    m_subjects.setAutoDelete( true );
    grabKeyboard();
    installEventFilter( this );
}

void NSSCollectionWindget::initUI()
{
    QString subjects[10] = { "全部", "语文", "英语", "数学", "物理", "化学", "地理", "生物", "历史", "政治" };
    setBackgroundPixmap( QPixmap( NSS_PIC( "errorbookback.bmp" ) ) );
    QComboBox *box = new QComboBox( this );
    for ( int i = 0; i < 10; i++ )
        box->insertItem( tr( subjects[i].latin1() ), i );
    box->setFixedWidth( box->sizeHint().width() );
    box->move( 4, ( 26 - box->height() ) / 2 );
    connect( box, SIGNAL( activated (int) ), this, SLOT( selectedSubject(int) ) );
    m_pList = new NSSCollectionListCtrl( this );
    m_pList->setGeometry( 4, 30, 312, 167 );
    int widths[3];
    widths[0] = 0;
    widths[1] = 100;
    widths[2] = 75;
    widths[0] = 137 - m_pList->getCheckboxW();
    m_pList->setColumnCount( 3, widths );
    QString titles[3] = { "题目", "来源", "时间" };
    for ( int i = 0; i < 3; i++ ) {
        m_pList->setItemColAlignment( i, AlignLeft | AlignVCenter );
        m_pList->setTileText( i, tr( titles[i].latin1() ) );
    }
    m_pList->setBackgroundColor( QColor( 167, 233, 255 ) );
    m_pList->setTitleColor( QColor( 255, 210, 160 ), black );
    m_pList->setItemColor( QColor( 167, 233, 255 ), black );
    m_pLeft = new NSSPushButton( QPixmap( NSS_PIC( "greenleft.png" ) ), QPixmap( NSS_PIC( "greenleft_hit.png" ) ), this );
    m_pLeft->setGrayPixmap( QPixmap( NSS_PIC( "left_gry.png" ) ) );
    m_pLeft->move( 4, 197 + ( 43 - m_pLeft->height() ) / 2 );
    connect( m_pLeft, SIGNAL( clicked() ), this, SLOT( clickedLeft() ) );
    m_pPage = new QLabel( this );
    QPixmap mid( NSS_PIC( "date_mid.png" ) );
    m_pPage->setBackgroundPixmap( mid );
    m_pPage->setFixedSize( mid.size() );
    m_pPage->setAlignment( AlignCenter );
    m_pPage->move( 4 + m_pLeft->width(), 197 + ( 43 - m_pPage->height() ) / 2 );
    m_pRight = new NSSPushButton( QPixmap( NSS_PIC( "greenright.png" ) ), QPixmap( NSS_PIC( "greenright_hit.png" ) ), this );
    m_pRight->setGrayPixmap( QPixmap( NSS_PIC( "right_gry.png" ) ) );
    m_pRight->move( 4 + m_pLeft->width() + m_pPage->width(), 197 + ( 43 - m_pRight->height() ) / 2 );
    connect( m_pRight, SIGNAL( clicked() ), this, SLOT( clickedRight() ) );
    NSSPushButton *go = new NSSPushButton( QPixmap( NSS_PIC( "lianxi.png" ) ), QPixmap( NSS_PIC( "lianxi_hit.png" ) ), this );
    go->move( 316 - go->width(), 197 + ( 43 - go->height() ) / 2 );
    connect( go, SIGNAL( clicked() ), this, SLOT( closeWin() ) );
    NSSPushButton *del = new NSSPushButton( QPixmap( NSS_PIC( "greendel.png" ) ), QPixmap( NSS_PIC( "greendel_hit.png" ) ), this );
    del->move( go->x() - del->width() - 6, 197 + ( 43 - del->height() ) / 2 );
    connect( del, SIGNAL( clicked() ), this, SLOT( deleteItem() ) );
    NSSPushButton *help = new NSSPushButton( QPixmap( NSS_PIC( "bluehelp.png" ) ), QPixmap( NSS_PIC( "bluehelp_hit.png" ) ), this );
    help->move( 230, 0 );
    connect( help, SIGNAL( clicked() ), this, SLOT( help() ) );
    NSSPushButton *close = new NSSPushButton( QPixmap( NSS_PIC( "blueclose.png" ) ), QPixmap( NSS_PIC( "blueclose_hit.png" ) ), this );
    close->move( help->x() + help->width(), 0 );
    connect( close, SIGNAL( clicked() ), this, SLOT( close() ) );
    m_bChecked = false;
    Config config( "nssconfig" );
    config.setGroup( "COLLECTIONSUBJECT" );
    int subject = config.readNumEntry( "subject", 0 );
    box->setCurrentItem( subject );
    selectedSubject( subject );
}

// What was deleted is taken out of the file by writing it anew.
NSSCollectionWindget::~NSSCollectionWindget()
{
    removeEventFilter( this );
    releaseKeyboard();
    if ( m_pFile ) {
        delete m_pFile;
        m_pFile = 0;
    }
    if ( m_bChanged ) {
        m_pFile = new NSSErrorFile;
        if ( m_pFile ) {
#ifdef NOAH_HOST_ROOTFS
            DELETEDIR( "/tmp/nsstmp.dat" );     // left by a crash
#endif
            if ( m_pFile->open( "/tmp/nsstmp.dat", NSSErrorFile::FAVORITES ) ) {
                for ( ErrorSubject *subject = m_subjects.first(); subject; subject = m_subjects.next() )
                    m_pFile->AddItem( *subject, true );
                if ( m_pFile )
                    delete m_pFile;
#ifdef NOAH_HOST_ROOTFS
                noahRename( "/tmp/nsstmp.dat", QString( NSS_ERRORBOOK_DIR ) + NSS_FAVORITES_FILE );
#else
                QString cmd = "mv -f %1  %2 ";
                cmd = cmd.arg( "/tmp/nsstmp.dat" ).arg( QString( NSS_ERRORBOOK_DIR ) + NSS_FAVORITES_FILE );
                system( cmd.latin1() );
#endif
            }
        }
    }
}

void NSSCollectionWindget::readBook()
{
    if ( !m_pFile )
        m_pFile = new NSSErrorFile;
    if ( m_pFile->open( QString( NSS_ERRORBOOK_DIR ) + NSS_FAVORITES_FILE, NSSErrorFile::FAVORITES ) )
        m_subjects = m_pFile->getErrorSubjects( 0, -1 );
}

void NSSCollectionWindget::clickedLeft()
{
    if ( m_page > 0 ) {
        getCheckedResult();
        m_page--;
        if ( m_page < 0 )
            m_page = 0;
        showItem();
    }
}

void NSSCollectionWindget::clickedRight()
{
    if ( m_page < m_pages - 1 ) {
        getCheckedResult();
        m_page++;
        if ( m_page > m_pages - 1 )
            m_page = m_pages - 1;
        showItem();
    }
}

void NSSCollectionWindget::selectedSubject( int subject )
{
    if ( m_subject == subject )
        return;
    m_subject = subject;
    getSelectList();
}

void NSSCollectionWindget::getSelectList()
{
    m_items.clear();
    if ( m_subject < 0 )
        return;
    int subject = 0;
    if ( m_subject != 0 )
        subject = NSSPublic::surfaceBookidToLibBookid( m_subject - 1 );
    int i = 0;
    for ( ErrorSubject *item = m_subjects.first(); item; item = m_subjects.next(), i++ ) {
        NSSDriver driver( item->fileName );
        if ( driver.isOpen() && ( subject == driver.subject() || subject == 0 ) ) {
            SelectItem entry;
            entry.checked = m_bChecked;
            entry.id = i;
            entry.subject = item;
            m_items.append( entry );
        }
    }
    initItem();
}

void NSSCollectionWindget::deleteItem()
{
    getCheckedResult();
    for ( uint i = 0; i < m_items.count(); i++ ) {
        if ( m_items[i].checked ) {
            if ( NMMessageDialog::information( this, tr( "确定从收藏夹中删除所选题目？" ), tr( "确定" ), tr( "取消" ), QString::null ) == 1 ) {
                for ( uint j = 0; j < m_items.count(); j++ ) {
                    if ( m_items[j].checked ) {
                        m_bChanged = true;
                        QValueList<SelectItem> rest;
                        for ( uint k = 0; k < m_items.count(); k++ ) {
                            if ( !m_items[k].checked )
                                rest.append( m_items[k] );
                            else
                                m_subjects.remove( m_items[k].subject );
                        }
                        m_items = rest;
                        initItem();
                    }
                }
            }
            return;
        }
    }
    NMMessageDialog::information( this, tr( "请选择题目" ), tr( "确定" ), QString::null, QString::null );
}

void NSSCollectionWindget::initItem()
{
    m_page = 0;
    m_rows = m_pList->getRowsPerPage();
    m_pages = m_items.count() / m_rows;
    m_pages += m_items.count() % m_rows ? 1 : 0;
    showItem();
}

// Vendor bug: a package that cannot be read leaves an empty row.
void NSSCollectionWindget::showItem()
{
    int first = m_page * m_rows;
    int last = first + m_rows;
    if ( last > (int)m_items.count() )
        last = m_items.count();
    m_pList->setRowsCount( last - first );
    for ( int i = first; i < last; i++ ) {
        SelectItem item = m_items[i];
        NSSDriver driver( item.subject->fileName );
        QString path;
        for ( int j = 0; j < 10; j++ ) {
            if ( item.subject->path[j] == -1 )
                break;
            path += "/";
            path += QString::number( item.subject->path[j] );
        }
        if ( driver.isOpen() && driver.cdDirIndexAbsPath( path.left( path.length() - 2 ) ) ) {
            driver.setReadTest( path.right( 1 ).toInt() );
            NSSTestClass *test = driver.m_pTest;
            QString text = test->getTestMain( "/tmp/nss", true, false );
            text.replace( QRegExp( "<.+>.*</.*>" ), "..." );
            text.replace( QRegExp( "\\x0011[0-9]+\\x0011" ), "..." );
            text.replace( QRegExp( "\\[[a-zA-Z ]+\\]" ), "..." );
            text.replace( QRegExp( "&&[^(&&)(\\x000D)]*\\x000D?" ), "..." );
            m_pList->insertItem( item.id, i - first, 0, tr( text.latin1() ) );
            QStringList names = QStringList::split( "/", driver.getPwd() );
            m_pList->insertItem( item.id, i - first, 1, tr( names[1].latin1() ) );
            char date[56];
            sprintf( date, "%d.%02d.%02d", item.subject->year, item.subject->month, item.subject->day );
            m_pList->insertItem( item.id, i - first, 2, tr( date ) );
            m_pList->setItemCheched( i - first, item.checked );
        }
    }
    m_pLeft->setDisabled( m_page <= 0 );
    m_pRight->setDisabled( m_page >= m_pages - 1 );
    if ( m_pages == 0 ) {
        m_pPage->setText( "" );
        m_pRight->setDisabled( true );
        m_pLeft->setDisabled( true );
    }
    else
        m_pPage->setText( tr( QString( "第%1/%2页" ).arg( m_page + 1 ).arg( m_pages ).latin1() ) );
}

// Starts the exercise, the subject is kept.
void NSSCollectionWindget::closeWin()
{
    Config config( "nssconfig" );
    config.setGroup( "COLLECTIONSUBJECT" );
    config.writeEntry( "subject", QString::number( m_subject ) );
    getCheckedResult();
    QList<ErrorSubject> list = getConquerList();
    list.setAutoDelete( true );
    if ( list.count() == 0 )
        NMMessageDialog::information( this, tr( "您没有选择收藏题目" ), tr( "确定" ), QString::null, QString::null );
    else
        accept();
}

// Takes over what is ticked on this page.
void NSSCollectionWindget::getCheckedResult()
{
    int first = m_page * m_rows;
    int last = first + m_rows;
    if ( last > (int)m_items.count() )
        last = m_items.count();
    QValueList<int> selected = m_pList->getSelected();
    for ( int i = first; i < last; i++ ) {
        if ( selected.contains( m_items[i].id ) )
            m_items[i].checked = true;
        else
            m_items[i].checked = false;
    }
}

QList<ErrorSubject> NSSCollectionWindget::getConquerList()
{
    QList<ErrorSubject> list;
    for ( uint i = 0; i < m_items.count(); i++ ) {
        if ( m_items[i].checked ) {
            ErrorSubject *subject = new ErrorSubject;
            *subject = *m_items[i].subject;
            list.append( subject );
        }
    }
    return list;
}

bool NSSCollectionWindget::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

// RE: not called. Whether the question should be done again.
// Vendor bug: every year counts 365 days.
bool NSSCollectionWindget::isRecommended( const ErrorSubject *subject )
{
    QDate today = QDate::currentDate();
    int days = 0;
    if ( subject->typeId == 1 || subject->typeId == 4 || subject->typeId == 5 ) {
        int table[2] = { 1, 7 };
        if ( subject->wrong >= 2 )
            return false;
        days = table[subject->wrong];
    }
    else {
        int table[4] = { 1, 4, 7, 21 };
        if ( subject->wrong >= 4 )
            return false;
        days = table[subject->wrong];
    }
    if ( days > 0 ) {
        QDate date( subject->year, subject->month, subject->day );
        int from = date.dayOfYear();
        int to = today.dayOfYear();
        if ( date.year() <= today.year() )
            return to + ( today.year() - date.year() ) * 365 - from >= days;
    }
    return false;
}

void NSSCollectionWindget::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
}
