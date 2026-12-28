#include "vplayer.h"
#include <qapplication.h>
#include <qheader.h>
#include <qpalette.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <fcntl.h>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "videodecryptkey.h"
#include "videostudy.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
extern bool noah_qws_rootless();        // libqte
#define system(command) ((void)0)       // "busybox usleep": nothing to wait for
#define SEEK_TIME 100
#define FILM_FLAGS (WType_TopLevel | (noah_qws_rootless() ? 0 : WStyle_Customize))
#else
#define SEEK_TIME 3000                  // no clicks until mplayer is there
#define FILM_FLAGS (WStyle_Customize | WType_TopLevel)
#endif

struct SKININFO
{
    int id;
    char name[40];
    char path[256];
};

SKININFO m_skininfo[1] = { { 0, "默认风格", "/pics/np1000/cinema/skin1/" } };

VPlayer::VPlayer(T_PLAY_PARAMETER *p, QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f | FILM_FLAGS)
#ifndef NOAH_HOST_PORT
      , unusedPainter(this)
#endif
{
    param = p;
    playMode = 4;
    cmd = CMD_NONE;
    state = MP4_STOP;
    playTimer = 0;
    cmdTimer = 0;
    fileType = 0;
    seekTimer = 0;
    total = 0;
    volume = 0;
    file = new T_LISTCON;
    playNext = false;
    mute = false;
    pausedByOther = false;
    inactive = false;
    btnBar = 0;
    titleBar = 0;
    list = 0;
    waitLabel = 0;
    waitLabel = new QLabel(tr("装载中..."), this);
    waitLabel->setGeometry(120, 110, 80, 20);
    waitLabel->setBackgroundColor(QColor(0, 0, 0));
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, white);
    waitLabel->setPalette(pal);
    waitLabel->hide();
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setCaption(tr("视频播放"));
#ifdef NOAH_HOST_PORT
    noahOwnLayout(this);
    noahMp4Fill(0);             // the film fills the window
    if (noah_qws_rootless()) {
        const QWidget *page = noahPageOf(parent);
        resize(QMAX(640, page ? page->width() : 0), QMAX(480, page ? page->height() : 0));
        new QObject(this, "noah-qws-whole");
    }
#else
    setFixedSize(320, 240);
#endif
    skinPath = QPEApplication::qpeDir() + m_skininfo[0].path;
    setBackgroundColor(QColor(0, 0, 0));
    titleBar = new VTitleBar(this, "pVTitleBar");
    titleBar->setGeometry(QRect(296, 2, 22, 16));
    titleBar->setProBarSkin(skinPath);
    btnBar = new QBtnBar(this, "pBtnBar");
    btnBar->setGeometry(QRect(0, 186, 320, 54));
    btnBar->setProBarSkin(skinPath, 0);
    Config cfg("qpe");
    cfg.setGroup("Volume");
    int vol = cfg.readNumEntry("VolumePercent", 70);
    oldVolume = getVolume();
    mute = vol == 0;
    volume = vol;
    btnBar->setMutestate(vol == 0);
    btnBar->setVolBarVal(volume);
    list = new VPlayList(this);
    list->setGeometry(218, 80, 100, 120);
    list->hide();
    list->header()->hide();
#ifdef NOAH_HOST_RESIZE
    resizeEvent(0);
#endif
    list->set_list(param->list);
    int max, current;
    list->getmaxnum(current, max);
    btnBar->setpn_btnState(max, current);
    keyFile = 0;
    length = 0;
    getKeyAndVLen();
    InitMp4Media(this);
    QPEApplication::grabKeyboard();
    filter = true;
    btnBar->installEventFilter(this);
    installEventFilter(this);
    QCopChannel::send("QPE/IME", "imeUnableShow()");
    connect(titleBar, SIGNAL(clickCloseBtn()), this, SLOT(close()));
    connect(list, SIGNAL(play()), this, SLOT(playCurVido()));
}

