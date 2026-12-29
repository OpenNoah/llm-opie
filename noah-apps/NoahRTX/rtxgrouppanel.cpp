#include "nk2pub.h"
#include "rtxgrouppanel.h"

#include <qpainter.h>
#include <qpen.h>
#include <qregexp.h>

#include "nk2stylebutton.h"

// A group as text, one line each: creator, number, name, then the members
bool GroupToString(QString &s, RTXGroup *group)
{
    s = QString::number(group->id.host) + '\n';
    s += QString::number(group->id.no) + '\n';
    s += group->name + '\n';
    for (int i = 0; i < group->users.count(); i++)
        s += QString::number(*group->users.at(i)) + '\n';
    return TRUE;
}

bool StringToGroup(QString &s, RTXGroup *group)
{
    group->users.setAutoDelete(TRUE);
    group->users.clear();
    int pos = s.find('\n');
    if (pos == -1)
        return FALSE;
    group->id.host = s.left(pos).toULong();
    s = s.right(s.length() - pos - 1);
    pos = s.find('\n');
    if (pos == -1)
        return FALSE;
    group->id.no = s.left(pos).toULong();
    s = s.right(s.length() - pos - 1);
    pos = s.find('\n');
    if (pos == -1)
        return FALSE;
    group->name = s.left(pos);
    s = s.right(s.length() - pos - 1);
    pos = s.find('\n');
    while (pos != -1) {
        unsigned long *user = new unsigned long;
        *user = s.left(pos).toULong();
        group->users.append(user);
        s = s.right(s.length() - pos - 1);
        pos = s.find('\n');
    }
    return TRUE;
}

RTXGroupItem::RTXGroupItem(QWidget *parent)
    : QWidget(parent)
{
    init();
}

RTXGroupItem::~RTXGroupItem()
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_group) {
        delete m_group;
        m_group = 0;
    }
}

void RTXGroupItem::init()
{
    m_group = 0;
    m_face = 0;
    m_name = QString::null;
    m_active = FALSE;
    setBackgroundMode(NoBackground);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(flicker()));
    m_step = 0;
}

RTXGroup *RTXGroupItem::groupInfo()
{
    return m_group;
}

void RTXGroupItem::setGroupInfo(RTXGroup &group)
{
    if (m_group) {
        delete m_group;
        m_group = 0;
    }
    m_group = new RTXGroup(group);
    m_name = m_group->name;
    repaint();
}

bool RTXGroupItem::canVisible()
{
    return TRUE;
}

bool RTXGroupItem::flickering()
{
    return m_step != 0;
}

void RTXGroupItem::repaintAll()
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    m_name = QString::null;
    repaint(FALSE);
}

void RTXGroupItem::setActive(bool on)
{
    m_active = on;
    repaint(FALSE);
}

void RTXGroupItem::setFocus()
{
    QWidget::setFocus();
}

void RTXGroupItem::startFlicker()
{
    if (m_timer->isActive())
        return;
    m_timer->start(400);
    m_step = 1;
    repaint(FALSE);
    emit SIG_StartFlicker();
}

void RTXGroupItem::stopFlicker()
{
    if (!m_timer->isActive())
        return;
    m_timer->stop();
    m_step = 0;
    repaint(FALSE);
    emit SIG_StopFlicker();
}

void RTXGroupItem::flicker()
{
    if (!isVisible())
        return;
    if (++m_step == 5)
        m_step = 1;
    repaint(FALSE);
}

// Vendor bug: as in RTXFriendItem::addMessage()
void RTXGroupItem::recvMessage(QString &text)
{
    text.replace(QRegExp("\n"), "<br/>");
    int pos = text.find('(');
    while (pos != -1) {
        int end = text.find(')', pos + 1);
        if (end == -1)
            break;
        pos = text.findRev('(', end - 1);
        QString s = text.mid(pos, end - pos + 1);
        int len = end - pos + 1;
        s = FaceCodeToFile(s);
        if (s != "") {
            s = QString("<img src=\"%1\"/>&nbsp;").arg(s);
            text = text.replace(pos, len, s);
            pos += s.length();
        } else {
            pos = end + 1;
        }
        pos = text.find('(', pos);
    }
    m_messages.append(text);
#ifdef NOAH_HOST_PORT           // the vendor keeps all that comes
    if (m_messages.count() > 1000)
        m_messages.remove(m_messages.begin());
#endif
}

void RTXGroupItem::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    drawContents(&p);
}

