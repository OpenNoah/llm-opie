/*
 * dmplaywnd.cpp: DMPlayWnd (see dmplaywnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qapplication.h>
#include "dmplaywnd.h"
#include "madplayer.h"
#include "madplayerbuf.h"
#include "nmdengine.h"

DMPlayWnd::DMPlayWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_videoTimer(0), m_audioTimer(0), m_flashTimer(0), m_bMusic(TRUE),
      m_bVideo(FALSE), m_bAudio(FALSE), m_bFirst(TRUE), m_pHead_node(0), m_pCur_node(0), m_pTmp_node(0)
{
    m_pSound = 0;
}

/* Vendor quirk: frees nothing (Stop does). */
DMPlayWnd::~DMPlayWnd()
{
}

void DMPlayWnd::SetBGMusic(unsigned char on)
{
    m_bMusic = on;
}

void DMPlayWnd::Play(unsigned int index)
{
    printf("==========DMPlayWnd::Play==dwIndex===%d=====\n", index);
    if (m_bVideo || (m_bMusic && m_bAudio))
        return;
    m_bFirst = TRUE;
    GetPicListByIndex(index);
    m_videoTimer = startTimer(500);
    m_bVideo = TRUE;
    PlayVideo();
    if (m_bMusic) {
        GetSoundDataByIndex(index);
        StopMp3();
        m_audioTimer = startTimer(60);
        m_bAudio = TRUE;
        PlayAudio();
    }
    m_flashTimer = startTimer(10);
}

void DMPlayWnd::GetPicListByIndex(unsigned int index)
{
    printf("==========DMPlayWnd::GetPicListByIndex=====\n");
    NMDInfo info[20];
    memset(info, 0, sizeof(info));
    unsigned short nPicNum = NMD_GetPicInfoByIndex(index, 20, info);
    printf("=====nPicNum======%d=========\n", nPicNum);
    FreePicStruct();
    for (unsigned short i = 0; i < nPicNum; i++) {
        char *buf = (char *)malloc(info[i].len + 1);
        if (!buf) {
            printf("==========内存申请失败!=====\n");
            return;
        }
        memset(buf, 0, info[i].len + 1);
        if (NMD_GetPicData(&info[i], buf) > 0) {
            PushOnePicStruct(buf, info[i].len);
            free(buf);
        } else {
            printf("==DMPlayWnd::GetPicListByIndex==读取图片数据错误!====\n");
            free(buf);
        }
    }
}

void DMPlayWnd::GetSoundDataByIndex(unsigned int index)
{
    NMDInfo info;
    if (NMD_GetBGSoundInfoByIndex(index, &info) == 0)
        return;
    printf("====DMPlayWnd::GetSoundDataByIndex==dwIndex=%d==\n", index);
    if (m_pSound) {
        if (m_pSound->data) {
            free(m_pSound->data);
            m_pSound->data = 0;
        }
        if (m_pSound) {
            free(m_pSound);
            m_pSound = 0;
        }
    }
    m_pSound = (DMSound *)malloc(sizeof(DMSound));
    memset(m_pSound, 0, sizeof(DMSound));
    m_pSound->len = info.len;
    m_pSound->data = (unsigned char *)malloc(m_pSound->len + 1);
    memset(m_pSound->data, 0, m_pSound->len + 1);
    /* Vendor quirk: checked too late, and nothing follows from it. */
    if (!m_pSound->data)
        printf("====DMPlayWnd::GetSoundDataByIndex 内存分配不成功!=========\n");
    if (NMD_GetBGSoundData(&info, (char *)m_pSound->data) == 0) {
        printf("==DMPlayWnd::GetSoundDataByIndex==读取声音数据错误!====\n");
        if (m_pSound) {
            if (m_pSound->data) {
                free(m_pSound->data);
                m_pSound->data = 0;
            }
            if (m_pSound) {
                free(m_pSound);
                m_pSound = 0;
            }
        }
    }
}

/* Unused (vendor): starts the timers Pause stopped. */
void DMPlayWnd::Resume()
{
    if (!m_bVideo) {
        m_videoTimer = startTimer(500);
        m_bVideo = TRUE;
        m_flashTimer = startTimer(10);
    }
    if (m_bMusic && !m_bAudio) {
        StopMp3();
        m_audioTimer = startTimer(60);
        m_bAudio = TRUE;
    }
}

/* Unused (vendor): Stop without freeing the pictures and the music. */
void DMPlayWnd::Pause()
{
    StopMp3();
    m_bVideo = FALSE;
    m_bAudio = FALSE;
    killTimers();
    m_flashTimer = 0;
    m_videoTimer = 0;
    m_audioTimer = 0;
}

