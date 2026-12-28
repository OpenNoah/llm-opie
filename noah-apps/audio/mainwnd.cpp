#include "mainwnd.h"

#include <iostream>
#include <qapplication.h>
#include <qheader.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qpe/noahrootfs.h>     // NOAH_PATH_C: host builds
#include <qpe/noahstage.h>
#ifdef NOAH_HOST_PORT
#include <qfileinfo.h>
#include <qpe/noahfileops.h>
#include <qpe/noahmedialist.h>
#include <time.h>
#define usleep(n)               // the sound is free at once
#endif
#include "librecorder.h"
#include "hintwnd.h"
#include "mplayer.h"
#include "nmfilebrowser.h"
#include "searchwnd.h"

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // Vendor bug: long names
#endif

/* file: char[256] */
#ifdef __mips__
#define COPYNAME(file, name) strcpy(file, name)
#else
#define COPYNAME(file, name) (*file = 0, strncat(file, name, 255))      // Vendor bug: long names
#endif

static const char *listFile = "/Settings/audio.list";
static const char *digits[] = {
    "digital/0.png", "digital/1.png", "digital/2.png", "digital/3.png", "digital/4.png", "digital/5.png",
    "digital/6.png", "digital/7.png", "digital/8.png", "digital/9.png", "digital/dot.png"
};
static const char *configFile = "/Settings/audio.config";

/* libmadplayer.so */
void *libmp3_handle;
int (*m_InitMp3)();
int (*m_IsMp3OnIdle)();
int (*m_StopMp3)();
int (*m_DestroyMp3)();
int (*m_getCurTime)();
int (*m_getTotalTime)();
int (*m_PauseMp3Play)();
int (*m_ContinueMp3Play)();
int (*m_setPlayerPostion)(int);
int (*m_playmp3)(const char *);
int (*m_playABmp3)(const char *, int, int);

static AUDIO audios[3] = {
    {
        "skin1/bg.png", "skin1/pause.png", "skin1/pause_clk.png", "skin1/mute.png", "skin1/mute_clk.png",
        QRect(232, 37, 64, 10), QRect(232, 53, 64, 10), QRect(11, 152, 297, 79), QRect(35, 35, 188, 36),
        { "skin1/progressbar.png", "skin1/exit.png", "skin1/minimize.png", "skin1/play.png", "skin1/stop.png",
          "skin1/previous.png", "skin1/next.png", "skin1/ab.png", "skin1/sound.png", "skin1/volbar.png",
          "skin1/add.png", "skin1/delete.png", "skin1/clear.png", "skin1/mode.png", "skin1/skin.png",
          "skin1/search.png", "skin1/standby.png" },
        { "skin1/progressbar_clk.png", "skin1/exit_clk.png", "skin1/minimize_clk.png", "skin1/play_clk.png", "skin1/stop_clk.png",
          "skin1/previous_clk.png", "skin1/next_clk.png", "skin1/a.png", "skin1/sound_clk.png", "skin1/volbar_clk.png",
          "skin1/add_clk.png", "skin1/delete_clk.png", "skin1/clear_clk.png", 0, "skin1/skin_clk.png",
          "skin1/search_clk.png", "skin1/standby_clk.png" },
        { "skin1/proressslider.png", 0, 0, 0, "skin1/stop_gry.png",
          "skin1/previous_gry.png", "skin1/next_gry.png", "skin1/b.png", 0, "skin1/volslider.png" },
        { QRect(28, 82, 265, 13), QRect(280, 0, 30, 20), QRect(258, 0, 21, 20), QRect(17, 96, 35, 35),
          QRect(54, 101, 27, 27), QRect(87, 101, 27, 27), QRect(114, 101, 27, 27), QRect(144, 101, 45, 26),
          QRect(207, 101, 26, 26), QRect(239, 108, 71, 16), QRect(25, 136, 22, 16), QRect(69, 136, 22, 16),
          QRect(109, 135, 22, 16), QRect(150, 136, 22, 16), QRect(192, 136, 22, 16), QRect(230, 136, 22, 16),
          QRect(273, 136, 22, 16) }
    },
    {
        "skin2/bg.png", "skin2/pause.png", "skin2/pause_clk.png", "skin2/mute.png", "skin2/mute_clk.png",
        QRect(232, 45, 64, 10), QRect(232, 57, 64, 10), QRect(11, 152, 297, 79), QRect(35, 30, 188, 36),
        { "skin2/progressbar.png", "skin2/exit.png", "skin2/minimize.png", "skin2/play.png", "skin2/stop.png",
          "skin2/previous.png", "skin2/next.png", "skin2/ab.png", "skin2/sound.png", "skin2/volbar_clk.png",
          "skin2/add.png", "skin2/delete.png", "skin2/clear.png", "skin2/mode.png", "skin2/skin.png",
          "skin2/search.png", "skin2/standby.png" },
        { "skin2/progressbar_clk.png", "skin2/exit_clk.png", "skin2/minimize_clk.png", "skin2/play_clk.png", "skin2/stop_clk.png",
          "skin2/previous_clk.png", "skin2/next_clk.png", "skin2/a.png", "skin2/sound_clk.png", "skin2/volbar.png",
          "skin2/add_clk.png", "skin2/delete_clk.png", "skin2/clear_clk.png", 0, "skin2/skin_clk.png",
          "skin2/search_clk.png", "skin2/standby_clk.png" },
        { "skin2/progressslider.png", 0, 0, 0, "skin2/stop_gry.png",
          "skin2/previous_gry.png", "skin2/next_gry.png", "skin2/b.png", 0, "skin2/volslider.png" },
        { QRect(25, 77, 197, 16), QRect(268, 0, 29, 19), QRect(245, 0, 29, 19), QRect(10, 99, 48, 25),
          QRect(62, 99, 36, 25), QRect(102, 99, 36, 25), QRect(142, 99, 36, 25), QRect(185, 99, 56, 25),
          QRect(249, 89, 19, 18), QRect(245, 111, 71, 16), QRect(22, 136, 22, 16), QRect(67, 136, 22, 16),
          QRect(109, 135, 22, 16), QRect(150, 136, 22, 16), QRect(193, 136, 22, 16), QRect(235, 136, 22, 16),
          QRect(275, 136, 22, 16) }
    },
    {
        "skin3/bg.png", "skin3/pause.png", "skin3/pause_clk.png", "skin3/mute.png", "skin3/mute_clk.png",
        QRect(237, 45, 64, 10), QRect(237, 57, 64, 10), QRect(11, 157, 297, 79), QRect(35, 41, 188, 36),
        { "skin3/progressbar.png", "skin3/exit.png", "skin3/minimize.png", "skin3/play.png", "skin3/stop.png",
          "skin3/previous.png", "skin3/next.png", "skin3/ab.png", "skin3/sound.png", "skin3/volbar_clk.png",
          "skin3/add.png", "skin3/delete.png", "skin3/clear.png", "skin3/mode.png", "skin3/skin.png",
          "skin3/search.png", "skin3/standby.png" },
        { "skin3/progressbar_clk.png", "skin3/exit_clk.png", "skin3/minimize_clk.png", "skin3/play_clk.png", "skin3/stop_clk.png",
          "skin3/previous_clk.png", "skin3/next_clk.png", "skin3/a.png", "skin3/sound_clk.png", "skin3/volbar.png",
          "skin3/add_clk.png", "skin3/delete_clk.png", "skin3/clear_clk.png", 0, "skin3/skin_clk.png",
          "skin3/search_clk.png", "skin3/standby_clk.png" },
        { "skin3/progressslider.png", 0, 0, 0, "skin3/stop_gry.png",
          "skin3/previous_gry.png", "skin3/next_gry.png", "skin3/b.png", 0, "skin3/volslider.png" },
        { QRect(40, 78, 239, 16), QRect(290, 5, 19, 20), QRect(269, 4, 19, 20), QRect(21, 104, 28, 30),
          QRect(53, 104, 29, 29), QRect(94, 106, 24, 25), QRect(122, 106, 24, 25), QRect(163, 109, 44, 22),
          QRect(222, 109, 20, 21), QRect(248, 111, 50, 18), QRect(14, 139, 12, 13), QRect(62, 141, 10, 10),
          QRect(106, 139, 13, 14), QRect(150, 140, 23, 14), QRect(196, 139, 21, 15), QRect(241, 139, 14, 14),
          QRect(286, 140, 16, 13) }
    },
};

