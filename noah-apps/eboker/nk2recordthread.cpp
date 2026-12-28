#ifndef __mips__
#include <qcstring.h>
#endif
#include "librecorder.h"
#include "nk2recordthread.h"

NK2RecordThread::NK2RecordThread(char *name, int rate)
{
#ifdef __mips__
    fileName = name;                    // vendor bug: the caller frees it after its constructor
#else
    fileName = qstrdup(name);
#endif
    sampleRate = rate;
    pause = false;
    reserved = false;
    ready = false;
    if (InitRecordWAV() >= 0)
        ready = true;
}

void NK2RecordThread::recordFile()
{
    RecordWAVFile(fileName);
}

NK2RecordThread::~NK2RecordThread()
{
    StopRecordWAV();
#ifndef __mips__
    delete [] fileName;
#endif
}

void NK2RecordThread::stopFile()
{
    StopRecordWAV();
}

void NK2RecordThread::pauseFile()
{
    pause = true;
    PauseRecordWAV();
}

void NK2RecordThread::resumeFile()
{
    pause = false;
    ContinueRecordWAV();
}

int NK2RecordThread::getRecordMaxTimeSec()
{
    return getRecordMaxTime("/mnt/UsrDisk");
}
