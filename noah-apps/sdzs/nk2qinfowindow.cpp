// NK2QInfoWindow (see nk2qinfowindow.h).

#include "nk2qinfowindow.h"
#include <qaccel.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qvbox.h>

NK2QInfoWindow::NK2QInfoWindow(const char *text, QWidget *parent, const char *name)
    : NMQDialog(parent, name, TRUE, WType_TopLevel | WStyle_Dialog, true)
{
    setFixedSize(250, 120);
    setCaption(tr("注意：请记录以下信息"));
    QVBox *buttons = new QVBox(this);
    QMultiLineEdit *edit = new QMultiLineEdit(this);
    edit->setFrameStyle(QFrame::NoFrame);
    QString s(text);
    s.replace(QRegExp("-"), " - ");
    edit->setText(s);
    edit->setReadOnly(true);
    edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    QPushButton *ok = new QPushButton(tr("确定"), buttons);
    connect(ok, SIGNAL(clicked()), this, SLOT(accept()));
    ok->setFixedSize(60, 26);
    QLabel *label = new QLabel(tr("信息保存在: \\本地磁盘\\注册信息.txt"), this);
    QFont f(font());
    f.setPointSize(12);
    label->setFont(f);
    QPalette pal(label->palette());
    pal.setColor(QColorGroup::Foreground, QColor(255, 0, 0));
    label->setPalette(pal);
    label->setFixedHeight(26);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(accept()));
    accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(reject()));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(edit);
    layout->addWidget(buttons);
    layout->addWidget(label);
}
