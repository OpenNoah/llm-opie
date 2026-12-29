/* This file is part of the KDE Project
   Copyright (c) 2002 Paul Chitescu <paulc-devel@null.ro>

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License version 2 as published by the Free Software Foundation.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; see the file COPYING.LIB.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.
*/

#include "ksimplesound.h"

#include <kinstance.h>
#include <kaboutdata.h>
#include <kaction.h>
#include <kstdaction.h>
#include <kfiledialog.h>
#include <klocale.h>
#include <qpushbutton.h>
#include <qsound.h>
#include <qlayout.h>
#include <kdebug.h>
#include "mp3.h"

// vendor: sounds are played by libmadplayer, not by QSound

KSoundWidget::KSoundWidget( QWidget *parent, const char *name )
    : QWidget( parent, name )
{
}

KSoundWidget::~KSoundWidget()
{
}

KSimpleSound::KSimpleSound( QWidget *parentWidget, const char *widgetName,
			    QObject *parent, const char *name,
			    const QStringList &args )
    : KParts::ReadOnlyPart( parent, name )
{
    setInstance( SimpleSoundFactory::instance() );

    m_autoplay = true;
    m_loop = false;
    m_hidden = false; // vendor:
    QStringList::ConstIterator it = args.begin();
    for ( ; it != args.end(); it++ )
    {
	int equalPos = (*it).find( "=" );
	if ( equalPos > 0 )
	{
	    QString name = (*it).left( equalPos ).stripWhiteSpace().lower();
	    QString value = (*it).mid( equalPos+1 ).stripWhiteSpace();

	    if ( value.left( 1 ) == "\"" && value.right( 1 ) == "\"" )
		value = value.mid( 1, value.length()-2 );

	    value = value.lower();

	    if ( name == "autostart" && value == "false" )
		m_autoplay = false;
	    else if ( name == "loop" && value == "true" )
		m_loop = true;
	    else if ( name == "hidden" && value == "true" )     // vendor:
		m_hidden = true;
	}
    }

    // vendor: two buttons in a widget of their own
    KSoundWidget *box = new KSoundWidget( parentWidget, widgetName );
    m_soundWidget = box;
    QHBoxLayout *layout = new QHBoxLayout( box );
    QPushButton *btn = new QPushButton( i18n( "Play" ), box, widgetName );
    connect( btn, SIGNAL( clicked() ),
	     this, SLOT( play() ) );
    btn->setFlat( true );
    QPushButton *stopBtn = new QPushButton( i18n( "stop" ), box, widgetName ); // vendor:
    connect( stopBtn, SIGNAL( clicked() ),
	     this, SLOT( stop() ) );
    stopBtn->setFlat( true );
    layout->setSpacing( 4 );
    layout->setMargin( 0 );
    layout->addItem( new QSpacerItem( 20, 10 ) );
    layout->addWidget( btn );
    layout->addWidget( stopBtn );
    layout->addItem( new QSpacerItem( 20, 10, QSizePolicy::Maximum, QSizePolicy::Expanding ) );
    layout->addItem( new QSpacerItem( 20, 1 ) );
    btn->resize( 30, 10 );
    stopBtn->resize( 30, 10 );
    box->resize( 150, 30 );
    if ( m_hidden )
	box->hide();
    else
	box->show();
    setWidget( box );
    setXMLFile( "ksimplesound.rc" );
    KStdAction::open( this, SLOT( fileOpen() ), actionCollection() );
    new KAction( btn->text(), "1rightarrow.png", 0, this, SLOT( play() ),
		 actionCollection(), "player_play" );
#if defined(KONQ_EMBEDDED)
    new QObject( actionCollection(), "player_bar" );
#endif
}

KSimpleSound::~KSimpleSound()
{
    StopMp3();                          // vendor:
    DestroyMp3();
}

// vendor:
void KSimpleSound::stop()
{
    kdDebug() << "[KSimpleSound::stop()]Sound file name:" << m_file << endl;
    m_file.ascii();
    if ( !m_file.isEmpty() )
    {
	StopMp3();
	DestroyMp3();
    }
}

void KSimpleSound::play()
{
    if ( !m_hidden ) // vendor:
	widget()->show();
    kdDebug() << "[KSimpleSound::play()]Sound file name:" << m_file << endl;
    m_file.local8Bit();
    if ( !m_file.isEmpty() )
    {
	InitMp3();
	if ( m_loop )
	    repeatPlaymp3( m_file.local8Bit(), -1 );
	else
	    playmp3( m_file.local8Bit() );
    }
}

bool KSimpleSound::openFile()
{
    if ( !m_file.isEmpty() )
    {
	kdDebug() << "[KSimpleSound::openFile()]Sound file name:" << m_file << endl; // vendor:
	if ( m_autoplay )
	    play();
	return true;
    }
    return false;
}

void KSimpleSound::fileOpen()
{
    QString file_name = KFileDialog::getOpenFileName( m_file );

    if ( !file_name.isEmpty() )
	openURL( file_name );
}

KInstance* s_instance = 0L;
KAboutData* s_about = 0L;

SimpleSoundFactory::SimpleSoundFactory()
    : KParts::Factory()
{
}

SimpleSoundFactory::~SimpleSoundFactory()
{
    StopMp3();                          // vendor:
    DestroyMp3();
    delete s_instance;
    delete s_about;
	
    s_instance = 0L;
}

KParts::Part* SimpleSoundFactory::createPartObject(
		    QWidget *parentWidget, const char *widgetName,
		    QObject *parent, const char *name,
		    const char * /*classname*/, const QStringList &args )
{
    if ( QSound::available() )
	return new KSimpleSound( parentWidget, widgetName, parent, name, args );

    return 0;
}

KInstance* SimpleSoundFactory::instance()
{
    if ( !s_instance )
    {
	s_about = new KAboutData( "ksimplesound", I18N_NOOP( "KSimpleSound" ), "0.1" );
	s_about->addAuthor( "Paul Chitescu", 0, "paulc-devel@null.ro" );
	s_instance = new KInstance( s_about );
    }
    return s_instance;
}

extern "C" void *init_libksimplesound()
{
    return new SimpleSoundFactory;
}

#if defined(KONQ_EMBEDDED)

#include <kdebug.h>

// vendor: the function play() for JavaScript, written for the KJS of KDE 3.1, is left out

#include <kconfig.h>
#include <kio/mimehandler.h>

extern "C" void konqe_register_libksimplesound()
{
    KConfig *config = KGlobal::config();
    KConfigGroupSaver saver( config, QString::fromLatin1( "KSimpleSound" ) );
    if ( config->readBoolEntry( "GlobalEnabled", true ) ) {
	if ( !QSound::available() )
	{
	    kdWarning()<< "QSound support is not available!" <<endl;
	    return;
	}
	QStringList types;
	types << "application/x-mplayer2" << ".mp3";    // vendor:
	types << "application/x-activex-handler" << ".mp3";
	types << "audio/mp3" << "audio/x-mp3" << ".mp3";
	types << "audio/wav" << "audio/x-wav" << ".wav";
	KIO::MimeHandler::AddHandler( new KIO::MimePart( types, new SimpleSoundFactory ) );
    }
}
#endif // KONQ_EMBEDDED

#include "ksimplesound.moc"