VPlayer::~VPlayer()
{
    DestroyMp4Media();
    SetVolume(oldVolume);
    QCopChannel::send("QPE/IME", "imeEnableShow()");
    if (list) {
        delete list;
        list = 0;
    }
    if (titleBar) {
        delete titleBar;
        titleBar = 0;
    }
    if (btnBar) {
        delete btnBar;
        btnBar = 0;
    }
    if (file) {
        delete file;
        file = 0;
    }
    if (playTimer)
        killTimer(playTimer);
    if (cmdTimer)
        killTimer(cmdTimer);
    if (seekTimer)
        killTimer(seekTimer);
    char s[128];
    sprintf(s, "rm -rf %s", keyFile);
    system(s);
    keyFile = 0;
    QPEApplication::ungrabKeyboard();
    if (waitLabel) {
        delete waitLabel;
        waitLabel = 0;
    }
}

/* The key of the film goes into a file, for the player */
void VPlayer::getKeyAndVLen()
{
    if (param && param->fileName) {
        length = GetVideoFileLength(param->fileName, param->offset);
        fileType = param->fileType;
#ifdef NOAH_HOST_PORT
        key.resize((fileType + 1) * 0x8000);
        const int r = (fileType == 1 ? GetDecryptKey_ : GetDecryptKey)(param->fileName, param->offset,
                                                                       (unsigned char *)key.data());
        return r != -1;
#else
        unsigned char *key = new unsigned char[(fileType + 1) * 0x8000];
        if (key) {
            keyFile = tmpnam(0);        // Vendor bug: a static buffer of the C library
            if (keyFile) {
                printf("%s,m_filetype%d\n", __PRETTY_FUNCTION__, fileType);
                int r;
                if (fileType == 1)
                    r = GetDecryptKey_(param->fileName, param->offset, key);
                else
                    r = GetDecryptKey(param->fileName, param->offset, key);
                if (r == -1) {
                    printf("==suxc>>error: GetDecryptKey error!!!\n");
                } else {
                    FILE *f = fopen(keyFile, "w+");
                    if (!f) {
                        printf("==suxc>>error: open file error!!!\n");
                        char s[128];
                        sprintf(s, "rm -rf %s", keyFile);
                        system(s);
                        keyFile = 0;
                    } else {
                        size_t n = (fileType + 1) * 0x8000;
                        if (fwrite(key, n, 1, f) == n)          // Vendor bug: 1 when it is written
                            printf("==suxc>>error: fwrite error!!!\n");
                        fclose(f);
                    }
                }
            }
            delete key;
        }
#endif
    }
}

void VPlayer::initFirstPlay(QString &timeStart)
{
    if (!list) {
        printf("error(suxc): NULL==pPlayList\n");
        return;
    }
    QListViewItem *item = list->findItem(timeStart);
    if (!item)
        printf("error(suxc): not found item!\n");
    list->setCurrentItem(item);
    list->setSelected(item, true);
    list->getCurFile(file);
    int max, current;
    list->getmaxnum(current, max);
    btnBar->setpn_btnState(max, current);
    cmd = CMD_PLAY;
    run_btncmd();
}

int VPlayer::testdsp()
{
    filter = false;
    btnBar->removeEventFilter(this);
#ifdef NOAH_HOST_PORT           // sounds are mixed
    return 1;
#endif
    int f = open("/dev/dsp", O_WRONLY, 0);
    if (f < 0) {
        printf("ggt--- audio is busy\n");
        return 0;
    }
    printf("ggt--- audio is idle %d\n", f);
    ::close(f);
    system("busybox usleep 100000");
    return 1;
}

