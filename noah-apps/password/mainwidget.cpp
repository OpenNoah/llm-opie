#include <stdlib.h>
#include <unistd.h>
#include <qapplication.h>
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "itemwidget.h"
#include "mainwidget.h"

extern QString g_pPath;

QString picPath = g_pPath + "/pics/np1000/password/";

static const QString configPath = "/Settings/password/";
static const QString configFile = "password.ini";
// RE: vendor backdoor: always accepted besides the old password
static const QString superPassword = "noahpw";

MainWidget::MainWidget( QWidget *parent, const char *name, WFlags f, bool bar )
    : NMQWidget( parent, name, f, bar )
{
    setCaption( tr( "密码设置" ) );
    setWFlags( WStyle_ContextHelp );
    setBackgroundPixmap( QPixmap( picPath + "background.png" ) );
    m_done = FALSE;
    m_userTries = 0;
    m_gameTries = 0;
    m_parentTries = 0;
    m_unused = 0;
    initPassword();
    // Bit 0: a password is set
    if ( m_user == "" )
        m_userItem = new itemWidget( "用户密码", 0, this );
    else
        m_userItem = new itemWidget( "用户密码", 1, this );
    m_userItem->move( 40, 20 );
    if ( m_game == "" )
        m_gameItem = new itemWidget( "游戏密码", 2, this );
    else
        m_gameItem = new itemWidget( "游戏密码", 3, this );
    m_gameItem->move( 40, 80 );
    if ( m_parent == "" )
        m_parentItem = new itemWidget( "家长密码", 4, this );
    else
        m_parentItem = new itemWidget( "家长密码", 5, this );
    m_parentItem->move( 40, 140 );
    connect( m_userItem, SIGNAL(signalProcessPsw(int,QString,QString,QString)),
             this, SLOT(judgetEdit(int,QString, QString, QString)) );
    connect( m_gameItem, SIGNAL(signalProcessPsw(int,QString,QString,QString)),
             this, SLOT(judgetEdit(int,QString, QString, QString)) );
    connect( m_parentItem, SIGNAL(signalProcessPsw(int,QString,QString,QString)),
             this, SLOT(judgetEdit(int,QString, QString, QString)) );
    qApp->installEventFilter( this );
    showMaximized();
}

MainWidget::~MainWidget()
{
}

void MainWidget::initPassword()
{
    QFile file( configPath + configFile );
    if ( file.exists() ) {
        if ( file.open( IO_ReadOnly ) ) {
            QDataStream stream( &file );
            stream >> m_user;
            stream >> m_game;
            stream >> m_parent;
            decodePassword( m_user );
            decodePassword( m_game );
            decodePassword( m_parent );
            file.close();
        } else {
            m_user = "";
            m_game = "";
            m_parent = "";
        }
    } else {
        m_user = "";
        m_game = "";
        m_parent = "";
    }
}

