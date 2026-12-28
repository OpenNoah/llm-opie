// EditPane: the scrolling view around the formula (libAskEdit.so).
#include "editpane.h"
#include "askeditconst.h"
#include "inputcolor.h"
#include "inputhandle.h"
#include "mycanvas.h"

EditPane::EditPane(QWidget *parent, const char *name, WFlags f)
    : QScrollView(parent, name, f)
{
    initUI();
}

EditPane::~EditPane()
{
}

void EditPane::initUI()
{
    viewport()->setBackgroundColor(InputColor_background);
    handle = 0;
    canvas = new MyCanvas(viewport());
    addChild(canvas);
    resizeCanvas(CANVAS_MINI_WIDTH, CANVAS_MINI_HEIGHT);
    connect(canvas, SIGNAL(keyEnterPressed()), this, SIGNAL(keyEnterPressed()));
    connect(canvas, SIGNAL(keyEscPressed()), this, SIGNAL(keyEscPressed()));
}

InputHandle *EditPane::getHandle()
{
    return canvas->getHandle();
}

void EditPane::setHandle(InputHandle *handle)
{
    this->handle = handle;
    canvas->setHandle(handle);
}

void EditPane::repaintCanvas()
{
    canvas->repaint(0, 0, canvas->width(), canvas->height());
}

void EditPane::focusInEvent(QFocusEvent *e)
{
    if (!e)
        return;
    QWidget::focusInEvent(e);
    canvas->setFocus();
}

void EditPane::doDelete()
{
    canvas->execDelete(handle->getCurrentBox(), Key_BackSpace);
}

void EditPane::resizeCanvas(long width, long height)
{
    canvas->resize(width + CANVAS_MARGIN_SIZE * 2, height + CANVAS_MARGIN_SIZE * 2);
}
