#include "shengxiaodialog.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextstream.h>
#include <qtextview.h>

extern QString g_pPath;

const char * ShengXiaoFileName[12] = {
    "zishu.txt", "chouniu.txt", "yinhu.txt", "maotu.txt",
    "chenlong.txt", "sishe.txt", "wuma.txt", "weiyang.txt",
    "shenhou.txt", "youji.txt", "xugou.txt", "haizhu.txt"
};

const char * ShengXiaoPic[12] = {
    "001.png", "002.png", "003.png", "004.png",
    "005.png", "006.png", "007.png", "008.png",
    "009.png", "010.png", "011.png", "012.png"
};

const char * XingZuoFileName[12] = {
    "shuiping.txt", "shuangyu.txt", "baiyang.txt", "jinniu.txt",
    "shuangzi.txt", "juxie.txt", "shizi.txt", "chunv.txt",
    "tianping.txt", "tianxie.txt", "sheshou.txt", "mojie.txt"
};

const char * XingZuoPic[12] = {
    "001.png", "002.png", "003.png", "004.png",
    "005.png", "006.png", "007.png", "008.png",
    "009.png", "010.png", "011.png", "012.png"
};

const char * shengXiaoNote[12] = {
    "子鼠：天生乐观，广结人缘\n   机智、点子多，善解人意",
    "丑牛：固执己见，责任感强\n   脚踏实地，行动缓慢",
    "寅虎：领袖气质，为人诚恳\n   热情勇敢，富冒险精神",
    "卯兔：纤细敏锐，和平主义\n   心思细密，个性温柔体贴",
    "辰龙：朝气蓬勃，不满现实\n   有强壮的体魄，精力充沛",
    "巳蛇：性格蛊惑，聪明    \n   口甜舌滑和深谋远虑",
    "午马：自由奔放，独立心强，性情\n   开朗，浪漫热情，善于词令",
    "未羊：忍耐力强，感情纤细，个性\n   内向，劳碌操心，外柔内刚",
    "申猴：能言善道，活泼好动\n   才智高，且伶俐",
    "酉鸡：色彩敏锐，遵守规律，交友\n   广阔，善于辩论又有说服力",
    "戌狗：大公无私，见义勇为，生性\n   纯朴，诚实友善，忠实可靠",
    "亥猪：知识渊博，为人厚道，真诚\n   正直，凡事认真，人缘极佳"
};

const char * xingZuoNote[12] = {
    "水瓶座：崇尚自由，充满人道精神\n    兴趣广泛，创意十足",
    "双鱼座：感情丰富、心地仁慈\n    舍己为人、善解人意",
    "白羊座：充动，年青，希望，自私\n    它会不理后果在障碍前狂冲",
    "金牛座：稳定、温顺、懒散、耐性\n    踏实、要有人鞭策才行动",
    "双子座：适应力、意外性、快捷\n    双子座有一心二用的特性",
    "巨蟹座：情绪化、仁慈母性\n    但也有心胸窄的一面",
    "狮子座：正面、热情、大方\n    有爱听奉承的特性",
    "处女座：刻苦耐劳、吹毛求疵\n    太过实际、不够浪漫",
    "天秤座：有正义感，公平客观\n    适应力强，能屈能伸",
    "天蝎座：直觉敏锐，不畏挫折\n    感情细腻，恩怨分明",
    "射手座：正直坦率，酷爱和平\n    坚持到底，意志坚定",
    "摩羯座：做事踏实，意志力强\n    尊重权威，看重自己"
};

static QString shengXiaoDataPath = "/data/datetime/shengxiaodata/";
static QString xingZuoDataPath = "/data/datetime/xingzuodata/";
static QString shengXiaoPicPath = "/pics/np1000/datetime/shengxiaopic/";
static QString xingZuoPicPath = "/pics/np1000/datetime/xingzuopic/";
static QString picPath = "/pics/np1000/datetime/mainwidgetpic/";

