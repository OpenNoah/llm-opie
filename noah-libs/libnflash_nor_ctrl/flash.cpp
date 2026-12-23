/*
 * flash.cpp: a Flash movie as an instruction. The player is libplayer.so, loaded for the
 * time of the movie.
 */
#include <dlfcn.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "flash.h"
#include "input.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */

/* keys as libplayer.so has them */
enum { SWF_ENTER = 13, SWF_LEFT = 37, SWF_UP = 38, SWF_RIGHT = 39, SWF_DOWN = 40 };

#define SWF_MOUSE_INPUT 1       /* swf_mouse_down(): the user has touched a text field */

int (*m_swf_draw_frame)(void *);
int (*m_swf_set_focus_text)(void *, const char *);
swf_ui *g_ui;
int pause_flag;
Input *input_win;
int iDown;
int key_status[42];

static void *hPlayer;
static void *(*swf_reent_new)();
static void (*swf_reent_free)(void *);
static void (*swf_set_ui)(void *, swf_ui *);
static int (*swf_mouse_down)(void *, int, int);
static int (*swf_mouse_up)(void *, int, int);
static int (*swf_mouse_move)(void *, int, int, int);
static int (*swf_key_down)(void *, int);
static int (*swf_get_focus_text)(void *, char *, int);
static int (*swf_play)(void *, int, int);
static int (*swf_set_size)(void *, int, int);
static int (*swf_play_url)(void *, const char *);
static int (*swf_char)(void *, int);
static int (*swf_key_up)(void *);

static void uiDraw(swf_ui *ui, char *data);
static void uiCommand(swf_ui *, const char *command, const char *);
static int uiRead(swf_ui *, int fd, unsigned char *buf, int size);

#define SWF_CLOSE \
    swf_reent_free(g_ui->player); \
    NM_SAFE_FREE(g_ui)          /* vendor: from malloc() */

/* The place of a mouse message on the screen */
#ifdef NOAH_HOST_RESIZE         /* in the window, which the movie fills */
#define NOR_GLOBAL_POS \
    pos = QPoint((short)lParam, (short)(unsigned short)(lParam >> 16));
#else
#define NOR_GLOBAL_POS \
    pos = hwnd->mapToGlobal(QPoint((short)lParam, (short)(unsigned short)(lParam >> 16)));
#endif

/* A key and what key_status is to say about it */
#define NOR_KEY(key, code) \
    swf_char(g_ui->player, key); \
    swf_key_down(g_ui->player, code); \
    key_status[code] = 1; \
    break;
#define NOR_KEYS(ACTION) \
    case 130: \
        ACTION(0, SWF_UP) \
    case 131: \
        ACTION(0, SWF_DOWN) \
    case 128: \
        ACTION(0, SWF_LEFT) \
    case 129: \
        ACTION(0, SWF_RIGHT) \
    case 134: \
        ACTION(SWF_ENTER, SWF_ENTER)
#define NOR_KEY_UP(key, code) \
    key_status[code] = 0; \
    break;

#ifdef NOAH_HOST_RESIZE
/* Host builds: the movie has the size of the host's window, and is drawn at that size;
 * the window's other pictures are enlarged (noahstage.h). */
static void noahFlashView(void *on)
{
    if (on) {
        NOAH_VIEW_ACTUAL(NM_GetWindow(), QSize(NOAH_FLASH_W, NOAH_FLASH_H))
    } else {
        NOAH_VIEW_SCALED(NM_GetWindow())
    }
}

/* The window has to be painted. FALSE: there is no movie. */
bool noahFlashPaint()
{
    if (!g_ui || !g_ui->player || !g_ui->w)
        return FALSE;
    m_swf_draw_frame(g_ui->player);
    return TRUE;
}
#endif

static int uiKeyStatus(swf_ui *, int key);
static void uiReserved2(swf_ui *, void *);
static void uiReserved1(swf_ui *, void *);

