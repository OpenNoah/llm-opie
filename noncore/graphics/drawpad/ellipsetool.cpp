/***************************************************************************
 *                                                                         *
 *   DrawPad - a drawing program for Opie Environment                      *
 *                                                                         *
 *   (C) 2002 by S. Prud'homme <prudhomme@laposte.net>                     *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include "ellipsetool.h"

#include "drawpad.h"
#include "drawpadcanvas.h"

#include <qimage.h>

EllipseTool::EllipseTool(DrawPad* drawPad, DrawPadCanvas* drawPadCanvas)
    : ShapeTool(drawPad, drawPadCanvas)
{
}

EllipseTool::~EllipseTool()
{
}

void EllipseTool::drawFinalShape(QPainter& p)
{
    p.setRasterOp(Qt::NotROP);
    p.drawRect(QRect(m_polyline[2], m_polyline[0]));
    p.setRasterOp(Qt::CopyROP);

    // np1501: no anti-aliasing here
    p.setPen(m_pDrawPad->pen());
    QRect r(m_polyline[2], m_polyline[0]);
    int w = r.left() - r.right();
    int h = r.top() - r.bottom();
    int x, y;
    if (w > 0)
        x = r.right();
    else
        x = r.left();
    if (h > 0)
        y = r.bottom();
    else
        y = r.top();
    w = w < 0 ? -w : w;
    h = h < 0 ? -h : h;
    p.drawEllipse(x, y, w, h);
}

void EllipseTool::drawTemporaryShape(QPainter& p)
{
    p.setRasterOp(Qt::NotROP);
    p.drawRect(QRect(m_polyline[2], m_polyline[1]));
    p.drawRect(QRect(m_polyline[2], m_polyline[0]));
}
