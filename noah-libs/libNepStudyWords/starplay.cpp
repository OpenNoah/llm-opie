/*
 * starplay.cpp: "star war" itself. Up to three words come from the right, a missile and the
 * meaning behind it; the word has to be typed before it is there.
 */
#include "studywords.h"

extern "C" {
NM_TIMER hStarsWar;
NM_TIMER hPrompt;
NM_BOOL bStarsWarFirstEntry = NM_TRUE;
unsigned short uTimeInterval[3] = { 600, 400, 200 };    /* by level */
char acInputWords[258];             /* what has been typed */
char acInputPromp[2];               /* the cursor, shown or not */
unsigned short uiPrompState;        /* where it is */
NM_LONG iImeCurStation;             /* the key pressed last */
NM_BOOL bTopStart;                  /* the rows in use */
NM_BOOL bMidStart;
NM_BOOL bBotStart;
}

static T_Missile s_tTop = { 0 };
static T_Missile s_tMid = { 0 };
static T_Missile s_tBot = { 0 };
static NM_BOOL s_bBotPassed = NM_FALSE;
static NM_BOOL s_bTopStarted = NM_FALSE;
static NM_RECT s_rcLife = { 0 };            /* the bar; it gets shorter with each word missed */
static float s_fLife = 0;
static float s_fLifeStep = 0;

static const char s_acBack[5][40] = {
    "fkzz_bkg_01.png", "fkzz_bkg_02.png", "fkzz_bkg_03.png", "fkzz_bkg_04.png", "fkzz_bkg_05.png"
};

#ifdef NOAH_HOST_PORT
#define SW_INPUT_ROOM if (strlen(acInputWords) > sizeof(acInputWords) - 3) return 0;
#else
#define SW_INPUT_ROOM
#endif

#define SW_INSERT(c) \
    SW_INPUT_ROOM \
    if (uiPrompState == strlen(acInputWords)) { \
        strcat(acInputWords, c); \
    } else { \
        strcpy(rest, acInputWords + uiPrompState); \
        strcpy(acInputWords + uiPrompState, c); \
        strcpy(&acInputWords[uiPrompState + 1], rest); \
    } \
    uiPrompState++;

static NM_LONG SW_MoveMissile(T_Missile *missile, NM_LONG row);
static NM_LONG SW_DrawMissile(QPainter *dc, T_Missile *missile, NM_LONG row);

NM_LONG GM_InitRes(QWidget *hwnd)
{
    NM_LONG removed = 0;
    bStarsWarFirstEntry = NM_TRUE;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    NM_RECT rcArea = { 0, 30, 320, 54 };
    NM_RECT rcArea2 = { 0, 70, 320, 94 };
    NM_RECT rcArea3 = { 0, 110, 320, 134 };
    NM_RECT rcLife = { 230, 13, 260, 23 };
    if (!env->byMenu) {
        rcLife.top -= 5;
        rcLife.bottom = rcLife.top + 10;
    }
    FreeQueueList();
    NM_InitGlobalData(hwnd, &removed);
    memcpy(&s_rcLife, &rcLife, sizeof(NM_RECT));
    memset(acInputWords, 0, sizeof(acInputWords));
    memset(acInputPromp, 0, sizeof(acInputPromp));
    uiPrompState = 0;
    iImeCurStation = -1;
    env->left = env->words->index;
    env->left = (env->left - 1) / 2;
    env->left = env->left - removed;
    if (!env->left)
        return 0;
    s_fLifeStep = (float)(rcLife.right - rcLife.left) / env->left;
    s_fLife = rcLife.right;
    s_tTop.x = 320;
    s_tTop.y = 30;
    s_tTop.h = 16;
    s_tTop.w = 58;
    s_tTop.out = 0;
    s_tTop.rc = rcArea;
    s_tTop.formation = &g_tStarFormation;
    s_tMid.x = 320;
    s_tMid.y = 70;
    s_tMid.h = 16;
    s_tMid.w = 58;
    s_tMid.out = 0;
    s_tMid.rc = rcArea2;
    s_tMid.formation = &g_tStarFormation;
    s_tBot.x = 320;
    s_tBot.y = 110;
    s_tBot.h = 16;
    s_tBot.w = 58;
    s_tBot.out = 0;
    s_tBot.rc = rcArea3;
    s_tBot.formation = &g_tStarFormation;
    bTopStart = NM_TRUE;
    bMidStart = NM_FALSE;
    bBotStart = NM_FALSE;
    StopVoice();
    return 1;
}

