// The conic of an equation in x and y. libdmsgiac finds the coefficients of the text.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpainter.h>
#include <qregexp.h>

#include "dmsellipse.h"
#include "dmsfunctionconic.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmshyperbola.h"
#include "dmsobjectlist.h"
#include "dmsparabola.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

DMSFunctionConic::DMSFunctionConic(QCanvas *canvas)
    : DMSConicBase(canvas)
{
    m_360 = new DMSPoint(canvas);
    m_360->AddToList(this);
    m_360->setXY(0, 0, true);
    m_372 = QPointArray(20);
    m_380 = QPointArray(20);
    m_388 = QPointArray(20);
    m_396 = QPointArray(20);
    m_1880 = new DMSPoint(canvas);
    m_1880->setDmsHide(true);
    m_1880->setDmsNameStr(allotName(NamePoint));
    m_1880->setComputed();
    m_1884 = new DMSPoint(canvas);
    m_1884->setDmsHide(true);
    m_1884->setComputed();
    m_1884->setDmsNameStr(allotName(NamePoint));
    m_1888 = new DMSPoint(canvas);
    m_1888->setDmsHide(false);
    m_1888->setComputed();
    m_1896 = true;
}

DMSFunctionConic::~DMSFunctionConic()
{
    hide();
    if (m_1880) {
        delete m_1880;
        m_1880 = 0;
    }
    if (m_1884) {
        delete m_1884;
        m_1884 = 0;
    }
    if (m_1888) {
        delete m_1888;
        m_1888 = 0;
    }
    if (m_360) {
        delete m_360;
        m_360 = 0;
    }
}

