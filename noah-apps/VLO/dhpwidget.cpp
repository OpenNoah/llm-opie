/* dhpwidget.cpp -- DHPWidget, the animation property tabs (vendor TU
 * 0x5107B0..0x51DE20, static initialiser 0x51BE7C). See dhpwidget.h.
 * Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "dhpwidget.h"
#include "vlodefs.h"
#include "vloanimationbutton.h"
#include "vllineedit.h"
#include "nk2messagebox.h"
#include "mytoolbar.h"      /* YI_FONT_HEIGHT, YI_FONT_WIDTH */
#include <qpe/global.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qcombobox.h>
#include <qslider.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include <qframe.h>
#include <qpushbutton.h>
#include <stdlib.h>

int g_tabIndex;

const char* tab_Item_DongHua[4] = {
    "\xb0\xb4\xc5\xa5\xca\xf4\xd0\xd4" /* GBK "按钮属性" */, "\xd2\xc6\xb6\xaf\xb6\xaf\xbb\xad" /* GBK "移动动画" */, "\xd7\xaa\xb6\xaf\xb6\xaf\xbb\xad" /* GBK "转动动画" */, "\xcd\xac\xca\xb1\xb6\xaf\xbb\xad" /* GBK "同时动画" */
};
const char* combobox_Item_YiDongDongHua[3] = { "\xb5\xa5\xcf\xf2" /* GBK "单向" */, "\xcb\xab\xcf\xf2" /* GBK "双向" */, "\xd2\xbb\xb4\xce" /* GBK "一次" */ };

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QString s_strNullInput = "\xca\xe4\xc8\xeb\xca\xfd\xbe\xdd\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!" /* GBK "输入数据不能为空!" */;
static QString s_strNoMove = "\xc7\xeb\xcf\xc8\xd4\xda\xb9\xa4\xd7\xf7\xc7\xf8\xd1\xa1\xc8\xa1\xd2\xc6\xb6\xaf\xb6\xaf\xbb\xad\xb5\xc4\xb8\xf7\xcf\xee\xb2\xce\xca\xfd" /* GBK "请先在工作区选取移动动画的各项参数" */;
static QString s_strBadInput = "\xc4\xe3\xca\xe4\xc8\xeb\xb5\xc4\xca\xfd\xbe\xdd\xd3\xd0\xce\xf3" /* GBK "你输入的数据有误" */;

int DHPWidget::getWaytoMove()
{
    return m_iWaytoMove;
}

int DHPWidget::getSpeedMove()
{
    return m_iSpeedMove;
}

int DHPWidget::getWaytoRotate()
{
    return m_iWaytoRotate;
}

double DHPWidget::getStartAngle()
{
    return m_dStartAngle;
}

double DHPWidget::getEndAngle()
{
    return m_dEndAngle;
}

int DHPWidget::getSpeedRotate()
{
    return m_iSpeedRotate;
}

/* Unlike the other setters, without tr(). */
void DHPWidget::setMovePartQiJian(QString& s)
{
    m_editMovePart->setText(s);
}

QString DHPWidget::getWenZiText()
{
    return m_strWenZi;
}

void DHPWidget::init()
{
    m_iFontW = YI_FONT_WIDTH;
    m_iRowH = YI_FONT_HEIGHT + 3;
    m_iMoveSpeed = 0;
    m_iRotateSpeed = 0;
    m_tabWidget = 0;
    int i;
    for (i = 0; i < 4; i++) {
        m_vbox[i] = 0;
        m_frame[i] = 0;
    }
    m_btnOk = 0;
    m_btnCancel = 0;
    m_btnReselect[0] = 0;
    m_btnReselect[1] = 0;
    m_btnReselect[2] = 0;
    for (i = 0; i < 16; i++)
        m_lbl[i] = 0;
    m_editX[0] = 0;
    m_editY[0] = 0;
    m_editAngle[0] = 0;
    m_editX[1] = 0;
    m_editY[1] = 0;
    m_editAngle[1] = 0;
    m_editWenZi = 0;
    m_editMove = 0;
    m_editMovePart = 0;
    m_editAlong = 0;
    m_editRotate = 0;
    m_editTS = 0;
    m_cbMoveWay = 0;
    m_cbRotateWay = 0;
    m_sliderMove = 0;
    m_sliderRotate = 0;
    m_strWenZi = "";
    m_strMove = "";
    m_strMovePart = "";
    m_strAlong = "";
    m_iWaytoMove = 0;
    m_iSpeedMove = 0;
    m_strRotate = "";
    m_iWaytoRotate = 0;
    m_dStartAngle = 0;
    m_dEndAngle = 0;
    m_iSpeedRotate = 0;
    m_strTS = "";
}

