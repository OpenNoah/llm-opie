// The list of the user's files, with a title.
#ifndef RIGHTLIST_H
#define RIGHTLIST_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "mylistbox.h"
#include "settingtype.h"

static inline QString toUnicode( const char *text );

class RightList : public QLabel
{
public:
    RightList( SettingType type, QWidget *parent = 0, const char *name = 0, WFlags f = 0 )
        : QLabel( parent, name, f )
    {
        m_listBox = 0;
        setGeometry( 92, 0, 223, 184 );
        setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/settings_bg.png" ) );
        setBackgroundOrigin( ParentOrigin );
        m_listBox = new MyListBox( type, this );
        m_listBox->setFrameStyle( 0 );
        m_listBox->setGeometry( 0, 25, 223, 159 );
        m_title = new QLabel( this );
        m_title->setGeometry( 8, 5, 100, 15 );
        m_title->setBackgroundOrigin( ParentOrigin );
        m_title->setAlignment( AlignLeft | AlignTop );
        if ( type == SettingMusic )
            m_title->setText( toUnicode( "诺亚音乐" ) );
        else
            m_title->setText( toUnicode( "我的相册" ) );
        m_line = new QLabel( this );
        m_line->setGeometry( 0, 22, 223, 2 );
        m_line->setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/turnonsetting/bg_line.png" ) );
    }
    MyListBox *listBox() { return m_listBox; }

private:
    MyListBox *m_listBox;
    QLabel *m_title;
    QLabel *m_line;
};

#endif
