/*
 * initthreads.cpp: the initialisation threads (see initthreads.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "initthreads.h"
#include "wndcontroller.h"
#include "eeengine.h"
#include "speakword.h"
#include "tts.h"

void EngineInitThread::run()
{
    m_bRunning = TRUE;
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/");
    strcat(path, "EngEng.bin");
    EE_EngineInit(path);
    m_bRunning = FALSE;
    emit finished();
}

void EngineInitThread::stop()
{
    while (m_bRunning)
        usleep(200000);
    EE_EngineUninit();
}

void SpeakwordInitThread::run()
{
    m_bRunning = TRUE;
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/");
    if (Speakword_Init(path)) {
        m_bOk = TRUE;
        printf("Speakword_Init ok.\n");
    } else {
        printf("Speakword_Init fail.\n");
    }
    m_bRunning = FALSE;
    emit finished();
}

void SpeakwordInitThread::stop()
{
    while (m_bRunning)
        usleep(200000);
    Speakword_Final();
}

void TTSInitThread::run()
{
    printf("========calling %s=======\n", __PRETTY_FUNCTION__);
    m_bRunning = TRUE;
    char path[128] = "";
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/data/tts/");
    strcat(path, "Resource.dat");
    if (TTS_Init(path) == 0)
        m_bOk = TRUE;
    else
        printf("TTS_Init failed.%s:%d\n", __PRETTY_FUNCTION__, 127);    /* the vendor's __LINE__ */
    m_bRunning = FALSE;
    printf("========called %s finished=======\n", __PRETTY_FUNCTION__);
    emit finished();
}

void TTSInitThread::stop()
{
    while (m_bRunning)
        usleep(200000);
    TTS_Uninit();
}

EngineInitThread::EngineInitThread()
    : m_bRunning(FALSE)
{
}

SpeakwordInitThread::SpeakwordInitThread()
    : m_bRunning(FALSE), m_bOk(FALSE)
{
}

TTSInitThread::TTSInitThread()
    : m_bRunning(FALSE), m_bOk(FALSE)
{
}

UIBuildingThread::UIBuildingThread()
    : m_bStop(FALSE), m_bRunning(FALSE)
{
}

EngineInitThread::~EngineInitThread()
{
}

SpeakwordInitThread::~SpeakwordInitThread()
{
}

TTSInitThread::~TTSInitThread()
{
}

UIBuildingThread::~UIBuildingThread()
{
}

/* Creates all windows but the start window. */
void UIBuildingThread::run()
{
    printf("========calling %s=======\n", __PRETTY_FUNCTION__);
    m_bRunning = TRUE;
    m_bStop = FALSE;
    for (int i = 0; i < WND_NUM; i++) {
        if (m_bStop)
            break;
        if (i == WND_MAINENTRY)
            continue;
        printf("===[%s] building window(%d)===\n", __PRETTY_FUNCTION__, i);
        WndController::Instance(FALSE)->GetWnd((T_WndFlag)i);
        printf("===[%s] build window(%d) ok===\n", __PRETTY_FUNCTION__, i);
    }
    m_bRunning = FALSE;
    printf("========called %s finished=======\n", __PRETTY_FUNCTION__);
    emit finished();
}

void UIBuildingThread::stop()
{
    m_bStop = TRUE;
}
