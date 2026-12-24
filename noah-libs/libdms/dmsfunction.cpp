// The graph of a function: y = f(x), or a polar curve. Straight lines, parabolas and other conics are recognised (m_468).

#include "dmsnames.h"
#include "dmscolortable.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <vector>

#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsfunction.h"
#include "dmsgeometry.h"
#include "dmsgiacfunction.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstext.h"
#include "dmstracepixmap.h"
#include "dmsvariables.h"
#include "dmszline.h"

#include "dmshostinit.h"
#include <qpushbutton.h>  // not needed; with it the compiler makes the same code as the vendor's

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::black);

// Moves the graph by p.
void DMSFunction::functionMove(tag_CDMSPOINT p)
{
    QString number = PointSavePos(p.x);
    QString with = "(x-(" + number + "))";
    const char *xText = with.latin1();
    number = PointSavePos(p.y);
    QString plus = "+(" + number + ")";
    const char *yText = plus.latin1();
#ifdef __mips__
    char text[1024];
    memset(text, 0, sizeof(text));
#else       // a long expression does not fit into the vendor's 1024
    std::vector<char> room((m_428.length() + 1) * (with.length() + 1) + plus.length());
    char *text = &room[0];
#endif
    char signs[] = { '+', '-', '*', '/', '(', ')', '^' };
    const char *source = m_428.latin1();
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
        } else {
            text[n++] = source[i];
        }
    }
    for (int i = 0; yText[i]; i++)
        text[n++] = yText[i];
    text[n] = 0;
    m_428 = QString(text);
    for (int i = 0; i < 25; i++)
        m_428 = QString(m_428.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_428 = DMSGiacFunction::Simplif(m_428.latin1());
    for (int i = 0; i < 25; i++)
        m_428 = QString(m_428.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    setChangeExpress(m_428);
    setDmsNameStr(m_416);
    setDmsHideName(false);
    setModified(true);
}

void DMSFunction::ComputePoint()
{
    if (ReplaceVariables(m_432, m_416, m_424)) {
        if (m_456 == 0)
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
        else
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("ρ") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
        if (m_456 == 1)
            ReplaceVariables(m_432, m_420, m_424);
        tag_CDMSPOLYGON graph;
        if (m_456 == 0) {
            graph = FunctionCompute((char *)m_432.latin1(), m_376, m_384, m_392);
            displayAxisAndVertex();
        } else {
            graph = PolarFunctionCompute((char *)m_432.latin1());
        }
        if (graph.point) {
            QPointArray points(graph.count);
            m_368 = graph.count;
            if (m_400)
                delete[] m_400;
            for (int i = 0; i < m_368; i++) {
                double px = graph.point[i].x;
                double py = graph.point[i].y;
                int x = px > gOutside ? gOutside : px < -gOutside ? -gOutside : dmsInt(px);
                int y = py > gOutside ? gOutside : py < -gOutside ? -gOutside : dmsInt(py);
                points.setPoint(i, x, y);
            }
            m_360 = points;
            m_400 = graph.point;
        } else {
            if (m_456 == 0)
                m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                               + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
            else
                m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("ρ") + "="
                               + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
            return;
        }
    } else {
        if (m_456 == 0)
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("y") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
        else
            m_448->setText(QTextCodec::codecForName("GBK")->toUnicode("ρ") + "="
                           + QTextCodec::codecForName("GBK")->toUnicode(m_428.latin1()));
        return;
    }
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setVisible(true);
            name->setX(20);
            name->setY(10);
        }
    }
    if (dmsHideExp()) {
        if (dmsExist()) {
            setExpression(m_416);
            setFormulaPos(36, 10);
        }
    }
}

