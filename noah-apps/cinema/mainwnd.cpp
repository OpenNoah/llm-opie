#include "mainwnd.h"

#include <fcntl.h>
#include <iostream>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>
#include "mplayer.h"
#include "msgcluedlg.h"
#include "playlist.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahresize.h>
#define usleep(n)               // the sound is free at once
#define SEEK_TIME 100
#else
#define SEEK_TIME 3000          // no clicks until mplayer is there
#endif

struct SKININFO
{
    int id;
    char name[40];
    char path[256];
};

SKININFO m_skininfo[1] = { { 0, "默认风格", "/pics/np1000/cinema/skin1/" } };

mainWnd::mainWnd(QWidget *parent, const char *name, WFlags f)
#ifdef NOAH_HOST_PORT           // it would keep the window's first surface
    : NMQWidget(parent, name, f)
#else
    : NMQWidget(parent, name, f), unusedPainter(this)
#endif
{
    playMode = 4;
    cmd = CMD_NONE;
    state = MP4_STOP;
    playTimer = 0;
    cmdTimer = 0;
    seekTimer = 0;
    total = 0;
    volume = 0;
    memset(file, 0, 256);
    clearWFlags(WStyle_Minimize);
    playNext = false;
    mute = false;
    pausedByOther = false;
    inactive = false;
    setCaption(tr("cinema"));
    setName("cinema");
#ifdef NOAH_HOST_PORT           // the film fills the window
    noahOwnLayout(this);
    noahMp4Fill(0);
    btnBar = 0;
#else
    setFixedSize(320, 240);
#endif
    skinPath = QPEApplication::qpeDir() + m_skininfo[0].path;
    setBackgroundColor(white);
    btnBar = new QBtnBar(this, "pBtnBar");
    btnBar->setGeometry(QRect(0, 160, 320, 214));
    btnBar->setProBarSkin(skinPath, 0);
    Config cfg("qpe");
    cfg.setGroup("Volume");
    int vol = cfg.readNumEntry("VolumePercent", 70);
    oldVolume = getVolume();
    mute = vol == 0;
    volume = vol == 0 ? 70 : vol;
    btnBar->setMutestate(vol == 0);
    btnBar->setVolBarVal(volume);
    list = new playList(0);
    list->hide();
    list->load_list();
    btnBar->setpn_btnState(0, 0);
    InitMp4Media(this);
    readTimer = startTimer(1000);
    grabKeyboard();
    filter = true;
    btnBar->installEventFilter(this);
    QTimer::singleShot(0, this, SLOT(testdsp()));
    QCopChannel::send("QPE/IME", "imeUnableShow()");
}

mainWnd::~mainWnd()
{
    DestroyMp4Media();
    SetVolume(oldVolume);
    QCopChannel::send("QPE/IME", "imeEnableShow()");
    if (list)
        delete list;
    if (playTimer)
        killTimer(playTimer);
    if (cmdTimer)
        killTimer(cmdTimer);
    if (seekTimer)
        killTimer(seekTimer);
}

/* Is the sound free? */
void mainWnd::testdsp()
{
    filter = false;
    btnBar->removeEventFilter(this);
#ifdef NOAH_HOST_PORT           // sounds are mixed
    return;
#endif
    int f = open("/dev/dsp", O_WRONLY, 0);
    if (f < 0) {
        printf("ggt--- audio is busy\n");
        MSGClueDlg dlg(this, 0, true, WStyle_Customize);
        dlg.setGeometry((QApplication::desktop()->width() - 192) / 2, (QApplication::desktop()->height() - 56) / 2, 192, 56);
        dlg.setText(QTextCodec::codecForName("gbk")->toUnicode("声音设备被占用"));
        dlg.setBackgroundPixmap(QPixmap(skinPath + "msgbackpix.png"));
        QTimer::singleShot(1500, &dlg, SLOT(accept()));
        dlg.exec(false);
    } else {
        printf("ggt--- audio is idle %d\n", f);
        ::close(f);
        usleep(300000);
    }
}

bool mainWnd::eventFilter(QObject *o, QEvent *e)
{
    if (o == this && e->type() == QEvent::WindowActivate) {
        if (inactive && state == MP4_PAUSE && pausedByOther && cmd == CMD_NONE) {
            cmd = CMD_PLAY;
            cmdTimer = startTimer(1000);
            inactive = false;
        }
        grabKeyboard();
        return false;
    }
    if (o == this && e->type() == QEvent::WindowDeactivate) {
        if (state == MP4_PLAY) {
            PauseMP4();
            pausedByOther = true;
        }
        cmd = CMD_NONE;
        inactive = true;
        return false;
    }
    if (filter && o == this && e->type() == QEvent::KeyPress) {
        printf("ignore this key\n");
        return true;
    }
    if (filter && o == btnBar && (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease)) {
        printf("ignore pBtnbar mount event \n");
        return true;
    }
    return false;
}

