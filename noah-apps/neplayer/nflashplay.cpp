/*
 * nflashplay.cpp: NFlashPlay, the window of the player. It turns the events of Qt
 * into messages of libNeplayerEngine, and does what the libraries ask of the program:
 * keyboards, exercises, the dictionary.
 */
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <qlineedit.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* RE: the program has its own declaration of NM_Play(): it takes the result for an unsigned char */
#define NM_Play NM_Play_as_in_the_library
#include "neplayerengine.h"
#undef NM_Play
extern "C" unsigned char NM_Play(const unsigned char *file, NM_DWORD offset, NM_DWORD length, NM_DWORD type);
#include "imhwframe.h"
#include "fillblank.h"
#include "nflashplay.h"
#include "popkeyboard.h"
#include "wordtaxis.h"
#ifdef NOAH_HOST_RESIZE
#include "../../noah-libs/libnflash_nor_ctrl/flash.h"
#endif

/* libimport_captureword.so: the window with a word of the dictionary */
static void *captureLib;
static void *(*newCaptureWord)(const QString &, const QRect &, const QPoint &, QWidget *);
static int (*execCaptureWord)(void *);
static void (*deleteCaptureWord)(void *);

#define NFP_COMMAND_MSG(cmd) PutMessage(this, NM_MSG_COMMAND, cmd, 0)

#define NFP_KEYBOARD_CREATE \
    if (!m_keyboard) \
        m_keyboard = new popKeyboard(this, "popKeyboard");

/* adds to the volume (0 to 99) */
#define NFP_CHANGE_VOLUME(value) { \
        Config cfg("qpe"); \
        cfg.setGroup("Volume"); \
        int volume = cfg.readNumEntry("VolumePercent", 50); \
        volume = value; \
        cfg.writeEntry("VolumePercent", volume); \
        QCopEnvelope("QPE/System", "volumeChange(bool)") << FALSE; \
    }

NFlashPlay::NFlashPlay(QWidget *parent, const char *name, WFlags)
    : QWidget(parent, name, WStyle_Customize | WType_TopLevel)
{
    setBackgroundColor(white);
    m_screen = new QPixmap(0, 0);
    m_hwFrame = 0;
    for (int i = 0; i < NFP_CHILDREN; i++) {
        m_child[i] = 0;
        m_childFunc[i] = 0;
    }
    m_pressY = 0;
    m_releaseY = 0;
    m_keyboard = 0;
    m_wordTaxis = 0;
    m_fillBlank = 0;
    ConstructNeplayer();
    QCopChannel::send("QPE/IME", "imeUnableShow()");
}

NFlashPlay::~NFlashPlay()
{
#ifdef NOAH_HOST_PORT
    /* closed while the movie runs: its thread uses all of this */
    for (int i = 0; NM_GetEngineTask() && i < 60; i++) {
        if (i % 10 == 0) {
            NFP_COMMAND_MSG(NM_CMD_STOP);
            PutMessage(this, NM_MSG_KEYDOWN, 142, 0);
        }
        noahGuiSleep(50000);
        noahGuiServe();
    }
    if (NM_GetEngineTask()) {
        fflush(0);
        _exit(0);
    }
#endif
    if (m_hwFrame)
        delete m_hwFrame;
    if (m_screen)
        delete m_screen;
    QuitNeplayer();
    if (m_keyboard)
        delete m_keyboard;
    if (captureLib) {
        dlclose(captureLib);
        captureLib = 0;
        newCaptureWord = 0;
        deleteCaptureWord = 0;
        execCaptureWord = 0;
    }
    DestructNeplayer();
    QCopChannel::send("QPE/IME", "imeEnableShow()");
}

