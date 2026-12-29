#include "nk2pub.h"
#include "rtxcolorpanel.h"

#include <qapplication.h>
#include <qpainter.h>
#include <qpen.h>

#include "noahrtx.h"

int p_ColorArray[30][3] = {
    { 255, 255, 255 }, { 200, 200, 200 }, { 150, 150, 150 },
    { 100, 100, 100 }, { 50, 50, 50 }, { 0, 0, 0 },
    { 255, 0, 0 }, { 255, 128, 0 }, { 255, 255, 0 },
    { 128, 255, 0 }, { 0, 255, 0 }, { 0, 255, 128 },
    { 128, 0, 0 }, { 128, 64, 0 }, { 128, 128, 0 },
    { 64, 128, 0 }, { 0, 128, 0 }, { 0, 128, 64 },
    { 0, 255, 255 }, { 0, 128, 255 }, { 0, 0, 255 },
    { 128, 0, 255 }, { 255, 0, 255 }, { 255, 0, 128 },
    { 0, 128, 128 }, { 0, 64, 128 }, { 0, 0, 128 },
    { 64, 0, 128 }, { 128, 0, 128 }, { 128, 0, 64 },
};

RTXColorLabel::RTXColorLabel(int color, QWidget *parent, const char *name)
    : QLabel(parent, name)
{
    m_color = color;
    m_normal = 0;
    m_click = 0;
    m_down = FALSE;
    m_clickable = TRUE;
}

RTXColorLabel::~RTXColorLabel()
{
    if (m_normal) {
        delete m_normal;
        m_normal = 0;
    }
    if (m_click) {
        delete m_click;
        m_click = 0;
    }
}

int RTXColorLabel::color()
{
    return m_color;
}

void RTXColorLabel::setColor(int color)
{
    m_color = color;
    repaint();
}

void RTXColorLabel::setBasemapNormal(QImage &img)
{
    if (m_normal) {
        delete m_normal;
        m_normal = 0;
    }
    m_normal = new QImage(img);
}

void RTXColorLabel::setBasemapClick(QImage &img)
{
    if (m_click) {
        delete m_click;
        m_click = 0;
    }
    m_click = new QImage(img);
}

void RTXColorLabel::setDown(bool on)
{
    m_down = on;
    update();
    qApp->processEvents();
}

void RTXColorLabel::drawContents(QPainter *p)
{
    if (!p)
        return;
    QPixmap pm;
    if (m_down && m_click && m_clickable) {
        pm.convertFromImage(m_click->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    } else if (m_normal) {
        pm.convertFromImage(m_normal->smoothScale(width(), height()));
        p->drawPixmap(QPoint(0, 0), pm);
    }
    QPen pen = p->pen();
    QPen oldPen = p->pen();
    QBrush brush = p->brush();
    QBrush oldBrush = p->brush();
    brush.setColor(QColor(m_color));
    pen.setColor(QColor(m_color));
    brush.setStyle(SolidPattern);
    p->setBrush(brush);
    p->setPen(pen);
    if (m_down && m_clickable)
        p->drawRect(4, 4, width() - 6, height() - 6);
    else
        p->drawRect(2, 2, width() - 6, height() - 6);
    p->setBrush(oldBrush);
    p->setPen(oldPen);
}

void RTXColorLabel::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    setDown(TRUE);
}

void RTXColorLabel::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    setDown(FALSE);
    emit clicked();
}

RTXColorPanel::RTXColorPanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_items.setAutoDelete(TRUE);
    QImage normal = rtxLoadImage("color_bg");
    QImage click = rtxLoadImage("color_clk_bg");
    for (int i = 0; i < 30; i++) {
        // vendor: only the low byte of each number is read
        int color = (p_ColorArray[i][0] & 0xff) << 16 | (p_ColorArray[i][1] & 0xff) << 8
            | (p_ColorArray[i][2] & 0xff);
        RTXColorLabel *label = new RTXColorLabel(color, this);
        label->setFixedSize(20, 20);
        label->setBasemapNormal(normal);
        label->setBasemapClick(click);
        connect(label, SIGNAL(clicked()), this, SLOT(procItemClicked()));
        m_items.append(label);
    }
}

RTXColorPanel::~RTXColorPanel()
{
}

// Nothing calls it, the name is ours
RTXColorLabel *RTXColorPanel::current()
{
    return m_current;
}

void RTXColorPanel::layout()
{
    int columns = (width() - 2) / 22;
    if (columns == 0)
        columns = 1;
    for (int i = 0; i < m_items.count(); i++)
        m_items.at(i)->move((int)i % columns * 22 + 2, (int)i / columns * 22 + 2);
}

void RTXColorPanel::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    layout();
}

void RTXColorPanel::procItemClicked()
{
    for (int i = 0; i < m_items.count(); i++) {
        if (sender() == m_items.at(i)) {
            emit color(m_items.at(i)->color());
            break;
        }
    }
}
