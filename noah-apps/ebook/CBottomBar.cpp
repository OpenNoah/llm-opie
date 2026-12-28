/*
 * CBottomBar.cpp: CBottomBar (see CBottomBar.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qiconset.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <nk2skinbutton.h>
#include "CBottomBar.h"
#include "commonfuncs.h"
void CBottomBar::ShowCurrentPage(unsigned long page)
{
    QString text;
    text.sprintf("%d", (int)page);
    text = QObject::tr("The") + text + QObject::tr("Page");
    m_current = text;
    DrawText();
}

void CBottomBar::btnStartPageClicked()
{
    emit ButtonClicked(BTN_START);
}

void CBottomBar::btnPrevPageClicked()
{
    emit ButtonClicked(BTN_PREV);
}

void CBottomBar::DrawText()
{
    QPixmap back;
#ifdef NOAH_HOST_RESIZE
    back = QPixmap(QMAX(width(), 1), 20);
    {
        QPixmap line;
        line.convertFromImage(QImage(QString(EB_PICTURES) + "status_bar.png"));
        QPainter fill(&back);
        for (int x = 0; x < width(); x += line.width())
            fill.drawPixmap(x, 0, line);
    }
    QPainter p(&back);
#else
    back.convertFromImage(QImage(QString(EB_PICTURES) + "status_bar.png"));
    QPainter p(&back);
#endif
    p.setFont(QFont("times", 12));
    QColor color(colorGroup().foreground());
    p.setPen(QPen(color));
    p.drawText(2, 2, 60, 20, AlignLeft, m_current);
    p.drawText(60, 2, 60, 20, AlignLeft, m_total);
    bitBlt(this, 0, 0, &back);
}

void CBottomBar::ShowTotalPage(unsigned long pages)
{
    QString text;
    text.sprintf("%d", (int)pages);
    text = QObject::tr("Total") + text + QObject::tr("Page");
    m_total = text;
    DrawText();
}

void CBottomBar::Clear()
{
    m_current = QString::null;
    m_total = QString::null;
    repaint();
}

#ifdef NOAH_HOST_RESIZE
void CBottomBar::resizeEvent(QResizeEvent *e)
{
    QLabel::resizeEvent(e);
    const int more = width() - 320;
    m_start->move(117 + more, 0);
    m_prev->move(160 + more, 0);
    m_next->move(215 + more, 0);
    m_end->move(270 + more, 0);
}
#endif

void CBottomBar::paintEvent(QPaintEvent *)
{
    DrawText();
    m_start->repaint();
    m_prev->repaint();
    m_next->repaint();
    m_end->repaint();
}


CBottomBar::CBottomBar(QWidget *parent, int x, int y, int w, int h) : QLabel(parent), m_current(0), m_total(0)
{
    QPixmap back;
    back.convertFromImage(QImage(QString(EB_PICTURES) + "status_bar.png"));
    setBackgroundPixmap(back);
    setAlignment(AlignBottom);
#ifndef NOAH_HOST_RESIZE
    setGeometry(x, y, w, h);
#endif
    m_start = new NK2SkinButton(this, QIconSet(), QObject::tr("StartPage"));
    m_start->setEnabled(FALSE);
    connect(m_start, SIGNAL(clicked()), this, SLOT(btnStartPageClicked()));
    m_prev = new NK2SkinButton(this, QIconSet(), QObject::tr("LastPage"));
    m_prev->setEnabled(FALSE);
    connect(m_prev, SIGNAL(clicked()), this, SLOT(btnPrevPageClicked()));
    m_next = new NK2SkinButton(this, QIconSet(), QObject::tr("NextPage"));
    m_next->setEnabled(FALSE);
    connect(m_next, SIGNAL(clicked()), this, SLOT(btnNextPageClicked()));
    m_end = new NK2SkinButton(this, QIconSet(), QObject::tr("EndPage"));
    m_end->setEnabled(FALSE);
    connect(m_end, SIGNAL(clicked()), this, SLOT(btnEndPageClicked()));
    m_start->setGeometry(117, 0, 50, 20);
    m_prev->setGeometry(160, 0, 50, 20);
    m_next->setGeometry(215, 0, 50, 20);
    m_end->setGeometry(270, 0, 50, 20);
#ifdef NOAH_HOST_RESIZE         // now that the buttons are there
    setGeometry(x, y, w, h);
#endif
    QString text;
    text.sprintf("%d", 1);
    text = QObject::tr("The") + text + QObject::tr("Page");
    m_current = text;
    QFont font;
    font.setPointSize(12);
    setFont(font);
}

void CBottomBar::SetButton(E_BUTTONTYPE type, bool on)
{
    switch (type) {
    case BTN_ALL:
        m_start->setEnabled(on);
        m_prev->setEnabled(on);
        m_next->setEnabled(on);
        m_end->setEnabled(on);
        break;
    case BTN_END:
        m_end->setEnabled(on);
        break;
    case BTN_NEXT:
        m_next->setEnabled(on);
        break;
    case BTN_PREV:
        m_prev->setEnabled(on);
        break;
    case BTN_START:
        m_start->setEnabled(on);
        break;
    }
}

void CBottomBar::btnNextPageClicked()
{
    emit ButtonClicked(BTN_NEXT);
}

void CBottomBar::btnEndPageClicked()
{
    emit ButtonClicked(BTN_END);
}

CBottomBar::~CBottomBar()
{
}
