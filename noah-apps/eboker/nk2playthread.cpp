#include <iostream>
#ifndef __mips__
#include <qcstring.h>
#endif
#include "librecorder.h"
#include "nk2playthread.h"

NK2PlayThread::NK2PlayThread(char *name)
{
#ifdef __mips__
    fileName = name;                    // vendor bug: the caller frees it after its constructor
#else
    fileName = qstrdup(name);
#endif
    allTime = 0;
    curTime = 0;
    pause = false;
    playing = false;
    stopped = true;
    ready = false;
    if (InitPlayWAV() >= 0)
        ready = true;
}

NK2PlayThread::~NK2PlayThread()
{
    DestroyPlayWAV();
#ifndef __mips__
    delete [] fileName;
#endif
}

#ifdef __mips__
/* vendor bug: PlayWAVFile was declared without the loop argument */
extern int playWAVFile1(const char *name) __asm__("PlayWAVFile");
#endif

int NK2PlayThread::playFile()
{
#ifdef __mips__
    int r = playWAVFile1(fileName);
#else
    int r = PlayWAVFile(fileName, 0);
#endif
    if (r >= 0) {
    if (!isStop()) {
        playing = true;
        pause = false;
        stopped = false;
    }
    }
    return r;
}

bool NK2PlayThread::isStop()
{
    unsigned char idle = IsPlayWAVOnIdle();
    if (idle == 1)
        stopped = true;
    else
        stopped = false;
    return stopped;
}

void NK2PlayThread::stopFile()
{
    if (!stopped) {
        StopPlayWAV();
        stopped = true;
        playing = false;
        pause = false;
    }
}

void NK2PlayThread::pauseFile()
{
    if (playing && !pause) {
        pause = true;
        PausePlayWAV();
    }
}

void NK2PlayThread::resumeFile()
{
    if (pause) {
        pause = false;
        ContinuePlayWAV();
    }
}

bool NK2PlayThread::isPause()
{
    return pause;
}