static NM_LONG SW_MoveMissile(T_Missile *missile, NM_LONG row)
{
    NM_LONG width = 0;
    NM_BOOL started = NM_TRUE;
    if (!missile || row < 0)
        return 0;
    switch (row) {
    case 1:
        width = missile->formation->top->word->width;
        started = bTopStart;
        break;
    case 2:
        width = missile->formation->mid->word->width;
        started = bMidStart;
        break;
    case 3:
        width = missile->formation->bot->word->width;
        started = bBotStart;
    }
    if (!started)
        return 1;
    if (!width)
        return 1;
    width += 58;
    if (missile->x + width > 0) {
        missile->x -= 5;
    } else {
        missile->out++;
        missile->x = 320;
    }
    return 1;
}

/* The keys on the picture, by their number for InputKey(). */

void SWOnPromtTime(void *arg)
{
    if (!strcmp(acInputPromp, "|")) {
        acInputPromp[0] = 0;
        return;
    }
    strcpy(acInputPromp, "|");
}

static NM_LONG SW_DrawMissile(QPainter *dc, T_Missile *missile, NM_LONG row)
{
    NM_RECT rcArea = { 0, 0, 0, 0 };
    NM_RECT rcArea2 = { 0, 0, 0, 0 };
    NM_LONG width = 0;
    char *mean = 0;
    NM_BOOL started = NM_FALSE;
    if (!missile)
        return 0;
    rcArea.left = missile->x;
    rcArea.top = missile->y;
    rcArea.right = missile->x + 58;
    rcArea.bottom = missile->y + 16;
    switch (row) {
    case 1:
        width = missile->formation->top->word->width;
        mean = missile->formation->top->word->mean;
        started = bTopStart;
        break;
    case 2:
        width = missile->formation->mid->word->width;
        mean = missile->formation->mid->word->mean;
        started = bMidStart;
        break;
    case 3:
        width = missile->formation->bot->word->width;
        mean = missile->formation->bot->word->mean;
        started = bBotStart;
    }
    if (!mean[0] || !width || !started)
        return 1;
    rcArea2.left = rcArea.right;
    rcArea2.top = rcArea.top;
    rcArea2.bottom = missile->rc.bottom;
    rcArea2.right = 320;
    NM_FillBoxWithBitmap(dc, rcArea.left, rcArea.top, rcArea.right - rcArea.left,
        rcArea.bottom - rcArea.top, pMissilePic);
    NM_DrawText(dc, mean, -1, &rcArea2, 9);
    return 1;
}

NM_LONG DrawGameplayWindow(QWidget *hwnd, QPainter *dc, NM_LPARAM lParam)
{
    QRgb color;
    QPainter *dc2 = pStarsWarMemDC;
    int fit = 0;
    NM_SIZE size = { 0, 0 };
    char line[258] = { 0 };
    char before[258] = { 0 };
    char after[258] = { 0 };
    NM_RECT rects[37];
    char text[20] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    NM_RECT rcLabel = { 1, 140, 61, 160 };
    NM_RECT rcInput = { 0 };
    rcInput.right = 316;
    rcInput.left = rcLabel.right;
    rcInput.top = rcLabel.top;
    rcInput.bottom = rcLabel.bottom;
    CTRL_TR(text, "input")
    if (bStarsWarFirstEntry) {
        unsigned char back = 0;
        unsigned char name[60] = { 0 };
        NM_LONG ret = 0;
        back = NM_GetGlbBgPicID();
        strcpy((char *)name, s_acBack[back]);
        pBackGroudPic = new QPixmap;
        ret = InitBgPicture(pBackGroudPic, name);
    }
    NM_FillBoxWithBitmap(dc2, 0, 0, 320, 240, pBackGroudPic);
    NM_FillBoxWithBitmap(dc2, 2, 177, 316, 63, pImeBkPic);
    if (iImeCurStation >= 0) {
        GameInitImeangle(rects);
        dc2->drawPixmap(rects[iImeCurStation].left + 2, rects[iImeCurStation].top + 177,
            *pImeClkBkPic,
                        rects[iImeCurStation].left, rects[iImeCurStation].top,
                        rects[iImeCurStation].right - rects[iImeCurStation].left,
                        rects[iImeCurStation].bottom - rects[iImeCurStation].top);
    }
    GamesShowGameTitle(dc2);
    GamesShowGameTitleCount(dc2);
    if (!env->byMenu) {
        NM_Rectangle(dc2, 230, 8, 260, 18);
    } else {
        NM_Rectangle(dc2, 230, 13, 260, 23);
    }
    color = NM_SetBrushColor(dc2, NM_RGB2Pixel(dc2, 255, 0, 0));
    NM_FillBox(dc2, s_rcLife.left, s_rcLife.top, s_rcLife.right - s_rcLife.left,
        s_rcLife.bottom - s_rcLife.top);
    NM_SetBrushColor(dc2, color);
    NM_FillBoxWithBitmap(dc2, 1, 110, 27, 28, pBarrierPic);
    NM_DrawText(dc2, text, -1, &rcLabel, 9);
    strncpy(before, acInputWords, uiPrompState);
    strcpy(after, uiPrompState + acInputWords);
    if (acInputPromp[0]) {
        sprintf(line, "%s%s%s", before, acInputPromp, after);
        NM_DrawText(dc2, line, -1, &rcInput, 1033);
    } else {
        strcpy(line, before);
        strcat(line, "|");
        NM_GetTextExtentPoint(dc2, line, strlen(line), 0x7fffffff, &fit, 0, 0, &size);
        NM_DrawText(dc2, before, -1, &rcInput, 1033);
        rcInput.left += size.cx;
        NM_DrawText(dc2, after, -1, &rcInput, 1033);
    }
    SW_DrawMissile(dc2, &s_tTop, 1);
    SW_DrawMissile(dc2, &s_tMid, 2);
    SW_DrawMissile(dc2, &s_tBot, 3);
    NM_BitBlt(dc2, 0, 0, 320, 240, dc, 0, 0, 0);
    if (bStarsWarFirstEntry) {
        unsigned short time = 300;
        time = uTimeInterval[NM_GetGlbDiffculty() - 1];
        NM_Create_Timer(&hStarsWar, SWOnStarsWarTimer, hwnd, time, 1);
        NM_Create_Timer(&hPrompt, SWOnPromtTime, hwnd, 500, 1);
        bStarsWarFirstEntry = NM_FALSE;
    }
    return 1;
}

