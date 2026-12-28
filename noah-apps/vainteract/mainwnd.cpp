/*
 * mainwnd.cpp: mainWnd, the film with its subtitle, and speaking after it.
 */
#include "mainwnd.h"

#include <fcntl.h>
#include <iostream>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <qwindowsystem_qws.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include "fillblank.h"
#include "mplayer.h"
#include "msgcluedlg.h"
#include "nmchar.h"
#include "playlist.h"
#include "wordtaxis.h"

#ifdef NOAH_HOST_PORT
#include "../../noah-libs/librecorder/librecorder.h"
#include <qpe/noahresize.h>
#define PlayWAVFile(file) PlayWAVFile(file, 0)
#define usleep(n) ((n) == 500000 ? (usleep)(n) : 0)     // only the pauses to be heard
/* The member stays with the surface the window had first */
#define OWN_PAINTER \
    QPainter painter(this); \
    { QFont font = painter.font(); font.setPointSize(12); painter.setFont(font); }
#else
#define OWN_PAINTER
/* librecorder */
extern "C" {
int InitRecordWAV();
int DestroyRecordWAV();
int RecordWAVFile(char *file);
int StopRecordWAV();
int InitPlayWAV();
int DestroyPlayWAV();
int PlayWAVFile(char *file);
int StopPlayWAV();
int IsPlayWAVOnIdle();
}
#endif

struct SKININFO
{
    int id;
    char name[40];
    char path[256];
};

SKININFO m_skininfo[1] = { { 0, "默认风格", "pics/np1000/vainteract/skin1/" } };

/* The place of the film */
static mp4_rect_t s_filmRect = { 0, 26, 320, 186 };

static const char *s_background = "bg_1.png";
static const char *const s_gray[] = { "sort_gry.png", "fill_gry.png", "repeat_gry.png", "follow_gry.png", "all_gry.png" };
static const char *const s_clicked[] = { "sort_clk.png", "fill_clk.png", "repeat_clk.png", "follow_clk.png", "all_clk.png" };
static const char *const s_normal[] = { "sort.png", "fill.png", "repeat.png", "follow.png", "all.png" };
static const char *const s_language[][2] = {
    { "all.png", "all_clk.png" }, { "eng.png", "eng_clk.png" }, { "chi.png", "chi_clk.png" }
};
static const char *s_hint = "hint_bg2.png";

static bool s_enabled[5];       // the buttons in the title bar

/* The buttons in the title bar change */
#define updateTitle() \
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

#define FIRST WindowDecorationInterface::ExtraA

mainWnd::mainWnd(QWidget *parent, const char *name, WFlags f)
#ifdef NOAH_HOST_PORT
    : NMQWidget(parent, name, f), textRect(0, 161, 319, 35),
#else
    : NMQWidget(parent, name, f), painter(this), textRect(0, 161, 319, 35),
