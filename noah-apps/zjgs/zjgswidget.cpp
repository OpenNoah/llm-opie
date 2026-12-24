/*
 * zjgswidget.cpp: ZJGSWidget (see zjgswidget.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpixmap.h>
#include "zjgswidget.h"

ZJGSWidget::ZJGSWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_parent(parent)
{
    setBackgroundColor(QColor(212, 208, 200));
}

void ZJGSWidget::drawBackgroundPixmap()
{
    QPixmap pixmap(width(), height());
    pixmap.fill(m_parent, x(), y());
    setBackgroundPixmap(pixmap);
}
