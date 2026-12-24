#ifndef PLAYER_H
#define PLAYER_H

#include <qwidget.h>

class QLabel;
class QLineEdit;
class QPixmap;
class QTimer;
struct swf_ui;

/* Line and keyboard for a text field of the film */
class Input : public QWidget
{
    Q_OBJECT
public:
    Input(QWidget *player, QTimer *timer, const char *text);
    ~Input();

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);

private:
    void get_char(int x, int y);

    QWidget *player;
    QLineEdit *edit;
    QPixmap *keyboard;
    QTimer *timer;
    int shift;
    int caps;
    int table;                  // 0 small letters, 1 shift, 2 caps
};

/* Plays a film on the whole screen */
class Player : public QWidget
{
    Q_OBJECT
public:
    Player(const char *file, unsigned int offset, unsigned int length, const char *keypath, QWidget *parent = 0,
           const char *name = 0, WFlags f = 0);
    ~Player();

signals:
    void clicked();
    void finished();
    void Previous();
    void Next();

private slots:
    void animate();

protected:
    bool event(QEvent *);
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void customEvent(QCustomEvent *);

private:
    void set_offset_size(swf_ui *ui, unsigned int offset, unsigned int length);
    void set_keypath(const char *path);

    QTimer *timer;
    QLabel *label;              // "Loading"
    QString file;
    int pressed;
    int state;                  // 0 new, 1 plays, 2 in the background
    Input *input;
    char hasSd;
    unsigned int offset;
    unsigned int length;
    char keypath[256];
};

#endif
