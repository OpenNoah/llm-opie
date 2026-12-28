/* flashwindow.cpp - see flashwindow.h */
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <qimage.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#include "flashwindow.h"

// libplayer.so
static struct {
    void *(*create)();
    void (*destroy)(void *);
    void (*set_ui)(void *, swf_ui *);
    int (*open)(void *, const char *);
    void (*set_size)(void *, int, int);
    int (*play)(void *, int, int);
    void (*draw_frame)(void *);
    int (*character)(void *, int);
    int (*key_down)(void *, int);
    int (*key_up)(void *);              // the last key
    int (*key_release)(void *, int);    // noah-qws's own; older ones do not have it
    int (*mouse_down)(void *, int, int);
    int (*mouse_up)(void *, int, int);
    int (*mouse_move)(void *, int, int, int);
} swf;

static bool loadLibrary()
{
    static void *lib = 0;
    if (lib)
        return true;
    lib = dlopen("libplayer.so", RTLD_LAZY);
    if (!lib) {
        printf("%s\n", dlerror());
        return false;
    }
#define CALL(name, symbol) *(void **)&swf.name = dlsym(lib, symbol)
    CALL(create, "swf_reent_new");
    CALL(destroy, "swf_reent_free");
    CALL(set_ui, "swf_set_ui");
    CALL(open, "swf_play_url");
    CALL(set_size, "swf_set_size");
    CALL(play, "swf_play");
    CALL(draw_frame, "swf_draw_frame");
    CALL(character, "swf_char");
    CALL(key_down, "swf_key_down");
    CALL(key_up, "swf_key_up");
    CALL(key_release, "swf_key_release");
    CALL(mouse_down, "swf_mouse_down");
    CALL(mouse_up, "swf_mouse_up");
    CALL(mouse_move, "swf_mouse_move");
#undef CALL
    return true;
}

Player::Player(const char *name, unsigned int offset, unsigned int length, const char *keypath,
               const QWidget *opener)
    : QWidget(0, "FlashPlayer", WType_TopLevel | WDestructiveClose | WResizeNoErase | WRepaintNoErase),
      file(name), done(0), pressed(false), ended(false)
{
    memset(&ui, 0, sizeof(ui));
    ui.window = this;
    ui.draw = draw;
    ui.isKeyDown = isKeyDown;
    ui.unknown5 = nothing;
    ui.unknown6 = nothing;
    ui.getUrl = command;
    ui.read = read;
    if (length && length != 0xffffffff) {
        ui.swf_data_offset = offset;
        ui.swf_data_len = length;
    }
    memset(down, 0, sizeof(down));
    readKey(keypath);

    QString title = QTextCodec::codecForName("gbk")->toUnicode(name);
    title = title.mid(title.findRev('/') + 1);
    setCaption(title.left(title.findRev('.')));
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setBackgroundMode(NoBackground);
    setMouseTracking(true);
    setFocusPolicy(StrongFocus);
    if (opener && (opener->width() > 320 || opener->height() > 214))
        resize(opener->size());
    else
        resize(320, 240);               // the whole screen of the device
    timer = new QTimer(this);
    QTimer::singleShot(0, this, SLOT(open()));
}

Player::~Player()
{
    if (ui.swf)
        swf.destroy(ui.swf);
    emit finished();
}

// As the device's: the key's file is deleted after reading.
void Player::readKey(const char *path)
{
    if (!path)
        return;
    const QCString host = NOAH_PATH_C(path);
    FILE *f = fopen(host, "rb");
    if (!f)
        return;
    key.resize(0x10000);
    key.truncate(fread(key.data(), 1, key.size(), f));
    fclose(f);
    remove(host);
}

void Player::open()
{
    if (!loadLibrary()) {
        noahNotSupported(this);
        close();
        return;
    }
    ui.swf = swf.create();
    swf.set_ui(ui.swf, &ui);
    if (swf.open(ui.swf, NOAH_PATH_C(file))) {
        swf.destroy(ui.swf);
        ui.swf = 0;
        QMessageBox::information(this, tr("infomation title"), tr("flash version error!"), tr("ok"));
        close();
        return;
    }
    connect(timer, SIGNAL(timeout()), this, SLOT(animate()));
    swf.set_size(ui.swf, width(), height());
    animate();
}

void Player::animate()
{
    if (!ui.swf || ended)
        return;
    const int n = swf.play(ui.swf, 1, 60);
    if (n < 0)
        quit();
    else
        timer->start(QMAX(n, 1), true);
}

void Player::quit()
{
    ended = true;
    timer->stop();
    close();
}

