// gbcplayer: the window around gnuboy
#include <qapplication.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "gamewnd.h"

extern "C" {
#include "input.h"
void ev_poll();
}

#define PICS "pics/np1000/games/gameplayer/"
static const char button_a[20] = "button_a.png";
static const char button_b[20] = "button_b.png";

static int key_status;
static bool clicked;

CGameWnd::CGameWnd(const char *file)
    : QWidget(0, 0, 0)
{
    m_file = file;
    m_mouse = None;
    m_unused = 0;
    m_paused = FALSE;
    m_rcA = new QRect(272, 55, 47, 44);
    m_rcB = new QRect(272, 130, 47, 44);
    m_pmRight = new QPixmap;
    m_pmRight->load((QPEApplication::qpeDir() += QString(PICS)) += QString("main_right.png"));
    m_pmA = new QPixmap;
    m_pmA->load((QPEApplication::qpeDir() += QString(PICS)) += QString(button_a));
    m_pmB = new QPixmap;
    m_pmB->load((QPEApplication::qpeDir() += QString(PICS)) += QString(button_b));
    m_painter = new QPainter(m_pmRight);
    bitBlt(m_painter->device(), 2, m_rcA->y(), m_pmA);
    bitBlt(m_painter->device(), 2, m_rcB->y(), m_pmB);
    m_tmClick = new QTimer(this);
    connect(m_tmClick, SIGNAL(timeout()), this, SLOT(tmClicktimeout()));
    setBackgroundColor(black);
    setWFlags(WResizeNoErase | WRepaintNoErase);
}

CGameWnd::~CGameWnd()
{
    if (m_painter) {
        delete m_painter;
        m_painter = 0;
    }
    if (m_rcA) {
        delete m_rcA;
        m_rcA = 0;
    }
    if (m_rcB) {
        delete m_rcB;
        m_rcB = 0;
    }
    if (m_pmA) {
        delete m_pmA;
        m_pmA = 0;
    }
    if (m_pmB) {
        delete m_pmB;
        m_pmB = 0;
    }
    if (m_pmRight) {
        delete m_pmRight;
        m_pmRight = 0;
    }
    printf("\n==CGameWnd::~CGameWnd()==\n");
}

int CGameWnd::ValidRect(QMouseEvent *)
{
    return 0;
}

void CGameWnd::paintEvent(QPaintEvent *)
{
}

// Not called
void CGameWnd::DrawButtons()
{
}

void CGameWnd::mouseReleaseEvent(QMouseEvent *e)
{
    switch (ValidRect(e)) {
    case 1:
        if (m_mouse == PressedA)
            m_mouse = OverA;
        break;
    case 2:
        if (m_mouse == PressedB)
            m_mouse = OverB;
        break;
    }
}

void CGameWnd::mousePressEvent(QMouseEvent *e)
{
    switch (ValidRect(e)) {
    case 1:
        m_mouse = PressedA;
        break;
    case 2:
        m_mouse = PressedB;
        break;
    }
}

void CGameWnd::mouseDoubleClickEvent(QMouseEvent *e)
{
    mousePressEvent(e);
}

void CGameWnd::mouseMoveEvent(QMouseEvent *e)
{
    if (ValidRect(e) == 0) {
        switch (m_mouse) {
        case PressedA:
            m_mouse = OverA;
            break;
        case PressedB:
            m_mouse = OverB;
            break;
        case Pressed:
            m_mouse = None;
            break;
        }
    }
}

void CGameWnd::tmClicktimeout()
{
    if (clicked) {
        clicked = FALSE;
        printf("\n==void CGameWnd::tmClicktimeout()==begin--key_status: 0x%x==\n", key_status);
        key_status = 8;
    }
}

// The keys of the device as gnuboy's: F9 and F10 are the buttons B and A, Menu is Select.
void CGameWnd::keyPressEvent(QKeyEvent *e)
{
    int key = 0;
    switch (e->key()) {
    case Key_Escape:
        key = K_ESC;
        break;
    case Key_Menu:
        key = K_SPACE;
        break;
    case Key_F10:
        key = 'd';
        break;
    case Key_F9:
        key = 's';
        break;
    case Key_Down:
        key = K_DOWN;
        break;
    case Key_Right:
        key = K_RIGHT;
        break;
    case Key_Up:
        key = K_UP;
        break;
    case Key_Left:
        key = K_LEFT;
        break;
    case Key_Enter:
        key = K_ENTER;
        break;
    }
    event_t ev;
    ev.type = EV_PRESS;
    ev.code = key;
    ev_postevent(&ev);
}

void CGameWnd::keyReleaseEvent(QKeyEvent *e)
{
    int key = 0;
    switch (e->key()) {
    case Key_Escape:
        key = K_ESC;
        break;
    case Key_Menu:
        key = K_SPACE;
        break;
    case Key_F10:
        key = 'd';
        break;
    case Key_F9:
        key = 's';
        break;
    case Key_Down:
        key = K_DOWN;
        break;
    case Key_Right:
        key = K_RIGHT;
        break;
    case Key_Up:
        key = K_UP;
        break;
    case Key_Left:
        key = K_LEFT;
        break;
    case Key_Enter:
        key = K_ENTER;
        break;
    }
    event_t ev;
    ev.type = EV_RELEASE;
    ev.code = key;
    ev_postevent(&ev);
}

// Another window came up: wait three seconds, then come back. Without the file (the card was taken
// out) the game ends.
bool CGameWnd::event(QEvent *e)
{
    bool r = QWidget::event(e);
    if (e->type() == QEvent::WindowDeactivate) {
        QString file = QTextCodec::codecForName("gbk")->toUnicode(m_file);
        file = file.stripWhiteSpace();
        if (!QFile::exists(file)) {
            printf("\n==file is not exists , game over!==\n");
            key_status &= ~0x100;
            // RE: vendor: this deletes the window, which main() has on its stack, and gnuboy runs on
#ifdef __mips__
            close(TRUE);
#else
            QPEApplication::ungrabKeyboard();
            exit(0);
#endif
        } else {
            printf("\n==game pause !==\n");
            key_status |= 0x80;
            m_paused = TRUE;
            Delay(3000);
            showFullScreen();
            key_status &= ~0x80;
            printf("\n==game resume !==\n");
        }
    }
    return r;
}

void CGameWnd::Delay(unsigned long ms)
{
    struct timeval start, now;
    unsigned long t = 0;
    gettimeofday(&start, 0);
    while (t < ms) {
        qApp->processEvents();
        if (gettimeofday(&now, 0) == 0)
            t = ((now.tv_sec - start.tv_sec) * 1000000 + now.tv_usec - start.tv_usec) / 1000;
    }
}

// Called by gnuboy for each frame
void ev_poll()
{
    QPEApplication::grabKeyboard();
    qApp->processEvents();
}
