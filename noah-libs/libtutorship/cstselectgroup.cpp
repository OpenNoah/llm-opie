// CSTSelectGroup: boxes for the letters of a choice (libtutorship.so).
#include "cstselectgroup.h"

#include <qlayout.h>
#include <qpixmap.h>
#include <qregexp.h>

CSTSelectGroup::CSTSelectGroup(int n, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    QPixmap back(size());
    back.fill(parentWidget(), pos());
    setBackgroundPixmap(back);
    count = n;
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setMargin(1);
    boxes.setAutoDelete(true);
    char c = 'A';
    for (int i = 0; i < count; i++, c++) {
        QCheckBox *b = new QCheckBox(QString(" %1 ").arg(c), this);
        b->setFixedWidth(40);
        b->setBackgroundOrigin(ParentOrigin);
        b->setBackgroundPixmap(back);
        boxes.append(b);
        layout->addWidget(b);
        layout->addStretch(20);
    }
}

QString CSTSelectGroup::result()
{
    QString s;
    for (int i = 0; i < count; i++) {
        if (boxes.at(i)->isChecked())
            s = s + boxes.at(i)->text();
    }
    s.replace(QRegExp(" "), QString::null);
    return s;
}

void CSTSelectGroup::setValue(QString &value)
{
    QString s = value.upper();
    for (int i = 0; i < count; i++) {
        int pos = s.find(boxes.at(i)->text().stripWhiteSpace());
        boxes.at(i)->setChecked(pos >= 0);
    }
}
