/***************************************************************************
   begin                    : January 2003
   copyright                : ( C ) 2003 by Carsten Niehaus
   email                    : cniehaus@handhelds.org
 **************************************************************************/

/***************************************************************************
 *                                                                         *
 * This program is free software; you can redistribute it and/or modify    *
 * it under the terms of the GNU General Public License as published by    *
 * the Free Software Foundation; either version 2 of the License, or       *
 * ( at your option ) any later version.                                   *
 *                                                                         *
 **************************************************************************/

#include <qdialog.h>
#include <qlayout.h>
#include <qpe/qpeapplication.h>
#include <qpe/config.h>

#include <qstring.h>
#include <qlist.h>
#include <qhbox.h>
#include <qvbox.h>
#include <qlabel.h>
#include <qlistview.h>
#include <qlineedit.h>

#include "ohighscoredlg.h"

// np1501
#include <qpe/resource.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qimage.h>

OHighscore::OHighscore( int score , int playerLevel ) : playerData()
{
	pLevel = playerLevel;
	getList();
	checkIfItIsANewhighscore( score );
	playerData.setAutoDelete( TRUE );
}

OHighscore::~OHighscore()
{
}

void OHighscore::getList()
{
	Config cfg ( "tetrix" );
	cfg.setGroup( QString::number( 1 ) );
	lowest = cfg.readNumEntry( "Points" );
	playerData.clear();

	int rest = 1;	//for the filling up later

	for ( int i = 1 ; i < 7 ;	/* np1501: six, was 11 */ i++ )
	{
		if ( cfg.hasGroup( QString::number( i ) ) )
		{
			cfg.setGroup( QString::number( i ) );
			int temp = cfg.readNumEntry( "Points" );

			t_playerData *pPlayerData = new t_playerData;
			pPlayerData->sName = "" != cfg.readEntry( "Name" ) ? cfg.readEntry( "Name" ) : tr( "empty" );	// np1501: tr()
			pPlayerData->points = temp;
			pPlayerData->level = cfg.readNumEntry( "Level" );

			playerData.append( pPlayerData );

			if ( (temp < lowest) ) lowest = temp;
			rest++;
		}
	}

	//now I fill up the rest of the list
	if ( rest < 7 ) //only go in this loop if there are less than
					 //10 highscoreentries
	{
		lowest = 0;
		for ( ; rest < 7 ; rest++ )
		{
			t_playerData *pPlayerData = new t_playerData;
			pPlayerData->sName = tr( "empty");
			pPlayerData->points = 0;
			pPlayerData->level = 0;

			playerData.append( pPlayerData );
		}
	}

}

void OHighscore::checkIfItIsANewhighscore( int points)
{
	if ( points > lowest )
		isNewhighscore = true; 
	else 
		isNewhighscore = false;
}

void OHighscore::insertData( QString name , int punkte , int playerLevel )
{
	Config cfg ( "tetrix" );
	t_playerData * Run;
	int index = 0;
	int entryNumber = 1;

        for ( Run=playerData.first(); 
              Run != 0; 
              index ++, Run=playerData.next() ) {

		if ( punkte > Run->points )
		{
			t_playerData* temp = new t_playerData;
			temp->sName = "" != name ? name : tr( "empty" );	// np1501: tr()
			temp->points = punkte;
			temp->level = playerLevel;

			playerData.insert( index, temp );
			
			//now we have to delete the last entry
			playerData.remove( playerData.count() );
			
		/////////////////////////////////////////
		//this block just rewrites the highscore
                        for ( t_playerData * Run2=playerData.first(); 
                              Run2 != 0; 
                              Run2=playerData.next() ) {
				cfg.setGroup( QString::number( entryNumber ) );
				cfg.writeEntry( "Name" , Run2->sName );
				cfg.writeEntry( "Points" , Run2->points );
				cfg.writeEntry( "Level" , Run2->level );
				entryNumber++;	
			}
		////////////////////////////////////////	

			return;
		}
	} 
}

