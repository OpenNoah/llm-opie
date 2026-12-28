#ifndef GAMEWND_H
#define GAMEWND_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qtimer.h>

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
    void mouseMoveEvent(QMouseEvent *e);

private slots:
    void tmClicktimeout();

private:
    enum { None, OverA, OverB, PressedA, PressedB, Pressed };
    void DrawButtons();
    int ValidRect(QMouseEvent *e);
    void Delay(unsigned long ms);

    QPixmap *m_pmRight;                 // the strip with the two buttons; nobody shows it
    QPixmap *m_pmA;
    QPixmap *m_pmB;
    QPainter *m_painter;
    QRect *m_rcA;
    QRect *m_rcB;
    int m_mouse;
    QTimer *m_tmClick;
    int m_unused;
    const char *m_file;
    bool m_paused;
};

#endif
