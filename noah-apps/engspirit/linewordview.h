/*
 * linewordview.h: line_word_view, the explanation card of the line game
 * (vendor TU 0x530f30..0x5323a0, moc TU at 0x69a700). Member names are
 * guesses.
 */
#ifndef LINEWORDVIEW_H
#define LINEWORDVIEW_H

#include <qwidget.h>
#include <qstringlist.h>
#include <qpixmap.h>

class QPainter;
class WordQueue;

/* size 200 */
class line_word_view : public QWidget
{
    Q_OBJECT
public:
    line_word_view(WordQueue *queue, int index, QWidget *parent, const char *name, WFlags f);
    ~line_word_view();
protected:
    void mousePressEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void decipher_show(int index);
private:
    WordQueue *wordqueue;           /* +0x9c */
    QStringList explain_list;       /* +0xa0 */
    int press_x;                    /* +0xa4 */
    int press_y;                    /* +0xa8 */
    int word_index;                 /* +0xac */
    QPixmap pix_back;               /* +0xb0 _line.png */
    QPixmap *pix_buffer;            /* +0xc0 */
    QPainter *painter;              /* +0xc4 on pix_back, never used */
};

#endif
