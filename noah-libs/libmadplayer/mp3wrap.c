/*
 * mp3wrap.c - the NP1501 thread-based MP3 player wrapper (vendor code, reconstructed).
 *
 * The vendor library runs madplay's main() on a worker thread (madplayer(), built from
 * madplay/madplay.c) and exposes a small playback API: playmp3(), playABmp3(), StopMp3(),
 * PauseMp3Play(), ... The control channel is one command byte (mp3_cmd) that the
 * vendor's filter (madplay/player.c, tty_filter(); see mp3_cmd_filter) reads.
 *
 * Reconstruction notes:
 *  - Source follows the Ghidra decompile and the MIPS disassembly of the vendor
 *    libmadplayer.so: exports, field offsets, call sequences and local variables were
 *    checked against the binary. The names of the wrapper's own variables are ours (the
 *    vendor binary is stripped).
 *  - Field accesses to madplay's struct player use the names in madplay/player.h; the
 *    offsets match the vendor's (options at 4, repeat at 8, control at 12, ...).
 *  - In the vendor's build this code is part of madplay/player.c's unit, with its state
 *    static, and only get_free_mem() and reclaim_mem() are a unit of their own. With
 *    -DMP3WRAP_IN_PLAYER (the Makefile) player.c includes this file for that; without it
 *    both files compile on their own and the state is hidden instead of static.
 *  - RE: marks vendor quirks, kept as they are.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <sys/types.h>

#include <mad.h>
#include "player.h"
#include "mp3wrap.h"

/* madplay's main(), renamed madplayer by -Dmain=madplayer (see the Makefile). */
extern int madplayer(int argc, char *argv[]);

#if defined(MP3WRAP_INCLUDED) || !defined(MP3WRAP_IN_PLAYER)

/* Exported hand-off variables (also declared in madplay/madplay.c). */
struct player *mp3_decoder_player = 0;
sem_t *mp3_decoder_threadSem = 0;

/* Wrapper state; the names are ours. */
MP3_STATE MP3_VOLATILE signed char mp3_cmd;
MP3_STATE int mp3_mode;
MP3_STATE struct mp3_membuf mp3_membuf;
MP3_STATE struct mp3_filerange mp3_range;

static int mp3_playing;			/* 1 while a playback thread owns the player */
static pthread_t mp3_tid;
static void (*mp3_callback)(int);	/* register_callback(0, cb): called with 0 at end */
#ifdef NOAH_HOST_ROOTFS
/* host builds: callers pass host paths under $NOAH_ROOTFS, longer */
#include <limits.h>
static char mp3_path[PATH_MAX] = "";
#else
static char mp3_path[256] = { 0 };		/* input path ("/" for the buffer modes) */
#endif

/* Start and stop time strings ("HH:MM:SS.t") passed as madplay's -s and -t. The
 * defaults are the vendor's initial data. */
static char mp3_start_str[16] = "00:00:00.0";
static char mp3_stop_str[16] = "23:59:59.9";

static char *mp3_format_time(int tenths);

/* Sets the callback slot (only index 0 is used; called with 0 when playback ends).
 */
void register_callback(int index, void (*cb)(int))
{
  switch (index) {
  case 0:
    mp3_callback = cb;
    break;
  }
}

/* Current position in tenths of a second (0 when no player). */
int getCurTime(void)
{
  if (mp3_decoder_player == 0)
    return 0;
  if (mad_timer_compare(mp3_decoder_player->stats.global_timer,
			mp3_decoder_player->global_start) < 0)
    return mad_timer_count(mp3_decoder_player->global_start, 10);
  return mad_timer_count(mp3_decoder_player->stats.absolute_timer, 10);
}

/*
 * Total length in tenths of a second. When the timer is unset, it is estimated from the
 * byte count and the bit rate (CBR) or from the Xing VBR frame count.
 */