bool VPlayer::eventFilter(QObject *o, QEvent *e)
{
    if (o == this && e->type() == QEvent::WindowActivate) {
        if (inactive) {
            Config cfg("qpe");
            cfg.setGroup("Volume");
            int vol = cfg.readNumEntry("VolumePercent", 70);
            if (btnBar)
                btnBar->setVolBarVal(vol);
            if (state == MP4_PAUSE && pausedByOther && cmd == CMD_NONE) {
                cmd = CMD_PLAY;
                cmdTimer = startTimer(1000);
                inactive = false;
            }
        }
        QPEApplication::grabKeyboard();
        return false;
    }
    if (o == this && e->type() == QEvent::WindowDeactivate) {
        if (state == MP4_PLAY) {
            PauseMP4();
            pausedByOther = true;
        }
        cmd = CMD_NONE;
        inactive = true;
        releaseKeyboard();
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

void VPlayer::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
#ifdef NOAH_HOST_PORT
    if (state != MP4_STOP) {
        QPainter(this).fillRect(rect(), black);
        noahMp4Repaint();
    }
#else
    if (state == MP4_PAUSE && !picture.isNull())
        bitBlt(this, 0, 0, &picture, 0, 0, 320, 186);
#endif
}

#ifdef NOAH_HOST_RESIZE
void VPlayer::resizeEvent(QResizeEvent *)
{
    if (!list)
        return;
    titleBar->move(width() - 24, 2);
    btnBar->setPlace(QRect((width() - 320) / 2, height() - 54, 320, 54));
    list->move(width() - 102, height() - 160);
    waitLabel->move(width() / 2 - 40, height() / 2 - 10);
    noahMp4Fill(0);
}
#endif

void VPlayer::closeEvent(QCloseEvent *e)
{
    if (!IsMp4OnIdle()) {
        StopMp4Media();
        system("busybox usleep 400000");
    }
    QDialog::closeEvent(e);
}

void VPlayer::mouseReleaseEvent(QMouseEvent *e)
{
    printf("<<<%s>>>\n", __PRETTY_FUNCTION__);
    if (seekTimer) {
        QWidget::mouseReleaseEvent(e);
        return;
    }
    bool hidden = btnBar->isHide();
    if (!hidden && state == MP4_PLAY) {
        mp4_rect_t r = { 0, 0, 0, 0 };
        ChangeValidRect(&r);
        btnBar->hide();
        titleBar->hide();
        list->hide();
    } else {
        mp4_rect_t r = { 0, 0, 319, 185 };
        ChangeValidRect(&r);
        if (state == MP4_PLAY)
            PauseMP4();
        btnBar->show();
        titleBar->show();
    }
}

void VPlayer::timerEvent(QTimerEvent *e)
{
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
                if (list->next())
                    PlayMP4(PLAY_CURRENT);
                else if (list->first())
                    PlayMP4(PLAY_CURRENT);
            } else {
                close();
            }
        } else {
            int len = -1;
            if (!bGetTime)
                len = curTimeLabTotalTime();
            if (len != total && len > 0) {
                total = len;
                btnBar->setProBarMax(total);
                printf("get player total time %d\n", total);
            }
            int iV = 0;
            if (state == MP4_PLAY && total > 0) {
                iV = curTimeLabPlayingPos();
                btnBar->setProBarVal(iV);
            }
            if (!btnBar->isHide() && state == MP4_PLAY) {
                mp4_rect_t r = { 0, 0, 0, 0 };
                ChangeValidRect(&r);
                btnBar->hide();
                titleBar->hide();
                list->hide();
            }
            printf(">>>>iV=%d\n", iV);
            if (state == MP4_PLAY && total > 0 && iV > 0 && iV >= total) {
                printf(">>>>>>>>iV=%d;m_timelen=%d\n", iV, total);
                StopMP4(1);
                if (playNext) {
                    if (list->next())
                        PlayMP4(PLAY_CURRENT);
                    else if (list->first())
                        PlayMP4(PLAY_CURRENT);
                } else {
                    close();
                }
            }
        }
    } else if (e->timerId() == seekTimer) {
        if (seekTimer) {
            killTimer(seekTimer);
            seekTimer = 0;
            waitLabel->hide();
        }
    }
}

