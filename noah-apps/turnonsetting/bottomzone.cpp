#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "bottomzone.h"
#include "nmpushbutton.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

BottomZone::BottomZone( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    setFixedHeight( 30 );
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
    setBackgroundOrigin( ParentOrigin );
    m_apply = new NMPushButton( toUnicode( "应用" ), this, 0, 0 );
    m_apply->setFocusPolicy( NoFocus );
    m_apply->setGeometry( 92, 6, 53, 22 );
    connect( m_apply, SIGNAL(clicked()), this, SLOT(slotProcApplyClicked()) );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 202, 6, 53, 22 );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(slotProcConfirmClicked()) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 262, 6, 53, 22 );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(slotProcCancelClicked()) );
}

BottomZone::~BottomZone()
{
}

void BottomZone::slotProcApplyClicked()
{
    emit clicked( ButtonApply );
}

void BottomZone::slotProcConfirmClicked()
{
    emit clicked( ButtonOk );
}

void BottomZone::slotProcCancelClicked()
{
    emit clicked( ButtonCancel );
}
