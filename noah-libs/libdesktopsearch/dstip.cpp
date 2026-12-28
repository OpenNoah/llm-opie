// libdesktopsearch.so (np1501): "loading, please wait". np1501/notes/60-system-programs.md
#include <qlayout.h>
#include <qpalette.h>
#include <qpixmap.h>
#include "dstip.h"
#include "dstypemanager.h"
#include "dsfilemanager.h"
#include "dssortscan.h"
#include "listsometype.h"

DSTip::DSTip(int work, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, white);
    setPalette(pal);
    setFixedSize(192, 56);
    setBackgroundPixmap(QPixmap(DS_PICS + "Infoback.png"));

    m_work = work;
    m_label = 0;
    m_label = new QLabel("  " + tr("正在加载文件,请稍候..."), this);
    m_label->setBackgroundOrigin(ParentOrigin);
    m_label->setBackgroundPixmap(*backgroundPixmap());
    QHBoxLayout *lay = new QHBoxLayout(this, 0);
    lay->addWidget(m_label);
    m_timer = 0;
    m_timer = startTimer(100);
}

void DSTip::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        switch (m_work) {
        case SortScan:     ((DSSortScan *)parent())->listType(); break;
        case FileWidget:   ((DSFileManager *)parent())->showListFileWidget(); break;
        case NoTypeWidget: ((DSFileManager *)parent())->showListNoTypeWidget(); break;
        case TypeListFile: ((DSFileManager *)parent())->readTypeListFile(); break;
        case SomeType:     ((DSFileManager *)parent())->clickSomeType(); break;
        case SomeTypeList: ((listSomeType *)parent())->listType(); break;
        }
        close();
    }
    QObject::timerEvent(e);
}

DSTip::~DSTip()
{
    delete m_label;
}
