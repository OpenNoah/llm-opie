/**********************************************************************
** Copyright (C) 2000 Trolltech AS.  All rights reserved.
**
** This file is part of Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************//*
 * KAsteroids - Copyright (c) Martin R. Jones 1997
 *
 * Part of the KDE project
 */
//	--- toplevel.cpp ---

#include "toplevel.h"
#include "ledmeter.h"

#include <qpe/qpeapplication.h>
#include <qpe/resource.h>

#include <qlabel.h>
#include <qlayout.h>
#include <qlcdnumber.h>

// np1501
#include <qpushbutton.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include "helpwidget.h"

extern "C" {                        // librecorder
int InitPlayWAV(void);
#ifdef __mips__
int PlayWAVFile(const char *name);  // vendor bug: the second argument, loop, is missing, so it is any value
#else
int PlayWAVFile(const char *name, int loop);
#define PlayWAVFile(name) PlayWAVFile(name, 0)
#endif
int StopPlayWAV(void);
int DestroyPlayWAV(void);
int IsPlayWAVOnIdle(void);
}


#define SB_SCORE	1
#define SB_LEVEL	2
#define SB_SHIPS	3

struct SLevel
{
    int    nrocks;
    double rockSpeed;
};

#define MAX_LEVELS	16

SLevel levels[MAX_LEVELS] =
{
    { 1, 0.4 },
    { 1, 0.6 },
    { 2, 0.5 },
    { 2, 0.7 },
    { 2, 0.8 },
    { 3, 0.6 },
    { 3, 0.7 },
    { 3, 0.8 },
    { 4, 0.6 },
    { 4, 0.7 },
    { 4, 0.8 },
    { 5, 0.7 },
    { 5, 0.8 },
    { 5, 0.9 },
    { 5, 1.0 }
};

const char *soundEvents[] =
{
    "ShipDestroyed",
    "RockDestroyed",
    0
};