NM_LONG GameKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    char *p = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    StopVoice();
    switch (wParam) {
    case CTRL_KEY_OK:
        if (bTopStart && s_tTop.formation->top->word->width) {
            p = s_tTop.formation->top->word->word;
            while (*p) {
                if (*p >= 'A' && *p <= 'Z')
                    *p = *p + 32;
                p++;
            }
            if (acInputWords[0] && !strcmp(s_tTop.formation->top->word->word, acInputWords)) {
                memset(acInputWords, 0, sizeof(acInputWords));
                uiPrompState = 0;
                PlayGameMissileHit();
                s_tTop.formation->top->word->width = 0;
                if (!s_tTop.formation->top) {
                    if (env->byMenu) {
                        SWStarsWarNoKeyDown();
                        env->state = SW_STATE_DICT;
                        GamesShowDictSel(g_StarsWarhdc, pStarsWarMemDC);
                    } else {
                        SWStarsWarStopKeyDown();
                    }
                }
                s_tTop.out = 1;
                s_tTop.x = 340;
                env->left--;
                break;
            }
        }
        if (bMidStart && s_tMid.formation->mid->word->width) {
            p = s_tMid.formation->mid->word->word;
            while (*p) {
                if (*p >= 'A' && *p <= 'Z')
                    *p = *p + 32;
                p++;
            }
            if (acInputWords[0] && !strcmp(s_tMid.formation->mid->word->word, acInputWords)) {
                memset(acInputWords, 0, sizeof(acInputWords));
                uiPrompState = 0;
                PlayGameMissileHit();
                s_tMid.formation->mid->word->width = 0;
                s_tMid.out = 0;
                s_tMid.x = 340;
                bMidStart = NM_FALSE;
                env->left--;
                break;
            }
        }
        if (bBotStart && s_tBot.formation->bot->word->width) {
            p = s_tBot.formation->bot->word->word;
            while (*p) {
                if (*p >= 'A' && *p <= 'Z')
                    *p = *p + 32;
                p++;
            }
            if (acInputWords[0] && !strcmp(s_tBot.formation->bot->word->word, acInputWords)) {
                memset(acInputWords, 0, sizeof(acInputWords));
                uiPrompState = 0;
                PlayGameMissileHit();
                s_tBot.formation->bot->word->width = 0;
                s_tBot.out = 0;
                s_tBot.x = 340;
                env->left--;
                bBotStart = NM_FALSE;
            }
        }
        break;
    case CTRL_KEY_LEFT:
        if (!uiPrompState)
            break;
        uiPrompState--;
        break;
    case CTRL_KEY_RIGHT:
        if (uiPrompState >= strlen(acInputWords))
            break;
        uiPrompState++;
        break;
    case 'A':
        InputKey(1);
        break;
    case 'B':
        InputKey(16);
        break;
    case 'C':
        InputKey(8);
        break;
    case 'D':
        InputKey(7);
        break;
    case 'E':
        InputKey(6);
        break;
    case 'F':
        InputKey(10);
        break;
    case 'G':
        InputKey(12);
        break;
    case 'H':
        InputKey(15);
        break;
    case 'I':
        InputKey(20);
        break;
    case 'J':
        InputKey(18);
        break;
    case 'K':
        InputKey(21);
        break;
    case 'L':
        InputKey(24);
        break;
    case 'M':
        InputKey(22);
        break;
    case 'N':
        InputKey(19);
        break;
    case 'O':
        InputKey(23);
        break;
    case 'P':
        InputKey(26);
        break;
    case 'Q':
        InputKey(0);
        break;
    case 'R':
        InputKey(9);
        break;
    case 'S':
        InputKey(4);
        break;
    case 'T':
        InputKey(11);
        break;
    case 'U':
        InputKey(17);
        break;
    case 'V':
        InputKey(13);
        break;
    case 'W':
        InputKey(3);
        break;
    case 'X':
        InputKey(5);
        break;
    case 'Y':
        InputKey(14);
        break;
    case 'Z':
        InputKey(2);
        break;
    case 32:
        InputKey(25);
        break;
    case 4099:
        InputKey(27);
        break;
    case 39:
        InputKey(28);
    }
    if (!env->left) {
        if (env->byMenu) {
            SWStarsWarNoKeyDown();
            env->state = SW_STATE_DICT;
            NM_SetBkMode(g_StarsWarhdc, 0);
            GamesShowDictSel(g_StarsWarhdc, pStarsWarMemDC);
        } else {
            SWStarsWarStopKeyDown();
        }
    }
    return 0;
}

