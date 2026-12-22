// TVFrameLabel (see tvframelabel.h): vendor object 8.

#include "tvframelabel.h"
#include <qpainter.h>

void TVFrameLabel::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.setPen(colorGroup().foreground());
    p.drawRect(0, 0, width(), height());
    QLabel::paintEvent(e);
}

TVFrameLabel::TVFrameLabel(const QString &text, QWidget *parent, const char *name, WFlags f)
    : QLabel(text, parent, name, f)
{
}

TVFrameLabel::TVFrameLabel(QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
}