int getTotalTime(void)
{
  unsigned int rate;		/* bytes in a second */
  mad_timer_t total = { 0, 0 };

  if (mp3_decoder_player == 0)
    return 0;

  total = mp3_decoder_player->stats.total_time;
  if (mad_timer_compare(total, mad_timer_zero) == 0 &&
      mp3_decoder_player->stats.total_bytes != 0) {
    rate = mp3_decoder_player->stats.vbr ?
	   mp3_decoder_player->stats.vbr_rate * 125 /
	   mp3_decoder_player->stats.vbr_frames :	/* RE: no zero check (trap) */
	   mp3_decoder_player->stats.bitrate * 125;
    mad_timer_set(&total, 0, mp3_decoder_player->stats.total_bytes, rate);
  }
  return mad_timer_count(total, 10);
}

/* Thread body (vendor FUN_0001b5e8): the pthread start routine. Runs madplay on this
 * thread, then clears the wrapper state. */
static void *mp3_thread(void *arg)
{
  int i;		/* RE: only a slot in the vendor's frame */
  char *argv[7] = {
    "madplayer", "-v", "-s", mp3_start_str, "-t", mp3_stop_str, mp3_path
  };
  char cmd[256];

  if (0)
    i = 0;
  pthread_detach(pthread_self());
#ifndef NOAH_NO_RENICE  /* host builds: no raised priority (needs root) */
  sprintf(cmd, "renice -9 %d", getpid());
  system(cmd);
#endif

  madplayer(7, argv);

  /* The start/stop strings return to their defaults. */
  strcpy(mp3_start_str, "00:00:00.0");
  strcpy(mp3_stop_str, "23:59:59.9");

  mp3_path[0] = 0;
  mp3_cmd = 0;
  mp3_mode = MP3_MODE_FILE_PLAIN;
  free(mp3_membuf.data);
  memset(&mp3_membuf, 0, 16);
  memset(&mp3_range, 0, 16);

  if (mp3_callback != 0)
    mp3_callback(0);
  mp3_callback = 0;

  mp3_decoder_player = 0;
  mp3_playing = 0;
  return 0;
}

/* Starts a file playback (mode 0). Returns 0 on success, -1 when busy or not set up. */
int playmp3(char const *path)
{
  if (mp3_decoder_threadSem == 0 || mp3_playing != 0) {
    puts("=========playing error in playmp3()========");
    return -1;
  }

  mp3_playing = 1;
  mp3_cmd = 0;
  strcpy(mp3_path, path);
  pthread_create(&mp3_tid, 0, mp3_thread, 0);
  sem_wait(mp3_decoder_threadSem);
  return 0;
}

/* playmp3() with a repeat count written to the player once it is running. */
int repeatPlaymp3(char const *path, int repeat)
{
  int r = playmp3(path);

  if (r == 0 && mp3_decoder_player != 0)
    mp3_decoder_player->repeat = repeat;
  return r;
}

/* Plays [start, stop] of a file (both in tenths of a second; absolute positions). */
int playABmp3(char const *path, unsigned int start, unsigned int stop)
{
  if (mp3_decoder_threadSem == 0 || mp3_playing != 0) {
    puts("=========playing error in playABmp3()========");
    return -1;
  }

  mp3_playing = 1;
  strcpy(mp3_start_str, mp3_format_time(start));
  strcpy(mp3_stop_str, mp3_format_time(stop));
  mp3_cmd = 0;
  strcpy(mp3_path, path);
  pthread_create(&mp3_tid, 0, mp3_thread, 0);
  sem_wait(mp3_decoder_threadSem);
  return 0;
}

/*
 * Seek request: pending position in tenths of a second. Sends 'r' (seek) when the new
 * position is before the current one and waits until madplay has taken the command.
 */
void setPlayerPostion(int tenths)
{
  char buf[256] = { 0 };	/* RE: not used */

  if (mp3_decoder_player != 0) {
    if (tenths < getCurTime()) {
      mp3_cmd = 'r';
      while (mp3_cmd != 0)
	usleep(500);
      mad_timer_set(&mp3_decoder_player->stats.global_timer, 0, 0, 0);
    }
    mad_timer_set(&mp3_decoder_player->global_start, 0, tenths, 10);
  }
}

