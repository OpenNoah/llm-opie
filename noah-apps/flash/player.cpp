#include <qdirectpainter_qws.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include "player.h"
#include "swfplayer.h"

#ifndef __mips__
#define strcpy(buf, text) qstrncpy(buf, text, sizeof(buf))              // Vendor bug: long names
#endif

swf_ui *g_ui;
int key_status[42];                     // by the numbers of Flash
bool g_needProcessData = false;         // the film is a part of its file
bool g_needDecode = false;
unsigned int g_decodeFileSize = 0;
unsigned char g_szDecodeBuffer[0x10000];
unsigned int bytesHaveDealed = 0;

static int textInput = 0;               // 1: a text field has been hit
static int started = 0;
static char *frameBuffer = 0;
static Player *thePlayer = 0;

static void drawPicture(swf_ui *ui, char *picture);
static void getUrl(swf_ui *, const char *url, const char *);
static int readFilm(swf_ui *, int fd, unsigned char *buf, int size);
static int isKeyDown(swf_ui *, int key);
static void nothing1(swf_ui *);
static void nothing2(swf_ui *);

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
      "Z", "X", "C", "V", "B", "N", "M", ",", ".", "/", " " },
};

void Player::animate()
{
    timer->stop();
    if (!g_ui->swf) {
        g_ui->swf = swf_reent_new();
        swf_set_ui(g_ui->swf, g_ui);
        char name[256] = {0};
        memset(name, 0, 256);
        strcpy(name, QTextCodec::codecForName("gbk")->fromUnicode(file));
        if (swf_play_url(g_ui->swf, name)) {
            QMessageBox::information(this, tr("infomation title"), tr("flash version error!"), tr("ok"));
            if (g_ui->swf)
                swf_reent_free(g_ui->swf);
            g_ui->swf = 0;
            free(g_ui);
            g_ui = 0;
            emit finished();
            delete this;
            return;
        }
        QDirectPainter painter(this);
        frameBuffer = (char *)painter.frameBuffer();
        memset(frameBuffer, 255, 320 * 240 * 2);
        g_ui->unknown2 = 0;
        swf_set_size(g_ui->swf, 321, 241);
        timer->start(20);
        state = 1;
        label->hide();
        return;
    }
    if (textInput == 0) {
        if (!started)
            started = 1;
        int n = swf_play(g_ui->swf, 1, 60);
        if (n < 0) {
            if (g_ui->swf)
                swf_reent_free(g_ui->swf);
            g_ui->swf = 0;
            free(g_ui);
            g_ui = 0;
            emit finished();
            delete this;
            return;
        }
        if (n == 0)
            n = 1;
        timer->start(n);
    } else if (textInput == 1) {
        char text[128];
        text[0] = 0;
        int n = swf_get_focus_text(g_ui->swf, text, 128);
        if (n > 128)
            printf("text buffer size not enough.need %d\n", n);
        input = new Input(this, timer, text);
        input->show();
    }
}

bool Player::event(QEvent *e)
{
    bool ret = QWidget::event(e);
    if (e->type() == QEvent::WindowDeactivate) {
        QString total, free;
        Global::Np1000_getSdSize(total, free);
        if (state == 1) {
            timer->stop();
            struct timeval start, now;
            unsigned int ms = 0;
            gettimeofday(&start, 0);
            do {
                qApp->processEvents();
                if (gettimeofday(&now, 0) == 0)
                    ms = ((now.tv_sec - start.tv_sec) * 1000000 + now.tv_usec - start.tv_usec) / 1000;
            } while (ms < 3000);
            showFullScreen();
            state = 1;
            timer->start(200);
        }
    } else if (e->type() == QEvent::WindowActivate) {
        if (state == 2) {
            state = 1;
            timer->start(200);
        }
    }
    return ret;
}

Input::Input(QWidget *p, QTimer *t, const char *text)
    : QWidget(p)
{
    player = p;
    timer = t;
    shift = 0;
    caps = 0;
    table = 0;
    edit = new QLineEdit(this);
    edit->setGeometry(10, 20, 300, 30);
    edit->setFont(QFont("Times", 16));
    edit->setEchoMode(QLineEdit::Normal);
    edit->setText(text);
    edit->setFocus();
    keyboard = new QPixmap;
    keyboard->load((QPEApplication::qpeDir() += QString("pics/np1000/neplayer/")) += QString("keyboard1.png"));
    resize(320, 240);
    showFullScreen();
    setFocus();
    grabMouse();
}

