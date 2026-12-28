#include <qfontmetrics.h>
#include <qimage.h>
#include <qpainter.h>
#include <qscrollbar.h>
#include "avtglobal.h"
#include "nk2pub.h"
#include "xplist.h"

static QPixmap *s_background;
static QImage *s_miniClicked;
static QImage *s_miniFocus;
static QImage *s_mini;
static QImage *s_online;
static QImage *s_itemClicked;
static QImage *s_itemFocus;
static QImage *s_item;
static QImage *s_upExpandClicked;
static QImage *s_upExpandFocus;
static QImage *s_upExpand;
static QImage *s_downExpandClicked;
static QImage *s_downExpandFocus;
static QImage *s_downExpand;
static QImage *s_arrowUpClicked;
static QImage *s_arrowUp;
static QImage *s_arrowDownClicked;
static QImage *s_arrowDown;

static void loadImages()
{
    s_background = new QPixmap(avtLoadPixmap("background"));
    s_online = new QImage(avtLoadImage("online"));
    s_itemClicked = new QImage(avtLoadImage("xplistitem_clk"));
    s_itemFocus = new QImage(avtLoadImage("xplistitem_fcs"));
    s_item = new QImage(avtLoadImage("xplistitem"));
    s_miniClicked = new QImage(avtLoadImage("mini_xplistitem_clk"));
    s_miniFocus = new QImage(avtLoadImage("mini_xplistitem_fcs"));
    s_mini = new QImage(avtLoadImage("mini_xplistitem"));
    s_upExpandClicked = new QImage(avtLoadImage("upexpend_clk"));
    s_upExpandFocus = new QImage(avtLoadImage("upexpend_clk"));
    s_upExpand = new QImage(avtLoadImage("upexpend"));
    s_downExpandClicked = new QImage(avtLoadImage("downexpend_clk"));
    s_downExpandFocus = new QImage(avtLoadImage("downexpend_clk"));
    s_downExpand = new QImage(avtLoadImage("downexpend"));
    s_arrowUpClicked = new QImage(avtLoadImage("arrowup_clk"));
    s_arrowUp = new QImage(avtLoadImage("arrowup"));
    s_arrowDownClicked = new QImage(avtLoadImage("arrowdown_clk"));
    s_arrowDown = new QImage(avtLoadImage("arrowdown"));
}

#define FREE_IMAGE(p) \
    if (p)            \
        delete p;     \
    p = 0

// Vendor bug: a second list frees the pictures of the first
static void freeImages()
{
    FREE_IMAGE(s_miniClicked);
    FREE_IMAGE(s_miniFocus);
    FREE_IMAGE(s_mini);
    FREE_IMAGE(s_online);
    FREE_IMAGE(s_itemClicked);
    FREE_IMAGE(s_itemFocus);
    FREE_IMAGE(s_item);
    FREE_IMAGE(s_upExpandClicked);
    FREE_IMAGE(s_upExpandFocus);
    FREE_IMAGE(s_upExpand);
    FREE_IMAGE(s_downExpandClicked);
    FREE_IMAGE(s_downExpandFocus);
    FREE_IMAGE(s_downExpand);
    FREE_IMAGE(s_arrowUpClicked);
    FREE_IMAGE(s_arrowUp);
    FREE_IMAGE(s_arrowDownClicked);
    FREE_IMAGE(s_arrowDown);
    FREE_IMAGE(s_background);
}

/* "..." if there is no room */
static QString shortText(const QString &text, int width, const QFont &font)
{
    QFontMetrics fm(font);
    if (fm.width(text) <= width)
        return text;
    QString s = text;
    while (fm.width(s) > width)
        s = s.left(s.length() - 1);
    s = s.left(s.length() - 1);
    s += "...";
    return s;
}

static void drawText(QPainter *p, const QString &text, const QRect &r, int flags)
{
    int width = r.width() - 30;
    QString family("noah");
    QFont f(family, 16);
    QString s = shortText(text, width, f);
    p->drawText(r, flags, s);
}

XPListItem::XPListItem(QString &text)
    : m_text(text), m_expand(false)
{
    m_height = 39;
    m_parent = 0;
    m_child.setAutoDelete(true);
}

