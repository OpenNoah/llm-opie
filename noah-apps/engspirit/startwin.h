/*
 * startwin.h: the start menu and the windows around it (vendor TU at
 * 0x5ec32c..0x5f2060, moc TU 0x6aba64..0x6ad2e8; a few slots live in
 * startslots.cpp).
 *
 *   T_start_win   start menu: start game, help, demo video, intro movie,
 *                 settings, quit.
 *   T_help        help text page (a section of /mnt/Data/pe/help.txt) with
 *                 a graphic scroll bar.
 *   T_head_movie  full-screen movie through libmplayer.so (dlopen).
 *   T_empty_win   black full-screen backdrop.
 */
#ifndef STARTWIN_H
#define STARTWIN_H

#include <qwidget.h>
#include <qdialog.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <qpainter.h>

class QTimer;
class GraphScrollBar;

/* size 156 */
class T_start_win : public QWidget
{
    Q_OBJECT
public:
    T_start_win();
    ~T_start_win();
protected:
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_quit();
    void btn_start();
    void btn_sysset();
    void btn_animation();
    void btn_help();
    void btn_developer();
    void destroyMe();
};

/* size 512 */
class T_help : public QDialog
{
    Q_OBJECT
public:
    T_help(char *title);
    ~T_help();
    void draw_text_init(QString &text);
    void draw_text_to_pixmap();
protected:
    void keyReleaseEvent(QKeyEvent *e);
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void btn_quit();
    void scroll_bar_value_changed(int value);
private:
    GraphScrollBar *scroll_bar;     /* +0xa8 */
    QStringList text_lines;         /* +0xac */
    QPixmap text_pixmap;            /* +0xb0 the text area */
    QPixmap text_back;              /* +0xc0 copy of the empty area */
    QPainter painter;               /* +0xd0 open on text_pixmap */
    int text_x;                     /* +0x1d8 */
    int text_y;                     /* +0x1dc */
    int text_height;                /* +0x1e0 */
    int font_height;                /* +0x1e4 */
    int line_space;                 /* +0x1e8 */
    int top_line;                   /* +0x1ec */
    int first_y;                    /* +0x1f0 */
    int lines_per_page;             /* +0x1f4 */
    bool at_end;                    /* +0x1f8 */
};

/* size 176 */
class T_head_movie : public QDialog
{
    Q_OBJECT
public:
    T_head_movie(const char *file, bool auto_start);
    ~T_head_movie();
    void play(const char *file);
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
public slots:
    void timerOutDone();
    void destroyMe();
private:
    QTimer *timer;                  /* +0xa8 polls IsMp4OnIdle */
    bool auto_start;                /* +0xac open T_start_win when done */
};

/* size 156 */
class T_empty_win : public QWidget
{
    Q_OBJECT
public:
    T_empty_win();
    ~T_empty_win();
protected:
    void paintEvent(QPaintEvent *e);
};

T_help *help_show2(char *title);
void help_show(char *title);

#endif
