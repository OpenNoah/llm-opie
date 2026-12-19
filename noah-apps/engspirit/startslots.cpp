/*
 * startslots.cpp: a small vendor TU (0x5ebfe0..0x5ec32c) with a few slots of
 * the startwin.h classes and the movie/help globals. It includes <iostream>
 * (its static initialiser constructs only the ios_base::Init object).
 * .bss: the globals sit at 0x73ac70..0x73ac85, in reverse definition order.
 */
#include <iostream>
#include "startwin.h"
#include "pecommon.h"

bool G_avi_playing;
bool G_help_flag;
PlayMp4MediaFileA_t p_PlayMp4MediaFileA;
InitMp4Media_t p_InitMp4Media;
StopMp4Media_t p_StopMp4Media;
DestroyMp4Media_t p_DestroyMp4Media;
IsMp4OnIdle_t p_IsMp4OnIdle;

void T_start_win::destroyMe()
{
}

void T_help::btn_quit()
{
    delete this;
}

void T_head_movie::timerOutDone()
{
    if (p_IsMp4OnIdle())
        delete this;
}

void T_head_movie::destroyMe()
{
    delete this;
}

void T_head_movie::mousePressEvent(QMouseEvent *)
{
}

void T_empty_win::paintEvent(QPaintEvent *)
{
}
