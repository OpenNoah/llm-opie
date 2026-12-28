#ifndef NK2PLAYTHREAD_H
#define NK2PLAYTHREAD_H

/* Plays a file, with librecorder */
class NK2PlayThread
{
public:
    NK2PlayThread(char *fileName);
    ~NK2PlayThread();

    bool isReady() const { return ready; }
    int playFile();
    bool isStop();
    void stopFile();
    void pauseFile();                   // not called, the names are ours
    void resumeFile();
    bool isPause();

private:
    int allTime;
    int curTime;
    int reserved[3];
    bool stopped;
    bool pause;
    bool playing;
    bool ready;
    char buf[0x401c];                   // not used
    char *fileName;                     // not copied
};

#endif