void Player::draw(swf_ui *u, char *bits)
{
    Player *w = ((Ui *)u)->window;
    const QImage image((uchar *)bits, u->width, u->height, 32, 0, 0, QImage::IgnoreEndian);
    w->picture.convertFromImage(image);
    if (w->isVisible())
        bitBlt(w, 0, 0, &w->picture);
}

int Player::isKeyDown(swf_ui *u, int code)
{
    return code >= 0 && code < 256 && ((Ui *)u)->window->down[code];
}

void Player::nothing(swf_ui *)
{
}

// The film asks; it is not closed from inside of its own call.
void Player::command(swf_ui *u, const char *url, const char *)
{
    if (!strcmp(url, "FSCommand:quit"))
        QTimer::singleShot(0, ((Ui *)u)->window, SLOT(quit()));
}

int Player::read(swf_ui *u, int fd, unsigned char *buf, int size)
{
    Player *w = ((Ui *)u)->window;
    const int n = ::read(fd, buf, size);
    if (w->key.size())
        for (int i = 0; i < n; i++)
            buf[i] ^= w->key[(int)(w->done++ % w->key.size())];
    return n;
}

void Player::paintEvent(QPaintEvent *)
{
    if (!picture.isNull()) {
        bitBlt(this, 0, 0, &picture);
        if (picture.size() == size())
            return;
    }
    QPainter p(this);
    if (width() > picture.width())
        p.fillRect(picture.width(), 0, width() - picture.width(), height(), black);
    if (height() > picture.height())
        p.fillRect(0, picture.height(), width(), height() - picture.height(), black);
}

void Player::resizeEvent(QResizeEvent *)
{
    if (!ui.swf)
        return;
    swf.set_size(ui.swf, width(), height());
    swf.draw_frame(ui.swf);
}

void Player::mousePressEvent(QMouseEvent *e)
{
    if (!ui.swf || e->button() != LeftButton)
        return;
    // 1: a text field, which gets the keyboard's characters now, has had the release, too
    pressed = swf.mouse_down(ui.swf, e->x(), e->y()) != 1;
}

void Player::mouseReleaseEvent(QMouseEvent *e)
{
    if (!ui.swf || !pressed || e->button() != LeftButton)
        return;
    pressed = false;
    swf.mouse_up(ui.swf, e->x(), e->y());
}

void Player::mouseMoveEvent(QMouseEvent *e)
{
    if (ui.swf)
        swf.mouse_move(ui.swf, e->x(), e->y(), pressed);
}

// Flash's number of a key, 0 if it has none
static int flashKey(int key)
{
    switch (key) {
    case Qt::Key_Backspace: return 8;
    case Qt::Key_Tab:       return 9;
    case Qt::Key_Return:
    case Qt::Key_Enter:     return 13;
    case Qt::Key_Space:     return 32;
    case Qt::Key_Prior:     return 33;
    case Qt::Key_Next:      return 34;
    case Qt::Key_End:       return 35;
    case Qt::Key_Home:      return 36;
    case Qt::Key_Left:      return 37;
    case Qt::Key_Up:        return 38;
    case Qt::Key_Right:     return 39;
    case Qt::Key_Down:      return 40;
    case Qt::Key_Insert:    return 45;
    case Qt::Key_Delete:    return 46;
    }
    if ((key >= Qt::Key_0 && key <= Qt::Key_9) || (key >= Qt::Key_A && key <= Qt::Key_Z))
        return key;
    return 0;
}

void Player::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
    case Key_Menu:
    case Key_F23:
        QTimer::singleShot(0, this, SLOT(quit()));  // closing deletes the window
        return;
    }
    if (!ui.swf)
        return;
    const int code = flashKey(e->key());
    if (code) {
        down[code] = true;
        swf.key_down(ui.swf, code);
    }
    if (code == 8)
        swf.character(ui.swf, 8);
    else if (code == 46)
        swf.character(ui.swf, 127);
    else {
        const QString text = e->text();
        for (uint i = 0; i < text.length(); i++)
            if (text[(int)i].unicode() >= 32 && text[(int)i].unicode() != 127)
                swf.character(ui.swf, text[(int)i].unicode());
    }
}

void Player::release(int code)
{
    down[code] = false;
    if (swf.key_release)
        swf.key_release(ui.swf, code);
    else
        swf.key_up(ui.swf);
}

void Player::keyReleaseEvent(QKeyEvent *e)
{
    const int code = flashKey(e->key());
    if (ui.swf && code && !e->isAutoRepeat())
        release(code);
}

// The releases go to another window.
void Player::focusOutEvent(QFocusEvent *)
{
    for (int i = 0; ui.swf && i < 256; i++)
        if (down[i])
            release(i);
}