void VPlayer::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        if (list->isVisible())
            list->hide();
        else
            close();
        break;
    case Key_Return:
    case Key_Enter:
        if (state == MP4_PLAY)
            PauseMP4();
        else
            PlayMP4(PLAY_CURRENT);
        break;
    case Key_Left:
    case 0x104f:
        printf("left----\n");
        volume -= 5;
        if (volume < 0)
            volume = 0;
        SetPlayervolume(volume);
        break;
    case Key_Right:
    case 0x104e:
        printf("right---\n");
        volume += 5;
        if (volume > 100)
            volume = 99;
        SetPlayervolume(volume);
        break;
    case Key_Menu:
        mouseReleaseEvent(0);
        e->accept();
        break;
    }
}

void VPlayer::run_btncmd()
{
    if (cmd != CMD_NONE) {
        switch (cmd) {
        case CMD_PLAY:
        if (state == MP4_PAUSE)
            PlayMP4(PLAY_CURRENT);
        else {
            commandPlay(file);
            btnBar->setPlayState(state);
            seekTimer = startTimer(SEEK_TIME);
            waitLabel->show();
        }
            break;
        }
    }
    cmd = CMD_NONE;
}

/* type: what to play; false: nothing there */
bool VPlayer::PlayMP4(PLAY_TYPE type)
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
                titleBar->hide();
                list->hide();
            }
            state = MP4_PLAY;
            pausedByOther = false;
        } else if (list->getCurFile(file)) {
            list->getmaxnum(current, max);
            btnBar->setpn_btnState(max, current);
            commandPlay(file);
        }
        btnBar->setPlayState(state);
        QPEApplication::grabKeyboard();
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
        if (list->childCount() <= 1)
            return false;
        if (state != MP4_STOP) {
            StopMP4(1);
            btnBar->setProBarStop(true);
            system("busybox usleep 100000");
        }
        releaseKeyboard();
        list->setFocus();
        list->show();
        return false;
    }
#ifndef __mips__
    return false;
#endif
}

bool VPlayer::commandPlay(T_LISTCON *f)
{
    printf("%s\n", __PRETTY_FUNCTION__);
    if (!btnBar->isHide() && !playNext) {
        mp4_rect_t r = { 0, 0, 319, 185 };
        ChangeValidRect(&r);
        btnBar->hide();
        titleBar->hide();
        list->hide();
    }
    btnBar->setProBarStop(false);
    if (!playTimer) {
        total = 0;
        playTimer = startTimer(500);
        btnBar->setProBarVal(0);
        seekTimer = startTimer(SEEK_TIME);
    }
    printf("fname= %s\n", param->fileName);
    printf("dwOffset= %d\n", param->offset);
    printf("dwLength= %d\n", length);
    printf("pKeyFile= %s\n", keyFile);
    printf("TimeStart= %s\n", f->timeStart.ascii());
    printf("TimeEnd= %s\n", f->timeEnd.ascii());
    timeStart = timeString2Int(f->timeStart);
    if (timeStart < 0)
        return false;
#ifdef NOAH_HOST_PORT
    noahMp4PlayKeyed(param->fileName, GetVideoFileStartOffset(param->fileName, param->offset), length,
                     (const unsigned char *)key.data(), key.size(), timeStart / 10);
#else
    PlayMp4MediaFile(param->fileName, param->offset, length, 0, keyFile, timeStart / 10, fileType);
#endif
    system("busybox usleep 600000");
    state = MP4_PLAY;
    return true;
}

/* The command is run by a timer */
void VPlayer::run_dallycmd(mp4_cmd c)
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

void VPlayer::playCurVido()
{
    run_dallycmd(CMD_PLAY);
    list->hide();
}

void VPlayer::PauseMP4()
{
    PauseMp4Media();
    system("busybox usleep 600000");
    if (state == MP4_PLAY && total > 0) {
        int pos = curTimeLabPlayingPos();
        btnBar->setProBarVal(pos);
    }
    state = MP4_PAUSE;
    btnBar->setPlayState(MP4_PAUSE);
#ifndef NOAH_HOST_PORT
    picture = QPixmap::grabWindow(winId(), 0, 0, 320, 186);
#endif
}

