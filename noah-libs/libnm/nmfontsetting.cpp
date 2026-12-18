/*
 * NMFontSetting -- see nmfontsetting.h. All labels are GBK byte strings as in the vendor
 * (the tap labels contain a literal space, as in the vendor).
 */
#include "nmfontsetting.h"
#include "nmtapbutton.h"
#include "nmpushbutton.h"
#include "nmradiosview.h"

#include <qwidgetstack.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qlist.h>
#include <qevent.h>
#include <qtopia/resource.h>
#include <qtextcodec.h>

// Vendor 0x36b98 (file-local, found by its QTextCodec imports, 2026-12-18): the Chinese
// labels go through it, not through tr() (only the size numbers use tr()). It decodes the
// GBK bytes explicitly, so the labels do not depend on the application's default codec or
// translators.
static QString gbk( const char *s )
{
    QString str( s );
    str = QTextCodec::codecForName( "GBK" )->toUnicode( s );
    return str;
}

NMFontSetting::NMFontSetting( const T_FONTINFO &info, QWidget *parent, const char *name, uint f )
    : QFrame( parent, name, 0x804400, TRUE )
{
    setCaption( gbk( "\xd7\xd6\xcc\xe5\xc9\xe8\xd6\xc3" ) );   // 字体设置
    QPixmap bg = Resource::loadPixmap( "/np1000/systemsettings/settings_bg.png" );
    setBackgroundPixmap( bg );

    // Font tap: switches the stack to the type list.
    m_tapType = new NMTapButton( this, 0, 0 );
    m_tapType->setText( gbk( "\xd7\xd6 \xcc\xe5" ) );              // 字 体
    m_tapType->setBackgroundPixmap( bg );
    m_tapType->setBackgroundOrigin( ParentOrigin );
    m_tapType->setGeometry( 0, 0x12, 0x5c, 0x27 );
    connect( m_tapType, SIGNAL( clicked() ), this, SLOT( slotProcTapTypeClicked() ) );

    // Size tap: switches the stack to the size list.
    m_tapSize = new NMTapButton( this, 0, 0 );
    m_tapSize->setText( gbk( "\xb4\xf3 \xd0\xa1" ) );              // 大 小
    m_tapSize->setBackgroundPixmap( bg );
    m_tapSize->setBackgroundOrigin( ParentOrigin );
    m_tapSize->setGeometry( 0, 0x38, 0x5c, 0x27 );
    connect( m_tapSize, SIGNAL( clicked() ), this, SLOT( slotProcTapSizeClicked() ) );

    m_stack = new QWidgetStack( this, 0 );
    m_stack->setGeometry( 0x5c, 0, 0xe0, 0xb8 );

    QList<QString> types;
    types.append( new QString( gbk( "\xcb\xce\xcc\xe5" ) ) );     // 宋体
    types.append( new QString( gbk( "\xba\xda\xcc\xe5" ) ) );     // 黑体
    types.append( new QString( gbk( "\xd1\xc5\xba\xda" ) ) );     // 雅黑
    types.append( new QString( gbk( "\xd3\xd7\xd4\xb2" ) ) );     // 幼圆
    m_typeView = new NMRadiosView( types, m_stack, 0 );
    m_typeView->setBackgroundOrigin( ParentOrigin );
    connect( m_typeView, SIGNAL( clicked(int) ), this, SLOT( slotProcTypeClicked(int) ) );
    m_stack->addWidget( m_typeView, 0 );

    QList<QString> sizes;
    sizes.append( new QString( tr( "10" ) ) );
    sizes.append( new QString( tr( "12" ) ) );
    sizes.append( new QString( tr( "14" ) ) );
    sizes.append( new QString( tr( "16" ) ) );
    sizes.append( new QString( tr( "18" ) ) );
    sizes.append( new QString( tr( "20" ) ) );
    m_sizeView = new NMRadiosView( sizes, m_stack, 0 );
    m_sizeView->setBackgroundOrigin( ParentOrigin );
    connect( m_sizeView, SIGNAL( clicked(int) ), this, SLOT( slotProcSizeClicked(int) ) );
    m_stack->addWidget( m_sizeView, 1 );

    // Confirm (确定) and cancel (取消).
    m_confirm = new NMPushButton( this, 0, 0 );
    m_confirm->setText( gbk( "\xc8\xb7\xb6\xa8" ) );
    m_confirm->setBackgroundPixmap( bg );
    m_confirm->setBackgroundOrigin( ParentOrigin );
    m_confirm->setGeometry( 0xb8, 0xbf, 0x35, 0x16 );
    connect( m_confirm, SIGNAL( clicked() ), this, SLOT( slotProcConfirmClicked() ) );

    m_cancel = new NMPushButton( this, 0, 0 );
    m_cancel->setText( gbk( "\xc8\xa1\xcf\xfb" ) );
    m_cancel->setBackgroundPixmap( bg );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setGeometry( 0xf4, 0xbf, 0x35, 0x16 );
    connect( m_cancel, SIGNAL( clicked() ), this, SLOT( slotProcCancelClicked() ) );

    // RE: the vendor keeps the requested selection, clamped to the list sizes, and a copy
    // of it for the "changed" check on confirm.
    m_info.type = info.type;
    if ( m_info.type > 3 )
        m_info.type = 0;
    m_info.size = info.size;
    if ( m_info.size > 5 )
        m_info.size = 0;
    m_saved = m_info;
    m_typeView->setButton( m_info.type );
    m_sizeView->setButton( m_info.size );
    slotProcTapTypeClicked();
}

NMFontSetting::~NMFontSetting()
{
}

void NMFontSetting::slotProcTypeClicked( int type )
{
    if ( type < 4 )
        m_info.type = type;
}

void NMFontSetting::slotProcSizeClicked( int size )
{
    if ( size < 6 )
        m_info.size = size;
}

void NMFontSetting::slotProcCancelClicked()
{
    emit SettingNoChange();
    close( FALSE );
}

void NMFontSetting::slotProcTapSizeClicked()
{
    m_tapType->setSelected( FALSE );
    m_tapSize->setSelected( TRUE );
    m_stack->raiseWidget( 1 );
}

void NMFontSetting::slotProcTapTypeClicked()
{
    m_tapType->setSelected( TRUE );
    m_tapSize->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void NMFontSetting::slotProcConfirmClicked()
{
    if ( m_saved.type == m_info.type && m_saved.size == m_info.size ) {
        emit SettingNoChange();
    } else {
        emit SettingChanged( m_info );
    }
    close( FALSE );
}

void NMFontSetting::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape ) {
        emit SettingNoChange();
        close( FALSE );
        return;
    }
    if ( e->key() != Key_Enter )
        return;
    if ( m_saved.type == m_info.type && m_saved.size == m_info.size ) {
        emit SettingNoChange();
    } else {
        emit SettingChanged( m_info );
    }
    close( FALSE );
}

#include "nmfontsetting.moc"
