/*
 * qpetsoundplayer.h: sound effects through libmadplayer (vendor TU
 * 0x61eac0..0x61f004; s_arrMp3Name at .data 0x722950).
 */
#ifndef QPETSOUNDPLAYER_H
#define QPETSOUNDPLAYER_H

/* Only static members; never instantiated. */
class QPetSoundPlayer
{
public:
    static bool IsIdle();
    static void StopPlay();
    /* file: absolute path, or a name under the game's sound directory.
     * check_env: play only if the sound setting (G_sys_env) is on. */
    static void RepeatPlaySound(const char *file, int repeat, bool check_env);
    static void PlaySound(const char *file, bool check_env);
    /* index 0..16 into s_arrMp3Name */
    static void PlaySound(int index, bool check_env);

    static const char *s_arrMp3Name[17];
};

#endif