/* Vendor bug: the constructor goes on with the destroyed window */
#ifdef __mips__
#define FAIL() delete this
#else
#define FAIL() ::exit(1)
#endif

void mainWnd::setABSegmentImage()
{
    if (!aTime && !bTime)
        abButton->setImage(audios[config.skin].normal[7], "", "");
    else if (aTime && bTime)
        abButton->setImage(audios[config.skin].gray[7], "", "");
    else
        abButton->setImage(audios[config.skin].clicked[7], "", "");
    abButton->repaint();
}

void mainWnd::customEvent(QCustomEvent *e)
{
    if (e->type() != 1001)
        return;
    static QTextCodec *codec = QTextCodec::codecForName("gbk");
    int time = 0;
    if (type == Mp3)
        time = m_getCurTime();
    else if (type == Wma)
        time = PlayerGetPosition();
    else if (type == Wav)
        time = wav_getCurTime();
    if (subtitle && subtitle->time <= time && subtitle == subtitles.at(subtitles.count() - 1))
        return;
    SUBTITLE_INFO *info = findSubtitle(time);
    if (info && info != subtitle) {
        QPainter p(this);
        QColor colors[3] = { QColor(255, 255, 255), QColor(0, 0, 0), QColor(0, 218, 255) };
        p.setPen(colors[config.skin]);
        subtitle = info;
        const QRect &r = audios[config.skin].subtitle;
        p.drawImage(r.x(), r.y(), images->background, r.x(), r.y(), r.width(), r.height());
        p.drawText(audios[config.skin].subtitle, WordBreak | AlignHCenter | AlignTop, codec->toUnicode(subtitle->text.ascii()));
    }
}

QListViewItem *mainWnd::addItem2List(const QString &file, bool save)
{
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    QListViewItem *item = list->firstChild();
    QListViewItem *other = item;
    while (other) {
        if (file == other->text(1)) {
            current = other;
            list->ensureItemVisible(current);
            list->setCurrentItem(current);
            return other;
        }
        other = other->nextSibling();
    }
    int pos = file.findRev("/");
    item = new QListViewItem(list, "", file, codec->toUnicode(file.right(file.length() - pos - 1).latin1()),
                             file.right(file.length() - pos - 1));
    if (save) {
#ifdef NOAH_HOST_PORT
        noahAppendToList(listFile, file);
#else
        char command[512];
        sprintf(command, "echo \"%s\" >> %s", file.ascii(), listFile);
        system(command);
#endif
    }
    return item;
}

void mainWnd::releaseAdd()
{
    if (browser) {
        browser->setDir(QTextCodec::codecForName("gbk")->toUnicode("/mnt/UsrDisk/娱乐/诺亚音乐/"));
        browser->showMaximized();
    }
}

void mainWnd::loadPixmap(AUDIO *skin)
{
    QPixmap pixmap;
    list->setGeometry(skin->list);
    images->background = QImage(QString(PICTURES) + skin->background);
    if (images->digits[0].isNull())
        for (int i = 0; i < 11; i++)
            images->digits[i] = QImage(QString(PICTURES) + digits[i]);
    pixmap.convertFromImage(images->background);
    setBackgroundPixmap(pixmap);
    for (unsigned int i = 0; i < BUTTONS; i++) {
        widgets[i]->setGeometry(skin->rect[i]);
        pixmap.convertFromImage(images->background.copy(skin->rect[i]));
        widgets[i]->setBackgroundPixmap(pixmap);
        switch (i) {
        case 0:
        case 9:
            ((playerProgress *)widgets[i])->setImage(skin->normal[i], skin->clicked[i], skin->gray[i]);
            break;
        case 3:
            ((button4State *)widgets[i])->setImage(skin->normal[3], skin->pause, skin->clicked[3], skin->pauseClicked);
            break;
        case 7:
            setABSegmentImage();
            break;
        case 8:
            ((button4State *)widgets[i])->setImage(skin->normal[8], skin->mute, skin->clicked[8], skin->muteClicked);
            break;
        default:
            ((button3State *)widgets[i])->setImage(skin->normal[i], skin->clicked[i], skin->gray[i]);
        }
        widgets[i]->show();
    }
    if (movie)
        delete movie;
    QString file(PICTURES "skin");
    (file.sprintf)("%s%d/%s", file.ascii(), config.skin + 1, "visualization.gif");
    movie = new QMovie(file, 5120);
    movie->connectUpdate(this, SLOT(movieUpdated(const QRect&)));
    if (state != Playing || !subtitles.isEmpty())
        movie->pause();
}

