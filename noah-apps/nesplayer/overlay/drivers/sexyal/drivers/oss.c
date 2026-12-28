#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sched.h>
#include <sys/soundcard.h>

#include "../sexyal.h"

#include "oss.h"

/* vendor: only /dev/dsp */
static int FODevice(uint64_t id)
{
 int dspfd;

 if(id==SEXYAL_ID_DEFAULT)
  return(open("/dev/dsp",O_WRONLY));
 else if(id==SEXYAL_ID_UNUSED)
 {
  dspfd=open("/dev/dsp",O_WRONLY|O_NONBLOCK);
  if(dspfd==-1) return(0);
  fcntl(dspfd,F_SETFL,fcntl(dspfd,F_GETFL)&~O_NONBLOCK);
  printf("\ndspfd = %d\n",dspfd);
  return(dspfd);
 }
 else
  return(open("/dev/dsp",O_WRONLY));
}

unsigned int Log2(unsigned int value)
{
 int x=0;

 value>>=1;
 while(value)
 {
  value>>=1;
  x++;
 }
 return(x?x:1);
}

SexyAL_device *SexyALI_OSS_Open(uint64_t id, SexyAL_format *format, SexyAL_buffering *buffering)
{
 SexyAL_device *device;
 int fd;
 unsigned int temp;

 if(!(fd=FODevice(id))) return(0);

 /* Set sample format. */
 /* TODO:  Handle devices with byte order different from native byte order. */
 /* TODO:  Fix fragment size calculation to work well with lower/higher playback rates,
    as reported by OSS.
 */

 if(format->sampformat == SEXYAL_FMT_PCMU8)
  temp=AFMT_U8;
 else if(format->sampformat == SEXYAL_FMT_PCMS8)
  temp=AFMT_S8;
 else if(format->sampformat == SEXYAL_FMT_PCMU16)
  { printf("0000000000000000000 \n"); temp=AFMT_U16_LE; }
 else 
  temp=AFMT_S16_LE;

 format->byteorder=0;

 printf("111111111111 %d\n",temp);
 ioctl(fd,SNDCTL_DSP_SETFMT,&temp);
 switch(temp)
 {
  case AFMT_U8: format->sampformat = SEXYAL_FMT_PCMU8;break;
  case AFMT_S8: format->sampformat = SEXYAL_FMT_PCMS8;break;
  case AFMT_U16_LE: 
		    #ifndef LSB_FIRST
                    format->byteorder=1;
                    #endif
		    format->sampformat = SEXYAL_FMT_PCMU16;break;
  case AFMT_U16_BE: 
		    #ifdef LSB_FIRST
                    format->byteorder=1;
                    #endif
		    format->sampformat = SEXYAL_FMT_PCMU16;break;
  case AFMT_S16_LE: 
		    #ifndef LSB_FIRST
		    format->byteorder=1;
		    #endif
		    format->sampformat = SEXYAL_FMT_PCMS16;break;
  case AFMT_S16_BE: 
		    #ifdef LSB_FIRST
                    format->byteorder=1;
                    #endif
		    format->sampformat = SEXYAL_FMT_PCMS16;break;
  default: close(fd); return(0);
 }

 /* Set number of channels. */
 temp=format->channels;
 printf("2222222222222 channels=%d\n",temp);
 if(ioctl(fd,SNDCTL_DSP_CHANNELS,&temp)==-1)
 {
  close(fd);
  return(0);
 }

 if(temp<1 || temp>2)
 {
  close(fd);
  return(0);
 }

 format->channels=temp;

 /* Set frame rate. */
 temp=format->rate;
 printf("33333333333 speed=%d\n",temp);
 if(ioctl(fd,SNDCTL_DSP_SPEED,&temp)==-1)
 {
  close(fd);
  return(0);
 }
 format->rate=temp;
 device=malloc(sizeof(SexyAL_device));
 memcpy(&device->format,format,sizeof(SexyAL_format));
 memcpy(&device->buffering,buffering,sizeof(SexyAL_buffering));

 buffering->fragcount=4;
 buffering->fragsize=4096*format->channels*(format->sampformat>>4);

 if(buffering->ms)
 {
  int64_t tc;

  /* 2*, >>1, |1 for crude rounding(it will always round 0.5 up, so it is a bit biased). */
  tc=2*buffering->ms * format->rate / 1000 / buffering->fragsize;
  buffering->fragcount=(tc>>1)+(tc&1);
 }

 temp=Log2((format->sampformat>>4)*(buffering->fragsize*format->channels));
 temp|=buffering->fragcount<<16;
 printf("444444444 SETFRAGMENT=%d\n",temp);
 ioctl(fd,SNDCTL_DSP_SETFRAGMENT,&temp);

 /* vendor: does not ask the device */
 buffering->fragsize=256;
 buffering->fragcount=32;
 buffering->totalsize=buffering->fragsize*buffering->fragcount;
 device->private=malloc(sizeof(int));
 *(int*)device->private=fd;
 return(device);
}

int SexyALI_OSS_Close(SexyAL_device *device)
{
 if(device)
 {
  if(device->private) 
  {
   close(*(int*)device->private);
   free(device->private);
  }
  free(device);
  return(1);
 }
 return(0);
}
