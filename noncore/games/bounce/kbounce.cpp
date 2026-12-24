/*
 * Copyright (C) 2000 Stefan Schimanski <1Stein@gmx.de>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License,Life or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this program; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include <qlayout.h>
#include <qtimer.h>
#include <qmessagebox.h>

// np1501
#include <qpainter.h>
#include <qimage.h>
#include <qtextcodec.h>
#include <qpe/resource.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "helpwidget.h"
#include "madplayer.h"
#include "madplayerinit.h"
extern "C" int playmp3(const char *);
#include <qpe/noahrootfs.h>        // NOAH_PATH_C: host builds

#include "kbounce.h"
#include "game.h"

// np1501: a full screen with a picture behind it, was a window with menu and labels
KJezzball::KJezzball(QWidget *p, const char* n, WFlags f) 
    : QMainWindow(p,n,WStyle_Customize | WStyle_NoBorder), m_gameWidget( 0 )
{
	setFixedSize( 320, 240 );
	// setup variables
	m_game.level = 1;
	m_game.score = 0;
	m_state = Idle;

	QImage bgimg = Resource::loadImage( "np1000/bounce/bgimg" );
	QPixmap bg;
	bg.convertFromImage( bgimg.smoothScale( width(), height() ) );
	setBackgroundPixmap( bg );

	m_startPix = Resource::loadPixmap( "np1000/bounce/start" );
	m_endPix = Resource::loadPixmap( "np1000/bounce/end" );
	m_continuePix = Resource::loadPixmap( "np1000/bounce/continue" );
	m_pausePix = Resource::loadPixmap( "np1000/bounce/pause" );
	m_helpPix = Resource::loadPixmap( "np1000/bounce/help" );

	// create timers
	m_nextLevelTimer = new QTimer( this, "m_nextLevelTimer" );
	connect( m_nextLevelTimer, SIGNAL(timeout()), this, SLOT(switchLevel()) );

	m_gameOverTimer = new QTimer( this, "m_gameOverTimer" );
	connect( m_gameOverTimer, SIGNAL(timeout()), this, SLOT(gameOverNow()) );

	m_timer = new QTimer( this, "m_timer" );
	connect( m_timer, SIGNAL(timeout()), this, SLOT(second()) );

	// create demo game
	createLevel( 1 );

#ifndef __mips__
	soundReady = 0;      // vendor bug: not set if another program is playing; here the game is silent then
#endif
	soundFree = 1;
	if ( IsMp3OnIdle() )
	{
		soundReady = InitMp3();
		soundFree = 0;
	}
	m_loopTimer = new QTimer( this );
	connect( m_loopTimer, SIGNAL(timeout()), this, SLOT(loopMusic()) );
}

KJezzball::~KJezzball()
{
	DestroyMp3();
}

void KJezzball::newGame()
{
	// Check for running game
	closeGame();
	if ( m_state==Idle )
	{
		// update displays
		m_game.level = 1;
		m_game.score = 0;

		// start new game
		m_state = Running;

		createLevel( m_game.level );
		startLevel();
	}
}

void KJezzball::closeGame()
{
	if ( m_state!=Idle )
	{
		stopLevel();
		m_state = Idle;
	}
}

void KJezzball::pauseGame()
{
	switch ( m_state )
	{
		case Running:
			m_state = Paused;
			m_gameWidget->display( tr("Game paused") );
			stopLevel();
			break;

		case Paused:
		case Suspend:
			m_state = Running;
			m_gameWidget->display( QString::null );
			startLevel();
			break;

		case Idle:
			break;
	}
}

void KJezzball::gameOver()
{
	stopLevel();
	m_gameOverTimer->start( 100, TRUE );
}


void KJezzball::gameOverNow()
{
	m_state = Idle;

	QString score;
	score.setNum( m_game.score );
	QMessageBox::about( this, tr("Game Over"), tr("Game Over!\nScore: %1").arg(score) );
}

void KJezzball::focusOutEvent( QFocusEvent *ev )
{
	m_loopTimer->stop();		// np1501
	StopMusic();			// np1501
	if ( m_state==Running )
	{
		stopLevel();
		m_state = Suspend;
	}

	QMainWindow::focusOutEvent( ev );
}

void KJezzball::focusInEvent ( QFocusEvent *ev )
{
	m_loopTimer->start( 1000, TRUE );	// np1501
	if ( m_state==Suspend )
	{
		startLevel();
		m_state = Running;
	}

	QMainWindow::focusInEvent( ev );
}

void KJezzball::second()
{
	m_level.time--;
	// np1501: instead of a label
	repaint( 295, 50, 25, 30, FALSE );
	if ( m_level.time<=0 )
	{
		gameOver();
	}
}

void KJezzball::died()
{
	m_level.lifes--;
	// np1501: instead of a label
	repaint( 295, 30, 25, 30, FALSE );
	if ( m_level.lifes==0 ) gameOver();
}

void KJezzball::newPercent( int percent )
{
	m_level.percent = percent;	// np1501: was a label
	if ( percent>=75 )
	{
		m_level.score = m_level.lifes*15 + (percent-75)*2*(m_game.level+5);
		nextLevel();
	}
}

void KJezzball::createLevel( int level )
{
	printf( "level======%d\n", level );	// np1501
	// destroy old game
	if ( m_gameWidget ) delete m_gameWidget;

	m_gameWidget = new JezzGame( level, this, "m_gameWidget", WStyle_Customize | WStyle_NoBorder );	// np1501: level+1, m_view

	m_gameWidget->show();
	m_gameWidget->setGeometry( 0, 0, 240, 240 );
	connect( m_gameWidget, SIGNAL(died()), this, SLOT(died()) );
	connect( m_gameWidget, SIGNAL(newPercent(int)), this, SLOT(newPercent(int)) );

	// update displays
	m_level.lifes = level+1;
	m_level.time = (level+2)*30;
	m_level.percent = 0;
	m_level.score = 0;
	repaint( 295, 0, 25, 240, FALSE );	// np1501: instead of the labels
}

void KJezzball::startLevel()
{
	if ( m_gameWidget )
	{
		m_timer->start( 1000 );
		m_gameWidget->start();
	}
}

void KJezzball::stopLevel()
{
	if ( m_gameWidget )
	{
		m_gameWidget->stop();
		m_timer->stop();
	}
}

void KJezzball::nextLevel()
{
	stopLevel();
	m_nextLevelTimer->start( 100, TRUE );
}

void KJezzball::switchLevel()
{
	m_game.score += m_level.score;

	QString score;
	score.setNum( m_level.score );

	QString level;
	level.setNum( m_game.level );

	QString foo = QString(
			tr("Successfully cleared more than 75%.\n") +
			tr("Total score: %1 points\n").arg(score) +
			tr("On to level %1.\nYou get %2 lives this time!")).arg(m_game.level+1).arg(m_game.level+2);

	QMessageBox::information( this, tr("Success"), foo );

	m_game.level++;

	createLevel( m_game.level );
	startLevel();
}

void KJezzball::keyPressEvent( QKeyEvent *ev )
{
	if ( ev->key() == Key_Space ||
			ev->key() == Key_Up ||
			ev->key() == Key_Down ||
			ev->key() == Key_Right ||
			ev->key() == Key_Left )
	{
		m_gameWidget->changeCursor();
	}
	else
	{
		ev->ignore();
	}
}

// np1501: from here to the end

void KJezzball::loopMusic()
{
	m_loopTimer->start( 180000, TRUE );
	PlayMusic( "bgmusic.mp3" );
}

void KJezzball::showHelp()
{
	HelpWidget help( tr("helpinfo") );
	help.setCaption( tr("help") );
	help.exec( FALSE );
}

bool KJezzball::event( QEvent *e )
{
	if ( e->type() == QEvent::Accel )
	{
		int key = ((QKeyEvent *)e)->key();
		if ( key == Key_Escape )
		{
			pauseGame();
			if ( QMessageBox::information( this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
			                               QMessageBox::Yes, QMessageBox::No ) == QMessageBox::Yes )
			{
				closeGame();
				close();
			}
			else
				pauseGame();
		}
		else if ( key == Key_Enter )
			newGame();
	}
	return QMainWindow::event( e );
}

void KJezzball::PlayMusic( QString file )
{
	if ( !soundReady )
		return;
	if ( !IsMp3OnIdle() || !soundFree )
		StopMusic();
	char name[256];
	memset( name, 0, 256 );
	memset( name, 0, 256 );
	QString path;
	path = getenv( "OPIEDIR" );
	path += "/data/minigame/bounce/";
	QString full = path + file;
	strcpy( name, QTextCodec::codecForName("gbk")->fromUnicode( full ) );
	playmp3( NOAH_PATH_C(name) );
}

void KJezzball::StopMusic()
{
	if ( !IsMp3OnIdle() )
		StopMp3();
}

// The five numbers and four buttons at the right of the field
void KJezzball::paintEvent( QPaintEvent *ev )
{
	QRect r = ev->rect();
	QPixmap pix( r.size() );
	pix.fill( this, r.topLeft() );
	QPainter p( &pix, this );
	p.translate( -r.x(), -r.y() );
	p.drawText( 250, 25, tr("Level") );
	p.drawText( 295, 25, tr("%1").arg(m_game.level) );
	p.drawText( 250, 45, tr("Life") );
	p.drawText( 295, 45, tr("%1").arg(m_level.lifes) );
	p.drawText( 250, 65, tr("Time") );
	p.drawText( 295, 65, tr("%1").arg(m_level.time) );
	p.drawPixmap( 245, 90, QPixmap(m_startPix) );
	if ( m_state==Paused )
		p.drawPixmap( 245, 125, QPixmap(m_continuePix) );
	else
		p.drawPixmap( 245, 125, QPixmap(m_pausePix) );
	p.drawPixmap( 245, 160, QPixmap(m_endPix) );
	p.drawPixmap( 245, 195, QPixmap(m_helpPix) );
	p.end();
	bitBlt( this, r.topLeft(), &pix );
}

// 1: start, 2: pause, 3: end, 4: help, 0: none
unsigned short KJezzball::validRect( QMouseEvent *ev )
{
	if ( ev->x()>=240 && ev->x()<=310 )
	{
		if ( ev->y()>=90 && ev->y()<=120 ) return 1;
		if ( ev->y()>=125 && ev->y()<=150 ) return 2;
		if ( ev->y()>=160 && ev->y()<=190 ) return 3;
		if ( ev->y()>=195 && ev->y()<=225 ) return 4;
	}
	return 0;
}

void KJezzball::mouseReleaseEvent( QMouseEvent *ev )
{
	m_button = validRect( ev );
	switch ( m_button )
	{
		case 1:
			newGame();
			break;
		case 2:
			pauseGame();
			repaint( 245, 125, 70, 30, FALSE );
			break;
		case 3:
			closeGame();
			close();
			break;
		case 4:
			showHelp();
			break;
	}
	QMainWindow::mouseReleaseEvent( ev );
}