#endif
      filmRect(s_filmRect.left, s_filmRect.top - 26, s_filmRect.right, s_filmRect.bottom - 26),
      unusedRect(85, 50, 150, 60)
{
    subtitles.setAutoDelete(TRUE);
    playMode = MODE_RECT;
    list = 0;
    taxis = 0;
    blank = 0;
    current = 0;
    playTimer = 0;
    cmdTimer = 0;
    language = 0;
    text = "";
    cmd = CMD_NONE;
    pauseState = PAUSE_NONE;
    repeats = 0;
    playNext = false;
    recordPending = false;
    inactive = false;
    aPos = 0;
    bPos = 0;
    study = 0;
    state = MP4_STOP;
    recordState = RECORD_NONE;
    setCaption(tr("vainteract"));
    setName("vainteract");
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
    btnBar = 0;
#else
    resize(320, 240);
#endif
    SetCustomButtons(5);
    clearWFlags(WStyle_Minimize);
    skinPath = QPEApplication::qpeDir() + m_skininfo[0].path;
    setBackgroundColor(white);
    btnBar = new QBtnBar(this, "pBtnBar");
    btnBar->setGeometry(QRect(0, 161, 320, 53));
    btnBar->setProBarSkin(skinPath, 0);
    Config cfg("qpe");
    cfg.setGroup("Volume");
    int vol = cfg.readNumEntry("VolumePercent", 70);
    mute = vol == 0;
    volume = vol == 0 ? 70 : vol;
    btnBar->setMutestate(mute);
    btnBar->setVolBarVal(volume);
    btnBar->setABstate(true);
    btnBar->setScalestate(playMode == MODE_FULL);
    list = new playList(0);
    list->hide();
    btnBar->setpn_btnState(0, 0);
    QString hint = skinPath + s_hint;
    hintPixmap = QPixmap(hint);
    hintRect = QRect((320 - hintPixmap.width()) / 2, (160 - hintPixmap.height()) / 2, hintPixmap.width(),
                     hintPixmap.height());
    codec = QTextCodec::codecForName("gbk");
#ifndef NOAH_HOST_PORT
    QFont font = painter.font();
    font.setPointSize(12);
    painter.setFont(font);
#endif
    brush.setColor(QColor(0, 0, 0));
    brush.setStyle(SolidPattern);
    InitMp4Media(this);
    grabKeyboard();
    filter = true;
    btnBar->installEventFilter(this);
    QTimer::singleShot(0, this, SLOT(testdsp()));
    QCopChannel::send("QPE/IME", "imeUnableShow()");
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

QImage mainWnd::GetButtonImage(WindowDecorationInterface::Button b, int st) const
{
    if (playMode == MODE_FULL)
        return QImage(0);
    QString name("");
    bool down = (st & QWSButton::MouseOver) && (st & QWSButton::Clicked);
    if (state == MP4_STOP || !hasSubtitle) {
        s_enabled[b - FIRST] = false;
        name = skinPath + s_gray[b - FIRST];
    } else if (state == MP4_REPEAT || pauseState == PAUSE_REPEAT) {
        if (b == WindowDecorationInterface::ExtraD) {
            s_enabled[b - FIRST] = false;
            name = skinPath + "follow_gry.png";
        } else {
            s_enabled[b - FIRST] = true;
            if (b == WindowDecorationInterface::ExtraC)
                name = skinPath + (down ? "repeat_stp_grp.png" : "repeat_stp_clk.png");
            else if (b == WindowDecorationInterface::ExtraE)
                name = skinPath + (down ? s_language[language][1] : s_language[language][0]);
            else
                name = skinPath + (down ? s_clicked[b - FIRST] : s_normal[b - FIRST]);
        }
    } else if (state == MP4_AB || pauseState == PAUSE_AB) {
        if (b == WindowDecorationInterface::ExtraC || b == WindowDecorationInterface::ExtraD) {
            s_enabled[b - FIRST] = false;
            name = skinPath + s_gray[b - FIRST];
        } else {
            s_enabled[b - FIRST] = true;
            if (b == WindowDecorationInterface::ExtraE)
                name = skinPath + (down ? s_language[language][1] : s_language[language][0]);
            else
                name = skinPath + (down ? s_clicked[b - FIRST] : s_normal[b - FIRST]);
        }
    } else if (state == MP4_PERSONATE) {
        if (b == WindowDecorationInterface::ExtraD) {
            s_enabled[b - FIRST] = true;
            name = skinPath + (down ? "follow_stp_grp.png" : "follow_stp_clk.png");
        } else {
            s_enabled[b - FIRST] = false;
            name = skinPath + s_gray[b - FIRST];
        }
    } else {
        s_enabled[b - FIRST] = true;
        if (b == WindowDecorationInterface::ExtraE)
            name = skinPath + (down ? s_language[language][1] : s_language[language][0]);
        else
            name = skinPath + (down ? s_clicked[b - FIRST] : s_normal[b - FIRST]);
    }
    if (name.length() != 0)
        return QImage(name);
    return QImage(0);
}

void mainWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (playMode == MODE_FULL)
        return;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (s_enabled[0])
            enterWordTaxis();
        break;
    case WindowDecorationInterface::ExtraB:
        if (s_enabled[1])
            enterFillBlank();
        break;
    case WindowDecorationInterface::ExtraC:
        if (s_enabled[2]) {
            enterRepeatPlay();
            updateTitle();
        }
        break;
    case WindowDecorationInterface::ExtraD:
        if (s_enabled[3]) {
            enterPersonate();
            updateTitle();
        }
        break;
    case WindowDecorationInterface::ExtraE:
        if (s_enabled[4]) {
            language = (language + 1) % 3;
            if (!current)
                return;
            if (!current->text.isEmpty()) {
                int pos = current->text.find(QRegExp("[\r\n]"));
                if (language == 1 && pos != -1)
                    text = current->text.left(pos + 1);
                else if (language == 2 && pos != -1) {
                    text = current->text.right(current->text.length() - pos - 1);
                    text.replace(QRegExp("[\r\n]"), "");
                } else
                    text = current->text;
                if (!text.isEmpty() && btnBar->isHide()) {
                    OutputMsg(textRect, QPixmap(), codec->toUnicode(text.latin1()), AlignLeft, white, 12);
                }
            }
            updateTitle();
        }
        break;
    }
}

/* The first line of the sentence; while playing, the sentence before */
bool mainWnd::enterWordTaxis()
{
    if (state == MP4_PLAY)
        current = subtitles.prev();
    if (!current) {
        if (state == MP4_PLAY)
            current = subtitles.next();
        return false;
    }
    if (current->text.isEmpty())
        return false;
    QString line("");
    QString all(current->text);
    int pos = current->text.find(QRegExp("[\r\n]"));
    if (pos != -1)
        line = current->text.left(pos + 1);
    if (state == MP4_PLAY)
        current = subtitles.next();
    if (line.isEmpty())
        return false;
    PauseMP4();
    study = 1;
    usleep(200000);
    if (!taxis) {
        QString name = skinPath + s_background;
        QPixmap background(name);
        taxis = new wordTaxis(0);
        taxis->setBackgroundPixmap(background);
    }
    releaseKeyboard();
    taxis->showMaximized();
    taxis->setString(line);
    taxis->setResult(all);
    hide();
    // Vendor bug: no result
#ifndef __mips__
    return true;
#endif
}

