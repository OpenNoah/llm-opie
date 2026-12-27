// The whole screen in five colours, two seconds each. A touch ends it.
#include "lcddlg.h"
#include <qpe/qcopenvelope_qws.h>

QColor color[5] = { Qt::red, Qt::white, Qt::green, Qt::black, Qt::blue };

LcdDlg::LcdDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    m_color = 0;
    setBackgroundColor(color[0]);
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    startTimer(2000);
    showMaximized();
}

LcdDlg::~LcdDlg()
{
}

void LcdDlg::timerEvent(QTimerEvent *)
{
    m_color++;
    if (m_color == 5)
        m_color = 0;
    setBackgroundColor(color[m_color]);
}

void LcdDlg::mousePressEvent(QMouseEvent *e)
{
    if (e)
        accept();
}
