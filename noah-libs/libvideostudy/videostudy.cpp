#include "videostudy.h"

#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/soundcard.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#include "osal.h"

int pid;
bool forked;
bool bPaused;
bool bGetTime;
int fd[2];
int mmode;
int Postiontime;                // 0.1 s
char Recbuf[1024];
NM_TIMER hTimer;

void extclose(int f);
void sendPlayerCommand(char *command, int);
void cmd_pause();
void TimerFun(void *);

void sig_child(int sig)
{
    fprintf(stderr, "process %d child signal %d\n", pid, sig);
    int child = waitpid(pid, 0, WNOHANG);
    printf("--------child:%d ---------\n", child);
    if (child == pid) {
        extclose(fd[0]);
        forked = false;
        bPaused = false;
        bGetTime = false;
        Postiontime = 0;
    }
}

int PauseMp4Media()
{
    if (!bPaused)
        cmd_pause();
    usleep(200000);
    return 1;
}

int PlayerSetPlayPosA(int, int pos, int)
{
    char command[100];
    sprintf(command, "seek %.1f 2\n", pos / 10.0);
    ContinueMp4MediaPlay();
    usleep(10000);
    sendPlayerCommand(command, 0);
    return 1;
}

int PlayerSetPlayPos(int pos)
{
    char command[100];
    sprintf(command, "seek %.1f 2\n", pos / 10.0);
    ContinueMp4MediaPlay();
    usleep(10000);
    sendPlayerCommand(command, 0);
    return 1;
}

int ContinueMp4MediaPlay()
{
    if (bPaused)
        cmd_pause();
    return 1;
}

void cmd_pause()
{
    sendPlayerCommand("pause\n", 0);
    bPaused = !bPaused;
}

int StopMp4Media()
{
    sendPlayerCommand("quit\n", 0);
    forked = false;
    bPaused = false;
    bGetTime = false;
    Postiontime = 0;
    return 1;
}

int PlayerGetPosition()
{
    char text[1024];
    if (!bPaused) {
        sendPlayerCommand("get_time_pos\n", 0);
        strncpy(text, Recbuf, 18);
#ifndef __mips__
        text[18] = 0;           // Vendor bug: no end
#endif
        if (strstr(text, "ANS_TIME_POSITION=")) {
            memset(text, 0, 1024);
            strncpy(text, Recbuf + 18, strlen(Recbuf) - 18);
            Postiontime = (int)(atof(text) * 10);
            return Postiontime;
        }
    }
    return Postiontime;
}

void Mp4_QuickForword()
{
    sendPlayerCommand("seek 10\n", 0);
}

void Mp4_QuickBackword()
{
    sendPlayerCommand("seek -10\n", 0);
}

void sendPlayerCommand(char *command, int)
{
    if (!forked)
        return;
    write(fd[0], command, strlen(command));
}

// Once a second: the answers of mplayer
void TimerFun(void *)
{
    if (!forked)
        return;
    fd_set set;
    struct timeval tv;
    char text[1024];
    FD_ZERO(&set);
    FD_SET(fd[0], &set);
    tv.tv_sec = 0;
    tv.tv_usec = 200;
    select(fd[0] + 1, &set, 0, 0, &tv);
    if (FD_ISSET(fd[0], &set)) {
        read(fd[0], text, 1024);
        memset(Recbuf, 0, 1024);
        memcpy(Recbuf, text, 1024);
        memset(text, 0, 1024);
    }
}

int InitMp4Media(void *)
{
    forked = false;
    bPaused = false;
    bGetTime = false;
    mmode = 0;
    fd[0] = -1;
    Postiontime = 0;
    memset(Recbuf, 0, sizeof(Recbuf));
    signal(SIGCHLD, sig_child);
    NM_OS_Adapter_Init(0);
    NM_Create_Timer(&hTimer, TimerFun, 0, 1000, 1);
    return 1;
}

