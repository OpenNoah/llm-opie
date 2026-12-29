#include "nk2pub.h"
#include "rtxfriendpanel.h"

#include <qpainter.h>
#include <qpen.h>
#include <qregexp.h>

#include "nk2stylebutton.h"

static RTXFriendPanel *s_instance;

RTXFriendItem::RTXFriendItem(QWidget *parent)
    : QWidget(parent)
{
    init();
}

RTXFriendItem::~RTXFriendItem()
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_info) {
        delete m_info;
        m_info = 0;
    }
}

void RTXFriendItem::init()
{
    m_info = 0;
    m_face = 0;
    m_name = QString::null;
    m_active = FALSE;
    setBackgroundMode(NoBackground);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(flicker()));
    m_step = 0;
    m_lastLive = QDateTime::currentDateTime();
    m_live = TRUE;
}

UI_UserInfo *RTXFriendItem::friendInfo()
{
    return m_info;
}

void RTXFriendItem::setFriendInfo(UI_UserInfo &info)
{
    if (!m_info)
        m_info = new UI_UserInfo;
    *m_info = info;
    if (m_face)
        *m_face = rtxFaceImage(m_info->head);
    m_name = GBK_QSTRING(m_info->name);
    repaint();
    setLastLive(QDateTime::currentDateTime());
}

void RTXFriendItem::setLastLive(QDateTime time)
{
    m_lastLive = time;
    if (!m_live)
        setLive(TRUE);
}

// Somebody who is hidden or has left can be seen while there is a new message
bool RTXFriendItem::canVisible()
{
    if (flickering())
        return TRUE;
    return m_info->state != UI_Hidden && m_info->state != UI_OffLine && m_live;
}

bool RTXFriendItem::flickering()
{
    return m_step != 0;
}

void RTXFriendItem::repaintAll()
{
    if (m_face) {
        delete m_face;
        m_face = 0;
    }
    m_name = QString::null;
    repaint(FALSE);
}

void RTXFriendItem::setActive(bool on)
{
    m_active = on;
    repaint(FALSE);
}

void RTXFriendItem::setFocus()
{
    QWidget::setFocus();
}

void RTXFriendItem::startFlicker()
{
    if (m_timer->isActive())
        return;
    bool visible = canVisible();
    m_timer->start(400);
    m_step = 1;
    repaint(FALSE);
    emit SIG_StartFlicker();
    if (!visible)
        emit SIG_ChangeState();
}

void RTXFriendItem::stopFlicker()
{
    if (!m_timer->isActive())
        return;
    m_timer->stop();
    m_step = 0;
    repaint(FALSE);
    emit SIG_StopFlicker();
}

void RTXFriendItem::flicker()
{
    if (!isVisible())
        return;
    if (++m_step == 5)
        m_step = 1;
    repaint(FALSE);
}

void RTXFriendItem::recvMessage(QString &text)
{
    addMessage(text);
    setLastLive(QDateTime::currentDateTime());
}

void RTXFriendItem::sendMessage(QString &text)
{
    addMessage(text);
}

// Vendor bug: the text of the others is shown as rich text; only procSendMSG() replaces < and >,
// in what is sent.
void RTXFriendItem::addMessage(QString &text)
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

void RTXFriendItem::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    drawContents(&p);
}

void RTXFriendItem::drawContents(QPainter *p)
{
    if (m_info && (hasFocus() || m_active)) {
        QImage img = rtxLoadImage("friend_hover");
        p->drawImage(0, 0, img.smoothScale(width(), height()));
    } else if ( parentWidget() ) {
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
    } else {
        QPixmap pm(size());
        pm.fill(colorGroup().background());
        p->drawPixmap(0, 0, pm);
    }
    if (!m_info)
        return;
    int size = width() > height() ? height() : width();
    if (!m_face) {
        m_face = new QImage;
        *m_face = rtxFaceImage(m_info->head);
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
        if (m_info->state != UI_OffLine && m_info->state != UI_OnLine) {
            QPixmap pm = rtxLoadPixmap(QString("state_%1").arg(m_info->state + 1));
            p->drawPixmap(size - pm.width(), size - pm.height(), pm);
        }
        break;
    }
    if (m_name == QString::null)
        m_name = GBK_QSTRING(m_info->name);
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

void RTXFriendItem::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    emit clicked();
    if (m_timer->isActive())
        stopFlicker();
}

RTXFriendPanel::RTXFriendPanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    init();
    s_instance = this;
}

RTXFriendPanel::~RTXFriendPanel()
{
}

RTXFriendPanel *RTXFriendPanel::Instance()
{
    return s_instance;
}