void NFlashPlay::keyPressEvent(QKeyEvent *e)
{
    unsigned long key = e->key();

    switch (e->key()) {
    case Key_Escape:
        key = 142;
        break;
#ifdef NOAH_HOST_PORT
    case Key_Return:            /* the PC keyboard's */
#endif
    case Key_Enter:
        if (NM_CurCmdResKey(134))
            key = 134;
        else {
            if (NM_GetEngineStatus() == NM_ENGINE_PAUSED)
                NFP_COMMAND_MSG(NM_CMD_CONTINUE);
            else if (NM_GetEngineStatus() == NM_ENGINE_PLAYING)
                NFP_COMMAND_MSG(NM_CMD_PAUSE);
            if (m_keyboard && m_keyboard->isVisible())
                QTimer::singleShot(200, m_keyboard, SLOT(repaint()));
            key = 0;
        }
        break;
    case Key_Left:
        if (NM_CurCmdResKey(128))
            key = 128;
        else {
            if (!Is3GPOnIdle() && m_keyboard)
                m_keyboard->repaint();
            NFP_COMMAND_MSG(NM_CMD_PREV_TAG);
            key = 0;
        }
        break;
    case Key_Right:
        if (NM_CurCmdResKey(129))
            key = 129;
        else {
            NFP_COMMAND_MSG(NM_CMD_NEXT_TAG);
            key = 0;
        }
        break;
    case Key_Up:
        if (NM_CurCmdResKey(130))
            key = 130;
        else {
            NFP_COMMAND_MSG(1003);
            key = 0;
        }
        break;
    case Key_Down:
        if (NM_CurCmdResKey(131))
            key = 131;
        else {
            NFP_COMMAND_MSG(1004);
            key = 0;
        }
        break;
    case Key_Prior:
        key = 132;
        break;
    case Key_Next:
        key = 133;
        break;
    case Key_F5:
        key = 144;
        break;
    case Key_F9:
        NFP_CHANGE_VOLUME(volume < 80 ? volume + 20 : 99)
        key = 0;
        break;
    case Key_F10:
        NFP_CHANGE_VOLUME(volume > 20 ? volume - 20 : 0)
        key = 0;
        break;
    case Key_F11:
        e->accept();
        key = 141;
        break;
    case Key_F12:
        if (!Is3GPOnIdle())
            *m_screen = QPixmap::grabWindow(winId(), 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        QuitNeplayer();
        e->ignore();
        return;
    /* the buttons of popKeyboard */
    case Key_F21:
        NFP_COMMAND_MSG(NM_CMD_CONTINUE);
        key = 0;
        break;
    case Key_F22:
        NFP_COMMAND_MSG(NM_CMD_PAUSE);
        key = 0;
        break;
    case Key_F23:
        if (!Is3GPOnIdle())
            NFP_COMMAND_MSG(NM_CMD_CONTINUE);
        key = 142;
        break;
    case Key_F24:
        NFP_COMMAND_MSG(NM_CMD_PREV_TAG);
        key = 149;
        break;
    case Key_F25:
        NFP_COMMAND_MSG(NM_CMD_NEXT_TAG);
        key = 148;
        break;
    case Key_Menu:
        if (popKeyboard::forbidMe) {
            key = 176;
            break;
        }
        NFP_KEYBOARD_CREATE
        if (m_keyboard->isHidden()) {
            if (!Is3GPOnIdle()) {
                int h = m_keyboard->height();
                NM_RECT r = { 0, 0, NM_SCREEN_W - 1, NM_SCREEN_H - 1 - h };
                Change3GPValidRect(&r);
            }
            m_keyboard->show();
            m_keyboard->raise();
        } else {
            if (!Is3GPOnIdle()) {
                NM_RECT r = { 0, 0, 0, 0 };     /* no limit */
                Change3GPValidRect(&r);
            }
            if (NM_GetEngineStatus() == NM_ENGINE_PLAYING)
                m_keyboard->hide();
        }
        e->accept();
        return;
    default:
        e->ignore();
        break;
    }
    PutMessage(this, NM_MSG_KEYDOWN, key, 0);
}

void NFlashPlay::customEvent(QCustomEvent *e)
{
    int i;

    switch (e->type()) {
    case NFP_FINISHED:
        close();
        if (m_keyboard) {
            delete m_keyboard;
            m_keyboard = 0;
        }
        m_screen->resize(0, 0);
        break;
    case NFP_SHOW_HANDWRITE:
#ifdef NOAH_NO_HANDWRITING      /* host builds without libNMqHWInput */
        noahUnsupported();
        break;
#endif
        if (!m_hwFrame) {
            m_hwFrame = new IMHWFrame(this, tr("handwrite").latin1());
            if (!connect(m_hwFrame, SIGNAL(signalSendChar(WORD)), this, SLOT(slotAddChar(WORD))))
                printf("----NFlashPlay-----connect error----------\n");
        }
        m_hwFrame->resize(NM_SCREEN_W, NM_SCREEN_H);
        m_hwFrame->show();
        if (m_keyboard && !m_keyboard->isHidden())
            m_keyboard->hide();
        break;
    case NFP_HIDE_HANDWRITE:
        if (m_hwFrame) {
            m_hwFrame->hide();
            m_hwFrame->releaseMouse();
        }
        break;
    case NFP_ADD_CHILD:
        for (i = 0; i < NFP_CHILDREN; i++)
            if (!m_child[i]) {
                NFP_CHILD *d = (NFP_CHILD *)e->data();
                m_child[i] = d->widget;
                m_childFunc[i] = d->func;
                m_child[i]->installEventFilter(this);
                break;
            }
        break;
    case NFP_REMOVE_CHILD:
        for (i = 0; i < NFP_CHILDREN; i++)
            if (((NFP_CHILD *)e->data())->widget == m_child[i]) {
                m_child[i] = 0;
                m_childFunc[i] = 0;
                break;
            }
        break;
    case NFP_CAPTURE_WORD: {
        NFP_WORD *d = (NFP_WORD *)e->data();
        *m_screen = QPixmap::grabWindow(winId(), 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        QString text = QTextCodec::codecForName("gbk")->toUnicode(d->text);
        QRect rect(*d->rect);
        QPoint pt = rect.bottomRight();
        if (!captureLib) {
            captureLib = dlopen("libimport_captureword.so", RTLD_LAZY);
            newCaptureWord = (void *(*)(const QString &, const QRect &, const QPoint &, QWidget *))
                dlsym(captureLib, "newCaptureWord");
            execCaptureWord = (int (*)(void *))dlsym(captureLib, "execCaptureWord");
            deleteCaptureWord = (void (*)(void *))dlsym(captureLib, "deleteCaptureWord");
        }
#ifdef NOAH_HOST_PORT
        if (!newCaptureWord)
            break;
#endif
        void *w = newCaptureWord(text, rect, pt, this);
        execCaptureWord(w);
        deleteCaptureWord(w);
        break;
    }
    case NFP_KEYBOARD: {
        KEY_TYPE type = *(KEY_TYPE *)e->data();
        if (type == KEY_NONE) {
            popKeyboard::forbidMe = TRUE;
            if (m_keyboard && !m_keyboard->isHidden())
                m_keyboard->hide();
        } else {
            NFP_KEYBOARD_CREATE
            m_keyboard->setKeyboard(type);
        }
        break;
    }
    case NFP_DEFAULT_KEYBOARD:
        NFP_KEYBOARD_CREATE
        m_keyboard->setKeyboard(KEY_NORMAL);
        break;
    case NFP_VOLUME:
        Global::execute("VolumeControl");
        break;
    case NFP_HELP: {
        char **d = (char **)e->data();
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        QString page = codec->toUnicode(*d);
        Global::execute("helpbrowser", page);
        break;
    }
    case NFP_FILL_BLANK: {
        NFP_EXERCISE *d = (NFP_EXERCISE *)e->data();
        QString text(d->text);
        QString result(d->result);
        QString file = QPEApplication::qpeDir() + "pics/np1000/vainteract/skin1/bg_1.png";
        QPixmap bg(file);
        m_fillBlank = new fillBlank();
        m_fillBlank->setBackgroundPixmap(bg);
        releaseKeyboard();
        m_fillBlank->showMaximized();
        m_fillBlank->setString(text);
        m_fillBlank->setResult(result);
        break;
    }
    case NFP_WORD_TAXIS: {
        NFP_EXERCISE *d = (NFP_EXERCISE *)e->data();
        QString text(d->text);
        QString result(d->result);
        QString file = QPEApplication::qpeDir() + "pics/np1000/vainteract/skin1/bg_1.png";
        QPixmap bg(file);
        m_wordTaxis = new wordTaxis();
        m_wordTaxis->setBackgroundPixmap(bg);
        releaseKeyboard();
        m_wordTaxis->showMaximized();
        m_wordTaxis->setString(text);
        m_wordTaxis->setResult(result);
        break;
    }
    case NFP_TEXT:
        PutMessage(this, 1016, (NFP_PARAM)e->data(), 0);
        break;
    case NFP_COMMAND:
        NFP_COMMAND_MSG(1015);
        break;
    }
}

void NFlashPlay::slotAddChar(WORD c)
{
    QWidget *w = qApp->focusWidget();

    if (w && NM_GetEngineStatus() == NM_ENGINE_PLAYING) {
        switch (c) {
        case Key_Enter:
            PutMessage(this, NM_MSG_KEYDOWN, 134, 0);
            break;
        case Key_Delete:
            ((QLineEdit *)w)->del();
            break;
        case Key_Backspace:
            ((QLineEdit *)w)->backspace();
            break;
        default:
            ((QLineEdit *)w)->insert(QString(QChar(c)));
            break;
        }
    } else
        printf("----can't get focus widget.\n");
}

void NFlashPlay::paintEvent(QPaintEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    if (noahFlashPaint())
        return;
    if (NM_GetEngineTask() && !Is3GPOnIdle() && m_screen->isNull()) {
        noahRepaint3GP();
        return;
    }
#endif
    if (NM_GetEngineTask()) {
        if (Is3GPOnIdle())
            bitBlt(this, e->rect().x(), e->rect().y(), NM_GetNeplayerMemDC()->device(),
                   e->rect().x(), e->rect().y(), e->rect().width(), e->rect().height());
        else
            bitBlt(this, e->rect().x(), e->rect().y(), m_screen,
                   e->rect().x(), e->rect().y(), e->rect().width(), e->rect().height());
    }
}

bool NFlashPlay::event(QEvent *e)
{
    switch (e->type()) {
    case QEvent::WindowDeactivate:
        if (NM_GetEngineTask())
            QuitNeplayer();
        break;
    case QEvent::ChildInserted:
        if (!strcmp("QLineEdit", ((QChildEvent *)e)->child()->className())
            || !strcmp("QMultiLineEdit", ((QChildEvent *)e)->child()->className()))
            ((QChildEvent *)e)->child()->installEventFilter(this);
        if (m_keyboard)
            m_keyboard->raise();
        return QWidget::event(e);
    case QEvent::WindowActivate:
        if (NM_GetEngineTask()) {
            if (!Is3GPOnIdle())
                Continue3GPMediaPlay();
            if (NM_GetEngineStatus() == NM_ENGINE_PAUSED) {
                NFP_COMMAND_MSG(NM_CMD_CONTINUE);
                if (m_keyboard && !m_keyboard->isHidden())
                    m_keyboard->raise();
            } else {
                T_MSG msg;
                /* a pause that QuitNeplayer() has just asked for */
                if (!NM_PeekMessage(&msg) && msg.message == NM_MSG_COMMAND && (short)msg.wParam == NM_CMD_PAUSE)
                    NM_GetMessage(&msg);
            }
        }
        break;
    default:
        return QWidget::event(e);
    }
    return QWidget::event(e);
}

void NFlashPlay::mousePressEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();
    m_pressY = y;
    PutMessage(this, NM_MSG_LBUTTONDOWN, 0, (short)x | ((short)y << 16));
}

void NFlashPlay::mouseMoveEvent(QMouseEvent *e)
{
    PutMessage(this, NM_MSG_MOUSEMOVE, 0, (short)e->x() | ((short)e->y() << 16));
}

void NFlashPlay::mouseReleaseEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();
    m_releaseY = y;
    PutMessage(this, NM_MSG_LBUTTONUP, 0, (short)x | ((short)y << 16));
}

