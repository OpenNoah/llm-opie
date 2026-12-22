/* vlonote.cpp -- VLONote, the 注释 utensil (vendor TU 0x4EE080..
 * 0x4F1020, static initialiser 0x4EE140). See vlonote.h. Functions are
 * in the vendor's address order; setTextList.. are emitted after the
 * initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlonote.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <stdlib.h>

int VLONote::s_iNum = 0;                        /* 0x5d77c0 */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLONote::drawControlPoints(QPainter& p)
{
    p.save();
    p.setBrush(Qt::NoBrush);
    p.setPen(Qt::red);
    p.drawRect(m_rect);
    p.restore();
}

void VLONote::setTextList(const QStringList& list)
{
    m_textList = list;
}

VLONote::VLONote(int x, int y)
    : VLOUtensil(UT_NOTE)
{
    s_iNum++;
    setPoint1(QPoint(x, y));
    m_textList.clear();
}

VLONote::~VLONote()
{
    s_iNum--;
}

void VLONote::redraw()
{
    QFont font("noah", 12, 50);
    QFontMetrics fm(font);
    int n = m_textList.count();
    int w = 0;
    for (int i = 0; i < n; i++) {
        int tw = fm.width(m_textList[i]);
        if (tw > w)
            w = tw;
    }
    int h = n * fm.height();
    QPixmap pix(w, h);
    QPainter p(&pix);
    p.setFont(font);
    p.setPen(m_lineColor);
    p.setBrush(Qt::NoBrush);
    int y = 0;
    for (int i = 0; i < n; i++) {
        y += fm.height();
        p.drawText(0, y, m_textList[i]);
    }
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    mainImageChanged();
    m_rect.setWidth(w);
    m_rect.setHeight(h);
    m_rect.moveCenter(m_point1);
}

void VLONote::saveDataToStringList(QStringList& list)
{
    VLOUtensil::saveDataToStringList(list);
    int n = m_textList.count();
    list.append(QString::number(n));
    for (int i = 0; i < n; i++)
        list.append(m_textList[i]);
}

void VLONote::readDataFromStringList(QStringList& list, int& n)
{
    VLOUtensil::readDataFromStringList(list, n);
    int cnt = list[n++].toInt();
    m_textList.clear();
    for (int i = 0; i < cnt; i++)
        m_textList.append(list[n++]);
}
