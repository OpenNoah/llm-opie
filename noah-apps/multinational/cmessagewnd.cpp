/*
 * cmessagewnd.cpp: CMessageWnd (see cmessagewnd.h). Not used by the program
 * (vendor).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include <qtimer.h>
#include "cmessagewnd.h"
#include "mulglobal.h"

CMessageWnd::CMessageWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setGeometry(80, 120, 160, 30);
    setBackgroundColor(QColor(255, 203, 179));
    m_picDir = QString(GetPicDir());
    m_pTimer = new QTimer(this);
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(ShowTimeLen()));
}

CMessageWnd::~CMessageWnd()
{
}

void CMessageWnd::ShowMessage(QString text)
{
    m_text = text;
    m_pTimer->start(500);
    QWidget::show();
}

void CMessageWnd::ShowTimeLen()
{
    m_pTimer->stop();
    hide();
}

void CMessageWnd::close()
{
    QWidget::close();
}

void CMessageWnd::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawText(0, 0, width(), height(), AlignCenter, tr(m_text.latin1()));
}