void DHPWidget::clearLineEdit2()
{
    m_editTS->clear();
}

void DHPWidget::clearLineEdit1()
{
    m_editRotate->clear();
}

void DHPWidget::clearLineEdit0()
{
    m_editMove->clear();
    m_editMovePart->clear();
    m_editAlong->clear();
}

int DHPWidget::getTabIndex()
{
    return m_tabWidget->currentPageIndex();
}

/* Switching back to the button tab keeps the last animation tab. */
void DHPWidget::recordIndex(QWidget*)
{
    if (getTabIndex() != 0)
        g_tabIndex = getTabIndex();
}

void DHPWidget::loadDHProperty()
{
    int x1 = m_utensil->m_point1.x() - g_iCentreX;
    int y1 = m_utensil->m_point1.y() - g_iCentreY;
    int x2 = m_utensil->m_point2.x() - g_iCentreX;
    int y2 = m_utensil->m_point2.y() - g_iCentreY;
    m_editX[0]->setText(QString::number(x1));
    m_editY[0]->setText(QString::number(-y1));
    m_editX[1]->setText(QString::number(x2));
    m_editY[1]->setText(QString::number(-y2));
    QString text = ((VLOAnimationButton*)m_utensil)->getLineText();
    m_editWenZi->setText(text);
    QString move = ((VLOAnimationButton*)m_utensil)->getMoveQiJian();
    m_editMove->setText(move);
    QString part = ((VLOAnimationButton*)m_utensil)->getPartMoveQiJian();
    m_editMovePart->setText(part);
    QString along = ((VLOAnimationButton*)m_utensil)->getAlongQiJian();
    m_editAlong->setText(along);
    int moveWay = ((VLOAnimationButton*)m_utensil)->getMoveWaytoMove();
    m_cbMoveWay->setCurrentItem(moveWay);
    int moveSpeed = ((VLOAnimationButton*)m_utensil)->getSpeedtoMove();
    m_sliderMove->setValue(moveSpeed);
    QString rotate = ((VLOAnimationButton*)m_utensil)->getRotateQiJian();
    m_editRotate->setText(rotate);
    int rotateWay = ((VLOAnimationButton*)m_utensil)->getRotateWaytoMove();
    m_cbRotateWay->setCurrentItem(rotateWay);
    QString start = QString::number(((VLOAnimationButton*)m_utensil)->getRotateStartAngle());
    m_editAngle[0]->setText(start);
    QString end = QString::number(((VLOAnimationButton*)m_utensil)->getRotateEndAngle());
    m_editAngle[1]->setText(end);
    int rotateSpeed = ((VLOAnimationButton*)m_utensil)->getSpeedtoRotate();
    m_sliderRotate->setValue(rotateSpeed);
    QString ts = ((VLOAnimationButton*)m_utensil)->getTSButton();
    m_editTS->setText(ts);
}

void DHPWidget::createTongShiDongHua(QWidget* parent)
{
    m_lbl[15] = new QLabel(tr("\xc7\xeb\xd1\xa1\xd4\xf1\xd2\xaa\xcd\xac\xca\xb1\xc6\xf0\xd7\xf7\xd3\xc3\xb5\xc4\xb6\xaf\xbb\xad\xb0\xb4\xc5\xa5:" /* GBK "请选择要同时起作用的动画按钮:" */), parent);
    m_lbl[15]->setGeometry(10, 11, m_iFontW * 8, m_iRowH);
    m_editTS = new QLineEdit(parent);
    m_editTS->setGeometry(10, 32, m_iFontW * 10 + 10, m_iRowH);
    m_btnReselect[2] = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnReselect[2]->setGeometry(78, 59, m_iFontW * 4, m_iRowH);
    connect(m_btnReselect[2], SIGNAL(clicked()), this, SLOT(clearLineEdit2()));
}