mainWnd::~mainWnd()
{
    if (movie)
        delete movie;
    if (list)
        delete list;
    if (browser)
        delete browser;
    if (search)
        delete search;
    if (images)
        delete [] images;
    for (int i = 0; i < BUTTONS; i++)
        if (widgets[i])
            delete widgets[i];
    QFile f(configFile);
    if (f.open(IO_ReadWrite)) {
        f.writeBlock((char *)&config, 8);
        f.close();
        f.flush();
    }
    m_IsMp3OnIdle();
    m_StopMp3();
    m_DestroyMp3();
    if (!IsMp4OnIdle()) {
        StopMp4Media();
        usleep(400000);
    }
    if (!IsPlayWAVOnIdle())
        StopPlayWAV();
    DestroyPlayWAV();
    dlclose(libmp3_handle);
    libmp3_handle = 0;
}

bool mainWnd::loadSubtitle(QFile &file)
{
    QString s;
    unsigned long times[16];
    char line[256];
    while (file.readLine(line, 256) != -1) {
        int m, sec, h;
        int n = 0;
        s = line;
        s.replace(QRegExp("[\r\n]"), "");
        if (sscanf(s.ascii(), "[%d:%d.%d]", &m, &sec, &h) != 3)
            continue;
        do {
            times[n++] = (m * 60 + sec) * 10 + (h + 5) / 10;
            s.remove(0, s.find(']') + 1);
#ifdef NOAH_HOST_PORT           // Vendor bug: more than 16 times
        } while (n < 16 && sscanf(s.ascii(), "[%d:%d.%d]", &m, &sec, &h) == 3);
#else
        } while (sscanf(s.ascii(), "[%d:%d.%d]", &m, &sec, &h) == 3);
#endif
        for (int i = 0; i < n; i++) {
            SUBTITLE_INFO *info = new SUBTITLE_INFO;
            info->time = times[i];
            info->text = s;
            int k;
            for (k = 0; k < subtitles.count(); k++)
                if (info->time < subtitles.at(k)->time) {
                    subtitles.insert(k, info);
                    break;
                }
            if (k == subtitles.count())
                subtitles.append(info);
        }
    }
    return true;
}

void mainWnd::drawTimePixmap(const QRect &rect, const char *time)
{
    static int minutes;
    int min = 0;
    int sec = 0;
    int x = rect.x();
    int y = rect.y();
    QPainter p(this);
    p.drawImage(x, y, images->background, rect.x(), rect.y(), rect.width(), rect.height());
    sscanf(time, "%d:%d", &min, &sec);
    // The total time decides whether there is a digit for the hours
    if (audios[config.skin].totalTime == rect)
        minutes = min;
    x += images->digits[0].width() + 2;
    if (minutes / 60) {
        x -= (images->digits[0].width() + 2) / 2;
        if (minutes / 600) {
            x -= (images->digits[0].width() + 2) / 2;
            p.drawImage(x, y, images->digits[min / 600]);
            x += images->digits[0].width() + 2;
        }
        p.drawImage(x, y, images->digits[min / 60 % 10]);
        x += images->digits[0].width() + 2;
        p.drawImage(x, y, images->digits[10]);
        x += images->digits[10].width() + 2;
        min %= 60;
    }
    p.drawImage(x, y, images->digits[min / 10]);
    x += images->digits[0].width() + 2;
    p.drawImage(x, y, images->digits[min % 10]);
    x += images->digits[0].width() + 2;
    p.drawImage(x, y, images->digits[10]);
    x += images->digits[10].width() + 2;
    p.drawImage(x, y, images->digits[sec / 10]);
    x += images->digits[0].width() + 2;
    p.drawImage(x, y, images->digits[sec % 10]);
}