void DMSFunction::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_456;
    s >> m_372;
    s >> m_376;
    s >> m_384;
    s >> m_392;
    if (version > 0) {
        s >> m_428;
        s >> m_420;
    }
    int on;
    if (version > 1) {
        s >> on;
        m_472 = on == 1;
    }
    if (version > 3) {
        s >> on;
        m_496 = on == 1;
        s >> m_504;
        s >> m_512;
        s >> m_520;
    }
    DMSBaseAttribute::load(s);
    setExpress(m_428);
    drawfunction();
    if (dmsShown())
        show();
    setDmsHideName(false);
    if (version > 0) {
        m_452->loadBaseAttr(s);
        m_448->loadBaseAttr(s);
    }
    if (version > 1)
        setFunctionShowNaneEnable(m_472);
    if (version > 2) {
        removeObjectName(m_476->dmsName());
        removeObjectName(m_480->dmsName());
        removeObjectName(m_492->dmsName());
        m_476->loadBaseAttr(s);
        m_480->loadBaseAttr(s);
        m_492->loadBaseAttr(s);
    }
    if (version > 3) {
        if (m_496)
            m_528->loadBaseAttr(s);
    }
    delOneMeasureTextPos();
}

void DMSFunction::drawfunction()
{
    ComputePoint();
    setPoints(m_360);
    dispFunTable();
}

void DMSFunction::compute()
{
    ComputePoint();
    setPoints(m_360);
    setModified(false);
    dispFunTable();
}

// The table of values.
void DMSFunction::dispFunTable()
{
    if (!m_496)
        return;
    if (!m_528) {
        m_528 = new DMSText(canvas());
        m_528->setXY(200, 20);
        m_528->setDmsHide(true);
    }
    if (m_504 < m_512 && m_520 > 0) {
        ;
    } else if (m_504 > m_512 && m_520 < 0) {
        double x = m_504;
        m_504 = m_512;
        m_512 = x;
        m_520 = -m_520;
    } else {
        return;
    }
    int error = 0;
    QString text("函数: y = ");
    text += m_428 + "\n";
    text += QString("     x       y    ") + "\n";
    text += QString("-------------------") + "\n";
    int i = 0;
    for (double x = m_504; x < m_520 + m_512; x += m_520) {
        QString s = replace(m_416, x);
        QString function("");
        QString message("");
        ReplaceVariables(function, s, message);
        double y = FunctionValue(function.latin1(), &error);
        if (!error) {
            text += getEquStr(QString::number(i), 4);
            text += getEquStr(QString::number(x, 'G', 4), 7);
            text += getEquStr(QString::number(y, 'G', 4), 7);
            text += QString("\n");
        }
        i++;
    }
    m_528->setText(DMSBaseAttribute::tr(text.latin1()));
}

// The function with every x replaced by the number.
QString DMSFunction::replace(QString text, double x)
{
    int pos = text.find("exp");
    while (pos >= 0) {
        text = text.replace(pos, 3, "NOAH");
        pos = text.find("exp");
    }
    pos = text.find("x");
    while (pos >= 0) {
        text = text.replace(pos, 1, QString("(") + QString::number(x) + ")");
        pos = text.find("x");
    }
    pos = text.find("NOAH");
    while (pos >= 0) {
        text = text.replace(pos, 4, "exp");
        pos = text.find("NOAH");
    }
    return text;
}

// The mirror image: 0 at the y axis, 1 at the x axis, 2 at the origin.
void DMSFunction::functionSymmetry(int kind)
{
#ifdef __mips__
    char text[1024];
    memset(text, 0, sizeof(text));
#else       // a long expression does not fit into the vendor's 1024
    std::vector<char> room(m_428.length() * 4 + 8);
    char *text = &room[0];
#endif
    const char *source = m_428.latin1();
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
                    if (source[i + 1] == signs[k])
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
        text[n++] = '-';
        text[n++] = '(';
        for (int i = 0; source[i]; i++)
            text[n++] = source[i];
        text[n++] = ')';
        text[n] = 0;
    } else {
        QString with("(-x)");
        const char *p = with.latin1();
        text[n++] = '-';
        text[n++] = '(';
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
                    if (source[i + 1] == signs[k])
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
        text[n++] = ')';
        text[n] = 0;
    }
    m_428 = QString(text);
    qDebug("22222222222222m_porigialExp=%s", m_428.latin1());
    for (int i = 0; i < 25; i++)
        m_428 = QString(m_428.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_428 = DMSGiacFunction::Simplif(m_428.latin1());
    for (int i = 0; i < 25; i++)
        m_428 = QString(m_428.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    m_416 = m_428;
    qDebug("333333333333m_porigialExp=%s", m_428.latin1());
    setChangeExpress(m_428);
    setDmsNameStr(m_416);
    setDmsHideName(false);
    setModified(true);
}

void DMSFunction::setChangeExpress(QString text)
{
    QString s = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1)
            variable->RemoveFromRel(this);
    }
    setExpress(text);
    setDmsNameStr(text);
}

