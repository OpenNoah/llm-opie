// TVColorCell and TVPalette (see tvpalette.h): vendor object 9.

#include "tvpalette.h"

// The palette's colours (0xRRGGBB).
static const long s_colors[28] = {
    0x000000, 0x848284, 0x840000, 0x848200, 0x008200, 0x008284, 0x000084,
    0x840084, 0x848242, 0x004142, 0x0082ff, 0x004184, 0x4200ff, 0x844100,
    0xffffff, 0xc6c3c6, 0xff0000, 0xffff00, 0x00ff00, 0x00ffff, 0x0000ff,
    0xff00ff, 0xffff84, 0x00ff84, 0x84ffff, 0x8482ff, 0xff0084, 0xff8242
};

void TVColorCell::setColor(long color)
{
    m_color = color;
    setBackgroundColor(QColor((QRgb)color));
}

void TVColorCell::mousePressEvent(QMouseEvent *e)
{
    emit signal_color(m_color);
    QLabel::mousePressEvent(e);
}

TVColorCell::TVColorCell(long color, QWidget *parent)
    : TVFrameLabel(parent, 0, 0)
{
    setColor(color);
}

void TVPalette::initUI()
{
    setFixedSize(240, 30);
    m_current = new TVColorCell(m_color, this);
    m_current->setGeometry(1, 5, 16, 16);
    for (int i = 0; i < 28; i++) {
        TVColorCell *cell = new TVColorCell(s_colors[i], this);
        cell->setGeometry(i % 14 * 15 + 20, i / 14 * 15 + 1, 13, 13);
        connect(cell, SIGNAL(signal_color(long)), this, SLOT(procColorChanged(long)));
    }
}

void TVPalette::setCurrentColor(long color)
{
    m_color = color;
    m_current->setColor(m_color);
    emit signal_color(m_color);
}

void TVPalette::procColorChanged(long color)
{
    setCurrentColor(color);
}

TVPalette::TVPalette(long color, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_color = color;
    initUI();
    setCurrentColor(m_color);
}

TVPalette::TVPalette(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_color = 0;
    initUI();
    setCurrentColor(m_color);
}