void mainWnd::initializeWnd()
{
    widgets[0] = progress = new playerProgress(this);
    widgets[9] = volume = new playerProgress(this);
    widgets[1] = exitButton = new button3State(this);
    widgets[2] = minimizeButton = new button3State(this);
    widgets[3] = playButton = new button4State(this);
    widgets[4] = stopButton = new button3State(this);
    widgets[5] = previousButton = new button3State(this);
    widgets[6] = nextButton = new button3State(this);
    widgets[8] = volumeButton = new button4State(this);
    widgets[7] = abButton = new button3State(this);
    widgets[10] = addButton = new button3State(this);
    widgets[11] = deleteButton = new button3State(this);
    widgets[12] = clearButton = new button3State(this);
    widgets[13] = modeButton = new button3State(this);
    widgets[14] = skinButton = new button3State(this);
    widgets[15] = searchButton = new button3State(this);
    widgets[16] = listenButton = new button3State(this);
    connect(exitButton, SIGNAL(released()), this, SLOT(close()));
    connect(minimizeButton, SIGNAL(released()), this, SLOT(showMinimized()));
    connect(playButton, SIGNAL(released()), this, SLOT(releasedPlay()));
    connect(stopButton, SIGNAL(released()), this, SLOT(releasedStop()));
    connect(previousButton, SIGNAL(released()), this, SLOT(releasedPrevious()));
    connect(nextButton, SIGNAL(released()), this, SLOT(releasedNext()));
    connect(volumeButton, SIGNAL(released()), this, SLOT(releasedVolume()));
    connect(abButton, SIGNAL(released()), this, SLOT(releasedABSegment()));
    connect(volume, SIGNAL(valueChanged(int)), this, SLOT(adjustVolume(int)));
    connect(addButton, SIGNAL(released()), this, SLOT(releaseAdd()));
    connect(deleteButton, SIGNAL(released()), this, SLOT(releaseDelete()));
    connect(clearButton, SIGNAL(released()), this, SLOT(releaseClear()));
    connect(modeButton, SIGNAL(released()), this, SLOT(releaseModedown()));
    connect(skinButton, SIGNAL(released()), this, SLOT(releaseSkindown()));
    connect(searchButton, SIGNAL(released()), this, SLOT(releaseSearch()));
    connect(listenButton, SIGNAL(released()), this, SLOT(releaseListen()));
    connect(progress, SIGNAL(sliderPressed()), this, SLOT(stopUpdateProgress()));
    connect(progress, SIGNAL(sliderReleased()), this, SLOT(adjustProgress()));
    state = Stopped;
    aTime = bTime = 0;
    updateProgress = false;
    search = 0;
    browser = 0;
    strcpy(timeText, "00:00");
    strcpy(totalText, "00:00");
    volume->setRange(0, 99);
    progress->setRange(0, 1);
    movie = 0;
    savedVolume = 0;
#ifndef __mips__
    seekTimer = 0;              // Vendor bug: not set, nor the settings without their file
    config.mode = Order;
    config.unused = 0;
    config.skin = 0;
#endif
    Config cfg("qpe");
    cfg.setGroup("Volume");
    volume->setValue(cfg.readNumEntry("VolumePercent", 50));
    updateList(0, true);
    QFile f(configFile);
    if (f.open(IO_ReadWrite)) {
        if (f.size())
            f.readBlock((char *)&config, 8);
        f.close();
    }
    if (config.mode < Once || config.mode > Random)
        config.mode = Random;
    if (config.skin > 2)
        config.skin = 0;
    listen = false;
    loadPixmap(&audios[config.skin]);
    startTimer(1000);
    subtitles.setAutoDelete(true);
    subtitle = 0;
    currentFile[0] = 0;
}

void mainWnd::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    drawTimePixmap(audios[config.skin].totalTime, totalText);
    drawTimePixmap(audios[config.skin].time, timeText);
    if (subtitle) {
        QPainter p(this);
        QColor colors[3] = { QColor(255, 255, 255), QColor(0, 0, 0), QColor(0, 218, 255) };
        p.setPen(colors[config.skin]);
        p.drawText(audios[config.skin].subtitle, WordBreak | AlignHCenter | AlignTop,
                   QTextCodec::codecForName("gbk")->toUnicode(subtitle->text.ascii()));
    }
}

void mainWnd::releaseClear()
{
    list->clear();
#ifdef NOAH_HOST_PORT
    current = 0;
#endif
    remove(NOAH_PATH_C(listFile));
}

void mainWnd::mouseReleaseEvent(QMouseEvent *)
{
}

void mainWnd::updateList(int first, bool search)
{
#ifdef NOAH_HOST_PORT
    if (search && QFileInfo(listFile).size() == 0)
        noahWriteList(listFile, noahFindMedia("/mnt/UsrDisk/娱乐/诺亚音乐", "mp3 wma wav")
                                + noahFindMedia("/mnt/mmc/娱乐/诺亚音乐", "mp3 wma wav"));
#endif
    QFile f(listFile);
    if (f.open(IO_ReadWrite)) {
#ifndef NOAH_HOST_PORT
        if (f.size() == 0 && search) {
            char command[1024];
            memset(command, 0, 1024);
            sprintf(command, "find /mnt/UsrDisk/娱乐/诺亚音乐/ -name '*.[Mm][Pp]3' -type f > %s \
        ; find /mnt/mmc/娱乐/诺亚音乐/ -name '*.[Mm][Pp]3' -type f >> %s \
        ; find /mnt/UsrDisk/娱乐/诺亚音乐/ -name '*.[Ww][Mm][Aa]' -type f >>%s \
        ; find /mnt/mmc/娱乐/诺亚音乐/ -name '*.[Ww][Mm][Aa]' -type f >>%s \
        ; find /mnt/UsrDisk/娱乐/诺亚音乐/ -name '*.[Ww][Aa][Vv]' -type f >>%s \
        ; find /mnt/mmc/娱乐/诺亚音乐/ -name '*.[Ww][Aa][Vv]' -type f >>%s",
                    listFile, listFile, listFile, listFile, listFile, listFile);
            system(command);
        }
#endif
        int n = 0;
        char line[257];
        while (f.readLine(line, 256) != -1) {
            n++;
            if (n <= first)
                continue;
            QString file(line);
            file.replace(QRegExp("[\r\n]"), "");
            addItem2List(file, false);
        }
        f.close();
    }
    if (!list->currentItem()) {
        current = list->firstChild();
        list->setCurrentItem(current);
    }
}

bool mainWnd::getCurMp3(char *file)
{
    QListViewItem *item = list->currentItem();
    if (!item) {
        item = list->firstChild();
        if (!item)
            return false;
    }
    do {
        if (access(NOAH_PATH_C(item->text(1).ascii()), F_OK)) {
            list->setCurrentItem(item);
            releaseDelete();
            item = list->currentItem();
        } else {
            COPYNAME(file, item->text(1).ascii());
            ISMp3(file);
            return true;
        }
    } while (item);
    return false;
}

void mainWnd::releaseModedown()
{
    int x = modeButton->x();
    int y = modeButton->y();
    QPopupMenu *menu = new QPopupMenu(this);
    menu->insertItem(tr("once"), Once);
    menu->insertItem(tr("cycle"), Cycle);
    menu->insertItem(tr("order"), Order);
    menu->insertItem(tr("cycle all"), CycleAll);
    menu->insertItem(tr("rand"), Random);
    menu->setItemChecked(config.mode, true);
    if (y > 240 - menu->height())
        y = 240 - menu->height();
    int id = menu->exec(QPoint(x, y));
    if (id != -1)
        config.mode = id;
    if (menu)
        delete menu;
}