NM_LONG NM_OnMsg_Flash(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    if (!g_ui)
        return NOR_SUCCESS;
    int ret;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    switch (message) {
    case NM_MSG_LBUTTONDOWN: {
        QPoint pos;
        iDown = 1;
        NOR_GLOBAL_POS
        ret = swf_mouse_down(g_ui->player, pos.x(), pos.y());
        if (ret < 0) {
            env->paintAlways = 0;
        } else if (ret == SWF_MOUSE_INPUT) {
            printf("show input window\n");
            pause_flag = 1;
            char text[128];
            text[0] = 0;
            ret = swf_get_focus_text(g_ui->player, text, sizeof(text));
            if (ret > (int)sizeof(text))
                printf("text buffer size not enough.need %d\n", ret);
            input_win = new Input(NM_GetWindow(), 0, text);
            input_win->showFullScreen();
        }
        break;
    }
    case NM_MSG_LBUTTONUP: {
        QPoint pos;
        iDown = 0;
        NOR_GLOBAL_POS
        ret = swf_mouse_up(g_ui->player, pos.x(), pos.y());
        if (ret < 0)
            env->paintAlways = 0;
        break;
    }
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        NOR_KEYS(NOR_KEY)
        default:
            swf_char(g_ui->player, 0);
            swf_key_down(g_ui->player, wParam);
            break;
        }
        break;
    case NM_MSG_KEYUP: {
        int up = swf_key_up(g_ui->player);
        if (up < 0)
            printf("swf_key_up %d \n", up);
        switch (wParam) {
        NOR_KEYS(NOR_KEY_UP)
        }
        break;
    }
    case NM_MSG_MOUSEMOVE: {
        QPoint pos;
        NOR_GLOBAL_POS
        ret = swf_mouse_move(g_ui->player, pos.x(), pos.y(), iDown);
        if (ret < 0)
            env->paintAlways = 0;
        break;
    }
    }
    return NOR_SUCCESS;
}

static void uiDraw(swf_ui *ui, char *data)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    QImage image((unsigned char *)data, ui->w, ui->h, 32, 0, 0, QImage::IgnoreEndian);
    QPainter painter(NM_GetWindow());

    painter.drawImage(ui->x, ui->y, image);
}

static void uiCommand(swf_ui *, const char *command, const char *)
{
    if (strcmp(command, "FSCommand:quit") == 0) {
        NorCtrlData_info_Tag *env = NM_NOR_ENV();
        env->paintAlways = 0;
    }
}

/* The data of a movie are xored with one byte. */
static int uiRead(swf_ui *, int fd, unsigned char *buf, int size)
{
    int n = read(fd, buf, size);

    if (n > 0) {
        int i;
        unsigned char key = NM_GetXORCode();
        for (i = 0; i < n; i++)
            buf[i] ^= key;
    }
    return n;
}

static void uiReserved1(swf_ui *, void *)
{
}

static void uiReserved2(swf_ui *, void *)
{
}

static int uiKeyStatus(swf_ui *, int key)
{
    if (key == SWF_LEFT || key == SWF_UP || key == SWF_RIGHT || key == SWF_DOWN || key == SWF_ENTER)
        return key_status[key];
    return 0;
}

