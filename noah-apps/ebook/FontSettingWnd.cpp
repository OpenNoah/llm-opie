/*
 * FontSettingWnd.cpp: FontSettingWnd (see FontSettingWnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qbuttongroup.h>
#include <qimage.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qapplication.h>
#include "FontSettingWnd.h"
#include "ReadOperationWnd.h"
#include "WndController.h"

/* the colors in colours.png */
static const INT32 colors[28] = {
    0x000000, 0x848284, 0x840000, 0x848200, 0x008200, 0x008284, 0x000084, 0x840084, 0x848242, 0x004142,
    0x0082ff, 0x004184, 0x4200ff, 0x844100, 0xffffff, 0xc6c3c6, 0xff0000, 0xffff00, 0x00ff00, 0x00ffff,
    0x0000ff, 0xff00ff, 0xffff84, 0x00ff84, 0x84ffff, 0x8482ff, 0xff0084, 0xff8242
};
void FontSettingWnd::procBtnGroup(int id)
{
    switch (id) {
    case 1:
        m_fontSize = EB_FONT_12;
        break;
    case 2:
        m_fontSize = EB_FONT_16;
        break;
    case 3:
        m_fontSize = EB_FONT_24;
        break;
    default:
        m_fontSize = EB_FONT_16;
        break;
    }
    QPainter p(this);
    drawPreviewZoow(p);
}

void FontSettingWnd::procIni()
{
    QPainter p(this);
    p.setBrush(white);
    p.fillRect(200, 100, 100, 60, p.brush());
    if (m_background != 0)
        p.drawText(212, 132, QObject::tr("BG Pic.") + QString("%1").arg(m_background));
    else
        p.drawText(230, 132, QObject::tr("NO"));
    drawColorCell(p);
    drawPreviewZoow(p);
}


FontSettingWnd::FontSettingWnd(QWidget *parent) : AbstractWnd(parent)
{
    m_left = 0;
    m_right = 0;
    m_cfg = 0;
    m_small = 0;
    m_middle = 0;
    m_large = 0;
    m_group = 0;
    m_lblSize = 0;
    m_lblColor = 0;
    m_lblBackground = 0;
    m_btnOK = 0;
    m_btnCancel = 0;
    m_search = 0;
    m_change = 0;
    m_wait = 0;
    InitConstructData();
}

FontSettingWnd::~FontSettingWnd()
{
}

int FontSettingWnd::FreeConstructData()
{
    return 0;
}

E_WndFlag FontSettingWnd::Flag()
{
    return WND_FONT;
}

int FontSettingWnd::Activate()
{
    m_background = m_cfg->background;
    m_color = m_cfg->color;
    m_fontSize = m_cfg->fontSize;
    if (m_fontSize == EB_FONT_12) {
        m_small->setChecked(TRUE);
    } else if (m_fontSize == EB_FONT_24) {
        m_large->setChecked(TRUE);
    } else {
        m_middle->setChecked(TRUE);
    }
    m_search->hide();
    m_change->hide();
    m_wait->hide();
    showMaximized();
    procIni();
    return 0;
}

int FontSettingWnd::Unactivate()
{
    hide();
    FreeActivateData();
    return 0;
}

/* Not called: this and the next two */
int FontSettingWnd::SetReadCfg(T_ReadCfg *cfg)
{
    m_cfg = cfg;
    return 1;
}

E_FontType FontSettingWnd::GetFontSize()
{
    return m_fontSize;
}

void FontSettingWnd::SetFontSize(E_FontType size)
{
    m_fontSize = size;
}

void FontSettingWnd::procBack()
{
    if (WndController::Instance()->GetWnd(WND_READ))
        WndController::Instance()->returnWnd();
}

void FontSettingWnd::procRight()
{
    if (m_background < 10)
        m_background++;
    else
        m_background = 0;
    QPainter p(this);
    p.setBrush(white);
    p.fillRect(200, 100, 100, 60, p.brush());
    if (m_background != 0)
        p.drawText(212, 132, QObject::tr("BG Pic.") + QString("%1").arg(m_background));
    else
        p.drawText(230, 132, QObject::tr("NO"));
    drawPreviewZoow(p);
}

void FontSettingWnd::procLeft()
{
    if (m_background > 0)
        m_background--;
    else
        m_background = 10;
    QPainter p(this);
    p.setBrush(white);
    p.fillRect(200, 100, 100, 60, p.brush());
    if (m_background != 0)
        p.drawText(212, 132, QObject::tr("BG Pic.") + QString("%1").arg(m_background));
    else
        p.drawText(230, 132, QObject::tr("NO"));
    drawPreviewZoow(p);
}

