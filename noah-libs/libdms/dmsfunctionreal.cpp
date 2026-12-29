// A curve fitted to points: a polynomial, a logarithm, an exponential function or the Lagrange polynomial.

#include "dmsnames.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>

#include "dmsfunctionreal.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstext.h"

#include "dmshostinit.h"

DMSFunctionReal::DMSFunctionReal(QCanvas *canvas)
    : DMSFunction(canvas)
{
    m_572 = 1;
    m_532.setAutoDelete(false);
    m_564 = 0;
    m_416 = "";
#ifndef __mips__
    m_568 = 0;          // vendor: not set, freed by the destructor even if there were no points
#endif
}

DMSFunctionReal::~DMSFunctionReal()
{
    free(m_568);
}

void DMSFunctionReal::AddPoints(QList<DMSPoint> list)
{
    m_532 = list;
    m_568 = (tag_CDMSPOINT *)malloc(list.count() * sizeof(tag_CDMSPOINT));
    for (DMSPoint *point = list.first(); point; point = list.next())
        point->AddToList(this);
}

// Makes the expression from the points: m_564 is 0 polynomial of degree m_572, 1 a*ln(x)+b, 2 b*a^x, 3 Lagrange.
void DMSFunctionReal::ConstructExpress()
{
    char number[HOST_TEXT(32)];     // vendor: overflows for numbers from 1e18 on
    double a, b;
    m_416 = "";
#ifndef __mips__
    if (m_532.isEmpty()) {      // the vendor reads in front of its array
        setExist(false);
        return;
    }
#endif
    int i = 0;
    for (DMSPoint *point = m_532.first(); point; point = m_532.next()) {
        m_568[i].x = ScreenXtoX(point->m_368);
        m_568[i].y = ScreenYtoY(point->m_376);
        i++;
    }
    if (m_564 == 0) {
        double *coef = (double *)malloc((m_572 + 1) * sizeof(double));      // vendor: never freed; not set by the call if
                                                                                // they do not suffice (too few, same x)
#ifndef __mips__
        for (int i = 0; i <= m_572; i++)
            coef[i] = HUGE_VAL;         // stays if there is no line
#endif
        DMSGiacFunction::Fittingequation(m_568, m_532.count(), coef, m_572);
#ifndef __mips__
        bool line = coef[0] != HUGE_VAL;    // vendor: y=nan*x+(nan)
        if (line != dmsExist())
            setExist(line);
        for (int i = 0; !line && i <= m_572; i++)
            coef[i] = 0;
#endif
        for (int i = 0; i < m_572; i++)
            m_416 = m_416 + PointSavePos(coef[i]) + "*x+";
        m_416 = m_416 + "(" + PointSavePos(coef[m_572]) + ")";
    } else if (m_564 == 1) {
        std::string text = "[";
        for (int i = 0; i < (int)m_532.count() - 1; i++) {
            sprintf(number, "%.12f", m_568[i].x);
            text = text + "[" + number + ",";
            sprintf(number, "%.12f", m_568[i].y);
            text = text + number + "]" + ",";
        }
        sprintf(number, "%.12f", m_568[m_532.count() - 1].x);
        text = text + "[" + number + ",";
        sprintf(number, "%.12f", m_568[m_532.count() - 1].y);
        text = text + number + "]]";
        if (DMSGiacFunction::GetLogRegression(text, &a, &b)) {
            if (!dmsExist())
                setExist(true);
            m_416 = m_416 + PointSavePos(a) + "*ln(x)+";
            m_416 = m_416 + "(" + PointSavePos(b) + ")";
            qDebug("m_pExpression=%s", m_416.latin1());
        } else if (dmsExist()) {
            setExist(false);
        }
    } else if (m_564 == 2) {
        std::string text = "[";
        for (int i = 0; i < (int)m_532.count() - 1; i++) {
            sprintf(number, "%.12f", m_568[i].x);
            text = text + "[" + number + ",";
            sprintf(number, "%.12f", m_568[i].y);
            text = text + number + "]" + ",";
        }
        sprintf(number, "%.12f", m_568[m_532.count() - 1].x);
        text = text + "[" + number + ",";
        sprintf(number, "%.12f", m_568[m_532.count() - 1].y);
        text = text + number + "]]";
        if (DMSGiacFunction::GetExpRegression(text, &b, &a)) {
            if (!dmsExist())
                setExist(true);
            m_416 = m_416 + PointSavePos(a) + "*(" + PointSavePos(b) + ")^x";
            qDebug("m_pExpression=%s", m_416.latin1());
        } else if (dmsExist()) {
            setExist(false);
        }
    } else if (m_564 == 3) {
        m_416 = DMSGiacFunction::LagrangePlot(m_568, m_532.count(), Pointnumber);
        if (m_416 != "undef") {
            m_416 = m_416.mid(6, m_416.length() - 7);
            setExist(true);
        } else {
            setExist(false);
        }
    }
    m_428 = QString(m_416);
    setDmsNameStr(m_416);
    setDmsHideName(false);
}

void DMSFunctionReal::ComputePoint()
{
    ConstructExpress();
    if (dmsExist())
        DMSFunction::ComputePoint();
    else
        m_448->setText(tr("y=不存在"));
}

void DMSFunctionReal::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_564;
        int count = 0;
        s >> count;
        QList<DMSPoint> list;
        for (int i = 0; i < count; i++) {
            int id;
            s >> id;
            DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
            if (!point) {
                bLoadSuccess = false;
                qWarning("load DMSFunctionReal %d Point!!!", i);
                return;
            }
            list.append(point);
        }
        AddPoints(list);
    }
    DMSBaseAttribute::load(s);
    if (dmsShown())
        show();
    drawfunction();
}

// The degree m_572 is not saved: a loaded polynomial is a straight line.
void DMSFunctionReal::save(QDataStream &s)
{
    s << 1;             // version
    s << m_564;
    int count = m_532.count();
    s << count;
    for (int i = 0; i < count; i++)
        s << m_532.at(i)->m_76;
    DMSBaseAttribute::save(s);
}

void DMSFunctionReal::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSFunctionReal::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

int DMSFunctionReal::rtti() const
{
    return 0xc80;
}
