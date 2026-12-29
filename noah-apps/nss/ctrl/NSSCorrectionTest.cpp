#include <iostream>
#include <errno.h>
#include <stdlib.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qstringlist.h>
#include "../../noah-libs/libnm/nmmessagedialog.h"
#include "NSSCorrectionTest.h"
#include "NSSManuscriptDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSThemeHandle.h"
#include "mycdqlabel.h"

void NSSCorrectionTest::setContent( void *data )
{
    STCorrectionTest *test = (STCorrectionTest *)data;
    QStringList list = test->lines;
    m_buttons.clear();
    QVBoxLayout *column = new QVBoxLayout();
    for ( uint i = 0; i < test->lines.count(); i++ ) {
        NSSPushButton *button = new NSSPushButton( m_pContent );
        setButtonImage( button, "" );
        button->setHideText( true );
        button->setText( "" );
        column->addStretch();
        column->addWidget( button );
        connect( button, SIGNAL( clicked() ), this, SLOT( handShow() ) );
        m_buttons.append( button );
    }
    column->addStretch();
    QVBoxLayout *middle = new QVBoxLayout();
    m_pLine = new NSSVerticalLabel( m_pContent );
    middle->addStretch();
    middle->addWidget( m_pLine );
    middle->addStretch();
    m_pLine->setLineColor( QColor( 153, 153, 153 ) );
    m_pLine->setFixedSize( 10, test->lines.count() * 44 );
    m_pLayout->addLayout( middle );
    m_pLayout->addLayout( column );
    m_pLayout->addSpacing( 20 );
    QString text = NSSPublic::setImageContent( list.join( "<br>" ), m_pContent );
    m_pText->setText( tr( ( test->title + text ).latin1() ) );
}

void NSSCorrectionTest::handShow()
{
    QString name = "";
    QString catalog = m_catalog;
    catalog = catalog.replace( QRegExp( "\\/" ), "#" );
    name = QString::number( m_bookId ) + catalog;
    m_pButton = (NSSPushButton *)sender();
    for ( uint i = 0; i < m_buttons.count(); i++ ) {
        if ( m_buttons.at( i ) == m_pButton ) {
            name = name + "_" + QString::number( i + 1 );
            break;
        }
    }
    m_pDlg = new NSSManuscriptDlg( 1, this, 0, this );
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
        QStringList list;
        for ( int i = 0; i < (int)m_buttons.count(); i++ ) {
            QString file = m_buttons.at( i )->nameText();
            if ( file == "" )
                list.append( " " );
            else
                list.append( file );
        }
        m_userAnswer = list.join( ";" );
        NSSExerciseBase::saveAnswerFile();
    }
    if ( m_pDlg )
        delete m_pDlg;
}

// The names of the pictures
void NSSCorrectionTest::setUserAnswer( const QString &answer )
{
    m_userAnswer = answer;
    QStringList list = QStringList::split( ";", answer );
    if ( !m_buttons.isEmpty() ) {
        for ( int i = 0; i < (int)m_buttons.count(); i++ )
            setButtonImage( m_buttons.at( i ), list[i].stripWhiteSpace() );
    }
}

// The pencil when the picture is there.
void NSSCorrectionTest::setButtonImage( NSSPushButton *button, QString file )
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

void NSSCorrectionTest::setExamEnabled( bool on )
{
    m_bEnabled = on;
    if ( getState() == FINISHED || getState() == TIPS ) {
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
}

NSSCorrectionTest::~NSSCorrectionTest()
{
    if ( !m_buttons.isEmpty() ) {
        for ( uint i = 0; i < m_buttons.count(); i++ )
            delete m_buttons.at( i );
    }
    m_buttons.clear();
    if ( m_pLine )
        delete m_pLine;
    if ( m_pText )
        delete m_pText;
    if ( m_pLayout )
        delete m_pLayout;
}

NSSCorrectionTest::NSSCorrectionTest( QWidget *parent )
    : NSSExerciseBase( parent )
{
    m_bEnabled = true;
    m_mode = 1;
    m_pButton = 0;
    m_pLine = 0;
    m_pText = 0;
    m_pLayout = 0;
    initUI();
}

void NSSCorrectionTest::initUI()
{
    m_pText = new MyCDQLabel( m_pContent );
    m_pText->setBackgroundColor( white );
    m_pText->setTextFormat( RichText );
    m_pLayout = new QHBoxLayout( m_pContent );
    m_pLayout->addWidget( m_pText );
}
