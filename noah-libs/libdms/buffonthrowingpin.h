#ifndef BUFFONTHROWINGPIN_H
#define BUFFONTHROWINGPIN_H

#include "nmqdialog.h"
#include "dmshostcanvas.h"
#include <qlist.h>

class QCanvas;
class QCanvasLine;
class QLabel;
class QLineEdit;
class QPushButton;
class QTimerEvent;
class QWidget;

class BuffonThrowingPin : public NMQDialog
{
    Q_OBJECT
public:
    BuffonThrowingPin(QWidget *parent = 0, const char *name = 0);
    virtual ~BuffonThrowingPin();
    virtual void timerEvent(QTimerEvent *);
    void initUI();

private slots:
    void restart();
    void throwingPin();
    void clearZero();
    int getValueN();
    double getValueA();
    void updateK(int);
    void calculatePI();
    int cross(double, double);
    void continueThrowingPin();
    void SwitchTimer();

public:
    int                     m_timerId;
    bool                    m_running;
    bool                    m_started;
    QCanvas *               m_canvas;
    QCanvasLine *           m_line;
    QCanvasLine *           m_pin;
    QLabel *                m_titleLabel;
    QPushButton *           m_startButton;
    QPushButton *           m_switchButton;
    QPushButton *           m_clearButton;
    QPushButton *           m_quitButton;
    QLabel *                m_piLabel;
    QLabel *                m_nLabel;
    QLabel *                m_kLabel;
    QLabel *                m_aLabel;
    QLineEdit *             m_piEdit;
    QLineEdit *             m_nEdit;
    QLineEdit *             m_kEdit;
    QLineEdit *             m_aEdit;
    QList<QCanvasLine>      m_pins;
    int                     m_pinCount;
    double                  m_length;
    int                     m_n;            // pins thrown
    int                     m_k;            // pins that crossed a line
    int                     m_crossed;
    int                     m_340;    // not seen in use
    double                  m_distance;
};

#endif