/* vendor: libplayer.so stays loaded after a failure */
NM_LONG playFlash(NM_DWORD, NM_DWORD id, NM_DWORD, NM_DWORD, NM_DWORD, NM_DWORD, NM_DWORD, NM_DWORD, NM_DWORD,
                  NM_DWORD, NM_DWORD)
{
    NM_LONG ret;
    NM_LONG status = 0;
    FILE *fp = 0;
    NM_DWORD offset = 0;
    NM_DWORD len = 0;
    NM_LONG delay;
    NM_DWORD last = 0, now = 0;
    T_MSG msg;
    NorCtrlData_info_Tag *env;

    iDown = 0;
    usleep(400000);
    QPixmap bitmap(QString("/mnt/ProgFS/QtPalmtop/pics/np1000/systemsettings/tis_1.png"));
    QPainter painter(NM_GetWindow());
    QPen pen;
    pen.setColor(Qt::white);
    painter.setPen(pen);
    painter.drawPixmap(65, 95, bitmap);
    painter.drawText(130, 130, QObject::tr("Loading..."));
    hPlayer = dlopen("libplayer.so", RTLD_LAZY);
#ifdef NOAH_HOST_PORT
    if (!hPlayer) {
        printf("%s\n", dlerror());
        noahUnsupported();
    }
#endif
    if (!hPlayer)
        return NOR_SUCCESS;
    swf_reent_new = (void *(*)())dlsym(hPlayer, "swf_reent_new");
    swf_reent_free = (void (*)(void *))dlsym(hPlayer, "swf_reent_free");
    swf_set_ui = (void (*)(void *, swf_ui *))dlsym(hPlayer, "swf_set_ui");
    swf_mouse_down = (int (*)(void *, int, int))dlsym(hPlayer, "swf_mouse_down");
    swf_mouse_up = (int (*)(void *, int, int))dlsym(hPlayer, "swf_mouse_up");
    swf_mouse_move = (int (*)(void *, int, int, int))dlsym(hPlayer, "swf_mouse_move");
    swf_key_down = (int (*)(void *, int))dlsym(hPlayer, "swf_key_down");
    swf_get_focus_text = (int (*)(void *, char *, int))dlsym(hPlayer, "swf_get_focus_text");
    m_swf_draw_frame = (int (*)(void *))dlsym(hPlayer, "swf_draw_frame");
    m_swf_set_focus_text = (int (*)(void *, const char *))dlsym(hPlayer, "swf_set_focus_text");
    swf_play = (int (*)(void *, int, int))dlsym(hPlayer, "swf_play");
    swf_set_size = (int (*)(void *, int, int))dlsym(hPlayer, "swf_set_size");
    swf_play_url = (int (*)(void *, const char *))dlsym(hPlayer, "swf_play_url");
    swf_char = (int (*)(void *, int))dlsym(hPlayer, "swf_char");
    swf_key_up = (int (*)(void *))dlsym(hPlayer, "swf_key_up");
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = 0;
    msg.wParam = 142;
    msg.message = NM_MSG_KEYDOWN;
    NM_SendMessage(NM_GetWindow(), 1017, 4, 0);
    env = NM_NOR_ENV();
    if (g_ui)
        return NOR_BAD_DATA;
    status = NM_GetResourcePtr(NM_RES_5, id, &fp, (NM_LONG *)&offset, &len);
    if (!fp)
        return NOR_BAD_DATA;
    g_ui = (swf_ui *)malloc(sizeof(swf_ui));
    if (!g_ui)
        return NOR_BAD_DATA;
    memset(g_ui, 0, sizeof(swf_ui));
    g_ui->draw = uiDraw;
    g_ui->reservedFunc1 = uiReserved2;
    g_ui->reservedFunc2 = uiReserved1;
    g_ui->keyStatus = uiKeyStatus;
    g_ui->command = uiCommand;
    g_ui->read = uiRead;
    g_ui->player = 0;
    g_ui->offset = offset;
    g_ui->len = len;
    g_ui->player = swf_reent_new();
    swf_set_ui(g_ui->player, g_ui);
    ret = swf_play_url(g_ui->player, NOAH_PATH_C(NM_GetFileName()));
    if (ret < 0) {
        SWF_CLOSE
        return NOR_BAD_DATA;
    }
    g_ui->reserved2 = 0;
#ifdef NOAH_HOST_RESIZE
    noahGuiCall(noahFlashView, (void *)1);
    QSize size = NM_GetWindow()->size();
    ret = swf_set_size(g_ui->player, size.width(), size.height());
#else
    ret = swf_set_size(g_ui->player, NM_SCREEN_W, NM_SCREEN_H);
#endif
    if (ret < 0) {
        SWF_CLOSE
        return NOR_BAD_DATA;
    }
    now = NM_time(0);
    last = now;
    delay = 0;
    env->paintAlways = 1;
    delay = swf_play(g_ui->player, 1, 60);
    if (delay < 0)
        env->paintAlways = 0;
    input_win = 0;
    while (env->paintAlways) {
        if (NM_PeekAndGetMsg(&msg) == 0)
            break;
        NM_NeplayerProcess();
        if (NM_GetEngineStatus() == NM_ENGINE_STOPPED)
            break;
#ifdef NOAH_HOST_RESIZE
        if (NM_GetWindow()->size() != size) {
            size = NM_GetWindow()->size();
            swf_set_size(g_ui->player, size.width(), size.height());
            m_swf_draw_frame(g_ui->player);
        }
#endif
        if (pause_flag != 1) {
            now = NM_time(0);
            if (now - last > delay) {
                delay = swf_play(g_ui->player, 1, 60);
                last = now;
                if (!delay)
                    delay = 1;
                if (delay < 0)
                    env->paintAlways = 0;
            }
        }
    }
    SWF_CLOSE
#ifdef NOAH_HOST_RESIZE
    noahGuiCall(noahFlashView, 0);
#endif
    dlclose(hPlayer);
    hPlayer = 0;
    swf_reent_new = 0;
    swf_reent_free = 0;
    swf_set_ui = 0;
    swf_mouse_down = 0;
    swf_mouse_up = 0;
    swf_mouse_move = 0;
    swf_key_down = 0;
    swf_get_focus_text = 0;
    m_swf_draw_frame = 0;
    m_swf_set_focus_text = 0;
    swf_play = 0;
    swf_set_size = 0;
    swf_play_url = 0;
    swf_char = 0;
    swf_key_up = 0;
    NM_SendMessage(NM_GetWindow(), 1018, 0, 0);
    return NOR_SUCCESS;
}
