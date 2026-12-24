#include <stdio.h>
#include "librecorder.h"
#include "nk2playthread.h"

void NK2PlayThread::playFile()
{
    PlayWAVFile(fileName.local8Bit(), 0);
    playing = true;
}

NK2PlayThread::~NK2PlayThread()
{
    printf("NK2PlayThread::~NK2PlayThread()\n");
    DestroyPlayWAV();
}

NK2PlayThread::NK2PlayThread(QString &name)
{
    fileName = name;
    allTime = 0;
    curTime = 0;
    pause = false;
    playing = false;
    stopped = false;
    state = InitPlayWAV();
}

unsigned int NK2PlayThread::getCurrentPlaytime()
{
    return wav_getCurTime();
}

int NK2PlayThread::getAlltime()
{
    if (allTime == 0 && playing)
        allTime = wav_getTotalTime();
    return allTime;
}

bool NK2PlayThread::isStop()
{
    stopped = (unsigned char)IsPlayWAVOnIdle();
    return stopped;
}

// not called, the name is ours
int NK2PlayThread::stopFile()
{
    playing = false;
    printf("NK2PlayThread::stopFile()\n");
    return StopPlayWAV();
}

int NK2PlayThread::pauseFile()
{
    pause = true;
    return PausePlayWAV();
}

int NK2PlayThread::resumeFile()
{
    pause = false;
    return ContinuePlayWAV();
}

void NK2PlayThread::setPlayPos(int pos)
{
    set_playwav_position(pos);
}

// not called, the name is ours
bool NK2PlayThread::isPause()
{
    return pause;
}