void NFlashPlay::keyReleaseEvent(QKeyEvent *e)
{
    int command;

    switch (e->key()) {
#ifdef NOAH_HOST_PORT
    case Key_Return:
#endif
    case Key_Enter:
        PutMessage(this, NM_MSG_KEYUP, 134, 0);
        return;
    case Key_Left:
        PutMessage(this, NM_MSG_KEYUP, 128, 0);
        return;
    case Key_Up:
        PutMessage(this, NM_MSG_KEYUP, 130, 0);
        return;
    case Key_Right:
        PutMessage(this, NM_MSG_KEYUP, 129, 0);
        return;
    case Key_Down:
        PutMessage(this, NM_MSG_KEYUP, 131, 0);
        return;
    case Key_Prior:
        command = 1003;
        break;
    case Key_Next:
        command = 1004;
        break;
    default:
        return;
    }
    NFP_COMMAND_MSG(command);
}

bool NFlashPlay::eventFilter(QObject *o, QEvent *e)
{
    if (!strcmp("QLineEdit", o->className()) || !strcmp("QMultiLineEdit", o->className())) {
        if (e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) {
            if (((QKeyEvent *)e)->key() == Key_Menu) {
                event(e);
                return TRUE;
            }
        }
    }
    for (int i = 0; i < NFP_CHILDREN; i++)
        if (o == m_child[i] && m_childFunc[i])
            return m_childFunc[i](e);
    return QObject::eventFilter(o, e);
}