void RTXGroupItem::drawContents(QPainter *p)
{
    if (m_group && (hasFocus() || m_active)) {
        QImage img = rtxLoadImage("friend_hover");
        p->drawImage(0, 0, img.smoothScale(width(), height()));
    } else if (!parentWidget()) {
        QPixmap pm(size());
        pm.fill(colorGroup().background());
        p->drawPixmap(0, 0, pm);
    } else {
        QWidget *w = parentWidget();
        const QPixmap *bg = w->backgroundPixmap();
        int px = x();
        int py = y();
        while (bg && w->parentWidget() && w->parentWidget()->backgroundPixmap()) {
            px += w->x();
            py += w->y();
            w = w->parentWidget();
            bg = w->backgroundPixmap();
        }
        if (bg) {
            QPixmap pm(width(), height());
            bitBlt(&pm, 0, 0, bg, px, py, width(), height());
            p->drawPixmap(0, 0, pm);
        }
    }
    if ( m_group ) {
        int size = width() > height() ? height() : width();
        if (!m_face) {
            m_face = new QImage;
            *m_face = rtxLoadImage("group");
        }
        switch (m_step) {
        case 1:
            p->drawImage(1, 3, m_face->smoothScale(size - 4, size - 4));
            break;
        case 2:
        case 4:
            p->drawImage(2, 1, m_face->smoothScale(size - 4, size - 4));
            break;
        case 3:
            p->drawImage(3, 3, m_face->smoothScale(size - 4, size - 4));
            break;
        default:
            p->drawImage(2, 2, m_face->smoothScale(size - 4, size - 4));
            break;
        }
        if (m_name == QString::null)
            m_name = m_group->name;
        QPen pen = p->pen();
        if (m_step == 1)
            p->setPen(Qt::blue);
        else if (m_step == 2)
            p->setPen(Qt::yellow);
        else if (m_step == 3)
            p->setPen(Qt::red);
        else if (m_step == 4)
            p->setPen(Qt::white);
        p->drawText(size + 2, 0, width() - size - 2, height(), AlignVCenter, m_name);
        p->setPen(pen);
    }
}

void RTXGroupItem::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    emit clicked();
    if (m_timer->isActive())
        stopFlicker();
}

RTXGroupPanel::RTXGroupPanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    init();
}

RTXGroupPanel::~RTXGroupPanel()
{
}

void RTXGroupPanel::init()
{
    m_itemHeight = 24;
    m_current = 0;
    setMinimumHeight(m_itemHeight + 24);
    m_items.setAutoDelete(TRUE);
    m_perPage = 1;
    m_scroll = FALSE;
    m_up = 0;
    m_down = 0;
    m_from = 0;
    m_visible = 0;
    m_up = new NK2StyleButton(this);
    m_down = new NK2StyleButton(this);
    m_up->setImage(rtxLoadImage("up"));
    m_down->setImage(rtxLoadImage("down"));
    m_up->setImageDown(rtxLoadImage("up_clk"));
    m_down->setImageDown(rtxLoadImage("down_clk"));
    m_up->hide();
    m_down->hide();
    connect(m_up, SIGNAL(clicked()), this, SLOT(procUpClicked()));
    connect(m_down, SIGNAL(clicked()), this, SLOT(procDownClicked()));
}

// Nothing calls it, the name is ours
void RTXGroupPanel::setItemHeight(int h)
{
    m_itemHeight = h;
    setMinimumHeight(h + 24);
    preCalc();
    updateItems();
}

