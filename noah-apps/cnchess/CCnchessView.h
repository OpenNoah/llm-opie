#ifndef CCNCHESSVIEW_H
#define CCNCHESSVIEW_H

#include <qscrollview.h>

/* The board, after VSCCPView of VSCCPW */
class CCnchessView : public QScrollView
{
    Q_OBJECT
public:
    CCnchessView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CCnchessView();

    void RequireDrawCell(short pos);
    void OnLetComputerThink();

    bool m_thinking;            // the thread of the computer's move runs

signals:
    void stopRedTime();
    void stopBlackTime();
    void stopTime();
    void mysignal0();

public slots:
    void stopMP3();

protected:
#ifdef NOAH_HOST_PORT
    void timerEvent(QTimerEvent *e);    // the computer's move
    int m_turnTimer;
#endif
    void drawContents(QPainter *p, int cx, int cy, int cw, int ch);
    void contentsMousePressEvent(QMouseEvent *e);

private:
    short m_pieceSelecting;
};

extern CCnchessView *m_cnchessview;
extern bool bStart;             // a game was started

#endif
