#include <stdlib.h>
#include <qlabel.h>
#include <qscrollview.h>
#include "NSSImgsDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"

NSSImgsDlg::NSSImgsDlg( QWidget *parent, const char *name )
    : NSSQDialog( parent, name )
{
    initUI();
}

NSSImgsDlg::~NSSImgsDlg()
{
}

void NSSImgsDlg::initUI()
{
    m_scale = 1.0;
    m_height = 100;
    m_width = 300;
    setBackgroundPixmap( QPixmap( NSS_PIC( "img_bg.png" ) ) );
    setFixedSize( QPixmap( NSS_PIC( "img_bg.png" ) ).size() );
    move( 0, 26 );
    QPixmap close( NSS_PIC( "MoveClose.png" ) );
    QScrollView *view = new QScrollView( this );
    view->setFrameShape( QFrame::NoFrame );
    view->setVScrollBarMode( QScrollView::Auto );
    view->setHScrollBarMode( QScrollView::Auto );
    view->viewport()->setBackgroundColor( white );
    view->setGeometry( 7, 30, 295, 170 );
    m_pImage = new QLabel( view->viewport() );
    view->addChild( m_pImage );

    NSSPushButton *closeButton = new NSSPushButton( this );
    closeButton->setNormalPixmap( close );
    closeButton->setHitPixmap( QPixmap( NSS_PIC( "MoveClose_hit.png" ) ) );
    closeButton->move( QPixmap( NSS_PIC( "img_bg.png" ) ).width() - close.width() - 10, 0 );
    NSSPushButton *outButton = new NSSPushButton( this );
    outButton->setNormalPixmap( QPixmap( NSS_PIC( "CursorZoomOut.png" ) ) );
    outButton->setHitPixmap( QPixmap( NSS_PIC( "CursorZoomOut_hit.png" ) ) );
    outButton->move( 13, 0 );
    NSSPushButton *inButton = new NSSPushButton( this );
    inButton->setNormalPixmap( QPixmap( NSS_PIC( "CursorZoomIn.png" ) ) );
    inButton->setHitPixmap( QPixmap( NSS_PIC( "CursorZoomIn_hit.png" ) ) );
    inButton->move( outButton->x() + outButton->width(), 0 );
    connect( closeButton, SIGNAL( clicked() ), this, SLOT( close() ) );
    connect( inButton, SIGNAL( clicked() ), this, SLOT( zoomInImg() ) );
    connect( outButton, SIGNAL( clicked() ), this, SLOT( zoomOutImg() ) );
}

void NSSImgsDlg::setText( QString file )
{
    QPixmap pm( file );
    m_height = pm.height();
    m_width = pm.width();
    m_pImage->setPixmap( pm );
    m_pImage->setScaledContents( true );
    m_pImage->show();
}

int NSSImgsDlg::exec()
{
    QSize size = NSSPublic::getDesktopSize();
    move( ( size.width() - width() ) / 2, ( size.height() - height() ) / 2 );
    return QDialog::exec();
}

void NSSImgsDlg::zoomInImg()
{
    if ( m_scale < 1.5f )
        m_scale += 0.1;
    int w = (int)( m_width * m_scale );
    int h = (int)( m_height * m_scale );
    if ( m_pImage->width() != w || m_pImage->height() != h )
        m_pImage->setFixedSize( w, h );
}

void NSSImgsDlg::zoomOutImg()
{
    if ( m_scale > 0.5f )
        m_scale -= 0.1;
    int w = (int)( m_width * m_scale );
    int h = (int)( m_height * m_scale );
    if ( m_pImage->width() != w || m_pImage->height() != h )
        m_pImage->setFixedSize( w, h );
}
