/* vendor: sdl-throttle.c of the public driver without SDL; SpeedThrottle() is not called */
#include "main.h"
#include "throttle.h"

/* vendor: without parameter types; the lower half of the time and of the delay are used */
int FCEUD_GetTime();
int zsnes_delay_cb();

static uint64 tfreq;
static uint64 desiredfps;

void RefreshThrottleFPS(void)
{
       desiredfps=FCEUI_GetDesiredFPS()>>8;
       tfreq=10000000;
       tfreq<<=16;    /* Adjustment for fps returned from FCEUI_GetDesiredFPS(). */
}

void SpeedThrottle(void)
{
 static uint64 ttime,ltime=0;

 waiter:

 FCEUI_printf("\n  %s START \n",__FUNCTION__);
 ttime=FCEUD_GetTime();
 ttime*=10000;

 if( (ttime-ltime) < (tfreq/desiredfps) )
 {
  int64 delay;
  delay=(tfreq/desiredfps)-(ttime-ltime);
  if(delay>0)
   zsnes_delay_cb(delay/10000);
  goto waiter;
 }
 if( (ttime-ltime) >= (tfreq*4/desiredfps))
  ltime=ttime;
 else
  ltime+=tfreq/desiredfps;
 FCEUI_printf("\n  %s END \n",__FUNCTION__);
}
