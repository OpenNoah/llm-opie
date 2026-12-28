#include <qbuttongroup.h>
#include <qcombobox.h>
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
#include <stdlib.h>
#include "datesetup.h"
#include "myuserinfoview.h"
#include "nmradiobutton.h"

const char *arGrade[] = {
    "小学一年级",
    "小学二年级",
    "小学三年级",
    "小学四年级",
    "小学五年级",
    "小学六年级",
    "初中一年级",
    "初中二年级",
    "初中三年级",
    "高中一年级",
    "高中二年级",
    "高中三年级",
    "大学一年级",
    "大学二年级",
    "大学三年级",
    "大学四年级",
    "研究生一年级",
    "研究生二年级",
    "研究生三年级",
};

MyUserInfoView::MyUserInfoView( QWidget *parent, const char *name, WFlags f )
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
    m_page->setFixedSize( 211, 310 );
    m_nameLabel = new QLabel( tr( "姓 名:" ), m_page );
    m_nameLabel->setAlignment( AlignRight | AlignVCenter );
    m_name = new QLineEdit( m_page );
    m_name->setMaxLength( 10 );
    m_name->setFont( font );
    m_name->setFrame( FALSE );
    m_sexLabel = new QLabel( tr( "性 别:" ), m_page );
    m_sexLabel->setAlignment( AlignRight | AlignVCenter );
    m_male = new NMRadioButton( tr( "男" ), m_page, 0 );
    m_male->setFocusPolicy( NoFocus );
    QPalette pal = m_male->palette();
    pal.setColor( QColorGroup::Foreground, black );
    m_male->setPalette( pal );
    m_male->setAlignment( AlignLeft );
    m_female = new NMRadioButton( tr( "女" ), m_page, 0 );
    m_female->setFocusPolicy( NoFocus );
    m_female->setPalette( pal );
    m_female->setAlignment( AlignLeft );
    m_sex = new QButtonGroup( m_page );
    m_sex->setFocusPolicy( NoFocus );
    m_sex->hide();
    m_sex->insert( m_male, 0 );
    m_sex->insert( m_female, 1 );
    m_birthdayLabel = new QLabel( tr( "生 日:" ), m_page );
    m_birthdayLabel->setAlignment( AlignRight | AlignVCenter );
    m_birthday = new QPushButton( m_page );
    m_birthday->setFocusPolicy( NoFocus );
    connect( m_birthday, SIGNAL(clicked()), this, SLOT(slotProcBirthdayClicked()) );
    m_gradeLabel = new QLabel( tr( "年级学期:" ), m_page );
    m_gradeLabel->setAlignment( AlignRight | AlignVCenter );
    m_grade = new QComboBox( m_page );
    m_grade->setFocusPolicy( NoFocus );
    for ( uint i = 0; i < sizeof( arGrade ) / sizeof( arGrade[0] ); i++ )
        m_grade->insertItem( tr( arGrade[i] ) );
    m_grade->setSizeLimit( 5 );
    m_termLabel = new QLabel( tr( "开学日期:" ), m_page );
    m_termLabel->setAlignment( AlignRight | AlignVCenter );
    m_term = new QPushButton( m_page );
    m_term->setFocusPolicy( NoFocus );
    connect( m_term, SIGNAL(clicked()), this, SLOT(slotProcTermClicked()) );
    m_provinceLabel = new QLabel( tr( "所在省份:" ), m_page );
    m_provinceLabel->setAlignment( AlignRight | AlignVCenter );
    m_province = new QLineEdit( m_page );
    m_province->setMaxLength( 30 );
    m_province->setFont( font );
    m_province->setFrame( FALSE );
    m_cityLabel = new QLabel( tr( "所在市/县:" ), m_page );
    m_cityLabel->setAlignment( AlignRight | AlignVCenter );
    m_city = new QLineEdit( m_page );
    m_city->setMaxLength( 30 );
    m_city->setFont( font );
    m_city->setFrame( FALSE );
    m_schoolLabel = new QLabel( tr( "所在学校:" ), m_page );
    m_schoolLabel->setAlignment( AlignRight | AlignVCenter );
    m_school = new QLineEdit( m_page );
    m_school->setMaxLength( 30 );
    m_school->setFont( font );
    m_school->setFrame( FALSE );
    m_telLabel = new QLabel( tr( "电 话:" ), m_page );
    m_telLabel->setAlignment( AlignRight | AlignVCenter );
    m_tel = new QLineEdit( m_page );
    m_tel->setMaxLength( 30 );
    m_tel->setFont( font );
    m_tel->setMaxLength( 12 );
    m_tel->setFrame( FALSE );
    m_tel->setDefInputMethods( 6, 0 );
    m_qqLabel = new QLabel( tr( "Q Q:" ), m_page );
    m_qqLabel->setAlignment( AlignRight | AlignVCenter );
    m_qq = new QLineEdit( m_page );
    m_qq->setMaxLength( 30 );
    m_qq->setFont( font );
    m_qq->setMaxLength( 12 );
    m_qq->setFrame( FALSE );
    m_qq->setDefInputMethods( 2, 0 );
    m_grid = new QGridLayout( m_page, 10, 2, 5, 8 );
    m_sexLayout = new QHBoxLayout( m_page );
    m_sexLayout->addWidget( m_male );
    m_sexLayout->addWidget( m_female );
    m_grid->addWidget( m_nameLabel, 0, 0 );
    m_grid->addWidget( m_name, 0, 1 );
    m_grid->addWidget( m_sexLabel, 1, 0 );
    m_grid->addLayout( m_sexLayout, 1, 1 );
    m_grid->addWidget( m_birthdayLabel, 2, 0 );
    m_grid->addWidget( m_birthday, 2, 1 );
    m_grid->addWidget( m_gradeLabel, 3, 0 );
    m_grid->addWidget( m_grade, 3, 1 );
    m_grid->addWidget( m_termLabel, 4, 0 );
    m_grid->addWidget( m_term, 4, 1 );
    m_grid->addWidget( m_provinceLabel, 5, 0 );
    m_grid->addWidget( m_province, 5, 1 );
    m_grid->addWidget( m_cityLabel, 6, 0 );
    m_grid->addWidget( m_city, 6, 1 );
    m_grid->addWidget( m_schoolLabel, 7, 0 );
    m_grid->addWidget( m_school, 7, 1 );
    m_grid->addWidget( m_telLabel, 8, 0 );
    m_grid->addWidget( m_tel, 8, 1 );
    m_grid->addWidget( m_qqLabel, 9, 0 );
    m_grid->addWidget( m_qq, 9, 1 );
    m_scroll->addChild( m_page );
    Global::hideInputMethod();
    readConfig();
}

