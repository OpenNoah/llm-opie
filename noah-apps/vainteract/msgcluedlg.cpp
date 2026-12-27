#include "msgcluedlg.h"

#include <qfont.h>
#include <qlabel.h>
#include <qlayout.h>

MSGClueDlg::MSGClueDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    label = new QLabel("", this);
    label->setFont(QFont("noah", 12));
    label->setAlignment(AlignCenter);
    label->setBackgroundOrigin(ParentOrigin);
    layout = new QHBoxLayout(this, 0, 0);
    layout->addWidget(label);
    layout->setResizeMode(QLayout::FreeResize);
}

MSGClueDlg::~MSGClueDlg()
{
    if (layout) {
        delete layout;
        layout = 0;
    }
    if (label) {
        delete label;
        label = 0;
    }
}

void MSGClueDlg::setText(const QString &text)
{
    label->setText(text);
}

void MSGClueDlg::setBackgroundPixmap(const QPixmap &pixmap)
{
    QWidget::setBackgroundPixmap(pixmap);
    label->setBackgroundPixmap(pixmap);
}

void MSGClueDlg::keyPressEvent(QKeyEvent *e)
{
    if (e)
        accept();
}
