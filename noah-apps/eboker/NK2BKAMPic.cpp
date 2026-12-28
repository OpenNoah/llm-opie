#include <stdlib.h>
#include <qfileinfo.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <nmfilebrowser.h>
#include "NK2BKAMPic.h"
#include "nkbbutton.h"

NK2BKAMPic::NK2BKAMPic(const QString &pic, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_file = pic;
    m_title = new QLabel(" " + tr("我的头像"), this);
    m_title->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_2_1.png"));
    m_title->setFixedHeight(21);
    m_picture = new QLabel(this);
    m_picture->setFixedSize(82, 88);
    QPixmap pixmap;
    pixmap.convertFromImage(m_ImageAM);
    m_picture->setPixmap(pixmap);
    m_changeBtn = new NKBButton(BOKE_PIC + "bt_4.png", BOKE_PIC + "bt_4_clk.png", BOKE_PIC + "bt_4.png",
                                tr("更改头像"), this);
    m_changeBtn->setFixedHeight(19);
    m_defaultBtn = new NKBButton(BOKE_PIC + "bt_4.png", BOKE_PIC + "bt_4_clk.png", BOKE_PIC + "bt_4.png",
                                 tr("默认头像"), this);
    m_defaultBtn->setFixedHeight(19);
    m_layout = new QVBoxLayout(this, 0, 0);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_title);
    m_layout->addWidget(m_picture);
    m_layout->addSpacing(2);
    m_layout->addWidget(m_changeBtn);
    m_layout->addSpacing(2);
    m_layout->addWidget(m_defaultBtn);
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, QColor(52, 99, 199));
    m_title->setPalette(pal);
    connect(m_changeBtn, SIGNAL(clicked()), this, SLOT(toSelectPic()));
    connect(m_defaultBtn, SIGNAL(clicked()), this, SLOT(toDefaultPic()));
    setEdited(FALSE);
    m_loading = new QLabel(tr("相片装载中..."), this);
    m_loading->setFixedSize(82, 88);
    m_loading->move(0, 21);
    m_loading->hide();
}

void NK2BKAMPic::toDefaultPic()
{
    setEdited(TRUE);
    m_file = BOKE_PIC + "back03.png";
    showAMPic(m_file);
}

NK2BKAMPic::~NK2BKAMPic()
{
}

void NK2BKAMPic::toSelectPic()
{
    QString file = tr("/mnt/UsrDisk/娱乐/电子相册/");
#ifdef NOAH_HOST_PORT           // the album's name in this firmware
    if (!QFileInfo(file).isDir())
        file = tr("/mnt/UsrDisk/娱乐/我的相册/");
#endif
    file = toNMFileBrowser(file);
    if (!file.isEmpty()) {
        setEdited(TRUE);
        m_file = file;
        m_loading->show();
        QTimer::singleShot(500, this, SLOT(toShowAMPic()));
    }
}

QString NK2BKAMPic::toNMFileBrowser(const QString &dir)
{
    QString file("");
    NMFileBrowser browser(this, 0, TRUE);
    browser.setDir(dir);
    browser.setNameFilter("*.png;*.bmp;*.jpg;*.gif");
    browser.showMaximized();
    browser.exec(FALSE);
    if (browser.result() == QDialog::Accepted) {
        if (browser.selectedItem())
            file = browser.selectedItem()->getFilePath();
    }
    return file;
}

void NK2BKAMPic::toShowAMPic()
{
    showAMPic(m_file);
    if (m_loading)
        m_loading->hide();
}

void NK2BKAMPic::showAMPic(const QString &file)
{
    QImage image(file);
    m_ImageAM = image.smoothScale(82, 88);
    QPixmap pixmap;
    pixmap.convertFromImage(m_ImageAM);
    m_picture->setPixmap(pixmap);
}

QString NK2BKAMPic::getAMPicDir()
{
    return m_file;
}

bool NK2BKAMPic::edited() const
{
    return m_edited;
}

void NK2BKAMPic::setEdited(bool edited)
{
    m_edited = edited;
}
