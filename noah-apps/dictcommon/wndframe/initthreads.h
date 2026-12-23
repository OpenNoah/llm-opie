/*
 * initthreads.h: threads that prepare the slow parts in the background: the
 * windows (UIBuildingThread, never created), the TTS engine, the recorded
 * pronunciations and the dictionary (EngineInitThread, never created). Each
 * emits finished() at its end.
 *
 * Reconstructed from the vendor binary (44 bytes each); member names are
 * ours.
 */
#ifndef INITTHREADS_H
#define INITTHREADS_H

#include <qobject.h>
#include "systhread.h"

class EngineInitThread : public QObject, public CSysThread
{
    Q_OBJECT
public:
    EngineInitThread();
    virtual ~EngineInitThread();
    virtual void run();
    virtual void stop();
signals:
    void finished();
private:
    bool m_bRunning;            /* +0x28 */
};

class SpeakwordInitThread : public QObject, public CSysThread
{
    Q_OBJECT
public:
    SpeakwordInitThread();
    virtual ~SpeakwordInitThread();
    virtual void run();
    virtual void stop();
signals:
    void finished();
public:
    bool m_bRunning;            /* +0x28 */
    bool m_bOk;                 /* +0x29 */
};

class TTSInitThread : public QObject, public CSysThread
{
    Q_OBJECT
public:
    TTSInitThread();
    virtual ~TTSInitThread();
    virtual void run();
    virtual void stop();
signals:
    void finished();
public:
    bool m_bRunning;            /* +0x28 */
    bool m_bOk;                 /* +0x29 */
};

class UIBuildingThread : public QObject, public CSysThread
{
    Q_OBJECT
public:
    UIBuildingThread();
    virtual ~UIBuildingThread();
    virtual void run();
    virtual void stop();
signals:
    void finished();
private:
    bool m_bStop;               /* +0x28 */
    bool m_bRunning;            /* +0x29 */
};

#endif