void DHPWidget::createZhuanDongDongHua(QWidget* parent)
{
    m_iRotateSpeed = 4;
    m_lbl[10] = new QLabel(tr("\xc6\xf7\xbc\xfe:" /* GBK "器件:" */), parent);
    m_lbl[10]->setGeometry(10, 11, m_iFontW * 2, m_iRowH);
    m_editRotate = new QLineEdit(parent);
    m_editRotate->setGeometry(m_lbl[10]->x() + m_lbl[10]->width() - 14, m_lbl[10]->y(),
                              m_iFontW * 4, m_iRowH);
    m_lbl[11] = new QLabel(tr("\xb7\xbd\xca\xbd:" /* GBK "方式:" */), parent);
    m_lbl[11]->setGeometry(width() / 2 + 3, 11, m_iFontW * 2, m_iRowH);
    m_cbRotateWay = new QComboBox(parent);
    m_cbRotateWay->setGeometry(m_lbl[11]->x() + m_lbl[11]->width() - 14, m_lbl[11]->y(),
                               m_iFontW * 4, m_iRowH);
    for (int i = 0; i < 3; i++)
        m_cbRotateWay->insertItem(tr(combobox_Item_YiDongDongHua[i]));
    m_lbl[12] = new QLabel(tr("\xbf\xaa\xca\xbc\xbd\xc7:" /* GBK "开始角:" */), parent);
    m_lbl[12]->setGeometry(10, 32, m_iFontW * 3, m_iRowH);
    m_editAngle[0] = new VLLineEdit(QString(""), parent);
    m_editAngle[0]->setGeometry(m_lbl[12]->x() + m_lbl[12]->width() - 14, m_lbl[12]->y(),
                                m_iFontW * 3, m_iRowH);
    m_lbl[13] = new QLabel(tr("\xd6\xd5\xd6\xb9\xbd\xc7:" /* GBK "终止角:" */), parent);
    m_lbl[13]->setGeometry(width() / 2 + 3, 32, m_iFontW * 3, m_iRowH);
    m_editAngle[1] = new VLLineEdit(QString(""), parent);
    m_editAngle[1]->setGeometry(m_lbl[13]->x() + m_lbl[13]->width() - 14, m_lbl[13]->y(),
                                m_iFontW * 3, m_iRowH);
    m_lbl[14] = new QLabel(tr("\xcb\xd9\xb6\xc8:" /* GBK "速度:" */), parent);
    m_lbl[14]->setGeometry(10, 53, m_iFontW * 2, m_iRowH);
    /* Vendor bugs: starts at the move speed, and newValue_z is not a
     * DHPWidget slot (the connect fails at run time). */
    m_sliderRotate = new QSlider(0, 10, 1, m_iMoveSpeed, QSlider::Horizontal, parent);
    m_sliderRotate->setGeometry(m_lbl[14]->x() + m_lbl[14]->width() - 7, m_lbl[14]->y(),
                                m_iFontW * 9, m_iRowH + m_iRowH / 2);
    m_sliderRotate->setTickmarks(QSlider::Below);
    connect(m_sliderRotate, SIGNAL(valueChanged(int)), this, SLOT(newValue_z(int)));
    m_btnReselect[1] = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnReselect[1]->setGeometry(90, 83, m_iFontW * 4, m_iRowH);
    connect(m_btnReselect[1], SIGNAL(clicked()), this, SLOT(clearLineEdit1()));
}