void DMSFunctionConic::ComputePoint()
{
    char *coef[6] = { 0 };
    int bad;
    QString text, error;
    double v[6];
    if (!ReplaceVariables(text, m_1892, error)) {
        setExist(false);
        return;
    }
    if (!dmsExist())
        setExist(true);
    DMSGiacFunction::getFunctionConicCoeffStr((char *)text.latin1(), coef);
    for (int i = 0; i < 6; i++) {
        v[i] = VariableFunctionValue(coef[i], 0, &bad);
        free(coef[i]);
    }
    tag_CDMSCONIC c HOST_ZERO;
    c.a[0] = v[0];
    c.a[1] = v[3];
    c.a[2] = v[5];
    c.a[3] = v[1] * 0.5;
    c.a[4] = v[2] * 0.5;
    c.a[5] = v[4] * 0.5;
    DMSClassifyConic(&c);
    memcpy(m_356, &c, sizeof(c));
    tag_CDMSPOINTLIST list = GetPointOnConic(m_356);
    for (int i = 0; i < list.count; i++) {
        m_408[i].x = XtoScreenX(list.point[i].x);
        m_408[i].y = YtoScreenY(list.point[i].y);
    }
    tag_CDMSPOINT in[4], out[20];
    tag_CDMSPOINT focus[2];
    Tag_CDMSLine line HOST_ZERO;
    int i;
    switch (m_356->type) {
    case CONIC_DOUBLE_LINE:
        if (list.count == 2) {
            m_1896 = true;
            line.x1 = m_408[0].x;
            line.y1 = m_408[0].y;
            line.x2 = m_408[1].x;
            line.y2 = m_408[1].y;
            tag_CDMSPOINT p1, p2;
            Line_two(line, &p1, &p2);
            m_364 = QPointArray(2);
            m_364.setPoint(0, fround(p1.x), fround(p1.y));
            m_364.setPoint(1, fround(p2.x), fround(p2.y));
        } else {
            m_1896 = false;
            setExist(false);
            m_364 = QPointArray(2);
            m_364.setPoint(0, 0, 0);
            m_364.setPoint(1, 0, 0);
        }
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        m_1880->setExist(false);
        m_1884->setExist(false);
        break;
    case CONIC_INTERSECTING_LINES:
    case CONIC_PARALLEL_LINES:
        if (list.count == 4) {
            m_1896 = true;
            line.x1 = m_408[0].x;
            line.y1 = m_408[0].y;
            line.x2 = m_408[1].x;
            line.y2 = m_408[1].y;
            tag_CDMSPOINT p1, p2;
            Line_two(line, &p1, &p2);
            m_364 = QPointArray(4);
            m_364.setPoint(0, fround(p1.x), fround(p1.y));
            m_364.setPoint(1, fround(p2.x), fround(p2.y));
            line.x1 = m_408[2].x;
            line.y1 = m_408[2].y;
            line.x2 = m_408[3].x;
            line.y2 = m_408[3].y;
            Line_two(line, &p1, &p2);
            m_364.setPoint(2, fround(p1.x), fround(p1.y));
            m_364.setPoint(3, fround(p2.x), fround(p2.y));
        } else {
            m_1896 = false;
            setExist(false);
            m_364 = QPointArray(2);
            m_364.setPoint(0, 0, 0);
            m_364.setPoint(1, 0, 0);
        }
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        m_1880->setExist(false);
        m_1884->setExist(false);
        break;
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
        if (list.count == 16) {
            m_1896 = true;
            m_364 = QPointArray(76);
            in[0].x = m_408[0].x;
            in[0].y = m_408[0].y;
            in[1].x = m_408[1].x;
            in[1].y = m_408[1].y;
            in[2].x = m_408[2].x;
            in[2].y = m_408[2].y;
            in[3].x = m_408[3].x;
            in[3].y = m_408[3].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[i].x = out[i].x;
                m_664[i].y = out[i].y;
                m_372.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_372.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[4].x;
            in[0].y = m_408[4].y;
            in[1].x = m_408[5].x;
            in[1].y = m_408[5].y;
            in[2].x = m_408[6].x;
            in[2].y = m_408[6].y;
            in[3].x = m_408[7].x;
            in[3].y = m_408[7].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[37 - i].x = out[i].x;
                m_664[37 - i].y = out[i].y;
                m_380.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_380.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[12].x;
            in[0].y = m_408[12].y;
            in[1].x = m_408[13].x;
            in[1].y = m_408[13].y;
            in[2].x = m_408[14].x;
            in[2].y = m_408[14].y;
            in[3].x = m_408[15].x;
            in[3].y = m_408[15].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[38 + i].x = out[i].x;
                m_664[38 + i].y = out[i].y;
                m_396.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_396.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[8].x;
            in[0].y = m_408[8].y;
            in[1].x = m_408[9].x;
            in[1].y = m_408[9].y;
            in[2].x = m_408[10].x;
            in[2].y = m_408[10].y;
            in[3].x = m_408[11].x;
            in[3].y = m_408[11].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[75 - i].x = out[i].x;
                m_664[75 - i].y = out[i].y;
                m_388.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_388.setPoint(19, fround(out[19].x), fround(out[19].y));
            for (i = 0; i < 76; i++)
                m_364.setPoint(i, fround(m_664[i].x), fround(m_664[i].y));
        } else {
            m_1896 = false;
            setExist(false);
            m_364 = QPointArray(2);
            m_364.setPoint(0, 0, 0);
            m_364.setPoint(1, 0, 0);
        }
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        if (c.type == CONIC_CIRCLE) {
            m_1880->setExist(false);
            m_1884->setExist(false);
        } else if (c.type == CONIC_ELLIPSE) {
            GetFocusOfEllipse(c, focus);
            m_1880->setXY(XtoScreenX(focus[0].x), YtoScreenY(focus[0].y), true);
            m_1884->setXY(XtoScreenX(focus[1].x), YtoScreenY(focus[1].y), true);
            m_1880->setExist(true);
            m_1884->setExist(true);
        }
        break;
    case CONIC_HYPERBOLA:
        if (list.count == 16) {
            m_1896 = true;
            m_364 = QPointArray(76);
            in[0].x = m_408[0].x;
            in[0].y = m_408[0].y;
            in[1].x = m_408[1].x;
            in[1].y = m_408[1].y;
            in[2].x = m_408[2].x;
            in[2].y = m_408[2].y;
            in[3].x = m_408[3].x;
            in[3].y = m_408[3].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[18 - i].x = out[i].x;
                m_664[18 - i].y = out[i].y;
                m_372.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_372.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[4].x;
            in[0].y = m_408[4].y;
            in[1].x = m_408[5].x;
            in[1].y = m_408[5].y;
            in[2].x = m_408[6].x;
            in[2].y = m_408[6].y;
            in[3].x = m_408[7].x;
            in[3].y = m_408[7].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[19 + i].x = out[i].x;
                m_664[19 + i].y = out[i].y;
                m_380.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_380.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[8].x;
            in[0].y = m_408[8].y;
            in[1].x = m_408[9].x;
            in[1].y = m_408[9].y;
            in[2].x = m_408[10].x;
            in[2].y = m_408[10].y;
            in[3].x = m_408[11].x;
            in[3].y = m_408[11].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[56 - i].x = out[i].x;
                m_664[56 - i].y = out[i].y;
                m_388.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_388.setPoint(19, fround(out[19].x), fround(out[19].y));
            in[0].x = m_408[12].x;
            in[0].y = m_408[12].y;
            in[1].x = m_408[13].x;
            in[1].y = m_408[13].y;
            in[2].x = m_408[14].x;
            in[2].y = m_408[14].y;
            in[3].x = m_408[15].x;
            in[3].y = m_408[15].y;
            myBezier(in, out, 0);
            for (i = 0; i < 19; i++) {
                m_664[57 + i].x = out[i].x;
                m_664[57 + i].y = out[i].y;
                m_396.setPoint(i, fround(out[i].x), fround(out[i].y));
            }
            m_396.setPoint(19, fround(out[19].x), fround(out[19].y));
            for (i = 0; i < 76; i++)
                m_364.setPoint(i, fround(m_664[i].x), fround(m_664[i].y));
        } else {
            m_1896 = false;
            setExist(false);
            m_364 = QPointArray(2);
            m_364.setPoint(0, 0, 0);
            m_364.setPoint(1, 0, 0);
        }
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        GetFocusOfHyperbolic(c, focus);
        m_1880->setXY(XtoScreenX(focus[0].x), YtoScreenY(focus[0].y), true);
        m_1884->setXY(XtoScreenX(focus[1].x), YtoScreenY(focus[1].y), true);
        m_1880->setExist(true);
        m_1884->setExist(true);
        break;
    case CONIC_PARABOLA: {
        if (list.count == 4) {
            m_1896 = true;
            m_364 = QPointArray(20);
            myBezier(m_408, m_664, 0);
            for (i = 0; i < 20; i++)
                m_364.setPoint(i, fround(m_664[i].x), fround(m_664[i].y));
        } else {
            m_1896 = false;
            setExist(false);
            m_364 = QPointArray(2);
            m_364.setPoint(0, 0, 0);
            m_364.setPoint(1, 0, 0);
        }
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        tag_CDMSPOINT f = GetFocusOfparabolic(c);
        m_1880->setXY(XtoScreenX(f.x), YtoScreenY(f.y), true);
        m_1880->setExist(true);
        m_1884->setExist(false);
        break;
    }
    case CONIC_SINGLE_POINT:
        m_364 = QPointArray(3);
        m_364.setPoint(0, dmsPix(m_408[0].x), dmsPix(m_408[0].y));
        m_364.setPoint(1, dmsPix(m_408[0].x) + 1, dmsPix(m_408[0].y));
        m_364.setPoint(2, dmsPix(m_408[0].x), dmsPix(m_408[0].y) + 1);
        DMSPolygon::RoundPointList(m_364);
        setPoints(m_364);
        m_1880->setExist(false);
        m_1884->setExist(false);
        break;
    default:
        setExist(false);
        m_1880->setExist(false);
        m_1884->setExist(false);
        break;
    }
    double a[6];
    tag_CDMSPOINT center HOST_ZERO;
    double angle;
    ConvertConicToStandardConic(m_356, a, &angle, &center);
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX(XtoScreenX(center.x));
            name->setY(YtoScreenY(center.y));
        }
    }
    if (dmsHideExp()) {
        if (!dmsExist())
            return;
        QString exp;
        switch (m_72) {
        case 1:
            exp = FormExpression1(c);
            break;
        case 0:
            exp = FormExpression(c);
            break;
        default:
            exp = FormExpression(c);
            break;
        }
        setExpression(exp);
        setFormulaPos(20, 20);
    }
}

