#ifndef TVPALETTE_H
#define TVPALETTE_H

// TVPalette: the font colour chooser (240x30): the current colour on the left and 28
// colour cells in two rows of 14. A click on a cell makes its colour current and emits
// signal_color.

#include "tvframelabel.h"

class TVColorCell : public TVFrameLabel
{
    Q_OBJECT
public:
    TVColorCell(long color, QWidget *parent);

    void setColor(long color);

signals:
    void signal_color(long color);

protected:
    virtual void mousePressEvent(QMouseEvent *e);

private:
    long m_color;           // 0xRRGGBB
};

class TVPalette : public QWidget
{
    Q_OBJECT
public:
    TVPalette(long color, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    TVPalette(QWidget *parent = 0, const char *name = 0, WFlags f = 0);

    void setCurrentColor(long color);

public slots:
    void procColorChanged(long color);

signals:
    void signal_color(long color);

protected:
    void initUI();

private:
    TVColorCell *m_current;
    long         m_color;
};

#endif