NM_LONG GameplayWndProc(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_BOOL topStart;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    if (s_tTop.out > 0) {
        s_tTop.out = 0;
        s_tTop.x = 360;
        topStart = bTopStart;
        bTopStart = NM_FALSE;
        NM_AdjustStarSkyline(&bTopStart, &bMidStart, &bBotStart);
        if (s_tTop.formation->top == s_tMid.formation->mid &&
                s_tMid.formation->mid == s_tBot.formation->bot) {
            if (s_bBotPassed) {
                bTopStart = NM_TRUE;
                bBotStart = NM_FALSE;
                s_bBotPassed = NM_FALSE;
                s_bTopStarted = NM_TRUE;
            }
            if (topStart) {
                bTopStart = NM_FALSE;
                bMidStart = NM_TRUE;
                bBotStart = NM_FALSE;
                s_tTop.out = 0;
            }
        }
    }
    if (bTopStart) {
        SW_MoveMissile(&s_tTop, 1);
    } else {
        if (!s_bTopStarted)
            s_tTop.out = 1;
    }
    if (bMidStart) {
        SW_MoveMissile(&s_tMid, 2);
        if (s_tMid.out > 0) {
            s_tMid.out = 0;
            bMidStart = NM_FALSE;
            s_tMid.x = 320;
            topStart = bTopStart;
            NM_AdjustStarSkyline(&bTopStart, &bMidStart, &bBotStart);
            if (!topStart && topStart != bTopStart)
                s_tTop.out = 0;
        }
    }
    if (bBotStart) {
        SW_MoveMissile(&s_tBot, 3);
        if (s_tBot.x < 28) {
            if (s_rcLife.right > s_rcLife.left) {
                s_fLife -= s_fLifeStep;
                s_rcLife.right = s_fLife - (NM_LONG)s_fLife > 0.5f ? (NM_LONG)s_fLife + 1 : (NM_LONG)s_fLife;
                s_tBot.x = 340;
                if (s_rcLife.left >= s_rcLife.right) {
                    if (env->byMenu) {
                        SWStarsWarNoKeyDown();
                        NM_SetBkMode(g_StarsWarhdc, 0);
                        env->state = SW_STATE_DICT;
                        GamesShowDictSel(g_StarsWarhdc, pStarsWarMemDC);
                    } else {
                        SWStarsWarStopKeyDown();
                    }
                    return 0;
                }
            }
            if (!bTopStart && !bMidStart) {
                s_tTop.out = 1;
                s_bBotPassed = NM_TRUE;
            }
            bBotStart = NM_FALSE;
        }
    }
    DrawGameplayWindow(hwnd, g_StarsWarhdc, 0);
    return 0;
}
