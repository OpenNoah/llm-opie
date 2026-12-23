/*
 * lineplay.cpp: "word line" itself: five words on the left, five meanings on the right, a
 * line for each pair chosen.
 */
#include "studywords.h"

/* where a word or a meaning is; the line begins at pt */
typedef struct T_MatchShow {
    char *text;
    NM_RECT *rc;
    NM_POINT *pt;
} T_MatchShow;

typedef struct T_Match {
    NM_LONG id;                 /* of its meaning */
    NM_LONG link;               /* the meaning chosen, -1: none */
    NM_BOOL sel;
    T_MatchShow *show;
} T_Match;

extern "C" {
QPixmap *pbmpAnimatePic;
}

static NM_RECT s_atWordRect[5] = {
    { 0, 49, 80, 67 }, { 0, 71, 80, 89 }, { 0, 93, 80, 111 }, { 0, 115, 80, 133 }, { 0, 137, 80,
        155 }
};
static NM_POINT s_atWordPoint[5] = { { 80, 58 }, { 80, 80 }, { 80, 102 }, { 80, 124 }, { 80,
    146 } };
static NM_RECT s_atMeanRect[5] = {
    { 150, 49, 320, 67 }, { 150, 71, 320, 89 }, { 150, 93, 320, 111 }, { 150, 115, 320, 133 },
    { 150, 137, 320, 155 }
};
static NM_POINT s_atMeanPoint[5] = { { 150, 58 }, { 150, 80 }, { 150, 102 }, { 150, 124 }, { 150,
    146 } };
static NM_RECT *s_aptWordRect[5] = {
    &s_atWordRect[0], &s_atWordRect[1], &s_atWordRect[2], &s_atWordRect[3], &s_atWordRect[4]
};
static NM_POINT *s_aptWordPoint[5] = {
    &s_atWordPoint[0], &s_atWordPoint[1], &s_atWordPoint[2], &s_atWordPoint[3], &s_atWordPoint[4]
};
static NM_RECT *s_aptMeanRect[5] = {
    &s_atMeanRect[0], &s_atMeanRect[1], &s_atMeanRect[2], &s_atMeanRect[3], &s_atMeanRect[4]
};
static NM_POINT *s_aptMeanPoint[5] = {
    &s_atMeanPoint[0], &s_atMeanPoint[1], &s_atMeanPoint[2], &s_atMeanPoint[3], &s_atMeanPoint[4]
};

static struct {
    short cur;                      /* high byte: word, low byte: meaning, 255: at the words */
    NM_LONG left;                   /* pairs to be chosen */
    NM_LONG right;
} s_tState = { 0 };
static T_Match s_atWord[5] = { 0 };
static NM_LONG s_nCount = 0;        /* of words on the screen */
static T_Match s_atMean[5] = { 0 };
static NM_BOOL s_bAnswer = NM_FALSE;       /* the right lines are shown */
static NM_BOOL s_bAnimate = NM_FALSE;
static NM_LONG s_nRest = 0;         /* words still to come */

static const char s_acBack[5][60] = {
    "ws_game_back1.png", "ws_game_back2.png", "ws_game_back3.png", "ws_game_back4.png",
        "ws_game_back5.png"
};

static NM_LONG WM_DrawLines(QPainter *dc);
static NM_LONG WM_Clear();

static NM_LONG WM_Clear()
{
    NM_LONG i = 0;
    i = 0;
    while (i < s_nCount) {
        s_atWord[i].link = -1;
        memset(s_atWord[i].show->text, 0, strlen(s_atWord[i].show->text));
        s_atMean[i].link = -1;
        memset(s_atMean[i].show->text, 0, strlen(s_atMean[i].show->text));
        i++;
    }
    return 1;
}

void ReleaseScrStruct()
{
    NM_LONG i = 0;
    i = 0;
    while (i < 5) {
        if (s_atWord[i].show) {
            free(s_atWord[i].show);
            s_atWord[i].show = 0;
        }
        if (s_atMean[i].show) {
            free(s_atMean[i].show);
            s_atMean[i].show = 0;
        }
        i++;
    }
}

static NM_LONG WM_DrawLines(QPainter *dc)
{
    NM_POINT *pt;
    NM_LONG i = 0;
    if (!dc)
        return 0;
    if (!s_bAnswer) {
        i = 0;
        while (i < s_nCount) {
            if ((s_atWord[i].sel && s_atWord[i].link > -1) || s_atWord[i].link > -1) {
                pt = s_atWord[i].show->pt;
                NM_MoveTo(dc, pt->x, pt->y);
                pt = s_atMean[s_atWord[i].link].show->pt;
                NM_LineTo(dc, pt->x, pt->y);
            }
            i++;
        }
        return 1;
    }
    i = 0;
    while (i < s_nCount) {
        pt = s_atWord[i].show->pt;
        NM_MoveTo(dc, pt->x, pt->y);
        pt = s_atMean[s_atWord[i].id].show->pt;
        NM_LineTo(dc, pt->x, pt->y);
        i++;
    }
    return 1;
}

