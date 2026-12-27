/*
 * startwin.cpp: start menu, help page, movie window, backdrop (vendor TU
 * 0x5ebfe0..0x5f2060). It includes <iostream> (its static initialiser, at
 * 0x5ec1bc after the first slots, constructs only the ios_base::Init
 * object). .bss: the movie/help globals sit at 0x73ac70..0x73ac85, in reverse
 * definition order.
 *
 * Vendor quirks kept:
 * - T_help's constructor calls fclose() on the help file even when fopen()
 *   failed (fclose(NULL) crashes).
 * - btn_animation() and btn_start() leave the file they probed open.
 */
#include <iostream>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qapplication.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qimage.h>
#include <qfont.h>
#include <qcolor.h>
#include <qpe/qcopenvelope_qws.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

#include "startwin.h"
#include "pecommon.h"
#include "graph.h"
#include "room.h"
#include "sysset.h"
#include "newcreate.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"
#include <qpe/noahfileops.h>   /* empty on the device */

IsMp4OnIdle_t p_IsMp4OnIdle;
DestroyMp4Media_t p_DestroyMp4Media;
StopMp4Media_t p_StopMp4Media;
InitMp4Media_t p_InitMp4Media;
PlayMp4MediaFileA_t p_PlayMp4MediaFileA;
bool G_help_flag;
bool G_avi_playing;

/* The movie's screen rectangle (x, y, w, h; vendor .data 0x722940). */
static int mp4_rect[4] = { 0, 0, 320, 240 };

void T_start_win::destroyMe()
{
}

void T_start_win::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    }
}

T_start_win::T_start_win()
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);
    if (!question_list_create())
        puts("\n**pet**  question_list_create() error !");
    else
        printf("\n**pet**  ::question_list.size() = %d !\n", question_list.size());

    QPixmap back(QString("/mnt/Data/pe/icons/start_back.png"));
    setBackgroundPixmap(back);

    myButton *btn;
    btn = new myButton(this, 0, 39, 152, "/mnt/Data/pe/icons/btn_origin_start.png",
                       "/mnt/Data/pe/icons/btn_press_start.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_start()));
    btn = new myButton(this, 0, 39, 202, "/mnt/Data/pe/icons/btn_origin_sysset.png",
                       "/mnt/Data/pe/icons/btn_press_sysset.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_sysset()));
    btn = new myButton(this, 0, 158, 177, "/mnt/Data/pe/icons/btn_origin_animation.png",
                       "/mnt/Data/pe/icons/btn_press_animation.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_animation()));
    btn = new myButton(this, 0, 158, 152, "/mnt/Data/pe/icons/btn_origin_help.png",
                       "/mnt/Data/pe/icons/btn_press_help.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_help()));
    btn = new myButton(this, 0, 39, 177, "/mnt/Data/pe/icons/btn_origin_developer.png",
                       "/mnt/Data/pe/icons/btn_press_developer.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_developer()));
    btn = new myButton(this, 0, 158, 202, "/mnt/Data/pe/icons/btn_origin_quit.png",
                       "/mnt/Data/pe/icons/btn_press_quit.png", 0, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));

    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
}

void T_start_win::paintEvent(QPaintEvent *)
{
    QPetSoundPlayer::RepeatPlaySound("游戏主界面背景音乐.mp3", -1, true);
}

void T_help::btn_quit()
{
    delete this;
}

void T_head_movie::timerOutDone()
{
    if (p_IsMp4OnIdle())
        delete this;
}

void T_start_win::btn_animation()
{
    FILE *fp = fopen(NOAH_PATH_C( "/mnt/UsrDisk/学习/宠物创世纪/head_movie.avi" ), "r");
#ifdef NOAH_HOST_PORT
    if (fp != NULL && !noah_mp4_available()) {     /* no libmplayer: as without the video */
        fclose(fp);
        fp = NULL;
    }
#endif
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
        T_head_movie *movie = new T_head_movie("/mnt/UsrDisk/学习/宠物创世纪/head_movie.avi", false);
        movie->showFullScreen();
    }
}

void T_head_movie::destroyMe()
{
    delete this;
}

void T_head_movie::mousePressEvent(QMouseEvent *)
{
}

void T_empty_win::paintEvent(QPaintEvent *)
{
}

void T_head_movie::play(const char *file)
{
    puts("\n**pet**  init mp4 !!!");
    p_InitMp4Media(this);
    p_PlayMp4MediaFileA(file, mp4_rect, 0);
}

T_start_win::~T_start_win()
{
}

T_help::~T_help()
{
    G_help_flag = false;
}

void T_head_movie::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        puts("\n**pet**  mouse Release !");
        p_StopMp4Media();
        p_DestroyMp4Media();
        QTimer::singleShot(0, this, SLOT(destroyMe()));
        break;
    }
}

void T_start_win::btn_quit()
{
    delete this;
    qApp->quit();
}

