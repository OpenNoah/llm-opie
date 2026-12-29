// Draws the iteration x = a * x * (1 - x).

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolortable.h"
#include "dmsiteratenet.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include "dmscirclegugan.h"
#include "dmsconstrainpoint.h"
#include "dmsfunction.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsparameterpoint.h"
#include "dmstext.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"
#include "dmathview.h"
#include "mainwindow.h"
#include "dmshostinit.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

void IterateNet::Exit()
{
    if (m_pDMathView)
        m_pDMathView->initialize();
}

IterateNet::~IterateNet()
{
    m_pMainWin->m_416 = true;
    if (m_400)
        delete m_400;
    if (m_404)
        delete m_404;
    if (m_408)
        delete m_408;
    if (m_396)
        delete m_396;
    if (m_384)
        delete m_384;
    if (m_392)
        delete m_392;
}

void IterateNet::compute()
{
    if (!m_pTracePixmap)
        return;
    m_pTracePixmap->getPixmap()->fill(Qt::white);
    m_pTracePixmap->m_60->repaintAxesAndGridNoUpdate();
    QPainter p(m_pTracePixmap->getPixmap());
    p.setPen(Qt::black);
    p.drawLine((int)DmsSysX, (int)DmsSysY, (int)(DmsSysX + DmsSysY), 0);
    m_376 = m_408->m_496;
    m_368 = m_400->m_496;
    m_416 = m_404->m_496;
    if (!m_1224) {
        m_396->setDetXY(180, 150);
        m_1224 = true;
    }
    m_424[0] = m_416;
    m_824[0] = 0;
    for (int i = 1; i < m_376; i++) {
#ifndef __mips__
        if (i >= 50)    // the vendor writes behind the arrays
            break;
#endif
        p.setPen(Qt::red);
        if (!(i & 1)) {
            m_824[i] = m_824[i - 1];
            m_424[i] = m_824[i];
            p.drawLine(dmsPix(XtoScreenX(m_424[i - 1])), dmsPix(YtoScreenY(m_824[i - 1])), dmsPix(XtoScreenX(m_424[i])),
                       dmsPix(YtoScreenY(m_824[i])));
        } else {
            m_424[i] = m_424[i - 1];
            m_824[i] = m_424[i] * m_368 * (1 - m_424[i]);
            p.drawLine(dmsPix(XtoScreenX(m_424[i - 1])), dmsPix(YtoScreenY(m_824[i - 1])), dmsPix(XtoScreenX(m_424[i])),
                       dmsPix(YtoScreenY(m_824[i])));
        }
    }
}

IterateNet::IterateNet(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_388 = canvas;
    m_1224 = false;
    m_pMainWin->m_416 = false;
    m_400 = new DMSIntervalStepGugan(m_388);
    m_400->m_536 = 0;
    m_400->setDmsNameStr(allotName((NameType)1));
    m_400->setDmsHideName(false);
    QPoint first(200, 50);
    m_400->setGugan(first, 0.1, 0.1, 4.1);
    m_400->setLength(3.2);
    m_400->show();
    m_404 = new DMSIntervalStepGugan(m_388);
    m_404->m_536 = 0;
    m_404->setDmsNameStr("x0");
    m_404->setDmsHideName(false);
    QPoint second(200, 90);
    m_404->setGugan(second, 0.1, 0.1, 1);
    m_404->setLength(0.7);
    m_404->show();
    m_404->m_480->setDmsNameStr("初值");
    m_408 = new DMSIntervalStepGugan(m_388);
    m_408->m_536 = 0;
    m_408->setDmsNameStr("n");
    m_408->setDmsHideName(false);
    QPoint third(200, 130);
    m_408->setGugan(third, 1, 1, 50);
    m_408->m_480->setDmsNameStr("迭代次数");
    m_408->setLength(26);
    m_408->show();
    m_392 = new DMSFunction(m_388);
    m_392->setDmsColor(Qt::black);
    m_392->m_460 = false;
    m_392->setExpress("a*x*(1-x)");
    m_392->setVisible(true);
    m_392->drawfunction();
    m_392->setDmsNameStr("a*x*(1-x)");
    m_392->setDmsHideName(false);
    m_392->m_448->setXY(50, 30);
    m_396 = new DMSParameterPoint(m_388);
    m_396->m_532 = false;
    m_396->setParameterX(m_404->m_484->variableName());
    m_396->setParameterY(0);
    m_396->setDmsHideName(true);
    m_396->setVisible(true);
    m_396->setDmsNameStr("x0");
    m_396->setExpShow(true);
    m_396->compute();
    if (m_388)
        m_388->update();
    m_396->setDetXY(180, 180);
    m_384 = new QPushButton(tr("退出"), m_pDMathView);
    m_384->move(250, 10);
    m_384->setFixedSize(40, 20);
    m_384->show();
    connect(m_384, SIGNAL(clicked()), this, SLOT(Exit()));
    if (m_388)
        m_388->update();
}
