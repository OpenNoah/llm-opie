/* libHWRPanel.so: a panel to write a letter on. The members' names are ours. */
#ifndef HWPANEL_H
#define HWPANEL_H

#include <qwidget.h>
#include <qpen.h>
#include <qtimer.h>

#include "chshw.h"

typedef unsigned short WORD;

class HWRWrapper;

class HWPanel : public QWidget
{
    Q_OBJECT
public:
    HWPanel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~HWPanel();

    void clear();
    void readConfigInfo();
    void addStrokePoint(short x, short y);
    void addStrokeEnd();
    void addAStrokeEnd();
    void clearStroke();

signals:
    void signalSendChar(WORD c);        /* a letter recognised */
    void signalPenDown();
    void signalPenWriting();
    void signalPenStop();

private slots:
    void recognize();
    void endPenWriting();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    int m_interval;             /* ms from the last stroke to recognize() */
    QPen *m_pen;
    QPoint m_last;              /* x -1: the pen is up */
    QPoint m_down;
    SamplePoint *m_points;
    int m_count;
    QTimer *m_recogTimer;
    bool m_writing;
    QTimer *m_writeTimer;
    HWRWrapper *m_wrapper;
};

#endif
