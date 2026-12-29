// A button in the drawing that shows and hides objects or moves points.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <vector>

#include <qpushbutton.h>
#include <qtimer.h>

#include "dmathview.h"
#include "dmsctrlbutton.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmsonpoint.h"
#include "dmspanelpushbutton.h"
#include "dmspoint.h"

#include "dmshostinit.h"

QTimer *DMSCtrlButton::m_pTimer = 0;
QList<DMSCtrlButton> DMSCtrlButton::m_ItemIdList;

DMSCtrlButton::~DMSCtrlButton()
{
    if (m_364) {
        delete m_364;
        m_364 = 0;
    }
    m_dmeasureTexty -= 10;
    delOneMeasureTextPos();
    m_ItemIdList.remove(this);
    if (m_ItemIdList.count() == 0 && m_pTimer) {
        delete m_pTimer;
        m_pTimer = 0;
    }
}

void DMSCtrlButton::load(QDataStream &s)
{
    int version = 1;
    s >> version;
    if (version > 0) {
        int x = 0;
        int y = 0;
        s >> x;
        s >> y;
        m_364->move(x, y);
        m_364->show();
        int value;
        s >> value;
        m_360 = value == 1;
        s >> value;
        setCtrlType(value);
        s >> m_400;
        s >> m_404;
        int n;
        s >> n;
        for (int i = 0; i < n; i++) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSCtrlButton Point!!!");
                return;
            }
            addRelateItem(item);
        }
    }
#ifndef __mips__
    // The vendor's code ends with an exception for a speed that is not in the list, and uses address 0
    // for a movement without its two points.
    if (m_404 < 0 || m_404 >= (int)m_408.size())
        m_404 = 1;
    if (m_356 == 3 && m_368.count() < 2)
        m_360 = false;
#endif
    if (version > 1) {
        QString text;
        s >> text;
        m_364->setButtonText(text);
    }
    DMSBaseAttribute::loadNoPic(s);
    updateButton();
}

void DMSCtrlButton::Relate(DMSBaseAttribute *item)
{
    addRelateItem(item);
    if (m_356 == 1)
        m_360 = item->m_164;
    updateButton();
}

void DMSCtrlButton::onClick()
{
    if (m_356 == 1)
        changeState();
    else if (m_356 == 2)
        cartoonOnClick();
    if (m_356 == 3)
        moveOnClick();
    updateButton();
    canvas()->update();
}

void DMSCtrlButton::cartoon()
{
    int n = m_ItemIdList.count();
    if (n <= 0)
        return;
    for (int i = 0; i < n; i++) {
        DMSCtrlButton *button = m_ItemIdList.at(i);
        if (button->ctrlType() == 2 || button->ctrlType() == 3)
            button->dispMoving();
    }
    canvas()->update();
}

// One step of the movement
void DMSCtrlButton::dispMoving()
{
    if (!m_360)
        return;
    if (m_356 == 2) {
        for (int i = 0; (uint)i < m_368.count(); i++)
            m_368.at(i)->drawMoveCartoon();
    } else if (m_356 == 3) {
        DMSONPoint *on = (DMSONPoint *)m_368.at(0);
        DMSPoint *point = (DMSPoint *)on;
        DMSPoint *target = (DMSPoint *)m_368.at(1);
        if (on->getRTTI() == 0x301) {
            double dx = point->m_368 - target->m_368;
            double dy = point->m_376 - target->m_376;
            if (sqrt(dx * dx + dy * dy) < m_408.at(m_404)) {
                point->setXY(target->m_368, target->m_376, true);
                m_360 = false;
                updateButton();
                canvas()->update();
                return;
            }
            double x = point->m_368;
            double y;
            if (fabs(point->m_368 - target->m_368) > 2) {
                double angle = atan2(ScreenYtoY(target->m_376) - ScreenYtoY(point->m_376), ScreenXtoX(target->m_368) - ScreenXtoX(point->m_368));
                if (angle < 0)
                    angle += 2 * M_PI;
                x = point->m_368 + m_408.at(m_404) * cos(angle);
                y = point->m_376 - m_408.at(m_404) * sin(angle);
            } else {
                if (point->m_376 < target->m_376)
                    y = point->m_376 + m_408.at(m_404);
                else
                    y = point->m_376 - m_408.at(m_404);
            }
            point->setXY(x, y, true);
        } else if (on->getRTTI() == 0x305 || on->getRTTI() == 0x307) {
            on->m_504 = true;
            on->drawMovePoint(target, m_408.at(m_404));
            if (!on->m_504) {
                m_360 = false;
                updateButton();
            }
        }
    }
}