bool mainWnd::enterFillBlank()
{
    if (state == MP4_PLAY)
        current = subtitles.prev();
    if (!current) {
        if (state == MP4_PLAY)
            current = subtitles.next();
        return false;
    }
    if (current->text.isEmpty())
        return false;
    QString line("");
    QString all(current->text);
    int pos = current->text.find(QRegExp("[\r\n]"));
    if (pos != -1)
        line = current->text.left(pos + 1);
    if (state == MP4_PLAY)
        current = subtitles.next();
    if (line.isEmpty())
        return false;
    PauseMP4();
    study = 1;
    usleep(200000);
    if (!blank) {
        QString name = skinPath + s_background;
        QPixmap background(name);
        blank = new fillBlank(0);
        blank->setBackgroundPixmap(background);
    }
    releaseKeyboard();
    blank->showMaximized();
    blank->setString(line);
    blank->setResult(all);
    hide();
    // Vendor bug: no result
#ifndef __mips__
    return true;
#endif
}

mainWnd::~mainWnd()
{
    DestroyMp4Media();
    QCopChannel::send("QPE/IME", "imeEnableShow()");
    if (list)
        delete list;
    if (taxis)
        delete taxis;
    if (blank)
        delete blank;
}

void mainWnd::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
#ifdef NOAH_HOST_PORT
    const int bottom = height() - 54;
    const bool sound = state == MP4_REPEAT || state == MP4_PERSONATE || pauseState == PAUSE_REPEAT;
    OWN_PAINTER
    if (state != MP4_STOP) {
        if (!sound)
            painter.fillRect(0, 0, width(), bottom, black);
        painter.fillRect(0, bottom, width(), 54, black);
        noahMp4Repaint();
        if (sound && state != MP4_PAUSE && !hint.isEmpty())
            OutputMsg(hintRect, hintPixmap, hint, AlignCenter, blue, 16);
    }
    painter.setPen(white);
    painter.drawLine(0, bottom, width(), bottom);
#else
    painter.setPen(white);
    painter.drawLine(0, 160, 320, 160);
#endif
    if (!text.isEmpty() && btnBar->isHide()) {
        OutputMsg(textRect, QPixmap(), codec->toUnicode(text.latin1()), AlignLeft, white, 12);
    }
}

#ifdef NOAH_HOST_RESIZE
void mainWnd::resizeEvent(QResizeEvent *)
{
    if (!btnBar)
        return;
    const QRect film(0, 0, width(), height() - 54);
    noahMp4Fill(&film);
    textRect = QRect(0, height() - 53, width() - 1, 35);
    hintRect.moveCenter(film.center());
    btnBar->setPlace(QRect((width() - 320) / 2, height() - 53, 320, 53));
}
#endif

void mainWnd::timerEvent(QTimerEvent *e)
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
                if (list->next() || list->first())
                    PlayMP4(PLAY_CURRENT);
            }
            return;
        }
        int len = PlayerGetTimeLen();
        if (len != total && len > 0) {
            total = len;
            btnBar->setProBarMax(total);
            btnBar->setProBarStop(false);
        }
        position = readPlayPos();
        if (!btnBar->isHide() && state != MP4_STOP && (playMode == MODE_FULL || hasSubtitle)) {
            struct timeval tv;
            gettimeofday(&tv, 0);
            if (tv.tv_sec - btnBar->lastTime.tv_sec > 5) {
                mp4_rect_t r = { 0, 0, 0, 0 };
                ChangeValidRect(&r);
                btnBar->hide();
            }
        }
        switch (state) {
        case MP4_REPEAT:
            if (position >= current->end && cmd == CMD_NONE) {
                cmd = CMD_REPEAT;
                cmdTimer = startTimer(10);
            }
            break;
        case MP4_PERSONATE:
            if (recordState == RECORD_RUN && recordTime && cmd == CMD_NONE) {
                struct timeval tv;
                gettimeofday(&tv, 0);
                if (tv.tv_sec - startTime.tv_sec > recordTime) {
                    cmd = CMD_RECORD_END;
                    cmdTimer = startTimer(50);
                }
            } else if (recordState == REPLAY_RUN && recordTime && cmd == CMD_NONE) {
                struct timeval tv;
                gettimeofday(&tv, 0);
                if (tv.tv_sec - startTime.tv_sec > recordTime) {
                    cmd = CMD_REPLAY_END;
                    cmdTimer = startTimer(50);
                }
            } else if (position >= current->end && !recordPending) {
                recordPending = true;
                cmd = CMD_PERSONATE;
                cmdTimer = startTimer(10);
            }
            break;
        case MP4_AB:
            if (position >= bPos && cmd == CMD_NONE) {
                cmd = CMD_REPEAT_AB;
                cmdTimer = startTimer(50);
                break;
            }
        default:
            if (pauseState == PAUSE_PERSONATE) {
                struct timeval tv;
                gettimeofday(&tv, 0);
                if (tv.tv_sec - startTime.tv_sec < 5)
                    return;
                PlayMP4(PLAY_CURRENT);
            }
            if (state != MP4_PAUSE) {
                btnBar->setProBarVal(position);
                if (btnBar->isHide() && playMode != MODE_FULL) {
                    if (current && position >= current->start && position <= current->end)
                        return;
                    SUBTITLE_INFO *info = findSubtitle(position);
                    if (info != current) {
                        current = info;
                        updateSubtitle();
                    }
                }
            }
        }
    }
}

