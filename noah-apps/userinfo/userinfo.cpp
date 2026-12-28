#include <qapplication.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qwidgetstack.h>
#include <qpe/resource.h>
#include "myparentinfoview.h"
#include "myuserinfoview.h"
#include "nmtapbutton.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "userinfo.h"

UserInfo::UserInfo( QWidget *parent, const char *name, WFlags f )
    : QFrame( parent, name, f | WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    NOAH_VIEW_SCALED( this )
    setCaption( tr( "用户信息" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/userinfo/bg.png" );
    setBackgroundPixmap( background );
    m_userTab = new NMTapButton( this, 0, 0 );
    m_userTab->setFocusPolicy( NoFocus );
    m_userTab->setText( tr( "用户信息" ) );
    m_userTab->setBackgroundPixmap( background );
    m_userTab->setBackgroundOrigin( ParentOrigin );
    m_userTab->setGeometry( 0, 18, 92, 39 );
    connect( m_userTab, SIGNAL(clicked()), this, SLOT(slotProcTapUserInfoClicked()) );
    m_parentTab = new NMTapButton( this, 0, 0 );
    m_parentTab->setFocusPolicy( NoFocus );
    m_parentTab->setText( tr( "家长信息" ) );
    m_parentTab->setBackgroundPixmap( background );
    m_parentTab->setBackgroundOrigin( ParentOrigin );
    m_parentTab->setGeometry( 0, 56, 92, 39 );
    connect( m_parentTab, SIGNAL(clicked()), this, SLOT(slotProcTapParentInfoClicked()) );
    m_stack = new QWidgetStack( this );
    m_stack->setGeometry( 90, 0, 227, 210 );
    m_user = new MyUserInfoView( m_stack );
    m_user->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_user, 0 );
    m_parent = new MyParentInfoView( m_stack );
    m_parent->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_parent, 1 );
    qApp->setMainWidget( this );
    slotProcTapUserInfoClicked();
}

void UserInfo::closeEvent( QCloseEvent *e )
{
    if ( checkDataSave() )
        QWidget::closeEvent( e );
}

bool UserInfo::checkDataSave()
{
    bool ok = TRUE;
    if ( m_user->IsChanged() || m_parent->IsChanged() ) {
        QString text = tr( "数据已更改,是否保存?" );
        QMessageBox box( tr( "提示" ), text, QMessageBox::Information,
                         QMessageBox::Yes | QMessageBox::Default, QMessageBox::No,
                         QMessageBox::Cancel | QMessageBox::Escape, 0, 0, TRUE, WStyle_DialogBorder );
        box.setButtonText( 1, tr( "是" ) );
        box.setButtonText( 4, tr( "否" ) );
        box.setButtonText( 2, tr( "取消" ) );
        int answer = box.exec();
        if ( answer == QMessageBox::Yes ) {
            m_user->saveConfig();
            m_parent->saveConfig();
            ok = TRUE;
        } else {
            ok = answer == QMessageBox::No;
        }
    }
    return ok;
}

UserInfo::~UserInfo()
{
}

void UserInfo::keyPressEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        close();
        break;
    }
}

void UserInfo::slotProcTapUserInfoClicked()
{
    m_userTab->setSelected( TRUE );
    m_parentTab->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void UserInfo::slotProcTapParentInfoClicked()
{
    m_userTab->setSelected( FALSE );
    m_parentTab->setSelected( TRUE );
    m_stack->raiseWidget( 1 );
}
