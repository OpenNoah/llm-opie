/*
 * sound.cpp: the sounds of the games, mp3 files in data/recitegames_sounds.
 */
#include "studywords.h"

extern "C" {
char acDir[100];                        /* the file being played */
}

/* The player is started anew, acDir is the file; or the function ends. */
#define SW_SOUND(name) \
    StopVoice(); \
    DestroyMp3(); \
    if (!InitMp3()) \
        return 0; \
    mp3_set_volume(NM_GetVolume()); \
    NM_InitVolume(1); \
    memset(acDir, 0, sizeof(acDir)); \
    strcpy(acDir, getenv("OPIEDIR")); \
    strcat(acDir, "/data/recitegames_sounds/"); \
    strcat(acDir, name);

#define SW_PLAY(name, len) \
{ \
    SW_SOUND(name) \
    PlayMp3File(acDir, 0, len, 0); \
    return 1; \
}

#ifdef NOAH_HOST_PORT
#define SW_NO_FILE(fp) if (!fp) return 0;
#else
#define SW_NO_FILE(fp)
#endif

/* A short one, out of memory; returns at its end. Vendor: a file that is missing is not
 * noticed. */
#define SW_PLAY_BUF(name, len, us) \
{ \
    FILE *fp = 0; \
    unsigned char *buf = 0; \
    SW_SOUND(name) \
    fp = fopen(acDir, "rb"); \
    SW_NO_FILE(fp) \
    fseek(fp, 0, SEEK_SET); \
    buf = (unsigned char *)malloc(len + 1); \
    memset(buf, 0, len + 1); \
    fread(buf, len, 1, fp); \
    fclose(fp); \
    fp = 0; \
    PlayMP3_Buf(buf, len, 0, 9000, 0); \
    while (!IsMp3OnIdle()) \
        usleep(us); \
    if (buf) { \
        free(buf); \
        buf = 0; \
    } \
    return 1; \
}

NM_LONG PlayGameBgMusic()
SW_PLAY("Mp3_BG1.mp3", 37512)

NM_LONG PlayCheerMusic()
SW_PLAY("Mp3_Cheering1.mp3", 17032)

NM_LONG PlayGameLineDown()
SW_PLAY_BUF("Mp3_ChessEat.mp3", 940, 5000)

NM_LONG PlayGameFailMusic()
SW_PLAY("Mp3_Fail1.mp3", 4284)

NM_LONG PlayGameQLookSelect()
SW_PLAY_BUF("Mp3_ChessRe.mp3", 2403, 50000)

NM_LONG PlayGameContinueMusic()
SW_PLAY("Mp3_GameContinue1.mp3", 5851)

NM_LONG PlayGameStartMusic()
SW_PLAY("Mp3_GameStart1.mp3", 22570)

NM_LONG PlayGameHappyMusic()
SW_PLAY("Mp3_Happy1.mp3", 12957)

NM_LONG PlayGameSmashEgg()
SW_PLAY_BUF("Mp3_BallWall.mp3", 1045, 50000)

NM_LONG PlayGameNewProblem()
SW_PLAY("Mp3_NewProblem.mp3", 5760)

void StopVoice()
{
    NM_TerminataVolume();
    StopMp3();
}

NM_LONG GamePauseMp3Play()
{
    if (!IsMp3OnIdle()) {
        PauseMp3Play();
        return 1;
    }
    return 1;
}

NM_LONG PlayGameMissileMiss()
{
    return PlayGameSmashEgg();
}

NM_LONG GameContinueMp3Play()
{
    if (!IsMp3OnIdle()) {
        ContinueMp3Play();
        return 1;
    }
    return 1;
}

NM_LONG PlayGameMissileHit()
SW_PLAY("Mp3_Bomb1.mp3", 6686)

NM_LONG PlayGameHappy3Music()
SW_PLAY("Mp3_Happy3.mp3", 5472)
