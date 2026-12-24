#include "librecorder.h"
#include "nk2recordthread.h"

NK2RecordThread::NK2RecordThread(QString &name, unsigned short rate)
{
    state = 100;
    fileName = name;
    sampleRate = rate;
    pause = false;
    reserved = false;
    state = InitRecordWAV();
    if (state == 0)
        ready = true;
    else
        ready = false;
}

int NK2RecordThread::recordFile()
{
    state = RecordWAVFile(fileName.latin1());
    return state;
}

int NK2RecordThread::stopFile()
{
    state = StopRecordWAV();
    return state;
}

int NK2RecordThread::pauseFile()
{
    pause = true;
    state = PauseRecordWAV();
    return state;
}

int NK2RecordThread::resumeFile()
{
    pause = false;
    state = ContinueRecordWAV();
    return state;
}

NK2RecordThread::~NK2RecordThread()
{
}

int NK2RecordThread::getMaxTime()
{
    QString path("/mnt/UsrDisk");
    return getRecordMaxTime(path.latin1());
}

int NK2RecordThread::getRecTime()
{
    return RecordgetRecTime();
}

int NK2RecordThread::destroyFile()
{
    if (ready)
        return DestroyRecordWAV();
    return 0;
}
