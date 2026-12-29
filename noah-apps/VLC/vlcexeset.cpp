/* vlcexeset.cpp: vlcExeSet, the choice of the pictures. See vlcexeset.h. */

#include "vlcexeset.h"
#include "vlcdata.h"
#include "vlctablabel.h"
#include "vlcdefs.h"
#include "vldeps.h"
#include "nk2messagebox.h"
#include "vlcrypt.h"
#include <qaccel.h>
#include <qgroupbox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <stdio.h>
#include <stdlib.h>

extern QString PICS_PATH;      /* vlfile.cpp */

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */

void vlcExeSet::choiceRadio(int no)
{
    m_group.setButton(no);
}

void vlcExeSet::btnClickOk()
{
    i_bitmap_type = m_group.id(m_group.selected());
    accept();
}

vlcExeSet::~vlcExeSet()
{
}

/* Nobody calls it; name ours. A test of vlEncrypt and vlDerypt: encrypts test.bin on the user's disk into
 * vlccanvasview.bin and decrypts that again into vlccanvasview_de.bin. (The vendor's quirk: after an error the
 * malloc'd buffer goes to operator delete.) */
void vlcExeSet::testEncrypt()
{
    FILE* fp = fopen("/mnt/UsrDisk/test.bin", "rb");
    if (!fp) {
        NK2MessageBox::warning(0, "", tr("\xb6\xc1\xce\xc4\xbc\xfe\xb4\xed\xce\xf3"), QString::null, QString::null, QString::null);   /* 读文件错误 */
        return;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    rewind(fp);
    uchar* buf = (uchar*)malloc(size + 1);
    for (uint i = 0; i < size + 1; i++)
        buf[i] = 0;
    fread(buf, size, 1, fp);
    fclose(fp);
    uchar key = vlEncrypt(buf, size);
    if (!key) {
        NK2MessageBox::warning(0, "", tr("\xbc\xd3\xc3\xdc\xb4\xed\xce\xf3"), QString::null, QString::null, QString::null);   /* 加密错误 */
        delete buf;
        return;
    }
    fp = fopen("/mnt/UsrDisk/vlccanvasview.bin", "wb");
    if (!fp) {
        NK2MessageBox::warning(0, "", tr("\xbc\xd3\xc3\xdc\xba\xf3\xd0\xb4\xc8\xeb\xb4\xed\xce\xf3"), QString::null, QString::null, QString::null);   /* 加密后写入错误 */
        delete buf;
        return;
    }
    fwrite(buf, size, 1, fp);
    fclose(fp);
    fp = fopen("/mnt/UsrDisk/vlccanvasview_de.bin", "wb");
    if (!fp) {
        NK2MessageBox::warning(0, "", tr("\xbd\xe2\xc3\xdc\xba\xf3\xd0\xb4\xc8\xeb\xb4\xed\xce\xf3"), QString::null, QString::null, QString::null);   /* 解密后写入错误 */
        delete buf;
        return;
    }
    vlDerypt(buf, size, key);
    fwrite(buf, size, 1, fp);
    fclose(fp);
    free(buf);
    NK2MessageBox::warning(0, "", tr("^-^-^-^\xb3\xc9\xb9\xa6\xc1\xcb^-^-^-^"), QString::null, QString::null, QString::null);   /* 成功了 */
}

vlcExeSet::vlcExeSet(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    QPixmap white, shaded;
    setFixedSize(240, 150);
    setCaption(tr("\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3"));   /* 实验设置 */
    m_box = new QGroupBox(tr("\xcd\xbc\xcf\xf3\xc9\xe8\xd6\xc3"), this);   /* 图象设置 */
    m_box->setGeometry(5, 2, width() - 10, 115);
    m_white = new QRadioButton(tr("\xba\xda\xb0\xd7\xcc\xf9\xcd\xbc"), m_box);   /* 黑白贴图 */
    m_white->move(10, 20);
    m_shaded = new QRadioButton(tr("\xb9\xe2\xd3\xb0\xcc\xf9\xcd\xbc"), m_box);   /* 光影贴图 */
    m_shaded->move(110, 20);
    m_group.insert(m_white);
    m_group.insert(m_shaded);
    m_group.setButton(i_bitmap_type);
    white.load(PICS_PATH + "res/white/sb500.bmp");
    m_whitePic = new vlcTabLabel("", white.width(), white.height(), 0, 12, this);
    m_whitePic->setPixmap(white);
    m_whitePic->move(m_white->x() + (m_white->width() - white.width()) / 2, m_white->y() + m_white->height());
    shaded.load(PICS_PATH + "res/sb500.bmp");
    m_shadedPic = new vlcTabLabel("", shaded.width(), shaded.height(), 1, 12, this);
    m_shadedPic->setPixmap(shaded);
    m_shadedPic->move(m_shaded->x() + (m_shaded->width() - shaded.width()) / 2, m_shaded->y() + m_shaded->height());
    connect(m_whitePic, SIGNAL(labelPlace (int)), this, SLOT(choiceRadio(int)));
    connect(m_shadedPic, SIGNAL(labelPlace (int)), this, SLOT(choiceRadio(int)));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 6, height() - 30, width() / 6, m_ok->height());
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 3 * 2, height() - 30, width() / 6, m_cancel->height());
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* a = new QAccel(this);
    a->connectItem(a->insertItem(Key_Enter), this, SLOT(btnClickOk()));
    a->connectItem(a->insertItem(Key_Escape), this, SLOT(reject()));
}
