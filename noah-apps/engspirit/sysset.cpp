/*
 * sysset.cpp: help menu, settings page, screenshot hint, the system-key
 * filter and the settings file (vendor TU 0x5e6190..0x5ebfd8). Function order
 * follows the vendor's addresses. The static initialiser (iostream and the
 * G_sys_env object) sits in the middle of the vendor TU, after the SysEnv
 * functions, which is where G_sys_env is defined here.
 *
 * Vendor quirks kept:
 * - system_set::btn_quit() calls close() and then deletes the widget.
 * - btn_game_over() deletes pet/reSave/res_pack but leaves the pointers set.
 * - SysEnv::read_sysEnv() fills the "saved" copy with values that differ
 *   from the current ones when there is no file (0,1,1,1 vs 1,0,0,0), so the
 *   file is always written at exit the first time.
 */

/* .bss 0x73ac65, above the iostream object at 0x73ac64: defined before the
 * includes. Set while a settings page exists; nothing reads it. */
static bool system_set_open;

#include <iostream>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qevent.h>
#include <qfont.h>
#include <qcolor.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>

#include "sysset.h"
#include "startwin.h"
#include "pecommon.h"
#include "room.h"
#include "qpetsoundplayer.h"
#include "petrole.h"
#include "respack.h"
#include "ressave.h"
#include "nsrfile.h"

#include <qpushbutton.h>

/* GraphPushButton (graph.h), declared here with only what this file uses:
 * graph.h includes <qimage.h>, and so <qlist.h>, whose QGList instances
 * every including TU emits; the vendor's sysset TU has none, so its
 * sysset.cpp did not include graph.h. Same size (204) as the real class. */
class GraphPushButton : public QPushButton
{
public:
    GraphPushButton(QWidget *parent = 0, const char *name = 0);
    void setStatusPixmap(const QPixmap *p0, int x0, int y0, int w0, int h0,
                         const QPixmap *p1, int x1, int y1, int w1, int h1,
                         const QPixmap *p2, int x2, int y2, int w2, int h2);
private:
    char pad_[204 - sizeof(QPushButton)];
};

SysEnv G_sys_env;
bool G_saving_scr_file;

CaptureSysKey::CaptureSysKey(QObject *parent, const char *name)
    : QObject(parent, name)
{
    if (parent != NULL)
        parent->installEventFilter(this);
    scanned = false;
}

CaptureSysKey::~CaptureSysKey()
{
}

bool CaptureSysKey::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Menu:
            if (G_saving_scr_file)
                return true;
            QWidget *w;
            w = qApp->activeWindow();
            if (w != NULL && !G_avi_playing) {
                QPixmap pix = QPixmap::grabWindow(w->winId());
                CaptureHintWnd *hint = new CaptureHintWnd(&pix, get_engs_file_no(), 0, 0,
                                                          true, WStyle_Customize);
                hint->exec();
            }
            return true;
        default:
            return QObject::eventFilter(o, e);
        }
    } else if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Menu:
            return true;
        default:
            return QObject::eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

void CaptureSysKey::scan_engs_file()
{
    if (scanned)
        return;
    scanned = true;
    memset(used, 0, 50);

    DIR *dir;
    struct dirent *d;
    char hi, lo;
    int n;

    dir = opendir("/mnt/UsrDisk/学习/宠物创世纪/");
    if (dir == NULL)
        return;
    for (d = readdir(dir); d != NULL; d = readdir(dir)) {
        if (d->d_type != DT_REG && d->d_type != DT_LNK)
            continue;
        if (strlen(d->d_name) != 10)
            continue;
        if (strncmp("engs", d->d_name, 4) != 0)
            continue;
        if (strncmp(".png", d->d_name + 6, 4) != 0)
            continue;
        hi = d->d_name[4];
        lo = d->d_name[5];
        if (hi >= '0' && hi <= '9' && lo >= '0' && lo <= '9') {
            hi -= '0';
            lo -= '0';
            n = hi;
            n = n * 10;
            n = n + lo;
            n = n - 1;
            if (n < 50)
                used[n] = true;
        }
    }
    closedir(dir);
}