void FontSettingWnd::drawColorCell(QPainter &p)
{
    p.setBrush(QColor(m_color));
    p.fillRect(15, 25, 30, 30, p.brush());
}

/* An example of the text on its background */
void FontSettingWnd::drawPreviewZoow(QPainter &p)
{
    if (m_background != 0) {
        char name[256];
        memset(name, 0, sizeof(name));
        if (m_background < 10)
            sprintf(name, "bg_0%d.png", (char)m_background);
        else
            sprintf(name, "bg_%d.png", (char)m_background);
        QPixmap preview(QSize(108, 63));
        QPainter p1(&preview);
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + name));
        p1.drawPixmap(0, 0, picture);
        QPainter p2(this);
        p2.drawPixmap(80, 95, preview);
    } else {
        p.setBrush(white);
        p.fillRect(80, 95, 108, 63, p.brush());
        p.setPen(black);
        p.drawRect(80, 95, 108, 63);
    }
    QFont font = p.font();
    font.setPointSize(m_fontSize);
    p.setFont(font);
    p.setPen(QColor(m_color));
    p.drawText(90, 135, QObject::tr("Text Preview"));
}

void FontSettingWnd::procOk()
{
    ReadOperationWnd *w = (ReadOperationWnd *)WndController::Instance()->GetWnd(WND_READ);
    if (!w)
        return;
    if ((unsigned int)m_background > 10)
        m_background = 1;
    w->SetFont(m_fontSize, m_color, m_background);
    m_search->show();
    m_change->show();
    m_wait->show();
    procBack();
}

int FontSettingWnd::InitConstructData()
{
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setCaption(QObject::tr("Font Setting"));
    setBackgroundColor(white);
    setGeometry(0, 0, 320, 240);
    setName("FontSettingWnd");
    m_lblColor = new QLabel(QObject::tr("Font Color:"), this);
    m_lblColor->setGeometry(2, 3, 70, 20);
    m_lblColor->setBackgroundColor(white);
    m_lblColor->setAlignment(AlignRight | AlignVCenter);
    m_lblSize = new QLabel(QObject::tr("Font Size"), this);
    m_lblSize->setGeometry(2, 65, 70, 20);
    m_lblSize->setBackgroundColor(white);
    m_lblSize->setAlignment(AlignRight | AlignVCenter);
    if (!m_group) {
        m_group = new QButtonGroup(this);
        m_group->setGeometry(75, 65, 220, 20);
        m_group->setBackgroundColor(white);
        m_group->setFrameShape(QFrame::NoFrame);
        connect(m_group, SIGNAL(clicked(int)), this, SLOT(procBtnGroup(int)));
    }
    if (!m_small) {
        m_small = new QRadioButton(QObject::tr("Small"), this, "m_pRadioButtonLittle");
        m_small->setBackgroundColor(white);
        m_small->setFocusPolicy(NoFocus);
        m_small->setGeometry(80, 65, 75, 20);
    }
    m_group->insert(m_small, 1);
    if (!m_middle) {
        m_middle = new QRadioButton(QObject::tr("Middle"), this, "m_pRadioButtonMid");
        m_middle->setBackgroundColor(white);
        m_middle->setFocusPolicy(NoFocus);
        m_middle->setGeometry(155, 65, 75, 20);
    }
    m_group->insert(m_middle, 2);
    if (!m_large) {
        m_large = new QRadioButton(QObject::tr("Large"), this, "m_pRadioButtonLarge");
        m_large->setBackgroundColor(white);
        m_large->setFocusPolicy(NoFocus);
        m_large->setGeometry(230, 65, 80, 20);
    }
    m_group->insert(m_large, 3);
    m_lblBackground = new QLabel(QObject::tr("BG Pic."), this);
    m_lblBackground->setGeometry(2, 118, 70, 20);
    m_lblBackground->setBackgroundColor(white);
    m_lblBackground->setAlignment(AlignRight | AlignVCenter);
    if (!m_left) {
        QString resource = ((QString(getenv("OPIEDIR")) += QString("/")) += QString("pics/np1000/ebook/"));
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "arrow_left.png"));
        m_left = new NMQPushButton(this);
        m_left->setAutoDefault(FALSE);
        m_left->setFocusPolicy(NoFocus);
        m_left->setPixmap(picture);
        m_left->setGeometry(195, 115, 16, 19);
        connect(m_left, SIGNAL(clicked()), this, SLOT(procLeft(void)));
    }
    if (!m_right) {
        QString resource = ((QString(getenv("OPIEDIR")) += QString("/")) += QString("pics/np1000/ebook/"));
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "arrow_right.png"));
        m_right = new NMQPushButton(this);
        m_right->setAutoDefault(FALSE);
        m_right->setFocusPolicy(NoFocus);
        m_right->setPixmap(picture);
        m_right->setGeometry(294, 115, 16, 19);
        connect(m_right, SIGNAL(clicked()), this, SLOT(procRight(void)));
    }
    clearWFlags(WStyle_Minimize);
    if (!m_btnOK) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnOK = new NMQPushButton(this);
        m_btnOK->SetPixmap(down, gray);
        m_btnOK->setText(QObject::tr("Comfirm"));
        m_btnOK->setGeometry(80, 175, 60, 25);
        connect(m_btnOK, SIGNAL(clicked()), this, SLOT(procOk()));
    }
    if (!m_btnCancel) {
        QPixmap down;
        down.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_clk.png"));
        QPixmap gray;
        gray.convertFromImage(QImage(QString(EB_PICTURES) + "btn_bg_mac_gry.png"));
        m_btnCancel = new NMQPushButton(this);
        m_btnCancel->SetPixmap(down, gray);
        m_btnCancel->setText(QObject::tr("Concel"));
        m_btnCancel->setGeometry(180, 175, 60, 25);
        connect(m_btnCancel, SIGNAL(clicked()), this, SLOT(close()));
    }
    if (!m_search) {
        m_search = new QLabel(QObject::tr("Searching Text Files in USB and SD Card Space"), this);
        m_search->setGeometry(64, 79, 192, 56);
        m_search->setBackgroundMode(PaletteBase);
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "search1.png"));
        m_search->setPixmap(picture);
        m_search->setAlignment(AlignVCenter);
        m_search->hide();
    }
    if (!m_change) {
        m_change = new QLabel(QObject::tr("Changing Font"), this);
        m_change->setGeometry(95, 85, 120, 20);
        m_change->setBackgroundColor(white);
        m_change->setAlignment(AlignCenter);
        m_change->hide();
    }
    if (!m_wait) {
        m_wait = new QLabel(QObject::tr("Please Waiting ......"), this);
        m_wait->setGeometry(95, 110, 120, 20);
        m_wait->setBackgroundColor(white);
        m_wait->setAlignment(AlignCenter);
        m_wait->hide();
    }
    return 0;
}

