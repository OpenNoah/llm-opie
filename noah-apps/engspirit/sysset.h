/*
 * sysset.h: help menu, settings page, screenshot hint, the system-key filter
 * and the settings file (vendor TU 0x5e6190..0x5ebfd8, sysset.cpp; the
 * static initialiser for G_sys_env sits inside it at 0x5e991c). moc class
 * order: MainHelpWnd, system_set, CaptureHintWnd, CaptureSysKey.
 */
#ifndef SYSSET_H
#define SYSSET_H

#include <qobject.h>
#include <qwidget.h>
#include <qdialog.h>
#include <qpixmap.h>

class GraphPushButton;

/* Help menu: rules / how to play / developer pages (background swaps).
 * size 156 */
class MainHelpWnd : public QWidget
{
    Q_OBJECT
public:
    MainHelpWnd(QWidget *parent, const char *name, WFlags f);
    ~MainHelpWnd();
protected:
    void keyReleaseEvent(QKeyEvent *e);
private slots:
    void btn_quit();
    void btn_developer();
    void btn_playmethod();
    void btn_rule();
};

/* Settings page: sound on/off, end game (save and quit), demo video, save.
 * size 196 */
class system_set : public QWidget
{
    Q_OBJECT
public:
    system_set(QWidget *parent, const char *name, WFlags f);
    ~system_set();
protected:
    void paintEvent(QPaintEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
public slots:
    void btn_quit();
    void btn_game_over();
    void btn_on();
    void btn_off();
    void play_demo();
    void btn_save();
private:
    bool sound_on;                  /* +0x99 in QWidget's tail padding */
    GraphPushButton *btn_sound_on;  /* +0x9c */
    GraphPushButton *btn_sound_off; /* +0xa0 */
    QPixmap pix_sound_on;           /* +0xa4 */
    QPixmap pix_sound_off;          /* +0xb4 */
};

/* Screenshot result box: shows where the picture goes, saves it (PNG)
 * through a zero-time single shot, and closes 2 s later once both the save
 * and the timeout are done. size 432 */
class CaptureHintWnd : public QDialog
{
    Q_OBJECT
public:
    CaptureHintWnd(QPixmap *pix, int no, QWidget *parent, const char *name, bool modal,
                   WFlags f);
    ~CaptureHintWnd();
private slots:
    void saveFile();
    void destroyMe();
    void hintTimeout();
private:
    bool timed_out;                 /* +0xa8 */
    bool saved;                     /* +0xa9 (also set when there is no free number) */
    char file_name[258];            /* +0xaa */
    QPixmap *pixmap;                /* +0x1ac */
};

/*
 * CaptureSysKey: application-wide event filter (installed on the
 * QPEApplication by main). The Menu key saves a screenshot of the active
 * window as <game dir>/engsNN.png through CaptureHintWnd; NN is the first
 * free number 01..50 (the directory is scanned once).
 * size 88
 */
class CaptureSysKey : public QObject
{
    Q_OBJECT
public:
    CaptureSysKey(QObject *parent, const char *name);
    ~CaptureSysKey();
    void scan_engs_file();
    int get_engs_file_no();
protected:
    bool eventFilter(QObject *o, QEvent *e);
private:
    bool scanned;                   /* +0x24 */
    bool used[50];                  /* +0x25 used[n-1]: engsNN.png exists or is taken */
};

/* /Settings/pe/engspirit.set: four ints, of which only the first (sound on)
 * is used. The file is read by the constructor of the global G_sys_env and
 * written (if changed) by its destructor at exit. size 32 */
class SysEnv
{
public:
    SysEnv();
    ~SysEnv();
    int read_sysEnv();
    void write_sysEnv();
    int sound_flag;                 /* +0x00 */
    int reserved[3];                /* +0x04 never used */
    int saved_sound_flag;           /* +0x10 the file's values */
    int saved_reserved[3];          /* +0x14 */
};

extern SysEnv G_sys_env;

#endif
