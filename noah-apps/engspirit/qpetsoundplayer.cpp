/*
 * qpetsoundplayer.cpp: QPetSoundPlayer (vendor TU 0x61eac0..0x61f004).
 *
 * The source order (PlaySound(const char*) before RepeatPlaySound) is chosen
 * so that GCC 4.1's cgraph output order matches the vendor's addresses.
 *
 * Vendor quirk: a relative file name is appended to the 36-byte sound
 * directory in a 256-byte buffer with strcat, without a length check.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <string.h>
#include <qwidget.h>

#include "qpetsoundplayer.h"
#include "pecommon.h"
#include "sysset.h"

const char *QPetSoundPlayer::s_arrMp3Name[17] = {
    "小游戏——答错音效.mp3",
    "小游戏——答对音效.mp3",
    "小游戏——竞技场胜利音效.mp3",
    "小游戏——竞技场失败音效.mp3",
    "小游戏——体育课胜利音效.mp3",
    "小游戏——体育课失败音效.mp3",
    "小游戏——文化课胜利音效.mp3",
    "小游戏——文化课失败音效.mp3",
    "小游戏——艺术课胜利音效.mp3",
    "小游戏——艺术课失败音效.mp3",
    "小游戏动作音效——进篮.mp3",
    "小游戏动作音效——枪击 1.mp3",
    "小游戏动作音效——枪击 2.mp3",
    "小游戏动作音效——投出篮外.mp3",
    "小游戏动作音效——橡皮擦.mp3",
    "战斗胜利音效.mp3",
    "战斗失败音效.mp3",
};

bool QPetSoundPlayer::IsIdle()
{
    puts("QPetSoundPlayer::IsIdle()!");
    return IsMp3OnIdle();
}

void QPetSoundPlayer::StopPlay()
{
    puts("QPetSoundPlayer::StopPlay()");
    if (!IsMp3OnIdle())
        StopMp3();
}

void QPetSoundPlayer::PlaySound(const char *file, bool check_env)
{
    char path[256];

    if (check_env && G_sys_env.sound_flag == 0)
        return;
    if (file == NULL || *file == '\0') {
        puts("Error QPetSoundPlayer::PlaySound(NULL)");
        return;
    }
    printf("Play Mp3: %s\n", file);
    if (!IsMp3OnIdle())
        StopMp3();
    if (*file == '/') {
        playmp3(NOAH_PATH_C( file ));
    } else {
        strcpy(path, "/mnt/UsrDisk/学习/宠物创世纪/sound/");
        strcat(path, file);
        playmp3(NOAH_PATH_C( path ));
    }
}

void QPetSoundPlayer::RepeatPlaySound(const char *file, int repeat, bool check_env)
{
    char path[256];

    if (check_env && G_sys_env.sound_flag == 0)
        return;
    if (file == NULL || *file == '\0') {
        puts("Error QPetSoundPlayer::RepeatPlaySound(NULL)");
        return;
    }
    printf("Repeat Play Mp3 :%s\n", file);
    if (!IsMp3OnIdle())
        StopMp3();
    if (*file == '/') {
        repeatPlaymp3(NOAH_PATH_C( file ), repeat);
    } else {
        strcpy(path, "/mnt/UsrDisk/学习/宠物创世纪/sound/");
        strcat(path, file);
        repeatPlaymp3(NOAH_PATH_C( path ), repeat);
    }
}

void QPetSoundPlayer::PlaySound(int index, bool check_env)
{
    if (index < 0 || index > 16) {
        puts("QPetSoundPlayer::PlaySound() index error!");
        return;
    }
    PlaySound(s_arrMp3Name[index], check_env);
}