void mainWnd::releaseSkindown()
{
    int x = modeButton->x();
    int y = modeButton->y();
    QPopupMenu *menu = new QPopupMenu(this);
    menu->insertItem(tr("skin 1"), 0);
    menu->insertItem(tr("skin 2"), 1);
    menu->insertItem(tr("skin 3"), 2);
    menu->setItemChecked(config.skin, true);
    if (y > 240 - menu->height())
        y = 240 - menu->height();
    int id = menu->exec(QPoint(x, y));
    if (id != -1) {
        config.skin = id;
        loadPixmap(&audios[id]);
    }
    if (menu)
        delete menu;
}

void mainWnd::play(QListViewItem *item)
{
    if (!item)
        return;
    if (access(NOAH_PATH_C(item->text(1).ascii()), F_OK)) {
        releaseDelete();
        return;
    }
    if (item == current) {
        if ((type == Mp3 && !m_IsMp3OnIdle()) || (type == Wma && !IsMp4OnIdle()) || (type == Wav && !IsPlayWAVOnIdle())) {
            if (!strcmp(currentFile, item->text(1).ascii())) {
                releasedPlay();
                return;
            }
            releasedStop();
        }
        play((char *)item->text(1).ascii(), true);
    } else
        current = item;
}

void mainWnd::ISMp3(char *file)
{
    int n = strlen(file);
    if (n > 0) {
        if (!strcasecmp(file + n - 4, ".mp3"))
            type = Mp3;
        else if (!strcasecmp(file + n - 4, ".wma"))
            type = Wma;
        else if (!strcasecmp(file + n - 4, ".wav"))
            type = Wav;
    }
}

void mainWnd::releaseListen()
{
#ifdef NOAH_HOST_PORT           // locks the keys and turns the screen off
    noahNotSupported(this);
    return;
#endif
    hintWnd hint(5000, this, 0, true, 0, false);
    hint.setGeometry(50, 100, 200, 100);
    hint.setCaption(tr("hint"));
    hint.setText(10, 10, tr("enter listen, exit until pressing return key!"));
    if (hint.exec(false)) {
        QCopEnvelope e("QPE/System", "setListenModel(int)");
        e << 1;
        listen = true;
    }
}

void mainWnd::releasedVolume()
{
#ifdef NOAH_HOST_PORT           // the desktop has no mixer: this program's own
    savedVolume = !savedVolume;
    setVolume(savedVolume ? 0 : volume->value());
    return;
#endif
    Config cfg("qpe");
    cfg.setGroup("Volume");
    int vol = cfg.readNumEntry("VolumePercent", 50);
    cfg.writeEntry("VolumePercent", savedVolume);
    cfg.write("/Settings/qpe.conf");
    system("sync");
    savedVolume = vol;
    QCopEnvelope("QPE/System", "volumeChange(bool)") << 0;
}

void mainWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_F21:
        if (state != Playing)
            releasedPlay();
        break;
    case Key_F22:
        if (state == Playing)
            releasedPlay();
        break;
    case Key_F23:
        releasedStop();
        break;
    case Key_F24:
        releasedPrevious();
        break;
    case Key_F25:
        releasedNext();
        break;
    }
    QWidget::keyPressEvent(e);
}

void mainWnd::adjustVolume(int value)
{
    int vol = value;
    if (value > 0 && value < 15)
        vol = 15;
    Config cfg("qpe");
    cfg.setGroup("Volume");
    volumeButton->reset(true);
    cfg.writeEntry("VolumePercent", vol);
    cfg.write("/Settings/qpe.conf");
#ifdef NOAH_HOST_PORT
    savedVolume = 0;
    setVolume(vol);
    return;
#else
    system("sync");
#endif
    savedVolume = 0;
    QCopEnvelope("QPE/System", "setVolume(int,int)") << 0 << vol;
    printf("2 -------------- vol = %d\n", vol);
}

void mainWnd::releaseDelete()
{
    QListViewItem *item = list->currentItem();
    if (!item)
        return;
#ifdef NOAH_HOST_PORT
    noahRemoveFromList(listFile, item->text(1));
#else
    char old[257];
    sprintf(old, "%s~", listFile);
    rename(listFile, old);
    QString name = item->text(1);
    QFile in(old);
    QFile out(listFile);
    if (!in.open(IO_ReadOnly) || !out.open(IO_ReadWrite)) {
        in.close();
        return;
    }
    while (!in.atEnd()) {
        char line[257];
        int n = in.readLine(line, 256);
        if (n == -1)
            break;
        line[n] = 0;
        QString s(line);
        s.replace(QRegExp("[\r\n]"), "");
        if (name != s)
            out.writeBlock(line, n);
    }
    in.close();
    out.close();
#endif
    if (item->itemAbove())
        current = item->itemAbove();
    else
        current = item->nextSibling();
    list->ensureItemVisible(current);
    list->setCurrentItem(current);
    list->removeItem(item);
}

bool mainWnd::initSubtitleFile(const char *file)
{
    QString name(file);
    QFile f;
    subtitle = 0;
    subtitles.clear();
    int pos = name.findRev(".");
    name.replace(pos, name.length() - pos, ".lrc");
    name = QTextCodec::codecForName("gbk")->toUnicode(name.latin1());
    if (!QFile::exists(name))
        return false;
    f.setName(name);
    if (f.open(IO_ReadOnly)) {
        loadSubtitle(f);
        f.close();
    }
    return true;
}

bool mainWnd::nextMp3()
{
    QListViewItem *now = list->currentItem();
    QListViewItem *item;
    int n = list->childCount();
    if (n == 0)
        return false;
#ifdef NOAH_HOST_PORT           // Vendor bug: none is marked
    if (!now)
        now = list->firstChild();
#endif
    switch (config.mode) {
    case Once:
        return false;
    case Order:
        item = now->nextSibling();
        if (!item)
            return false;
        break;
    case CycleAll:
        item = now->nextSibling();
        if (!item)
            item = list->firstChild();
        break;
    case Random:
        if (n == 1)
            return true;
        do {
            int k = rand() % n;
            item = list->firstChild();
            int i = 0;
            while (i++ < k)
                item = item->nextSibling();
        } while (now == item);
        break;
    default:
        return true;
    }
    list->ensureItemVisible(item);
    list->setCurrentItem(item);
    return true;
}

