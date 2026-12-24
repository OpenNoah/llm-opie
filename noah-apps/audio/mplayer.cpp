#include "mplayer.h"

#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/soundcard.h>
#include <sys/wait.h>
#include <unistd.h>

int pid;
bool forked;
bool bPaused;
bool bGetTime;
int fd[2];
int mmode;
int Postiontime;                // 0.1 s
int SetPostiontime;
char Recbuf[1024];

extern "C" void sig_child(int sig)
{
    fprintf(stderr, "process %d child signal %d\n", pid, sig);
    int child = waitpid(pid, 0, WNOHANG);
    printf("--------child:%d ---------\n", child);
    if (child == pid) {
        forked = false;
        bPaused = false;
        bGetTime = false;
        Postiontime = 0;
        SetPostiontime = 0;
    }
}

int extclose(int f)
{
    return close(f);
}

void sendPlayerCommand(char *command, int)
{
    if (!forked)
        return;
    write(fd[0], command, strlen(command));
}

void cmd_pause()
{
    sendPlayerCommand("pause\n", 0);
    bPaused = !bPaused;
}

int InitMp4Media(long)
{
    forked = false;
    bPaused = false;
    bGetTime = false;
    mmode = 0;
    fd[0] = -1;
    Postiontime = 0;
    SetPostiontime = 0;
    memset(Recbuf, 0, sizeof(Recbuf));
    signal(SIGCHLD, sig_child);
    return 1;
}

void DestroyMp4Media()
{
}

int IsMp4OnIdle()
{
    return !forked;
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

int StopMp4Media()
{
    sendPlayerCommand("quit\n", 0);
    extclose(fd[0]);
    forked = false;
    bPaused = false;
    bGetTime = false;
    Postiontime = 0;
    SetPostiontime = 0;
    usleep(800000);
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

int ChangeValidRect(mp4_rect_t *r)
{
    char command[100];
    if (bPaused)
        return 1;
    if (r) {
        int x = r->left;
        int y = r->top;
        if (r->right > 0) {
            int w = r->right - x + 1;
            int h = r->bottom - y + 1;
            if (w > 320)
                w = 320;
            if (h > 240)
                h = 240;
            if (w > 0 && h > 0) {
                sprintf(command, "chage_rect %d %d %d %d\n", x, y, w, h);
                printf("--------showchars=%s------------\n", command);
                sendPlayerCommand(command, 0);
                return 1;
            }
        }
    }
    sendPlayerCommand("chage_rect 0 0 0 0\n", 0);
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

int PauseMp4Media()
{
    if (!bPaused)
        cmd_pause();
    return 1;
}

int ContinueMp4MediaPlay()
{
    if (bPaused)
        cmd_pause();
    return 1;
}

int PlayerSetPlayPosA(int, int pos, int)
{
    char command[100];
    SetPostiontime = pos;
    sprintf(command, "seek %.1f 2\n", pos / 10.0);
    printf("--------showchars=%s------------\n", command);
    ContinueMp4MediaPlay();
    usleep(10000);
    sendPlayerCommand(command, 0);
    usleep(800000);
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
        return (int)(atof(text) * 10);
    }
    return -1;
}