// Number of the items to show, the buttons, and how many fit
void RTXGroupPanel::preCalc()
{
    m_visible = 0;
    for (int i = 0; i < m_items.count(); i++) {
        if (m_items.at(i)->canVisible())
            m_visible++;
    }
    if (m_visible * m_itemHeight > height()) {
#ifdef NOAH_HOST_RESIZE         // also at another height
        {
#else
        if (!m_scroll) {
#endif
            m_scroll = TRUE;
            m_up->show();
            m_up->setFixedSize(width(), 12);
            m_up->move(0, 0);
            m_down->show();
            m_down->setFixedSize(width(), 12);
            m_down->move(0, height() - 12);
        }
        m_perPage = (height() - 24) / m_itemHeight;
    } else {
        if (m_scroll) {
            m_scroll = FALSE;
            m_up->hide();
            m_down->hide();
            m_from = 0;
        }
        m_perPage = height() / m_itemHeight;
    }
    if (m_perPage < 1)
        m_perPage = 1;
}

// m_from becomes the first item of its page
void RTXGroupPanel::adjustFromIndex()
{
    if (m_from < 0)
        m_from = 0;
    int n = 0;
    int from = 0;
    for (uint i = 0; i < m_items.count(); i++) {
        if (n == m_perPage) {
            n = 0;
            from = i;
        }
        if (m_items.at(i)->canVisible())
            n++;
        if (i == m_from)
            break;
    }
    m_from = from;
}

void RTXGroupPanel::updateItems()
{
    adjustFromIndex();
    int y = m_scroll ? 12 : 0;
    int n = 0;
    for (uint i = 0; i < m_items.count(); i++) {
        RTXGroupItem *item = m_items.at(i);
        if (item->canVisible() && i >= m_from && n != m_perPage) {
            if (!item->isVisible())
                item->show();
            item->move(0, y);
            y += m_itemHeight;
            n++;
        } else {
            item->hide();
        }
    }
}

void RTXGroupPanel::addItem(RTXGroupItem *item)
{
    item->setFixedSize(width(), m_itemHeight);
    m_items.append(item);
    item->reparent(this, QPoint(0, 0));
    connect(item, SIGNAL(clicked()), this, SLOT(procItemClicked()));
    connect(item, SIGNAL(SIG_StopFlicker()), this, SLOT(procItemStopFlicker()));
    connect(item, SIGNAL(SIG_StartFlicker()), this, SIGNAL(SIG_StartFlicker()));
    preCalc();
    updateItems();
}

void RTXGroupPanel::removeItem(RTXGroupItem *item)
{
    if (!item)
        return;
    bool current = item == m_current;
    m_items.remove(item);
    updateItems();
    if (current)
        setCurrentItem(0);
}

// Nothing calls these, the names are ours
void RTXGroupPanel::removeItem(int index)
{
    if (index >= m_items.count() || index < 0)
        return;
    RTXGroupItem *item = m_items.at(index);
    RTXGroupItem *current = m_current;
    m_items.remove(index);
    if (item)
        delete item;
    preCalc();
    updateItems();
    if (item == current)
        setCurrentItem(0);
}

void RTXGroupPanel::updateItem(int index)
{
    if (index >= m_items.count() || index < 0)
        return;
    m_items.at(index)->repaintAll();
}

void RTXGroupPanel::clear()
{
    m_items.clear();
    preCalc();
    updateItems();
    setCurrentItem(0);
}

RTXGroupItem *RTXGroupPanel::item(int index)
{
    if (index < m_items.count() && index >= 0) {
        RTXGroupItem *item = m_items.at(index);
        return item;
    }
    return 0;
}

// Nothing calls it, the name is ours
void RTXGroupPanel::hideall()
{
    for (uint i = 0; i < m_items.count(); i++)
        m_items.at(i);
    preCalc();
    updateItems();
    setCurrentItem(0);
}

RTXGroupItem *RTXGroupPanel::itemByID(UI_IdTag &id)
{
    for (uint i = 0; i < m_items.count(); i++) {
        RTXGroupItem *item = m_items.at(i);
        if (item->groupInfo()->id.host == id.host && item->groupInfo()->id.no == id.no) {
            puts("OK find group by ID ");
            return item;
        }
    }
    return 0;
}

void RTXGroupPanel::setCurrentItem(int index)
{
    if (m_items.count() == 0) {
        m_current = 0;
        emit currentChanged(0);
        return;
    }
    if (index < 0 || index >= m_items.count())
        index = 0;
    RTXGroupItem *item = m_items.at(index);
    if (item && item->flickering())
        item->stopFlicker();
    if (!item->canVisible()) {
        item = 0;
        for (int i = 0; i < m_items.count(); i++) {
            RTXGroupItem *p = m_items.at(i);
            if (p->canVisible()) {
                item = p;
                break;
            }
        }
    }
    if (item) {
        item->setFocus();
        if (item != m_current) {
            m_current = item;
            emit currentChanged(item);
        }
    } else {
        m_current = 0;
        emit currentChanged(0);
    }
}

void RTXGroupPanel::procAddItem(RTXGroup &group)
{
    RTXGroupItem *item = 0;
    uint i;
    for (i = 0; i < m_items.count(); i++) {
        item = m_items.at(i);
        if (item->groupInfo()->id.host == group.id.host
            && item->groupInfo()->id.no == group.id.no)
            break;
    }
    if (i == m_items.count()) {
        item = new RTXGroupItem(this);
        item->setGroupInfo(group);
        addItem(item);
    } else {
        item->setGroupInfo(group);
        if (item == m_current && !item->canVisible())
            setCurrentItem(0);
        preCalc();
        updateItems();
    }
}

void RTXGroupPanel::procUpClicked()
{
    m_from -= m_perPage;
    updateItems();
}

void RTXGroupPanel::procDownClicked()
{
    adjustFromIndex();
    int n = 0;
    uint i;
    for (i = m_from; i < m_items.count(); i++) {
        if (n == m_perPage)
            break;
        if (m_items.at(i)->canVisible())
            n++;
    }
    m_from = i + 1;
    updateItems();
}

void RTXGroupPanel::procItemClicked()
{
    for (uint i = 0; i < m_items.count(); i++) {
        RTXGroupItem *item = m_items.at(i);
        if ( sender() == item ) {
            if ( item != m_current ) {
                setCurrentItem(i);
                break;
            }
        }
    }
}

void RTXGroupPanel::procItemStopFlicker()
{
    for (uint i = 0; i < m_items.count(); i++) {
        if (m_items.at(i)->flickering())
            return;
    }
    emit SIG_StopFlicker();
}