KAstTopLevel::KAstTopLevel( QWidget *parent, const char *_name, WFlags fl )
    : QMainWindow( parent, _name, WStyle_Customize )      // np1501: was fl
{
    setCaption( tr("Asteroids") );

    setFixedSize( 320, 240 );       // np1501

    QPEApplication::grabKeyboard();

    QWidget *border = new QWidget( this );
    border->setBackgroundColor( black );
    setCentralWidget( border );

    QVBoxLayout *borderLayout = new QVBoxLayout( border );

    QWidget *mainWin = new QWidget( border );
    borderLayout->addWidget( mainWin );     // np1501: was 2, AlignHCenter

    view = new KAsteroidsView( mainWin );
    connect( view, SIGNAL( shipKilled() ), SLOT( slotShipKilled() ) );
    connect( view, SIGNAL( rockHit(int) ), SLOT( slotRockHit(int) ) );
    connect( view, SIGNAL( rocksRemoved() ), SLOT( slotRocksRemoved() ) );
    connect( view, SIGNAL( updateVitals() ), SLOT( slotUpdateVitals() ) );

    QVBoxLayout *vb = new QVBoxLayout( mainWin );
    QHBoxLayout *hb = new QHBoxLayout;
    vb->addLayout( hb );

    QFont labelFont( "helvetica", 12 );
    QColorGroup grp( darkGreen, black, QColor( 128, 128, 128 ),
	    QColor( 64, 64, 64 ), black, darkGreen, black );
    QPalette pal( grp, grp, grp );

    mainWin->setPalette( pal );

    QLabel *label;
    label = new QLabel( tr("Score"), mainWin );
    label->setFont( labelFont );
    label->setPalette( pal );
//    label->setFixedWidth( label->sizeHint().width() );
    hb->addWidget( label );

    scoreLCD = new QLCDNumber( 5, mainWin );
    scoreLCD->setFrameStyle( QFrame::NoFrame );
    scoreLCD->setSegmentStyle( QLCDNumber::Flat );
    scoreLCD->setFixedHeight( 16 );
    scoreLCD->setPalette( pal );
    hb->addWidget( scoreLCD );
    hb->addStretch( 1 );

    label = new QLabel( tr("Level"), mainWin );
    label->setFont( labelFont );
    label->setPalette( pal );
//    label->setFixedWidth( label->sizeHint().width() );
    hb->addWidget( label );

    levelLCD = new QLCDNumber( 2, mainWin );
    levelLCD->setFrameStyle( QFrame::NoFrame );
    levelLCD->setSegmentStyle( QLCDNumber::Flat );
    levelLCD->setFixedHeight( 16 );
    levelLCD->setPalette( pal );
    hb->addWidget( levelLCD );
    hb->addStretch( 1 );

    label = new QLabel( tr("Ships"), mainWin );
    label->setFont( labelFont );
//    label->setFixedWidth( label->sizeHint().width() );
    label->setPalette( pal );
    hb->addWidget( label );

    shipsLCD = new QLCDNumber( 1, mainWin );
    shipsLCD->setFrameStyle( QFrame::NoFrame );
    shipsLCD->setSegmentStyle( QLCDNumber::Flat );
    shipsLCD->setFixedHeight( 16 );
    shipsLCD->setPalette( pal );
    hb->addWidget( shipsLCD );

    // np1501
    helpButton = new QPushButton( this );
    helpButton->resize( 16, 16 );
    helpButton->setBackgroundColor( black );
    helpButton->setPixmap( Resource::loadPixmap( "np1000/asteroids/help" ) );
    helpButton->setFocusPolicy( NoFocus );
    hb->addWidget( helpButton );
    connect( helpButton, SIGNAL( clicked() ), SLOT( showHelp() ) );

    vb->addWidget( view, 10 );

    shipsRemain = 3;
    showHiscores = FALSE;

    actions.insert( Qt::Key_Up, Thrust );
    actions.insert( Qt::Key_Left, RotateLeft );
    actions.insert( Qt::Key_Right, RotateRight );
    actions.insert( Qt::Key_Enter, Shoot );
    // np1501: other keys
    actions.insert( Qt::Key_F9, Continue );
    actions.insert( Qt::Key_Down, Brake );
    actions.insert( Qt::Key_P, Pause );
    actions.insert( Qt::Key_Escape, Quit );
    actions.insert( Qt::Key_F10, Shield );
//    actions.insert( Qt::Key_S, Shield );
//    actions.insert( Qt::Key_X, Brake );
//    actions.insert( Qt::Key_L, Launch );
    setFocusPolicy( StrongFocus );

    slotNewGame();

    // np1501
#ifndef __mips__
    soundReady = 1;      // vendor bug: not set if another program is playing; here the game is silent then
#endif
    soundFree = 1;
    if ( IsPlayWAVOnIdle() ) {
        soundReady = InitPlayWAV();
        soundFree = 0;
    }
    PlayMusic( "bgmusic.wav" );

    shotTimer = new QTimer( this );
    connect( shotTimer, SIGNAL( timeout() ), SLOT( slotReceiveSameKey() ) );
}

KAstTopLevel::~KAstTopLevel()
{
    DestroyPlayWAV();       // np1501
}

void KAstTopLevel::playSound( const char * )
{
}

void KAstTopLevel::keyPressEvent( QKeyEvent *event )
{
    if ( event->isAutoRepeat() || !actions.contains( event->key() ) )
    {
        event->ignore();
        return;
    }

    Action a = actions[ event->key() ];

    switch ( a )
    {
        case RotateLeft:
            view->rotateLeft( TRUE );
            break;

        case RotateRight:
            view->rotateRight( TRUE );
            break;

        case Thrust:
            view->thrust( TRUE );
            break;

        case Shoot:
        case Continue:              // np1501
            if ( !gameOver && !waitShip )
                procshoot();
            break;

        case Shield:
            view->setShield( TRUE );
            break;

        case Brake:
            view->brake( TRUE );
            break;

        default:
            event->ignore();
            return;
    }
    event->accept();
}

void KAstTopLevel::keyReleaseEvent( QKeyEvent *event )
{
    if ( event->isAutoRepeat() || !actions.contains( event->key() ) )
    {
        event->ignore();
        return;
    }

    Action a = actions[ event->key() ];

    switch ( a )
    {
        case RotateLeft:
            view->rotateLeft( FALSE );
            break;

        case RotateRight:
            view->rotateRight( FALSE );
            break;

        case Thrust:
            view->thrust( FALSE );
            break;

        case Shoot:
            if ( gameOver )         // np1501
                slotNewGame();
            else
                view->shoot( FALSE );
            break;

        case Brake:
            view->brake( FALSE );
            break;

        case Continue:              // np1501: was Launch
            if ( waitShip )
            {
                view->newShip();
                waitShip = FALSE;
                view->hideText();
            }
            else
                view->shoot( FALSE );
            break;

        case Quit:                  // np1501
            view->pause( TRUE );
            if ( QMessageBox::information( this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
                                           QMessageBox::Yes, QMessageBox::No ) == QMessageBox::Yes )
                close();
            else
                view->pause( FALSE );
            break;
/*
        case Pause:
            {
                view->pause( TRUE );
                QMessageBox::information( this,
                                          tr("KAsteroids is paused"),
                                          tr("Paused") );
                view->pause( FALSE );
            }
            break;
*/
        default:
            event->ignore();
            return;
    }

    event->accept();
}

