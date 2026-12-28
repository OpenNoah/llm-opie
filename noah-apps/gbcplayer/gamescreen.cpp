/* gamescreen.cpp - see gamescreen.h */
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qpe/noahrootfs.h>
#include "gamescreen.h"
#include "noahsound.h"

extern bool noah_qws_rootless();        // libqte

GameScreen::GameScreen(const QString &title, int w, int h, int zoom, bool f9IsA)
    : QWidget(0, "GameScreen", WType_TopLevel | WResizeNoErase | WRepaintNoErase),
      m_w(w), m_h(h), m_shape((double)w / h), m_f9IsA(f9IsA), m_bits(w * h), m_timer(0), m_started(false)
{
    m_bits.fill(0);
    memset(m_down, 0, sizeof(m_down));
    setCaption(title);
    clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    setBackgroundMode(NoBackground);
    setFocusPolicy(StrongFocus);
    new QObject(this, "noah-qws-own-layout");           // qwsrootless_qws.h
    if (noah_qws_rootless()) {
        new QObject(this, "noah-qws-whole");            // open larger than the device's screen
        resize(w * zoom, h * zoom);
        show();
    } else
        showMaximized();
}

QCString GameScreen::hostName(const char *name)
{
    return NOAH_PATH_C(name);
}

QString GameScreen::title(const char *name)
{
    const QString text = QTextCodec::codecForName("gbk")->toUnicode(name);
    const QString file = text.mid(text.findRev('/') + 1);
    const int dot = file.findRev('.');
    return dot > 0 ? file.left(dot) : file;
}

void GameScreen::failed(const char *name)
{
    QTextCodec *gbk = QTextCodec::codecForName("gbk");
    QMessageBox::information(0, title(name), gbk->toUnicode("不能打开这个游戏！"), gbk->toUnicode("确定"));
}

void GameScreen::start()
{
    m_started = true;
    if (!m_timer)
        m_timer = startTimer(0);
}

void GameScreen::timerEvent(QTimerEvent *)
{
    frame();
}

void GameScreen::showPicture()
{
    if (!m_image.isNull()) {
        const int w = m_image.width(), h = m_image.height();
        int last = -1;
        for (int y = 0; y < h; y++) {
            const int from = y * m_h / h;
            uint *to = (uint *)m_image.scanLine(y);
            if (from == last) {
                memcpy(to, m_image.scanLine(y - 1), w * 4);
                continue;
            }
            last = from;
            const uint *line = m_bits.data() + from * m_w;
            for (int x = 0; x < w; x++)
                to[x] = line[m_column[x]];
        }
        m_pixmap.convertFromImage(m_image);
    }
    if (isVisible())
        bitBlt(this, m_area.topLeft(), &m_pixmap);
}

void GameScreen::setPicture(int w, int h, double shape)
{
    if (shape <= 0)
        shape = (double)w / h;
    if (w == m_w && h == m_h && shape == m_shape)
        return;
    m_w = w;
    m_h = h;
    m_shape = shape;
    m_bits.resize(w * h);
    m_bits.fill(0);
    place();
}

void GameScreen::resizeEvent(QResizeEvent *)
{
    place();
}

void GameScreen::place()
{
    int w = width(), h = height();
    if (w > h * m_shape)
        w = (int)(h * m_shape + 0.5);
    else
        h = (int)(w / m_shape + 0.5);
    w = QMAX(w, 1);
    h = QMAX(h, 1);
    m_area = QRect((width() - w) / 2, (height() - h) / 2, w, h);
    m_image.create(w, h, 32);
    m_column.resize(w);
    for (int x = 0; x < w; x++)
        m_column[x] = x * m_w / w;
    showPicture();
    update();
}

void GameScreen::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    const QRect a = m_area;
    p.fillRect(0, 0, width(), a.top(), black);
    p.fillRect(0, a.bottom() + 1, width(), height() - a.bottom() - 1, black);
    p.fillRect(0, a.top(), a.left(), a.height(), black);
    p.fillRect(a.right() + 1, a.top(), width() - a.right() - 1, a.height(), black);
    p.drawPixmap(a.topLeft(), m_pixmap);
}

// The device's keys, and some that are easier to reach on a computer's
void GameScreen::change(int qtKey, bool down)
{
    Key k = None;
    switch (qtKey) {
    case Key_Up:        k = Up; break;
    case Key_Down:      k = Down; break;
    case Key_Left:      k = Left; break;
    case Key_Right:     k = Right; break;
    case Key_F9:        k = m_f9IsA ? A : B; break;
    case Key_F10:       k = m_f9IsA ? B : A; break;
    case Key_X:         k = A; break;
    case Key_Z:         k = B; break;
    case Key_Menu:
    case Key_Space:
    case Key_Backspace:
    case Key_Tab:       k = Select; break;
    case Key_Return:
    case Key_Enter:     k = Start; break;
    }
    if (k == None)
        otherKey(qtKey, down);
    if (k == None || (!down && m_down[k] != qtKey))
        return;
    m_down[k] = down ? qtKey : 0;
    key(k, down);
}

void GameScreen::keyPressEvent(QKeyEvent *e)
{
    if (e->isAutoRepeat())
        return;
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_S:
        saveState();
        break;
    case Key_L:
        loadState();
        break;
    default:
        change(e->key(), true);
    }
}

void GameScreen::keyReleaseEvent(QKeyEvent *e)
{
    if (!e->isAutoRepeat())
        change(e->key(), false);
}

void GameScreen::point(QMouseEvent *e, bool down)
{
    mouse((e->x() - m_area.left()) * m_w / m_area.width(), (e->y() - m_area.top()) * m_h / m_area.height(), down);
}

void GameScreen::mousePressEvent(QMouseEvent *e)
{
    point(e, e->button() == LeftButton);
}

void GameScreen::mouseReleaseEvent(QMouseEvent *e)
{
    point(e, false);
}

void GameScreen::mouseMoveEvent(QMouseEvent *e)
{
    point(e, e->state() & LeftButton);
}

void GameScreen::focusInEvent(QFocusEvent *)
{
    if (m_started)
        start();
}

void GameScreen::focusOutEvent(QFocusEvent *)
{
    if (m_timer)
        killTimer(m_timer);
    m_timer = 0;
    for (int k = Up; k <= Start; k++)   // their releases go to the other window
        if (m_down[k]) {
            m_down[k] = 0;
            key((Key)k, false);
        }
    otherKey(0, false);
}

static double seconds()
{
    struct timeval t;
    gettimeofday(&t, 0);
    return t.tv_sec + t.tv_usec / 1e6;
}

GameSound::GameSound(int rate, int channels)
    : m_pcm(noah_pcm_open(16, rate, channels)), m_rate(rate), m_channels(channels), m_due(seconds())
{
}

GameSound::~GameSound()
{
    noah_pcm_close(m_pcm);
}

void GameSound::play(const short *samples, int frames)
{
    if (m_pcm) {
        if (noah_pcm_write(m_pcm, samples, frames * m_channels * 2) == 0)
            return;                     // it waits while the buffer is full
        noah_pcm_close(m_pcm);          // the server is gone
        m_pcm = 0;
        m_due = seconds();
    }
    const double now = seconds();
    m_due += (double)frames / m_rate;
    if (m_due > now && m_due < now + 1)
        usleep((unsigned)((m_due - now) * 1e6));
    else
        m_due = now;                    // too slow, or it was paused
}