void DMSCtrlButton::updateButton()
{
    if (m_356 == 1) {
        QString name("");
        if (m_368.count() == 1)
            name = tr(m_368.at(0)->dmsName().latin1());
        m_364->setButtonText((m_360 ? tr("隐藏") : tr("显示")) + name);
    } else if (m_356 == 2) {
    } else if (m_356 == 3) {
        if (!m_360)
            m_364->m_156->setOn(false);
    }
}

void DMSCtrlButton::setText(QString text)
{
    m_364->setButtonText(text);
}

void DMSCtrlButton::setCtrlType(int type)
{
    m_356 = type;
    if (type == 1)
        m_364->setButtonText(tr("显示"));
    else if (type == 2)
        m_364->setButtonText(tr("运动"));
    else if (type == 3)
        m_364->setButtonText(tr("移动点"));
}

void DMSCtrlButton::save(QDataStream &s)
{
    s << 2;             // version
    s << m_364->x();
    s << m_364->y();
    s << (int)m_360;
    s << m_356;
    s << m_400;
    s << m_404;
    int n = m_368.count();
    s << n;
    for (int i = 0; i < n; i++)
        s << m_368.at(i)->m_76;
    s << m_364->m_156->text();
    DMSBaseAttribute::saveNoPic(s);
}

DMSCtrlButton::DMSCtrlButton(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasRectangle(canvas), m_364(0)
{
    m_ItemIdList.append(this);
    m_364 = new DMSPanelPushbutton(m_pDMathView);
    connect(m_364->m_156, SIGNAL(clicked()), this, SLOT(onClick()));
    if (!m_pTimer) {
        m_pTimer = new QTimer;
        connect(m_pTimer, SIGNAL(timeout()), this, SLOT(cartoon()));
    }
    m_404 = 1;
    m_400 = 0;
    m_360 = false;
    m_408.push_back(2);
    m_408.push_back(4);
    m_408.push_back(8);
    m_408.push_back(5);
}

void DMSCtrlButton::setSpeed(int speed)
{
    m_404 = speed;
    for (int i = 0; (uint)i < m_368.count(); i++)
        m_368.at(i)->m_48 = m_408.at(m_404);
}

bool DMSCtrlButton::getModified()
{
    checkState();
    return false;
}

// Follows objects that were shown or hidden by other means
void DMSCtrlButton::checkState()
{
    int i;
    if (!m_356)
        return;
    bool same = true;
    for (i = 0; (uint)i < m_368.count(); i++) {
        if (m_356 == 1) {
            DMSBaseAttribute *item = m_368.at(i);
            if (m_360 == item->m_164)
                return;
            same = false;
        }
    }
    if (!same)
        changeState();
}

void DMSCtrlButton::changeState()
{
    if (!m_356)
        return;
    m_360 = !m_360;
    for (int i = 0; (uint)i < m_368.count(); i++) {
        if (m_368.at(i)->dmsExist() && m_356 == 1) {
            m_368.at(i)->setDmsHideAndEnable(m_360);
            if (m_368.at(i)->dmsNameItem())
                m_368.at(i)->dmsNameItem()->setVisible(m_360 && m_368.at(i)->dmsNameShown());
        }
    }
}

void DMSCtrlButton::setDirecent(int direction)
{
    m_400 = direction;
    for (int i = 0; (uint)i < m_368.count(); i++)
        m_368.at(i)->m_160 = direction != 0;
}

QString DMSCtrlButton::getText()
{
    return m_364->m_156->text();
}

void DMSCtrlButton::cartoonOnClick()
{
    if (m_368.count() == 0)
        return;
    if (m_360) {
        m_360 = false;
    } else {
        m_360 = true;
        if (m_pTimer)
            m_pTimer->start(50);
    }
}

void DMSCtrlButton::moveOnClick()
{
    if (m_368.count() != 2)
        return;
    if (m_360) {
        m_360 = false;
    } else {
        m_360 = true;
        if (m_pTimer)
            m_pTimer->start(50);
    }
}

void DMSCtrlButton::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttrNoPic(s);
}

void DMSCtrlButton::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttrNoPic(s);
}

void DMSCtrlButton::addRelateItem(DMSBaseAttribute *item)
{
    m_368.append(item);
}

void DMSCtrlButton::setDmsHide(bool on)
{
    if (on)
        m_364->show();
    else
        m_364->hide();
    DMSBaseAttribute::setDmsHide(on);
    QCanvasRectangle::setVisible(false);
}

void DMSCtrlButton::makeButton(QWidget *)
{
}