void KAstTopLevel::showEvent( QShowEvent *e )
{
    QMainWindow::showEvent( e );
    view->pause( FALSE );
    setFocus();
}

void KAstTopLevel::hideEvent( QHideEvent *e )
{
    QMainWindow::hideEvent( e );
    view->pause( TRUE );
}

void KAstTopLevel::focusInEvent( QFocusEvent * )
{
    view->pause( FALSE );
    setFocus();
}

void KAstTopLevel::focusOutEvent( QFocusEvent * )
{
    view->pause( TRUE );
}

void KAstTopLevel::slotNewGame()
{
    shipsRemain = 3;
    score = 0;
    scoreLCD->display( 0 );
    level = 0;
    levelLCD->display( level+1 );
    shipsLCD->display( shipsRemain-1 );
    view->newGame();
    view->setRockSpeed( levels[0].rockSpeed );
    view->addRocks( levels[0].nrocks );
    view->newShip();
    waitShip = FALSE;
    view->hideText();
    isPaused = FALSE;
    shotWait = FALSE;               // np1501
    gameOver = FALSE;               // np1501
}

void KAstTopLevel::slotShipKilled()
{
    shipsRemain--;
    shipsLCD->display( shipsRemain-1 );

    PlayMusic( "explode.wav" );     // np1501

    if ( shipsRemain > 0 )
    {
        waitShip = TRUE;
        view->showText( tr( "Ship Destroyed.\nPress F9 key to continue."), yellow );
    }
    else
    {
        view->endGame();
	doStats();
    }
}

void KAstTopLevel::slotRockHit( int size )
{
    switch ( size )
    {
	case 0:
	    score += 10;
	     break;

	case 1:
	    score += 20;
	    break;

	default:
	    score += 40;
      }

    scoreLCD->display( score );
}

void KAstTopLevel::slotRocksRemoved()
{
    level++;

    if ( level >= MAX_LEVELS )
	level = MAX_LEVELS - 1;

    view->setRockSpeed( levels[level-1].rockSpeed );
    view->addRocks( levels[level-1].nrocks );

    levelLCD->display( level+1 );
}

void KAstTopLevel::doStats()
{
    QString r( "0.00" );
    if ( view->shots() )
	 r = QString::number( (double)view->hits() / view->shots() * 100.0,
			     'g', 2 );

    gameOver = TRUE;                // np1501
    view->showText( tr( "Game Over.\nPress Enter for a new game." ), yellow, FALSE );
}

void KAstTopLevel::slotUpdateVitals()
{
    // np1501: nothing, was the numbers in the bottom line
}

// np1501: from here to the end

void KAstTopLevel::showHelp()
{
    HelpWidget help( tr("helpinfo") );
    help.setCaption( tr("help") );
    help.exec( FALSE );
}

// One shot every 0.6 seconds
void KAstTopLevel::procshoot()
{
    if ( shotWait )
        return;
    shotTimer->stop();
    shotTimer->start( 600, FALSE );
    view->shoot( TRUE );
    if ( !waitShip && !gameOver )
        PlayMusic( "shoot.wav" );
    shotWait = TRUE;
}

void KAstTopLevel::PlayMusic(QString file)
{
    if (soundReady)
        return;
    if (!IsPlayWAVOnIdle() || !soundFree)
        StopMusic();
    char name[256];
    memset(name, 0, 256);
    memset(name, 0, 256);
    QString path;
    path = getenv("OPIEDIR");
    path += "/data/minigame/asteroids/";
    QString full = path + file;
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(full));
    PlayWAVFile(name);
}

void KAstTopLevel::StopMusic()
{
    if (!IsPlayWAVOnIdle())
        StopPlayWAV();
}
