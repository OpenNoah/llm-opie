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

#include "interface.h"

#include <qpe/resource.h>

#include <qtoolbar.h>
#include <qtoolbutton.h>

// np1501: sound
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include "madplayer.h"
extern "C" int playmp3(const char *);
#include <qpe/noahrootfs.h>        // NOAH_PATH_C: host builds
#include "madplayerinit.h"

SnakeGame::SnakeGame(QWidget* parent, const char* name, WFlags f) :
    QMainWindow(parent,name,WStyle_Customize | WStyle_NoBorder),    // np1501: f
    canvas(320, 240)                               // np1501: 232, 258
{
    // np1501: a full screen without title bar, was setCaption( tr("Snake") );
    setFixedSize(320, 240);
    QPixmap bgimg = Resource::loadPixmap("np1000/snake/bgimg");
    setBackgroundPixmap(bgimg);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff );
    QPixmap bg = Resource::loadPixmap("np1000/snake/grass");
    canvas.setBackgroundPixmap(bg);
    canvas.setUpdatePeriod(100);
    snake = 0;

    cv = new QCanvasView(&canvas, this);

    pauseTimer = new QTimer(this);
    connect(pauseTimer, SIGNAL(timeout()), this, SLOT(wait()) );

    setToolBarsMovable( FALSE );

    QToolBar* toolbar = new QToolBar( this);
    toolbar->setHorizontalStretchable( TRUE );

    // np1501: no icon and no button "New Game" here
    scorelabel = new QLabel(toolbar);
    showScore(0);
    // np1501: no setBackgroundMode( PaletteButton )
    scorelabel->setAlignment( AlignRight | AlignVCenter | ExpandTabs );
    toolbar->setStretchableWidget( scorelabel );

    setFocusPolicy(StrongFocus);

    setCentralWidget(cv);

    QTimer::singleShot( 16, this, SLOT(welcomescreen()) );
    gamestopped = true;
    waitover = true;

    // np1501
#ifndef __mips__
    soundReady = 0;      // vendor bug: not set if another program is playing; here the game is silent then
#endif
    soundFree = 1;
    if (IsMp3OnIdle()) {
        soundReady = InitMp3();
        soundFree = 0;
    }
}

SnakeGame::~SnakeGame()
{
   DestroyMp3();    // np1501
   delete snake;
}

void SnakeGame::resizeEvent(QResizeEvent *)
{
    QSize s = centralWidget()->size();
    int fw = style().defaultFrameWidth();
    canvas.resize( s.width() - fw - 2, s.height() - fw - 2);
}

void SnakeGame::welcomescreen()
{
   QCanvasText* title = new QCanvasText(tr("SNAKE!"), &canvas);
   title->setColor(yellow);
   title->setFont( QFont("noah", 16, QFont::Bold) );
   int w = title->boundingRect().width();
   title->move(canvas.width()/2 -w/2, canvas.height()/2-100);
   title->show();
   QCanvasPixmapArray* titlearray = new QCanvasPixmapArray(Resource::findPixmap("np1000/snake/title"));
   QCanvasSprite* titlepic = new QCanvasSprite(titlearray, &canvas);
   titlepic->move(canvas.width()/2 - 33, canvas.height()/2-85);
   titlepic->show();
   QCanvasText* instr = new QCanvasText(tr("Use the arrow keys to guide the\n"
				  "snake to eat the mouse. You must not\n"
			          "crash into the walls, edges or its tail."),
					&canvas);
   w = instr->boundingRect().width();
   instr->move(canvas.width()/2-w/2, canvas.height()/2-20);
   instr->setColor(white);
   instr->show();
   QCanvasText* cont = new QCanvasText(tr("Press Enter to start"), &canvas);
   w = cont->boundingRect().width();
   cont->move(canvas.width()/2-w/2, canvas.height()-20);
   cont->setColor(yellow);
   cont->show();

}

