#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include "mylineedit.h"
#include "nmpushbutton.h"
#include "settingwidget.h"

extern QString picPath;

settingWidget::settingWidget( int type, QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f ), m_type( type ), m_step( 0 )
{
    setBackgroundColor( Qt::white );
    setWFlags( WStyle_ContextHelp );
    setBackgroundPixmap( QPixmap( picPath + "settingwidget_bg.png" ) );
    initialize();
    qApp->installEventFilter( this );
    showMaximized();
}

settingWidget::~settingWidget()
{
    delete m_passwordLabel;
    delete m_password;
    delete m_confirmLabel;
    delete m_confirm;
    delete m_oldLabel;
    delete m_old;
    delete m_newLabel;
    delete m_new;
    delete m_newConfirmLabel;
    delete m_newConfirm;
    delete m_deleteLabel;
    delete m_delete;
    delete m_ok;
    delete m_cancel;
}

void settingWidget::initialize()
{
    m_passwordLabel = new QLabel( tr( "请输入密码" ), this );
    m_passwordLabel->setBackgroundColor( Qt::white );
    m_passwordLabel->move( 37, 20 );
    m_passwordLabel->hide();
    m_password = new MyLineEdit( this );
    m_password->setBackgroundColor( Qt::white );
    m_password->move( 125, 24 );
    m_password->setFixedSize( 170, 22 );
    m_password->hide();
    m_confirmLabel = new QLabel( tr( "请确认密码" ), this );
    m_confirmLabel->setBackgroundColor( Qt::white );
    m_confirmLabel->move( 37, 20 );
    m_confirmLabel->hide();
    m_confirm = new MyLineEdit( this );
    m_confirm->setBackgroundColor( Qt::white );
    m_confirm->move( 125, 24 );
    m_confirm->setFixedSize( 170, 22 );
    m_confirm->hide();
    m_oldLabel = new QLabel( tr( "请输入旧密码" ), this );
    m_oldLabel->setBackgroundColor( Qt::white );
    m_oldLabel->move( 22, 20 );
    m_oldLabel->hide();
    m_old = new MyLineEdit( this );
    m_old->setBackgroundColor( Qt::white );
    m_old->move( 125, 24 );
    m_old->setFixedSize( 170, 22 );
    m_old->hide();
    m_newLabel = new QLabel( tr( "请输入新密码" ), this );
    m_newLabel->setBackgroundColor( Qt::white );
    m_newLabel->move( 22, 20 );
    m_newLabel->hide();
    m_new = new MyLineEdit( this );
    m_new->setBackgroundColor( Qt::white );
    m_new->move( 125, 24 );
    m_new->setFixedSize( 170, 22 );
    m_new->hide();
    m_newConfirmLabel = new QLabel( tr( "请确认新密码" ), this );
    m_newConfirmLabel->setBackgroundColor( Qt::white );
    m_newConfirmLabel->move( 22, 20 );
    m_newConfirmLabel->hide();
    m_newConfirm = new MyLineEdit( this );
    m_newConfirm->setBackgroundColor( Qt::white );
    m_newConfirm->move( 125, 24 );
    m_newConfirm->setFixedSize( 170, 22 );
    m_newConfirm->hide();
    m_deleteLabel = new QLabel( tr( "请输入密码" ), this );
    m_deleteLabel->setBackgroundColor( Qt::white );
    m_deleteLabel->move( 37, 20 );
    m_deleteLabel->hide();
    m_delete = new MyLineEdit( this );
    m_delete->setBackgroundColor( Qt::white );
    m_delete->move( 125, 24 );
    m_delete->setFixedSize( 170, 22 );
    m_delete->hide();
    m_buttons = new QWidget( this );
    m_buttons->setGeometry( QRect( 38, 65, 252, 27 ) );
    m_buttons->setBackgroundColor( Qt::white );
    m_ok = new NMPushButton( tr( "确认" ), m_buttons, 0, 0 );
    m_ok->setFixedSize( 53, 22 );
    m_ok->hide();
    m_cancel = new NMPushButton( tr( "取消" ), m_buttons, 0, 0 );
    m_cancel->setFixedSize( 53, 22 );
    m_cancel->hide();
    switch ( m_type ) {
    case 0:
        m_passwordLabel->show();
        m_password->show();
        m_ok->show();
        break;
    case 1:
        m_deleteLabel->show();
        m_delete->show();
        m_ok->show();
        m_cancel->show();
        break;
    case 2:
        m_oldLabel->show();
        m_old->show();
        m_ok->show();
        break;
    }
    m_layout = new QHBoxLayout( m_buttons, 0, 1 );
    m_layout->addWidget( m_ok );
    m_layout->addWidget( m_cancel );
    m_layout->setAlignment( AlignRight );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(slotOkClicked()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(slotCancelClicked()) );
    connect( this, SIGNAL(signalFreshWindow(int)), this, SLOT(slotFreshWindow(int)) );
}

void settingWidget::slotOkClicked()
{
    switch ( m_type ) {
    case 0:
        if ( m_step == 1 ) {
            emit signalProcessPsw( 0, "", m_password->text(), m_confirm->text() );
            return;
        }
        m_step++;
        m_step %= 3;
        break;
    case 2:
        if ( m_step == 2 )
            emit signalProcessPsw( 2, m_old->text(), m_new->text(), m_newConfirm->text() );
        m_step++;
        m_step %= 3;
        break;
    case 1:
        emit signalProcessPsw( 1, m_delete->text(), "", "delete" );
        break;
    }
    emit signalFreshWindow( m_step );
}

void settingWidget::slotCancelClicked()
{
    hide();
}

void settingWidget::slotFreshWindow( int )
{
    switch ( m_type ) {
    case 0:
        if ( m_step == 0 ) {
            m_passwordLabel->show();
            m_password->show();
            m_ok->show();
        } else if ( m_step == 1 ) {
            m_confirmLabel->show();
            m_confirm->show();
            m_confirm->setFocus();
            m_ok->show();
            m_cancel->show();
            m_passwordLabel->hide();
            m_password->hide();
        }
        break;
    case 2:
        if ( m_step == 0 ) {
            m_oldLabel->show();
            m_old->show();
            m_ok->show();
        } else if ( m_step == 1 ) {
            m_oldLabel->hide();
            m_old->hide();
            m_ok->show();
            m_newLabel->show();
            m_new->show();
            m_new->setFocus();
            m_cancel->show();
        } else if ( m_step == 2 ) {
            m_newLabel->hide();
            m_new->hide();
            m_newConfirmLabel->show();
            m_newConfirm->show();
            m_newConfirm->setFocus();
            m_cancel->show();
            m_ok->show();
        }
        break;
    }
}

bool settingWidget::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            slotCancelClicked();
            return TRUE;
        } else if ( key == Key_Enter ) {
            slotOkClicked();
            return TRUE;
        }
    }
    return FALSE;
}
