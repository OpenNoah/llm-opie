/*
 * animate.cpp: the animations at the end of a game.
 */
#include "studywords.h"

/* kind: all right, passed, failed */
static const char s_acAnimate[12][3][40] = {
    { "game_perfect1.JPG", "game_success1.JPG", "game_failure1.JPG" },
    { "game_perfect2.JPG", "game_success2.JPG", "game_failure2.JPG" },
    { "game_perfect3.JPG", "game_success3.JPG", "game_failure3.JPG" },
    { "game_perfect4.JPG", "game_success4.JPG", "game_failure4.JPG" },
    { "game_perfect5.JPG", "game_success5.JPG", "game_failure5.JPG" },
    { "game_perfect6.JPG", "game_success6.JPG", "game_failure6.JPG" },
    { "game_perfect7.JPG", "game_success7.JPG", "game_failure7.JPG" },
    { "game_perfect8.JPG", "game_success8.JPG", "game_failure8.JPG" },
    { "game_perfect9.JPG", "game_success9.JPG", "game_failure9.JPG" },
    { "game_perfect10.JPG", "game_success10.JPG", "game_failure10.JPG" },
    { "game_perfect11.JPG", "game_success11.JPG", "game_failure11.JPG" },
    { "game_perfect12.JPG", "game_success12.JPG", "game_failure12.JPG" }
};

/* Until a key is pressed or the animation has gone round. Vendor: goes on with the freed list if a
 * picture is missing. */
NM_LONG DisplayAnimate(QWidget *hwnd, QPixmap **pic, NM_LONG kind)
{
    NM_LONG i = 0;
    NM_LONG rounds = 0;
    tagAnimateFrame *first = 0;
    tagAnimateFrame *frame = 0;
    tagAnimateFrame *cur = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    if (!hwnd || kind < 0 || kind >= 3)
        return 0;
    i = 0;
    while (i < 12) {
        frame = new tagAnimateFrame;
        if (!frame)
            FreeAnimateRes(first);
        if (InitBgPicture(&frame->pic, (unsigned char *)s_acAnimate[i][kind]) == 0)
#ifdef NOAH_HOST_PORT
            printf("no %s\n", s_acAnimate[i][kind]);       /* an empty picture */
#else
            FreeAnimateRes(first);
#endif
        if (!first) {
            first = frame;
            cur = first;
            cur->next = 0;
        } else {
            cur->next = frame;
            cur = cur->next;
            cur->next = 0;
        }
        i++;
    }
    cur->next = first;
    cur = first;
    while (1) {
        *pic = &cur->pic;
        if (NM_PeekMessage(&msg) == 0) {
            if (msg.message == NM_MSG_KEYDOWN) {
                NM_GetMessage(&msg);
                break;
            }
            if (msg.message == NM_MSG_LBUTTONDOWN) {
                NM_GetMessage(&msg);
                break;
            }
        }
        NM_NeplayerProcess();
        SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, kind);
        usleep(100000);
        cur = cur->next;
        if (first == cur)
            rounds++;
        if (rounds == 2)
            break;
    }
    StopVoice();
    FreeAnimateRes(first);
    first = 0;
    return 1;
}