/* Creates the hand-off semaphore. Returns 1 when set up, 0 when it already exists or
 * on failure. */
int InitMp3(void)
{
  if (mp3_decoder_threadSem != 0)
    return 0;
  mp3_decoder_threadSem = malloc(sizeof(sem_t));
  if (mp3_decoder_threadSem == 0)
    return 0;
  if (sem_init(mp3_decoder_threadSem, 0, 0) != 0) {
    free(mp3_decoder_threadSem);
    mp3_decoder_threadSem = 0;
    return 0;
  }
  return 1;
}

/* Destroys the semaphore. Always returns 1. */
int DestroyMp3(void)
{
  if (mp3_decoder_threadSem != 0) {
    sem_destroy(mp3_decoder_threadSem);
    free(mp3_decoder_threadSem);
    mp3_decoder_threadSem = 0;
  }
  return 1;
}

/* Stops playback: sends 'q' and waits until the player is gone. */
int StopMp3(void)
{
  if (mp3_decoder_player == 0)
    return 0;

  mp3_cmd = 'q';
  while (mp3_decoder_player != 0)
    usleep(500);
  return 1;
}

/* Pauses: sends 'p' and waits until madplay has taken it. */
int PauseMp3Play(void)
{
  if (mp3_decoder_player == 0)
    return 0;

  mp3_cmd = 'p';
  while (mp3_cmd != 0)
    usleep(500);
  return 1;
}

/* Resumes a paused playback: the same 'p' command (madplay toggles pause on it). */
int ContinueMp3Play(void)
{
  if (mp3_decoder_player == 0)
    return 0;

  mp3_cmd = 'p';
  while (mp3_cmd != 0)
    usleep(500);
  return 1;
}

/* Non-zero when no playback thread is active. */
int IsMp3OnIdle(void)
{
  return mp3_playing == 0;
}

/*
 * Plays a file range: [start, end) in bytes of the file, XOR-decoded with key. The
 * displayed duration is |end - start| (in tenths of a second, as the start argument).
 */
int PlayMP3_File(char const *path, unsigned int p2, unsigned int p3,
		 unsigned int start, unsigned int end, unsigned char key)
{

  if (mp3_decoder_threadSem == 0 || mp3_playing != 0) {
    puts("=========playing error in PlayMP3_File()========");
    return 1;
  }

  mp3_playing = 1;
  mp3_mode = MP3_MODE_FILE_RANGE;
  strcpy(mp3_start_str, mp3_format_time(start));
  strcpy(mp3_stop_str, mp3_format_time(abs(end - start)));
  mp3_range.start = p2;
  mp3_range.length = p3;
  mp3_range.key = key;
  mp3_range.consumed = 0;
  mp3_cmd = 0;
  strcpy(mp3_path, path);
  pthread_create(&mp3_tid, 0, mp3_thread, 0);
  sem_wait(mp3_decoder_threadSem);
  return 0;
}

/*
 * Same as PlayMP3_File() without the time strings: they stay as set by the previous
 * call (RE: vendor behaviour; the start and stop strings are not rewritten here).
 */
int PlayMp3File(char const *path, unsigned int p2, unsigned int p3, unsigned char key)
{
  if (mp3_decoder_threadSem == 0 || mp3_playing != 0) {
    puts("=========playing error in PlayMp3File()========");
    return 1;
  }

  mp3_playing = 1;
  mp3_mode = MP3_MODE_FILE_RANGE;
  mp3_range.start = p2;
  mp3_range.length = p3;
  mp3_range.key = key;
  mp3_range.consumed = 0;
  mp3_cmd = 0;
  strcpy(mp3_path, path);
  pthread_create(&mp3_tid, 0, mp3_thread, 0);
  sem_wait(mp3_decoder_threadSem);
  return 0;
}

/*
 * Plays an XOR-keyed in-memory MP3 image. The buffer is copied (XOR key) into a heap
 * block that the playback thread reads through mp3_membuf; returns 0 when started.
 */
