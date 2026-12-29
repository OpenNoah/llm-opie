// Keeps the image of an object at its place when the object, the center or the axis moves.

#include "dmsnames.h"
#include "dmscolortable.h"
#include <iostream>     // vendor: not used

#include <math.h>

#include "dmsglobals.h"
#include "dmsline.h"
#include "dmslink.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstranslate.h"
#include "dmsvariables.h"

DMSLink::DMSLink(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas), m_364(true)
{
    m_392 = 0;
    m_396 = 0;
    m_400 = 0;
    m_412 = "";
    m_416 = "";
    m_420 = "";
    m_424 = "";
    m_404 = "";
    m_408 = "";
}

DMSLink::~DMSLink()
{
}

// kind: thousands the object (10 a point), hundreds and tens the center or axis (10 a point), units 1 rotate, 2 scale, 3 move,
// 4 mirror at a line, others mirror at a point.
void DMSLink::Relate(DMSBaseAttribute *object, DMSBaseAttribute *center, DMSBaseAttribute *image, int kind, QString x, QString y)
{
    if (!object || (!center && !image) || (!center && kind % 10 != 3) || !image)
        return;
    int what = kind % 10;
    int with = kind % 1000;
    int type = (kind - with) / 1000;
    with = (with - what) / 10;
    m_392 = object;
    m_396 = center;
    m_400 = image;
    if (type == 10)
        ((DMSPoint *)m_392)->AddToList(this);
    else
        m_392->AddToRel(this);
    if (m_396) {
        if (with == 10)
            ((DMSPoint *)m_396)->AddToList(this);
        else
            m_396->AddToRel(this);
    }
    if (m_400 != m_392 && m_400) {
        if (type == 10)
            ((DMSPoint *)m_400)->AddToList(this);
        else
            m_400->AddToRel(this);
    }
    m_368 = kind;
    if (what == 1 || what == 2) {
        setAngle(x);
    } else {
        setExpx(x);
        setExpy(y);
    }
    setModified(true);
}

// which: 0 the angle, 1 the distance in y
void DMSLink::ResetExp(QString expression, int which)
{
    if (which == 0) {
        QString text = m_404;
        for (int i = 0; i < (int)variablelist.count(); i++) {
            DMSVariables *variable = variablelist.at(i);
            QString name = variable->variableName();
            if (text.find(name) != -1)
                variable->RemoveFromRel(this);
        }
        setAngle(expression);
    } else {
        QString text = m_408;
        for (int i = 0; i < (int)variablelist.count(); i++) {
            DMSVariables *variable = variablelist.at(i);
            QString name = variable->variableName();
            if (text.find(name) != -1)
                variable->RemoveFromRel(this);
        }
        setExpy(expression);
    }
    setModified(true);
}

void DMSLink::ComputePoint()
{
    if (!m_392 || !m_400 || (m_368 % 10 != 3 && !m_396))
        return;
    if (!m_400->dmsExist()) {
        m_400->setModified(false);
        return;
    }
    m_400->getThisPointer()->setVisible(m_400->dmsShown());
    if (!m_400->getThisPointer()->visible())
        m_400->setDmsHideName(false);
    else
        m_400->setDmsHideName(m_400->dmsNameShown());
    int kind = m_368 - m_368 / 10 * 10;
    if (kind == 1 || kind == 2) {
        int bad;
        if (ReplaceVariables(m_420, m_404, m_412)) {
            m_376 = FunctionValue(m_420.latin1(), &bad);
            if (bad == 1) {
                m_400->getThisPointer()->setVisible(false);
                m_400->getThisPointer()->setVisible(false);
                m_376 = 0;
                return;
            }
        } else {
            m_400->getThisPointer()->setVisible(false);
            m_400->getThisPointer()->setVisible(false);
            m_376 = 0;
            return;
        }
    } else if (kind == 3) {
        int bad, bad2;
        int ok = ReplaceVariables(m_420, m_404, m_412) ? ReplaceVariables(m_424, m_408, m_416) : 0;
        if (ok) {
            m_376 = FunctionValue(m_420.latin1(), &bad) * DmsZoom;
            m_384 = FunctionValue(m_424.latin1(), &bad2) * DmsZoom;
            if (bad == 1 || bad2 == 1) {
                m_376 = 0;
                m_384 = 0;
                m_400->getThisPointer()->setVisible(false);
                m_400->getThisPointer()->setVisible(false);
                return;
            }
        }
    } else {
        m_376 = 0;
        m_384 = 0;
        if (kind == 4) {
            DMSLine *line = (DMSLine *)m_396;
            if (!line->m_368 || !line->m_372
                || (line->m_368->m_368 == line->m_372->m_368 && line->m_368->m_376 == line->m_372->m_376)) {
                m_400->setExist(false);
                return;
            }
        }
    }
    if (fabs(m_376) > 999999)
        m_376 = 1;
    if (m_368 % 10 == 3 && fabs(m_384) > 999999)
        m_384 = 10;
    DMSTranslate::TranslateItem(m_392, m_396, m_400, m_368, m_376, -m_384);
}