XPListItem::~XPListItem()
{
}

bool XPListItem::isSingle()
{
    return m_child.count() == 0;
}

bool XPListItem::isExpand()
{
    return m_expand;
}

int XPListItem::height()
{
    if (!m_parent && !isSingle())
        m_height = 39;
    else
        m_height = 26;
    if (!isSingle() && isExpand()) {
        int h = m_height;
        for (XPListItem *item = m_child.first(); item; item = m_child.next())
            h += item->height();
        return h;
    }
    return m_height;
}

void XPListItem::setRect(QRect &r)
{
    int y = r.top();
    m_rect.setLeft(r.left());
    m_rect.setTop(r.top());
    m_rect.setRight(r.right());
    m_rect.setBottom(r.top() + m_height);
    y += m_height;
    for (XPListItem *item = m_child.first(); item; item = m_child.next()) {
        QRect rect(r);
        rect.setTop(y);
        rect.setBottom(y + m_height);
        item->setRect(rect);
        y += item->height();
    }
}

XPListItem *XPListItem::GetListItemByPos(QPoint &pos)
{
    if (m_rect.contains(pos))
        return this;
    if (!isSingle() && isExpand()) {
        for (XPListItem *item = m_child.first(); item; item = m_child.next()) {
            XPListItem *found = item->GetListItemByPos(pos);
            if (found)
                return found;
        }
    }
    return 0;
}

#ifdef NOAH_HOST_RESIZE
// The pictures are as wide as the device's screen
static QImage wide(const QImage &image, const QRect &r)
{
    return r.width() > 324 ? image.smoothScale(r.width(), image.height()) : image;
}
#else
#define wide(image, rect) (image)
#endif

/* state: 1 clicked, 2 selected */
static void drawTopItem(QPainter *p, int level, XPListItem *item, int state)
{
    QRect &rect = item->m_rect;
    int width = rect.width();
    int y = rect.top();
    QImage image;
    if (state == 1)
        image = *(width >= 305 ? s_itemClicked : s_miniClicked);
    else if (state == 2)
        image = *(width >= 305 ? s_itemFocus : s_miniFocus);
    else
        image = *(width >= 305 ? s_item : s_mini);
    p->drawImage(0, y, wide(image, rect));
    QRect r(item->m_rect);
    r.setLeft(rect.left() + level * 20 + 10);
    drawText(p, item->m_text, r, Qt::AlignLeft | Qt::AlignVCenter);
    if (state == 1)
        image = *s_downExpandClicked;
    else if (state == 2)
        image = *s_downExpandFocus;
    else
        image = *s_downExpand;
    p->drawImage(width - 30, y + (item->m_height - image.height()) / 2, image);
}

static void drawTopItemOpen(QPainter *p, int level, XPListItem *item, int state)
{
    QRect &rect = item->m_rect;
    int width = rect.right() - rect.left();
    int y = rect.top();
    QImage image;
    if (state == 1)
        image = *(width >= 305 ? s_itemClicked : s_miniClicked);
    else if (state == 2)
        image = *(width >= 305 ? s_itemFocus : s_miniFocus);
    else
        image = *(width >= 305 ? s_item : s_mini);
    p->drawImage(0, y, wide(image, rect));
    QRect r(item->m_rect);
    r.setLeft(rect.left() + level * 20 + 10);
    drawText(p, item->m_text, r, Qt::AlignLeft | Qt::AlignVCenter);
    if (state == 1)
        image = *s_upExpandClicked;
    else if (state == 2)
        image = *s_upExpandFocus;
    else
        image = *s_upExpand;
    p->drawImage(width - 30, y + (item->m_height - image.height()) / 2, image);
    for (XPListItem *child = item->m_child.first(); child; child = item->m_child.next())
        child->drawItem(p, 0);
}

