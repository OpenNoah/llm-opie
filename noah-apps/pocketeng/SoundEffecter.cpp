#include "SoundEffecter.h"

#include <stdio.h>

#include "PLCommon.h"

#ifdef __mips__
// Vendor bug: declared without the second parameter (loop), which is then left over from something else
extern "C" {
int InitPlayWAV(void);
int PlayWAVFile(const char *name);
int StopPlayWAV(void);
int PausePlayWAV(void);
int ContinuePlayWAV(void);
int DestroyPlayWAV(void);
int IsPlayWAVOnIdle(void);
}
#else
#include <librecorder.h>
#define PlayWAVFile(name) PlayWAVFile(name, 0)
#endif

SoundEffecter *gSoundEffecter;

SoundEffecter::SoundEffecter()
    : m_ready(false)
{
    gSoundEffecter = this;
    if (InitPlayWAV() >= 0)
        m_ready = true;
}

SoundEffecter::~SoundEffecter()
{
    printf("%s\n", __PRETTY_FUNCTION__);
    if (m_ready) {
        if (!IsPlayWAVOnIdle())
            StopPlayWAV();
        DestroyPlayWAV();
    }
}

void SoundEffecter::penSound()
{
    if (!m_ready)
        return;
    if (IsPlayWAVOnIdle())
        PlayWAVFile(PL_PIC "pen_moving.wav");
    else
        ContinuePlayWAV();
}

void SoundEffecter::penDown()
{
    if (m_ready && IsPlayWAVOnIdle())
        PlayWAVFile(PL_PIC "pen_down.wav");
}

void SoundEffecter::cancelPenSound()
{
    if (!IsPlayWAVOnIdle())
        PausePlayWAV();
}
