#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include "greetingsetting.h"
#include "nmpushbutton.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

bool GreetingSetting::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( ( (QKeyEvent *)e )->key() == Key_Enter ) {
            clickedOk();
            return TRUE;
        }
    }
    return FALSE;
}

GreetingSetting::GreetingSetting( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setWFlags( WStyle_ContextHelp );
    setCaption( toUnicode( "开机题词" ) );
    m_label = new QLabel( this );
    m_label->setGeometry( 41, 30, 70, 15 );
    m_label->setAlignment( AlignLeft | AlignTop );
    m_label->setBackgroundColor( white );
    m_label->setText( toUnicode( "请输入题词" ) );
    m_edit = new QLineEdit( this );
    m_edit->setFont( QFont( m_edit->font().family(), 16 ) );
    m_edit->setGeometry( 108, 25, 179, 27 );
    m_edit->setMaxLength( 180 );
    connect( m_edit, SIGNAL(returnPressed()), this, SLOT(clickedOk()) );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 181, 74, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(clickedOk()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 238, 74, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(reject()) );
    m_edit->installEventFilter( this );
    m_ok->installEventFilter( this );
    m_cancel->installEventFilter( this );
    qApp->installEventFilter( this );
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/greeting_bg.png" ) );
    loadConfig();
    showMaximized();
}

void GreetingSetting::clickedOk()
{
    QString text = m_edit->text();
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    if ( text.isNull() || text.stripWhiteSpace().isEmpty() ) {
        QMessageBox::warning( this, toUnicode( "信息提示" ), toUnicode( "必须输入题词!" ), toUnicode( "确定" ) );
        return;
    }
    cfg.writeEntry( "GREETING", text );
    cfg.write();
    system( "/bin/sync" );
    close();
}

void GreetingSetting::reject()
{
    close();
}

void GreetingSetting::loadConfig()
{
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    QString text = cfg.readEntryDirect( "GREETING", QString::null );
    if ( text == QString::null )
        return;
    m_edit->setText( text );
}

GreetingSetting::~GreetingSetting()
{
}
