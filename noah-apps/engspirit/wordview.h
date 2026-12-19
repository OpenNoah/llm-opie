/*
 * wordview.h: wordview, a word card widget of the baseball game (vendor TU
 * 0x56f710..0x56fff8, moc TU 0x69da80..0x69e090). Never instantiated: its
 * constructor has no dynamic symbol and nothing calls it; next_btn_click()
 * shows placeholder text ("banana").
 */
#ifndef WORDVIEW_H
#define WORDVIEW_H

#include <qwidget.h>

class QLabel;
class QTextView;

/* size unknown (at least 176) */
class wordview : public QWidget
{
    Q_OBJECT
public:
    /* The first parameter is stored but not used; its type is unknown. */
    wordview(void *unknown, QWidget *parent, const char *name);
    ~wordview();
protected:
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
private slots:
    void next_btn_click();
private:
    QLabel *word_label;             /* +0x9c */
    int unknown_a0;                 /* +0xa0 */
    QLabel *phon_label;             /* +0xa4 */
    int unknown_a8;                 /* +0xa8 */
    QTextView *explain_view;        /* +0xac */
};

#endif