void mainWnd::run_btncmd()
{
    if (cmd != CMD_NONE) {
        switch (cmd) {
        case CMD_PLAY:
            if (state != MP4_PAUSE) {
                commandPlay(file);
                btnBar->setPlayState(state);
                break;
            }
        case CMD_CONTINUE:
            PlayMP4(PLAY_CURRENT);
            break;
        case CMD_REPEAT:
            if (repeats > 50)
                enterRepeatPlay();
            else {
                PauseMp4Media();
                printf("ggt----access repeatrun\n");
                usleep(500000);
                int from = current->start - 4, to = current->end;
                repeats++;
                PlayerSetPlayPosA(1, from, to);
            }
            break;
        case CMD_REPEAT_AB:
            if (repeats > 50)
                setMP4playAB(0, 0);
            else {
                PauseMp4Media();
                usleep(500000);
                repeats++;
                PlayerSetPlayPosA(2, aPos, bPos);
            }
            break;
        case CMD_PERSONATE:
            PauseMp4Media();
            usleep(500000);
            cmd = CMD_RECORD;
            run_btncmd();
            break;
        case CMD_RECORD:
            Recordenter();
            break;
        case CMD_RECORD_END:
            Recordstop(false);
            usleep(500000);
            cmd = CMD_REPLAY;
            run_btncmd();
            break;
        case CMD_REPLAY:
            Replayenter();
            break;
        case CMD_REPLAY_END:
            Replaystop();
            usleep(200000);
            state = MP4_PAUSE;
            gettimeofday(&startTime, 0);
            pauseState = PAUSE_PERSONATE;
            btnBar->setPlayState(MP4_PAUSE);
            updateTitle();
            break;
        }
    }
    cmd = CMD_NONE;
}

bool mainWnd::eventFilter(QObject *o, QEvent *e)
{
    if (o == this && e->type() == QEvent::WindowActivate) {
        if (inactive && state == MP4_PAUSE
            && (pauseState == PAUSE_PLAY || pauseState == PAUSE_AB || pauseState == PAUSE_REPEAT)) {
            if (study)
                return false;
            cmd = CMD_PLAY;
            cmdTimer = startTimer(500);
            inactive = false;
        }
        grabKeyboard();
        return false;
    }
    if (o == this && e->type() == QEvent::WindowDeactivate) {
        if (state == MP4_PERSONATE) {
            if (recordState == RECORD_RUN || recordState == RECORD_PAUSE)
                Recordstop(true);
            else if (recordState == REPLAY_RUN || recordState == REPLAY_PAUSE)
                Replaystop();
            PlayerSetPlayPosA(0, 0, 0);
            PauseMP4();
        } else if (state == MP4_PLAY || state == MP4_AB || state == MP4_REPEAT)
            PauseMP4();
        cmd = CMD_NONE;
        inactive = true;
        repaint();
        updateTitle();
        return false;
    }
    if (o == this && e->type() == QEvent::KeyPress) {
        if (filter) {
            printf("ignore this key Press\n");
            return true;
        }
        QKeyEvent *k = (QKeyEvent *)e;
        switch (k->key()) {
        case Key_Escape:
            if (IsMp4OnIdle())
                close();
            else if (aPos || bPos) {
                if (state == MP4_AB)
                    setMP4playAB(0, 0);
                else {
                    bPos = 0;
                    aPos = 0;
                    btnBar->setABstate(true);
                }
                updateTitle();
            } else if (state == MP4_PERSONATE) {
                enterPersonate();
                updateTitle();
            } else if (state == MP4_REPEAT)
                enterRepeatPlay();
            else if (playMode == MODE_FULL)
                setFullScreen(false);
            else {
                playNext = false;
                StopMP4(1);
                close();
            }
            break;
        case Key_Return:
        case Key_Enter:
            if (study || state == MP4_PERSONATE)
                return false;
            if (state == MP4_PAUSE || state == MP4_STOP)
                PlayMP4(PLAY_CURRENT);
            else
                PauseMP4();
            break;
        case Key_Up:
            PlayMP4(PLAY_PREVIOUS);
            break;
        case Key_Down:
            PlayMP4(PLAY_NEXT);
            break;
        case Key_Left:
            volume -= 5;
            if (volume < 0)
                volume = 0;
            Setvolume(volume);
            break;
        case Key_Right:
            volume += 5;
            if (volume > 100)
                volume = 99;
            Setvolume(volume);
            break;
        case Key_Menu:
            mouseReleaseEvent(0);
            k->accept();
            return true;
        }
        return false;
    }
    if (filter && o == btnBar && (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease)) {
        printf("ignore pBtnbar mount event \n");
        return true;
    }
    return false;
}

