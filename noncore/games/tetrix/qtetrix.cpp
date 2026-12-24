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
**********************************************************************/


#include "qtetrix.h"

#include <qpe/resource.h>

#include <qlabel.h>
#include <qdatetime.h>
#include <qlayout.h>
#include <qtimer.h>

#include "ohighscoredlg.h"

// np1501
#include <qpe/qpeapplication.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include "madplayer.h"
#include "madplayerinit.h"
extern "C" int playmp3(const char *);
#include <qpe/noahrootfs.h>        // NOAH_PATH_C: host builds


void drawTetrixButton( QPainter *p, int x, int y, int w, int h,
		       const QColor *color )
{
    QColor fc;
    if ( color ) {
        QPointArray a;
	a.setPoints( 3,  x,y+h-1, x,y, x+w-1,y );
	p->setPen( color->light() );
	p->drawPolyline( a );
	a.setPoints( 3, x+1,y+h-1, x+w-1,y+h-1, x+w-1,y+1 );
	p->setPen( color->dark() );
	p->drawPolyline( a );
	x++;
	y++;
	w -= 2;
	h -= 2;
	fc = *color;
	p->fillRect( x, y, w, h, fc );
    }
    else {
	fc = p->backgroundColor();
	p->fillRect( x, y, w, h, fc );
    }
}


ShowNextPiece::ShowNextPiece( QWidget *parent, const char *name )
    : QFrame( parent, name )
{
    setFrameStyle( NoFrame );       // np1501: was Panel | Sunken
    xOffset = -1;     // -1 until first resizeEvent.
}

void ShowNextPiece::resizeEvent( QResizeEvent *e )
{
    QSize sz = e->size();
    blockWidth  = (sz.width()  - 3)/5 + 2;      // np1501: + 2
    blockHeight = (sz.height() - 3)/6 + 2;      // np1501: + 2
    xOffset     = (sz.width()  - 3)/5;
    yOffset     = (sz.height() - 3)/6;
}


void ShowNextPiece::paintEvent( QPaintEvent * )
{
    QPainter p( this );
    drawFrame( &p );
    p.end();			// explicit end() so any slots can paint too
    emit update();
}


void ShowNextPiece::drawNextSquare(int x, int y,QColor *color)
{
    if (xOffset == -1)		// Before first resizeEvent?
        return;

    QPainter paint;
    paint.begin(this);
    drawTetrixButton( &paint, xOffset+x*blockWidth, yOffset+y*blockHeight,
		      blockWidth, blockHeight, color );
    paint.end();
}


QTetrix::QTetrix( QWidget *parent, const char *name, WFlags f )
    : QMainWindow( parent, name, WStyle_Customize | WStyle_NoBorder ),      // np1501: f
      showScore( 0 ), showLevel( 0 ), showLines( 0 )
{
    // np1501: the whole screen with a picture behind everything; fixed places, no labels, no button
    setFixedSize( 320, 240 );
    QImage bgimg = Resource::loadImage( "np1000/tetrix/bgimg" );
    QPixmap bg;
    bg.convertFromImage( bgimg.smoothScale( width(), height() ) );
    setBackgroundPixmap( bg );

    QTime t = QTime::currentTime();
    TetrixPiece::setRandomSeed( (((double)t.hour())+t.minute()+t.second())/
                                 (24+60+60) );

    showNext    = new ShowNextPiece( this );
    showNext->setBackgroundColor(QColor(0,0,0));
    showNext->setGeometry( 215, 35, 50, 50 );

    board = new QTetrixBoard( this );
    board->setBackgroundColor(QColor(0,0,0));
    board->setGeometry( 10, 10, 160, 220 );

    connect( board, SIGNAL(gameOverSignal()), SLOT(gameOver()) );
    connect( board, SIGNAL(drawNextSquareSignal(int,int,QColor*)), this,
	     SLOT(setNext(int,int,QColor*)) );
    connect( showNext, SIGNAL(update()), board, SLOT(updateNext()) );
    connect( board, SIGNAL(updateScoreSignal(int)), SLOT(setScore(int)) );
    connect( board, SIGNAL(updateLevelSignal(int)), SLOT(setLevel(int)) );
    connect( board, SIGNAL(updateRemovedSignal(int)), SLOT(setLines(int)) );

    board->revealNextPiece(TRUE);
    board->setFocusPolicy( StrongFocus );
    
    QTimer::singleShot( -1, this, SLOT(setup()) );

    // np1501
#ifndef __mips__
    soundReady = 0;      // vendor bug: not set if another program is playing; here the game is silent then
#endif
    soundFree = 1;
    if ( IsMp3OnIdle() ) {
        soundReady = InitMp3();
        soundFree = 0;
    }
}

void QTetrix::setup()
{
    resizeEvent( 0x0 );
}

