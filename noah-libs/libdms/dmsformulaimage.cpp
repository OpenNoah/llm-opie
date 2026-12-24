// The picture of a formula on the canvas, with the name of its object in front. libmitex
// writes the picture into a file.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qfont.h>
#include <qimage.h>
#include <qobject.h>
#include <qpainter.h>

#include "dmsbaseattribute.h"
#include "dmsformulaimage.h"
#include "dmsloadlib.h"
#include <qpe/noahrootfs.h>

void DMSFormulaImage::drawShape(QPainter &p)
{
    if (m_76) {
        if (m_60 == "") {
            m_60 = m_72->dmsName();
            // vendor: the width of the name is taken as eight pixels a character
            for (const char *s = m_60.latin1(); *s; s++)
                m_80++;
            m_80 += 2;
            m_80 *= 8;
        }
        p.setFont(QFont("Times", 16, QFont::Normal));
        p.drawText((int)x(), (int)y() + 20, QObject::tr((m_60 + ": ").latin1()));
        p.drawImage((int)x() + m_80, (int)y(), *m_76);
    }
}

void DMSFormulaImage::setFormulaString(const QString &formula)
{
    if (m_76) {
        delete m_76;
        m_76 = 0;
    }
    QString file = DMSLoadLib::dmsCreateGifFromEq((char *)formula.latin1());
    m_76 = new QImage(file);
    setSize(m_76->width(), m_76->height());
    if (m_76->isNull()) {
        delete m_76;
        m_76 = 0;
    }
    remove(NOAH_PATH_C(file.latin1()));
}

void DMSFormulaImage::setItem(DMSBaseAttribute *item)
{
    m_72 = item;
    m_60 = item->dmsName();
}

DMSFormulaImage::~DMSFormulaImage()
{
    if (m_76) {
        delete m_76;
        m_76 = 0;
    }
}

DMSFormulaImage::DMSFormulaImage(QCanvas *canvas)
    : QCanvasRectangle(canvas)
{
    m_76 = 0;
    m_60 = "";
    m_80 = 0;
}

void DMSFormulaImage::movePos()
{
    move(m_64, m_68);
}

void DMSFormulaImage::move(int x, int y)
{
    m_64 = x;
    m_68 = y;
    QCanvasRectangle::move(x + m_72->m_236, y + m_72->m_240);
}

int DMSFormulaImage::rtti() const
{
    return 2820;
}

void DMSFormulaImage::ModPos(int dx, int dy)
{
    m_72->m_236 += dx;
    m_72->m_240 += dy;
}

DMSBaseAttribute *DMSFormulaImage::getItem()
{
    return m_72;
}
