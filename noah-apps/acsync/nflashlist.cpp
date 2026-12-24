// nflashlist.cpp: the languages of the dialogues
#include "nflashlist.h"
#include "nflash.h"
#include <nmlistbox.h>
#include <stdio.h>

NFlashList::NFlashList( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    setCaption( QObject::tr( "moreconv" ) );
    m_list = new NMListBox( this );
    m_list->setGeometry( 0, 0, 320, 214 );
    connect( m_list, SIGNAL( releasedKeyDownAtBottomItem(QListBoxItem *) ), this, SLOT( setListTopItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( releasedKeyUpAtTopItem(QListBoxItem *) ), this, SLOT( setListBottomItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( clicked(QListBoxItem *) ), this, SLOT( EnterLessonList(QListBoxItem *) ) );
    connect( m_list, SIGNAL(releasedKeyEnter(QListBoxItem * )), this, SLOT( EnterLessonList(QListBoxItem *) ) );
    insertItem();
    QWidget::showMaximized();
    setName( "NFlashList" );
    m_lessons = new NFlash( this, SHOW_DIALOG );
}

void NFlashList::insertItem()
{
    m_list->insertItem( 0, tr( "english" ) );
    m_list->insertItem( 1, tr( "german" ) );
    m_list->insertItem( 2, tr( "french" ) );
    m_list->insertItem( 3, tr( "japanese" ) );
    m_list->insertItem( 4, tr( "korean" ) );
    m_list->insertItem( 5, tr( "spainish" ) );
}

NFlashList::~NFlashList()
{
    if ( m_list ) {
        delete m_list;
        m_list = 0;
    }
    if ( m_lessons ) {
        delete m_lessons;
        m_lessons = 0;
    }
}

void NFlashList::setListTopItem( QListBoxItem * )
{
    m_list->setSelected( 0, TRUE );
    m_list->triggerUpdate( TRUE );
}

void NFlashList::setListBottomItem( QListBoxItem * )
{
    int n = m_list->count();
    if ( n > 1 ) {
        m_list->setSelected( n - 1, TRUE );
        m_list->triggerUpdate( TRUE );
    }
}

void NFlashList::EnterLessonList( QListBoxItem *item )
{
    if ( !item ) {
        printf( "=====EnterLessonList item is NULL======\n" );
        return;
    }
    int id = m_list->ID( item );
    if ( m_lessons ) {
        m_lessons->SetAppType( id );
        m_lessons->showMaximized();
    }
}

void NFlashList::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
}