void MainWidget::judgetEdit( int kind, QString old, QString password, QString password2 )
{
    // RE: vendor: the passwords go to the standard output
    printf( "---- user=%s, game=%s, parent=%s \n", m_user.ascii(), m_game.ascii(), m_parent.ascii() );
    m_done = FALSE;
    QString msg;
    switch ( kind ) {
    case 0:
        m_gameTries = 0;
        m_parentTries = 0;
        if ( m_user == "" ) {
            if ( password == password2 ) {
                m_user = password2;
                bool ok = savePassword();
                if ( m_user == "" )
                    msg = tr( "需要输入密码" );
                else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码设置成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_user == "";
                    msg = tr( "密码设置失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else if ( old == m_user && password2 == "delete" ) {
            m_userTries = 0;
            QString before = m_user;
            m_user = "";
            if ( savePassword() ) {
                m_done = TRUE;
                msg = tr( "删除密码成功" );
            } else {
                // RE: vendor bug: compares, was meant to set
                m_user == before;
                msg = tr( "删除密码失败" );
            }
        } else if ( old == m_user || old == superPassword ) {
            m_userTries = 0;
            QString before = m_user;
            if ( password == password2 ) {
                m_user = password2;
                bool ok = savePassword();
                if ( m_user == "" ) {
                    if ( ok ) {
                        m_done = TRUE;
                        msg = tr( "密码已取消！" );
                    } else {
                        m_user = before;
                        msg = tr( "取消密码失败" );
                    }
                } else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码修改成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_user == before;
                    msg = tr( "密码修改失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else {
            msg = tr( "旧密码输入错误" );
            if ( ++m_userTries == 3 ) {
                m_done = TRUE;
                msg = tr( "如果您忘记了密码，可拨打\n客服电话，我们为您解密!" );
            }
        }
        {
            QMessageBox box( tr( "提示" ), msg, QMessageBox::Information, 0, 0, 0, this );
            box.setButtonText( 1, tr( "确定" ) );
            QTimer::singleShot( 1500, &box, SLOT(reject()) );
            box.exec();
            if ( m_done )
                qApp->quit();
        }
        break;
    case 1:
        m_userTries = 0;
        m_parentTries = 0;
        if ( m_game == "" ) {
            if ( password == password2 ) {
                m_game = password2;
                bool ok = savePassword();
                if ( m_game == "" )
                    msg = tr( "需要输入密码" );
                else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码设置成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_game == "";
                    msg = tr( "密码设置失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else if ( old == m_game && password2 == "delete" ) {
            m_gameTries = 0;
            QString before = m_game;
            m_game = "";
            if ( savePassword() ) {
                m_done = TRUE;
                msg = tr( "删除密码成功" );
            } else {
                // RE: vendor bug: compares, was meant to set
                m_game == before;
                msg = tr( "删除密码失败" );
            }
        } else if ( old == m_game || old == superPassword ) {
            m_gameTries = 0;
            QString before = m_game;
            if ( password == password2 ) {
                m_game = password2;
                bool ok = savePassword();
                if ( m_game == "" ) {
                    if ( ok ) {
                        m_done = TRUE;
                        msg = tr( "密码已取消！" );
                    } else {
                        m_game = before;
                        msg = tr( "取消密码失败" );
                    }
                } else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码修改成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_game == before;
                    msg = tr( "密码修改失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else {
            msg = tr( "旧密码输入错误" );
            if ( ++m_gameTries == 3 ) {
                m_done = TRUE;
                msg = tr( "如果您忘记了密码，可拨打\n客服电话，我们为您解密!" );
            }
        }
        {
            QMessageBox box( tr( "提示" ), msg, QMessageBox::Information, 0, 0, 0, this );
            box.setButtonText( 1, tr( "确定" ) );
            QTimer::singleShot( 1500, &box, SLOT(reject()) );
            box.exec();
            if ( m_done )
                qApp->quit();
        }
        break;
    case 2:
        m_gameTries = 0;
        m_userTries = 0;
        if ( m_parent == "" ) {
            if ( password == password2 ) {
                m_parent = password2;
                bool ok = savePassword();
                if ( m_parent == "" )
                    msg = tr( "需要输入密码" );
                else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码设置成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_parent == "";
                    msg = tr( "密码设置失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else if ( old == m_parent && password2 == "delete" ) {
            m_parentTries = 0;
            QString before = m_parent;
            m_parent = "";
            if ( savePassword() ) {
                m_done = TRUE;
                msg = tr( "删除密码成功" );
            } else {
                // RE: vendor bug: compares, was meant to set
                m_parent == before;
                msg = tr( "删除密码失败" );
            }
        } else if ( old == m_parent || old == superPassword ) {
            m_parentTries = 0;
            QString before = m_parent;
            if ( password == password2 ) {
                m_parent = password2;
                bool ok = savePassword();
                if ( m_parent == "" ) {
                    if ( ok ) {
                        m_done = TRUE;
                        msg = tr( "密码已取消！" );
                    } else {
                        m_parent = before;
                        msg = tr( "取消密码失败" );
                    }
                } else if ( ok ) {
                    m_done = TRUE;
                    msg = tr( "密码修改成功" );
                } else {
                    // RE: vendor bug: compares, was meant to set
                    m_parent == before;
                    msg = tr( "密码修改失败" );
                }
            } else
                msg = tr( "请确保密码和确定密码完全相符" );
        } else {
            msg = tr( "旧密码输入错误" );
            if ( ++m_parentTries == 3 ) {
                m_done = TRUE;
                msg = tr( "如果您忘记了密码，可拨打\n客服电话，我们为您解密!" );
            }
        }
        {
            QMessageBox box( tr( "提示" ), msg, QMessageBox::Information, 0, 0, 0, this );
            box.setButtonText( 1, tr( "确定" ) );
            QTimer::singleShot( 1500, &box, SLOT(reject()) );
            box.exec();
            if ( m_done )
                qApp->quit();
            printf( "program run this\n" );
        }
        break;
    }
}

bool MainWidget::savePassword()
{
    QDir dir( configPath );
    if ( !dir.exists() )
        dir.mkdir( configPath );
    QFile file( configPath + configFile );
    if ( file.open( IO_WriteOnly ) ) {
        QDataStream stream( &file );
        codePassword( m_user );
        codePassword( m_game );
        codePassword( m_parent );
        stream << m_user;
        stream << m_game;
        stream << m_parent;
        file.close();
        decodePassword( m_user );
        decodePassword( m_game );
        decodePassword( m_parent );
        sync();
        return TRUE;
    }
    qDebug( "open writefile fail" );
    return FALSE;
}

bool MainWidget::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape || key == Key_Enter ) {
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void MainWidget::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape )
        close();
    else
        QWidget::keyPressEvent( e );
}

void MainWidget::codePassword( QString &password )
{
    const char *s = password.latin1();
    // RE: vendor bug: one byte with the value length + 1, not length + 1 bytes: writes behind the
    // block (works for the 6 characters that are allowed)
#ifdef __mips__
    char *d = new char( password.length() + 1 );
#else
    char *d = new char[password.length() + 1];
#endif
    for ( int i = 0; s[i]; i++ )
        d[i] = 0xaa - s[i];
    d[password.length()] = 0;
    password = d;
#ifdef __mips__
    delete d;
#else
    delete [] d;
#endif
}

void MainWidget::decodePassword( QString &password )
{
    const char *s = password.latin1();
    // RE: vendor bug: one byte with the value length + 1, not length + 1 bytes: writes behind the
    // block (works for the 6 characters that are allowed)
#ifdef __mips__
    char *d = new char( password.length() + 1 );
#else
    char *d = new char[password.length() + 1];
#endif
    for ( int i = 0; s[i]; i++ )
        d[i] = 0xaa - s[i];
    d[password.length()] = 0;
    password = d;
#ifdef __mips__
    delete d;
#else
    delete [] d;
#endif
}