void DHPWidget::createYiDongDongHua(QWidget* parent)
{
    m_iMoveSpeed = 4;
    m_lbl[5] = new QLabel(tr("\xc6\xf7\xbc\xfe:" /* GBK "器件:" */), parent);
    m_lbl[5]->setGeometry(10, 11, m_iFontW + 7, m_iRowH);
    m_editMove = new QLineEdit(parent);
    m_editMove->setGeometry(m_lbl[5]->x() + m_lbl[5]->width(), m_lbl[5]->y(),
                            m_iFontW * 4, m_iRowH);
    m_lbl[6] = new QLabel(tr("\xb2\xbf\xb7\xd6:" /* GBK "部分:" */), parent);
    m_lbl[6]->setGeometry(width() / 2 + 3, 11, m_iFontW * 2, m_iRowH);
    m_editMovePart = new QLineEdit(parent);
    m_editMovePart->setGeometry(m_lbl[6]->x() + m_lbl[6]->width() - 14, m_lbl[6]->y(),
                                m_iFontW * 4, m_iRowH);
    m_lbl[7] = new QLabel(tr("\xd1\xd8\xd7\xc5:" /* GBK "沿着:" */), parent);
    m_lbl[7]->setGeometry(10, 32, m_iFontW * 2, m_iRowH);
    m_editAlong = new QLineEdit(parent);
    m_editAlong->setGeometry(m_lbl[7]->x() + m_lbl[7]->width() - 13, m_lbl[7]->y(),
                             m_iFontW * 4, m_iRowH);
    m_lbl[8] = new QLabel(tr("\xb7\xbd\xca\xbd:" /* GBK "方式:" */), parent);
    m_lbl[8]->setGeometry(m_lbl[6]->x(), 32, m_iFontW * 2, m_iRowH);
    m_cbMoveWay = new QComboBox(parent);
    m_cbMoveWay->setGeometry(m_lbl[8]->x() + m_lbl[8]->width() - 14, m_lbl[8]->y(),
                             m_iFontW * 4, m_iRowH);
    for (int i = 0; i < 3; i++)
        m_cbMoveWay->insertItem(tr(combobox_Item_YiDongDongHua[i]));
    m_lbl[9] = new QLabel(tr("\xcb\xd9\xb6\xc8:" /* GBK "速度:" */), parent);
    m_lbl[9]->setGeometry(10, 53, m_iFontW * 2, m_iRowH);
    /* Vendor bug: newValue_y is not a DHPWidget slot. */
    m_sliderMove = new QSlider(0, 10, 1, m_iMoveSpeed, QSlider::Horizontal, parent);
    m_sliderMove->setGeometry(m_lbl[9]->x() + m_lbl[9]->width() - 10, m_lbl[9]->y(),
                              m_iFontW * 9, m_iRowH + m_iRowH / 2);
    m_sliderMove->setTickmarks(QSlider::Below);
    connect(m_sliderMove, SIGNAL(valueChanged(int)), this, SLOT(newValue_y(int)));
    m_btnReselect[0] = new QPushButton(tr("\xd6\xd8\xd0\xc2\xd1\xa1\xd4\xf1" /* GBK "重新选择" */), parent);
    m_btnReselect[0]->setGeometry(90, 83, m_iFontW * 4, m_iRowH);
    connect(m_btnReselect[0], SIGNAL(clicked()), this, SLOT(clearLineEdit0()));
}

void DHPWidget::setRotateQiJian(QString& s)
{
    m_editRotate->setText(tr(s.latin1()));
}

void DHPWidget::setAlongQiJian(QString& s)
{
    m_editAlong->setText(tr(s.latin1()));
}

void DHPWidget::setMoveQiJian(QString& s)
{
    m_editMove->setText(tr(s.latin1()));
}

void DHPWidget::setPoint(QPoint pt)
{
    int x = pt.x() - g_iCentreX;
    int y = pt.y() - g_iCentreY;
    m_editX[0]->setText(QString::number(x));
    m_editY[0]->setText(QString::number(-y));
    m_editX[1]->setText(QString::number(x));
    m_editY[1]->setText(QString::number(-y));
}

/* The getters prefer the value savedata stored. */
QString DHPWidget::getTSText()
{
    if (m_strTS.isEmpty())
        return m_editTS->text().stripWhiteSpace();
    return m_strTS;
}

QString DHPWidget::getRotateQiJian()
{
    if (m_strRotate.isEmpty())
        return m_editRotate->text().stripWhiteSpace();
    return m_strRotate;
}

QString DHPWidget::getAlongQiJian()
{
    if (m_strAlong.isEmpty())
        return m_editAlong->text().stripWhiteSpace();
    return m_strAlong;
}

QString DHPWidget::getMovePartQiJian()
{
    if (m_strMovePart.isEmpty())
        return m_editMovePart->text().stripWhiteSpace();
    return m_strMovePart;
}

QString DHPWidget::getMoveQiJian()
{
    if (m_strMove.isEmpty())
        return m_editMove->text().stripWhiteSpace();
    return m_strMove;
}

/* Appends a button name to the together list, comma separated. */
void DHPWidget::setTSText(QString& s)
{
    if (m_editTS->text().stripWhiteSpace().isEmpty())
        m_editTS->setText(tr(s.latin1()));
    else
        m_editTS->setText(m_editTS->text() + "," + tr(s.latin1()));
}