void Input::mousePressEvent(QMouseEvent *e)
{
    QPoint pos;
    pos = mapToGlobal(QPoint(e->x(), e->y()));
    get_char(e->x(), e->y());
}

void Input::get_char(int x, int y)
{
    x -= 5;
    y -= 60;
    if (x < 0 | x >= 308 | y < 0 | y >= 115)
        return;
    int key = 0;
    switch (y / 23) {
    case 0:
        key = x / 20;
        if (key > 12) {
            edit->backspace();
            return;
        }
        break;
    case 1:
        if (x >= 30) {
            key = (x - 30) / 20 + 14;
            if (key > 25)
                key = 26;
        } else
            key = 13;
        break;
    case 2:
        if (x < 40) {
            shift = 0;
            caps = !caps;
            if (caps) {
                table = 2;
                keyboard->load((QPEApplication::qpeDir() += QString("pics/np1000/neplayer/")) += QString("keyboard3.png"));
            } else {
                table = 0;
                keyboard->load((QPEApplication::qpeDir() += QString("pics/np1000/neplayer/")) += QString("keyboard1.png"));
            }
            repaint();
            return;
        }
        key = (x - 40) / 20 + 27;
        if (key > 37) {
            if (edit->text().length() >= 0) {
#ifdef __mips__
                const char *text = edit->text().latin1();        // Vendor bug: the string is gone
#else
                QString string = edit->text();
                const char *text = string.latin1();
#endif
                if (g_ui->swf) {
                    if (!swf_set_focus_text(g_ui->swf, text))
                        puts("swf_set_focus_text fail");
                    swf_draw_frame(g_ui->swf);
                }
            }
            textInput = 0;
            player->show();
            timer->start(10);
            delete this;
            return;
        }
        break;
    case 3:
        if (x < 50 || x > 250) {
            caps = 0;
            shift = !shift;
            if (!shift) {
                table = 0;
                keyboard->load((QPEApplication::qpeDir() += QString("pics/np1000/neplayer/")) += QString("keyboard1.png"));
            } else {
                table = 1;
                keyboard->load((QPEApplication::qpeDir() += QString("pics/np1000/neplayer/")) += QString("keyboard2.png"));
            }
            repaint();
            return;
        }
        key = (x - 50) / 20 + 38;
        break;
    case 4:
        if (x < 83 || x >= 200)
            return;
        key = 48;
        break;
    }
    edit->insert(cKeyBoard3[table][key]);
}

Player::Player(const char *name, unsigned int off, unsigned int len, const char *key, QWidget *parent,
               const char *widgetName, WFlags)
    : QWidget(parent, widgetName, WType_TopLevel | WStyle_Customize | WStyle_Tool)
{
    pressed = 0;
    offset = off;
    length = len;
    memset(keypath, 0, 256);
    QPixmap pixmap;
    pixmap.load("/mnt/ProgFS/QtPalmtop/pics/np1000/systemsettings/tis_1.png");
    QPainter p(&pixmap);
    p.setFont(QFont("times", 16));
    QPen pen;
    pen.setColor(Qt::white);
    p.setPen(pen);
    p.drawText(17, 36, tr("Loading"));
    label = new QLabel(this);
    label->setGeometry(64, 79, 192, 56);
    label->setPixmap(pixmap);
    label->setAlignment(32);
    QString total, free;
    hasSd = Global::Np1000_getSdSize(total, free);
    clearWFlags(WStyle_Title);
    thePlayer = this;
    file = QTextCodec::codecForName("gbk")->toUnicode(name);
    state = 0;
    swf_ui *ui = (swf_ui *)malloc(sizeof(swf_ui));
    memset(ui, 0, sizeof(swf_ui));
    ui->swf = 0;
    ui->draw = drawPicture;
    ui->unknown5 = nothing1;
    ui->unknown6 = nothing2;
    ui->isKeyDown = isKeyDown;
    ui->getUrl = getUrl;
    ui->read = readFilm;
    set_offset_size(ui, off, len);
    set_keypath(key);
    g_ui = ui;
    printf("1g_ui->swf_data_offset = %d, g_ui->swf_data_len = %d\n", ui->swf_data_offset, ui->swf_data_len);
    printf("1g_decodeFileSize = %d, %dk\n", g_decodeFileSize, g_decodeFileSize / 1024);
    showFullScreen();
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(animate()));
    timer->start(0);
}

