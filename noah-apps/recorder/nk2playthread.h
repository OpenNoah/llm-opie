#ifndef NK2PLAYTHREAD_H
#define NK2PLAYTHREAD_H

#include <qstring.h>

/* Plays a file, with librecorder. Times are in 0.1 s. */
class NK2PlayThread
{
public:
    NK2PlayThread(QString &fileName);
    ~NK2PlayThread();

    void playFile();
    int stopFile();
    int pauseFile();
    int resumeFile();
    unsigned int getCurrentPlaytime();
    int getAlltime();
    bool isStop();
    bool isPause();
    void setPlayPos(int);
    int getState() { return state; }

private:
    int allTime;
    int curTime;                // not read
    int reserved;
    bool stopped;
    bool pause;
    bool playing;
    int state;                  // result of InitPlayWAV()
    QString fileName;
};

#endif
