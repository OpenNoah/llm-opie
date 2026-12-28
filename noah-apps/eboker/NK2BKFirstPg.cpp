#include <stdlib.h>
#include <qdialog.h>
#include <qfontmetrics.h>
#include <qiconset.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlistview.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include "NK2BKAboutMe.h"
#include "NK2BKDiary.h"
#include "NK2BKFirstPg.h"
#include "NK2BoKeEditor.h"
#include <qfile.h>

NK2BKFirstPg::NK2BKFirstPg(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    creatChildWidget();
    listAllRecord();
    connect(m_editBtn, SIGNAL(clicked()), this, SLOT(toNK2BoKeEditMe()));
    connect(m_addBtn, SIGNAL(clicked()), this, SLOT(toNK2BoKeNewRecord()));
    connect(m_list, SIGNAL(clicked( QListViewItem * )), this, SLOT(toNK2BoKeScanRecord(QListViewItem *)));
    connect(m_list, SIGNAL(returnPressed( QListViewItem * )), this, SLOT(toNK2BoKeScanRecord(QListViewItem *)));
    connect(this, SIGNAL(DataBaseChaged()), this, SLOT(listAllRecord()));
    m_list->setFocus();
    setFocusProxy(m_list);
}

void NK2BKFirstPg::creatChildWidget()
{
    m_aboutTitle = new QLabel(" " + tr("关于我"), this);
    m_aboutTitle->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_2_1.png"));
    m_aboutTitle->setFixedSize(82, 21);
    m_editBack = new QLabel(this);
    m_editBack->setFixedHeight(19);
    m_editBtn = new QPushButton(QIconSet(QPixmap(BOKE_PIC + "edit.png")), tr("编辑"), m_editBack);
    m_editBtn->setFlat(TRUE);
    m_editBtn->setFixedSize(55, 19);
    m_picture = new QLabel(this);
    m_picture->setFixedSize(82, 88);
    m_nickname = new QLabel(tr("昵称："), this);
    m_nickname->setFixedWidth(82);
    m_level = new QLabel(tr("级别："), this);
    toShowFAMInfo();
    m_aboutLayout = new QVBoxLayout();
    m_aboutLayout->setAlignment(AlignTop);
    m_aboutLayout->addWidget(m_aboutTitle);
    m_aboutLayout->addWidget(m_editBack);
    m_aboutLayout->addWidget(m_picture);
    m_aboutLayout->addWidget(m_nickname);
    m_aboutLayout->addWidget(m_level);

    m_diaryTitle = new QLabel(" " + tr("最近日志"), this);
    m_diaryTitle->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_2_2.png"));
#ifdef NOAH_HOST_RESIZE
    m_diaryTitle->setMinimumWidth(236);
    m_diaryTitle->setFixedHeight(21);
#else
    m_diaryTitle->setFixedSize(236, 21);
#endif
    m_addBack = new QLabel(this);
    m_addBack->setFixedHeight(19);
    m_addBtn = new QPushButton(QIconSet(QPixmap(BOKE_PIC + "add.png")), tr("添加"), m_addBack);
    m_addBtn->setFlat(TRUE);
    m_addBtn->setFixedSize(55, 19);
    m_list = new QListView(this);
    m_list->setAllColumnsShowFocus(TRUE);
    m_list->addColumn(tr("标题"));
    m_list->addColumn(tr("发布日期"));
    m_list->setShowSortIndicator(TRUE);
    m_list->setColumnWidthMode(0, QListView::Manual);
    m_list->setColumnWidthMode(1, QListView::Manual);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setVScrollBarMode(QScrollView::AlwaysOn);
    m_diaryLayout = new QVBoxLayout();
    m_diaryLayout->addWidget(m_diaryTitle);
    m_diaryLayout->addWidget(m_addBack);
    m_diaryLayout->addWidget(m_list);
#ifdef NOAH_HOST_RESIZE
#else
    m_diaryLayout->setAlignment(AlignTop);
#endif

    m_layout = new QHBoxLayout(this);
    m_layout->addLayout(m_aboutLayout);
    m_layout->addLayout(m_diaryLayout);
#ifdef NOAH_HOST_RESIZE
#else
    m_layout->setAlignment(AlignLeft);
#endif
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(52, 99, 199));
    m_aboutTitle->setPalette(pal);
    m_diaryTitle->setPalette(pal);
}