void mainWnd::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
#ifdef NOAH_HOST_PORT
    if (state != MP4_STOP) {
        QPainter(this).fillRect(rect(), black);
        noahMp4Repaint();
    }
#endif
}

#ifdef NOAH_HOST_RESIZE
void mainWnd::resizeEvent(QResizeEvent *)
{
    if (!btnBar)
        return;
    btnBar->setPlace(QRect((width() - 320) / 2, height() - 54, 320, 54));
    noahMp4Fill(0);
}
#endif

void mainWnd::closeEvent(QCloseEvent *)
{
    if (!IsMp4OnIdle()) {
        StopMp4Media();
        usleep(400000);
    }
    qApp->quit();
}

void mainWnd::mouseReleaseEvent(QMouseEvent *e)
{
    if (seekTimer) {
        QWidget::mouseReleaseEvent(e);
        return;
    }
    bool hidden = btnBar->isHide();
    if (!hidden && state == MP4_PLAY) {
        mp4_rect_t r = { 0, 0, 0, 0 };
        ChangeValidRect(&r);
        btnBar->hide();
    } else {
        mp4_rect_t r = { 0, 0, 319, 185 };
        ChangeValidRect(&r);
        if (state == MP4_PLAY) {
            PauseMP4();
            usleep(200000);
        }
        btnBar->show();
    }
}

void mainWnd::timerEvent(QTimerEvent *e)
{
#ifndef NOAH_HOST_PORT
    if (e->timerId() == readTimer && forked) {
        char buf[1024];
        fd_set set;
        FD_ZERO(&set);
        FD_SET(fd[0], &set);
        struct timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = 200;
        select(fd[0] + 1, &set, 0, 0, &tv);
        if (FD_ISSET(fd[0], &set)) {
#ifdef __mips__
            read(fd[0], buf, 1024);             // Vendor bug: the rest of buf is not set, no end
#else
            memset(buf, 0, 1024);
            read(fd[0], buf, 1023);
#endif
            memset(Recbuf, 0, 1024);
            memcpy(Recbuf, buf, 1024);
            memset(buf, 0, 1024);
        }
    }
#endif
    if (e->timerId() == cmdTimer) {
        if (cmdTimer) {
            killTimer(cmdTimer);
            cmdTimer = 0;
        }
        if (cmd != CMD_NONE)
            run_btncmd();
    } else if (e->timerId() == playTimer) {
        if (IsMp4OnIdle()) {
            StopMP4(1);
            if (playNext) {
                if (list->next() || list->first())
                    PlayMP4(PLAY_CURRENT);
            }
            return;
        }
        int len = -1;
        if (!bGetTime)
            len = PlayerGetTimeLen();
        if (len != total && len > 0) {
            total = len;
            btnBar->setProBarMax(total);
            printf("get player total time %d\n", total);
        }
        if (state == MP4_PLAY && total > 0)
            btnBar->setProBarVal(PlayerGetPosition());
        if (!btnBar->isHide() && state == MP4_PLAY) {
            struct timeval tv;
            gettimeofday(&tv, 0);
            mp4_rect_t r = { 0, 0, 0, 0 };
            ChangeValidRect(&r);
            btnBar->hide();
        }
    } else if (e->timerId() == seekTimer) {
        if (seekTimer) {
            killTimer(seekTimer);
            seekTimer = 0;
        }
    }
}

void mainWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Return:
    case Key_Enter:
        if (state == MP4_PLAY)
            PauseMP4();
        else
            PlayMP4(PLAY_CURRENT);
        break;
    case Key_Up:
        printf("up------\n");
        PlayMP4(PLAY_PREVIOUS);
        break;
    case Key_Down:
        printf("down----\n");
        PlayMP4(PLAY_NEXT);
        break;
    case Key_Left:
        printf("left----\n");
        volume -= 5;
        if (volume < 0)
            volume = 0;
        Setvolume(volume);
        break;
    case Key_Right:
        printf("right---\n");
        volume += 5;
        if (volume > 100)
            volume = 99;
        Setvolume(volume);
        break;
    case Key_Menu:
        mouseReleaseEvent(0);
        e->accept();
        break;
    }
}

