// nesplayer: the window around FCE Ultra
#include <qapplication.h>
#include <qfile.h>
#include <qobjectlist.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "gamewnd.h"

extern "C" void zsnes_api_trigger_event(int down, unsigned int key);

// Scan codes as in drivers/pc/keyscan.h, but for 0x72 and 0x73
enum { ScanEscape = 0x01, ScanTab = 0x0f, ScanW = 0x11, ScanEnter = 0x1c, ScanA = 0x1e, ScanS = 0x1f, ScanZ = 0x2c,
       ScanF10 = 0x72, ScanF9 = 0x73 };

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
            // RE: vendor: this deletes the window, which main() has on its stack, and the game runs on
#ifdef __mips__
            close(TRUE);
#else
            QPEApplication::ungrabKeyboard();
            exit(0);
#endif
        } else {
            printf("\n==game pause !==\n");
            m_paused = TRUE;
            Delay(3000);
            showFullScreen();
            printf("\n==game resume !==\n");
        }
    }
    return r;
}

void CGameWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        zsnes_api_trigger_event(0, ScanEscape);
        break;
    case Key_Menu:
        zsnes_api_trigger_event(0, ScanTab);
        break;
    case Key_F10:
        zsnes_api_trigger_event(0, ScanF10);
        break;
    case Key_F9:
        zsnes_api_trigger_event(0, ScanF9);
        break;
    case Key_Down:
        zsnes_api_trigger_event(0, ScanZ);
        break;
    case Key_Right:
        zsnes_api_trigger_event(0, ScanS);
        break;
    case Key_Up:
        zsnes_api_trigger_event(0, ScanW);
        break;
    case Key_Left:
        zsnes_api_trigger_event(0, ScanA);
        break;
    case Key_Enter:
        zsnes_api_trigger_event(0, ScanEnter);
        break;
    }
}

CGameWnd::CGameWnd(const char *file)
    : QWidget(0, 0, 0)
{
    m_file = file;
    m_unused = 0;
    m_paused = FALSE;
    setBackgroundColor(black);
    setWFlags(WResizeNoErase | WRepaintNoErase);
}

// Called by the emulator for each frame
extern "C" void zsnes_update_event_callback()
{
    QPEApplication::grabKeyboard();
    qApp->processEvents();
}

CGameWnd::~CGameWnd()
{
    printf("\n==CGameWnd::~CGameWnd()==\n");
}

// F9 and F10 are the buttons A and B, Menu is Select, Enter is Start.
void CGameWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
    case Key_F11:
    case Key_F12:
        zsnes_api_trigger_event(1, ScanEscape);
        break;
    case Key_Menu:
        zsnes_api_trigger_event(1, ScanTab);
        break;
    case Key_F10:
        zsnes_api_trigger_event(1, ScanF10);
        break;
    case Key_F9:
        zsnes_api_trigger_event(1, ScanF9);
        break;
    case Key_Down:
        zsnes_api_trigger_event(1, ScanZ);
        break;
    case Key_Right:
        zsnes_api_trigger_event(1, ScanS);
        break;
    case Key_Up:
        zsnes_api_trigger_event(1, ScanW);
        break;
    case Key_Left:
        zsnes_api_trigger_event(1, ScanA);
        break;
    case Key_Enter:
        zsnes_api_trigger_event(1, ScanEnter);
        break;
    }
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

int CGameWnd::ValidRect(QMouseEvent *)
{
    return 0;
}

void CGameWnd::paintEvent(QPaintEvent *)
{
}

void CGameWnd::mouseReleaseEvent(QMouseEvent *)
{
}

void CGameWnd::mousePressEvent(QMouseEvent *)
{
}

void CGameWnd::mouseDoubleClickEvent(QMouseEvent *)
{
}
