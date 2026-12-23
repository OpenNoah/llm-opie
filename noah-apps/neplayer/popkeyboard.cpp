/*
 * popkeyboard.cpp: popKeyboard, the row of buttons below a movie, with letters and digits
 * or with the buttons of a video.
 */
#include <qpe/config.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include <qpainter.h>
#include "neplayerengine.h"
#include "popkeyboard.h"

/* the buttons of KEY_VIDEO */
enum {
    VIDEO_POS = 0,
    VIDEO_PLAY = 1,
    VIDEO_STOP = 2,
    VIDEO_BACK = 3,
    VIDEO_FORWARD = 4,
    VIDEO_MUTE = 5,
    VIDEO_VOLUME = 6,
    VIDEO_BUTTONS = 7
};
/* the buttons of the others: a row of 9, then 10 digits and 26 letters */
enum {
    KEYB_PLAY = 0,
    KEYB_VOLUME = 7
};

bool popKeyboard::forbidMe = FALSE;

static QString picPath("/mnt/ProgFS/QtPalmtop/pics/np1000/neplayer/");
static QString pausePic = picPath + "kpause.png";
static QString mutePic = picPath + "kmute.png";
static QString pauseClkPic = picPath + "kpause_clk.png";
static QString muteClkPic = picPath + "kmute_clk.png";
static QRect pauseRect(3, 3, 34, 18);
static QRect muteRect(238, 5, 38, 18);
static QRect videoRect[VIDEO_BUTTONS] = {
    QRect(10, 4, 298, 10),
    QRect(5, 20, 31, 30),
    QRect(41, 24, 22, 20),
    QRect(68, 24, 22, 22),
    QRect(93, 24, 22, 22),
    QRect(213, 24, 21, 21),
    QRect(236, 27, 85, 13)
};
static int savedVolume;         /* before the sound was switched off */

/* the places of the buttons with letters, a row after the other */
#define KEYB_RECT0(i, x) (x) - ((i) == 0) + ((i) > 6) + ((i) > 7), 3, 34 + ((i) > 6), 18
#define KEYB_RECT1(i) 3 + ((i) - 9) * 31, 22, 31, 19
#define KEYB_RECT2(i) 3 + ((i) - 19) * 23, 41, 23, 19
#define KEYB_RECT3(i) 258 + ((i) - 30) * 28, 41, 28, 19
#define KEYB_RECT4(i) 3 + ((i) - 32) * 23, 60, 23, 19
#define KEYB_RECT5(i) 258 + ((i) - 43) * 28, 60, 28, 19

/* the volume (0 to 99) is in Config, the others are told of a change */
#define KEYB_VOLUME_CONFIG \
    Config cfg("qpe"); \
    cfg.setGroup("Volume");
#define KEYB_VOLUME_CHANGED \
    QCopEnvelope("QPE/System", "volumeChange(bool)") << FALSE;

/* width of the part of a bar */
#define KEYB_PART(r, value, all) ((r).width() * (value) / (all))

popKeyboard::popKeyboard(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f), m_clicked(picPath + "keyboard_clk.png"), m_progress(""), m_volume("")
{
    m_playing = TRUE;
    m_key = -1;
    m_mute = FALSE;
    m_timer = 0;
    m_pos = 0;
    m_length = 0;
    setKeyboard(KEY_NORMAL);
    m_paints = 0;
}

int popKeyboard::postKey(QEvent::Type type, int x, int y, QRect &r)
{
    static const int keys[] = {
        Key_F21, Key_F23, Key_F24, Key_F25, Key_PageUp, Key_PageDown, Key_F5, Key_F10, Key_F11,
        '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'
    };
    int i;

    if (x < 3)
        return -1;
    if (x > 312)
        return -1;
    if (y < 3)
        return -1;
    if (y > 79)
        return -1;
    if (y < 22) {
        /* vendor: between two buttons it is button 9, the digit 1, and r stays as it is */
        for (i = 0; i < 9; i++) {
            int left = 3 + i * 34;
            if (x > left && x < left + 27) {
                r.setRect(KEYB_RECT0(i, left));
                break;
            }
        }
    } else if (y < 41) {
        i = (x - 3) / 31 + 9;
        r.setRect(KEYB_RECT1(i));
    } else if (y < 60) {
        if (x < 256) {
            i = (x - 3) / 23 + 19;
            r.setRect(KEYB_RECT2(i));
        } else {
            i = (x - 258) / 28 + 30;
            r.setRect(KEYB_RECT3(i));
        }
    } else {
        if (x < 256) {
            i = (x - 3) / 23 + 32;
            r.setRect(KEYB_RECT4(i));
        } else {
            i = (x - 258) / 28 + 43;
            r.setRect(KEYB_RECT5(i));
        }
    }
    int key;
    switch (i) {
    case KEYB_PLAY:
        key = m_playing ? Key_F22 : Key_F21;
        break;
    case KEYB_VOLUME:
        return i;
    default:
        key = keys[i];
        break;
    }
    QKeyEvent *e = new QKeyEvent(type, key, 0, 1);
    QApplication::postEvent(parent(), e);
    return i;
}