int PlayMp4MediaFileA(char *name, mp4_rect_t *, int)
{
    if (forked)
        return -1;
    socketpair(AF_UNIX, SOCK_STREAM, 0, fd);
    pid = fork();
    if (pid == 0) {
        extclose(fd[0]);
        dup2(fd[1], 1);
        dup2(fd[1], 0);
        dup2(fd[1], 2);
        extclose(fd[1]);
        char *argv[50];
        argv[0] = "./mplayer";
        argv[1] = "-slave";
        argv[2] = "-quiet";
        argv[3] = "-nortc";
        argv[4] = name;
        argv[5] = 0;
        execvp("mplayer", argv);
        exit(0);
    }
    extclose(fd[1]);
    waitpid(-1, 0, WNOHANG);
    forked = true;
    // Vendor bug: no result
#ifndef __mips__
    return 1;
#endif
}

// A film inside a file. start: seconds. Vendor bug: the offset is not used, the film is always the first part.
int PlayMp4MediaFile(char *name, int, int length, mp4_rect_t *, char *file, int start, int mode)
{
    if (forked)
        return -1;
    char command[256] = { 0 };
    char time[256] = { 0 };
    if (mode == 0)
        sprintf(command, "val=%d:%d:%s:%d", 10240, length, file, 1);
    else
        sprintf(command, "val=%d:%d:%s:%d", 10240, length, file, 2);
    printf("---------command1=%s---------------\n", command);
    printf("----------dwstarttime=%d-------------\n", start);
    sprintf(time, "%d", start);
    socketpair(AF_UNIX, SOCK_STREAM, 0, fd);
    pid = fork();
    if (pid == 0) {
        extclose(fd[0]);
        dup2(fd[1], 1);
        dup2(fd[1], 0);
        dup2(fd[1], 2);
        extclose(fd[1]);
        char *argv[50];
        argv[0] = "./mplayer";
        argv[1] = "-slave";
        argv[2] = "-quiet";
        argv[3] = "-nortc";
        argv[4] = "-noah";
        argv[5] = command;
        argv[6] = "-ss";
        argv[7] = time;
        argv[8] = name;
        argv[9] = 0;
        execvp("mplayer", argv);
        exit(0);
    }
    extclose(fd[1]);
    waitpid(-1, 0, WNOHANG);
    forked = true;
    // Vendor bug: no result
#ifndef __mips__
    return 1;
#endif
}

int DestroyMp4Media()
{
    if (hTimer) {
        NM_Delete_Timer(hTimer);
        hTimer = 0;
    }
    NM_OS_Adapter_Terminate(0);
    // Vendor bug: no result
#ifndef __mips__
    return 1;
#endif
}

void extclose(int f)
{
    close(f);
}

int SetVolume(int vol)
{
    int old;
    int mask;
    int value = vol;
    int f = open("/dev/mixer", O_RDWR);
    if (f > 0) {
        ioctl(f, SOUND_MIXER_READ_DEVMASK, &mask);
        ioctl(f, SOUND_MIXER_READ_VOLUME, &old);
        if (value >= 0)
            ioctl(f, SOUND_MIXER_WRITE_VOLUME, &value);
        close(f);
    }
    return 1;
}

int getVolume()
{
    int vol = 0;
    int f = open("/dev/mixer", O_RDWR);
    if (f >= 0) {
        ioctl(f, SOUND_MIXER_READ_VOLUME, &vol);        // Vendor bug: f stays open
        return (vol >> 8) & 0xff;
    }
    // Vendor bug: no result
#ifndef __mips__
    return 0;
#endif
}

int IsMp4OnIdle()
{
    return !forked;
}

int ChangeValidRect(mp4_rect_t *)
{
    return 1;
}

int PlayerGetTimeLen()
{
    char text[1024];
    if (bPaused)
        return -1;
    sendPlayerCommand("get_time_length\n", 0);
    strncpy(text, Recbuf, 11);
#ifndef __mips__
    text[11] = 0;               // Vendor bug: no end
#endif
    if (strstr(text, "ANS_LENGTH=")) {
        memset(text, 0, 1024);
        strncpy(text, Recbuf + 11, strlen(Recbuf) - 11);
        int length = (int)(atof(text) * 10);
        bGetTime = true;
        return length;
    }
    return -1;
}