int VPlayer::StopMP4(int redraw)
{
    if (playTimer) {
        killTimer(playTimer);
        playTimer = 0;
    }
    if (!IsMp4OnIdle()) {
        StopMp4Media();
        system("busybox usleep 800000");
    }
    if (state != MP4_STOP) {
        state = MP4_STOP;
        btnBar->setProBarVal(0);
        btnBar->setPlayState(MP4_STOP);
        if (redraw) {
            btnBar->update();
            if (!playNext) {
                repaint();
#ifdef NOAH_HOST_PORT
                if (topData()->qwsManager)
#endif
                QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
                btnBar->show();
                titleBar->show();
            }
        }
    }
    return 1;
}

bool VPlayer::SetPlayervolume(int vol)
{
    volume = vol;
    SetVolume(volume);
    if (mute) {
        mute = false;
        btnBar->setMutestate(false);
    }
    btnBar->setVolBarVal(volume);
#ifndef __mips__            // Vendor bug: no result
    return true;
#endif
}

void VPlayer::setvolMute(bool on)
{
    if (on)
        SetVolume(0);
    else
        SetVolume(volume);
    btnBar->setMutestate(on);
    mute = on;
}

void VPlayer::setMP4playPos(int iTimePos)
{
    if (IsMp4OnIdle())
        return;
    btnBar->setProBarStop(true);
    if (total == iTimePos)
        iTimePos = iTimePos + timeStart - 10;
    else
        iTimePos = iTimePos + timeStart;
    printf("%s:iTimePos=%d iLabStartTime=%d\n", __PRETTY_FUNCTION__, iTimePos, timeStart);
    PlayerSetPlayPosA(3, iTimePos, 0);
    btnBar->setProBarStop(false);
    state = MP4_PLAY;
    btnBar->setPlayState(MP4_PLAY);
}

void VPlayer::mouseDoubleClickEvent(QMouseEvent *e)
{
    printf("<<<%s>>>\n", __PRETTY_FUNCTION__);
    QWidget::mouseDoubleClickEvent(e);
}

int VPlayer::bytesChar2Int(char a, char b)
{
    QString s("");
    bool ok = false;
    s += a;
    s += b;
    int n = s.toInt(&ok);
    if (!ok) {
        n = -1;
        printf("(suxc)error: time digital is not in [0,9]\n");
    }
    return n;
}

/* "[hh:mm:ss]" in 1/10 s, or -1 */
int VPlayer::timeString2Int(const QString &strTime)
{
    if (strTime.length() != 10) {
        printf("error(suxc): strTime's format error!\n");
        return -1;
    }
    const char *s = strTime.ascii();
    int h = bytesChar2Int(s[1], s[2]);
    if (h < 0)
        return -1;
    int m = bytesChar2Int(s[4], s[5]);
    if (m < 0)
        return -1;
    int sec = bytesChar2Int(s[7], s[8]);
    if (sec < 0)
        return -1;
    return h * 36000 + m * 600 + sec * 10;
}

int VPlayer::curTimeLabTotalTime()
{
    if (!file) {
        printf("error: NULL==m_TFileName!\n");
        return -1;
    }
    int iT0 = timeStart;
    int iT1 = timeString2Int(file->timeEnd);
    if (iT0 < 0 || iT1 < 0) {
        printf("error: iT<0\n");
        return -1;
    }
    int iT = iT1 - iT0;
    int iLen = PlayerGetTimeLen();
    printf("iT0=%d;iT1=%d;iLen=%d\n", iT0, iT1, iLen);
    if (iT > iLen)
        iT = iLen;
    return iT;
}

int VPlayer::curTimeLabPlayingPos()
{
    int iCurTime = PlayerGetPosition();
    printf("iCurTime=%d;iLabStartTime=%d\n", iCurTime, timeStart);
    return iCurTime - timeStart;
}