Player::~Player()
{
    if (timer) {
        delete timer;
        timer = 0;
    }
    if (label) {
        delete label;
        label = 0;
    }
}

void Input::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
        if (edit->text().length() >= 0) {
#ifdef __mips__
            const char *text = edit->text().latin1();        // Vendor bug: the string is gone
#else
            QString string = edit->text();
            const char *text = string.latin1();
#endif
            if (g_ui->swf) {
                if (!swf_set_focus_text(g_ui->swf, text))
                    puts("swf_set_focus_text fail");
                swf_draw_frame(g_ui->swf);
            }
        }
    case Key_Escape:
    case Key_Menu:
        textInput = 0;
        player->show();
        timer->start(10);
        delete this;
        break;
    }
}

void Player::set_offset_size(swf_ui *ui, unsigned int off, unsigned int len)
{
    offset = off;
    length = len;
    if (length == 0 || length == 0xffffffff) {
        g_needDecode = false;
        return;
    }
    g_needProcessData = true;
    ui->swf_data_offset = offset;
    ui->swf_data_len = length;
    setFont(QFont("times", 32, QFont::Bold));
    setBackgroundColor(Qt::white);
}

void Player::mouseReleaseEvent(QMouseEvent *e)
{
    if (!g_ui->swf)
        return;
    pressed = 0;
    QPoint pos;
    pos = mapToGlobal(QPoint(e->x(), e->y()));
    int n = swf_mouse_up(g_ui->swf, pos.x(), pos.y());
    if (n < 0)
        printf("nr:%d\n", n);
}

void Player::mouseMoveEvent(QMouseEvent *e)
{
    if (!g_ui->swf)
        return;
    QPoint pos;
    pos = mapToGlobal(QPoint(e->x(), e->y()));
    int n = swf_mouse_move(g_ui->swf, pos.x(), pos.y(), pressed);
    if (n < 0)
        printf("nr:%d", n);
}

void Player::mousePressEvent(QMouseEvent *e)
{
    if (!g_ui->swf)
        return;
    pressed = 1;
    QPoint pos;
    pos = mapToGlobal(QPoint(e->x(), e->y()));
    int n = swf_mouse_down(g_ui->swf, pos.x(), pos.y());
    if (n < 0)
        printf("nr:%d\n", n);
    else if (n == 1)
        textInput = 1;
}

void Player::customEvent(QCustomEvent *e)
{
    if (e->type() == 1234) {
        timer->stop();
        if (g_ui->swf) {
            swf_reent_free(g_ui->swf);
            g_ui->swf = 0;
        }
        if (g_ui) {
            free(g_ui);
            g_ui = 0;
        }
        emit finished();
        delete this;
    }
}

void Player::keyPressEvent(QKeyEvent *e)
{
    if (g_ui->swf) {
        int n = swf_char(g_ui->swf, e->ascii());
        if (n < 0)
            printf("swf_char %d \n", n);
    }
    switch (e->key()) {
    case Key_Left:
        if (g_ui->swf) {
            swf_key_down(g_ui->swf, 37);
            key_status[37] = 1;
        }
        break;
    case Key_Up:
        if (g_ui->swf) {
            swf_key_down(g_ui->swf, 38);
            key_status[38] = 1;
        }
        break;
    case Key_Right:
        if (g_ui->swf) {
            swf_key_down(g_ui->swf, 39);
            key_status[39] = 1;
        }
        break;
    case Key_Down:
        if (g_ui->swf) {
            swf_key_down(g_ui->swf, 40);
            key_status[40] = 1;
        }
        break;
    case Key_Enter:
        if (g_ui->swf) {
            swf_key_down(g_ui->swf, 13);
            key_status[13] = 1;
        }
        break;
    case Key_Escape:
    case Key_Menu:
    case Key_F23:
        timer->stop();
        if (g_ui->swf) {
            swf_reent_free(g_ui->swf);
            g_ui->swf = 0;
        }
        if (g_ui) {
            free(g_ui);
            g_ui = 0;
        }
        emit finished();
        delete this;
        break;
    default:
        if (g_ui->swf)
            swf_key_down(g_ui->swf, e->key());
        break;
    }
}

