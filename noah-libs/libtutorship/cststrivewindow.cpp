// CSTStriveWindow: the message at the end of the exercises (libtutorship.so). Nothing uses it.
#include "cststrivewindow.h"

#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qvbox.h>

#include <qpeapplication.h>

#include "cmoviescreen.h"
#include "tutorship.h"

CSTStriveWindow::CSTStriveWindow()
    : NMQDialog(0, 0, true)
{
    qDebug("class CSTStriveWindow: CSTStriveWindow() In");
    clearWFlags(WStyle_Minimize);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    QWidget::setCaption(tr("练习结束"));
    resize(240, 120);
    QVBoxLayout *layout = new QVBoxLayout(this);
    QVBox *box = new QVBox(this);
    layout->addWidget(box);
    QHBox *top = new QHBox(box);
    new CMovieScreen(ST_ICONPATH + "STRIVE.gif", top);
    QLabel *label = new QLabel(tr("练习结束，请继续努力"), top);
    label->setFixedWidth(150);
    QPushButton *ok = new QPushButton(tr("确定"), box);
    ok->setFixedWidth(60);
    connect(ok, SIGNAL(clicked()), this, SLOT(close()));
    qDebug("class CSTStriveWindow: CSTStriveWindow() Out");
}