int NFlashPlay::ConstructNeplayer()
{
#ifndef NOAH_HOST_PORT           /* the device's music player */
    system("killall -9 audio");
#endif
    NM_OS_Adapter_Init(0);
    NM_AL_Adapter_Init();
    if (!NM_EngineConstruct()) {
        NM_EngineDestruct();
        return NM_OS_Adapter_Terminate(0);
    }
    NM_SetGroupLevel(2);
    NM_HwndRegist(this);
    NM_ConstructNeplayerMemDC();
    return puts("------------ConstructNeplayer---------");
}

int NFlashPlay::DestructNeplayer()
{
    NM_KeJianUnInit();
    NM_EngineDestruct();
    NM_OS_Adapter_Terminate(0);
    return NM_AL_Adapter_Terminate();
}

int NFlashPlay::playLesson(QString &file)
{
    int r = 1;

    if (!file.isNull())
        r = NM_Play((const unsigned char *)file.ascii(), 0, 0, 2);
    return r;
}

int NFlashPlay::playLesson(unsigned char *file, unsigned long offset, unsigned long length, unsigned long type)
{
    printf("====aucFileName is:%s=\n", file);
    return NM_Play(file, offset, length, type);
}

void NFlashPlay::QuitNeplayer()
{
    if (NM_GetEngineStatus() == NM_ENGINE_PLAYING) {
        if (!Is3GPOnIdle())
            Pause3GPMedia();
        NFP_COMMAND_MSG(NM_CMD_PAUSE);
    }
}

void NFlashPlay::PutMessage(QWidget *w, unsigned long message, NFP_PARAM wParam, NFP_PARAM lParam)
{
    T_MSG msg;
    msg.hwnd = w;
    msg.message = message;
    msg.wParam = wParam;
    msg.lParam = lParam;
    if (NM_PutMessage(msg))
        qDebug("putmessage error");
}

void NFlashPlay::closeIME(int id)
{
    if (!id)
        printf("==========closeIME===========\n");
}