/* The tab widget, boxes and frames are zeroed before the deletes, so
 * they are never deleted here (vendor code; Qt deletes them as
 * children). */
DHPWidget::~DHPWidget()
{
    int i;
    m_tabWidget = 0;
    for (i = 0; i < 4; i++) {
        m_vbox[i] = 0;
        m_frame[i] = 0;
    }
    if (m_btnOk) {
        delete m_btnOk;
        m_btnOk = 0;
    }
    if (m_btnCancel) {
        delete m_btnCancel;
        m_btnCancel = 0;
    }
    for (i = 0; i < 3; i++) {
        if (m_btnReselect[i]) {
            delete m_btnReselect[i];
            m_btnReselect[i] = 0;
        }
    }
    for (i = 0; i < 16; i++) {
        if (m_lbl[i]) {
            delete m_lbl[i];
            m_lbl[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (m_editX[i]) {
            delete m_editX[i];
            m_editX[i] = 0;
        }
        if (m_editY[i]) {
            delete m_editY[i];
            m_editY[i] = 0;
        }
        if (m_editAngle[i]) {
            delete m_editAngle[i];
            m_editAngle[i] = 0;
        }
    }
    if (m_editWenZi) {
        delete m_editWenZi;
        m_editWenZi = 0;
    }
    if (m_editMove) {
        delete m_editMove;
        m_editMove = 0;
    }
    if (m_editMovePart) {
        delete m_editMovePart;
        m_editMovePart = 0;
    }
    if (m_editAlong) {
        delete m_editAlong;
        m_editAlong = 0;
    }
    if (m_editRotate) {
        delete m_editRotate;
        m_editRotate = 0;
    }
    if (m_editTS) {
        delete m_editTS;
        m_editTS = 0;
    }
    if (m_cbMoveWay) {
        delete m_cbMoveWay;
        m_cbMoveWay = 0;
    }
    if (m_cbRotateWay) {
        delete m_cbRotateWay;
        m_cbRotateWay = 0;
    }
    if (m_sliderMove) {
        delete m_sliderMove;
        m_sliderMove = 0;
    }
    if (m_sliderRotate) {
        delete m_sliderRotate;
        m_sliderRotate = 0;
    }
    for (i = 0; i < 4; i++) {
        if (m_frame[i]) {
            delete m_frame[i];
            m_frame[i] = 0;
        }
        if (m_vbox[i]) {
            delete m_vbox[i];
            m_vbox[i] = 0;
        }
    }
    if (m_tabWidget) {
        delete m_tabWidget;
        m_tabWidget = 0;
    }
    g_tabIndex = 0;
}

/* Validates the tab given by g_tabIndex. With no button yet the values
 * are kept in the members; otherwise they are written to the button.
 * Only the chosen animation kind is kept; the others are reset. */
/* The vendor reads m_utensil again for every setter: a cast, not a local. */
#define DHP_BUTTON ((VLOAnimationButton*)m_utensil)

/* The successful paths all fall through to the one `return true` at the end;
 * only the warnings return from inside (the vendor has separate copies of the
 * string releases for the two). */
bool DHPWidget::savedata()
{
    if (m_editWenZi->text().stripWhiteSpace().isEmpty()) {
        NK2MessageBox::warning(this, "", tr(s_strNullInput.latin1()),
                               QString::null, QString::null, QString::null);
        return false;
    }
    bool ok = false;

    if (m_utensil == 0) {
        m_strWenZi = m_editWenZi->text().stripWhiteSpace();
        switch (g_tabIndex) {
        case 0:
            m_strMove = "";
            m_editMove->setText("");
            m_strMovePart = "";
            m_editMovePart->setText("");
            m_strAlong = "";
            m_editAlong->setText("");
            m_iSpeedMove = 4;
            m_iWaytoMove = 0;
            m_strRotate = "";
            m_editRotate->setText("");
            m_iSpeedRotate = 4;
            m_iWaytoRotate = 0;
            m_dStartAngle = 0;
            m_dEndAngle = 0;
            m_strTS = "";
            m_editTS->setText("");
            break;
        case 1:
            if (m_editMove->text().stripWhiteSpace().isEmpty())
                break;
            if (m_editMovePart->text().stripWhiteSpace().isEmpty()) {
                NK2MessageBox::warning(this, "", tr(s_strNoMove.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            if (m_editAlong->text().stripWhiteSpace().isEmpty()) {
                NK2MessageBox::warning(this, "", tr(s_strNoMove.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_strMove = m_editMove->text().stripWhiteSpace();
            m_strMovePart = m_editMovePart->text().stripWhiteSpace();
            m_strAlong = m_editAlong->text().stripWhiteSpace();
            m_iWaytoMove = m_cbMoveWay->currentItem();
            m_iSpeedMove = m_sliderMove->value();
            m_strRotate = "";
            m_editRotate->setText("");
            m_iSpeedRotate = 4;
            m_iWaytoRotate = 0;
            m_dStartAngle = 0;
            m_dEndAngle = 0;
            m_strTS = "";
            m_editTS->setText("");
            break;
        case 2:
            if (m_editRotate->text().stripWhiteSpace().isEmpty())
                break;
            if (m_editAngle[0]->text().isEmpty() || m_editAngle[1]->text().isEmpty()
                || m_editAngle[0]->text().toDouble() >= m_editAngle[1]->text().toDouble()) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_strMove = "";
            m_editMove->setText("");
            m_strMovePart = "";
            m_editMovePart->setText("");
            m_strAlong = "";
            m_editAlong->setText("");
            m_iSpeedMove = 4;
            m_iWaytoMove = 0;
            m_strRotate = m_editRotate->text().stripWhiteSpace();
            m_iWaytoRotate = m_cbRotateWay->currentItem();
            m_dStartAngle = m_editAngle[0]->text().toDouble(&ok);
            if (!ok || m_dStartAngle > 1000 || m_dStartAngle < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_dEndAngle = m_editAngle[1]->text().toDouble(&ok);
            if (!ok || m_dEndAngle > 1000 || m_dEndAngle < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_iSpeedRotate = m_sliderRotate->value();
            m_strTS = "";
            m_editTS->setText("");
            break;
        case 3:
            m_strMove = "";
            m_editMove->setText("");
            m_strMovePart = "";
            m_editMovePart->setText("");
            m_strAlong = "";
            m_editAlong->setText("");
            m_iSpeedMove = 4;
            m_iWaytoMove = 0;
            m_strRotate = "";
            m_editRotate->setText("");
            m_iSpeedRotate = 4;
            m_iWaytoRotate = 0;
            m_dStartAngle = 0;
            m_dEndAngle = 0;
            m_strTS = m_editTS->text().stripWhiteSpace();
            break;
        default:
            break;
        }
    } else {
        /* On the button tab, pick the tab from the first filled-in kind. */
        if (g_tabIndex == 0) {
            if (!m_editMove->text().stripWhiteSpace().isEmpty())
            g_tabIndex = 1;
            else if (!m_editRotate->text().stripWhiteSpace().isEmpty())
            g_tabIndex = 2;
            else if (!m_editTS->text().stripWhiteSpace().isEmpty())
            g_tabIndex = 3;
            else
            g_tabIndex = 0;
        }
        if (m_editX[0] && m_editY[0]) {
            int x = m_editX[0]->text().toInt(&ok);
            if (!ok || x > 1000 || x < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            int y = -m_editY[0]->text().toInt(&ok);
            if (!ok || y > 1000 || y < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_utensil->setPoint1(QPoint(x + g_iCentreX, y + g_iCentreY));
        }
        if (m_editX[1] && m_editY[1]) {
            int x = m_editX[1]->text().toInt(&ok);
            if (!ok || x > 1000 || x < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            int y = -m_editY[1]->text().toInt(&ok);
            if (!ok || y > 1000 || y < -1000) {
                NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                       QString::null, QString::null, QString::null);
                return false;
            }
            m_utensil->setPoint2(QPoint(x + g_iCentreX, y + g_iCentreY));
        }
        QString text = m_editWenZi->text().stripWhiteSpace();
        DHP_BUTTON->setShowLineEditText(text);

        switch (g_tabIndex) {
        case 0: {
            QString s1("");
            DHP_BUTTON->setMoveQiJian(s1);
            QString s2("");
            DHP_BUTTON->setPartMoveQiJian(s2);
            QString s3("");
            DHP_BUTTON->setAlongQiJian(s3);
            DHP_BUTTON->setMoveWaytoMove(0);
            DHP_BUTTON->setSpeedtoMove(4);
            QString s4("");
            DHP_BUTTON->setRotateQiJian(s4);
            DHP_BUTTON->setRotateWaytoMove(0);
            DHP_BUTTON->setRotateStartAngle(0);
            DHP_BUTTON->setRotateEndAngle(0);
            DHP_BUTTON->setSpeedtoRotate(4);
            QString s5("");
            DHP_BUTTON->setTSButton(s5);
            break;
        }
        case 1: {
            if (!m_editMove->text().stripWhiteSpace().isEmpty()) {
                if (m_editMovePart->text().stripWhiteSpace().isEmpty()) {
                    NK2MessageBox::warning(this, "", tr(s_strNoMove.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                if (m_editAlong->text().stripWhiteSpace().isEmpty()) {
                    NK2MessageBox::warning(this, "", tr(s_strNoMove.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                QString s1 = m_editMove->text().stripWhiteSpace();
                DHP_BUTTON->setMoveQiJian(s1);
                QString s2 = m_editMovePart->text().stripWhiteSpace();
                DHP_BUTTON->setPartMoveQiJian(s2);
                QString s3 = m_editAlong->text().stripWhiteSpace();
                DHP_BUTTON->setAlongQiJian(s3);
                DHP_BUTTON->setMoveWaytoMove(m_cbMoveWay->currentItem());
                DHP_BUTTON->setSpeedtoMove(m_sliderMove->value());
                QString s4("");
                DHP_BUTTON->setRotateQiJian(s4);
                DHP_BUTTON->setRotateWaytoMove(0);
                DHP_BUTTON->setRotateStartAngle(0);
                DHP_BUTTON->setRotateEndAngle(0);
                DHP_BUTTON->setSpeedtoRotate(4);
                QString s5("");
                DHP_BUTTON->setTSButton(s5);
            } else {
                QString s1 = m_editMove->text().stripWhiteSpace();
                DHP_BUTTON->setMoveQiJian(s1);
                QString s2 = m_editMovePart->text().stripWhiteSpace();
                DHP_BUTTON->setPartMoveQiJian(s2);
                QString s3 = m_editAlong->text().stripWhiteSpace();
                DHP_BUTTON->setAlongQiJian(s3);
            }
            break;
        }
        case 2: {
            if (!m_editRotate->text().stripWhiteSpace().isEmpty()) {
                if (m_editAngle[0]->text().isEmpty() || m_editAngle[1]->text().isEmpty()) {
                    NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                QString s1("");
                DHP_BUTTON->setMoveQiJian(s1);
                QString s2("");
                DHP_BUTTON->setPartMoveQiJian(s2);
                QString s3("");
                DHP_BUTTON->setAlongQiJian(s3);
                DHP_BUTTON->setMoveWaytoMove(0);
                DHP_BUTTON->setSpeedtoMove(4);
                QString s4 = m_editRotate->text().stripWhiteSpace();
                DHP_BUTTON->setRotateQiJian(s4);
                DHP_BUTTON->setRotateWaytoMove(m_cbRotateWay->currentItem());
                double d = m_editAngle[0]->text().toDouble(&ok);
                if (!ok || d > 1000 || d < -1000) {
                    NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                DHP_BUTTON->setRotateStartAngle(d);
                d = m_editAngle[1]->text().toDouble(&ok);
                if (!ok || d > 1000 || d < -1000) {
                    NK2MessageBox::warning(this, "", tr(s_strBadInput.latin1()),
                                           QString::null, QString::null, QString::null);
                    return false;
                }
                DHP_BUTTON->setRotateEndAngle(d);
                DHP_BUTTON->setSpeedtoRotate(m_sliderRotate->value());
                QString s5("");
                DHP_BUTTON->setTSButton(s5);
            } else {
                QString s = m_editRotate->text().stripWhiteSpace();
                DHP_BUTTON->setRotateQiJian(s);
            }
            break;
        }
        default: {
            QString s1("");
            DHP_BUTTON->setMoveQiJian(s1);
            QString s2("");
            DHP_BUTTON->setPartMoveQiJian(s2);
            QString s3("");
            DHP_BUTTON->setAlongQiJian(s3);
            DHP_BUTTON->setMoveWaytoMove(0);
            DHP_BUTTON->setSpeedtoMove(4);
            QString s4("");
            DHP_BUTTON->setRotateQiJian(s4);
            DHP_BUTTON->setRotateWaytoMove(0);
            DHP_BUTTON->setRotateStartAngle(0);
            DHP_BUTTON->setRotateEndAngle(0);
            DHP_BUTTON->setSpeedtoRotate(4);
            QString s5 = m_editTS->text().stripWhiteSpace();
            DHP_BUTTON->setTSButton(s5);
            break;
        }
        }
    }
    return true;
}

void DHPWidget::btnClickOk()
{
    if (savedata()) {
        Global::hideInputMethod();
        if (m_utensil == 0)
            emit createButton();
        else
            emit adjustPro();
    }
}

/* Two rows of X1/X2 and Y1/Y2 edits, then the button text. */
void DHPWidget::createAnNiuShuXing(QWidget* parent)
{
    int right = width() / 2 + 10;
    for (long i = 0; i < 2; i++) {
        int x = 10;
        if (i % 2 != 0)
            x = right;
        m_lbl[i] = new QLabel("X" + QString::number(i + 1) + ":", parent);
        m_lbl[i]->setGeometry(x, 11, m_iFontW, m_iRowH);
        m_editX[i] = new VLLineEdit(0, parent);
        m_editX[i]->setGeometry(m_lbl[i]->x() + m_lbl[i]->width(), m_lbl[i]->y(),
                                m_iFontW * 4, m_iRowH);
        m_lbl[i + 2] = new QLabel("Y" + QString::number(i + 1) + ":", parent);
        m_lbl[i + 2]->setGeometry(x, m_editX[i]->y() + 21, m_iFontW, m_iRowH);
        m_editY[i] = new VLLineEdit(0, parent);
        m_editY[i]->setGeometry(m_lbl[i + 2]->x() + m_lbl[i + 2]->width(), m_lbl[i + 2]->y(),
                                m_iFontW * 4, m_iRowH);
    }
    m_lbl[4] = new QLabel(tr("\xce\xc4\xd7\xd6" /* GBK "文字" */), parent);
    m_lbl[4]->setGeometry(10, m_iRowH * 2 + 23, m_iFontW * 2, m_iRowH);
    m_editWenZi = new QLineEdit(parent);
    m_editWenZi->setGeometry(m_lbl[4]->x() + m_lbl[4]->width(), m_lbl[4]->y(),
                             m_iFontW * 7, m_iRowH);
}

void DHPWidget::createWidget()
{
    setGeometry(0, 29, 250, 164);
    m_tabWidget = new QTabWidget(this);
    m_tabWidget->setFixedSize(width() - 4, height() - 28);
    connect(m_tabWidget, SIGNAL(currentChanged(QWidget *)), this, SLOT(recordIndex(QWidget *)));
    for (int i = 0; i < 4; i++) {
        m_vbox[i] = new QVBox(m_tabWidget, 0, 0, true);
        m_frame[i] = new QFrame(m_vbox[i], 0, 0, true);
        m_tabWidget->addTab(m_vbox[i], tr(tab_Item_DongHua[i]));
    }
    createAnNiuShuXing(m_frame[0]);
    createYiDongDongHua(m_frame[1]);
    createZhuanDongDongHua(m_frame[2]);
    createTongShiDongHua(m_frame[3]);

    m_btnOk = new QPushButton(tr("\xc8\xb7\xb6\xa8" /* GBK "确定" */), this);
    m_btnOk->setGeometry(width() / 8, m_tabWidget->height() + 2, m_iFontW * 2, m_iRowH);
    m_btnCancel = new QPushButton(tr("\xc8\xa1\xcf\xfb" /* GBK "取消" */), this);
    m_btnCancel->setGeometry(width() - width() / 3, m_btnOk->y(), m_iFontW * 2, m_iRowH);
    connect(m_btnOk, SIGNAL(clicked()), this, SLOT(btnClickOk()));
    connect(m_btnCancel, SIGNAL(clicked()), this, SIGNAL(closeWidget()));
    if (m_utensil)
        loadDHProperty();
}

DHPWidget::DHPWidget(VLOUtensil* u, QWidget* parent, const char* name)
    : QWidget(parent, name), m_utensil(u)
{
    init();
    createWidget();
}

#include "dhpwidget.moc"
