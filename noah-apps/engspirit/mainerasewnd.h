/*
 * mainerasewnd.h: MainEraserWindow, the window of the eraser word game
 * (vendor TU 0x51e0e0..0x51fa60, moc TU at 0x697840). It holds the word card
 * (eraser_word_view, top) and the letter board (eraser_bas_view, bottom)
 * and wires their signals together. Member names are guesses.
 */
#ifndef MAINERASEWND_H
#define MAINERASEWND_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qpixmap.h>
#include <nmqwidget.h>

class WordQueue;
class eraser_word_view;
class eraser_bas_view;

/* size 236 */
class MainEraserWindow : public NMQWidget
{
    Q_OBJECT
public:
    MainEraserWindow(WordQueue &queue, QWidget *parent, const char *name, WFlags f);
    ~MainEraserWindow();
protected:
    void paintEvent(QPaintEvent *e);
private:
    eraser_word_view *word_view;    /* +0xc8 */
    eraser_bas_view *bas_view;      /* +0xcc */
    WordQueue *wordqueue;           /* +0xd0 */
    int unknown_d4;                 /* +0xd4 set to 0, never read */
    QPixmap pix_back;               /* +0xd8 backdrop.png */
    QPixmap *pix_buffer;            /* +0xe8 */
};

/* exe_erasergame() is declared in wordqueue.h. */

#endif