/* type: what to play; false: nothing there */
bool mainWnd::PlayMP4(PLAY_TYPE type)
{
    int max, count;
    switch (type) {
    case PLAY_CURRENT:
        if (state == MP4_PLAY)
            return true;
        if (state == MP4_PAUSE) {
            if (pauseState == PAUSE_REPEAT) {
                printf("ggt----------m_pausestate==pause_repeat\n");
                if (!text.isEmpty() && btnBar->isHide()) {
                    OutputMsg(textRect, QPixmap(), codec->toUnicode(text.latin1()), AlignLeft, white, 12);
                }
                PlayerSetPlayPosA(1, current->start, current->end);
                OutputMsg(hintRect, hintPixmap, tr("Repeat Playing"), AlignCenter, blue, 16);
                state = MP4_REPEAT;
            } else if (pauseState == PAUSE_AB) {
                if (!text.isEmpty() && btnBar->isHide()) {
                    OutputMsg(textRect, QPixmap(), codec->toUnicode(text.latin1()), AlignLeft, white, 12);
                }
                state = MP4_AB;
                ContinueMp4MediaPlay();
            } else {
                if (pauseState == PAUSE_PERSONATE)
                    PlayerSetPlayPosA(0, 0, 0);
                state = MP4_PLAY;
                ContinueMp4MediaPlay();
            }
            pauseState = PAUSE_NONE;
        } else if (list->getCurFile(file)) {
            list->getmaxnum(count, max);
            btnBar->setpn_btnState(max, count);
            std::cout << "setbtn state maxn, curn" << std::endl;
            commandPlay(file);
            std::cout << "commandpaly m_fileName" << std::endl;
            state = MP4_PLAY;
        }
        btnBar->setPlayState(state);
        grabKeyboard();
        return true;
    case PLAY_PREVIOUS:
        if (!list->previous())
            return false;
        StopMP4(0);
        btnBar->setProBarStop(true);
        playMode = MODE_RECT;
        return PlayMP4(PLAY_CURRENT);
    case PLAY_NEXT:
        if (!list->next())
            return false;
        StopMP4(0);
        btnBar->setProBarStop(true);
        playMode = MODE_RECT;
        return PlayMP4(PLAY_CURRENT);
    case PLAY_OPEN:
        if (state != MP4_STOP) {
            StopMP4(1);
            PlayerSetPlayPosA(0, 0, 0);
            btnBar->setProBarStop(true);
            usleep(200000);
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

bool mainWnd::commandPlay(char *)
{
    OWN_PAINTER
    bool ok;
    printf("initSubtitleFile is 1111111111111111\n");
    initSubtitleFile(file, fileStart, fileSize, fileKey);
    printf("initSubtitleFile is 2222222222222222\n");
    current = subtitles.first();
    if (!btnBar->isHide() && !playNext) {
        mp4_rect_t r = { 0, 0, 320, 185 };
        ChangeValidRect(&r);
        btnBar->show();
        updateTitle();
    } else
        painter.fillRect(textRect, QBrush(QColor(0, 0, 0)));
    if (fileStart) {
        if (playMode == MODE_FULL)
            ChangePlayMode(0, playMode);
        else
            ChangePlayMode(&s_filmRect, playMode);
        ok = PlayMp4MediaFile(file, fileStart, fileSize, &s_filmRect, fileKey);
    } else
        ok = PlayMp4MediaFileA(file, &s_filmRect, playMode);
    btnBar->setProBarStop(false);
    state = MP4_PLAY;
    playTimer = startTimer(100);
#ifdef NOAH_HOST_PORT           // black beside the buttons
    pauseState = PAUSE_NONE;
    update();
#endif
    return ok;
}

/*
 * The subtitles are in the film or in a file .srt next to it. A film with subtitles: "AVM",
 * int start of the film, int key; to start subtitles, XORed with key; the film, XORed too.
 */
bool mainWnd::initSubtitleFile(const char *name, int &start, int &size, int &key)
{
    start = 0;
    size = 0;
    hasSubtitle = false;
    key = 0;
    text = "";
    subtitles.clear();
    QString s = codec->toUnicode(name);
    if (!QFile::exists(s))
        return false;
    QFile f;
    f.setName(s);
    if (f.open(IO_ReadOnly)) {
        int length = f.size();
        char buf[2048];
        memset(buf, 0, sizeof(buf));
        f.readBlock(buf, 4);
        if (strcmp(buf, "AVM") == 0) {
            f.readBlock((char *)&start, 4);
            f.readBlock((char *)&key, 4);
            size = length - start;
            subtitleFile.setName("/tmp/subtitle~");
#ifdef NOAH_HOST_PORT
            QFile::remove("/tmp/subtitle~");    // one left by a crash
#endif
            if (subtitleFile.open(IO_ReadWrite)) {
                int pos = 12;
                while (pos < start) {
                    int n = start - pos;
                    if (n > 2048)
                        n = 2048;
                    n = f.readBlock(buf, n);
#ifndef __mips__
                    if (n <= 0)                 // Vendor bug: never ends
                        break;
#endif
                    for (int i = 0; i < n; i++)
                        buf[i] ^= key;
                    subtitleFile.writeBlock(buf, n);
                    pos += n;
                }
                printf("avm play ============22222222\n");
                hasSubtitle = true;
                subtitleFile.at(0);
                printf("avm play ============44444\n");
                while (loadSubtitle())
                    ;
                subtitleFile.close();
                printf("avm play ============333333333333\n");
            }
            f.close();
#ifdef NOAH_HOST_PORT
            QFile::remove("/tmp/subtitle~");
#else
            system("rm -f /tmp/subtitle~");
#endif
        } else {
            f.close();
            start = 0;
            size = 0;
            key = 0;
            int pos = s.findRev(".");
            s.replace(pos, s.length() - pos, ".srt");
            if (!QFile::exists(s))
                return false;
            {
                hasSubtitle = true;
                subtitleFile.setName(s);
                if (subtitleFile.open(IO_ReadOnly)) {
                    while (loadSubtitle())
                        ;
                    subtitleFile.close();
                }
            }
        }
    } else
        return false;
    // Vendor bug: no result
#ifndef __mips__
    return true;
#endif
}

/* One sentence: number; from --> to; lines; an empty line. false: the end.
 * Vendor bug: without an empty line at the end the last one is lost. */
bool mainWnd::loadSubtitle()
{
    char line[257];
    QString s;
    if (!subtitleFile.isOpen())
        return false;
    while (subtitleFile.readLine(line, 256) != -1) {
        s = line;
        s = s.simplifyWhiteSpace();
        s.replace(QRegExp("[\r\n]"), "");
        if (s.isEmpty())
            continue;
        s.find(QRegExp(">"));
        break;
    }
    SUBTITLE_INFO *info = new SUBTITLE_INFO;
    if (subtitleFile.readLine(line, 256) != -1) {
        int h, m, sec, ms;
#ifndef __mips__
        h = m = sec = ms = 0;
#endif
        s = line;
        s = s.simplifyWhiteSpace();
        s.replace(QRegExp("[\r\n]"), "");
        if (s.isEmpty()) {
            delete info;
            return true;
        }
        int pos = s.find(QRegExp(">"));
        if (pos <= 0) {
            delete info;
            return true;
        }
        sscanf(s.ascii(), "%d:%d:%d,%d", &h, &m, &sec, &ms);
        info->start = (h * 3600 + m * 60 + sec) * 10 + (ms + 50) / 100;
        s.remove(0, pos + 1);
        s = s.simplifyWhiteSpace();
        sscanf(s.ascii(), "%d:%d:%d,%d", &h, &m, &sec, &ms);
        info->end = (h * 3600 + m * 60 + sec) * 10 + (ms + 50) / 100;
    }
    info->text = "";
    while (subtitleFile.readLine(line, 256) != -1) {
        s = line;
        s = s.simplifyWhiteSpace();
        s.replace(QRegExp("[\r\n]"), "");
        if (s.isEmpty()) {
            if (info->text.isEmpty()) {
                delete info;
                return false;
            }
            subtitles.append(info);
            return true;
        }
        if (!info->text.isEmpty())
            info->text += QString("\n");
        info->text += s;
    }
    subtitleFile.close();
#ifdef NOAH_HOST_PORT           // Vendor bug: the last one is lost
    if (!info->text.isEmpty()) {
        subtitles.append(info);
        return false;
    }
#endif
    delete info;
    return false;
}

void mainWnd::updateSubtitle()
{
    static int shown = 0;
    if (!current)
        text = "";
    else {
        int pos;
        switch (language) {
        case 1:
            pos = current->text.find(QRegExp("[\r\n]"));
            if (pos != -1)
                text = current->text.left(pos + 1);
            else
                text = current->text;
            break;
        case 2:
            pos = current->text.find(QRegExp("[\r\n]"));
            if (pos != -1) {
                text = current->text.right(current->text.length() - pos - 1);
                text.replace(QRegExp("[\r\n]"), "");
            } else
                text = current->text;
            break;
        default:
            text = current->text;
            break;
        }
    }
    if (!text.isEmpty()) {
        OutputMsg(textRect, QPixmap(), codec->toUnicode(text.latin1()), AlignLeft, white, 12);
        shown = 1;
    } else if (shown) {
        OutputMsg(textRect, QPixmap(), QString(), AlignLeft, white, 12);
    }
}

/* Begins and ends repeating the sentence */
void mainWnd::enterRepeatPlay()
{
    if (current) {
        if (state == MP4_REPEAT) {
            PlayerSetPlayPosA(0, 0, 0);
            state = MP4_PLAY;
            ContinueMp4MediaPlay();
            updateTitle();
            btnBar->setPlayState(state);
        } else {
            if (pauseState == PAUSE_PERSONATE)
                PlayerSetPlayPosA(0, 0, 0);
            PlayerSetPlayPosA(1, current->start - 4, current->end);
            state = MP4_REPEAT;
            repaint();
            updateTitle();
            btnBar->setPlayState(state);
            OutputMsg(hintRect, hintPixmap, tr("Repeat Playing"), AlignCenter, blue, 16);
        }
        pauseState = PAUSE_NONE;
        repeats = 0;
    }
}

/* Begins and ends speaking after the film: the sentence, record, replay */
bool mainWnd::enterPersonate()
{
    if (!current)
        return false;
    if (state != MP4_PERSONATE) {
        int pos = PlayerGetPosition();
        int from = current->start - 4, to = current->end;
        savedPos = pos;
        recordPending = true;
        state = MP4_PERSONATE;
        recordTime = 0;
        recordState = RECORD_NONE;
        PlayerSetPlayPosA(1, from, to);
        recordPending = false;
        btnBar->setPlayState(state);
        usleep(100000);
        repaint();
        OutputMsg(hintRect, hintPixmap, tr("play original vol"), AlignCenter, blue, 16);
    } else {
        state = MP4_PLAY;
        if (recordState == RECORD_RUN)
            Recordstop(true);
        else if (recordState == REPLAY_RUN)
            Replaystop();
        usleep(500000);
        recordPending = false;
        PlayerSetPlayPosA(0, 0, 0);
        state = MP4_PLAY;
        btnBar->setPlayState(state);
    }
    // Vendor bug: no result
#ifndef __mips__
    return true;
#endif
}

void mainWnd::Recordenter()
{
    strcpy(recordFile, "/tmp/record01.wav");
    if (recordState != RECORD_NONE)
        return;
    if (!current) {
        OutputMsg(hintRect, hintPixmap, tr("no subtitle"), AlignCenter, blue, 16);
        return;
    }
    QString line("");
    int pos = current->text.find(QRegExp("[\r\n]"));
    if (pos != -1)
        line = current->text.left(pos + 1);
    if (line.isEmpty()) {
        OutputMsg(hintRect, hintPixmap, tr("no subtitle"), AlignCenter, blue, 16);
        return;
    }
    if (InitRecordWAV() < 0) {
        recordState = RECORD_NONE;
        usleep(100000);
        printf("initrecord wav fail\n");
        OutputMsg(hintRect, hintPixmap, tr("InitRecordWAV error"), AlignCenter, blue, 16);
        return;
    }
    usleep(600000);
    OutputMsg(hintRect, hintPixmap, tr("recording"), AlignCenter, blue, 16);
    recordTime = (current->end - current->start) / 10 + 3;
    recordState = RECORD_RUN;
    gettimeofday(&startTime, 0);
    if (RecordWAVFile(recordFile) < 0) {
        recordState = RECORD_NONE;
        recordTime = 0;
        usleep(100000);
        printf("record wavfile fail\n");
        OutputMsg(hintRect, hintPixmap, tr("InitRecordWAV error"), AlignCenter, blue, 16);
        StopRecordWAV();
    }
}

void mainWnd::closeEvent(QCloseEvent *)
{
    if (!IsMp4OnIdle()) {
        if (recordState == RECORD_RUN)
            Recordstop(true);
        else if (recordState == REPLAY_RUN)
            Replaystop();
        PlayerSetPlayPosA(0, 0, 0);
        playNext = false;
        StopMp4Media();
        usleep(400000);
    }
    qApp->quit();
}

void mainWnd::Recordstop(bool)
{
    if (recordState == RECORD_RUN || recordState == RECORD_PAUSE) {
        QString s("");
        recordState = RECORD_NONE;
        StopRecordWAV();
        DestroyRecordWAV();
    }
}

void mainWnd::Replayenter()
{
    if (recordState == RECORD_RUN)
        return;
    if (recordState != RECORD_NONE)
        return;
    recordState = REPLAY_RUN;
    QString name(recordFile);
    if (!QFile::exists(name)) {
        recordState = RECORD_NONE;
        usleep(100000);
        OutputMsg(hintRect, hintPixmap, tr("no file"), AlignCenter, blue, 16);
        return;
    }
    OutputMsg(hintRect, hintPixmap, tr("replaying"), AlignCenter, blue, 16);
    if (InitPlayWAV() < 0) {
        recordState = RECORD_NONE;
        usleep(100000);
        OutputMsg(hintRect, hintPixmap, tr("is busy"), AlignCenter, blue, 16);
        return;
    }
    gettimeofday(&startTime, 0);
    if (PlayWAVFile(recordFile) < 0) {
        recordState = RECORD_NONE;
        usleep(100000);
        OutputMsg(hintRect, hintPixmap, tr("is busy"), AlignCenter, blue, 16);
        DestroyPlayWAV();
        return;
    }
    usleep(100000);
}

void mainWnd::Replaystop()
{
    if (recordState == REPLAY_RUN || recordState == REPLAY_PAUSE) {
        recordState = RECORD_NONE;
        recordTime = 0;
        OutputMsg(hintRect, hintPixmap, tr("record over"), AlignCenter, blue, 16);
        if (!IsPlayWAVOnIdle())
            StopPlayWAV();
        DestroyPlayWAV();
    }
}

/* s in r; without background the characters of nmchar.h are possible */
void mainWnd::OutputMsg(const QRect &r, const QPixmap &background, const QString &s, int align, const QColor &color,
                        int size)
{
    OWN_PAINTER
#ifdef NOAH_HOST_PORT
    if (!background.isNull())
        hint = s;
#endif
    if (background.isNull())
        painter.fillRect(r, QBrush(QColor(0, 0, 0)));
    else {
        painter.fillRect(r.x(), r.y() + 12, r.width() - 1, r.height() - 25, QBrush(painter.backgroundColor()));
        QPoint p = r.topLeft(); painter.drawPixmap(p, background);
    }
    if (!s.isEmpty()) {
        if (size != -1) {
            QFont font = painter.font();
            font.setPointSize(size);
            painter.setFont(font);
        }
        if (color.isValid())
            painter.setPen(color);
        if (!background.isNull())
            painter.drawText(r, align, s);
        else {
            QString gbk = codec->fromUnicode(s);
            QRect place(r.x() + 2, r.y() + 2, r.right() - 2, r.bottom());
            NM_RowTextOut(&painter, place, gbk.ascii());
        }
    }
}

void mainWnd::PauseMP4()
{
    if (state == MP4_PLAY)
        pauseState = PAUSE_PLAY;
    else if (state == MP4_AB)
        pauseState = PAUSE_AB;
    else if (state == MP4_REPEAT) {
        pauseState = PAUSE_REPEAT;
        repaint();
    } else
        pauseState = PAUSE_NONE;
    state = MP4_PAUSE;
    PauseMp4Media();
    btnBar->setPlayState(state);
    updateTitle();
#ifdef NOAH_HOST_PORT
    if (pauseState == PAUSE_REPEAT)
        update();
#endif
}

int mainWnd::StopMP4(int redraw)
{
    if (playTimer) {
        killTimer(playTimer);
        playTimer = 0;
    }
    if (!IsMp4OnIdle()) {
        pauseState = PAUSE_NONE;
        btnBar->setProBarVal(0);
        btnBar->setProBarStop(false);
        StopMp4Media();
        usleep(150000);
    }
    if (state != MP4_STOP) {
        text = "";
        if (aPos || bPos) {
            aPos = 0;
            bPos = 0;
            btnBar->setABstate(true);
        }
        state = MP4_STOP;
        btnBar->setPlayState(MP4_STOP);
        if (!redraw)
            return 1;
        if (!playNext) {
            playMode = MODE_RECT;
            repaint();
            updateTitle();
            btnBar->show();
        }
    }
    // Vendor bug: no result
#ifndef __mips__
    return 1;
#endif
}

/* Not called with true */
void mainWnd::setFullScreen(bool full)
{
    if (state != MP4_PLAY)
        return;
    if (full) {
        playMode = MODE_FULL;
        mp4_rect_t r = { 0, 0, 320, 186 };
        ChangeValidRect(&r);
        mp4_rect_t screen = { 0, 0, 320, 240 };
        ChangePlayMode(&screen, playMode);
        btnBar->setScalestate(true);
    } else {
        playMode = MODE_RECT;
        ChangeValidRect(&s_filmRect);
        ChangePlayMode(&s_filmRect, playMode);
        usleep(100000);
        OWN_PAINTER
        painter.setPen(white);
        painter.drawLine(0, 160, 320, 160);
        btnBar->setScalestate(false);
        updateTitle();
    }
}

/* Shows or hides the bar with the buttons */
void mainWnd::mouseReleaseEvent(QMouseEvent *)
{
    if (!btnBar->isHide()) {
        if (state != MP4_STOP && (playMode == MODE_FULL || hasSubtitle)) {
            mp4_rect_t r = { 0, 0, 0, 0 };
            ChangeValidRect(&r);
            btnBar->hide();
        }
    } else {
        if (hasSubtitle && playMode != MODE_FULL) {
            ChangeValidRect(&s_filmRect);
            usleep(100000);
            updateTitle();
        } else {
            mp4_rect_t r = { 0, 0, 320, 186 };
            ChangeValidRect(&r);
            usleep(100000);
        }
        btnBar->show();
    }
}

void mainWnd::setMP4playPos(int pos)
{
    if (!IsMp4OnIdle() && state != MP4_PERSONATE && state != MP4_REPEAT && (aPos == 0 || bPos == 0)) {
        btnBar->setProBarStop(true);
        if (btnBar->isHide())
#ifdef NOAH_HOST_PORT
            QPainter(this).fillRect(textRect, QBrush(QColor(0, 0, 0)));
#else
            painter.fillRect(textRect, QBrush(QColor(0, 0, 0)));
#endif
        if (total == pos)
            pos -= 10;
        PlayerSetPlayPosA(3, pos, 0);
        btnBar->setProBarStop(false);
        state = MP4_PLAY;
        btnBar->setPlayState(state);
    }
}

QString mainWnd::GetButtonTip(WindowDecorationInterface::Button b)
{
    static const QString tip[] = { tr("taxis"), tr("fill a vacancy"), tr("reread"), tr("follow read"), tr("switch subtitle") };

    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
        if (state != MP4_PERSONATE)
            return tip[b - FIRST];
        break;
    }
    return NMTitleButtonsInterface::GetButtonTip(b);
}

SUBTITLE_INFO *mainWnd::findSubtitle(int t)
{
    unsigned int time = t;
    if (subtitles.isEmpty())
        return 0;
    SUBTITLE_INFO *info = subtitles.current();
    if (!info)
        info = subtitles.first();
    if (!info)
        return 0;
    if (time <= info->end && time >= info->start)
        return info;
    if (time > info->end) {
        while (info) {
            if (time < info->start)
                return 0;
            if (time < info->end)
                return info;
            info = subtitles.next();
        }
    } else {
        while (info) {
            if (time >= info->start && time < info->end)
                return info;
            if (time > info->end)
                return 0;
            info = subtitles.prev();
        }
    }
    return info;
}

/* The command is run by a timer */
void mainWnd::run_dallycmd(mp4_cmd c)
{
    if (c == CMD_PLAY) {
        if (list->getCurFile(file)) {
            int count, max;
            list->getmaxnum(count, max);
            btnBar->setpn_btnState(max, count);
            cmd = c;
            cmdTimer = startTimer(500);
        }
    }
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

/* Repeats from a to b; ends it if it runs */
void mainWnd::setMP4playAB(int a, int b)
{
    if (state == MP4_AB) {
        PlayerSetPlayPosA(0, 0, 0);
        state = MP4_PLAY;
        aPos = 0;
        bPos = 0;
        btnBar->setABstate(true);
        repeats = 0;
    } else if (a && b) {
        if (a > b) {
            aPos = b;
            bPos = a;
        } else {
            aPos = a;
            bPos = b;
        }
        state = MP4_AB;
        btnBar->setPlayState(state);
    } else {
        state = MP4_PLAY;
        btnBar->setABstate(false);
    }
}

int mainWnd::readPlayPos()
{
    return PlayerGetPosition();
}

void mainWnd::mouseDoubleClickEvent(QMouseEvent *)
{
    playNext = true;
}

int mainWnd::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}
