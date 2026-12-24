#include "nk2tabbar.h"
#include <qevent.h>
#include <qpainter.h>
#include <qfont.h>

extern QPixmap nk2LoadPixmap(const QString&);   /* nk2pub.cpp */

/* ------------------------------------------------------------------ */
/* NK2TabItem                                                          */

void NK2TabItem::mouseReleaseEvent(QMouseEvent* e)
{

    if (m_priv->pressed) {
        clicked(m_priv->id);
        m_priv->pressed = false;
    }
    QWidget::mouseReleaseEvent(e);
}

void NK2TabItem::mousePressEvent(QMouseEvent* e)
{

    m_priv->pressed = true;
    QWidget::mousePressEvent(e);
}

void NK2TabItem::setActive(bool b)
{

    m_priv->active = b;
    update();
}

void NK2TabItem::setPixmapData(const QPixmap& p1, const QPixmap& p2)
{

    m_priv->pxClicked = p2;
    m_priv->pxNormal = p1;
    update();
}

/* Nobody calls it; the name is ours. */
void NK2TabItem::setNormalPixmap(const QPixmap& pm)
{
    m_priv->pxNormal = pm;
    update();
}

void NK2TabItem::setClickedPixmap(const QPixmap& pm)
{
    m_priv->pxClicked = pm;
    update();
}

void NK2TabItem::setPixmap(const QString& base, const QString& clickedName)
{

    m_priv->pxNormal = nk2LoadPixmap(base);
    m_priv->pxClicked = nk2LoadPixmap(clickedName);
    update();
}

void NK2TabItem::loadNormalPixmap(const QString& file)
{
    m_priv->pxNormal.load(file);
    update();
}

void NK2TabItem::loadClickedPixmap(const QString& file)
{
    m_priv->pxClicked.load(file);
    update();
}

void NK2TabItem::init_param(const QString& text, int id, QWidget* parent)
{

    m_priv = new NK2TabItemPriv;
    m_priv->parent = parent;
    m_priv->active = false;
    m_priv->pressed = false;
    m_priv->text = text;
    m_priv->id = id;
}

/* Nobody calls it. */
NK2TabItem::NK2TabItem(const QString& text, int id, const QPixmap& p1,
                       const QPixmap& p2, QWidget* parent, const char* name,
                       unsigned flags)
    : QWidget(parent, name, flags)
{
    init_param(text, id, parent);
    setPixmapData(p1, p2);
}

NK2TabItem::NK2TabItem(const QString& text, int id, const QString& base,
                       const QString& clickedName, QWidget* parent,
                       const char* name, unsigned flags)
    : QWidget(parent, name, flags)
{

    init_param(text, id, parent);
    setPixmap(base, clickedName);
    setFixedWidth(63);
    setFixedHeight(25);
}

/* Nobody calls it; the name is ours. */
QString NK2TabItem::text() const
{
    return m_priv->text;
}

NK2TabItem::~NK2TabItem()
{

    delete m_priv;
}

void NK2TabItem::paintEvent(QPaintEvent*)
{

    QPainter p;
    p.begin(this);
    if (m_priv->active)
        p.drawPixmap(0, 0, m_priv->pxClicked);
    else
        p.drawPixmap(0, 0, m_priv->pxNormal);
    p.setFont(QFont(QString("noah"), 12, 50));
    p.drawText(0, 0, width(), height(), Qt::AlignCenter, m_priv->text,
               -1, 0, 0);
    p.end();
}
