#include <qpixmap.h>
#include "wdjkwidget.h"

WDJKWidget::WDJKWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_parent(parent)
{
    setBackgroundColor(QColor(212, 208, 200));
}

void WDJKWidget::drawBackgroundPixmap()
{
    QPixmap pixmap(width(), height());
    pixmap.fill(m_parent, x(), y());
    setBackgroundPixmap(pixmap);
}
