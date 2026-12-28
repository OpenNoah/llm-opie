#ifndef NK2RECORDTHREAD_H
#define NK2RECORDTHREAD_H

/* Records a file, with librecorder */
class NK2RecordThread
{
public:
    NK2RecordThread(char *fileName, int sampleRate);
    ~NK2RecordThread();

    bool isReady() const { return ready; }
    void recordFile();
    void stopFile();
    void pauseFile();                   // not called, the names are ours
    void resumeFile();
    int getRecordMaxTimeSec();

private:
    char *fileName;                     // not copied
    int sampleRate;                     // not read
    bool pause;
    bool reserved;
    bool ready;
};

#endif