void DMPlayWnd::closeEvent(QCloseEvent *e)
{
    printf("===========DMPlayWnd::closeEvent============\n");
    Stop();
    close(FALSE);
    QWidget::closeEvent(e);
}

void DMPlayWnd::Stop()
{
    printf("==========DMPlayWnd::Stop=====\n");
    StopMp3();
    m_bVideo = FALSE;
    m_bAudio = FALSE;
    killTimers();
    m_flashTimer = 0;
    m_videoTimer = 0;
    m_audioTimer = 0;
    FreePicStruct();
    if (m_pSound) {
        if (m_pSound->data) {
            free(m_pSound->data);
            m_pSound->data = 0;
        }
        if (m_pSound) {
            free(m_pSound);
            m_pSound = 0;
        }
    }
}

/* Posts the next picture to customEvent. */
void DMPlayWnd::PlayVideo()
{
    QPixmap pix;
    if (!m_pHead_node) {
        if (m_videoTimer) {
            killTimer(m_videoTimer);
            m_videoTimer = 0;
            m_bVideo = FALSE;
        }
#if defined(__LP64__) || defined(_WIN64) // RE: a whole pointer
        printf("==========DMPlayWnd::PlayVideo===m_pHead_node=%p===\n", m_pHead_node);
#else
        printf("==========DMPlayWnd::PlayVideo===m_pHead_node=%d===\n", m_pHead_node);
#endif
        return;
    }
    if (m_bFirst) {
        m_pCur_node = m_pHead_node;
        m_bFirst = FALSE;
    } else {
        m_pCur_node = m_pCur_node->next;
        if (!m_pCur_node)
            m_pCur_node = m_pHead_node;
    }
    if (m_pCur_node && pix.loadFromData((const uchar *)m_pCur_node->data, m_pCur_node->len, 0, 0)
        && !pix.isNull()) {
        PlayFlashEvent *e = new PlayFlashEvent(pix);
        QApplication::postEvent(this, e);
    }
}

/* Starts the music again whenever it has ended. */
void DMPlayWnd::PlayAudio()
{
    if (!m_bMusic) {
        if (m_audioTimer) {
            killTimer(m_audioTimer);
            m_audioTimer = 0;
            m_bAudio = FALSE;
        }
        return;
    }
#ifndef __mips__
    if (!m_pSound)
        return;
#endif
    if (IsMp3OnIdle())
        PlayMP3_Buf(m_pSound->data, m_pSound->len, 0, 9999, 0);
}

void DMPlayWnd::StartFlash()
{
    qApp->processEvents();
}

void DMPlayWnd::customEvent(QCustomEvent *e)
{
    if (e->type() == PlayFlashEvent::Id) {
        QPixmap pix = ((PlayFlashEvent *)e)->m_pix;
        bitBlt(this, 2, 2, &pix);
    }
}

bool DMPlayWnd::event(QEvent *e)
{
    return QWidget::event(e);
}

void DMPlayWnd::timerEvent(QTimerEvent *e)
{
    if (m_videoTimer == e->timerId())
        PlayVideo();
    else if (e->timerId() == m_audioTimer)
        PlayAudio();
    else if (e->timerId() == m_flashTimer)
        StartFlash();
}

void DMPlayWnd::PushOnePicStruct(char *data, unsigned int len)
{
    m_pTmp_node = (DMPic *)malloc(sizeof(DMPic));
    if (!m_pTmp_node) {
        printf("=========DMPlayWnd::PushOnePicStruct 内存申请失败!=============\n");
        return;
    }
    if (!m_pHead_node) {
        m_pHead_node = m_pCur_node = m_pTmp_node;
        m_pHead_node->prev = 0;
        m_pHead_node->index = 0;
    } else {
        m_pCur_node->next = m_pTmp_node;
        m_pCur_node->next->prev = m_pCur_node;
        m_pCur_node->next->index = m_pCur_node->index + 1;
        m_pCur_node = m_pCur_node->next;
    }
    m_pCur_node->next = 0;
    m_pCur_node->len = len;
    m_pCur_node->data = (char *)malloc(len + 1);
    if (!m_pCur_node->data) {
        printf("=========DMPlayWnd::PushOnePicStruct 内存申请失败!=============\n");
        return;
    }
    memset(m_pCur_node->data, 0, len + 1);
    memcpy(m_pCur_node->data, data, len);
}

void DMPlayWnd::FreePicStruct()
{
    if (m_pHead_node) {
        m_pCur_node = m_pHead_node;
        while (m_pCur_node) {
            m_pTmp_node = m_pCur_node->next;
            free(m_pCur_node->data);
            m_pCur_node->data = 0;
            free(m_pCur_node);
            m_pCur_node = m_pTmp_node;
        }
        m_pHead_node = 0;
    }
}

void DMPlayWnd::paintEvent(QPaintEvent *)
{
}
