/*
 * casdms.cpp: exercises of the mathematics program, libimport_casdms.so, as instructions.
 */
#include <dlfcn.h>
#include <qapplication.h>
#include <qevent.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <unistd.h>
#include "norctrl.h"

/* events to the widget of the mathematics program */
enum { CAS_DMS_PAUSE = 1100, CAS_DMS_RESUME = 1101, CAS_DMS_STOP = 1102 };

void *libImportCasDms;
NOR_NEW_MATH m_newDMS;
NOR_MATH_PLAY m_dmsPlay;
NOR_NEW_MATH m_newCas;
NOR_MATH_PLAY m_casPlay;
NOR_DELETE_MATH m_deleteMath;

static QWidget *g_math;

int casdms_get_data(FILE *fp, unsigned char *buf, int size);

#ifdef NOAH_HOST_PORT
/* host builds: there may be no library for this host */
#define NOR_MATH_THERE(newMath) \
    if (!newMath) { \
        noahUnsupported(); \
        return NOR_SUCCESS; \
    }

/* The widgets of the mathematics programs live in the main thread, films run in their own. */
struct NOR_MATH_CALL {
    NOR_NEW_MATH newMath;
    NOR_MATH_PLAY play;
    char type;
    int arg1, arg2, arg3, arg4;
    NM_LONG offset;
    NM_DWORD len;
};

static void noahPlayMath(void *arg)
{
    NOR_MATH_CALL *c = (NOR_MATH_CALL *)arg;
    g_math = c->newMath(NM_GetWindow(), 0);
    c->play(g_math, c->type, c->arg1, c->arg2, c->arg3, c->arg4, NM_GetFileName(), c->offset, c->len,
            casdms_get_data);
}

static void noahDeleteMath(void *)
{
    m_deleteMath(g_math);
}

static void noahSendMath(void *arg)
{
    if (g_math)
        QApplication::sendEvent(g_math, (QCustomEvent *)arg);
}

#define NOR_START_MATH(newMath, play) \
    NOR_MATH_CALL call = { newMath, play, type, arg1, arg2, arg3, arg4, offset, len }; \
    painter.end(); \
    noahGuiCall(noahPlayMath, &call);
#define NOR_DELETE() noahGuiCall(noahDeleteMath, 0)
#define NOR_SEND(e) noahGuiCall(noahSendMath, &e)
#else
#define NOR_MATH_THERE(newMath)
#define NOR_START_MATH(newMath, play) \
    g_math = newMath(NM_GetWindow(), 0); \
    play(g_math, type, arg1, arg2, arg3, arg4, NM_GetFileName(), offset, len, casdms_get_data);
#define NOR_DELETE() m_deleteMath(g_math)
#define NOR_SEND(e) QApplication::sendEvent(g_math, &e)
#endif

/* one byte, the resource, and four numbers */
#define NOR_PLAY_MATH(newMath, newName, play, playName) \
    unsigned char status = 0; \
    char type = para[0]; \
    unsigned short id = NM_GETWORD(para + 1); \
    int arg1 = NM_GETWORD(para + 3); \
    int arg2 = NM_GETWORD(para + 5); \
    int arg3 = NM_GETWORD(para + 7); \
    int arg4 = NM_GETWORD(para + 9); \
    FILE *fp = 0; \
    NM_LONG offset = 0; \
    NM_DWORD len = 0; \
    status = NM_GetResourcePtr(NM_RES_5, id, &fp, &offset, &len); \
    if (status) \
        return status; \
    QPixmap bitmap(QPEApplication::qpeDir().append("pics/np1000/systemsettings/tis_1.png")); \
    QPainter painter(NM_GetWindow()); \
    painter.drawPixmap(65, 95, bitmap); \
    painter.drawText(130, 130, QObject::tr("Loading...")); \
    if (!libImportCasDms) \
        libImportCasDms = dlopen("libimport_casdms.so", RTLD_LAZY); \
    if (!newMath) { \
        newMath = (NOR_NEW_MATH)dlsym(libImportCasDms, newName); \
        play = (NOR_MATH_PLAY)dlsym(libImportCasDms, playName); \
        m_deleteMath = (NOR_DELETE_MATH)dlsym(libImportCasDms, "deleteMath"); \
    } \
    NOR_MATH_THERE(newMath) \
    NOR_START_MATH(newMath, play) \
    NM_GetWindow()->repaint(65, 95, 192, 56); \
    return status;

#define NOR_SEND_MATH(type) \
    QCustomEvent e(type); \
    NOR_SEND(e);

/* The data of a movie are xored with one byte. */
int casdms_get_data(FILE *fp, unsigned char *buf, int size)
{
    int n = fread(buf, 1, size, fp);

    if (n > 0) {
        int i;
        unsigned char key = NM_GetXORCode();
        for (i = 0; i < n; i++)
            buf[i] ^= key;
    }
    return n;
}

NM_LONG NM_OnMsg_CasDms(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM)
{
    if (!g_math)
        return NOR_SUCCESS;
    switch (message) {
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case 1016:
            break;
        case NM_CMD_CONTINUE: {
            printf("=============send CAS_DMS_RESUME=========\n");
            NOR_SEND_MATH(CAS_DMS_RESUME)
            break;
        }
        case NM_CMD_PAUSE: {
            printf("=============send CAS_DMS_PAUSE=========\n");
            NOR_SEND_MATH(CAS_DMS_PAUSE)
            break;
        }
        case NM_CMD_NEXT_TAG:
            if (NM_GetNextTag() != (NM_DWORD)-1) {
                NOR_SEND_MATH(CAS_DMS_STOP)
            }
            break;
        case NM_CMD_PREV_TAG:
            if (NM_GetPreTag() != (NM_DWORD)-1) {
                NOR_SEND_MATH(CAS_DMS_STOP)
            }
            break;
        }
        break;
    }
    }
    return NOR_SUCCESS;
}

NM_LONG NM_PlayDms(unsigned char *para)
{
    NOR_PLAY_MATH(m_newDMS, "newDMS", m_dmsPlay, "dmsPlay")
}

NM_LONG NM_PlayCas(unsigned char *para)
{
    NOR_PLAY_MATH(m_newCas, "newCas", m_casPlay, "casPlay")
}

unsigned char NM_Stop_CasDms(unsigned char *)
{
    if (g_math) {
        if (!m_deleteMath) {
            if (!libImportCasDms) {
                g_math = 0;
                return NOR_SUCCESS;
            }
            m_deleteMath = (NOR_DELETE_MATH)dlsym(libImportCasDms, "deleteMath");
        }
        NOR_DELETE();
        usleep(50000);
        g_math = 0;
    }
    return NOR_SUCCESS;
}