void popKeyboard::timerEvent(QTimerEvent *)
{
    QPainter p(this);

    if (!m_length)
        m_length = Get3GPTimeLen() / 10;
    m_pos = Get3GPPosition() / 10;
    if (m_paints & 1) {
        repaint();
        return;
    }
    if (m_length) {
        if (m_progress.isNull())
            m_progress.load(picPath + "vprogressbar_clk.png");
        p.drawPixmap(videoRect[VIDEO_POS].x(), videoRect[VIDEO_POS].y(), m_progress, 0, 0,
                     KEYB_PART(videoRect[VIDEO_POS], m_pos, m_length), -1);
    }
}

popKeyboard::~popKeyboard()
{
    killTimers();
    forbidMe = FALSE;
}

void popKeyboard::paintEvent2(QPaintEvent *)
{
    QPixmap pm;
    QPainter p(this);

    m_paints++;
    if (m_mute) {
        pm.load(picPath + "vmute.png");
        p.drawPixmap(videoRect[VIDEO_MUTE].topLeft(), pm);
    }
    m_playing = NM_GetEngineStatus() == NM_ENGINE_PLAYING;
    if (m_playing) {
        pm.load(picPath + "vpause.png");
        p.drawPixmap(videoRect[VIDEO_PLAY].topLeft(), pm);
    }
    if (m_progress.isNull())
        m_progress.load(picPath + "vprogressbar_clk.png");
    if (m_length)
        p.drawPixmap(videoRect[VIDEO_POS].x(), videoRect[VIDEO_POS].y(), m_progress, 0, 0,
                     KEYB_PART(videoRect[VIDEO_POS], m_pos, m_length), -1);
    if (m_volume.isNull())
        m_volume.load(picPath + "vvolbar_clk.png");
    KEYB_VOLUME_CONFIG
    int volume = cfg.readNumEntry("VolumePercent", 50);
    p.drawPixmap(videoRect[VIDEO_VOLUME].x(), videoRect[VIDEO_VOLUME].y(), m_volume, 0, 0,
                 volume * videoRect[VIDEO_VOLUME].width() / 100, -1);
}

void popKeyboard::mouseReleaseEvent(QMouseEvent *e)
{
    if (m_type == KEY_VIDEO) {
        mouseReleaseEvent2(e);
        return;
    }
    QRect r;
    postKey(QEvent::KeyRelease, e->x(), e->y(), r);
    if (m_key == KEYB_PLAY)
        m_playing = !m_playing;
    if (m_key == -1)
        return;
    QPainter p(this);
    if (m_key == KEYB_PLAY && m_playing) {
        QPixmap pm(pausePic);
        p.drawPixmap(pauseRect.topLeft(), pm);
        m_key = -1;
        return;
    }
    if (m_key < 9)
        r.setRect(KEYB_RECT0(m_key, 3 + m_key * 34));
    else if (m_key < 19)
        r.setRect(KEYB_RECT1(m_key));
    else if (m_key < 30)
        r.setRect(KEYB_RECT2(m_key));
    else if (m_key < 32)
        r.setRect(KEYB_RECT3(m_key));
    else if (m_key < 43)
        r.setRect(KEYB_RECT4(m_key));
    else
        r.setRect(KEYB_RECT5(m_key));
    p.drawPixmap(r.x(), r.y(), m_pixmap, r.x(), r.y(), r.width(), r.height());
    if (m_key == KEYB_VOLUME && m_playing)
        Global::execute("VolumeControl");
    m_key = -1;
}

void popKeyboard::mouseReleaseEvent2(QMouseEvent *e)
{
    QRect r;
    postKey2(QEvent::KeyRelease, e->x(), e->y(), r);
    if (m_key == VIDEO_PLAY)
        m_playing = !m_playing;
    if (m_key == -1)
        return;
    QPainter p(this);
    QPixmap pm;
    if (m_key == VIDEO_MUTE)
        switchMute();
    repaint(videoRect[m_key]);
    m_key = -1;
}

void popKeyboard::switchMute()
{
    KEYB_VOLUME_CONFIG
    if (m_mute) {
        cfg.writeEntry("VolumePercent", savedVolume);
#ifdef NOAH_HOST_PORT
        if (m_type == KEY_VIDEO)
            Set3GPVolume(savedVolume);
        savedVolume = 0;
#else
        savedVolume = 0;
        /* vendor: the sound stays off until the next change */
        if (m_type == KEY_VIDEO)
            Set3GPVolume(savedVolume);
#endif
    } else {
        int volume = cfg.readNumEntry("VolumePercent", 50);
        cfg.writeEntry("VolumePercent", 0);
        savedVolume = volume;
        if (m_type == KEY_VIDEO)
            Set3GPVolume(0);
    }
    KEYB_VOLUME_CHANGED
    m_mute = !m_mute;
}