void T_start_win::btn_start()
{
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( "/mnt/UsrDisk/noah_pet.reset" ), "r")) != NULL)
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/Settings/pe/petData");
#else
        system(NOAH_SHELL_C( "rm /Settings/pe/petData" ));
#endif

    if (pet_load() == 0) {
        game_property_list *w = new game_property_list();
        w->show();
    } else {
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/Settings/pe/petData");
#else
        system(NOAH_SHELL_C( "rm /Settings/pe/petData" ));
#endif
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/Settings/pe/homeData");
#else
        system(NOAH_SHELL_C( "rm /Settings/pe/homeData" ));
#endif
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/Settings/pe/resData");
#else
        system(NOAH_SHELL_C( "rm /Settings/pe/resData" ));
#endif
#ifdef NOAH_HOST_ROOTFS
        noahRemove("/Settings/pe/armsData");
#else
        system(NOAH_SHELL_C( "rm /Settings/pe/armsData" ));
#endif
        new_create_tip *w = new new_create_tip();
        w->show();
    }
    delete this;
}

void T_start_win::btn_sysset()
{
    system_set *w = new system_set(0, 0, WType_TopLevel | WStyle_Customize);
    w->show();
}

void T_start_win::btn_help()
{
    MainHelpWnd *w = new MainHelpWnd(0, 0, WType_TopLevel | WStyle_Customize);
    w->show();
}

void T_start_win::btn_developer()
{
    FILE *fp = fopen(NOAH_PATH_C( "/mnt/UsrDisk/学习/宠物创世纪/demo.avi" ), "r");
#ifdef NOAH_HOST_PORT
    if (fp != NULL && !noah_mp4_available()) {     /* no libmplayer: as without the video */
        fclose(fp);
        fp = NULL;
    }
#endif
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

T_help::T_help(char *title)
    : QDialog(0, 0, true, 0)
{
    setGeometry(0, 0, 320, 240);
    G_help_flag = true;

    QPixmap back(QString("/mnt/Data/pe/icons/comm_help_back.png"));
    setBackgroundPixmap(back);

    GraphPushButton *btn = new GraphPushButton(this, 0);
    btn->setGeometry(287, 7, 18, 18);
    btn->setStatusPixmap(2, &back, 287, 7, 18, 18, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn->setFocusPolicy(NoFocus);

    QString text;
    char line[1024];
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( "/mnt/Data/pe/help.txt" ), "r")) != NULL) {
        while (read_line(fp, line, 500) == 0) {
            if (strcmp(title, line) == 0) {
                while (read_line(fp, line, 500) == 0) {
                    if (line[0] == '[')
                        break;
                    text.append(QString(line));
                    text.append(QString("\n"));
                }
                break;
            }
        }
    } else {
        puts("\n**pet**  help file open error !");
    }
#ifndef __mips__
    if (fp != NULL)
#endif
    fclose(fp);

    text_x = 19;
    text_y = 59;
    text_pixmap.resize(269, 166);
    text_pixmap.fill(this, text_x, text_y);
    text_back = QPixmap(text_pixmap);
    painter.begin(&text_pixmap);
    draw_text_init(text);
    draw_text_to_pixmap();

    scroll_bar = new GraphScrollBar(this, 0);
    scroll_bar->setGeometry(289, 60, 16, 164);
    scroll_bar->setArrowPixmap(&back, 290, 60, 14, 14, &back, 290, 210, 14, 14);
    scroll_bar->setTrackPixmap(0, &back, 289, 60, 16, 164);
    scroll_bar->setSliderPixmap("/mnt/Data/pe/icons/comm_help_slider.png");
    scroll_bar->setMinValue(0);
    scroll_bar->setMaxValue(text_lines.count() - lines_per_page);
    scroll_bar->setLineStep(1);
    scroll_bar->setPageStep(lines_per_page);
    scroll_bar->setOrientation(1);
    scroll_bar->setValue(0);
    connect(scroll_bar, SIGNAL(valueChanged(int)), this, SLOT(scroll_bar_value_changed(int)));
}

void help_show(char *title)
{
    T_help *w = new T_help(title);
    w->show();
}

void T_help::scroll_bar_value_changed(int value)
{
    printf("\n**pet**  data = %d \n", value);
    top_line = value;
    draw_text_to_pixmap();
}

void T_help::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawPixmap(text_x, text_y, text_pixmap);
}

void T_help::draw_text_init(QString &text)
{
    painter.setFont(QFont("noah", 12, QFont::Bold));
    painter.setPen(QColor(250, 255, 0));
    QTextFormat::StringToStringList(qApp->defaultCodec()->toUnicode(text), text_lines,
                                    text_pixmap.width(), "noah", 12);
    printf("\n**pet**  text total lines = %d\n", text_lines.count());

    QFontMetrics fm = painter.fontMetrics();
    text_height = text_pixmap.height();
    font_height = fm.height();
    printf("\n**pet**  hont height = %d\n", font_height);
    line_space = 3;
    top_line = 0;
    first_y = font_height;
    lines_per_page = text_height / (font_height + line_space);
    printf("\n**pet**  lines_amount_per_page = %d\n", lines_per_page);
    at_end = false;
}

