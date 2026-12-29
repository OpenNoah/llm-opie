// Dialog: fill a part of the table with one value; the table item that goes with it.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qbrush.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qvbuttongroup.h>

#include "dmsstatputinsettingdlg.h"
#include "myqtable.h"
#include "nmqdialog.h"

DMSStatPutinSettingDlg::DMSStatPutinSettingDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, true, f, true)
{
    m_210 = 0;
    initUI();
}

void DMSStatPutinSettingDlg::initUI()
{
    setFont(QFont("times", 14, 50));
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("导入选项"));
    QBoxLayout *layout = new QVBoxLayout(this);
    QVButtonGroup *group = new QVButtonGroup(this);
    layout->addWidget(group);
    connect(group, SIGNAL(clicked(int)), this, SLOT(groupClicked(int)));
    QRadioButton *radioButton = new QRadioButton(group);
    radioButton->setText(tr("从程序数据导入"));
    radioButton->setChecked(true);
    radioButton = new QRadioButton(group);
    radioButton->setText(tr("从文件导入"));
    QHBox *hBox = new QHBox(this);
    layout->addWidget(hBox);
    QPushButton *btn = new QPushButton(tr("确定"), hBox);
    connect(btn, SIGNAL(clicked()), this, SLOT(accept()));
    btn = new QPushButton(tr("取消"), hBox);
    connect(btn, SIGNAL(clicked()), this, SLOT(reject()));
}

DMSStatPutinSettingDlg::~DMSStatPutinSettingDlg()
{
}

void DMSStatPutinSettingDlg::groupClicked(int n)
{
    m_210 = n;
}

DMSNumTableItem::DMSNumTableItem(MyQTable *qTable, MyQTableItem::EditType editType, const QString &str, const QPixmap &pixmap)
    : MyQTableItem(qTable, editType, str, pixmap)
{
}

void DMSNumTableItem::paint(QPainter *painter, const QColorGroup &colorGroup, const QRect &rect, bool selected)
{
    painter->fillRect(0, 0, rect.width(), rect.height(),
                      selected ? colorGroup.brush(QColorGroup::Highlight) : colorGroup.brush(QColorGroup::Base));
    int w = rect.width();
    int h = rect.height();
    QPixmap pix(pixmap());
    int x = 0;
    if (!pix.isNull()) {
        painter->drawPixmap(0, (rect.height() - pix.height()) / 2, pix);
        x = pix.width() + 2;
    }
    if (selected)
        painter->setPen(colorGroup.highlightedText());
    else
        painter->setPen(colorGroup.text());
    if (m_52.m_0 >= 0) {
        painter->fillRect(0, 0, rect.width(), rect.height(), QBrush(Qt::darkBlue));
        painter->setPen(Qt::white);
    }
    painter->drawText(x + 2, 0, w - x - 4, h, wordWrap() ? (alignment() | WordBreak) : alignment(), text());
}

DMSNumTableItem::DMSNumTableItem(MyQTable *qTable, MyQTableItem::EditType editType, const QString &str)
    : MyQTableItem(qTable, editType, str)
{
}

DMSNumTableItem::~DMSNumTableItem()
{
}

QWidget*DMSNumTableItem::createEditor() const
{
    return MyQTableItem::createEditor();
}