void SnakeGame::newGame()
{
    clear();
    snake = new Snake(&canvas);
    connect(snake, SIGNAL(dead()), this, SLOT(gameOver()) );
    connect(snake, SIGNAL(targethit()), this, SLOT(levelUp()) );
    connect(snake, SIGNAL(scorechanged()), this, SLOT(scoreInc()) );
    connect(this, SIGNAL(moveFaster()), snake, SLOT(increaseSpeed()) );
    last = 0;
    targetamount = 1;
    notargets = 1;
    level = 1;
    stage = 1;
    showScore(0);
    gamestopped = false;
    waitover = true;
    int y = canvas.height()-60;    // np1501: was 50
    (void)new Obstacle(&canvas, 52);
    (void)new Obstacle(&canvas, y);
    createTargets();
}


void SnakeGame::showScore(int score)
{
    if (score)      // np1501
        PlayMusic("eat.mp3");
    scorelabel->setText(tr("Score :    %1").arg(score) );
}


void SnakeGame::scoreInc()
{
   showScore( snake->getScore() );
}

void SnakeGame::levelUp()
{
   notargets--;
   if (notargets == 0) {
        stage++;
       if (stage == 3) {
          level++;
          emit moveFaster();
          targetamount++;
          stage = 0;
       }
       createTargets();
   }
}

void SnakeGame::createTargets()
{
   for (int i = 0; i < targetamount; i++)
       (void)new Target(&canvas);
   notargets = targetamount;
}

void SnakeGame::clear()
{
   delete snake;
   snake = 0;
   QCanvasItemList l = canvas.allItems();
   for (QCanvasItemList::Iterator it=l.begin(); it!=l.end(); ++it) {
        delete *it;
   }
}

void SnakeGame::gameOver()
{
   PlayMusic("die.mp3");    // np1501
   int score = snake->getScore();
   QString scoreoutput="";
   scoreoutput.setNum(score);
   QCanvasText* gameover = new QCanvasText(tr("GAME OVER!\n Your Score: %1").arg( scoreoutput), &canvas);

   gameover->setZ(100);
   gameover->setColor(yellow);
   gameover->setFont( QFont("noah", 16, QFont::Bold) );
   int w = gameover->boundingRect().width();
   gameover->move(canvas.width()/2 -w/2, canvas.height()/2 -50);
   gameover->show();
   gamestopped = true;
   waitover = false;
   pauseTimer->start(1500);
}

void SnakeGame::wait()
{
   waitover = true;
   pauseTimer->stop();
   QCanvasText* cont = new QCanvasText(tr("Press Enter to begin a new game."),
                                       &canvas);
   cont->setZ(100);
   cont->setColor(white);
   int w = cont->boundingRect().width();
   cont->move(canvas.width()/2 -w/2, canvas.height()/2);
   cont->show();
}

void SnakeGame::keyPressEvent(QKeyEvent* event)
{
   // np1501: Escape asks whether to leave; a game begins with Enter only (was any key)
   if (event->key() == Key_Escape) {
       if (!gamestopped)
           snake->pause();
       int answer = QMessageBox::information(this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
                                             QMessageBox::Yes, QMessageBox::No);
       if (answer == QMessageBox::Yes)
           close();
       else if (!gamestopped)
           snake->restart();
   }
   if (gamestopped) {
        if (waitover) {
           if (event->key() == Key_Enter)
               newGame();
        }
        else
           return;
   }
   else {
       int newkey = event->key();
       snake->go(newkey);
   }
}

// np1501: from here to the end

void SnakeGame::PlayMusic(QString file)
{
   if (!soundReady)
       return;
   if (!IsMp3OnIdle() || !soundFree)
       StopMusic();
   char name[256];
   memset(name, 0, 256);
   memset(name, 0, 256);
   QString path;
   path = getenv("OPIEDIR");
   path += "/data/minigame/snake/";
   QString full = path + file;
   strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(full));
   playmp3(NOAH_PATH_C(name));
}

void SnakeGame::StopMusic()
{
   if (!IsMp3OnIdle())
       StopMp3();
}

void SnakeGame::focusInEvent(QFocusEvent* event)
{
   if (!gamestopped)
       snake->restart();
   QMainWindow::focusInEvent(event);
}

void SnakeGame::focusOutEvent(QFocusEvent* event)
{
   if (!gamestopped)
       snake->pause();
   QMainWindow::focusOutEvent(event);
}
