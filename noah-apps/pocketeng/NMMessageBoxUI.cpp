#include "NMMessageBoxUI.h"

#include <qlabel.h>

struct NMMessageBoxUIPrivate
{
    QLabel *label;
};

NMMessageBoxUI::NMMessageBoxUI()
    : NMFullscreenDialog(0, 0, TRUE, WStyle_Customize | WType_TopLevel)
{
    setBackgroundColor(QColor(Qt::white));
    d = new NMMessageBoxUIPrivate;
    d->label = new QLabel(this);
    d->label->setBackgroundColor(QColor(Qt::blue));
    d->label->setText(tr("删除中，请稍候········"));
    d->label->setAlignment(Qt::AlignCenter);
    d->label->move(0, 0);
    d->label->setAutoResize(TRUE);
    d->label->setFont(QFont("helvetica", 18, QFont::Normal));
    int w = d->label->width();
    int h = d->label->height();
    setGeometry((width() - w) / 2, (height() - h) / 2, w + 10, h + 10);
}

NMMessageBoxUI::~NMMessageBoxUI()
{
    if (d)
        delete d;
}

bool NMMessageBoxUI::event(QEvent *e)
{
    return NMQDialog::event(e);
}
