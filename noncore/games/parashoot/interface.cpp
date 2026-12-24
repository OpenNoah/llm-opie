/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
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
#include "man.h"

#include <qtopia/qpeapplication.h>
#include <qtopia/resource.h>

#include <qtoolbar.h>
#include <qtoolbutton.h>

// np1501
#include <qmessagebox.h>
#include <qpushbutton.h>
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

ParaShoot::ParaShoot(QWidget* parent, const char* name, WFlags f) :
    QMainWindow(parent,name,WStyle_Customize | WStyle_NoBorder),    // np1501: f
    canvas( 320, 240 ),             // np1501: 232, 258
    cannon(NULL),
    base(NULL),
    gamestopped( true ),
    waitover( false ),
    fanfare("level_up"),
    score(0)
{
    setFixedSize(320, 240);         // np1501
    QPEApplication::grabKeyboard();
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff );

    updatespeed = 80;
    canvas.setAdvancePeriod(80);

    pb = new QCanvasView(&canvas, this);
    pb->setFocus();

    // np1501: no tool bar, so no button "New Game"; the score and a button for the help
    setCaption( tr("ParaShoot") );

    levelscore = new QLabel(this);
    levelscore->resize(300, 26);
    levelscore->setBackgroundColor(QColor(204, 204, 204));
    levelscore->setAlignment( AlignHCenter | AlignVCenter | ExpandTabs );
    showScore(0,0);

    helpbutton = new QPushButton(this);
    helpbutton->resize(20, 26);
    helpbutton->setGeometry(300, 0, 20, 26);
    helpbutton->setBackgroundColor(QColor(204, 204, 204));
    helpbutton->setPixmap(Resource::loadPixmap("np1000/parashoot/help"));
    helpbutton->setFocusPolicy(NoFocus);
    connect(helpbutton, SIGNAL(clicked()), this, SLOT(showHelp()));

    setCentralWidget(pb);

    autoDropTimer = new QTimer(this);
    connect (autoDropTimer, SIGNAL(timeout()), this, SLOT(play()) );

    pauseTimer = new QTimer(this);
    connect(pauseTimer, SIGNAL(timeout()), this, SLOT(wait()) );

    setFocusPolicy(StrongFocus);

    // np1501
    QCanvasText* title = new QCanvasText(tr("press enter to begin game"), &canvas);
    title->setColor(red);
    title->setFont( QFont("noah", 16, QFont::Bold) );
    title->move((canvas.width() - title->boundingRect().width()) / 2,
	(canvas.height() - title->boundingRect().height()) / 2);
    title->setZ(500);
    title->show();

#ifndef __mips__
    lastcannonkey = 0;
    soundReady = 1;      // vendor bug: not set if another program is playing; here the game is silent then
#endif
    soundFree = 1;
    if (IsPlayWAVOnIdle()) {
        soundReady = InitPlayWAV();
        soundFree = 0;
    }
    PlayMusic("bgmusic.wav");
}

// np1501
ParaShoot::~ParaShoot()
{
    DestroyPlayWAV();
}


void ParaShoot::resizeEvent(QResizeEvent *)
{
    QSize s = centralWidget()->size();
    int fw = style().defaultFrameWidth();
    canvas.resize( s.width() - fw - 2, s.height() - fw - 2);

    QImage bgimage = Resource::loadImage("np1000/parashoot/sky");
    QPixmap bgpixmap;

    bgpixmap.convertFromImage(bgimage.smoothScale(canvas.width(),
	canvas.height()), QPixmap::Auto);
    canvas.setBackgroundPixmap(bgpixmap);

    if (base) {
	base->reposition();
    }

    if (cannon) {
	cannon->reposition();
    }
}

void ParaShoot::focusOutEvent (QFocusEvent *)
{
    if (!gamestopped)
	canvas.setAdvancePeriod(-1);
}

void ParaShoot::focusInEvent (QFocusEvent *)
{
    if (!gamestopped)
	canvas.setAdvancePeriod(updatespeed);
}

void ParaShoot::showScore( int score, int level )
{
    levelscore->setText(tr("     Level: %1       Score: %2   ").arg(score).arg(level) );
}


void ParaShoot::newGame()
{
    clear();
    if (pauseTimer->isActive())
	pauseTimer->stop();
    clear();
    Man::setManCount(0);
    score = 0;
    Bullet::setShotCount(0);
    Bullet::setNobullets(0);
    nomen = 2;
    Bullet::setLimit(nomen);
    level = 0;
    updatespeed = 80;
    showScore(0,0);
    gamestopped = false;
    Helicopter::deleteAll();
    waitover = true;
    base = new Base(&canvas);
    cannon = new Cannon(&canvas);
    connect( cannon, SIGNAL(score(int)), this, SLOT(increaseScore(int)));
    autoDropTimer->start(100);
}