// m_416 is the text for the parser, m_464 its derivative (empty if there is none), m_420 the text of a polar curve.
void DMSFunction::setExpress(QString text)
{
    setSource(text);
    if (m_456 == 1)
        text = QString(text.replace(QRegExp("θ"), "x"));
    text = fillMultiplicationSymbol(text);
    QString s = text;
    std::vector<QString> names;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
            names.push_back(name);
        }
    }
    // The names of the variables are kept from Giac.
    QString base("wcuibo");
    QString temp("");
    for (int i = 0; i < (int)names.size(); i++) {
        temp = base + QString::number(i);
        text = text.replace(QRegExp(names.at(i)), temp);
    }
    QString work = text;
    for (int i = 0; i < 25; i++)
        work = QString(work.replace(QRegExp(s_dmsShowNames[i]), s_dmsNames[i]));
    m_416 = DMSGiacFunction::Simplif(work.latin1());
    if (m_416.find("im(") != -1 || m_416.find("re(") != -1)
        m_416 = work;
    if (m_456 == 1 || work.find("xiaoxu") != -1 || work.find("sign") != -1 || work.find("floor") != -1) {
        m_464 = QString("");
    } else {
        m_464 = DMSGiacFunction::Derivative((char *)m_416.latin1());
        if (m_464.find("im(") != -1 || m_464.find("re(") != -1 || m_464.find("diff(") != -1)
            m_464 = QString("");
    }
    for (int i = 0; i < 25; i++) {
        m_464 = QString(m_464.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
        m_416 = QString(m_416.replace(QRegExp(s_dmsNames[i]), s_dmsShowNames[i]));
    }
    m_416 = QString(m_416.replace(QRegExp("-x"), "-1*x"));
    m_464 = QString(m_464.replace(QRegExp("-x"), "-1*x"));
    if (m_456 == 1) {
        m_420 = m_416;
    } else {
        work = m_416;
        for (int i = 0; i < (int)variablelist.count(); i++)
            work = work.replace(QRegExp(variablelist.at(i)->variableName()), "noahnoahnoah");
        m_468 = DMSGiacFunction::TestFunctionStruct((char *)work.latin1());
    }
    for (int i = names.size() - 1; i >= 0; i--) {
        temp = base + QString::number(i);
        m_416 = m_416.replace(QRegExp(temp), names.at(i));
    }
}

Tag_CDMSLine DMSFunction::getFunctionLine()
{
    QString text, error;
    Tag_CDMSLine line HOST_ZERO;    // vendor: only a, b and c are set, and only for a line
    char *coef[2] = { 0 };
    double v[2];
    int bad;
    if (m_468 == 1) {
        if (ReplaceVariables(text, m_416, error)) {
            DMSGiacFunction::getFunctionLineCoeff((char *)text.latin1(), coef, 1);
            for (int i = 0; i < 2; i++) {
                v[i] = VariableFunctionValue(coef[i], 0, &bad);
                free(coef[i]);
            }
            line.a = v[0];
            line.c = v[1];
            line.b = -1;
        }
    }
    return line;
}

