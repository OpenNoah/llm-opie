#include "vtitlebar.h"
#include <qpainter.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>

struct TITLEBUTTON
{
    TITLEPIX_IND index;
    TITLEBTNSTATE state;
    int x, y, width, height;
    char normal[25];
    char pressed[25];
};

static TITLEBUTTON buttons[] = {
    { TitleClose, TitleNormal, 0, 0, 17, 17, "closebtn.png", "closebtn.png" },
};

VTitleBar::VTitleBar(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    hidden = false;
}

VTitleBar::~VTitleBar()
{
}

void VTitleBar::setProBarSkin(QString path)
{
    skinPath = path;
}

void VTitleBar::paintEvent(QPaintEvent *)
{
    repaintbtn();
}

void VTitleBar::repaintbtn()
{
    for (int i = 0; i < TITLEPIXS; i++)
        redrawbtn((TITLEPIX_IND)i, buttons[i].state);
}

void VTitleBar::redrawbtn(TITLEPIX_IND index, TITLEBTNSTATE state)
{
    if (index >= TITLEPIXS || hidden)
        return;
    QString file = skinPath;
    switch (state) {
    case TitleNormal:
        file += QString(buttons[index].normal);
        break;
    case TitlePressed:
        file += QString(buttons[index].pressed);
        break;
    }
    int x = buttons[index].x;
    int y = buttons[index].y;
    QPixmap pixmap(file);
    QPainter p(this);
    p.drawPixmap(QPoint(x, y), pixmap);
}

void VTitleBar::show()
{
    hidden = false;
    QWidget::show();
}

void VTitleBar::hide()
{
    hidden = true;
    QWidget::hide();
}

void VTitleBar::mousePressEvent(QMouseEvent *)
{
}

void VTitleBar::mouseReleaseEvent(QMouseEvent *e)
{
    TITLEPIX_IND index = calcPixmapIndex(e->x(), e->y());
    if (index == TITLEPIXS)
        return;
    switch (index) {
    case TitleClose:
        emit clickCloseBtn();
        break;
    }
}

TITLEPIX_IND VTitleBar::calcPixmapIndex(int x, int y)
{
    for (int i = 0; i < TITLEPIXS; i++) {
        if (buttons[i].state == 3 || buttons[i].state == 4)
            continue;
        int left = buttons[i].x;
        int top = buttons[i].y;
        int w = buttons[i].width;
        int h = buttons[i].height;
        if (x > left && x < left + w && y > top && y < top + h)
            return (TITLEPIX_IND)i;
    }
    return TITLEPIXS;
}