void mainWnd::releasedStop()
{
    if (state == Playing || state == Paused) {
        if (!aTime || !bTime) {
            if (type == Mp3)
                m_StopMp3();
            else if (type == Wma)
                StopMp4Media();
            else if (type == Wav) {
                StopPlayWAV();
                DestroyPlayWAV();
                usleep(800000);
            }
            currentFile[0] = '0';
            strcpy(timeText, "00:00");
            strcpy(totalText, "00:00");
            progress->setRange(0, 1);
            progress->setValue(0);
            state = Stopped;
            playButton->reset(true);
            movie->pause();
#ifdef NOAH_HOST_PORT
            subtitle = 0;
            update();
#endif
        }
        aTime = bTime = 0;
        progress->resetABValue();
        setABSegmentImage();
        if (!subtitles.isEmpty()) {
            QPainter p(this);
            const QRect &r = audios[config.skin].subtitle;
            p.drawImage(r.x(), r.y(), images->background, r.x(), r.y(), r.width(), r.height());
        }
    }
}

void mainWnd::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == seekTimer) {
        bGetTime = false;
        killTimer(e->timerId());
        seekTimer = 0;
    }
#ifndef NOAH_HOST_PORT
    if (forked) {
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
    if (!browser) {
        browser = new NMFileBrowser(this, 0, false, 0);
        NOAH_VIEW_SCALED(browser)
        browser->hide();
        browser->setNameFilter("*.mp3 || *.wma || *.wav ");
        browser->setMultiSelection(true);
        connect(browser, SIGNAL(lostFocus()), this, SLOT(addItem()));
    }
    if (state == Stopped)
        return;
    if ((type == Mp3 && m_IsMp3OnIdle()) || (type == Wma && IsMp4OnIdle()) || (type == Wav && IsPlayWAVOnIdle())) {
        currentFile[0] = '0';
        movie->pause();
        if (type == Wav) {
            StopPlayWAV();
            DestroyPlayWAV();
            usleep(800000);
        }
        state = Stopped;
        strcpy(totalText, "00:00");
        drawTimePixmap(audios[config.skin].totalTime, totalText);
        if (aTime && !bTime) {
            aTime = 0;
            progress->resetABValue();
            progress->repaint();
            setABSegmentImage();
        }
        if ((aTime && bTime) || nextMp3())
            releasedPlay();
        else
            playButton->reset(true);
        return;
    }
    if (!strcmp("00:00", totalText)) {
        int len = 0;
        if (type == Mp3)
            len = m_getTotalTime();
        else if (type == Wma)
            len = PlayerGetTimeLen();
        else if (type == Wav)
            len = wav_getTotalTime();
        sprintf(totalText, "%02d:%02d", len / 600, len / 10 % 60);
        if (len == 0)
            len = 1;
        drawTimePixmap(audios[config.skin].totalTime, totalText);
        progress->setRange(0, len);
    }
    char text[] = "00:00";
    unsigned int time = 0;
    if (type == Mp3)
        time = m_getCurTime();
    else if (type == Wma) {
#ifndef NOAH_HOST_PORT
        if (bGetTime)
            time = SetPostiontime;
        else
#endif
            time = PlayerGetPosition();
    } else if (type == Wav)
        time = wav_getCurTime();
    if (bTime && bTime < time) {
        if (type == Mp3)
            m_setPlayerPostion(aTime);
        else if (type == Wma) {
            PlayerSetPlayPosA(3, aTime, 0);
            bGetTime = true;
            seekTimer = startTimer(2000);
        } else if (type == Wav)
            set_playwav_position(aTime);
    } else {
        sprintf(text, "%02d:%02d", time / 600, time / 10 % 60);
        if (strcmp(timeText, text)) {
            strcpy(timeText, text);
            drawTimePixmap(audios[config.skin].time, timeText);
            QApplication::postEvent(this, new QCustomEvent(1001));
            if (updateProgress)
                progress->setValue(time);
        }
    }
}

void mainWnd::releasedABSegment()
{
    if ((type == Mp3 && m_IsMp3OnIdle()) || (type == Wma && IsMp4OnIdle()) || (type == Wav && IsPlayWAVOnIdle()))
        return;
    if (aTime && bTime) {
        aTime = bTime = 0;
        progress->resetABValue();
        setABSegmentImage();
        return;
    }
    int time = 0;
    if (type == Mp3)
        time = m_getCurTime();
    else if (type == Wma)
        time = PlayerGetPosition();
    else if (type == Wav)
        time = wav_getCurTime();
    if (!aTime)
        aTime = time;
    else if (aTime > time) {
        bTime = aTime;
        aTime = time;
    } else
        bTime = time;
    progress->setABValue(time);
    if (bTime) {
        if (type == Mp3)
            m_setPlayerPostion(aTime);
        else if (type == Wma) {
            PlayerSetPlayPosA(3, aTime, 0);
            bGetTime = true;
            seekTimer = startTimer(2000);
        } else if (type == Wav)
            set_playwav_position(aTime);
    }
    setABSegmentImage();
}

void mainWnd::releasedPrevious()
{
    if (previousMp3()) {
        aTime = bTime = 0;
        releasedStop();
        releasedPlay();
    }
}

void mainWnd::releasedNext()
{
    if (nextMp3()) {
        aTime = bTime = 0;
        releasedStop();
        releasedPlay();
    }
}