NM_LONG WMGM_InitRes()
{
    NM_LONG i = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    s_bAnswer = NM_FALSE;
    env->done = 1;
    s_nRest = env->words->index;
    s_nRest = (s_nRest - 1) / 2;
    env->total = s_nRest;
    ReleaseScrStruct();
    if (ptHeadWordList) {
        FreeMyWordList(ptHeadWordList);
        ptHeadWordList = 0;
    }
    s_nCount = s_nRest > 5 ? 5 : s_nRest;
    if (GetNextGroupLemma(env->done * 5 - 5, &s_nRest) == 0)
        return 0;
    i = 0;
    while (i < 5) {
        s_atWord[i].show = (T_MatchShow *)malloc(sizeof(T_MatchShow));
        s_atWord[i].show->text = tDispUnit[i].word;
        s_atWord[i].show->rc = s_aptWordRect[i];
        s_atWord[i].show->pt = s_aptWordPoint[i];
        s_atWord[i].id = tDispUnit[i].id;
        s_atWord[i].link = -1;
        s_atWord[i].sel = NM_FALSE;
        s_atMean[i].show = (T_MatchShow *)malloc(sizeof(T_MatchShow));
        s_atMean[i].show->text = tDispUnit[i].mean;
        s_atMean[i].show->rc = s_aptMeanRect[i];
        s_atMean[i].show->pt = s_aptMeanPoint[i];
        s_atMean[i].id = tDispUnit[i].id;
        s_atMean[i].link = -1;
        s_atMean[i].sel = NM_FALSE;
        i++;
    }
    s_atWord[0].sel = NM_TRUE;
    s_tState.cur = 255;
    s_tState.left = s_nCount;
    s_tState.right = 0;
    StopVoice();
    return 1;
}

NM_LONG StasticResult(QWidget *hwnd)
{
    NM_LONG i = 0;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    if (s_tState.right < s_nCount) {
        s_bAnimate = NM_TRUE;
        DisplayAnimate(hwnd, &pbmpAnimatePic, 2);
        s_bAnimate = NM_FALSE;
        s_bAnswer = NM_TRUE;
        WMDrawGameplayWindow(hwnd, g_WordLinehdc, 0);
        while (1) {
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
        }
        s_bAnswer = NM_FALSE;
    } else {
        s_bAnimate = NM_TRUE;
        DisplayAnimate(hwnd, &pbmpAnimatePic, 0);
        s_bAnimate = NM_FALSE;
    }
    WM_Clear();
    s_nCount = s_nRest > 5 ? 5 : s_nRest;
    s_tState.cur = 255;
    s_tState.left = s_nCount;
    s_tState.right = 0;
    s_atWord[0].sel = NM_TRUE;
    s_atWord[1].sel = NM_FALSE;
    s_atWord[2].sel = NM_FALSE;
    s_atWord[3].sel = NM_FALSE;
    s_atWord[4].sel = NM_FALSE;
    s_atMean[0].sel = NM_FALSE;
    s_atMean[1].sel = NM_FALSE;
    s_atMean[2].sel = NM_FALSE;
    s_atMean[3].sel = NM_FALSE;
    s_atMean[4].sel = NM_FALSE;
    env->done++;
    if (GetNextGroupLemma(env->done * 5 - 5, &s_nRest) == 0) {
        if (env->byMenu) {
            env->right = 0;
            env->state = SW_STATE_DICT;
            GamesShowDictSel(pWordMatchMemDC, g_WordLinehdc);
        } else {
            env->quit = NM_TRUE;
        }
        return 1;
    }
    i = 0;
    while (i < s_nCount) {
        s_atWord[i].id = tDispUnit[i].id;
        i++;
    }
    return 1;
}

