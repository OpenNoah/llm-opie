/*
 * Copyright (C) 2000 Stefan Schimanski <1Stein@gmx.de>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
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

#ifndef KJEZZBALL_H_INCLUDED
#define KJEZZBALL_H_INCLUDED

#include <qmainwindow.h>
#include <qmenubar.h>
#include <qlabel.h>
#include <qpixmap.h>

class JezzGame;
class QLCDNumber;
class QTimer;

class KJezzball : public QMainWindow
{
   Q_OBJECT

public:
   static QString appName() { return QString::fromLatin1("bounce"); }
   KJezzball(QWidget *, const char*, WFlags );
   ~KJezzball();

public slots:
   void newGame();
   void pauseGame(); 
   void closeGame();
   // np1501: no about()
   void loopMusic();

protected slots:
   void died();
   void newPercent( int percent ); 
   void second();
   void switchLevel();
   void gameOverNow();
   void showHelp();         // np1501
      		
protected:
   void createLevel( int level );
   void startLevel();
   void stopLevel();
   void nextLevel();
   void gameOver();
   void initXMLUI();

   void focusOutEvent( QFocusEvent * );
   void focusInEvent ( QFocusEvent * );
	void keyPressEvent( QKeyEvent *ev );

   // np1501
   bool event( QEvent * );
   void paintEvent( QPaintEvent * );
   void mouseReleaseEvent( QMouseEvent * );
   void PlayMusic( QString );
   void StopMusic();
   unsigned short validRect( QMouseEvent * );

   JezzGame *m_gameWidget;
   QWidget *m_view;
   // np1501: no QGridLayout *m_layout
   QLCDNumber *m_levelLCD;
   QLCDNumber *m_lifesLCD;
   QLCDNumber *m_scoreLCD;
   QLCDNumber *m_percentLCD;
   QLCDNumber *m_timeLCD;

   QTimer *m_timer;
   QTimer *m_nextLevelTimer;
   QTimer *m_gameOverTimer;

   enum { Idle, Running, Paused, Suspend } m_state;

   struct
   {
       int lifes;
       int time;
       int score;
       int percent;         // np1501
   } m_level;

   struct
   {
       int level;
       int score;
   } m_game;
private:
   // np1501: no menu and no labels, paintEvent() draws everything
   unsigned short m_button;     // the button last touched: 0 (none) to 4
   QPixmap m_startPix, m_pausePix, m_endPix, m_continuePix, m_helpPix;
   QTimer *m_loopTimer;         // plays the music again
   int soundReady;              // result of InitMp3()
   int soundFree;               // nobody else played when the game took the sound
};

#endif
