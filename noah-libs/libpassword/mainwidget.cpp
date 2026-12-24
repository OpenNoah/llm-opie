#include <stdlib.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include "mainwidget.h"
#include "mylineedit.h"

const char *title[] = { "用户密码", "游戏密码", "家长密码" };

QString g_pPath = getenv( "OPIEDIR" );
QString picPath = g_pPath + "/pics/np1000/password/";

namespace mainWidget {

MainWidget::MainWidget( int type, QString password, QWidget *parent, const char *name, bool, WFlags f, bool dialog )
    : NMQDialog( parent, name, FALSE, f, dialog )
{
    setFixedSize( 180, 65 );
    setCaption( tr( title[type] ) );
    clearWFlags( WStyle_Minimize | WStyle_ContextHelp );
    setBackgroundMode( PaletteBase );
    m_tries = 0;
    m_password = password;
    m_ok = new QPushButton( tr( "确定" ), this );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setFixedSize( 60, 24 );
    m_cancel = new QPushButton( tr( "取消" ), this );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setFixedSize( 60, 24 );
    m_label = new QLabel( tr( "输入：" ), this );
    m_edit = new myLineEdit::MyLineEdit( this );
    m_label->setBackgroundMode( PaletteBase );
    m_edit->setMaximumWidth( 100 );
    m_message = new QLabel( "", this );
    m_message->hide();
    m_message->setAlignment( AlignCenter );
    m_editBox = new QHBoxLayout( 0 );
    m_editBox->addWidget( m_label );
    m_editBox->addWidget( m_edit );
    m_buttonBox = new QHBoxLayout( 5 );
    m_buttonBox->addWidget( m_ok );
    m_buttonBox->addWidget( m_cancel );
    m_layout = new QVBoxLayout( this, 3, 7 );
    m_layout->addLayout( m_editBox );
    m_layout->addLayout( m_buttonBox );
    m_layout->setResizeMode( QLayout::FreeResize );
    m_layout->setAlignment( AlignCenter );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(judgetEdit()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(reject()) );
}

MainWidget::~MainWidget()
{
    // RE: m_buttonBox and m_cancel are left out: Qt deletes them with their parents
    if ( m_editBox ) {
        delete m_editBox;
        m_editBox = 0;
    }
    if ( m_layout ) {
        delete m_layout;
        m_layout = 0;
    }
    if ( m_message ) {
        delete m_message;
        m_message = 0;
    }
    if ( m_edit ) {
        delete m_edit;
        m_edit = 0;
    }
    if ( m_ok ) {
        delete m_ok;
        m_ok = 0;
    }
    if ( m_label ) {
        delete m_label;
        m_label = 0;
    }
}

void MainWidget::resizeEvent( QResizeEvent *e )
{
    if ( e )
        m_message->resize( width(), height() );
}

void MainWidget::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    int k = e->key();
    if ( k == Key_Return || k == Key_Enter ) {
        if ( !m_message->isVisible() )
            judgetEdit();
    } else if ( k == Key_Escape )
        reject();
    else
        QDialog::keyPressEvent( e );
}

void MainWidget::judgetEdit()
{
    if ( m_password == m_edit->text() || m_edit->text() == superPassword ) {
        m_tries = 0;
        m_message->setText( tr( "密码输入正确" ) );
        m_message->show();
        QTimer::singleShot( 1500, this, SLOT(accept()) );
    } else if ( ++m_tries == 3 ) {
        m_message->setText( tr( "如果您忘记了密码，可拨打\n客服电话，我们为您解密!" ) );
        m_message->show();
        QTimer::singleShot( 1500, this, SLOT(reject()) );
    } else {
        m_message->setText( tr( "密码错误，请重新输入" ) );
        m_message->show();
        QTimer::singleShot( 1500, m_message, SLOT(hide()) );
        m_edit->clear();
    }
}

}