// The vertex, focus and axis of a parabola.
void DMSFunction::displayAxisAndVertex()
{
    if (m_468 == 2) {
        tag_CDMSCONIC c = getFunctionConic();
        if (c.type == CONIC_PARABOLA) {
            if (!m_476->dmsExist()) {
                m_476->setExist(true);
                m_480->setExist(true);
                ((DMSBaseAttribute &)*m_492).setExist(true);
            }
            tag_CDMSPOINT focus;
            Tag_CDMSLine line;
            tag_CDMSPOINT vertex;
            int form;
            GetParabolaParametersEquation(c, &focus, &line, &vertex, &form);
            line = Perpendicular(vertex, line);
            m_476->setXY(XtoScreenX(vertex.x), YtoScreenY(vertex.y), true);
            m_480->setXY(XtoScreenX(focus.x), YtoScreenY(focus.y), true);
            if (m_492->dmsShown()) {
                printf("---\n");
                m_492->setStartPoint(XtoScreenX(line.x1), YtoScreenY(line.y1));
                m_492->setEndPoint(XtoScreenX(line.x2), YtoScreenY(line.y2));
            }
            return;
        }
    }
    if (m_476->dmsExist()) {
        m_476->setExist(false);
        m_480->setExist(false);
        ((DMSBaseAttribute &)*m_492).setExist(false);
    }
}

tag_CDMSCONIC DMSFunction::getFunctionConic()
{
    QString text, error;
    tag_CDMSCONIC c HOST_ZERO;      // vendor: not set if there is no conic, or for a wrong expression
    char *coef[6] = { 0 };
    double v[6];
    int bad;
    if (m_468 == 2 || m_468 == -1) {
        if (ReplaceVariables(text, m_416, error)) {
            if (m_468 == 2) {
                DMSGiacFunction::getFunctionLineCoeff((char *)text.latin1(), coef, 2);
                for (int i = 0; i < 3; i++) {
                    v[i] = VariableFunctionValue(coef[i], 0, &bad);
                    free(coef[i]);
                }
                c.a[0] = v[0];
                c.a[2] = v[2];
                c.a[4] = v[1] * 0.5;
                c.a[5] = -0.5;
                c.a[1] = 0;
                c.a[3] = 0;
            } else {
                DMSGiacFunction::getFunctionConicCoeff((char *)text.latin1(), coef);
                for (int i = 0; i < 6; i++) {
                    v[i] = VariableFunctionValue(coef[i], 0, &bad);
                    free(coef[i]);
                }
                c.a[0] = v[0];
                c.a[1] = v[3];
                c.a[2] = v[5];
                c.a[3] = v[1] * 0.5;
                c.a[4] = v[2] * 0.5;
                c.a[5] = v[4] * 0.5;
            }
        }
        DMSClassifyConic(&c);
    } else {
        c.type = CONIC_EMPTY;
    }
    return c;
}

QString DMSFunction::GetNoParaExpress()
{
    QString text;
    QString in = m_416;
    QString error;
    if (ReplaceVariables(text, in, error))
        return text;
    return "";
}

QString DMSFunction::GetNoParaDeriveExpress()
{
    QString text;
    QString in = m_464;
    QString error;
    if (ReplaceVariables(text, in, error))
        return text;
    return "";
}

DMSFunction::~DMSFunction()
{
    if (m_400) {
        delete[] m_400;
        m_400 = 0;
    }
    if (m_448)
        delete m_448;
    if (m_452)
        delete m_452;
    if (m_476) {
        delete m_476;
        m_476 = 0;
    }
    if (m_480) {
        delete m_480;
        m_480 = 0;
    }
    if (m_492) {
        delete m_492;
        m_492 = 0;
    }
    if (m_484) {
        delete m_484;
        m_484 = 0;
    }
    if (m_488) {
        delete m_488;
        m_488 = 0;
    }
    if (m_528) {
        delete m_528;
        m_528 = 0;
    }
}