void DMSLink::setAngle(QString expression)
{
    m_404 = QString(expression);
    QString text = m_404;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (text.find(name) != -1)
            variable->AddToRel(this);
    }
}

void DMSLink::setExpx(QString expression)
{
    m_404 = QString(expression);
}

void DMSLink::setExpy(QString expression)
{
    m_408 = QString(expression);
    QString x = m_404;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (x.find(name) != -1)
            variable->AddToRel(this);
    }
    QString y = expression;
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

void DMSLink::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_404;
        s >> m_408;
        s >> m_420;
        s >> m_424;
        s >> m_368;
        s >> m_376;
        s >> m_384;
        int object, center, image;
        s >> object;
        m_392 = m_pDMSObjectList->find(object);
        if (!m_392) {
            bLoadSuccess = false;
            qWarning("--DMSLink::load first error!!!!, id=%d", object);
            return;
        }
        if (m_368 % 10 != 3) {
            s >> center;
            m_396 = m_pDMSObjectList->find(center);
            if (!m_396) {
                bLoadSuccess = false;
                qWarning("--DMSLink::load second error!!!!, id=%d", center);
                return;
            }
        }
        s >> image;
        m_400 = m_pDMSObjectList->find(image);
        if (!m_400) {
            bLoadSuccess = false;
            qWarning("--DMSLink::load third error!!!!, id=%d", image);
            return;
        }
    }
    DMSBaseAttribute::loadNoPic(s);
    Relate(m_392, m_396, m_400, m_368, m_404, m_408);
}

bool DMSLink::getModified()
{
    if (!m_392 || !m_400)
        return false;
    int kind = m_368 % 10;
    if (kind != 3 && !m_396)
        return false;
    if (kind == 4) {
        DMSLine *line = (DMSLine *)m_396;
        if (!line->m_368 || !line->m_372
            || (line->m_368->m_368 == line->m_372->m_368 && line->m_368->m_376 == line->m_372->m_376)) {
            m_400->setExist(false);
            return true;
        }
    }
    m_400->setExist(m_392->dmsExist() && (kind == 3 || m_396->dmsExist()));
    return m_44;
}

void DMSLink::save(QDataStream &s)
{
    s << 1;             // version
    s << m_404;
    s << m_408;
    s << m_420;
    s << m_424;
    s << m_368;
    s << m_376;
    s << m_384;
    s << m_392->m_76;
    if (m_368 % 10 != 3)
        s << m_396->m_76;
    s << m_400->m_76;
    DMSBaseAttribute::saveNoPic(s);
}

void DMSLink::setModified(bool on)
{
    DMSBaseAttribute::setModified(on);
}

void DMSLink::loadBaseAttr(QDataStream &s)
{
    load(s);
}

void DMSLink::saveBaseAttr(QDataStream &s)
{
    save(s);
}

void DMSLink::compute()
{
    if (m_364)
        ComputePoint();
    setModified(false);
}
