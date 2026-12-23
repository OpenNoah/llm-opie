/* vlmbackpixmapset.cpp: vlmBackPixmapSet: the 设置底图 dialog, see vlmbackpixmapset.h. */

#include "vlmbackpixmapset.h"
#include "nk2dialog.h"
#include <qstring.h>
#include "vlnmfilebrowser.h"
#include <qbuttongroup.h>
#include <qfileinfo.h>
#include <qgroupbox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>

extern QString VLM_PICTURE_DIR;     /* vlfree.cpp */

/* @0x487c70 */
int vlmBackPixmapSet::getType()
{
    return m_i236;
}

/* @0x487c7c */
void vlmBackPixmapSet::choiceType(int a1)
{
    m_i236 = a1+1;
}

/* @0x487c88 */
QString vlmBackPixmapSet::getFileName()
{
    return m_s244;
}

/* @0x488cac */
void vlmBackPixmapSet::endOpenFile()
{
    if (m_browser508->result() != 1)
        return;
    m_s244 = ((NMFileItem*)m_browser508->selectedItem())->getFilePath();
    QString s(m_s244);
    if (s.left(12) == "/mnt/UsrDisk")
        s.replace(0, 12, tr("\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc"));   /* 本地磁盘 */
    else if (s.left(8) == "/mnt/mmc")
        s.replace(0, 8, tr("\xb4\xe6\xb4\xa2\xbf\xa8"));   /* 存储卡 */
    m_edit240->setText(s);
}

/* @0x489180 */
void vlmBackPixmapSet::choiceFile()
{
    if (m_browser508 == 0) {
        m_browser508 = new NMFileBrowser(this, 0, 1);
        m_browser508->setFixedSize(320, 214);
        connect(m_browser508, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
        m_browser508->setMultiSelection(0);
        m_browser508->changeCaption(tr("\xb5\xd7\xcd\xbc\xc9\xe8\xd6\xc3"));   /* 底图设置 */
        m_browser508->setDir(VLM_PICTURE_DIR);
        m_browser508->setNameFilter("*.bmp;*.png;*.jpg");
    }
    m_browser508->show();
}

/* @0x4895ac */
vlmBackPixmapSet::~vlmBackPixmapSet()
{
}

/* @0x489834 */
vlmBackPixmapSet::vlmBackPixmapSet(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, 1)
{
    m_i236 = 2;
    setCaption(tr("\xc9\xe8\xd6\xc3\xb5\xd7\xcd\xbc"));   /* 设置底图 */
    setFixedSize(320, 214);
    move(0, 0);
    QLabel* label1 = new QLabel(tr("\xb5\xd7\xcd\xbc\xce\xc4\xbc\xfe:"), this);   /* 底图文件: */
    label1->setGeometry(10, 10, 100, 20);
    m_edit240 = new QLineEdit(this);
    m_edit240->setGeometry(20, 40, 255, 20);
    m_edit240->setFocus();
    m_edit240->setReadOnly(true);
    m_button248 = new QPushButton(this);
    m_button248->setText(tr("\xe4\xaf\xc0\xc0"));   /* 浏览 */
    m_button248->setGeometry(278, 38, 40, 24);
    connect(m_button248, SIGNAL(released ()), this, SLOT(choiceFile()));
    m_groupBox504 = new QGroupBox(tr("\xbb\xe6\xcd\xbc\xb7\xbd\xca\xbd"), this);   /* 绘图方式 */
    m_groupBox504->setGeometry(80, 70, 160, 90);
    QRadioButton* radio2 = new QRadioButton(tr("\xd7\xf3\xc9\xcf\xb6\xd4\xc6\xeb"), m_groupBox504);   /* 左上对齐 */
    radio2->setGeometry(10, 20, 80, 18);
    m_group260.insert(radio2);
    QRadioButton* radio3 = new QRadioButton(tr("\xbe\xd3\xd6\xd0"), m_groupBox504);   /* 居中 */
    radio3->setGeometry(10, 40, 80, 18);
    m_group260.insert(radio3);
    QRadioButton* radio4 = new QRadioButton(tr("\xc0\xad\xc9\xec"), m_groupBox504);   /* 拉伸 */
    radio4->setGeometry(10, 60, 80, 18);
    m_group260.insert(radio4);
    m_group260.setButton(1);
    connect(&m_group260, SIGNAL(released (int)), this, SLOT(choiceType(int)));
    m_button252 = new QPushButton(this);
    m_button252->setText(tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    m_button252->setGeometry(80, 170, 58, 24);
    connect(m_button252, SIGNAL(released ()), this, SLOT(accept()));
    m_button256 = new QPushButton(this);
    m_button256->setText(tr("\xc8\xa1\xcf\xfb"));   /* 取消 */
    m_button256->setGeometry(200, 170, 58, 24);
    connect(m_button256, SIGNAL(released ()), this, SLOT(close()));
    m_s244 = "";
    m_browser508 = 0;
}