/* Not called */
void FontSettingWnd::ReturnFileOperationWnd()
{
    WndController::Instance()->returnWnd();
}

/* The color at a place in colours.png, or -1 */
static inline int GetColorIndex(int x, int y)
{
    if (x < 56)
        return -1;
    if (x >= 281)
        return -1;
    if (y < 22)
        return -1;
    if (y >= 58)
        return -1;
    int i = (x - 56) / 16;
    if (y >= 38)
        i += 14;
    return i;
}

void FontSettingWnd::mousePressEvent(QMouseEvent *e)
{
    int i = GetColorIndex(e->x(), e->y());
    if (i != -1) {
        if ((unsigned int)i >= 28)
            i = 0;
        m_color = colors[i];
        QPainter p(this);
        drawColorCell(p);
        drawPreviewZoow(p);
    }
}

void FontSettingWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
        if (m_small->isChecked()) {
            m_large->setChecked(TRUE);
            m_fontSize = EB_FONT_24;
        } else if (m_middle->isChecked()) {
            m_small->setChecked(TRUE);
            m_fontSize = EB_FONT_12;
        } else if (m_large->isChecked()) {
            m_middle->setChecked(TRUE);
            m_fontSize = EB_FONT_16;
        }
        {
            QPainter p(this);
            drawPreviewZoow(p);
        }
        break;
    case Key_Down:
        if (m_small->isChecked()) {
            m_middle->setChecked(TRUE);
            m_fontSize = EB_FONT_16;
        } else if (m_middle->isChecked()) {
            m_large->setChecked(TRUE);
            m_fontSize = EB_FONT_24;
        } else if (m_large->isChecked()) {
            m_small->setChecked(TRUE);
            m_fontSize = EB_FONT_12;
        }
        {
            QPainter p(this);
            drawPreviewZoow(p);
        }
        break;
    case Key_Left:
        procLeft();
        break;
    case Key_Right:
        procRight();
        break;
    case Key_Return:
    case Key_Enter:
        procOk();
        break;
    case Key_Escape:
        close();
        break;
    case Key_F6:
        delete WndController::Instance();
        break;
    }
}

void FontSettingWnd::paintEvent(QPaintEvent *)
{
    QPixmap buffer(QSize(261, 38));
    QPainter p1(&buffer);
    QPixmap picture;
    picture.convertFromImage(QImage(QString(EB_PICTURES) + "colours.png"));
    p1.drawPixmap(0, 0, picture);
    QPainter p2(this);
    p2.drawPixmap(20, 22, buffer);
    procIni();
}