static void drawSubItem(QPainter *p, int level, XPListItem *item, int state)
{
    QRect &rect = item->m_rect;
    int width = rect.right() - rect.left();
    int y = rect.top();
    QImage image;
    QPen pen = p->pen();
    p->setPen(Qt::NoPen);
    if (state == 1)
        p->setBrush(Qt::lightGray);
    else if (state == 2)
        p->setBrush(Qt::lightGray);
    else
        p->setBrush(Qt::gray);
    p->drawRect(item->m_rect);
    p->setBrush(Qt::NoBrush);
    p->setPen(pen);
    QRect r(item->m_rect);
    r.setLeft(rect.left() + level * 20 + 30);
    drawText(p, item->m_text, r, Qt::AlignLeft | Qt::AlignVCenter);
    if (state == 1)
        image = *s_arrowDownClicked;
    else if (state == 2)
        image = *s_arrowDownClicked;
    else
        image = *s_arrowDown;
    p->drawImage(width - 30, y + (item->m_height - image.height()) / 2, image);
}

static void drawSubItemOpen(QPainter *p, int level, XPListItem *item, int state)
{
    QRect &rect = item->m_rect;
    int width = rect.right() - rect.left();
    int y = rect.top();
    QImage image;
    QPen pen = p->pen();
    p->setPen(Qt::NoPen);
    if (state == 1)
        p->setBrush(Qt::lightGray);
    else if (state == 2)
        p->setBrush(Qt::lightGray);
    else
        p->setBrush(Qt::gray);
    p->drawRect(item->m_rect);
    p->setBrush(Qt::NoBrush);
    p->setPen(pen);
    QRect r(item->m_rect);
    r.setLeft(rect.left() + level * 20 + 30);
    drawText(p, item->m_text, r, Qt::AlignLeft | Qt::AlignVCenter);
    if (state == 1)
        image = *s_arrowUpClicked;
    else if (state == 2)
        image = *s_arrowUpClicked;
    else
        image = *s_arrowUp;
    p->drawImage(width - 30, y + (item->m_height - image.height()) / 2, image);
    for (XPListItem *child = item->m_child.first(); child; child = item->m_child.next())
        child->drawItem(p, 0);
}

static void drawSingleItem(QPainter *p, int level, XPListItem *item, int state)
{
    QImage image;
    QPen pen = p->pen();
    p->setPen(Qt::NoPen);
    if (state == 1)
        p->setBrush(Qt::lightGray);
    else if (state == 2)
        p->setBrush(Qt::lightGray);
    else
        p->setBrush(Qt::gray);
    p->drawRect(item->m_rect);
    p->setBrush(Qt::NoBrush);
    p->setPen(pen);
    QRect &rect = item->m_rect;
    if (!item->m_pixmap.isNull()) {
        image = *s_online;
        p->drawImage(item->m_rect.left() + level * 20 + 10 + (20 - image.width()) / 2,
                     item->m_rect.top() + (item->m_rect.height() - image.height()) / 2, image);
    }
    QRect r(item->m_rect);
    r.setLeft(rect.left() + level * 20 + 30);
    drawText(p, item->m_text, r, Qt::AlignLeft | Qt::AlignVCenter);
}

void XPListItem::drawItem(QPainter *p, int state)
{
    int level = 0;
    for (XPListItem *item = m_parent; item; item = item->m_parent)
        level++;
    if (isSingle()) {
        drawSingleItem(p, level, this, state);
        return;
    }
    {
        if (!m_parent) {
            if (isExpand())
                drawTopItemOpen(p, level, this, state);
            else
                drawTopItem(p, level, this, state);
        } else {
            if (isExpand())
                drawSubItemOpen(p, level, this, state);
            else
                drawSubItem(p, level, this, state);
        }
    }
}

XPList::XPList(QWidget *parent)
    : QWidget(parent, 0, WStyle_Customize | WStyle_Tool)
{
    m_items.setAutoDelete(true);
    m_layout = true;
    m_scrollBar = new QScrollBar(this);
    connect(m_scrollBar, SIGNAL(sliderReleased()), this, SLOT(procScroll()));
    connect(m_scrollBar, SIGNAL(nextLine()), this, SLOT(procScroll()));
    connect(m_scrollBar, SIGNAL(prevLine()), this, SLOT(procScroll()));
    connect(m_scrollBar, SIGNAL(nextPage()), this, SLOT(procScroll()));
    connect(m_scrollBar, SIGNAL(prevPage()), this, SLOT(procScroll()));
    m_scrollBar->setValue(0);
    m_itemHeight = 39;
    m_current = 0;
#ifdef NOAH_HOST_PORT
    m_pressed = false;
#endif
    m_scrollBar->hide();
    loadImages();
}

