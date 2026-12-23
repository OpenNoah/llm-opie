/*
 * input.cpp: the window where the user writes the text of a field of a Flash movie.
 */
#include <qlineedit.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qstring.h>
#include <stdio.h>
#include "flash.h"
#include "input.h"
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */

#define NOR_KEYS_X 10           /* the picture is at 5, 60; it begins with an edge */
#define NOR_KEYS_Y 60
#define NOR_KEYS_W 308
#define NOR_KEYS_H 115
#define NOR_KEY_W 20
#define NOR_KEY_H 23

#define NOR_KEYBOARD(n) QString("/opt/QtPalmtop/pics/np1000/neplayer/keyboard" n ".png")

/* rows of 14, 13, 11 and 10 keys, and space: without, with shift, with caps lock */
char cKeyBoard3[3][49][2] = {
    { "`", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "-", "=", " ",
      "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "[", "]", "\\",
      "a", "s", "d", "f", "g", "h", "j", "k", "l", ";", "'",
      "z", "x", "c", "v", "b", "n", "m", ",", ".", "/", " " },
    { "~", "!", "@", "#", "$", "%", "^", "&", "*", "(", ")", "_", "+", " ",
      "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "{", "}", "|",
      "A", "S", "D", "F", "G", "H", "J", "K", "L", ":", "\"",
      "Z", "X", "C", "V", "B", "N", "M", "<", ">", "?", " " },
    { "`", "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "-", "=", " ",
      "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "[", "]", "\\",
      "A", "S", "D", "F", "G", "H", "J", "K", "L", ";", "'",
      "Z", "X", "C", "V", "B", "N", "M", ",", ".", "/", " " }
};

/* The movie goes on. */
#define NOR_CONTINUE \
    T_MSG msg; \
    msg.hwnd = window; \
    msg.message = NM_MSG_COMMAND; \
    msg.wParam = NM_CMD_CONTINUE; \
    msg.lParam = 0; \
    NM_PutMessage(msg); \
    window->show();

/* The text goes to the movie, the window closes.
 * vendor: the string text points to is deleted before it is used. */
#ifdef NOAH_HOST_PORT           /* a copy; libplayer.so takes UTF-8 */
#define NOR_TEXT_OF(edit) \
    QCString copy = edit->text().utf8(); \
    const char *text = copy;
#else
#define NOR_TEXT_OF(edit) \
    const char *text = edit->text();
#endif
#define NOR_ACCEPT \
    int len = edit->text().length(); \
    int reserved; \
    NOR_TEXT_OF(edit) \
    NOR_CONTINUE \
    int ok = m_swf_set_focus_text(g_ui->player, text); \
    if (!ok) \
        printf("swf_set_focus_text fail\n"); \
    m_swf_draw_frame(g_ui->player); \
    pause_flag = 0; \
    delete this; \
    return;

Input::Input(QWidget *w, QTimer *t, const char *text)
{
    window = w;
    timer = t;
    shift = 0;
    caps = 0;
    layout = 0;
    edit = new QLineEdit(this);
    edit->setGeometry(10, 20, 300, 30);
    edit->setFont(QFont("Times", 16));
    edit->setEchoMode(QLineEdit::Normal);
#ifdef NOAH_HOST_PORT
    edit->setText(QString::fromUtf8(text));
#else
    edit->setText(text);
#endif
    edit->setFocus();
    keyboard = new QPixmap;
    keyboard->load(NOR_KEYBOARD("1"));
    resize(NM_SCREEN_W, NM_SCREEN_H);
    NOAH_VIEW_SCALED(this)
    setFocus();
    grabMouse();
    printf("Input...\n");
}

Input::~Input()
{
    delete keyboard;
    delete edit;
    printf("delete Input...\n");
}

void Input::mousePressEvent(QMouseEvent *e)
{
    QPoint pos;

    pos = mapToGlobal(QPoint(e->x(), e->y()));
    get_char(e->x(), e->y());
}

void Input::get_char(int x, int y)
{
    int key = 0;

    x -= NOR_KEYS_X;
    y -= NOR_KEYS_Y;
    if (x < 0 | x >= NOR_KEYS_W | y < 0 | y >= NOR_KEYS_H)
        return;
    switch (y / NOR_KEY_H) {
    case 0:
        key = x / NOR_KEY_W;
        if (key >= 13) {
            edit->backspace();
            return;
        }
        break;
    case 1:
        if (x < 30) {
            key = 13;
        } else {
            key = (x - 30) / NOR_KEY_W + 14;
            if (key >= 26)
                key = 26;
        }
        break;
    case 2:
        if (x < 40) {
            shift = 0;
            caps = !caps;
            if (caps) {
                layout = 2;
                keyboard->load(NOR_KEYBOARD("3"));
            } else {
                layout = 0;
                keyboard->load(NOR_KEYBOARD("1"));
            }
            repaint();
            return;
        }
        key = (x - 40) / NOR_KEY_W + 27;
        if (key >= 38) {
            NOR_ACCEPT
        }
        break;
    case 3:
        if (x < 50 | x > 250) {
            caps = 0;
            shift = !shift;
            if (!shift) {
                layout = 0;
                keyboard->load(NOR_KEYBOARD("1"));
            } else {
                layout = 1;
                keyboard->load(NOR_KEYBOARD("2"));
            }
            repaint();
            return;
        }
        key = (x - 50) / NOR_KEY_W + 38;
        break;
    case 4:
        if (x >= 200)
            return;
        if (x < 83)
            return;
        key = 48;
        break;
    }
    edit->insert(cKeyBoard3[layout][key]);
}

void Input::mouseReleaseEvent(QMouseEvent *e)
{
    QPoint pos;

    pos = mapToGlobal(QPoint(e->x(), e->y()));
}

void Input::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape: {
        NOR_CONTINUE
        pause_flag = 0;
        delete this;
        return;
    }
#ifdef NOAH_HOST_PORT
    case Key_Return:            /* the PC keyboard's */
#endif
    case Key_Enter: {
        NOR_ACCEPT
    }
    }
    e->ignore();
}

void Input::paintEvent(QPaintEvent *)
{
    QPainter painter(this);

    if (keyboard)
        painter.drawPixmap(5, NOR_KEYS_Y, *keyboard);
    printf("paint\n");
}
