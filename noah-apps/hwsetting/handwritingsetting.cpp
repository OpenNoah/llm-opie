#include <stdlib.h>
#include <qapplication.h>
#include <qcopchannel_qws.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>
#include <qpe/config.h>
#include <qpe/resource.h>
#include "handwritingsetting.h"
#include "mycolorview.h"
#include "mywidthview.h"
#include "nmpushbutton.h"
#include "nmradiosview.h"
#include "nmtapbutton.h"

static const int intervals[] = { 300, 500, 700, 1000 };     // milliseconds
static const int widths[] = { 1, 2, 3, 4 };

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

HandWritingSetting::HandWritingSetting( QWidget *parent, const char *name, WFlags f )
    : QFrame( parent, name, f | WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    setCaption( toUnicode( "手写设置" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/systemsettings/hwsetting_bg.png" );
    setBackgroundPixmap( background );
    m_timeTab = new NMTapButton( this, 0, 0 );
    m_timeTab->setFocusPolicy( NoFocus );
    m_timeTab->setText( toUnicode( "抬笔时间" ) );
    m_timeTab->setBackgroundPixmap( background );
    m_timeTab->setBackgroundOrigin( ParentOrigin );
    m_timeTab->setGeometry( 0, 18, 92, 39 );
    connect( m_timeTab, SIGNAL(clicked()), this, SLOT(slotProcTapTimeClicked()) );
    m_widthTab = new NMTapButton( this, 0, 0 );
    m_widthTab->setFocusPolicy( NoFocus );
    m_widthTab->setText( toUnicode( "线条宽度" ) );
    m_widthTab->setBackgroundPixmap( background );
    m_widthTab->setBackgroundOrigin( ParentOrigin );
    m_widthTab->setGeometry( 0, 56, 92, 39 );
    connect( m_widthTab, SIGNAL(clicked()), this, SLOT(slotProcTapWidthClicked()) );
    m_colorTab = new NMTapButton( this, 0, 0 );
    m_colorTab->setFocusPolicy( NoFocus );
    m_colorTab->setText( toUnicode( "线条颜色" ) );
    m_colorTab->setBackgroundPixmap( background );
    m_colorTab->setBackgroundOrigin( ParentOrigin );
    m_colorTab->setGeometry( 0, 94, 92, 39 );
    connect( m_colorTab, SIGNAL(clicked()), this, SLOT(slotProcTapColorClicked()) );
    m_stack = new QWidgetStack( this );
    m_stack->setGeometry( 92, 0, 224, 184 );
    QList<QString> times;
    times.append( new QString( toUnicode( " 0.3秒" ) ) );
    times.append( new QString( toUnicode( " 0.5秒" ) ) );
    times.append( new QString( toUnicode( " 0.7秒" ) ) );
    times.append( new QString( toUnicode( " 1秒" ) ) );
    m_timeView = new NMRadiosView( times, m_stack, 0 );
    m_timeView->setBackgroundOrigin( ParentOrigin );
    connect( m_timeView, SIGNAL(clicked(int)), this, SLOT(slotProcTimeClicked(int)) );
    m_stack->addWidget( m_timeView, 0 );
    m_widthView = new MyWidthView( m_stack );
    m_widthView->setBackgroundOrigin( ParentOrigin );
    connect( m_widthView, SIGNAL(clicked(int)), this, SLOT(slotProcWidthClicked(int)) );
    m_stack->addWidget( m_widthView, 1 );
    m_colorView = new MyColorView( m_stack );
    m_colorView->setBackgroundOrigin( ParentOrigin );
    connect( m_colorView, SIGNAL(clicked(int)), this, SLOT(slotProcColorClicked(int)) );
    m_stack->addWidget( m_colorView, 2 );
    m_apply = new NMPushButton( this, 0, 0 );
    m_apply->setFocusPolicy( NoFocus );
    m_apply->setText( toUnicode( "应用" ) );
    m_apply->setBackgroundPixmap( background );
    m_apply->setBackgroundOrigin( ParentOrigin );
    m_apply->setGeometry( 92, 190, 53, 22 );
    connect( m_apply, SIGNAL(clicked()), this, SLOT(slotProcApplyClicked()) );
    m_ok = new NMPushButton( this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setText( toUnicode( "确定" ) );
    m_ok->setBackgroundPixmap( background );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setGeometry( 202, 190, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(slotProcConfirmClicked()) );
    m_cancel = new NMPushButton( this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setText( toUnicode( "取消" ) );
    m_cancel->setBackgroundPixmap( background );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setGeometry( 262, 190, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(slotProcCancelClicked()) );
    qApp->setMainWidget( this );
    qApp->installEventFilter( this );
    initConfig();
    slotProcTapTimeClicked();
}

void HandWritingSetting::initConfig()
{
    Config cfg( "hwsetting" );
    cfg.setGroup( "interval" );
    m_time = cfg.readNumEntry( "index", 1 );
    m_timeView->setButton( m_time );
    cfg.setGroup( "lineWidth" );
    m_width = cfg.readNumEntry( "index", 1 );
    m_widthView->initConfig( m_width );
    cfg.setGroup( "LineColor" );
    m_color = cfg.readNumEntry( "index", 16 );
    m_colorView->initConfig( m_color );
}

bool HandWritingSetting::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            applyAllChanged();
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void HandWritingSetting::slotProcApplyClicked()
{
    applyAllChanged();
}

void HandWritingSetting::slotProcConfirmClicked()
{
    applyAllChanged();
    close();
}

void HandWritingSetting::applyAllChanged()
{
    Config cfg( "hwsetting" );
    cfg.setGroup( "interval" );
    cfg.writeEntry( "index", m_time );
    cfg.writeEntry( "value", intervals[m_time] );
    cfg.setGroup( "lineWidth" );
    cfg.writeEntry( "index", m_width );
    cfg.writeEntry( "value", widths[m_width] );
    cfg.setGroup( "LineColor" );
    cfg.writeEntry( "index", m_color );
    cfg.writeEntry( "red", colorArray[m_color].red() );
    cfg.writeEntry( "green", colorArray[m_color].green() );
    cfg.writeEntry( "blue", colorArray[m_color].blue() );
    // RE: vendor bug: the file is only written when cfg goes, after the message and the sync
    QCopChannel::send( "QPE/HWProperty", "updateHandwriting()" );
    system( "sync" );
}

HandWritingSetting::~HandWritingSetting()
{
}

void HandWritingSetting::slotProcTapTimeClicked()
{
    m_timeTab->setSelected( TRUE );
    m_widthTab->setSelected( FALSE );
    m_colorTab->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void HandWritingSetting::slotProcTapWidthClicked()
{
    m_timeTab->setSelected( FALSE );
    m_widthTab->setSelected( TRUE );
    m_colorTab->setSelected( FALSE );
    m_stack->raiseWidget( 1 );
}

void HandWritingSetting::slotProcTapColorClicked()
{
    m_timeTab->setSelected( FALSE );
    m_widthTab->setSelected( FALSE );
    m_colorTab->setSelected( TRUE );
    m_stack->raiseWidget( 2 );
    m_colorView->setFocus();
}

void HandWritingSetting::slotProcCancelClicked()
{
    close();
}

void HandWritingSetting::slotProcColorClicked( int index )
{
    m_color = index;
}

void HandWritingSetting::slotProcWidthClicked( int index )
{
    m_width = index;
}

void HandWritingSetting::slotProcTimeClicked( int index )
{
    m_time = index;
}