void T_help::draw_text_to_pixmap()
{
    QString line = "";
    int y = first_y;
    int i = top_line;

    painter.drawPixmap(0, 0, text_back);
    at_end = false;
    while (y < text_height + font_height) {
        if (i >= text_lines.count()) {
            at_end = true;
            break;
        }
        line = text_lines[i];
        painter.drawText(0, y, line);
        i++;
        y += line_space;
        y += font_height;
    }
    update(text_x, text_y, text_pixmap.width(), text_pixmap.height());
}

bool T_help::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape) {
            puts("Key press.");
            return true;
        }
    } else if (e->type() == QEvent::KeyRelease) {
        puts("Key up.");
    } else if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QDialog::event(e);
}

void T_help::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
        if (top_line > scroll_bar->minValue()) {
            top_line--;
            printf("Set Value:%d\n", top_line);
            scroll_bar->setValue(top_line);
        }
        break;
    case Key_Down:
        if (top_line < scroll_bar->maxValue()) {
            top_line++;
            printf("Set Value:%d\n", top_line);
            scroll_bar->setValue(top_line);
        }
        break;
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    }
}

T_head_movie::T_head_movie(const char *file, bool auto_start)
    : QDialog(0, 0, true, WType_TopLevel | WStyle_Customize)
{
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_SCALED(this)
    this->auto_start = auto_start;

    QPixmap pix(320, 240);
    QImage img;
    img = pix;
    img.setAlphaBuffer(true);
    pix = img;
    setBackgroundPixmap(pix);

    StopMp3();
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerOutDone()));
    timer->start(50);

    load_mp4_handle();
    G_avi_playing = true;
    play(file);
}

T_help *help_show2(char *title)
{
    T_help *w = new T_help(title);
    w->show();
    return w;
}

/* Vendor quirk: prints the mouseReleaseEvent message. */
void T_head_movie::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        puts("\n**pet**  mouse Release !");
        p_StopMp4Media();
        p_DestroyMp4Media();
        QTimer::singleShot(0, this, SLOT(destroyMe()));
    }
}

T_empty_win::T_empty_win()
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);
    setBackgroundMode(NoBackground);
}

T_empty_win::~T_empty_win()
{
}

/* Reads one line (at most size bytes) into buf without the trailing "\n" or
 * "\r\n". Returns 0, or -1 at end of file. */
int read_line(FILE *fp, char *buf, int size)
{
    int c;
    int n = 0;

    while ((c = fgetc(fp)) != EOF) {
        buf[n] = c;
        size--;
        n++;
        if (c == '\n' || size <= 0)
            break;
    }
    buf[n] = 0;
    if (n <= 0)
        return -1;
    if (buf[n - 1] == '\n')
        buf[n - 1] = 0;
    if (n > 1 && buf[n - 2] == '\r')
        buf[n - 2] = 0;
    return 0;
}

#ifdef NOAH_HOST_PORT
bool noah_mp4_available()
{
    if (p_InitMp4Media == NULL)
        load_mp4_handle();
    return p_InitMp4Media && p_PlayMp4MediaFileA && p_IsMp4OnIdle && p_DestroyMp4Media
        && p_StopMp4Media;
}
#endif

void load_mp4_handle()
{
    char *error;
    void *handle;

    handle = dlopen("libmplayer.so", RTLD_LAZY);
    if (handle == NULL) {
        puts("\n**pet**  load libmplayer.so error !!!");
        printf("\n %s\n", dlerror());
    }

    p_InitMp4Media = (InitMp4Media_t)dlsym(handle, "InitMp4Media");
    error = dlerror();
    if (error != NULL) {
        puts("\n**pet**  load InitMp4Media() error !!!");
        printf("\n %s\n", error);
    }

    p_PlayMp4MediaFileA = (PlayMp4MediaFileA_t)dlsym(handle, "PlayMp4MediaFileA");
    error = dlerror();
    if (error != NULL) {
        puts("\n**pet**  load PlayMp4MediaFileA() error !!!");
        printf("\n %s\n", error);
    }

    p_IsMp4OnIdle = (IsMp4OnIdle_t)dlsym(handle, "IsMp4OnIdle");
    error = dlerror();
    if (error != NULL)
        printf("\n %s\n", error);

    p_DestroyMp4Media = (DestroyMp4Media_t)dlsym(handle, "DestroyMp4Media");
    error = dlerror();
    if (error != NULL)
        printf("\n %s\n", error);

    p_StopMp4Media = (StopMp4Media_t)dlsym(handle, "StopMp4Media");
    error = dlerror();
    if (error != NULL)
        printf("\n %s\n", error);
}

T_head_movie::~T_head_movie()
{
    G_avi_playing = false;
    delete timer;
    if (auto_start) {
        T_start_win *w = new T_start_win();
        w->show();
    }
}