system_set::system_set(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    QPixmap back(QString("/mnt/Data/pe/icons/sysset_back.jpg"));
    setBackgroundPixmap(back);
    pix_sound_on.load(QString("/mnt/Data/pe/icons/sysset_btn_opensound1.png"));
    pix_sound_off.load(QString("/mnt/Data/pe/icons/sysset_btn_closesound1.png"));
    sound_on = G_sys_env.sound_flag != 0;

    btn_sound_on = new GraphPushButton(this, 0);
    btn_sound_on->setGeometry(108, 76, 18, 18);
    btn_sound_on->setStatusPixmap(&back, 108, 76, 18, 18, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn_sound_on->setFocusPolicy(NoFocus);
    btn_sound_off = new GraphPushButton(this, 0);
    btn_sound_off->setGeometry(141, 76, 18, 18);
    btn_sound_off->setStatusPixmap(&back, 141, 76, 18, 18, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn_sound_off->setFocusPolicy(NoFocus);
    connect(btn_sound_on, SIGNAL(clicked()), this, SLOT(btn_on()));
    connect(btn_sound_off, SIGNAL(clicked()), this, SLOT(btn_off()));

    GraphPushButton *btn;
    btn = new GraphPushButton(this, 0);
    btn->setGeometry(287, 7, 18, 18);
    btn->setStatusPixmap(&back, 287, 7, 18, 18, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(20, 203, 85, 24);
    btn->setStatusPixmap(&back, 20, 203, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_game_over()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(118, 203, 85, 24);
    btn->setStatusPixmap(&back, 118, 203, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(play_demo()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(216, 203, 85, 24);
    btn->setStatusPixmap(&back, 216, 203, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_save()));
    btn->setFocusPolicy(NoFocus);

    setGeometry(0, 0, 320, 240);
    QPetSoundPlayer::StopPlay();
    system_set_open = true;
}

void system_set::btn_quit()
{
    close();
    delete this;
}

void MainHelpWnd::btn_quit()
{
    delete this;
}

void CaptureHintWnd::destroyMe()
{
    G_saving_scr_file = false;
    delete this;
}

void system_set::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    }
}

void MainHelpWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    }
}

void system_set::btn_on()
{
    if (sound_on == false) {
        sound_on = true;
        update();
    }
}

void system_set::btn_off()
{
    if (sound_on) {
        sound_on = false;
        update();
    }
}

void MainHelpWnd::btn_playmethod()
{
    QPixmap pix(QString("/mnt/Data/pe/icons/main_hlp.jpg"));
    setBackgroundPixmap(pix);
    update();
}

system_set::~system_set()
{
    G_sys_env.sound_flag = sound_on;
    system_set_open = false;
}

SysEnv::~SysEnv()
{
    write_sysEnv();
}

SysEnv::SysEnv()
{
    read_sysEnv();
}

void system_set::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (sound_on)
        p.drawPixmap(175, 72, pix_sound_on);
    else
        p.drawPixmap(175, 72, pix_sound_off);
}

int SysEnv::read_sysEnv()
{
    FILE *fp;
    int n;

    printf("SYSENV SAVE Flag:%d\n", G_saving_scr_file);
    fp = fopen("/Settings/pe/engspirit.set", "r");
    if (fp != NULL) {
        n = fread(&saved_sound_flag, 16, 1, fp);
        printf("read:%dbytes sound_flag:%d save_flag:%d\n", n, saved_sound_flag,
               G_saving_scr_file);
        printf("SYSENV1111 SAVE Flag:%d\n", G_saving_scr_file);
        fclose(fp);
        printf("SYSENV1111 SAVE Flag:%d\n", G_saving_scr_file);
        sound_flag = saved_sound_flag;
        reserved[0] = saved_reserved[0];
        reserved[1] = saved_reserved[1];
        reserved[2] = saved_reserved[2];
        return 1;
    } else {
        sound_flag = 1;
        reserved[0] = reserved[1] = reserved[2] = 0;
        saved_sound_flag = 0;
        saved_reserved[0] = saved_reserved[1] = saved_reserved[2] = 1;
        printf("SYSENV2222 SAVE Flag:%d\n", G_saving_scr_file);
        return 1;
    }
}

void SysEnv::write_sysEnv()
{
    int fd = open("/Settings/pe/engspirit.set", O_RDWR | O_CREAT, 0777);
    if (fd > 0) {
        if (sound_flag != saved_sound_flag || reserved[0] != saved_reserved[0]
            || reserved[1] != saved_reserved[1] || reserved[2] != saved_reserved[2]) {
            saved_sound_flag = sound_flag;
            saved_reserved[0] = reserved[0];
            saved_reserved[1] = reserved[1];
            saved_reserved[2] = reserved[2];
            write(fd, &saved_sound_flag, 16);
        }
        close(fd);
    }
}

void system_set::btn_game_over()
{
    btn_save();
    if (pet != NULL)
        delete pet;
    if (reSave != NULL)
        delete reSave;
    if (res_pack != NULL)
        delete res_pack;
    delete this;
    qApp->quit();
}

