// A point whose coordinates are two expressions, with a text for each of them.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include <qpainter.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsparameterpoint.h"
#include "dmstext.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

void DMSParameterPoint::ComputePoint()
{
#ifdef __mips__
    int xBad, yBad;     // vendor: not set where ReplaceVariables fails
#else
    int xBad = 1, yBad = 1;     // the point does not exist then
#endif
    if (m_532 && m_533) {
        m_368 = m_488.toDouble();
        m_376 = m_496.toDouble();
        m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]=" + PointSavePos(m_368));
        m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]=" + PointSavePos(m_376));
        // vendor: values below -5000 become 5000, too
#ifdef NOAH_HOST_PORT
        m_368 = QMAX(-5000, QMIN(5000, m_368));
        m_376 = QMAX(-5000, QMIN(5000, m_376));
#else
        if (m_368 > 5000 || m_368 < -5000)
            m_368 = 5000;
        if (m_376 > 5000 || m_376 < -5000)
            m_376 = 5000;
#endif
    } else {
        if (ReplaceVariables(m_512, m_488, m_492)) {
            m_368 = FunctionValue(m_512.latin1(), &xBad);
            if (xBad == 0) {
                m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]="
                                + QTextCodec::codecForName("GBK")->toUnicode(m_504.latin1()) + "=" + PointSavePos(m_368));
                setExist(true);
                if (fabs(m_368) < 0.0001) {
                    m_368 = 0;
                } else if (m_368 > 5000) {
                    m_368 = 1000;
                    setExist(false);
                } else if (m_368 < -5000) {
                    m_368 = -1000;
                    setExist(false);
                    qDebug("x too small\n");
                }
            } else if (xBad == 1) {
                if (m_368 < 0) {
                    m_368 = -1000;
                    m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]=" + tr("未定义"));
                } else {
                    m_368 = 1000;
                    m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]=" + tr("未定义"));
                }
            } else if (xBad == 2) {
                m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]=" + tr("未定义"));
            }
        } else {
            m_524->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[x]=" + tr("未定义"));
        }
        if (ReplaceVariables(m_516, m_496, m_500)) {
            m_376 = FunctionValue(m_516.latin1(), &yBad);
            if (yBad == 0) {
                m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]="
                                + QTextCodec::codecForName("GBK")->toUnicode(m_508.latin1()) + "=" + PointSavePos(m_376));
                setExist(true);
                if (fabs(m_376) < 0.0001) {
                    m_376 = 0;
                } else if (m_376 > 5000) {
                    m_376 = 1000;
                    setExist(false);
                } else if (m_376 < -5000) {
                    m_376 = -1000;
                    setExist(false);
                    qDebug("y too small\n");
                }
            } else if (yBad == 1) {
                if (m_376 < 0) {
                    m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]=" + tr("未定义"));
                } else {
                    m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]=" + tr("未定义"));
                }
            } else if (yBad == 2) {
                m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]=" + tr("未定义"));
            }
        } else {
            m_528->setText(QTextCodec::codecForName("GBK")->toUnicode(dmsName().latin1()) + "[y]=" + tr("未定义"));
        }
        if (xBad || yBad) {
            m_376 = m_368 = 0;
            setExist(false);
            return;
        }
    }
    setXY(XtoScreenX(m_368), YtoScreenY(m_376), true);
    DMSPoint::ComputePoint();
}

void DMSParameterPoint::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_504;
        s >> m_508;
    }
    if (version >= 2) {
        int value = 0;
        s >> value;
        m_532 = value == 1;
        s >> value;
        m_533 = value == 1;
    }
    if (version > 0 && version < 3)
        DMSBaseAttribute::load(s);
    else if (version >= 3)
        DMSPoint::load(s);
    setParameterX(m_504);
    setParameterY(m_508);
    ComputePoint();
    m_424 = m_368;
    m_432 = m_376;
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_524 || !m_528) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_524->loadBaseAttr(s);
        m_528->loadBaseAttr(s);
    }
}

DMSParameterPoint::DMSParameterPoint(QCanvas *canvas)
    : DMSPoint(canvas)
{
    m_512 = "";
    m_516 = "";
    m_488 = "";
    m_496 = "";
    m_492 = "";
    m_500 = "";
    m_532 = false;
    m_533 = false;
    m_524 = new DMSText(canvas);
    m_528 = new DMSText(canvas);
    m_524->setDmsHide(true);
    m_528->setDmsHide(true);
    m_524->setText("");
    m_528->setText("");
    m_520 = true;
    m_521 = true;
    m_444 = 0;
}

DMSParameterPoint::~DMSParameterPoint()
{
    if (m_524)
        delete m_524;
    if (m_528)
        delete m_528;
}

void DMSParameterPoint::setChangeExpressX(QString text)
{
    setParameterX(text);
}

void DMSParameterPoint::setChangeExpressY(QString text)
{
    QString s = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (s.find(name) != -1)
            variable->RemoveFromRel(this);
    }
    setParameterY(text);
}

void DMSParameterPoint::setParameterX(QString text)
{
    m_504 = QString(text);
    m_488 = QString(text);
    if (!m_532)
        m_488 = m_488.replace(QRegExp("-"), "-1*");
}

void DMSParameterPoint::setParameterY(QString text)
{
    m_508 = QString(text);
    m_496 = QString(text);
    if (!m_533)
        m_496 = m_496.replace(QRegExp("-"), "-1*");
    QString x = m_488;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (x.find(name) != -1)
            variable->AddToRel(this);
    }
    QString y = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (y.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
    setModified(true);
}

void DMSParameterPoint::draw(QPainter &p)
{
    if (m_448) {
        p.setPen(Qt::red);
        p.setBrush(Qt::red);
        p.drawEllipse(dmsPix(m_368 - 2.5 + 0.5), dmsPix(m_376 - 2.5 + 0.5), 5, 5);
    } else {
        DMSPoint::draw(p);
    }
}

void DMSParameterPoint::save(QDataStream &s)
{
    s << 3;             // version
    s << m_504;
    s << m_508;
    s << (int)m_532;
    s << (int)m_533;
    DMSPoint::save(s);
    m_524->saveBaseAttr(s);
    m_528->saveBaseAttr(s);
}

void DMSParameterPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::saveBaseAttr(s);
    m_524->saveBaseAttr(s);
    m_528->saveBaseAttr(s);
}

void DMSParameterPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::loadBaseAttr(s);
    ComputePoint();
    if (version > 0) {
        m_524->loadBaseAttr(s);
        m_528->loadBaseAttr(s);
    }
}

int DMSParameterPoint::rtti() const
{
    return 0x303;
}

bool DMSParameterPoint::getExpShow()
{
    return !m_520 || !m_521;
}

void DMSParameterPoint::setExpShow(bool on)
{
    m_520 = !on;
    m_521 = !on;
    m_528->setDmsHide(m_520);
    m_524->setDmsHide(m_521);
}

void DMSParameterPoint::setDmsRelHide(bool)
{
}