void RTXFriendPanel::init()
{
    m_itemHeight = 24;
    m_heartTimer = new QTimer(this);
    connect(m_heartTimer, SIGNAL(timeout()), this, SLOT(procHeartCheck()));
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
void RTXFriendPanel::setItemHeight(int h)
{
    m_itemHeight = h;
    setMinimumHeight(h + 24);
    preCalc();
    updateItems();
}

// Number of the items to show, the buttons, and how many fit
void RTXFriendPanel::preCalc()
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
void RTXFriendPanel::adjustFromIndex()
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

void RTXFriendPanel::updateItems()
{
    adjustFromIndex();
    int y = m_scroll ? 12 : 0;
    int n = 0;
    for (uint i = 0; i < m_items.count(); i++) {
        RTXFriendItem *item = m_items.at(i);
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

void RTXFriendPanel::addItem(RTXFriendItem *item)
{
    item->setFixedSize(width(), m_itemHeight);
    m_items.append(item);
    item->reparent(this, QPoint(0, 0));
    connect(item, SIGNAL(clicked()), this, SLOT(procItemClicked()));
    connect(item, SIGNAL(SIG_StopFlicker()), this, SLOT(procItemStopFlicker()));
    connect(item, SIGNAL(SIG_StartFlicker()), this, SIGNAL(SIG_StartFlicker()));
    connect(item, SIGNAL(SIG_ChangeState()), this, SLOT(procUpdate()));
    preCalc();
    updateItems();
}

// Nothing calls these, the names are ours
void RTXFriendPanel::removeItem(RTXFriendItem *item)
{
    if (!item)
        return;
    bool current = item == m_current;
    m_items.remove(item);
    updateItems();
    if (current)
        setCurrentItem(0);
}

void RTXFriendPanel::removeItem(int index)
{
    if (index >= m_items.count() || index < 0)
        return;
    RTXFriendItem *item = m_items.at(index);
    RTXFriendItem *current = m_current;
    m_items.remove(index);
    if (item)
        delete item;
    preCalc();
    updateItems();
    if (item == current)
        setCurrentItem(0);
}

void RTXFriendPanel::updateItem(int index)
{
    if (index >= m_items.count() || index < 0)
        return;
    m_items.at(index)->repaintAll();
}

void RTXFriendPanel::clear()
{
    m_items.clear();
    preCalc();
    updateItems();
    setCurrentItem(0);
}

RTXFriendItem *RTXFriendPanel::item(int index)
{
    if (index >= m_items.count() || index < 0)
        return 0;
    RTXFriendItem *item = m_items.at(index);
    return item;
}

// All have left, until their cards arrive again
void RTXFriendPanel::hideall()
{
    for (uint i = 0; i < m_items.count(); i++)
        m_items.at(i)->friendInfo()->state = UI_OffLine;
    preCalc();
    updateItems();
    setCurrentItem(0);
}

RTXFriendItem *RTXFriendPanel::itemByID(int id)
{
    for (uint i = 0; i < m_items.count(); i++) {
        RTXFriendItem *item = m_items.at(i);
        if (item->friendInfo()->id == id)
            return item;
    }
    return 0;
}

void RTXFriendPanel::setCurrentItem(int index)
{
    if (m_items.count() == 0) {
        m_current = 0;
        emit currentChanged(0);
        return;
    }
    if (index < 0 || index >= m_items.count())
        index = 0;
    RTXFriendItem *item = m_items.at(index);
    if (!item->canVisible()) {
        item = 0;
        for (int i = 0; i < m_items.count(); i++) {
            RTXFriendItem *p = m_items.at(i);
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

void RTXFriendPanel::procAddItem(UI_UserInfo &info)
{
    RTXFriendItem *item = 0;
    uint i;
    for (i = 0; i < m_items.count(); i++) {
        item = m_items.at(i);
        if (item->friendInfo()->id == info.id)
            break;
    }
    if (i == m_items.count()) {
        item = new RTXFriendItem(this);
        item->setFriendInfo(info);
        addItem(item);
    } else {
        item->setFriendInfo(info);
        if (item == m_current && !item->canVisible())
            setCurrentItem(0);
        preCalc();
        updateItems();
    }
}

void RTXFriendPanel::procUpdate()
{
    preCalc();
    updateItems();
    if (m_current && !m_current->canVisible())
        setCurrentItem(0);
}

void RTXFriendPanel::procRecvHeartMSG(unsigned long id)
{
    for (uint i = 0; i < m_items.count(); i++) {
        RTXFriendItem *item = m_items.at(i);
        if (item->friendInfo()->id == id)
            item->setLastLive(QDateTime::currentDateTime());
    }
}

// Hides those who have not sent anything for a minute; vendor: the timer is never started
void RTXFriendPanel::procHeartCheck()
{
    QDateTime now = QDateTime::currentDateTime();
    bool changed = FALSE;
    for (uint i = 0; i < m_items.count(); i++) {
        RTXFriendItem *item = m_items.at(i);
        if (item->canVisible() && !item->flickering()) {
            int secs = QDateTime(item->lastLive()).secsTo(now);
            if (QABS(secs) > 60) {
                item->setLive(FALSE);
                changed = TRUE;
            }
        }
    }
    if (changed) {
        preCalc();
        updateItems();
    }
}

void RTXFriendPanel::procUpClicked()
{
    m_from -= m_perPage;
    updateItems();
}

void RTXFriendPanel::procDownClicked()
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

void RTXFriendPanel::procItemClicked()
{
    for (uint i = 0; i < m_items.count(); i++) {
        RTXFriendItem *item = m_items.at(i);
        if (sender() == item && item != m_current) {
            setCurrentItem(i);
            break;
        }
    }
}

void RTXFriendPanel::procItemStopFlicker()
{
    for (uint i = 0; i < m_items.count(); i++) {
        if (m_items.at(i)->flickering())
            return;
    }
    emit SIG_StopFlicker();
}
