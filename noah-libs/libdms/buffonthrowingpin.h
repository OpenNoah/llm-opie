#ifndef BUFFONTHROWINGPIN_H
#define BUFFONTHROWINGPIN_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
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
    int                     m_212;
    bool                    m_216;
    bool                    m_217;
    QCanvas *               m_220;
    QCanvasLine *           m_224;
    QCanvasLine *           m_228;
    QLabel *                m_232;
    QPushButton *           m_236;
    QPushButton *           m_240;
    QPushButton *           m_244;
    QPushButton *           m_248;
    QLabel *                m_252;
    QLabel *                m_256;
    QLabel *                m_260;
    QLabel *                m_264;
    QLineEdit *             m_268;
    QLineEdit *             m_272;
    QLineEdit *             m_276;
    QLineEdit *             m_280;
    QList<QCanvasLine>      m_284;
    int                     m_316;
    double                  m_320;
    double                  m_328;
    int                     m_336;
    int                     m_340;    // not seen in use
    double                  m_344;
};

#endif
