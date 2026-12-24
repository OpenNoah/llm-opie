#ifndef NK2RECORDTHREAD_H
#define NK2RECORDTHREAD_H

#include <qstring.h>

/* Records a file, with librecorder. Functions with a result give what the library gives. */
class NK2RecordThread
{
public:
    NK2RecordThread(QString &fileName, unsigned short sampleRate);
    ~NK2RecordThread();

    int recordFile();
    int stopFile();
    int pauseFile();
    int resumeFile();
    int destroyFile();
    int getRecTime();           // 0.1 s
    int getMaxTime();           // s
    int getState() { return state; }
    bool isPause() { return pause; }

private:
    QString fileName;
    unsigned short sampleRate;  // not read
    bool pause;
    bool reserved;              // not read
    int state;                  // the last result, below 0 for an error
    bool ready;
};

#endif