DMSFunction::DMSFunction(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_372 = 100;
    m_468 = 0;
    m_400 = 0;
    m_456 = 0;
    m_376 = 0;
    m_384 = 0;
    m_392 = 0;
    m_452 = new DMSPoint(canvas);
    m_452->setXY(120, 120, true);
    m_452->AddToList(this);
    m_452->setDmsHide(false);
    m_432 = "";
    m_448 = new DMSText(canvas);
    allotmeasureTextPos();
    m_448->m_389 = true;
    m_448->setX(m_dmeasureTextx);
    m_448->setY(m_dmeasureTexty);
    m_448->setDmsHide(true);
    m_448->setText("");
    m_424 = "";
    m_472 = true;
    m_476 = new DMSPoint(canvas);
    m_476->setDmsNameStr(allotName(NamePoint));
    m_480 = new DMSPoint(canvas);
    m_480->setDmsNameStr(allotName(NamePoint));
    m_480->m_412 = 0;
    m_492 = new DMSZLine(canvas);
    m_492->setDmsNameStr(allotName((NameType)1));
    m_476->m_412 = 0;
    m_484 = new DMSPoint(canvas);
    m_488 = new DMSPoint(canvas);
    m_484->setXY(0, 0, true);
    m_488->setXY(0, 0, true);
    m_492->setLinePoints(m_484, m_488);
    m_492->setDms80(0);
    m_476->show();
    m_476->setExist(false);
    m_480->setDmsHideNameAndEnable(false);
    m_476->setDmsHideNameAndEnable(false);
    m_480->setExist(false);
    m_492->setDmsColor(Qt::blue);
    ((DMSBaseAttribute &)*m_492).setExist(false);
    m_492->setDmsHideAndEnable(false);
    m_476->setDmsHideAndEnable(false);
    m_480->setDmsHideAndEnable(false);
    m_476->setDmsHide(false);
    m_492->setDmsHide(false);
    m_480->setDmsHide(false);
    m_496 = false;
    m_504 = 0;
    m_512 = 0;
    m_520 = 0;
    m_528 = 0;
}

