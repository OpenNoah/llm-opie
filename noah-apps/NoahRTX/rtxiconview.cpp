#include "rtxiconview.h"

#include <qapplication.h>
#include <qpainter.h>

#include "noahrtx.h"

static QString s_itemBg = "headitem_bg";
static QString s_itemBgFocus = "headitem_bg_fcs";

RTXIconItem::RTXIconItem(QWidget *parent, const char *name)
    : QLabel(parent, name)
{
    m_icon = 0;
    m_normal = 0;
    m_focus = 0;
    m_down = FALSE;
    m_normal = new QImage;
    *m_normal = rtxLoadImage(s_itemBg);
    m_focus = new QImage;
    *m_focus = rtxLoadImage(s_itemBgFocus);
    setFocusPolicy(StrongFocus);
}

RTXIconItem::~RTXIconItem()
{
    if (m_icon) {
        delete m_icon;
        m_icon = 0;
    }
    if (m_normal) {
        delete m_normal;
        m_normal = 0;
    }
    if (m_focus) {
        delete m_focus;
        m_focus = 0;
    }
}

void RTXIconItem::setIcon(QImage &img)
{
    if (m_icon) {
        delete m_icon;
        m_icon = 0;
    }
    m_icon = new QImage(img);
    repaint();
}

void RTXIconItem::setIcon(QPixmap &pm)
{
    if (m_icon) {
        delete m_icon;
        m_icon = 0;
    }
    m_icon = new QImage(pm.convertToImage());
    repaint();
}

// Nothing calls it, the name is ours
QImage *RTXIconItem::icon()
{
    return m_icon;
}

void RTXIconItem::setDown(bool on)
{
    m_down = on;
    update();
    qApp->processEvents();
}

void RTXIconItem::drawContents(QPainter *p)
{
    if (!p)
        return;
    QPixmap pm;
    if (hasFocus() && m_focus) {
        pm.convertFromImage(m_focus->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    } else if (m_normal) {
        pm.convertFromImage(m_normal->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    }
    if (m_icon) {
        if (m_down)
            p->drawImage(4, 4, m_icon->smoothScale(width() - 8, height() - 8));
        else
            p->drawImage(3, 3, m_icon->smoothScale(width() - 6, height() - 6));
    }
}

void RTXIconItem::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    setDown(TRUE);
}

void RTXIconItem::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    setDown(FALSE);
    emit clicked();
}

RTXIconView::RTXIconView(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

RTXIconView::~RTXIconView()
{
}

void RTXIconView::initUI()
{
    m_items.setAutoDelete(TRUE);
    m_scrollBar = 0;
    m_margin = 2;
    m_spacing = 2;
    m_current = 0;
    m_iconWidth = 40;
    m_iconHeight = 40;
}

void RTXIconView::addItem(QImage &img)
{
    RTXIconItem *item = new RTXIconItem(this);
    connect(item, SIGNAL(clicked()), this, SLOT(procClickedItem()));
    item->setIcon(img);
    m_items.append(item);
}

// Nothing calls these two, the names are ours
void RTXIconView::addItem(QPixmap &pm)
{
    RTXIconItem *item = new RTXIconItem(this);
    connect(item, SIGNAL(clicked()), this, SLOT(procClickedItem()));
    item->setIcon(pm);
    m_items.append(item);
}

void RTXIconView::clear()
{
    m_items.clear();
    doLayout();
}

RTXIconItem *RTXIconView::item(int index)
{
    return m_items.at(index);
}

void RTXIconView::setIconWidth(int w)
{
    m_iconWidth = w;
    doLayout();
}

void RTXIconView::setIconHeight(int h)
{
    m_iconHeight = h;
    doLayout();
}

// Nothing calls these two, the names are ours
void RTXIconView::setMargin(int margin)
{
    m_margin = margin;
    doLayout();
}

void RTXIconView::setSpacing(int spacing)
{
    m_spacing = spacing;
    doLayout();
}

void RTXIconView::doLayout()
{
    int count = m_items.count();
    if (count <= 0)
        return;
    m_scroll = 0;
    m_columns = (width() - 2 * m_margin + m_spacing) / (m_iconWidth + m_spacing);
    if (m_columns == 0)
        m_columns = 1;
    m_rows = (height() - 2 * m_margin + m_spacing) / (m_iconHeight + m_spacing);
    m_perPage = m_columns * m_rows;     // vendor: 0 when not even one row fits
    if (m_rows == 0)
        m_rows = 1;
#ifndef __mips__
    m_perPage = m_columns * m_rows;
#endif
    if (count > m_perPage) {
        m_columns = (width() - 2 * m_margin - 16 + m_spacing) / (m_iconWidth + m_spacing);
        if (m_columns == 0)
            m_columns = 1;
        m_scroll = 1;
        m_perPage = m_columns * m_rows;
        if (!m_scrollBar) {
            m_scrollBar = new QScrollBar(this);
            connect(m_scrollBar, SIGNAL(valueChanged(int)), this, SLOT(procPage(int)));
        }
        m_scrollBar->setGeometry(width() - 16, 0, 16, height());
        if (!m_scrollBar->isVisible())
            m_scrollBar->show();
        m_scrollBar->setMinValue(0);
        int pages = count / m_perPage;
        if (count % m_perPage != 0)
            pages++;
        m_scrollBar->setMaxValue(pages - 1);
        m_scrollBar->setLineStep(1);
    } else if (m_scrollBar) {
        m_scrollBar->hide();
    }
    showPage();
}

void RTXIconView::showPage()
{
    int count = m_items.count();
    if (m_current < 0)
        m_current = 0;
    if (m_current >= count)
        m_current = count - 1;
    m_current = m_current / m_perPage * m_perPage;
    for (int i = 0; i < m_items.count(); i++) {
        RTXIconItem *item = m_items.at(i);
        int n = i - m_current;
        if ((int)i >= m_current && n < m_perPage) {
            item->setGeometry(m_margin + n % m_columns * (m_iconWidth + m_spacing),
                              m_margin + n / m_columns * (m_iconHeight + m_spacing), m_iconWidth,
                              m_iconHeight);
            item->show();
        } else {
            item->hide();
        }
    }
}

void RTXIconView::procPage(int page)
{
    m_current = page * m_perPage;
    showPage();
}

void RTXIconView::priorPage()
{
    m_current -= m_perPage;
    showPage();
}

void RTXIconView::nextPage()
{
    m_current += m_perPage;
    showPage();
}

void RTXIconView::procClickedItem()
{
    for (int i = 0; i < m_items.count(); i++) {
        RTXIconItem *item = m_items.at(i);
        if (sender() == item) {
            emit clicked(i);
            emit clicked(item);
            break;
        }
    }
}

void RTXIconView::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

void RTXIconView::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    doLayout();
}
