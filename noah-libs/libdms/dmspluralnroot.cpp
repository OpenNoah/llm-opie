// The n-th roots of the complex number that a point stands for: a vector from the origin to each root.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used

#include <stdlib.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspluralnroot.h"
#include "dmspoint.h"
#include "dmsunmovepoint.h"
#include "dmsvector.h"

#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::black);

void DMSPluralNRoot::ComputePoint()
{
    if (!m_432 || m_424 <= 0)
        return;
    if (!m_432->dmsExist()) {
        for (int i = 0; i < m_424; i++) {
            m_360.at(i)->setExist(false);
            ((DMSBaseAttribute &)*m_392.at(i)).setExist(false);
        }
        return;
    }
    for (int i = 0; i < m_424; i++) {
        if (!m_360.at(i)->dmsExist())
            m_360.at(i)->setExist(true);
        if (!m_392.at(i)->dmsExist())
            ((DMSBaseAttribute &)*m_392.at(i)).setExist(true);
    }
    tag_CDMSPOINT p;
    p.x = ScreenXtoX(m_432->m_368);
    p.y = ScreenYtoY(m_432->m_376);
    tag_CDMSPOINT *roots = Evolution(p, m_424);
    for (int i = 0; i < m_424; i++) {
        bool hidden = m_392.at(i)->dmsNameShown();
        m_360.at(i)->setXY(XtoScreenX(roots[i].x), YtoScreenY(roots[i].y), true);
        if (roots[i].y > 0)
            m_392.at(i)->setDmsNameStr(PointSavePos(roots[i].x) + "+" + PointSavePos(roots[i].y) + "i");
        else
            m_392.at(i)->setDmsNameStr(PointSavePos(roots[i].x) + "-" + PointSavePos(-roots[i].y) + "i");
        m_392.at(i)->setDmsHideName(hidden);
    }
    free(roots);
}

void DMSPluralNRoot::drawPluralNRoot()
{
    if (!m_432 || m_424 <= 0)
        return;
    m_428 = new DMSPoint(canvas());
    m_428->setXY(DmsSysX, DmsSysY, true);
    m_428->setDmsHide(false);
    if (!m_432->dmsExist()) {
        for (int i = 0; i < m_424; i++) {
            DMSUnMovePoint *point = new DMSUnMovePoint(canvas());
            point->setDmsHide(true);
            point->setDmsNameStr(allotName(NamePoint));
            point->setExist(false);
            m_360.append(point);
            DMSVector *vector = new DMSVector(canvas());
            vector->setStartPoint(m_428);
            vector->setEndPoint(point);
            vector->setDmsColor(s_colorPluralNRoot);
            vector->m_496 = 1;
            vector->setDms80(0);
            vector->setDmsPen(QPen(Qt::red, 1, Qt::SolidLine));
            vector->setDmsHide(true);
            vector->setDmsHideName(false);
            ((DMSBaseAttribute &)*vector).setExist(false);
            m_392.append(vector);
        }
        return;
    }
    tag_CDMSPOINT p;
    p.x = ScreenXtoX(m_432->m_368);
    p.y = ScreenYtoY(m_432->m_376);
    tag_CDMSPOINT *roots = Evolution(p, m_424);
    for (int i = 0; i < m_424; i++) {
        DMSUnMovePoint *point = new DMSUnMovePoint(canvas());
        point->setXY(XtoScreenX(roots[i].x), YtoScreenY(roots[i].y), true);
        point->setDmsHide(true);
        point->setDmsNameStr(allotName(NamePoint));
        m_360.append(point);
        DMSVector *vector = new DMSVector(canvas());
        vector->setStartPoint(m_428);
        vector->setEndPoint(point);
        vector->setDmsColor(s_colorPluralNRoot);
        vector->m_496 = 1;
        vector->setDms80(0);
        if (roots[i].y > 0)
            vector->setDmsNameStr(PointSavePos(roots[i].x) + "+" + PointSavePos(roots[i].y) + "i");
        else
            vector->setDmsNameStr(PointSavePos(roots[i].x) + "-" + PointSavePos(-roots[i].y) + "i");
        vector->setDmsPen(QPen(Qt::red, 1, Qt::SolidLine));
        vector->setDmsHide(true);
        vector->setDmsHideName(false);
        m_392.append(vector);
    }
    free(roots);
}

DMSPluralNRoot::~DMSPluralNRoot()
{
    hide();
    m_392.clear();
    m_360.clear();
    if (m_428) {
        delete m_428;
        m_428 = 0;
    }
}

DMSPluralNRoot::DMSPluralNRoot(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_392.setAutoDelete(true);
    m_428 = 0;
    m_432 = 0;
    m_360.setAutoDelete(true);
    m_424 = 0;
    setDmsColor(s_colorPluralNRoot);
}

void DMSPluralNRoot::setDmsColor(QColor color)
{
    for (int i = 0; i < m_424; i++) {
        m_360.at(i)->setDmsColor(color);
        m_392.at(i)->setDmsColor(color);
    }
    DMSBaseAttribute::setDmsColor(color);
}

void DMSPluralNRoot::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_428->loadBaseAttr(s);
        int count;
        s >> count;
        for (int i = 0; i < count; i++) {
            m_360.at(i)->loadBaseAttr(s);
            m_392.at(i)->loadBaseAttr(s);
        }
    }
}

void DMSPluralNRoot::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> m_424;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSPluralNRoot Point!!!");
            return;
        }
        produceNRoot((DMSPoint *)item, m_424);
    }
    DMSBaseAttribute::load(s);
    drawPluralNRoot();
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_428) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_428->loadBaseAttr(s);
        int count;
        s >> count;
        for (int i = 0; i < count; i++) {
            if (!m_360.at(i) || !m_392.at(i)) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_360.at(i)->loadBaseAttr(s);
            m_392.at(i)->loadBaseAttr(s);
        }
    }
}

void DMSPluralNRoot::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
    m_428->saveBaseAttr(s);
    int count = m_392.count();
    s << count;
    for (int i = 0; i < count; i++) {
        m_360.at(i)->saveBaseAttr(s);
        m_392.at(i)->saveBaseAttr(s);
    }
}

void DMSPluralNRoot::save(QDataStream &s)
{
    s << 1;             // version
    s << m_424;
    s << m_432->m_76;
    DMSBaseAttribute::save(s);
    m_428->saveBaseAttr(s);
    int count = m_392.count();
    s << count;
    for (int i = 0; i < count; i++) {
        m_360.at(i)->saveBaseAttr(s);
        m_392.at(i)->saveBaseAttr(s);
    }
}

void DMSPluralNRoot::setDmsRelHide(bool hide)
{
    m_428->setDmsHide(hide);
    int count = m_392.count();
    for (int i = 0; i < count; i++) {
        m_360.at(i)->setDmsHide(hide);
        m_392.at(i)->setDmsHide(hide);
    }
}

void DMSPluralNRoot::produceNRoot(DMSPoint *point, int n)
{
    m_432 = point;
    point->AddToList(this);
    m_424 = n;
}