// np1501: from here to the end; was an own dialog and a list view

QString OHighscore::getName()
{
	QString name;
	nameDialog = new GetNameDialog( 0, 0, true );
	if ( nameDialog->exec( FALSE ) == QDialog::Accepted )
		name = nameDialog->getname();
	return name;
}

GetNameDialog::GetNameDialog( QWidget *parent, const char *name, bool modal ) : NMQDialog( parent, name, modal )
{
	setCaption( tr( "Enter your name" ) );
	setFixedSize( 150, 80 );
	clearWFlags( WStyle_ContextHelp );
	edit = new QLineEdit( this );
	edit->resize( 130, 20 );
	edit->setGeometry( 10, 5, 130, 20 );
	edit->setMaxLength( 4 );
	edit->setDefInputMethods( 14360, 8 );
	ok = new QPushButton( tr( "OK" ), this );
	ok->resize( 60, 25 );
	ok->setGeometry( 45, 40, 60, 25 );
	connect( ok, SIGNAL(clicked()), this, SLOT(accept()) );
}

GetNameDialog::~GetNameDialog()
{
}

QString GetNameDialog::getname()
{
	QString name;
	name = edit->text();
	if ( !name.isEmpty() )
		return name;
	return QString::null;
}

OHighscoreDialog::OHighscoreDialog(OHighscore *highscore, QWidget *parent, const char *name, bool modal)
	: QDialog(parent, name, modal, WStyle_Customize | WStyle_NoBorder)
{
	hs_ = highscore;
	setFixedSize( 320, 240 );
	QImage bgimg = Resource::loadImage( "np1000/tetrix/bgimg" );
	QPixmap bg;
	bg.convertFromImage( bgimg.smoothScale( width(), height() ) );
	setBackgroundPixmap( bg );
	QPEApplication::showDialog( this );
}

// The first six
void OHighscoreDialog::paintEvent( QPaintEvent *e )
{
	QImage backImage = Resource::loadImage( "np1000/tetrix/goback" );
	QPixmap back;
	back.convertFromImage( backImage );

	QRect r = e->rect();
	QPixmap pix( r.size() );
	pix.fill( this, r.topLeft() );
	QPainter p( &pix, this );
	p.translate( -r.x(), -r.y() );
	p.drawPixmap( 120, 200, QPixmap( back ) );
	p.setPen( white );
	p.drawText( 125, 25, tr( "Hight Score" ) );
	p.drawText( 20, 45, tr( "NO." ) );
	p.drawText( 80, 45, tr( "Name" ) );
	p.drawText( 160, 45, tr( "Points" ) );
	p.drawText( 240, 45, tr( "Level" ) );

	int pos = 1;
	int points_ = 0;
	int level_ = 0;
	int y = 70;
	for ( t_playerData * Run = hs_->playerData.first();
	      Run != 0 && pos < 7;
	      Run = hs_->playerData.next() )
	{
		p.drawText( 20, y, tr( "%1" ).arg( QString::number( pos ) ) );
		p.drawText( 80, y, tr( "%1" ).arg( Run->sName ) );
		if ( Run->points  == -1 )
			points_ = 0;
		else points_ =  Run->points;
		if ( Run->level  == -1 )
			level_ = 0;
		else level_ =  Run->level;
		p.drawText( 160, y, tr( "%1" ).arg( QString::number( points_ ) ) );
		p.drawText( 240, y, tr( "%1" ).arg( QString::number( level_ ) ) );
		pos++;
		y += 25;
	}
	p.end();
	bitBlt( this, r.topLeft(), &pix );
}

// The button "back"
int OHighscoreDialog::validRect( QMouseEvent *e )
{
	if ( e->x() >= 120 && e->x() <= 200 && e->y() >= 200 && e->y() <= 235 )
		return 1;
	return 0;
}

void OHighscoreDialog::mouseReleaseEvent( QMouseEvent *e )
{
	unsigned char button = validRect( e );
	if ( button == 1 )
		close();
	QDialog::mouseReleaseEvent( e );
}