void NK2BKFirstPg::toShowFAMInfo()
{
    QValueList<PimRecordCell> record = NK2BKAboutMe::ReadRecordData();
    QString nickname = record[1].getValue();
    QValueList<int> list = NK2BKDiary::getRecordNoList();
    int count = list.count();
    QString level;
    for (int i = 9; i >= 0; i--) {
        if (count >= BKLevelCount[i]) {
            level = tr(BKLevel[i].latin1());
            break;
        }
    }
    QPixmap pixmap;
    pixmap.convertFromImage(m_ImageFP);
    m_picture->setPixmap(pixmap);
    QFontMetrics fm(QFont("times", 12));
    int w = m_nickname->width() - fm.width(tr("昵称：")) - 2;
    if (fm.width(nickname) > w) {
        int i = 1;
        while (fm.width(nickname, i) <= w)
            i++;
        nickname = nickname.left(i - 1);
    }
    QString nameText = tr("昵称：") + nickname;
    m_nickname->setText(nameText);
    QString levelText = tr("级别：") + level;
    m_level->setText(levelText);
}

void NK2BKFirstPg::toNK2BoKeNewRecord()
{
    QValueList<PimRecordCell> record;
    NK2BoKeEditor dlg(record, this, 0, TRUE, 0, TRUE);
    dlg.showMaximized();
    dlg.exec(FALSE);
    if (dlg.result() == QDialog::Accepted) {
        QValueList<PimRecordCell> edited = dlg.get_PimRecord();
        dlg.SaveBoKeRecord(-1, edited);
        emit DataBaseChaged();
    }
}

void NK2BKFirstPg::toNK2BoKeScanRecord(QListViewItem *item)
{
    if (item) {
        unsigned long id = item->text(3).toUInt();
        QValueList<PimRecordCell> record = NK2BKDiary::ReadRecordData(id);
        NK2BoKeEditor dlg(record, this, 0, TRUE, 0, TRUE);
        dlg.move(0, 0);
        dlg.showMaximized();
        dlg.exec(FALSE);
        if (dlg.result() == QDialog::Accepted) {
            QValueList<PimRecordCell> edited = dlg.get_PimRecord();
            dlg.SaveBoKeRecord(id, edited);
            emit DataBaseChaged();
        }
    }
}

void NK2BKFirstPg::listAllRecord()
{
    QValueList<int> list = NK2BKDiary::getRecordNoList();
    m_list->clear();
    if (list.count() != 0) {
        NK2BoKeListShow(list);
        m_list->setSorting(1, FALSE);
        m_list->setFocus();
        m_list->setCurrentItem(m_list->firstChild());
    }
}

void NK2BKFirstPg::NK2BoKeListShow(const QValueList<int> &list)
{
    uint n = list.count();
    m_list->clear();
    if (n == 0)
        return;
    for (uint i = 0; i < n; i++)
        showOneRecordTitle(list[i]);
    m_list->setCurrentItem(m_list->firstChild());
}

void NK2BKFirstPg::showOneRecordTitle(unsigned long id)
{
    QStringList data = NK2BKDiary::getCurRecordData(id);
    QListViewItem *item = new QListViewItem(m_list);
    item->setText(0, data[2]);
    item->setText(1, data[0]);
    item->setText(3, QString::number(id));
}

NK2BKFirstPg::~NK2BKFirstPg()
{
    if (m_aboutLayout) {
        delete m_aboutLayout;
        m_aboutLayout = 0;
    }
}

void NK2BKFirstPg::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QWidget::resizeEvent(e);
    int w = m_list->width();
    int w0 = w * 7 / 12;
    m_list->setColumnWidth(0, w0);
    m_list->setColumnWidth(1, w - w0 - 20);
}

void NK2BKFirstPg::toNK2BoKeEditMe()
{
    emit toBoKeAboutMe();
}