int popKeyboard::postKey2(QEvent::Type type, int x, int y, QRect &r)
{
    static const int keys[] = { 0, Key_F21, Key_F23, Key_F24, Key_F25 };
    int i;

    for (i = 0; i < VIDEO_BUTTONS; i++)
        if (x >= videoRect[i].left() && x <= videoRect[i].right()
            && y >= videoRect[i].top() && y <= videoRect[i].bottom())
            break;
    if (i == VIDEO_BUTTONS)
        return -1;
    r = videoRect[i];
    int key;
    switch (i) {
    case VIDEO_POS:
    case VIDEO_MUTE:
    case VIDEO_VOLUME:
        return i;
    case VIDEO_BUTTONS:
        return -1;
    case VIDEO_PLAY:
        key = m_playing ? Key_F22 : Key_F21;
        break;
    default:
        key = keys[i];
        break;
    }
    QKeyEvent *e = new QKeyEvent(type, key, 0, 1);
    QApplication::postEvent(parent(), e);
    return i;
}

void popKeyboard::mousePressEvent(QMouseEvent *e)
{
    if (m_type == KEY_VIDEO) {
        mousePressEvent2(e);
        return;
    }
    QRect r;
    m_key = postKey(QEvent::KeyPress, e->x(), e->y(), r);
    if (m_key == -1)
        return;
    QPainter p(this);
    if (m_key == KEYB_PLAY && m_playing) {
        QPixmap pm(pauseClkPic);
        p.drawPixmap(pauseRect.topLeft(), pm);
    } else
        p.drawPixmap(r.x(), r.y(), m_clicked, r.x(), r.y(), r.width(), r.height());
}

void popKeyboard::mousePressEvent2(QMouseEvent *e)
{
    QRect r;
    m_key = postKey2(QEvent::KeyPress, e->x(), e->y(), r);
    if (m_key == -1)
        return;
    QPainter p(this);
    QPixmap pm;
    switch (m_key) {
    case VIDEO_POS:
        Set3GPPos((e->x() - videoRect[VIDEO_POS].x()) * (m_length * 10) / videoRect[VIDEO_POS].width());
        break;
    case VIDEO_PLAY:
        if (m_playing)
            pm.load(picPath + "vpause_clk.png");
        else
            pm.load(picPath + "vplay_clk.png");
        break;
    case VIDEO_STOP:
        pm.load(picPath + "vstop_clk.png");
        break;
    case VIDEO_BACK:
        pm.load(picPath + "vback_clk.png");
        break;
    case VIDEO_FORWARD:
        pm.load(picPath + "vforward_clk.png");
        break;
    case VIDEO_VOLUME: {
        KEYB_VOLUME_CONFIG
        cfg.writeEntry("VolumePercent", (e->x() - videoRect[VIDEO_VOLUME].x()) * 100 / videoRect[VIDEO_VOLUME].width());
        KEYB_VOLUME_CHANGED
        Set3GPVolume((e->x() - videoRect[VIDEO_VOLUME].x()) * 100 / videoRect[VIDEO_VOLUME].width());
        m_mute = FALSE;
        repaint(videoRect[VIDEO_MUTE]);
        break;
    }
    default:
        return;
    }
    p.drawPixmap(videoRect[m_key].topLeft(), pm);
}

void popKeyboard::setKeyboard(KEY_TYPE type)
{
    const char *pic[] = { "keyboard.png", "vkeyboard.png", "keyboard.png", "keyboard.png" };
    QWidget *parent = parentWidget();

    /* vendor: another type reads past the end of pic */
    m_type = type < 4 ? type : KEY_NORMAL;
#ifdef __mips__
    m_pixmap.load(picPath + pic[type]);
#else
    m_pixmap.load(picPath + pic[m_type]);
#endif
    setBackgroundPixmap(m_pixmap);
    if (m_type == KEY_VIDEO) {
        if (!isHidden()) {
            int h = m_pixmap.height();
            NM_RECT r = { 0, 0, NM_SCREEN_W - 1, NM_SCREEN_H - 1 - h };
            Change3GPValidRect(&r);
        }
        m_timer = startTimer(1000);
    } else {
        killTimer(m_timer);
        m_length = 0;
    }
    if (m_type == KEY_NORMAL) {
        resize(m_pixmap.width(), 23);
        move((parent->width() - m_pixmap.width()) / 2, parent->height() - 23);
    } else if (m_type == KEY_DIGIT) {
        resize(m_pixmap.width(), 42);
        move((parent->width() - m_pixmap.width()) / 2, parent->height() - 42);
    } else {
        resize(m_pixmap.width(), m_pixmap.height());
        move((parent->width() - m_pixmap.width()) / 2, NM_SCREEN_H - m_pixmap.height());
    }
    forbidMe = FALSE;
}

void popKeyboard::paintEvent(QPaintEvent *e)
{
    QFrame::paintEvent(e);
    if (m_type == KEY_VIDEO) {
        paintEvent2(e);
        return;
    }
    QPainter p(this);
    m_playing = NM_GetEngineStatus() == NM_ENGINE_PLAYING;
    if (m_playing) {
        QPixmap pm(pausePic);
        p.drawPixmap(pauseRect.topLeft(), pm);
    }
}