void DMSFunctionConic::setFunctionConicStr(QString text)
{
    if (m_1892 != "") {
        QString s = m_1892;
        for (int i = 0; i < (int)variablelist.count(); i++) {
            DMSVariables *variable = variablelist.at(i);
            QString name = variable->variableName();
            if (s.find(name) != -1)
                variable->RemoveFromRel(this);
        }
    }
    m_1892 = text;
    QString s = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
}

// Moves the curve by v: x becomes x-(v.x), y becomes y-(v.y).
void DMSFunctionConic::functionMove(Vector v)
{
    QString number = QString::number(v.x);
    QString withX = "(x-(" + number + "))";
    const char *xText = withX.latin1();
    number = QString::number(v.y);
    QString withY = "(y-(" + number + "))";
    const char *yText = withY.latin1();
#ifdef __mips__
    char text[1024];
    memset(text, 0, sizeof(text));
#else       // a long expression does not fit into the vendor's 1024
    std::vector<char> room((m_1892.length() + 1) * (withX.length() + withY.length() + 1));
    char *text = &room[0];
#endif
    char signs[] = { '+', '-', '*', '/', '(', ')', '^' };
    const char *source = m_1892.latin1();
    int n = 0;
    for (int i = 0; source[i]; i++) {
        if (source[i] == 'x') {
            int before = 0, after = 0;
            for (int k = 0; k < 7; k++) {
                if (i == 0)
                    before = 1;
                if (source[i + 1] == 0)
                    after = 1;
                if (i != 0 && source[i - 1] == signs[k])
                    before = 1;
                if (signs[k] == source[i + 1])
                    after = 1;
            }
            if (before == 1 && after == 1) {
                for (int j = 0; xText[j]; j++)
                    text[n++] = xText[j];
            } else {
                text[n++] = 'x';
            }
        } else if (source[i] == 'y') {
            int before = 0, after = 0;
            for (int k = 0; k < 7; k++) {
                if (i == 0)
                    before = 1;
                if (source[i + 1] == 0)
                    after = 1;
                if (i != 0 && source[i - 1] == signs[k])
                    before = 1;
                if (signs[k] == source[i + 1])
                    after = 1;
            }
            if (before == 1 && after == 1) {
                for (int j = 0; yText[j]; j++)
                    text[n++] = yText[j];
            } else {
                text[n++] = 'y';
            }
        } else {
            text[n++] = source[i];
        }
    }
    text[n] = 0;
    m_1892 = QString(text);
    for (int i = 0; i < 25; i++)
        m_1892 = QString(m_1892.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_1892 = DMSGiacFunction::Simplif(m_1892.latin1());
    for (int i = 0; i < 25; i++)
        m_1892 = QString(m_1892.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    setModified(true);
}

// Reflects the curve: 0 in the y axis, 1 in the x axis, else in the origin.
void DMSFunctionConic::functionSymmetry(int kind)
{
#ifdef __mips__
    char text[1024];
    memset(text, 0, sizeof(text));
#else       // a long expression does not fit into the vendor's 1024
    std::vector<char> room(m_1892.length() * 4 + 8);
    char *text = &room[0];
#endif
    const char *source = m_1892.latin1();
    int n = 0;
    if (kind == 0) {
        QString with("(-x)");
        const char *p = with.latin1();
        char signs[] = { '+', '-', '*', '/', '(', ')', '^' };
        for (int i = 0; source[i]; i++) {
            if (source[i] == 'x') {
                int before = 0, after = 0;
                for (int k = 0; k < 7; k++) {
                    if (i == 0)
                        before = 1;
                    if (source[i + 1] == 0)
                        after = 1;
                    if (i != 0 && source[i - 1] == signs[k])
                        before = 1;
                    if (signs[k] == source[i + 1])
                        after = 1;
                }
                if (before == 1 && after == 1) {
                    for (int j = 0; p[j]; j++)
                        text[n++] = p[j];
                } else {
                    text[n++] = 'x';
                }
            } else {
                text[n++] = source[i];
            }
        }
        text[n] = 0;
    } else if (kind == 1) {
        QString with("(-y)");
        const char *p = with.latin1();
        char signs[] = { '+', '-', '*', '/', '(', ')', '^' };
        for (int i = 0; source[i]; i++) {
            if (source[i] == 'y') {
                int before = 0, after = 0;
                for (int k = 0; k < 7; k++) {
                    if (i == 0)
                        before = 1;
                    if (source[i + 1] == 0)
                        after = 1;
                    if (i != 0 && source[i - 1] == signs[k])
                        before = 1;
                    if (signs[k] == source[i + 1])
                        after = 1;
                }
                if (before == 1 && after == 1) {
                    for (int j = 0; p[j]; j++)
                        text[n++] = p[j];
                } else {
                    text[n++] = 'x';     // vendor: not y
                }
            } else {
                text[n++] = source[i];
            }
        }
        text[n] = 0;
    } else {
        QString withX("(-x)");
        const char *xText = withX.latin1();
        QString withY("(-y)");
        const char *yText = withY.latin1();
        char signs[] = { '+', '-', '*', '/', '(', ')', '^' };
        for (int i = 0; source[i]; i++) {
            if (source[i] == 'x') {
                int before = 0, after = 0;
                for (int k = 0; k < 7; k++) {
                    if (i == 0)
                        before = 1;
                    if (source[i + 1] == 0)
                        after = 1;
                    if (i != 0 && source[i - 1] == signs[k])
                        before = 1;
                    if (signs[k] == source[i + 1])
                        after = 1;
                }
                if (before == 1 && after == 1) {
                    for (int j = 0; xText[j]; j++)
                        text[n++] = xText[j];
                } else {
                    text[n++] = 'x';
                }
            } else if (source[i] == 'y') {
                int before = 0, after = 0;
                for (int k = 0; k < 7; k++) {
                    if (i == 0)
                        before = 1;
                    if (source[i + 1] == 0)
                        after = 1;
                    if (i != 0 && source[i - 1] == signs[k])
                        before = 1;
                    if (signs[k] == source[i + 1])
                        after = 1;
                }
                if (before == 1 && after == 1) {
                    for (int j = 0; yText[j]; j++)
                        text[n++] = yText[j];
                } else {
                    text[n++] = 'y';
                }
            } else {
                text[n++] = source[i];
            }
        }
        text[n] = 0;
    }
    m_1892 = QString(text);
    qDebug("22222222222222m_porigialExp=%s", m_1892.latin1());
    for (int i = 0; i < 25; i++)
        m_1892 = QString(m_1892.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_1892 = DMSGiacFunction::Simplif(m_1892.latin1());
    for (int i = 0; i < 25; i++)
        m_1892 = QString(m_1892.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    qDebug("333333333333m_porigialExp=%s", m_1892.latin1());
    setFunctionConicStr(m_1892);
    setModified(true);
}

// The parametric form.
QString DMSFunctionConic::FormExpression1(tag_CDMSCONIC c)
{
    QString exp;
    switch (c.type) {
    case CONIC_INTERSECTING_LINES:
    case CONIC_DOUBLE_LINE:
    case CONIC_PARALLEL_LINES:
        exp = FormExpression(c);
        break;
    case CONIC_CIRCLE: {
        double r;
        tag_CDMSPOINT center;
        char text[HOST_TEXT(24)];    // vendor: overflows for coordinates of more than 20 characters together
        GetCircleParametersEquation(c, &r, &center);
        exp = tr("半径:");
        exp += PointSavePos(r);
        exp += tr("圆心:");
        sprintf(text, "(%s,%s)", PointSavePos(center.x).latin1(), PointSavePos(center.y).latin1());
        exp += QString(text);
        break;
    }
    case CONIC_ELLIPSE:
        exp = DMSEllipse::FormExpression1(c);
        break;
    case CONIC_HYPERBOLA:
        exp = DMSHyperbola::FormExpression1(c);
        break;
    case CONIC_PARABOLA:
        exp = DMSParabola::FormExpression1(c);
        break;
    }
    return exp;
}

// The equation: standard form for ellipse, hyperbola and parabola, else ax^2+bxy+cy^2+dx+ey+f=0
QString DMSFunctionConic::FormExpression(tag_CDMSCONIC c)
{
    QString exp;
    switch (c.type) {
    case CONIC_ELLIPSE:
        exp = DMSEllipse::FormExpression(c.a);
        break;
    case CONIC_HYPERBOLA:
        exp = DMSHyperbola::FormExpression(c.a);
        break;
    case CONIC_PARABOLA:
        exp = DMSParabola::FormExpression(c.a);
        break;
    default: {
            const QString names[6] = { "x^2", "y^2", "", "xy", "x", "y" };
            c = SymplifyCoeffOfConic(c);
            if (fabs(c.a[0]) >= 0.01) {
                exp += PointSavePos(c.a[0]);
                exp += names[0];
            }
            if (fabs(2 * c.a[3]) >= 0.01) {
                if (c.a[3] > 0)
                    exp += QString("+");
                exp += PointSavePos(2 * c.a[3]);
                exp += names[3];
            }
            if (fabs(c.a[1]) >= 0.01) {
                if (c.a[1] > 0)
                    exp += QString("+");
                exp += PointSavePos(c.a[1]);
                exp += names[1];
            }
            if (fabs(2 * c.a[4]) >= 0.01) {
                if (c.a[4] > 0)
                    exp += QString("+");
                exp += PointSavePos(2 * c.a[4]);
                exp += names[4];
            }
            if (fabs(2 * c.a[5]) >= 0.01) {
                if (c.a[5] > 0)
                    exp += QString("+");
                exp += PointSavePos(2 * c.a[5]);
                exp += names[5];
            }
            if (fabs(c.a[2]) >= 0.01) {
                if (c.a[2] > 0)
                    exp += QString("+");
                exp += PointSavePos(c.a[2]);
                exp += names[2];
            }
            exp += QString("=0");
        break;
    }
    }
    return exp;
}

void DMSFunctionConic::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_1892;
    setFunctionConicStr(m_1892);
    DMSConicBase::load(s);
    drawFunctionConic();
    if (version > 0) {
        if (!m_1880 || !m_1884 || !m_1888) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        removeObjectName(m_1880->dmsName());
        removeObjectName(m_1884->dmsName());
        m_1880->loadBaseAttr(s);
        m_1884->loadBaseAttr(s);
        m_1888->loadBaseAttr(s);
    }
}

void DMSFunctionConic::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSConicBase::saveBaseAttr(s);
    m_1880->saveBaseAttr(s);
    m_1884->saveBaseAttr(s);
    m_1888->saveBaseAttr(s);
}

void DMSFunctionConic::draw(QPainter &p)
{
    if (!m_1896)
        return;
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    QBrush brush;
    QBrush black(Qt::black);
    switch (m_356->type) {
    case CONIC_DOUBLE_LINE:
        p.drawLine(m_364.point(0), m_364.point(1));
        break;
    case CONIC_INTERSECTING_LINES:
    case CONIC_PARALLEL_LINES:
        p.drawLine(m_364.point(0), m_364.point(1));
        p.drawLine(m_364.point(2), m_364.point(3));
        break;
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
    case CONIC_HYPERBOLA:
        p.drawPolyline(m_372, 0, m_372.size());
        p.drawPolyline(m_380, 0, m_380.size());
        p.drawPolyline(m_388, 0, m_388.size());
        p.drawPolyline(m_396, 0, m_396.size());
        break;
    case CONIC_PARABOLA:
        p.drawPolyline(m_364, 0, m_364.size());
        break;
    case CONIC_SINGLE_POINT:
        brush = dmsBrush();
        p.setBrush(black);
        p.drawEllipse(m_364.point(0).x() - 2, m_364.point(0).y() - 2, 4, 4);
        p.setBrush(brush);
        break;
    }
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getPixmap());
        QPen pen(dmsPen());
        pen.setColor(pen.color().dark(200));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.setBrush(dmsBrush());
        switch (m_356->type) {
        case CONIC_DOUBLE_LINE:
            painter.drawLine(m_364.point(0), m_364.point(1));
            break;
        case CONIC_INTERSECTING_LINES:
        case CONIC_PARALLEL_LINES:
            painter.drawLine(m_364.point(0), m_364.point(1));
            painter.drawLine(m_364.point(2), m_364.point(3));
            break;
        case CONIC_ELLIPSE:
        case CONIC_CIRCLE:
        case CONIC_HYPERBOLA:
            painter.drawPolyline(m_372, 0, m_372.size());
            painter.drawPolyline(m_380, 0, m_380.size());
            painter.drawPolyline(m_388, 0, m_388.size());
            painter.drawPolyline(m_396, 0, m_396.size());
            break;
        case CONIC_PARABOLA:
            painter.drawPolyline(m_364, 0, m_364.size());
            break;
        }
        painter.end();
    }
}