int PlayMP3_Buf(unsigned char *data, unsigned int len, unsigned int start, unsigned int end, unsigned char key)
{
  int i;

  if (mp3_decoder_threadSem == 0 || mp3_playing != 0) {
    puts("=========playing error in PlayMP3_Buf()========");
    return -1;
  }

  mp3_playing = 1;
  mp3_membuf.data = malloc(len);
  if (mp3_membuf.data == 0)
    return -1;

  mp3_membuf.pos = 0;
  mp3_membuf.len = len;
  for (i = 0; i < len; i++)
    mp3_membuf.data[i] = data[i] ^ key;

  mp3_mode = MP3_MODE_BUFFER;
  strcpy(mp3_start_str, mp3_format_time(start));
  strcpy(mp3_stop_str, mp3_format_time(abs(end - start)));
  mp3_cmd = 0;
  strcpy(mp3_path, "/");
  pthread_create(&mp3_tid, 0, mp3_thread, 0);
  sem_wait(mp3_decoder_threadSem);
  return 0;
}

/*
 * Synchronous variant of PlayMP3_Buf(): runs the playback thread body on the caller's
 * thread and frees the copy afterwards. Refuses when a player is already attached.
 */
int playMp3Buf(unsigned char *data, unsigned int len, unsigned int start, unsigned int end, unsigned char key)
{
  int i;

  if (mp3_decoder_player != 0) {
    puts("=========playing error in PlayMP3_Buf()========");
    return -1;
  }

  mp3_membuf.data = malloc(len);
  if (mp3_membuf.data == 0)
    return -1;

  mp3_membuf.pos = 0;
  mp3_membuf.len = len;
  for (i = 0; i < len; i++)
    mp3_membuf.data[i] = data[i] ^ key;

  mp3_mode = MP3_MODE_BUFFER;
  strcpy(mp3_start_str, mp3_format_time(start));
  strcpy(mp3_stop_str, mp3_format_time(abs(end - start)));
  mp3_cmd = 0;
  strcpy(mp3_path, "/");
  mp3_thread(0);
  free(mp3_membuf.data);
  return 0;
}

/*
 * RE: vendor helper (FUN_0001cc3c): formats tenths of a second as "HH:MM:SS.t" and returns
 * the address of its local buffer. Callers strcpy() the result at once; kept as is.
 */
static char *mp3_format_time(int tenths)
{
#ifdef NOAH_HOST_PORT
  static char buf[32];	/* host builds: gcc returns 0 for a local's address */
#else
  char buf[13] = "00:00:00.000";
#endif

  sprintf(buf, "%02d:%02d:%02d.%1d", tenths / 36000, tenths / 10 % 3600 / 60,
	  tenths / 10 % 60, tenths % 10);
  return buf;
}

#endif

#ifndef MP3WRAP_INCLUDED

int reclaim_mem_hight = 0x4400;	/* KB; the vendor's initial value */

/* Free memory in MB, from the "Mem:" line of /proc/meminfo (free column >> 10). */
unsigned int get_free_mem(void)
{
#ifdef NOAH_HOST_ROOTFS		/* no "Mem:" line in today's kernels; never short */
  return 0x7fffffff;
#endif
  FILE *f;
  char line[80];
  unsigned long total, used, free_b, shared, buffers, cached;

  f = fopen("/proc/meminfo", "r");
  if (f == 0)
    return 0;

  fgets(line, sizeof(line), f);
  fscanf(f, "Mem: %lu %lu %lu %lu %lu %lu",
	 &total, &used, &free_b, &shared, &buffers, &cached);
  fclose(f);
  free_b >>= 10;
  return free_b;
}

/* Touches up to reclaim_mem_hight KB (or param KB) of memory so the kernel reclaims
 * caches. Returns the KB size touched, 0 on allocation failure. */
int reclaim_mem(int kb)
{
  void *p;
  int i;		/* RE: only a slot in the vendor's frame */

  if (0)
    i = 0;
  if (reclaim_mem_hight < kb)
    kb = reclaim_mem_hight;

  p = malloc(kb << 10);
  if (p != 0) {
    memset(p, 1, kb << 10);
    free(p);
    return kb;
  }
  return 0;
}

#endif
