/*
 * gamebasview.h: game_bas_view, the game view of the basketball game (a copy
 * of the base game's game_base_view). Its methods are the vendor TU
 * 0x58d130..0x58d520 (gamebasview.cpp); its constructor, destructor and
 * get_ball_rect() are the next TU, 0x58d574..0x58e1a8 (gamebasview_b.cpp).
 * moc TU 0x6a0730..0x6a0f78. Nothing in the vendor binary creates one.
 */
#ifndef GAMEBASVIEW_H
#define GAMEBASVIEW_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qrect.h>

class game_bas_view : public QWidget
{
    Q_OBJECT
public:
    /* the first argument is unused; its type is unknown */
    game_bas_view(void *unknown, QWidget *parent, const char *name);
    ~game_bas_view();
    QRect get_ball_rect();                  /* name guessed (unexported) */
    QRect ball_area_Rect() const;           /* name guessed (unexported) */
    QRect move_area_Rect() const;           /* name guessed (unexported) */
    void unknown_58d154();                  /* name guessed (unexported, empty) */
    void unknown_58d178();                  /* name guessed (unexported, empty) */
    void unknown_58d19c(void *p);           /* name guessed (unexported, empty) */
    void unknown_58d3c0();                  /* name guessed (unexported, empty) */
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
private slots:
    void ball_btn_click();
    void ChangeMove();
    const char *get_input_text();
    void show_result();
signals:
    void show_infor();
private:
    bool input_got;                 /* +0x99 (QWidget's tail padding) */
    int unknown_9c;                 /* +0x9c */
    int ball_x;                     /* +0xa0 */
    int ball_y;                     /* +0xa4 */
    int unknown_a8[4];              /* +0xa8 */
    QObject *child;                 /* +0xb8 deleted by the dtor */
    int unknown_bc[2];              /* +0xbc */
    QPixmap pix0, pix1, pix2, pix3; /* +0xc4 */
    QPixmap pix4, pix5, pix6, pix7; /* +0x104 */
    int unknown_144;                /* +0x144 */
    QPainter painter;               /* +0x148 */
};

#endif
