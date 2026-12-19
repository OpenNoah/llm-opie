/*
 * gamebaseview.h: game_base_view, an empty skeleton of the baseball game
 * view (vendor TU 0x570000..0x570ad8, moc TU 0x69e090..0x69e950). Every
 * method is empty except two that return fixed rectangles; it is never
 * instantiated (the constructor has no dynamic symbol and no caller).
 * Names of the unexported methods are guesses.
 */
#ifndef GAMEBASEVIEW_H
#define GAMEBASEVIEW_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qrect.h>
#include <qstring.h>

/* size unknown (at least 300) */
class game_base_view : public QWidget
{
    Q_OBJECT
public:
    /* The first parameter is stored but not used; its type is unknown. */
    game_base_view(void *unknown, QWidget *parent, const char *name);
    ~game_base_view();
    void unknown_570024();
    void unknown_570048();
    void unknown_57006c(void *p);
    /* Its first argument (a0) is never stored, which -O0 code only does
     * for a register parameter, so it cannot be a non-static member (this
     * is always stored). Signature is a guess. */
    static void unknown_570094(register int a, int b);
    void unknown_570154(void *p);
    void unknown_5701a0();
    QRect unknown_rect_570238();
    QRect unknown_rect_5702b0();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
private slots:
    void ball_btn_click();
    void ChangePlace();
    void get_input_text();
    void show_result();
    void deal_input_word();
signals:
    void mouse_release();
private:
    int unknown_9c[16];             /* +0x9c */
    QPixmap pix0;                   /* +0xdc */
    QPixmap pix1;                   /* +0xec */
    int unknown_fc[2];              /* +0xfc */
    QRect rect;                     /* +0x104 */
    int unknown_114[5];             /* +0x114 */
    QString text;                   /* +0x128 */
};

#endif