void MyUserInfoView::readConfig()
{
    Config cfg( "userinfo" );
    cfg.setGroup( "UserInfo" );
    m_name->setText( cfg.readEntry( "name", tr( "阿诺" ) ) );
    int sex = cfg.readNumEntry( "sex", 0 );
    if ( sex == 0 )
        m_oldMale = TRUE;
    else
        m_oldMale = FALSE;
    m_sex->setButton( sex );
    m_oldGrade = cfg.readNumEntry( "grade", 0 );
    m_grade->setCurrentItem( m_oldGrade );
    m_birthday->setText( cfg.readEntry( "birthday", "" ) );
    m_term->setText( cfg.readEntry( "startterm", "" ) );
    m_tel->setText( cfg.readEntry( "tel", "" ) );
    m_qq->setText( cfg.readEntry( "qq", "" ) );
    m_province->setText( cfg.readEntry( "province", "" ) );
    m_city->setText( cfg.readEntry( "city", "" ) );
    m_school->setText( cfg.readEntry( "school", "" ) );
}

void MyUserInfoView::saveConfig()
{
    Config cfg( "userinfo" );
    cfg.setGroup( "UserInfo" );
    cfg.writeEntry( "name", m_name->text() );
    if ( m_male->isOn() )
        cfg.writeEntry( "sex", 0 );
    else
        cfg.writeEntry( "sex", 1 );
    cfg.writeEntry( "grade", m_grade->currentItem() );
    cfg.writeEntry( "birthday", m_birthday->text() );
    cfg.writeEntry( "startterm", m_term->text() );
    cfg.writeEntry( "tel", m_tel->text() );
    cfg.writeEntry( "qq", m_qq->text() );
    cfg.writeEntry( "province", m_province->text() );
    cfg.writeEntry( "city", m_city->text() );
    cfg.writeEntry( "school", m_school->text() );
#ifndef NOAH_NO_SYNC
    system( "/bin/sync" );
#endif
}

void MyUserInfoView::slotProcBirthdayClicked()
{
    QString format = "yy-mm-dd";
    QString date = DateSetup::exec( format, this );
    if ( date != m_birthday->text() ) {
        m_birthday->setText( date );
        m_changed = TRUE;
    }
}

void MyUserInfoView::slotProcTermClicked()
{
    QString format = "yy-mm-dd";
    QString date = DateSetup::exec( format, this );
    if ( date != m_term->text() ) {
        m_term->setText( date );
        m_changed = TRUE;
    }
}

bool MyUserInfoView::IsChanged()
{
    if ( m_changed )
        return TRUE;
    if ( m_oldMale ) {
        if ( m_female->isOn() )
            m_changed = TRUE;
    } else {
        if ( m_male->isOn() )
            m_changed = TRUE;
    }
    if ( m_oldGrade != m_grade->currentItem() )
        m_changed = TRUE;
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

MyUserInfoView::~MyUserInfoView()
{
}
