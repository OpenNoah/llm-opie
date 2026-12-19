/*
 * baswordview.h: baswordview, a word card test widget of the basketball game
 * (vendor TU 0x58bcd0..0x58d128, moc TU 0x6a0120..0x6a0730); a copy of the
 * base game's wordview. Nothing in the vendor binary creates one (its
 * constructor is not exported); the texts are placeholders ("apple",
 * "banana").
 */
#ifndef BASWORDVIEW_H
#define BASWORDVIEW_H

#include <qwidget.h>

class QLabel;
class QPushButton;
class QTextView;

class baswordview : public QWidget
{
    Q_OBJECT
public:
    /* the first argument is unused; its type is unknown */
    baswordview(void *unknown, QWidget *parent, const char *name);
    ~baswordview();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
private slots:
    void next_btn_click();
private:
    QLabel *word_label;             /* +0x9c */
    QPushButton *next_btn;          /* +0xa0 */
    QLabel *phon_label;             /* +0xa4 */
    QLabel *pic_label;              /* +0xa8 */
    QTextView *explain_view;        /* +0xac */
};

#endif
