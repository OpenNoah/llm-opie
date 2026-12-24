/* vlpnote.cpp -- VLPNote (vendor 0x516720..0x519B70). */

#include "vlpnote.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qfontmetrics.h>
#include <stdlib.h>
#include "nk2pub.h"


int VLPNote::s_iNum = 0;

void VLPNote::readDataOK()
{
    attrChanged();
}

void VLPNote::setColor(const QColor& c)
{
    m_color = c;
}

void VLPNote::attrChanged()
{
    QFont font("noah", 12);
    QFontMetrics fm(font);
    int count = m_textList.count();
    int w = 0;
    int i;
    for (i = 0; i < count; i++) {
        int lw = fm.width(m_textList[i]);
        if (lw > w)
            w = lw;
    }
    QPixmap pix(w, count * fm.height());
    QPainter p(&pix);
    p.setFont(font);
    p.setPen(m_color);
    p.setBrush(Qt::NoBrush);
    int y = 0;
    for (i = 0; i < count; i++) {
        y += fm.height();
        p.drawText(0, y, m_textList[i]);
    }
    p.end();
    *m_pImage = pix;
    m_pImage->setAlphaBuffer(true);
    mainImageChanged();
}

VLPNote::~VLPNote()
{
    s_iNum--;
}

void VLPNote::saveDataToStringList(QStringList& list)
{
    VLPUtensil::saveDataToStringList(list);
    list.append(QString::number(m_color.rgb() & 0xffffff));
    int count = m_textList.count();
    list.append(QString::number(count));
    for (int i = 0; i < count; i++)
        list.append(m_textList[i]);
}

void VLPNote::setTextList(const QStringList& list)
{
    m_textList = list;
}

void VLPNote::readDataFromStringList(QStringList& list, int& n)
{
    VLPUtensil::readDataFromStringList(list, n);
    m_color = QColor(list[n++].toInt());
    int count = list[n++].toInt();
    m_textList.clear();
    for (int i = 0; i < count; i++)
        m_textList.append(list[n++]);
}

VLPNote::VLPNote(int x, int y)
    : VLPUtensil(UT_NOTE, x, y)
{
    s_iNum++;
    m_textList.clear();
    m_color = Qt::black;
}
