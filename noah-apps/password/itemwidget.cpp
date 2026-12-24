#include <qlabel.h>
#include <qlayout.h>
#include "itemwidget.h"
#include "nmpushbutton.h"
#include "settingwidget.h"

itemWidget::itemWidget( const char *title, int type, QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    m_set = type & 1;
    m_kind = type >> 1;
    m_setting = 0;
    setFixedSize( 235, 40 );
    setBackgroundColor( Qt::white );
    m_title = tr( title );
    m_delete = 0;
    m_modify = 0;
    m_new = 0;
    initialize();
}

itemWidget::~itemWidget()
{
}

void itemWidget::initialize()
{
    m_label = new QLabel( m_title, this );
    m_label->move( 10, 4 );
    m_label->setBackgroundColor( Qt::white );
    m_delete = new NMPushButton( tr( "删除" ), this, 0, 1 );
    m_delete->setFocusPolicy( NoFocus );
    m_new = new NMPushButton( tr( "新建" ), this, 0, 1 );
    m_new->setFocusPolicy( NoFocus );
    m_modify = new NMPushButton( tr( "修改" ), this, 0, 1 );
    m_modify->setFocusPolicy( NoFocus );
    m_delete->setFixedSize( 51, 28 );
    m_new->setFixedSize( 51, 28 );
    m_modify->setFixedSize( 51, 28 );
    m_layout = new QHBoxLayout( this, 0, 1 );
    if ( m_set )
        m_new->hide();
    else {
        m_delete->hide();
        m_modify->hide();
    }
    m_layout->addWidget( m_new );
    m_layout->addWidget( m_delete );
    m_layout->addWidget( m_modify );
    m_layout->setAlignment( AlignRight );
    connect( m_delete, SIGNAL(clicked()), this, SLOT(slotDelClicked()) );
    connect( m_new, SIGNAL(clicked()), this, SLOT(slotNewClicked()) );
    connect( m_modify, SIGNAL(clicked()), this, SLOT(slotModifyClicked()) );
    connect( this, SIGNAL(signalNewWidget(int)), this, SLOT(slotnewEditWidget(int)) );
}

void itemWidget::setTitle( const QString &title )
{
    m_title = title;
    m_label->setText( m_title );
}

void itemWidget::slotNewClicked()
{
    emit signalNewWidget( 0 );
}

void itemWidget::slotDelClicked()
{
    emit signalNewWidget( 1 );
}

void itemWidget::slotModifyClicked()
{
    emit signalNewWidget( 2 );
}

void itemWidget::slotnewEditWidget( int type )
{
    if ( m_setting ) {
        delete m_setting;
        m_setting = 0;
    }
    switch ( type ) {
    case 0:
        m_setting = new settingWidget( 0 );
        m_setting->setCaption( tr( "新建密码" ) );
        break;
    case 1:
        m_setting = new settingWidget( 1 );
        m_setting->setCaption( tr( "删除密码" ) );
        break;
    case 2:
        m_setting = new settingWidget( 2 );
        m_setting->setCaption( tr( "修改密码" ) );
        break;
    }
    m_setting->show();
    connect( m_setting, SIGNAL(signalProcessPsw(int,QString,QString,QString)),
             this, SLOT(slotProcessPsw(int,QString, QString, QString)) );
}

void itemWidget::slotProcessPsw( int, QString old, QString password, QString password2 )
{
    emit signalProcessPsw( m_kind, old, password, password2 );
    m_setting->hide();
}