ShengXiaoDialog::ShengXiaoDialog( bool shengXiao, QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    NOAH_VIEW_SCALED( this )
    m_shengXiao = shengXiao;
    qt_vendor_reserved = TRUE;
    clearWFlags( WStyle_Minimize );
    setWFlags( WStyle_ContextHelp );
    m_index = 0;
    if ( m_shengXiao ) {
        setCaption( tr( "十二生肖" ) );
        setName( "sxhelp" );
    } else {
        setCaption( tr( "十二星座" ) );
        setName( "xzhelp" );
    }
    SetCustomButtons( 2 );
    m_picture = new QLabel( "picture", this );
    m_picture->setFixedSize( 78, 68 );
    m_note = new QLabel( this );
    m_text = new QTextView( this );
    m_text->setHScrollBarMode( QScrollView::AlwaysOff );
    QPalette pal( m_text->palette() );
    pal.setColor( QColorGroup::Highlight, m_text->colorGroup().base() );
    qDebug( "%d,%d,%d", m_text->colorGroup().base().red(), m_text->colorGroup().base().green(), m_text->colorGroup().base().blue() );
    pal.setColor( QColorGroup::HighlightedText, m_text->colorGroup().text() );
    m_text->setPalette( pal );
    freshDisplay();
    m_topLayout = new QHBoxLayout( 5 );
    m_topLayout->addWidget( m_picture );
    m_topLayout->addWidget( m_note );
    m_layout = new QVBoxLayout( this, 0, 1 );
    m_layout->addLayout( m_topLayout );
    m_layout->addWidget( m_text );
    showMaximized();
}

void ShengXiaoDialog::ButtonClicked( WindowDecorationInterface::Button b )
{
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        lastItem();
        break;
    case WindowDecorationInterface::ExtraB:
        nextItem();
        break;
    default:
        qDebug( "error button b %d", b );
    }
}

void ShengXiaoDialog::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_U )
        nextItem();
    else if ( e->key() == Key_D )
        lastItem();
    else
        QDialog::keyPressEvent( e );
}

void ShengXiaoDialog::lastItem()
{
    if ( m_index == 0 )
        m_index = 11;
    else
        m_index--;
    freshDisplay();
}

void ShengXiaoDialog::nextItem()
{
    if ( m_index == 11 )
        m_index = 0;
    else
        m_index++;
    freshDisplay();
}

void ShengXiaoDialog::freshDisplay()
{
    if ( m_index < 0 || m_index >= 12 )
        return;
    if ( m_shengXiao ) {
        m_note->setText( tr( shengXiaoNote[m_index] ) );
        m_picture->setPixmap( QPixmap( g_pPath + shengXiaoPicPath + ShengXiaoPic[m_index] ) );
        QFile file( g_pPath + shengXiaoDataPath + ShengXiaoFileName[m_index] );
        if ( file.open( IO_ReadOnly ) ) {
            QTextStream stream( &file );
            m_text->setText( stream.read() );
            file.close();
        } else {
            qDebug( ( "do not open file" + g_pPath + shengXiaoDataPath + QString( ShengXiaoFileName[m_index] ) ).latin1() );
        }
    } else {
        m_note->setText( tr( xingZuoNote[m_index] ) );
        m_picture->setPixmap( QPixmap( g_pPath + xingZuoPicPath + XingZuoPic[m_index] ) );
        QFile file( g_pPath + xingZuoDataPath + XingZuoFileName[m_index] );
        if ( file.open( IO_ReadOnly ) ) {
            QTextStream stream( &file );
            QString str = stream.read();
            m_text->setText( str );
#ifndef NOAH_HOST_PORT          // the text as a format: it has % in it
            qDebug( ( "file is :" + str ).latin1() );
#endif
            file.close();
        } else {
            qDebug( "do not open file" );
        }
    }
}

QImage ShengXiaoDialog::GetButtonImage( WindowDecorationInterface::Button b, int state ) const
{
    QString path = g_pPath + picPath;
    switch ( b ) {
    case WindowDecorationInterface::ExtraA:
        path += ( state & 1 ) && ( state & 2 ) ? "up_clk.png" : "up.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += ( state & 1 ) && ( state & 2 ) ? "down_clk.png" : "down.png";
        break;
    default:
        qDebug( "error button b %d", b );
    }
    return QImage( path );
}

ShengXiaoDialog::~ShengXiaoDialog()
{
    if ( m_topLayout ) {
        delete m_topLayout;
        m_topLayout = 0;
    }
    if ( m_layout ) {
        delete m_layout;
        m_layout = 0;
    }
    if ( m_text ) {
        delete m_text;
        m_text = 0;
    }
    if ( m_note ) {
        delete m_note;
        m_note = 0;
    }
    if ( m_picture ) {
        delete m_picture;
        m_picture = 0;
    }
}

int ShengXiaoDialog::GetButtonWidth( WindowDecorationInterface::Button b )
{
    if ( b == WindowDecorationInterface::ExtraA || b == WindowDecorationInterface::ExtraB )
        return 40;
    return NMTitleButtonsInterface::GetButtonWidth( b );
}

int ShengXiaoDialog::GetButtonIntervalWidth( WindowDecorationInterface::Button b )
{
    if ( b == WindowDecorationInterface::ExtraA || b == WindowDecorationInterface::ExtraB )
        return 2;
    return NMTitleButtonsInterface::GetButtonIntervalWidth( b );
}