NM_LONG WMDrawGameplayWindow(QWidget *hwnd, QPainter *dc, NM_LPARAM lParam)
{
    QRgb brush;
    QRgb color;
    NM_LONG word = 0;
    NM_LONG mean = 0;
    unsigned char back = 1;
    NM_RECT *rc = 0;
    NM_LONG i = 0;
    QPainter *dc2 = 0;
    char name[60] = { 0 };
    NM_RECT rcTitle = { 1, 1, 321, 29 };
    NM_RECT rcText = { 0, 175, 320, 230 };
    unsigned char text[20] = { 0 };
    NM_LONG ret = 0;
    QPixmap pic;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    dc2 = pWordMatchMemDC;
    back = NM_GetGlbBgPicID();
    strcpy(name, s_acBack[back]);
    ret = InitBgPicture(&pic, (unsigned char *)name);
    NM_FillBoxWithBitmap(dc2, 0, 0, 320, 240, &pic);
    GamesShowGameTitle(dc2);
    GamesShowGameTitleCount(dc2);
    if (s_bAnswer) {
        color = NM_SetTextColor(dc2, NM_RGB2Pixel(dc2, 255, 0, 0));
        CTRL_TR((char *)text, "Answer")
        rcTitle.top += 29;
        rcTitle.bottom += 26;
        NM_DrawText(dc2, (char *)text, -1, &rcTitle, 12);
        NM_SetTextColor(dc2, color);
    }
    i = 0;
    while (i < s_nCount) {
        if (s_atWord[i].sel) {
            brush = NM_SetBrushColor(dc2, NM_RGB2Pixel(dc2, 127, 127, 0));
            rc = s_atWord[i].show->rc;
            NM_FillBox(dc2, rc->left, rc->top, rc->right - rc->left, rc->bottom - rc->top);
            color = NM_SetTextColor(dc2, NM_RGB2Pixel(dc2, 255, 255, 0));
            NM_DrawText(dc2, s_atWord[i].show->text, -1, s_atWord[i].show->rc, 1034);
            NM_SetBrushColor(dc2, brush);
            NM_SetTextColor(dc2, color);
        } else {
            NM_DrawText(dc2, s_atWord[i].show->text, -1, s_atWord[i].show->rc, 1034);
        }
        i++;
    }
    i = 0;
    while (i < s_nCount) {
        if (s_atMean[i].sel) {
            brush = NM_SetBrushColor(dc2, NM_RGB2Pixel(dc2, 127, 127, 127));
            rc = s_atMean[i].show->rc;
            NM_FillBox(dc2, rc->left, rc->top, rc->right - rc->left, rc->bottom - rc->top);
            color = NM_SetTextColor(dc2, NM_RGB2Pixel(dc2, 0, 255, 255));
            NM_DrawText(dc2, s_atMean[i].show->text, -1, s_atMean[i].show->rc, 1033);
            NM_SetBrushColor(dc2, brush);
            NM_SetTextColor(dc2, color);
        } else {
            NM_DrawText(dc2, s_atMean[i].show->text, -1, s_atMean[i].show->rc, 1033);
        }
        i++;
    }
    WM_DrawLines(dc2);
    NM_MoveTo(dc2, 0, rcText.top - 2);
    NM_LineTo(dc2, 320, rcText.top - 2);
    word = s_tState.cur >> 8;
    mean = s_tState.cur & 0xff;
    if ((char)mean == -1) {
        NM_DrawText(dc2, s_atWord[word].show->text, -1, &rcText, 1033);
    } else {
        NM_DrawText(dc2, s_atMean[mean].show->text, -1, &rcText, 1033);
    }
    if (s_bAnimate)
        NM_FillBoxWithBitmap(dc2, 135, 73, 55, 72, pbmpAnimatePic);
    NM_BitBlt(dc2, 0, 0, 320, 240, dc, 0, 0, 0);
    NM_UnloadBitmap(&pic);
    return 1;
}

NM_LONG WMGameplayProcLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam,
    NM_LPARAM lParam)
{
    short x = 0;
    short y = 0;
    short i = 0;
    short j = 0;
    NM_RECT *rc = 0;
    T_StudyWordEnv *env = 0;
    NM_RECT rcClose = { 300, 3, 319, 22 };
    x = lParam;
    y = (unsigned short)(lParam >> 16);
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom) {
        env->done = 0;
        env->right = 0;
        env->wrong = 0;
        env->cur = env->words->next;
        env->state = SW_STATE_SETTING;
        WMGameSetting(g_WordLinehdc, hwnd, wParam, lParam);
        return 1;
    }
    i = 0;
    while (i < s_nCount) {
        rc = s_atWord[i].show->rc;
        if (x >= rc->left && x <= rc->right && y >= rc->top && y <= rc->bottom) {
            s_atWord[i].sel = NM_TRUE;
            s_tState.cur = i << 8;
            s_tState.cur |= 0xff;
            j = 0;
            while (j < s_nCount) {
                if (j != i && s_atWord[j].sel)
                    s_atWord[j].sel = NM_FALSE;
                j++;
            }
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return 0;
        }
        i++;
    }
    i = 0;
    while (i < s_nCount) {
        rc = s_atMean[i].show->rc;
        if (x >= rc->left && x <= rc->right && y >= rc->top && y <= rc->bottom) {
            s_atMean[i].sel = NM_TRUE;
            j = 0;
            while (j < s_nCount) {
                if (j != i && s_atMean[j].sel)
                    s_atMean[j].sel = NM_FALSE;
                j++;
            }
            j = 0;
            while (j < s_nCount) {
                if (s_atWord[j].link == i) {
                    s_atWord[j].link = -1;
                    s_tState.left++;
                    break;
                }
                j++;
            }
            j = s_atWord[(s_tState.cur >> 8)].link;
            s_atWord[(s_tState.cur >> 8)].link = i;
            if (j == -1)
                s_tState.left--;
            s_tState.cur &= ~0xff;
            s_tState.cur |= i;
            if (!s_tState.left) {
                j = 0;
                while (j < s_nCount) {
                    if (s_atWord[j].id == s_atWord[j].link) {
                        s_tState.right++;
                        env->right++;
                    }
                    j++;
                }
                SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
                StasticResult(hwnd);
            }
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return 0;
        }
        i++;
    }
    return 1;
}

NM_LONG WMGameplayProcNavigateKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam,
    NM_LPARAM lParam)
{
    NM_LONG i = 0;
    NM_LONG word = 0;
    NM_LONG mean = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    word = s_tState.cur >> 8;
    mean = s_tState.cur & 0xff;
    switch (wParam) {
    case CTRL_KEY_UP:
        if ((char)mean == -1) {
            s_atWord[word].sel = NM_FALSE;
            if (!word) {
                word = s_nCount - 1;
            } else {
                word--;
            }
            s_atWord[word].sel = NM_TRUE;
            s_tState.cur = s_tState.cur & 0xff;
            s_tState.cur |= word << 8;
            break;
        }
        s_atMean[mean].sel = NM_FALSE;
        if (!mean) {
            mean = s_nCount - 1;
        } else {
            mean--;
        }
        s_atMean[mean].sel = NM_TRUE;
        s_tState.cur &= ~0xff;
        s_tState.cur |= mean;
        break;
    case CTRL_KEY_DOWN:
        if ((char)mean == -1) {
            s_atWord[word].sel = NM_FALSE;
            if (s_nCount - 1 == word) {
                word = 0;
            } else {
                word++;
            }
            s_atWord[word].sel = NM_TRUE;
            s_tState.cur = s_tState.cur & 0xff;
            s_tState.cur |= word << 8;
            break;
        }
        s_atMean[mean].sel = NM_FALSE;
        if (s_nCount - 1 == mean) {
            mean = 0;
        } else {
            mean++;
        }
        s_atMean[mean].sel = NM_TRUE;
        s_tState.cur &= ~0xff;
        s_tState.cur |= mean;
        break;
    case CTRL_KEY_LEFT:
        if ((char)mean == -1)
            break;
        s_tState.cur |= 0xff;
        s_atMean[0].sel = NM_FALSE;
        s_atMean[1].sel = NM_FALSE;
        s_atMean[2].sel = NM_FALSE;
        s_atMean[3].sel = NM_FALSE;
        s_atMean[4].sel = NM_FALSE;
        break;
    case CTRL_KEY_RIGHT:
        if ((char)mean != -1)
            break;
        s_tState.cur &= ~0xff;
        s_atMean[0].sel = NM_TRUE;
        s_atMean[1].sel = NM_FALSE;
        s_atMean[2].sel = NM_FALSE;
        s_atMean[3].sel = NM_FALSE;
        s_atMean[4].sel = NM_FALSE;
        break;
    case CTRL_KEY_OK:
        if ((char)mean != -1) {
            i = 0;
            while (i < s_nCount) {
                if (s_atWord[i].link == mean) {
                    s_atWord[i].link = -1;
                    s_tState.left++;
                    break;
                }
                i++;
            }
            if (s_atWord[word].link != -1)
                s_tState.left++;
            s_atWord[word].link = mean;
            s_tState.cur |= 0xff;
            s_tState.left--;
            s_atMean[0].sel = NM_FALSE;
            s_atMean[1].sel = NM_FALSE;
            s_atMean[2].sel = NM_FALSE;
            s_atMean[3].sel = NM_FALSE;
            s_atMean[4].sel = NM_FALSE;
            if (!s_tState.left) {
                i = 0;
                while (i < s_nCount) {
                    if (s_atWord[i].id == s_atWord[i].link) {
                        s_tState.right++;
                        env->right++;
                    }
                    i++;
                }
                StasticResult(hwnd);
            }
        }
    }
    SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
    return 0;
}
