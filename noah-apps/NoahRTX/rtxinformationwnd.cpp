#include "nk2pub.h"
#include "rtxinformationwnd.h"

#include <qdatetime.h>
#include <string.h>

#include "nk2dateedit.h"
#include "nk2messagebox.h"
#include "noahrtx.h"
#include "rtxheadselector.h"

RTXInformationSet::RTXInformationSet(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

RTXInformationSet::~RTXInformationSet()
{
}

void RTXInformationSet::initUI()
{
    setBackgroundPixmap(rtxLoadPixmap("informationset"));

    QLabel *label = new QLabel(tr("昵 称 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 8, 40, 22);
    m_name = new NK2LineEdit(this);
    m_name->setGeometry(58, 8, 62, 22);
    m_name->setMaxLength(4);
    m_name->setFrame(FALSE);
    m_name->setDefInputMethods(29, 16);

    label = new QLabel(tr("个性签名 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(130, 8, 60, 22);
    m_remark = new NK2LineEdit(this);
    m_remark->setGeometry(197, 8, 103, 22);
    m_remark->setMaxLength(8);
    m_remark->setFrame(FALSE);
    m_remark->setDefInputMethods(29, 16);

    label = new QLabel(tr("学 校 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 38, 40, 22);
    m_university = new NK2LineEdit(this);
    m_university->setGeometry(58, 38, 242, 22);
    m_university->setMaxLength(8);
    m_university->setFrame(FALSE);
    m_university->setDefInputMethods(29, 16);

    label = new QLabel(tr("爱 好:"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 68, 40, 22);
    m_interest = new NK2LineEdit(this);
    m_interest->setGeometry(58, 68, 242, 22);
    m_interest->setMaxLength(8);
    m_interest->setFrame(FALSE);
    m_interest->setDefInputMethods(29, 16);

    label = new QLabel(tr("性 别 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 98, 40, 22);
    m_sex = new QComboBox(this);
    m_sex->setGeometry(58, 98, 50, 22);
    m_sex->insertItem(tr("男"));
    m_sex->insertItem(tr("女"));

    label = new QLabel(tr("生 日 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 128, 40, 22);
    m_birthday = new NK2DateEdit(this);
    m_birthday->setGeometry(58, 128, 100, 18);
    connect(m_birthday, SIGNAL(dateChanged(const QString &)), this, SLOT(procDateChanged()));
    m_birthday->setFrame(FALSE);

    label = new QLabel(tr("年 龄 :"), this);
    PARENT_BACKGROUND(label, this)
    label->setGeometry(10, 158, 40, 22);
    m_age = new NK2LineEdit(this);
    m_age->setGeometry(58, 158, 100, 20);
    m_age->setReadOnly(TRUE);
    m_age->setFrame(FALSE);

    m_face = new QLabel(this);
    m_face->setAlignment(AlignCenter);
    m_face->setScaledContents(TRUE);
    PARENT_BACKGROUND(m_face, this)
    m_face->setGeometry(229, 98, 60, 53);

    QPushButton *button = new QPushButton(tr("更改头像"), this);
    button->setGeometry(230, 156, 60, 22);
    connect(button, SIGNAL(clicked()), this, SLOT(procChangeHead()));
    loadData();
}

void RTXInformationSet::loadData()
{
    m_name->setText(GBK_QSTRING(g_selfInfo.name));
    m_university->setText(GBK_QSTRING(g_selfInfo.university));
    m_interest->setText(GBK_QSTRING(g_selfInfo.interest));
    m_sex->setCurrentItem(g_selfInfo.sex);
    m_remark->setText(GBK_QSTRING(g_selfInfo.remark));
    setHead(g_selfInfo.head);
    m_birthday->setDate(g_selfInfo.year, g_selfInfo.month, g_selfInfo.day);
}

// The fields take 4 or 8 characters: they fit
int RTXInformationSet::saveData()
{
    if (m_name->text() == "") {
        NK2MessageBox::warning(this, "", tr("昵称不能为空"));
        return 0;
    }
    g_selfInfo.sex = m_sex->currentItem();
    g_selfInfo.head = m_head;
    g_selfInfo.year = m_birthday->year();
    g_selfInfo.month = m_birthday->month();
    g_selfInfo.day = m_birthday->day();
    strcpy(g_selfInfo.name, GBK_CSTRING(m_name->text()));
    strcpy(g_selfInfo.university, GBK_CSTRING(m_university->text()));
    strcpy(g_selfInfo.interest, GBK_CSTRING(m_interest->text()));
    strcpy(g_selfInfo.remark, GBK_CSTRING(m_remark->text()));
    return 1;
}

void RTXInformationSet::setHead(int head)
{
    m_head = head;
    QImage img = rtxFaceImage(head);
    QPixmap pm;
    pm.convertFromImage(img);
    m_face->setPixmap(pm);
}

void RTXInformationSet::procChangeHead()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    int head = RTXHeadSelector::select(m_head, this);
    if (head != -1)
        setHead(head);
}

void RTXInformationSet::procDateChanged()
{
    QDate now = QDate::currentDate();
    int age = now.year() - m_birthday->year();
    if (age < 0)
        m_age->setText("-");
    else
        m_age->setText(QString::number(age));
}

RTXInformationWnd::RTXInformationWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, "RTXInformationWnd", 1, TRUE)
{
    initUI();
}

RTXInformationWnd::~RTXInformationWnd()
{
}

void RTXInformationWnd::initUI()
{
    setCaption(tr("用户信息"));
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    setFixedSize(320, 240);
    m_set = new RTXInformationSet(this);
    m_set->setGeometry(3, 0, 313, 191);
    m_ok = new QPushButton(tr("确定"), this);
    m_cancel = new QPushButton(tr("取消"), this);
    m_ok->setGeometry(80, 190, 50, 23);
    m_cancel->setGeometry(180, 190, 50, 23);
    if (backgroundPixmap()) {
        m_ok->setBackgroundPixmap(*backgroundPixmap());
        m_ok->setBackgroundOrigin(ParentOrigin);
        m_cancel->setBackgroundPixmap(*backgroundPixmap());
        m_cancel->setBackgroundOrigin(ParentOrigin);
    }
    connect(m_ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
}

void RTXInformationWnd::procOkClicked()
{
    if (m_set->saveData())
        accept();
}