void Input::mouseReleaseEvent(QMouseEvent *e)
{
    QPoint pos;
    pos = mapToGlobal(QPoint(e->x(), e->y()));
}

static void drawPicture(swf_ui *ui, char *picture)
{
    char *screen = frameBuffer;
    char *p = picture;
#ifdef __mips__
    for (int y = 0; y < ui->height; y++)
        memcpy(screen + y * 1280, p + y * ui->width * 4, ui->width * 4);
#else                                   // Vendor bug: the film is 321 x 241, larger than the screen
    for (int y = 0; y < QMIN(ui->height, 240); y++)
        memcpy(screen + y * 1280, p + y * ui->width * 4, QMIN(ui->width, 320) * 4);
#endif
}

static void getUrl(swf_ui *, const char *url, const char *)
{
    if (!strcmp(url, "FSCommand:quit"))
        QApplication::postEvent(thePlayer, new QCustomEvent(1234));
}

static int readFilm(swf_ui *, int fd, unsigned char *buf, int size)
{
    if (!g_needProcessData)
        return 0;
    int n = read(fd, buf, size);
    if (n != size)
        return n;
    if (g_needDecode && g_decodeFileSize) {
        for (int i = 0; i < n; i++) {
            buf[i] ^= g_szDecodeBuffer[bytesHaveDealed % g_decodeFileSize];
            bytesHaveDealed++;
        }
    }
    return size;
}

void Player::keyReleaseEvent(QKeyEvent *e)
{
    if (!g_ui->swf)
        return;
    int n = swf_key_up(g_ui->swf);
    if (n < 0)
        printf("swf_key_up %d \n", n);
    switch (e->key()) {
    case Key_Enter:
        key_status[13] = 0;
        break;
    case Key_Left:
        key_status[37] = 0;
        break;
    case Key_Up:
        key_status[38] = 0;
        break;
    case Key_Right:
        key_status[39] = 0;
        break;
    case Key_Down:
        key_status[40] = 0;
        break;
    }
}

Input::~Input()
{
    if (keyboard)
        delete keyboard;
    if (edit)
        delete edit;
}

void Input::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    if (keyboard)
        p.drawPixmap(5, 60, *keyboard);
}

// A film can be scrambled with the bytes of a file, which is deleted after reading.
void Player::set_keypath(const char *path)
{
    if (!path)
        return;
    printf("p_keypath = %s\n", path);
    memset(keypath, 0, 256);
    strcpy(keypath, path);
    memset(g_szDecodeBuffer, 0, 0x10000);
    g_needDecode = false;
    if (access(keypath, F_OK) != 0) {
        g_needDecode = false;
        return;
    }
    FILE *f = fopen(keypath, "rb");
    if (f) {
        fseek(f, 0, SEEK_END);
        g_decodeFileSize = ftell(f);
        fseek(f, 0, SEEK_SET);
        unsigned int n = g_decodeFileSize;
        if (n > 0x10000)
            n = 0x10000;
        fread(g_szDecodeBuffer, 1, n, f);
        fflush(f);
        fclose(f);
        if (g_decodeFileSize)
            g_needDecode = true;
        printf(" --- del the key file --- %s\n", keypath);
        remove(keypath);
    } else
        g_decodeFileSize = 0;
}

static int isKeyDown(swf_ui *, int key)
{
    if ((key >= 37 && key <= 40) || key == 13)
        return key_status[key];
    return 0;
}

static void nothing1(swf_ui *)
{
}

static void nothing2(swf_ui *)
{
}