bool mainWnd::previousMp3()
{
    QListViewItem *now = list->currentItem();
    QListViewItem *item;
    int n = list->childCount();
    if (n == 0)
        return false;
#ifdef NOAH_HOST_PORT           // Vendor bug: none is marked
    if (!now)
        now = list->firstChild();
#endif
    switch (config.mode) {
    case Once:
        return false;
    case Order:
        item = now->itemAbove();
        if (!item)
            return false;
        break;
    case CycleAll:
        item = now->itemAbove();
        if (!item) {
            item = list->firstChild();
            while (item->nextSibling())
                item = item->nextSibling();
        }
        break;
    case Random:
        if (n == 1)
            return true;
        do {
            int k = rand() % n;
            item = list->firstChild();
            int i = 0;
            while (i++ < k)
                item = item->nextSibling();
        } while (now == item);
        break;
    default:
        return true;
    }
    list->ensureItemVisible(item);
    list->setCurrentItem(item);
    return true;
}

void mainWnd::releaseSearch()
{
    if (!search)
        search = new searchWnd(0, 0, 0);
    search->showMaximized();
    hide();
}

void mainWnd::play(char *file, bool inList)
{
    if (!file)
        return;
    ISMp3(file);
    if (type == Mp3)
        m_playmp3(NOAH_PATH_C(file));
    else if (type == Wma)
        PlayMp4MediaFileA(file, 0, 0);
    else if (type == Wav) {
        InitPlayWAV();
        PlayWAVFile(file, 0);
    }
    COPYNAME(currentFile, file);
    state = Playing;
    updateProgress = true;
    playButton->reset(false);
    initSubtitleFile(file);
    if (subtitles.isEmpty())
        movie->unpause();
    if (!inList) {
        QListViewItem *item = list->firstChild();
        while (item) {
            if (!strcmp(file, item->text(1).ascii())) {
                current = item;
                break;
            }
            item = item->nextSibling();
        }
        if (!item)
            current = addItem2List(file, true);
        list->setCurrentItem(current);
    }
}

void mainWnd::addItem()
{
    QString path;
    char command[512];
    memset(command, 0, 512);
    if (browser->result() == QDialog::Accepted) {
        NMFileItem *item = (NMFileItem *)browser->firstChild();
        if (!item)
            return;
        while (item) {
            if (item->isSelected()) {
                path = item->getFilePath();
                if (QFileInfo(path).isFile()) {
                    current = addItem2List((const char *)path.local8Bit(), true);
                    list->setCurrentItem(current);
#ifdef NOAH_HOST_PORT
                } else if ("/.." != path.right(3)) {
                    const QStringList found = noahFindMedia(path.local8Bit(), "mp3 wma wav");
                    for (QStringList::ConstIterator f = found.begin(); f != found.end(); ++f)
                        addItem2List(*f, true);
                }
#else
                } else if ("/.." != path.right(3)) {
                    sprintf(command, "find \"%s\" -name '*.[Mm][Pp]3' -type f > %s~", (const char *)path.local8Bit(), listFile);
                    system(command);
                    sprintf(command, "(sort \"%s\" \"%s~\" | uniq -d && cat \"%s~\") | sort | uniq -u >> \"%s\"",
                            listFile, listFile, listFile, listFile);
                    system(command);
                    sprintf(command, "find \"%s\" -name '*.[Ww][Mm][Aa]' -type f >> %s~", (const char *)path.local8Bit(), listFile);
                    system(command);
                    sprintf(command, "(sort \"%s\" \"%s~\" | uniq -d && cat \"%s~\") | sort | uniq -u >> \"%s\"",
                            listFile, listFile, listFile, listFile);
                    system(command);
                    sprintf(command, "find \"%s\" -name '*.[Ww][Aa][Vv]' -type f >> %s~", (const char *)path.local8Bit(), listFile);
                    system(command);
                    sprintf(command, "(sort \"%s\" \"%s~\" | uniq -d && cat \"%s~\") | sort | uniq -u >> \"%s\"",
                            listFile, listFile, listFile, listFile);
                    system(command);
                }
#endif
            }
            item = (NMFileItem *)item->nextSibling();
        }
#ifndef NOAH_HOST_PORT
        updateList(list->childCount(), false);
#endif
    }
}

void mainWnd::stopUpdateProgress()
{
    if ((type == Mp3 && m_IsMp3OnIdle()) || (type == Wma && IsMp4OnIdle()) || (type == Wav && IsPlayWAVOnIdle()))
        return;
    updateProgress = false;
}

void mainWnd::releasedPlay()
{
    if (state == Stopped) {
        char file[256];
        memset(file, 0, 256);
        if (!getCurMp3(file)) {
            playButton->reset(true);
            return;
        }
        if (!aTime || !bTime) {
            if (type == Mp3)
                m_playmp3(NOAH_PATH_C(file));
            else if (type == Wma)
                PlayMp4MediaFileA(file, 0, 0);
            else if (type == Wav) {
                StopRecordWAV();
                InitPlayWAV();
                PlayWAVFile(file, 0);
            }
        } else {
            if (type == Mp3)
                m_playABmp3(NOAH_PATH_C(file), aTime, bTime - aTime);
        }
        COPYNAME(currentFile, file);
        initSubtitleFile(file);
        state = Playing;
        updateProgress = true;
        progress->resetABValue();
    } else if (state == Playing) {
        if (type == Mp3)
            m_PauseMp3Play();
        else if (type == Wma)
            PauseMp4Media();
        else if (type == Wav)
            PausePlayWAV();
        state = Paused;
    } else if (state == Paused) {
        if (type == Mp3)
            m_ContinueMp3Play();
        else if (type == Wma)
            ContinueMp4MediaPlay();
        else if (type == Wav)
            ContinuePlayWAV();
        state = Playing;
    }
    if (state == Playing) {
        if (subtitles.isEmpty())
            movie->unpause();
        playButton->reset(false);
    } else {
        movie->pause();
        playButton->reset(true);
    }
}

void mainWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        if (listen) {
            QCopEnvelope env("QPE/System", "setListenModel(int)");
            env << 0;
            listen = false;
            return;
        }
        if ((type == Mp3 && m_IsMp3OnIdle()) || (type == Wma && IsMp4OnIdle()) || (type == Wav && IsPlayWAVOnIdle())) {
            close();
            return;
        }
        releasedStop();
        break;
    case Key_Enter:
        if (!list->currentItem()) {
            current = list->firstChild();
            list->setCurrentItem(current);
        }
        play(list->currentItem());
        break;
    case Key_Left:
        volume->setValue(volume->value() - 5);
        break;
    case Key_Right:
        volume->setValue(volume->value() + 5);
        break;
    case Key_Up:
    case Key_Down:
        current = list->currentItem();
        break;
    case Key_L:
        releasedPrevious();
        break;
    case Key_R:
        releasedNext();
        break;
    case Key_F5:
        releasedVolume();
        volumeButton->reset(!volumeButton->isFirst());
        break;
    case Key_Menu:
        if (!listen)
            showMinimized();
        break;
    }
    QWidget::keyReleaseEvent(e);
}

