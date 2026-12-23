/*
 * input.h: Input, the window where the user writes the text of a field of a Flash movie:
 * a line and a keyboard to touch.
 */
#ifndef INPUT_H
#define INPUT_H

#include <qlineedit.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qwidget.h>

class Input : public QWidget
{
    Q_OBJECT
public:
    Input(QWidget *window, QTimer *timer, const char *text);    /* timer: not used */
    ~Input();

protected:
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);

private:
    void get_char(int x, int y);

    QWidget *window;            /* the player's */
    QLineEdit *edit;
    QPixmap *keyboard;
    QTimer *timer;
    int shift;
    int caps;
    int layout;                 /* of cKeyBoard3 */
};

#endif
