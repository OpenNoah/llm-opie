#include <qfont.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qobjectlist.h>
#include <qpushbutton.h>
#include <qscrollview.h>
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include "datesetup.h"
#include "myparentinfoview.h"

MyParentInfoView::MyParentInfoView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_changed = FALSE;
    QFont font( this->font().family(), 16 );
    setFixedSize( 227, 210 );
    m_scroll = new QScrollView( this );
    m_scroll->setFocusPolicy( NoFocus );
    m_scroll->setFixedSize( 227, 210 );
    m_scroll->setFrameStyle( 0 );
    m_scroll->setHScrollBarMode( QScrollView::AlwaysOff );
    m_scroll->setVScrollBarMode( QScrollView::AlwaysOn );
    m_page = new QWidget( this );
    m_page->setFocusPolicy( NoFocus );
    m_page->setFixedSize( 211, 322 );
    m_motherLabel = new QLabel( tr( "母亲:" ), m_page );
    m_motherLabel->setAlignment( AlignLeft | AlignVCenter );
    m_motherLabel->setFont( QFont( m_motherLabel->font().family(), 16 ) );
    m_motherLine = new QLabel( m_page );
    m_motherLine->setFixedSize( 195, 2 );
    m_motherLine->setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/userinfo/bg_line.png" ) );
    m_motherNameLabel = new QLabel( tr( "姓 名:" ), m_page );
    m_motherNameLabel->setAlignment( AlignRight | AlignVCenter );
    m_motherName = new QLineEdit( m_page );
    m_motherName->setMaxLength( 10 );
    m_motherName->setFont( font );
    m_motherName->setFrame( FALSE );
    m_motherBirthdayLabel = new QLabel( tr( "生 日:" ), m_page );
    m_motherBirthdayLabel->setAlignment( AlignRight | AlignVCenter );
    m_motherBirthday = new QPushButton( m_page );
    m_motherBirthday->setFocusPolicy( NoFocus );
    connect( m_motherBirthday, SIGNAL(clicked()), this, SLOT(slotProcMotherBirthdayClicked()) );
    m_motherTelLabel = new QLabel( tr( "电 话:" ), m_page );
    m_motherTelLabel->setAlignment( AlignRight | AlignVCenter );
    m_motherTel = new QLineEdit( m_page );
    m_motherTel->setMaxLength( 30 );
    m_motherTel->setFont( font );
    m_motherTel->setMaxLength( 12 );
    m_motherTel->setFrame( FALSE );
    m_motherTel->setDefInputMethods( 6, 0 );
    m_motherEmailLabel = new QLabel( tr( "email:" ), m_page );
    m_motherEmailLabel->setAlignment( AlignRight | AlignVCenter );
    m_motherEmail = new QLineEdit( m_page );
    m_motherEmail->setMaxLength( 50 );
    m_motherEmail->setFont( font );
    m_motherEmail->setMaxLength( 60 );
    m_motherEmail->setFrame( FALSE );
    m_motherEmail->setDefInputMethods( 7, 0 );
    m_fatherLabel = new QLabel( tr( "父亲:" ), m_page );
    m_fatherLabel->setAlignment( AlignLeft | AlignVCenter );
    m_fatherLabel->setFont( QFont( m_fatherLabel->font().family(), 16 ) );
    m_fatherLine = new QLabel( m_page );
    m_fatherLine->setFixedSize( 195, 2 );
    m_fatherLine->setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/userinfo/bg_line.png" ) );
    m_fatherNameLabel = new QLabel( tr( "姓 名:" ), m_page );
    m_fatherNameLabel->setAlignment( AlignRight | AlignVCenter );
    m_fatherName = new QLineEdit( m_page );
    m_fatherName->setMaxLength( 10 );
    m_fatherName->setFont( font );
    m_fatherName->setFrame( FALSE );
    m_fatherBirthdayLabel = new QLabel( tr( "生 日:" ), m_page );
    m_fatherBirthdayLabel->setAlignment( AlignRight | AlignVCenter );
    m_fatherBirthday = new QPushButton( m_page );
    m_fatherBirthday->setFocusPolicy( NoFocus );
    connect( m_fatherBirthday, SIGNAL(clicked()), this, SLOT(slotProcFatherBirthdayClicked()) );
    m_fatherTelLabel = new QLabel( tr( "电 话:" ), m_page );
    m_fatherTelLabel->setAlignment( AlignRight | AlignVCenter );
    m_fatherTel = new QLineEdit( m_page );
    m_fatherTel->setMaxLength( 30 );
    m_fatherTel->setFont( font );
    m_fatherTel->setMaxLength( 12 );
    m_fatherTel->setFrame( FALSE );
    m_fatherTel->setDefInputMethods( 6, 0 );
    m_fatherEmailLabel = new QLabel( tr( "email:" ), m_page );
    m_fatherEmailLabel->setAlignment( AlignRight | AlignVCenter );
    m_fatherEmail = new QLineEdit( m_page );
    m_fatherEmail->setMaxLength( 50 );
    m_fatherEmail->setFont( font );
    m_fatherEmail->setMaxLength( 60 );
    m_fatherEmail->setFrame( FALSE );
    m_fatherEmail->setDefInputMethods( 7, 0 );
    m_layout = new QVBoxLayout( m_page, 8 );
    m_motherLayout = new QVBoxLayout( m_page );
    m_fatherLayout = new QVBoxLayout( m_page );
    m_motherGrid = new QGridLayout( m_page, 4, 2, 5, 8 );
    m_motherGrid->addWidget( m_motherNameLabel, 0, 0 );
    m_motherGrid->addWidget( m_motherName, 0, 1 );
    m_motherGrid->addWidget( m_motherBirthdayLabel, 1, 0 );
    m_motherGrid->addWidget( m_motherBirthday, 1, 1 );
    m_motherGrid->addWidget( m_motherTelLabel, 2, 0 );
    m_motherGrid->addWidget( m_motherTel, 2, 1 );
    m_motherGrid->addWidget( m_motherEmailLabel, 3, 0 );
    m_motherGrid->addWidget( m_motherEmail, 3, 1 );
    m_fatherGrid = new QGridLayout( m_page, 4, 2, 5, 8 );
    m_fatherGrid->addWidget( m_fatherNameLabel, 0, 0 );
    m_fatherGrid->addWidget( m_fatherName, 0, 1 );
    m_fatherGrid->addWidget( m_fatherBirthdayLabel, 1, 0 );
    m_fatherGrid->addWidget( m_fatherBirthday, 1, 1 );
    m_fatherGrid->addWidget( m_fatherTelLabel, 2, 0 );
    m_fatherGrid->addWidget( m_fatherTel, 2, 1 );
    m_fatherGrid->addWidget( m_fatherEmailLabel, 3, 0 );
    m_fatherGrid->addWidget( m_fatherEmail, 3, 1 );
    m_motherLayout->addWidget( m_motherLabel );
    m_motherLayout->addWidget( m_motherLine );
    m_motherLayout->addLayout( m_motherGrid );
    m_fatherLayout->addWidget( m_fatherLabel );
    m_fatherLayout->addWidget( m_fatherLine );
    m_fatherLayout->addLayout( m_fatherGrid );
    m_layout->addLayout( m_motherLayout );
    m_layout->addLayout( m_fatherLayout );
    m_scroll->addChild( m_page );
    Global::hideInputMethod();
    readConfig();
}