// blinks red and yellow
void DMSFunctionConic::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() <= 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSFunctionConic::save(QDataStream &s)
{
    s << 1;             // version
    s << m_1892;
    DMSConicBase::save(s);
    m_1880->saveBaseAttr(s);
    m_1884->saveBaseAttr(s);
    m_1888->saveBaseAttr(s);
}

void DMSFunctionConic::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    if (count & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(Qt::yellow);
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsPen(m_40);
        setDmsBlinks(0);
    }
    if (canvas())
        canvas()->update();
}

void DMSFunctionConic::drawFunctionConic()
{
    ComputePoint();
    if (canvas())
        canvas()->setAllChanged();
}

bool DMSFunctionConic::isOnFunctionConic(QPoint &pos)
{
    tag_CDMSPOINT p;
    p.x = ScreenXtoX(pos.x());
    p.y = ScreenYtoY(pos.y());
    return PointOnConic(p, *m_356) == 1;
}

void DMSFunctionConic::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSConicBase::loadBaseAttr(s);
    if (version > 0) {
        removeObjectName(m_1880->dmsName());
        removeObjectName(m_1884->dmsName());
        m_1880->loadBaseAttr(s);
        m_1884->loadBaseAttr(s);
        m_1888->loadBaseAttr(s);
    }
}

void DMSFunctionConic::setDmsRelHide(bool hide)
{
    m_1880->setDmsHide(hide);
    m_1884->setDmsHide(hide);
}

// A point of the curve on the screen, (0, 0) if there is none with this number.
tag_CDMSPOINT DMSFunctionConic::getPoint(int index)
{
    tag_CDMSPOINT p;
    switch (m_356->type) {
    case CONIC_ELLIPSE:
    case CONIC_CIRCLE:
    case CONIC_HYPERBOLA:
        if (index < 76) {
            p.x = m_664[index].x;
            p.y = m_664[index].y;
            return p;
        }
        break;
    case CONIC_PARABOLA:
        if (index < 20) {
            p.x = m_664[index].x;
            p.y = m_664[index].y;
            return p;
        }
        break;
    case CONIC_INTERSECTING_LINES:
    case CONIC_DOUBLE_LINE:
    case CONIC_PARALLEL_LINES:
        p.x = 0;
        p.y = 0;
        return p;
    }
    p.x = 0;
    p.y = 0;
    return p;
}
