/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2002 Xodnizel
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

/* vendor: from main.c of the public driver, without configuration files, arguments and frame limit */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "../../types.h"
#include "../../fceu.h"
#include "../../ppu.h"
#include "../../input.h"
#include "../../sound.h"
#include "../../x6502.h"
#include "../../video.h"
#include "main.h"
#include "throttle.h"
#include "input.h"
#include "dface.h"

#define FRAMES 8	/* vendor: one of so many frames is shown */

uint8 *zsnes_get_base_directory_callback(void);

static int ntsccol=0,ntschue=0,ntsctint=0;
int soundvol=100;
long soundq=0;
int _sound=1;
long soundrate=48000;
long soundbufsize=24;

static int inited=0;
static int isloaded=0;	/* Is game loaded? */

int srendlinev[2]={8,0};
int erendlinev[2]={231,239};

static uint8 *DrBaseDirectory;

int eoptions=0;

static void DriverKill(void);
static int DriverInitialize(FCEUGI *gi);
int gametype;

FCEUGI *CurGame=NULL;

static void ParseGI(FCEUGI *gi)
{
 ParseGIInput(gi);
 gametype=gi->type;
}

static void CreateDirs(void)
{
 char *subs[6]={"fcs","fcm","snaps","gameinfo","sav","cheats"};
 char tdir[2048];
 int x;

 mkdir((char *)DrBaseDirectory,S_IRWXU);
 for(x=0;x<5;x++)
 {
  sprintf(tdir,"%s"PSS"%s",DrBaseDirectory,subs[x]);
  mkdir(tdir,S_IRWXU);
 }
}

static void SetSignals(void (*t)(int))
{
  int sigs[11]={SIGINT,SIGTERM,SIGHUP,SIGPIPE,SIGSEGV,SIGFPE,SIGKILL,SIGALRM,SIGABRT,SIGUSR1,SIGUSR2};
  int x;
  for(x=0;x<11;x++)
   signal(sigs[x],t);
}
static void CloseStuff(int signum)
{
	DriverKill();
        printf("\nSignal %d has been caught and dealt with...\n",signum);
        switch(signum)
        {
         case SIGINT:printf("How DARE you interrupt me!\n");break;
         case SIGTERM:printf("MUST TERMINATE ALL HUMANS\n");break;
         case SIGHUP:printf("Reach out and hang-up on someone.\n");break;
         case SIGPIPE:printf("The pipe has broken!  Better watch out for floods...\n");break;
         case SIGSEGV:printf("Iyeeeeeeeee!!!  A segmentation fault has occurred.  Have a fluffy day.\n");break;
	 /* So much SIGBUS evil. */
	 #ifdef SIGBUS
	 #if(SIGBUS!=SIGSEGV)
         case SIGBUS:printf("I told you to be nice to the driver.\n");break;
	 #endif
	 #endif
         case SIGFPE:printf("Those darn floating points.  Ne'er know when they'll bite!\n");break;
         case SIGALRM:printf("Don't throw your clock at the meowing cats!\n");break;
         case SIGABRT:printf("Abort, Retry, Ignore, Fail?\n");break;
         case SIGUSR1:
         case SIGUSR2:printf("Killing your processes is not nice.\n");break;
        }
        exit(1);
}

static void DoArgs(void)
{
	int x;

	FCEUI_SetVidSystem((eoptions&EO_PAL)?1:0);
	FCEUI_SetGameGenie((eoptions&EO_GAMEGENIE)?1:0);
	FCEUI_SetLowPass((eoptions&EO_LOWPASS)?1:0);

        FCEUI_DisableSpriteLimitation(eoptions&1);
	FCEUI_SetSnapName(eoptions&EO_SNAPNAME);

	for(x=0;x<2;x++)
	{
         if(srendlinev[x]<0 || srendlinev[x]>239) srendlinev[x]=0;
         if(erendlinev[x]<srendlinev[x] || erendlinev[x]>239) erendlinev[x]=239;
	}

        FCEUI_SetRenderedLines(srendlinev[0],erendlinev[0],srendlinev[1],erendlinev[1]);
}

/* Loads a game, given a full path/filename.  The driver code must be
   initialized after the game is loaded, because the emulator code
   provides data necessary for the driver code(number of scanlines to
   render, what virtual input devices to use, etc.).
*/
int LoadGame(const char *path)
{
	FCEUGI *tmp;

	CloseGame();
        if(!(tmp=FCEUI_LoadGame(path)))
	 return 0;
	CurGame=tmp;
        ParseGI(tmp);
        RefreshThrottleFPS();

        if(!DriverInitialize(tmp))
         return(0);
	isloaded=1;
	return 1;
}

/* Closes a game.  Frees memory, and deinitializes the drivers. */
int CloseGame(void)
{
	if(!isloaded) return(0);
	FCEUI_CloseGame();
	DriverKill();
	isloaded=0;
	CurGame=0;
	InputUserActiveFix();
	return(1);
}

int zsnes_main(int argc, char *argv[])
{
	static unsigned int fskipc=0;
	int ssize;

	if(!FCEUI_Initialize())
         return(0);

        DrBaseDirectory=zsnes_get_base_directory_callback();
	FCEUI_SetBaseDirectory((char *)DrBaseDirectory);

	CreateDirs();
        DoArgs();
	FCEUI_SetNTSCTH(ntsccol, ntsctint, ntschue);

        if(!LoadGame(argv[argc-1]))
        {
         DriverKill();
         return(0);
        }

	/* vendor: FCEUI_Emulate() and FCEUD_Update() in one */
	while(CurGame)
	{
	 fskipc=(fskipc+1)%FRAMES;
	 FCEU_UpdateInput();
	 FCEUPPU_Loop(fskipc);
	 ssize=FlushEmulateSound();
	 timestampbase += timestamp;
	 timestamp = 0;
	 if(ssize)
	 {
	  WriteSound(WaveFinal,ssize);
	  if(!fskipc) BlitScreen(XBuf);
	 }
	 FCEUD_UpdateInput();
	}

        CloseGame();
        FCEUI_Kill();
        return(1);
}

static int DriverInitialize(FCEUGI *gi)
{
	SetSignals(CloseStuff);

        if(!InitVideo(gi)) return 0;
        inited|=4;

	if(InitSound(gi))
	 inited|=1;

	InitOtherInput();
	return 1;
}

static void DriverKill(void)
{
 SetSignals(SIG_IGN);

 if(inited&4)
  KillVideo();
 if(inited&1)
  KillSound();
 inited=0;
}