void ParaShoot::clear()
{
   autoDropTimer->stop();
//   QCanvasItem* item;
   QCanvasItemList l = canvas.allItems();
   for (QCanvasItemList::Iterator it=l.begin(); it!=l.end(); ++it) {
        delete *it;
   }
}

void ParaShoot::gameOver()
{
    QCanvasItem* item;
    QCanvasItemList l = canvas.allItems();
    for (QCanvasItemList::Iterator it=l.begin(); it!=l.end(); ++it) {
         item = *it;
         if ((item->rtti()==1500) || (item->rtti()==1600) || item->rtti()==1900)
         item->setAnimated(false);
    }
    autoDropTimer->stop();
    Helicopter::silenceAll();

    int shots = Bullet::getShotCount();

    int shotsFired = cannon->shotsFired();
    if ( shotsFired == 0 )
	shotsFired = 1;
    QCanvasText* gameover = new QCanvasText(
		     tr( "       GAME OVER!\n"
			 "       Your Score:  %1\n"
			 " Parachuters Killed: %2\n"
			 "        Accuracy: %3% \n"
			 "press [enter key] continue" /* np1501: this line */ ).arg(score).arg(shots).arg(shots * 100 / shotsFired ),
		                     &canvas);
    gameover->setColor(red);
    gameover->setFont( QFont("noah", 16, QFont::Bold) );
    gameover->move((canvas.width() - gameover->boundingRect().width()) / 2,
	(canvas.height() - gameover->boundingRect().height()) / 2);
    gameover->setZ(500);
    gameover->show();
    gamestopped = true;
    waitover = false;
    pauseTimer->start(3000);
}

void ParaShoot::wait()
{
   waitover = true;
   pauseTimer->stop();
}

void ParaShoot::play()
{
     if (Man::getManCount() < nomen ) {
          new Man(&canvas);
     }
     if (Base::baseDestroyed()) {
          PlayMusic("houseexplode.wav");      // np1501
          gameOver();
          return;
     }
}

void ParaShoot::increaseScore(int x)
{
    PlayMusic("hit.wav");       // np1501
    score += x;
    if ( score / 150 != (score-x) / 150 )
       levelUp();
    showScore(level,score);
}

// np1501: without fanfare.play()
void ParaShoot::levelUp()
{
    level++;
    int stage = level % 3;
    switch(stage) {
      case 0:
	nomen++;
	Bullet::setLimit(nomen);
	break;
      case 1:
	new Helicopter(&canvas);
	break;
      case 2:
	moveFaster();
	break;
      default: return;
    }
}

void ParaShoot::moveFaster()
{
   if (updatespeed > 50)
       updatespeed = updatespeed-5;
   else
       updatespeed = updatespeed-3;
   canvas.setAdvancePeriod(updatespeed);
}

// np1501: only Enter and F9 shoot (were Up, F1, F9 and Space); a game begins in event()
void ParaShoot::keyPressEvent(QKeyEvent* event)
{
    if (gamestopped)
	return;
    switch(event->key()) {
	  case Key_Enter:
	  case Key_F9:
              if ( cannon )
                  procshoot();
	    break;
        case Key_Left:{
              if (cannon )
                  cannon->pointCannon(Cannon::Left);
	    lastcannonkey=Key_Left;
	    break;
        }
        case Key_Right:{
              if ( cannon )
                  cannon->pointCannon(Cannon::Right);
	    lastcannonkey=Key_Right;
	    break;
        }
	  default:
	    return;
    }
}

void ParaShoot::keyReleaseEvent(QKeyEvent* event)
{
    if ( cannon && lastcannonkey == event->key() )
	cannon->pointCannon(Cannon::NoDir);
}

// np1501: from here to the end

extern int limit, nobullets;        // bullet.cpp

void ParaShoot::procshoot()
{
    if (nobullets < limit) {
        cannon->shoot();
        PlayMusic("shoot.wav");
    }
}

bool ParaShoot::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        int key = ((QKeyEvent *)e)->key();
        if (key == Key_Escape) {
            if (QMessageBox::information(this, tr("Tips"), tr("<qt>Do you want to leave game?</qt>"),
                                         QMessageBox::Yes, QMessageBox::No) == QMessageBox::Yes)
                close();
        } else if (key == Key_Enter) {
            if (gamestopped) {
                if (IsPlayWAVOnIdle() && soundFree)
                    ;
                else
                    StopMusic();
                newGame();
            }
        }
    }
    return QMainWindow::event(e);
}

void ParaShoot::closeEvent(QCloseEvent *e)
{
    QMainWindow::closeEvent(e);
}

void ParaShoot::showHelp()
{
    HelpWidget help(tr("helpinfo"));
    help.setCaption(tr("help"));
    help.exec(FALSE);
}

void ParaShoot::PlayMusic(const QString file)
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
    path += "/data/minigame/sanbeng/";
    QString full = path + file;
    strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(full));
    PlayWAVFile(name);
}

void ParaShoot::StopMusic()
{
    if (!IsPlayWAVOnIdle())
        StopPlayWAV();
}
