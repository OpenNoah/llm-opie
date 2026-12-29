#include <iostream>
#include <errno.h>
#include <stdlib.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qstringlist.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSManuscriptDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSSubjectiveTest.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

NSSSubjectiveTest::NSSSubjectiveTest( int kind, QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_kind = kind;
    m_bEnabled = true;
    m_mode = 1;
    m_pButton = 0;
    initUI();
}

NSSSubjectiveTest::~NSSSubjectiveTest()
{
    if ( m_kind == 0 ) {
        if ( !m_buttons.isEmpty() ) {
            for ( int i = 0; i < (int)m_buttons.count(); i++ )
                delete m_buttons.at( i );
            m_buttons.clear();
        }
    }
    else if ( m_pButton )
        delete m_pButton;
    if ( m_pText )
        delete m_pText;
    if ( m_pLayout )
        delete m_pLayout;
}

void NSSSubjectiveTest::initUI()
{
    m_pText = 0;
    m_pLayout = 0;
    m_pButton = 0;
    m_pText = new MyCDQLabel( m_pContent );
    m_pText->setBackgroundColor( white );
    m_pText->setTextFormat( RichText );
    m_pLayout = new QVBoxLayout( m_pContent );
    m_pLayout->addWidget( m_pText );
}

// RE: not called, the parts of a text between two marks.
QStringList NSSSubjectiveTest::getSplitText( const QString &text, const QString &begin, const QString &end )
{
    QStringList list;
    QString s = text;
    int from = s.find( begin );
    int to = s.find( end );
    while ( from != -1 && to != -1 ) {
        list.append( s.mid( from + begin.length(), to - from - begin.length() ) );
        s = s.right( s.length() - to - end.length() );
        from = s.find( begin );
        to = s.find( end );
    }
    return list;
}

// The pencil when the picture is there.
void NSSSubjectiveTest::setButtonImage( NSSPushButton *button, QString file )
{
    if ( m_bEnabled ) {
        QPixmap pm;
        if ( !pm.load( tr( ( QString( NSS_SETTINGS ) + "/imgs/" + file ).latin1() ), "PNG" ) ) {
            button->setNormalPixmap( QPixmap( NSS_PIC( "answer_btn.png" ) ) );
            button->setHitPixmap( QPixmap( NSS_PIC( "answer_btn_hit.png" ) ) );
        }
        else {
            button->setNormalPixmap( QPixmap( NSS_PIC( "edit_btn.png" ) ) );
            button->setHitPixmap( QPixmap( NSS_PIC( "edit_btn_hit.png" ) ) );
        }
    }
}

void NSSSubjectiveTest::setContent( void *data )
{
    STSubjectiveTest *test = (STSubjectiveTest *)data;
    QString text = test->text;
    text.replace( QRegExp( QString( QChar( '\r' ) ) ), tr( "<br>" ) );
    if ( m_kind == 0 ) {
        for ( int i = 0; i < test->count; i++ ) {
            NSSPushButton *button = new NSSPushButton( m_pText );
            setButtonImage( button, "" );
            button->setHideText( true );
            button->setText( "" );
            connect( button, SIGNAL( clicked() ), this, SLOT( handShow() ) );
            m_buttons.append( button );
            QString widget = QString( "<widget address=\"%1\" />" ).arg( WIDGETADDRESS( button ) );
            text = text.arg( widget );
        }
        text = NSSPublic::setImageContent( text, m_pText );
    }
    else {
        m_pButton = new NSSPushButton( m_pContent );
        setButtonImage( m_pButton, "" );
        m_pButton->setHideText( true );
        m_pButton->setText( "" );
        connect( m_pButton, SIGNAL( clicked() ), this, SLOT( handShow() ) );
        QHBoxLayout *row = new QHBoxLayout();
        row->addWidget( m_pButton );
        row->addStretch();
        m_pLayout->addLayout( row );
        text = NSSPublic::setImageContent( text, m_pContent );
    }
    m_pText->setText( tr( ( test->title + text ).latin1() ) );
    m_pLayout->addStretch();
}