void mainWnd::run_btncmd()
{
    if (cmd != CMD_NONE) {
        switch (cmd) {
        case CMD_PLAY:
        if (state == MP4_PAUSE)
            PlayMP4(PLAY_CURRENT);
        else {
            commandPlay(file);
            btnBar->setPlayState(state);
        }
            break;
        }
    }
    cmd = CMD_NONE;
}

/* type: what to play; false: nothing there */
bool mainWnd::PlayMP4(PLAY_TYPE type)
{
    int max, current;
    switch (type) {
    case PLAY_CURRENT:
        if (state == MP4_PLAY)
            return true;
        if (state == MP4_PAUSE) {
            ContinueMp4MediaPlay();
            if (!btnBar->isHide()) {
                mp4_rect_t r = { 0, 0, 0, 0 };
                ChangeValidRect(&r);
                btnBar->hide();
            }
            state = MP4_PLAY;
            pausedByOther = false;
        } else if (list->getCurFile(file)) {
            list->getmaxnum(current, max);
            btnBar->setpn_btnState(max, current);
            commandPlay(file);
        }
        btnBar->setPlayState(state);
        grabKeyboard();
        return true;
    case PLAY_PREVIOUS:
        if (!list->previous())
            return false;
        StopMP4(0);
        btnBar->setProBarStop(true);
        playMode = 4;
        return PlayMP4(PLAY_CURRENT);
    case PLAY_NEXT:
        if (!list->next())
            return false;
        StopMP4(0);
        btnBar->setProBarStop(true);
        playMode = 4;
        return PlayMP4(PLAY_CURRENT);
    case PLAY_OPEN:
        if (state != MP4_STOP) {
            StopMP4(1);
            btnBar->setProBarStop(true);
            usleep(100000);
        }
        releaseKeyboard();
        list->setFocus();
        list->showMaximized();
        return false;
    }
#ifndef __mips__
    return false;
#endif
}

int mainWnd::commandPlay(char *name)
{
    if (!btnBar->isHide() && !playNext) {
        mp4_rect_t r = { 0, 0, 319, 185 };
        ChangeValidRect(&r);
        btnBar->hide();
    }
    btnBar->setProBarStop(false);
    if (!playTimer) {
        btnBar->setProBarVal(0);
        total = 0;
        seekTimer = startTimer(SEEK_TIME);
        playTimer = startTimer(500);
    }
    PlayMp4MediaFileA(name, 0, playMode);
    state = MP4_PLAY;
    return 1;
}

/* The command is run by a timer */
void mainWnd::run_dallycmd(mp4_cmd c)
{
    if (c == CMD_PLAY) {
        if (list->getCurFile(file)) {
            int max, current;
            list->getmaxnum(current, max);
            btnBar->setpn_btnState(max, current);
            cmd = c;
            cmdTimer = startTimer(500);
        }
    }
}

void mainWnd::PauseMP4()
{
    PauseMp4Media();
    state = MP4_PAUSE;
    btnBar->setPlayState(state);
}

int mainWnd::StopMP4(int redraw)
{
    if (playTimer) {
        killTimer(playTimer);
        playTimer = 0;
    }
    if (!IsMp4OnIdle()) {
        StopMp4Media();
        usleep(800000);
    }
    if (state != MP4_STOP) {
        state = MP4_STOP;
        btnBar->setProBarVal(0);
        btnBar->setPlayState(MP4_STOP);
        if (redraw) {
            btnBar->update();
            if (!playNext) {
                repaint();
                QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
                btnBar->show();
            }
        }
    }
    return 1;
}

int mainWnd::Setvolume(int vol)
{
    volume = vol;
    SetVolume(volume);
    if (mute) {
        mute = false;
        btnBar->setMutestate(false);
    }
    btnBar->setVolBarVal(volume);
    // Vendor bug: no result
#ifndef __mips__
    return 1;
#endif
}

void mainWnd::setvolMute(bool on)
{
    if (on)
        SetVolume(0);
    else
        SetVolume(volume);
    btnBar->setMutestate(on);
    mute = on;
}

void mainWnd::setMP4playPos(int pos)
{
    if (IsMp4OnIdle())
        return;
    btnBar->setProBarStop(true);
    if (total == pos)
        pos -= 10;
    PlayerSetPlayPosA(3, pos, 0);
    btnBar->setProBarStop(false);
    state = MP4_PLAY;
    btnBar->setPlayState(MP4_PLAY);
    seekTimer = startTimer(SEEK_TIME);
}

void mainWnd::mouseDoubleClickEvent(QMouseEvent *)
{
    playNext = true;
}