void mainWnd::adjustProgress()
{
    if ((type == Mp3 && m_IsMp3OnIdle()) || (type == Wma && IsMp4OnIdle()) || (type == Wav && IsPlayWAVOnIdle()))
        return;
    if (state == Paused)
        releasedPlay();
    if (aTime && bTime && ((unsigned int)progress->value() < aTime || (unsigned int)progress->value() >= bTime)) {
        if (type == Mp3)
            m_setPlayerPostion(aTime);
        else if (type == Wma) {
            PlayerSetPlayPosA(3, aTime, 0);
            bGetTime = true;
            seekTimer = startTimer(2000);
        } else if (type == Wav)
            set_playwav_position(aTime);
    } else {
        if (type == Mp3)
            m_setPlayerPostion(progress->value());
        else if (type == Wma) {
            PlayerSetPlayPosA(3, progress->value(), 0);
            bGetTime = true;
            seekTimer = startTimer(2000);
        } else if (type == Wav) {
            printf("--------progress->value()=%d-----------\n", progress->value());
            set_playwav_position(progress->value());
        }
    }
    updateProgress = true;
}

mainWnd::mainWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    libmp3_handle = dlopen("libmadplayer.so", RTLD_LAZY);
    if (!libmp3_handle)
        FAIL();
    m_InitMp3 = (int (*)())dlsym(libmp3_handle, "InitMp3");
    m_IsMp3OnIdle = (int (*)())dlsym(libmp3_handle, "IsMp3OnIdle");
    m_StopMp3 = (int (*)())dlsym(libmp3_handle, "StopMp3");
    m_DestroyMp3 = (int (*)())dlsym(libmp3_handle, "DestroyMp3");
    m_getCurTime = (int (*)())dlsym(libmp3_handle, "getCurTime");
    m_getTotalTime = (int (*)())dlsym(libmp3_handle, "getTotalTime");
    m_PauseMp3Play = (int (*)())dlsym(libmp3_handle, "PauseMp3Play");
    m_ContinueMp3Play = (int (*)())dlsym(libmp3_handle, "ContinueMp3Play");
    m_setPlayerPostion = (int (*)(int))dlsym(libmp3_handle, "setPlayerPostion");
    m_playmp3 = (int (*)(const char *))dlsym(libmp3_handle, "playmp3");
    m_playABmp3 = (int (*)(const char *, int, int))dlsym(libmp3_handle, "playABmp3");
    if (!m_InitMp3())
        FAIL();
    list = new QListView(this);
    list->header()->hide();
    list->setVScrollBarMode(QScrollView::AlwaysOn);
    list->setHScrollBarMode(QScrollView::AlwaysOff);
    list->setAllColumnsShowFocus(true);
    list->addColumn("seleted", 13);
    list->addColumn("pathFile", 0);
    list->addColumn("name", 265);
    list->addColumn("sort", 0);
    list->setSorting(3);
    QFont font = list->font();
    font.setPointSize(12);
    list->setFont(font);
    current = 0;
    connect(list, SIGNAL(pressed(QListViewItem *)), this, SLOT(play(QListViewItem * )));
    images = new TIMEIMAGES[1];
#ifdef NOAH_HOST_PORT
    NOAH_VIEW_SCALED(this)
    noah_qws_set_title(this, QRect(0, 0, 240, 20));
    srand(time(0));
    InitMp4Media(0);            // no pictures
#else
    InitMp4Media((long)this);
#endif
    type = Mp3;
    initializeWnd();
    setName("mainWnd");
    resize(320, 240);
}

SUBTITLE_INFO *mainWnd::findSubtitle(int time)
{
    if (subtitles.isEmpty())
        return 0;
    SUBTITLE_INFO *info = subtitles.current();
    if (!info)
        info = subtitles.first();
    if (!info)
        return 0;
    if (info->time < (unsigned int)time) {
        SUBTITLE_INFO *next;
        while ((next = subtitles.next()) != 0) {
            if ((unsigned int)time < next->time)
                break;
            info = next;
        }
    } else if ((unsigned int)time < info->time) {
        SUBTITLE_INFO *previous;
        do {
            previous = subtitles.prev();
            info = previous;
        } while (previous && previous->time >= (unsigned int)time);
    }
    return info;
}

void mainWnd::movieUpdated(const QRect &)
{
    QPainter p(this);
    const QPixmap &pixmap = movie->framePixmap();
    const QRect &r = audios[config.skin].subtitle;
    p.drawImage(r.x(), r.y(), images->background, r.x(), r.y(), r.width(), r.height());
    p.drawPixmap(audios[config.skin].subtitle.topLeft(), pixmap);
}

bool mainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (!list->currentItem()) {
            current = list->firstChild();
            list->setCurrentItem(current);
        }
    }
    if (e->type() == QEvent::WindowDeactivate) {
        if (listen) {
            QCopEnvelope env("QPE/System", "setListenModel(int)");
            env << 0;
            listen = false;
        }
    }
    return QWidget::event(e);
}

bool mainWnd::eventFilter(QObject *o, QEvent *e)
{
#ifdef NOAH_HOST_PORT           // the release of a key that closed a menu
    static int pressed;
    if ((e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) && o->isWidgetType()
        && ((QWidget *)o)->topLevelWidget() == this) {
        const int key = ((QKeyEvent *)e)->key();
        if (e->type() == QEvent::KeyPress)
            pressed = key;
        else if (key != pressed)
            return true;
    }
#endif
    if (listen && (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease))
        return true;
    return QObject::eventFilter(o, e);
}