void MyParentInfoView::slotProcFatherBirthdayClicked()
{
    QString format = "yy-mm-dd";
    QString date = DateSetup::exec( format, this );
    if ( date != m_fatherBirthday->text() ) {
        m_fatherBirthday->setText( date );
        m_changed = TRUE;
    }
}

void MyParentInfoView::saveConfig()
{
    Config cfg( "userinfo" );
    cfg.setGroup( "JzInfo" );
    cfg.writeEntry( "mname", m_motherName->text() );
    cfg.writeEntry( "mbirthday", m_motherBirthday->text() );
    cfg.writeEntry( "mtel", m_motherTel->text() );
    cfg.writeEntry( "memail", m_motherEmail->text() );
    cfg.writeEntry( "fname", m_fatherName->text() );
    cfg.writeEntry( "fbirthday", m_fatherBirthday->text() );
    cfg.writeEntry( "ftel", m_fatherTel->text() );
    cfg.writeEntry( "femail", m_fatherEmail->text() );
#ifndef NOAH_NO_SYNC
    system( "/bin/sync" );
#endif
}

void MyParentInfoView::slotProcMotherBirthdayClicked()
{
    QString format = "yy-mm-dd";
    QString date = DateSetup::exec( format, this );
    if ( date != m_motherBirthday->text() ) {
        m_motherBirthday->setText( date );
        m_changed = TRUE;
    }
}

void MyParentInfoView::readConfig()
{
    Config cfg( "userinfo" );
    cfg.setGroup( "JzInfo" );
    m_motherName->setText( cfg.readEntry( "mname", tr( "" ) ) );
    m_motherBirthday->setText( cfg.readEntry( "mbirthday", tr( "" ) ) );
    m_motherTel->setText( cfg.readEntry( "mtel", tr( "" ) ) );
    m_motherEmail->setText( cfg.readEntry( "memail", tr( "" ) ) );
    m_fatherName->setText( cfg.readEntry( "fname", tr( "" ) ) );
    m_fatherBirthday->setText( cfg.readEntry( "fbirthday", tr( "" ) ) );
    m_fatherTel->setText( cfg.readEntry( "ftel", tr( "" ) ) );
    m_fatherEmail->setText( cfg.readEntry( "femail", tr( "" ) ) );
}

MyParentInfoView::~MyParentInfoView()
{
}

bool MyParentInfoView::IsChanged()
{
    if ( m_changed )
        return TRUE;
    QObjectList *edits = queryList( "QLineEdit" );     // RE: never deleted
    QObjectListIt it( *edits );
    QObject *o;
    while ( ( o = it.current() ) ) {
        ++it;
        m_changed = ( (QLineEdit *)o )->edited();
        if ( m_changed )
            break;
    }
    return m_changed;
}