void system_set::btn_save()
{
    NsrFile *nsr = get_nsrhandle();
    nsr->save();
    if (res_pack != NULL)
        res_pack->close_home();
    if (res_pack != NULL)
        res_pack->close_arms();
    if (reSave != NULL)
        reSave->ress_Save();
    if (pet != NULL)
        pet_save(pet);
    sync();
}

void system_set::play_demo()
{
    FILE *fp = fopen("/mnt/UsrDisk/学习/宠物创世纪/demo.avi", "r");
    if (fp == NULL) {
        QStringList text(qApp->defaultCodec()->toUnicode("没有视频文件!"));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             110, 120, QFont("noah", 12, QFont::Bold),
                                             QColor(255, 255, 255), text,
                                             229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
    } else {
        fclose(fp);
        T_head_movie *movie = new T_head_movie("/mnt/UsrDisk/学习/宠物创世纪/demo.avi", false);
        movie->showFullScreen();
    }
}

int CaptureSysKey::get_engs_file_no()
{
    if (scanned == false)
        scan_engs_file();
    for (int i = 0; i < 50; i++) {
        if (used[i] == false) {
            used[i] = true;
            return i;
        }
    }
    return -1;
}

void MainHelpWnd::btn_rule()
{
    QPixmap pix(QString("/mnt/Data/pe/icons/main_playmethod.jpg"));
    setBackgroundPixmap(pix);
    update();
}

MainHelpWnd::MainHelpWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    QPixmap back(QString("/mnt/Data/pe/icons/main_hlp.jpg"));
    setBackgroundPixmap(back);

    GraphPushButton *btn;
    btn = new GraphPushButton(this, 0);
    btn->setGeometry(286, 7, 18, 18);
    btn->setStatusPixmap(&back, 286, 7, 18, 18, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(27, 81, 85, 24);
    btn->setStatusPixmap(&back, 27, 81, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_playmethod()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(27, 132, 85, 24);
    btn->setStatusPixmap(&back, 27, 132, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_rule()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this, 0);
    btn->setGeometry(27, 182, 85, 24);
    btn->setStatusPixmap(&back, 27, 182, 85, 24, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_developer()));
    btn->setFocusPolicy(NoFocus);

    setGeometry(0, 0, 320, 240);
}

MainHelpWnd::~MainHelpWnd()
{
}

void MainHelpWnd::btn_developer()
{
    QPixmap pix(QString("/mnt/Data/pe/icons/main_developer.jpg"));
    setBackgroundPixmap(pix);
    update();
}

CaptureHintWnd::CaptureHintWnd(QPixmap *pix, int no, QWidget *parent, const char *name,
                               bool modal, WFlags f)
    : QDialog(parent, name, modal, f)
{
    pixmap = pix;
    timed_out = false;
    saved = false;

    QPixmap back(QString("/mnt/Data/pe/icons/npctextdialog.png"));
    char text[260];
    QPainter p(&back);
    if (no >= 0) {
        p.drawText(12, 32, 289, 23, AlignVCenter, tr("截图成功"));
        sprintf(text, "C:\\学习\\宠物创世纪\\engs%02d.png", no + 1);
        sprintf(file_name, "%sengs%02d.png", "/mnt/UsrDisk/学习/宠物创世纪/", no + 1);
        p.drawText(12, 58, 289, 23, AlignVCenter, tr(text));
        G_saving_scr_file = true;
        QTimer::singleShot(0, this, SLOT(saveFile()));
    } else {
        p.drawText(12, 32, 289, 23, AlignVCenter, tr("已保存图片过多，截图失败!!!"));
        p.drawText(12, 58, 289, 23, AlignVCenter, tr("移动或删除C:\\学习\\宠物创世纪\\下的图片"));
        saved = true;
    }
    p.end();
    int w = back.width();
    int h = back.height();
    setGeometry((320 - w) / 2, (240 - h) / 2, w, h);
    setBackgroundPixmap(back);
    QTimer::singleShot(2000, this, SLOT(hintTimeout()));
}

CaptureHintWnd::~CaptureHintWnd()
{
}

void CaptureHintWnd::saveFile()
{
    pixmap->save(tr(file_name), "PNG");
    saved = true;
    if (timed_out)
        QTimer::singleShot(0, this, SLOT(destroyMe()));
}

void CaptureHintWnd::hintTimeout()
{
    timed_out = true;
    if (saved)
        QTimer::singleShot(0, this, SLOT(destroyMe()));
}