// Vendor: takes three names out of the list of the names in use, as load() does.
void DMSFunction::saveBaseAttr(QDataStream &s)
{
    s << 2;             // version
    s << m_428;
    s << m_420;
    DMSBaseAttribute::saveBaseAttr(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
    removeObjectName(m_476->dmsName());
    removeObjectName(m_480->dmsName());
    removeObjectName(m_492->dmsName());
    m_476->saveBaseAttr(s);
    m_480->saveBaseAttr(s);
    m_492->saveBaseAttr(s);
}

// The text cut or filled with spaces to the length.
QString DMSFunction::getEquStr(QString text, int length)
{
    QString s = text;
    int count = s.length();
    if (count >= length) {
        s = s.left(length);
    } else {
        for (int i = count; i < length; i++)
            s += QString(" ");
    }
    return s;
}

unsigned int DMSFunction::getMinDistancePoint(QPoint pos)
{
#ifndef __mips__
    if (m_360.isEmpty())        // the vendor reads through a null pointer
        return 0;
#endif
    int count = m_360.size();
    unsigned int index = 0;
    int min = abs(m_360[0].x() - pos.x()) + abs(m_360[0].y() - pos.y());
    for (int i = 1; i < count; i++) {
        int d = abs(m_360[i].x() - pos.x()) + abs(m_360[i].y() - pos.y());
        if (d < min) {
            min = d;
            index = i;
        }
    }
    return index;
}

bool DMSFunction::isOnFuction(QPoint pos)
{
#ifndef __mips__
    if (m_360.isEmpty())        // the vendor reads through a null pointer
        return false;
#endif
    int count = m_360.size();
    int min = abs(m_360[0].x() - pos.x()) + abs(m_360[0].y() - pos.y());
    for (int i = 1; i < count; i++) {
        int d = abs(m_360[i].x() - pos.x()) + abs(m_360[i].y() - pos.y());
        if (d < min)
            min = d;
    }
    return min < 5;
}

// m_376: 1 the graph begins with a point, 2 ends with one, 3 both. A piece is left out by the y of its first and the x
// of its second end only (vendor).
void DMSFunction::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
#ifndef __mips__
    if (m_360.isEmpty())        // the vendor reads through a null pointer if m_376 is not 0
        return;
#endif
    switch (m_376) {
    case 1:
        p.drawEllipse(m_360.point(0).x() - 2, m_360.point(0).y() - 2, 4, 4);
        break;
    case 2:
        p.drawEllipse(m_360.point(m_368 - 2).x() - 2, m_360.point(m_368 - 2).y() - 2, 4, 4);
        break;
    case 3:
        p.drawEllipse(m_360.point(0).x() - 2, m_360.point(0).y() - 2, 4, 4);
        p.drawEllipse(m_360.point(m_368 - 2).x() - 2, m_360.point(m_368 - 2).y() - 2, 4, 4);
        break;
    }
    for (int i = 1; i < m_368; i++) {
        if (m_360.point(i - 1).y() >= -10 && m_360.point(i - 1).y() <= gDrawHeight + 10 && m_360.point(i).x() >= -10
            && m_360.point(i).x() <= gDrawWidth + 10)
            p.drawLine(m_360.point(i - 1), m_360.point(i));
    }
    if (dmsNameShown() && dmsNameItem())
        dmsNameItem()->setVisible(true);
    if (dmsTrace() && m_pTracePixmap) {
        static signed char color = 0;
        QPainter painter;
        painter.begin(m_pTracePixmap->getPixmap());
        QPen pen(dmsPen());
        pen.setColor(s_dmsColors[color]);
        painter.setPen(pen);
        painter.setBrush(dmsBrush());
        for (int i = 1; i < m_368; i++) {
            if (m_360.point(i - 1).y() >= -10 && m_360.point(i - 1).y() <= gDrawHeight + 10 && m_360.point(i).x() >= -10
                && m_360.point(i).x() <= gDrawWidth + 10)
                painter.drawLine(m_360.point(i - 1), m_360.point(i));
        }
        color++;
        if (color > 8)
            color = 0;
        painter.end();
    }
}

// Vendor: keeps the pen only if it blinks already.
void DMSFunction::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() != 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSFunction::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    if (count & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(Qt::blue);
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsPen(m_40);
    }
    if (canvas())
        canvas()->update();
}

void DMSFunction::setFunctionShowNaneEnable(bool on)
{
    m_472 = on;
    if (on)
        m_448->show();
    else
        m_448->hide();
}

void DMSFunction::save(QDataStream &s)
{
    s << 4;             // version
    s << m_456;
    s << m_372;
    s << m_376;
    s << m_384;
    s << m_392;
    s << m_428;
    s << m_420;
    s << (int)m_472;
    s << (int)m_496;
    s << m_504;
    s << m_512;
    s << m_520;
    DMSBaseAttribute::save(s);
    m_452->saveBaseAttr(s);
    m_448->saveBaseAttr(s);
    m_476->saveBaseAttr(s);
    m_480->saveBaseAttr(s);
    m_492->saveBaseAttr(s);
    if (m_496)
        m_528->saveBaseAttr(s);
}

void DMSFunction::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_428;
        s >> m_420;
    }
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_452->loadBaseAttr(s);
        m_448->loadBaseAttr(s);
    }
    if (version > 1) {
        m_476->loadBaseAttr(s);
        m_480->loadBaseAttr(s);
        m_492->loadBaseAttr(s);
    }
}

QString DMSFunction::GetExpress()
{
    return m_428;
}

int DMSFunction::getFunctionStruct()
{
    if (m_468 == -1)
        return 2;
    return m_468;
}

int DMSFunction::rtti() const
{
    return 0xc50;
}

void DMSFunction::updateItem()
{
}

void DMSFunction::setDmsRelHide(bool on)
{
    if (m_448)
        m_448->setDmsHide(on);
}
