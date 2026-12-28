#include <qlabel.h>
#include <qlayout.h>
#include <qpe/qpeapplication.h>
#include "photowaiting.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

PHOTOWaiting::PHOTOWaiting(QWidget *parent, const char *name)
    : QDialog(parent, name, true, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(189, 56);
    setFixedSize(189, 56);
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, QRect(64, 97, 189, 56)));
#else
    setGeometry(64, 97, 189, 56);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this, 8);
    label = new QLabel(this);
    label->setTextFormat(RichText);
    label->setText(QString("<font color=\"#FFFFFF\">%1</font>").arg(QObject::tr("Loading Picture...")));
    setBackgroundPixmap(QPixmap("/opt/QtPalmtop/pics/np1000/photo/search1.png"));
    label->setBackgroundOrigin(ParentOrigin);
    label->setBackgroundPixmap(*backgroundPixmap());
    label->installEventFilter(this);
    layout->addWidget(label);
    label->setAlignment(AlignCenter);
}

void PHOTOWaiting::setText(const QString &name)
{
    label->clear();
    label->setText(QString("<font color=\"#FFFFFF\">%1%2</font>").arg(tr("加载:")).arg(name));
}

void PHOTOWaiting::hide()
{
    QDialog::hide();
    label->setText(QString("<font color=\"#FFFFFF\">%1</font>").arg(QObject::tr("Loading Picture...")));
}