// The names of the pictures
void NSSSubjectiveTest::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    if ( m_kind == 0 ) {
        QStringList list = QStringList::split( ";", answer );
        if ( !m_buttons.isEmpty() ) {
            for ( int i = 0; i < (int)m_buttons.count(); i++ )
                setButtonImage( m_buttons.at( i ), list[i].stripWhiteSpace() );
        }
    }
    else if ( m_pButton )
        setButtonImage( m_pButton, answer.stripWhiteSpace() );
}

void NSSSubjectiveTest::handShow()
{
    QString name = "";
    QString catalog = m_catalog;
    catalog = catalog.replace( QRegExp( "\\/" ), "#" );
    name = QString::number( m_bookId ) + catalog;
    m_pButton = (NSSPushButton *)sender();
    int type;
    if ( m_kind == 0 ) {
        for ( uint i = 0; i < m_buttons.count(); i++ ) {
            if ( m_pButton == m_buttons.at( i ) ) {
                name = name + "_" + QString::number( i + 1 );
                break;
            }
        }
        type = 1;
    }
    else {
        name = name + "_1";
        type = 2;
    }
    m_pDlg = new NSSManuscriptDlg( type, this, 0, this );
    m_pDlg->setDrawEnabled( m_bEnabled );
    if ( m_userAnswer != "" ) {
        QPixmap pm;
        printf( "load image path = %s \n", ( QString( NSS_SETTINGS ) + "/imgs/" + name ).latin1() );
        if ( pm.load( tr( ( QString( NSS_SETTINGS ) + "/imgs/" + name ).latin1() ), "PNG" ) ) {
            m_pDlg->setAnswer( pm );
            setButtonImage( m_pButton, name );
        }
    }
    m_pDlg->exec();
    if ( !m_pDlg->getAnswer().isNull() ) {
        CREATEDIR( QString( NSS_SETTINGS ) + "/imgs/" );
        if ( m_pDlg->getAnswer().save( tr( ( QString( NSS_SETTINGS ) + "/imgs/" + name ).latin1() ), "PNG" ) ) {
            if ( errno != ENOSPC ) {
                setButtonImage( m_pButton, name );
                m_pButton->setText( tr( name.latin1() ) );
            }
        }
        else
            NMMessageDialog::information( this, tr( "图片保存失败!" ), 3000, 220, 124 );
        m_userAnswer = "";
        if ( m_kind == 0 ) {
            QStringList list;
            for ( int i = 0; i < (int)m_buttons.count(); i++ ) {
                QString file = m_buttons.at( i )->nameText();
                if ( file == "" )
                    list.append( " " );
                else
                    list.append( file );
            }
            m_userAnswer = list.join( ";" );
        }
        else
            m_userAnswer = name;
        NSSExerciseBase::saveAnswerFile();
    }
    if ( m_pDlg )
        delete m_pDlg;
}

void NSSSubjectiveTest::setExamEnabled( bool on )
{
    m_bEnabled = on;
    if ( getState() == FINISHED || getState() == TIPS ) {
        if ( m_kind == 0 ) {
            if ( !m_buttons.isEmpty() ) {
                for ( int i = 0; i < (int)m_buttons.count(); i++ ) {
                    if ( NSSPublic::PubIntoType == INTO_LEARN ) {
                        m_buttons.at( i )->setNormalPixmap( QPixmap( NSS_PIC( "lookback_btn.png" ) ) );
                        m_buttons.at( i )->setHitPixmap( QPixmap( NSS_PIC( "lookback_btn_hit.png" ) ) );
                    }
                    else {
                        m_buttons.at( i )->setNormalPixmap( QPixmap( NSS_PIC( "edit_btn.png" ) ) );
                        m_buttons.at( i )->setHitPixmap( QPixmap( NSS_PIC( "edit_btn_hit.png" ) ) );
                    }
                }
            }
        }
        else if ( NSSPublic::PubIntoType == INTO_LEARN ) {
            m_pButton->setNormalPixmap( QPixmap( NSS_PIC( "lookback_btn.png" ) ) );
            m_pButton->setHitPixmap( QPixmap( NSS_PIC( "lookback_btn_hit.png" ) ) );
        }
        else {
            m_pButton->setNormalPixmap( QPixmap( NSS_PIC( "edit_btn.png" ) ) );
            m_pButton->setHitPixmap( QPixmap( NSS_PIC( "edit_btn_hit.png" ) ) );
        }
    }
}