XPList::~XPList()
{
    freeImages();
}

void XPList::addItem(XPListItem *item)
{
    m_items.append(item);
    m_layout = true;
}

// Not called
void XPList::addItem(QString &text)
{
    m_items.append(new XPListItem(text));
    m_layout = true;
}

void XPList::procDoLayout()
{
    if (m_items.isEmpty()) {
        m_layout = false;
        return;
    }
    int h = 0;
    for (XPListItem *item = m_items.first(); item; item = m_items.next())
        h += item->height();
    if (h > height()) {
        int value = m_scrollBar->value();
        m_scrollBar->setMaxValue(h - height());
        int visible = height();
        if (value > h - visible) {
            m_scrollBar->setValue(h - visible);
        } else if (m_current) {
            int itemHeight = m_current->height();
            QRect r = m_current->m_rect;
            int y = r.top();
            if (itemHeight >= visible)
                m_scrollBar->setValue(value + y);
            else if (itemHeight > visible - y)
                m_scrollBar->setValue(value + y + itemHeight - visible);
        } else {
            m_scrollBar->setValue(0);
        }
        m_scrollBar->setLineStep(1);
        m_scrollBar->show();
    } else {
        m_scrollBar->setValue(0);
        m_scrollBar->hide();
    }
    procAdjustPos();
    m_layout = false;
}

void XPList::procAdjustPos()
{
    int y = 0;
    int w = width();
    if (m_scrollBar->isVisible()) {
        y = -(m_scrollBar->value() * m_scrollBar->lineStep());
        w -= m_scrollBar->width();
    }
    for (XPListItem *item = m_items.first(); item; item = m_items.next()) {
        QRect r(0, y, w, m_itemHeight);
        item->setRect(r);
        y += item->height();
    }
}

void XPList::procScroll()
{
    procAdjustPos();
    repaint(false);
}

void XPList::paintEvent(QPaintEvent *)
{
    if (m_layout)
        procDoLayout();
    QPainter p;
    QPixmap pixmap(*s_background);
#ifdef NOAH_HOST_RESIZE
    if (width() > pixmap.width() || height() > pixmap.height())
        pixmap.convertFromImage(pixmap.convertToImage().smoothScale(width(), height()));
#endif
    p.begin(&pixmap);
    QFont f = font();
    p.setFont(f);
    for (XPListItem *item = m_items.first(); item; item = m_items.next()) {
        QRect r = item->m_rect;
        if (r.top() + item->height() < 0)
            continue;
        if (r.top() > height())
            break;
        item->drawItem(&p, 0);
    }
    if (m_current)
        m_current->drawItem(&p, 2);
    p.end();
    bitBlt(this, 0, 0, &pixmap);
}

void XPList::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    m_layout = true;
    m_scrollBar->setGeometry(width() - 16, 0, 16, height());
}

void XPList::mousePressEvent(QMouseEvent *e)
{
    QPoint pos = e->pos();
    for (XPListItem *item = m_items.first(); item; item = m_items.next()) {
        XPListItem *found = item->GetListItemByPos(pos);
        if (found) {
            QPainter p;
            p.begin(this);
            if (m_current)
                m_current->drawItem(&p, 0);
            m_current = found;
            m_current->drawItem(&p, 1);
            p.end();
            if (!m_current->isSingle()) {
                m_current->m_expand = !m_current->isExpand();
                m_layout = true;
                update();
            } else {
#ifdef NOAH_HOST_PORT               // a window opened by the press would lose its first click
                m_pressed = true;
#else
                emit clicked(m_current);
#endif
            }
            return;
        }
    }
    QWidget::mousePressEvent(e);
}

void XPList::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
#ifdef NOAH_HOST_PORT
    if (m_pressed) {
        m_pressed = false;
        if (m_current)
            emit clicked(m_current);
    }
#endif
}