void QTetrix::gameOver()
{
	OHighscore *hs = new OHighscore( showScore, showLevel );
	if ( hs->isNewhighscore ) {
		// np1501: a dialog of its own
		QString name = QString::null;
		GetNameDialog *dlg = new GetNameDialog( this, 0, true );
		if ( dlg->exec( FALSE ) == QDialog::Accepted )
			name = dlg->getname();
		hs->insertData( name, showScore, showLevel );
	}
	OHighscoreDialog hscdlg( hs, this, "OHighscoreDialog", true );
	hscdlg.exec();
}

void QTetrix::quit()
{
    close();
}

void QTetrix::setNext( int x, int y, QColor *color )
{
    resizeEvent( 0x0 );
    showNext->drawNextSquare( x, y, color );
}
    
void QTetrix::resizeEvent( QResizeEvent * )
{
    // Set size of board
    int widthFactor = board->QFrame::width() / board->boardWidth();
    if ( widthFactor < 1 )
        widthFactor = 1;
    int heightFactor = board->QFrame::height() / board->boardHeight();
    if ( heightFactor < 1 )
        heightFactor = 1;
    widthFactor > heightFactor ? board->resize( heightFactor * board->boardWidth() + 2,
                                                heightFactor * board->boardHeight() + 2 )
                               : board->resize( widthFactor * board->boardWidth() + 2,
                                                widthFactor * board->boardHeight() + 2 );
    
    // Set size of preview widget
    widthFactor = showNext->width() / 5;
    if ( widthFactor < 1 )
        widthFactor = 1;
    heightFactor = showNext->height() / 6;
    if ( heightFactor < 1 )
        heightFactor = 1;
    widthFactor > heightFactor ? showNext->resize( heightFactor * 5 + 2, heightFactor * 6 + 2 )
                               : showNext->resize( widthFactor * 5 + 2, widthFactor * 6 + 2 );
}

// np1501: from here to the end

void QTetrix::setScore( int score )
{
    showScore = score;
    repaint( 200, 120, 120, 80, FALSE );
}

void QTetrix::setLevel( int level )
{
    showLevel = level;
    repaint( 200, 120, 120, 80, FALSE );
}

void QTetrix::setLines( int lines )
{
    if ( lines != 0 )
        PlayMusic( "remove.mp3" );
    showLines = lines;
    repaint( 200, 120, 120, 80, FALSE );
}

void QTetrix::paintEvent( QPaintEvent *e )
{
    QImage frameImage = Resource::loadImage( "np1000/tetrix/frame" );
    QPixmap frame;
    frame.convertFromImage( frameImage.smoothScale( width(), height() ) );
    QImage startImage = Resource::loadImage( "np1000/tetrix/start" );
    QPixmap start;
    start.convertFromImage( startImage );

    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix, this );
    p.translate( -r.x(), -r.y() );
    p.drawPixmap( 0, 0, QPixmap( frame ) );
    p.drawPixmap( 205, 200, QPixmap( start ) );
    p.setPen( white );
    p.drawText( 200, 30, tr("Next Piece") );
    p.drawText( 200, 160, tr("Level") );
    p.drawText( 280, 160, tr("%1").arg( showLevel ) );
    p.drawText( 200, 180, tr("Removed") );
    p.drawText( 280, 180, tr("%1").arg( showLines ) );
    p.drawText( 220, 125, tr("Score") );
    p.setPen( yellow );
    p.drawText( 235, 140, tr("%1").arg( showScore ) );
    p.end();
    bitBlt( this, r.topLeft(), &pix );
}

// The button "start"
int QTetrix::validRect( QMouseEvent *e )
{
    if ( e->x() >= 205 && e->x() <= 285 && e->y() >= 200 && e->y() <= 235 )
        return 1;
    return 0;
}

void QTetrix::mouseReleaseEvent( QMouseEvent *e )
{
    unsigned char button = validRect( e );
    if ( button == 1 )
        board->startGame();
    QMainWindow::mouseReleaseEvent( e );
}

bool QTetrix::event( QEvent *e )
{
    if ( e->type() == QEvent::Accel ) {
        int key = ((QKeyEvent *)e)->key();
        if ( key == Key_Escape ) {
            if ( QMessageBox::information( this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
                                           QMessageBox::Yes, QMessageBox::No ) == QMessageBox::Yes )
                quit();
        }
    }
    return QMainWindow::event( e );
}

void QTetrix::PlayMusic( QString file )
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
    path += "/data/minigame/tetrix/";
    QString full = path + file;
    strcpy( name, QTextCodec::codecForName("gbk")->fromUnicode( full ) );
    playmp3( NOAH_PATH_C(name) );
}

void QTetrix::StopMusic()
{
    if ( !IsMp3OnIdle() )
        StopMp3();
}
