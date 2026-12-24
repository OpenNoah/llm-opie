#include "nk2colorselector.h"

#include <iostream>
#include <qlayout.h>

static QRgb s_colors[16];

NK2MyWidget::~NK2MyWidget()
{
}

NK2MyWidget::NK2MyWidget(QColor &color, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    setFixedSize(15, 13);
    setBackgroundColor(color);
}

void NK2MyWidget::mousePressEvent(QMouseEvent *)
{
    QColor color(backgroundColor());
    emit setColor(color);
}

static void initColors()
{
    for (int i = 0, red = 0; i < 16; i += 4, red += 85)
        for (int green = 0; green < 2; green++)
            for (int blue = 0; blue < 2; blue++)
                s_colors[i + green * 2 + blue] = qRgb(red, green * 255, blue * 255);
}

NK2ColorSelector::NK2ColorSelector(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initColors();
    setBackgroundColor(QColor(s_colors[0]));
    QGridLayout *grid = new QGridLayout(this, 4, 4, 1, 1, "grid");
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            QColor color(s_colors[i * 4 + j]);
            NK2MyWidget *widget = new NK2MyWidget(color, this);
            connect(widget, SIGNAL( setColor( QColor & ) ), this, SLOT( setBackColor( QColor &) ));
            grid->addWidget(widget, i, j);
        }
}

NK2ColorSelector::~NK2ColorSelector()
{
}

void NK2ColorSelector::setBackColor(QColor &color)
{
    setBackgroundColor(color);
    emit setColor(color);
}
