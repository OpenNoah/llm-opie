/* vlpyundong.cpp -- vlpYunDong, the settings of a VLPMovingObject. */

#include "vlpyundong.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT */
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qaccel.h>
#include "vlpmovingobject.h"
#include "vlcolorlabel.h"
#include "vlnmfilebrowser.h"
#include <qcheckbox.h>

/* The picture as it will look: in the middle, the transparent colour around. */
void vlpYunDong::drawPic()
{
    if (!m_pPicture)
        return;
    int w = m_pPicture->width();
    int h = m_pPicture->height();
    int x = (w - m_imgOrigin.width()) / 2;
    int y = (h - m_imgOrigin.height()) / 2;
    QPixmap pix(QSize(w, h));
    QImage img = m_imgOrigin.copy();
    if (m_pTrans->isChecked()) {
        pix.fill(m_pColor->getColor());
        VLPUtensil::transResImg(img, m_pColor->getColor(), 0);
    } else {
        pix.fill(m_colorBg);
    }
    QPainter p(&pix);
    p.drawImage(x, y, img);
    p.end();
    m_pPicture->setBackgroundPixmap(pix);
}

/* The file browser has gone. */
void vlpYunDong::endOpenFile()
{
    if (m_pBrowser->result() != QDialog::Accepted)
        return;
    m_strFile = ((NMFileItem*)m_pBrowser->selectedItem())->getFilePath();
    m_imgOrigin = QImage(m_strFile);
    drawPic();
}

void vlpYunDong::getPicFileName()
{
    if (!m_pBrowser) {
        m_pBrowser = new NMFileBrowser(this, 0, true);
        connect(m_pBrowser, SIGNAL(lostFocus()), this, SLOT(endOpenFile()));
        m_pBrowser->setMultiSelection(false);
        m_pBrowser->changeCaption(tr("\xd4\xcb\xb6\xaf\xce\xef\xcc\xe5"  /* 运动物体 */));
        m_pBrowser->setNameFilter("*.bmp;*.png;*.jpg");
    }
    m_pBrowser->showMaximized();
}

void vlpYunDong::btnClickOk()
{
    if (m_pObject) {
        m_pObject->setRealSpeed(m_pRealSpeed->text().toDouble());
        m_pObject->setScreenSpeed(m_pScreenSpeed->text().toDouble());
        m_pObject->setTransBgColor(m_pTrans->isChecked(), m_pColor->getColor());
        m_pObject->setOriginImage(m_imgOrigin);
    }
    accept();
}

vlpYunDong::~vlpYunDong()
{
}

vlpYunDong::vlpYunDong(VLPMovingObject* object, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0), m_pObject(object)
{
    QColor color(foregroundColor());
    m_colorBg = backgroundColor();
    m_pBrowser = 0;
    int h = YI_FONT_HEIGHT + 2;
    int w = YI_FONT_WIDTH;
    setCaption(tr("\xd4\xcb\xb6\xaf\xce\xef\xcc\xe5\xc9\xe8\xd6\xc3"  /* 运动物体设置 */));
    setFixedSize(320, 214);
    int y = 4;
    QLabel* label = new QLabel(tr("\xce\xef\xcc\xe5\xd4\xcb\xb6\xaf\xcb\xd9\xb6\xc8:"  /* 物体运动速度: */), this);
    label->setGeometry(5, y, w * 4, h);
    m_pRealSpeed = new VLLineEdit(this);
    m_pRealSpeed->setGeometry(label->x() + label->width(), label->y(), w * 4, h);
    label = new QLabel(tr(" \xc3\xd7/\xc3\xeb"  /*  米/秒 */), this);
    label->setGeometry(m_pRealSpeed->x() + m_pRealSpeed->width(), m_pRealSpeed->y(), w * 2, h);
    int dy = h + 10;
    y += dy;
    label = new QLabel(tr("\xc6\xc1\xc4\xbb\xc9\xcf\xb5\xc4\xcb\xd9\xb6\xc8:"  /* 屏幕上的速度: */), this);
    label->setGeometry(5, y, w * 4, h);
    m_pScreenSpeed = new VLLineEdit(this);
    m_pScreenSpeed->setGeometry(label->x() + label->width(), label->y(), w * 4, h);
    label = new QLabel(tr(" \xc0\xe5\xc3\xd7/\xc3\xeb"  /*  厘米/秒 */), this);
    label->setGeometry(m_pScreenSpeed->x() + m_pScreenSpeed->width(), m_pScreenSpeed->y(), w * 3, h);
    y += dy;
    /* the picture and its frame */
    QLabel* top = new QLabel(this);
    top->setGeometry(5, y, w * 8, 2);
    top->setBackgroundColor(color);
    QLabel* left = new QLabel(this);
    left->setGeometry(5, y, 2, h * 8 + h / 2);
    left->setBackgroundColor(color);
    QLabel* bottom = new QLabel(this);
    bottom->setGeometry(5, y + left->height(), w * 8, 2);
    bottom->setBackgroundColor(color);
    QLabel* right = new QLabel(this);
    right->setGeometry(5 + top->width(), y, 2, h * 8 + h / 2 + 2);
    right->setBackgroundColor(color);
    m_pPicture = new QLabel(this);
    m_pPicture->setGeometry(7, y + 2, bottom->width() - 4, right->height() - 4);
    int x = right->x() + right->width() + 10;
    m_pChoice = new QPushButton(tr("\xd1\xa1\xd4\xf1\xd4\xcb\xb6\xaf\xce\xef\xcc\xe5"  /* 选择运动物体 */), this);
    m_pChoice->setGeometry(x, y, w * 4, h);
    connect(m_pChoice, SIGNAL(clicked()), this, SLOT(getPicFileName()));
    y += h * 2 + 10;
    m_pTrans = new QCheckBox(tr("\xcd\xb8\xc3\xf7\xb5\xd7\xc9\xab"  /* 透明底色 */), this);
    m_pTrans->setGeometry(x, y, w * 4, h);
    m_pColor = new vlColorLabel(this);
    m_pColor->setGeometry(m_pTrans->x() + m_pTrans->width(), m_pTrans->y(), w * 2, h);
    y = m_pPicture->y() + m_pPicture->height() - h - h / 2;
    m_pOk = new QPushButton(tr("\xc8\xb7\xb6\xa8"  /* 确定 */), this);
    m_pOk->setGeometry(m_pPicture->x() + m_pPicture->width() + 7, y, 40, m_pOk->height());
    m_pCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"  /* 取消 */), this);
    m_pCancel->setGeometry(m_pOk->x() + m_pOk->width() + 30, y, 40, m_pCancel->height());
    connect(m_pOk, SIGNAL(clicked ()), this, SLOT(btnClickOk()));
    connect(m_pCancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    QAccel* accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Qt::Key_Enter), this, SLOT(btnClickOk()));
    accel->connectItem(accel->insertItem(Qt::Key_Escape), this, SLOT(reject()));
    connect(m_pTrans, SIGNAL(clicked()), this, SLOT(drawPic()));
    connect(m_pColor, SIGNAL(retrnColor(QColor )), this, SLOT(drawPic()));
    if (m_pObject) {
        m_pRealSpeed->setText(QString::number(m_pObject->getRealSpeed()));
        m_pScreenSpeed->setText(QString::number(m_pObject->getScreenSpeed()));
        m_pTrans->setChecked(m_pObject->isTrans());
        m_pColor->setColor(m_pObject->getBgColor());
        m_imgOrigin = m_pObject->getOriginImage().copy();
        drawPic();
    }
}
