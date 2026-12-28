#ifndef GAMEWND_H
#define GAMEWND_H

#include <qwidget.h>

// The window of the player: takes the keys and pauses the game when another window comes up.
// The emulator itself draws on the framebuffer.
class CGameWnd : public QWidget
{
    Q_OBJECT
public:
    CGameWnd(const char *file);
    ~CGameWnd();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseDoubleClickEvent(QMouseEvent *e);

private:
    int ValidRect(QMouseEvent *e);
    void Delay(unsigned long ms);

    void *m_unusedPics[6];              // the buttons of gbcplayer's window
    int m_unused;
    const char *m_file;
    bool m_paused;
};

#endif
