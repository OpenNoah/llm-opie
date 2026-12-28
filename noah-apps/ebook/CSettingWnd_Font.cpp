/*
 * CSettingWnd_Font.cpp: CSettingWnd_Font (see CSettingWnd_Font.h).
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
#include "CSettingWnd_Font.h"

/* the colors in colours.png */
static const INT32 colors[28] = {
    0x000000, 0x848284, 0x840000, 0x848200, 0x008200, 0x008284, 0x000084, 0x840084, 0x848242, 0x004142,
    0x0082ff, 0x004184, 0x4200ff, 0x844100, 0xffffff, 0xc6c3c6, 0xff0000, 0xffff00, 0x00ff00, 0x00ffff,
    0x0000ff, 0xff00ff, 0xffff84, 0x00ff84, 0x84ffff, 0x8482ff, 0xff0084, 0xff8242
};
void CSettingWnd_Font::procBtnGroup(int id)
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

int CSettingWnd_Font::InitConstructData()
{
    setWFlags(WRepaintNoErase);
    setWFlags(WResizeNoErase);
    setWFlags(0);
    showMaximized();
    m_lblColor = new QLabel(QObject::tr("Font Color:"), this);
    m_lblColor->setGeometry(2, 3, 70, 20);
    m_lblColor->setAlignment(AlignRight | AlignVCenter);
    m_lblSize = new QLabel(QObject::tr("Font Size"), this);
    m_lblSize->setGeometry(2, 67, 70, 20);
    m_lblSize->setAlignment(AlignRight | AlignVCenter);
    if (!m_group) {
        m_group = new QButtonGroup(this);
        m_group->setGeometry(75, 65, 220, 20);
        m_group->setFrameShape(QFrame::NoFrame);
        connect(m_group, SIGNAL(clicked(int)), this, SLOT(procBtnGroup(int)));
    }
    if (!m_small) {
        m_small = new QRadioButton(QObject::tr("Small"), this, "m_pRadioButtonLittle");
        m_small->setFocusPolicy(NoFocus);
        m_small->setGeometry(80, 68, 75, 20);
    }
    m_group->insert(m_small, 1);
    if (!m_middle) {
        m_middle = new QRadioButton(QObject::tr("Middle"), this, "m_pRadioButtonMid");
        m_middle->setFocusPolicy(NoFocus);
        m_middle->setGeometry(155, 68, 75, 20);
    }
    m_group->insert(m_middle, 2);
    if (!m_large) {
        m_large = new QRadioButton(QObject::tr("Large"), this, "m_pRadioButtonLarge");
        m_large->setFocusPolicy(NoFocus);
        m_large->setGeometry(230, 68, 80, 20);
    }
    m_group->insert(m_large, 3);
    m_lblBackground = new QLabel(QObject::tr("BG Pic."), this);
    m_lblBackground->setGeometry(2, 115, 70, 20);
    m_lblBackground->setAlignment(AlignRight | AlignVCenter);
    if (!m_left) {
        QString resource = ((QString(getenv("OPIEDIR")) += QString("/")) += QString("pics/np1000/ebook/"));
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "arrow_left.png"));
        m_left = new QPushButton(this);
        m_left->setAutoDefault(FALSE);
        m_left->setFocusPolicy(NoFocus);
        m_left->setPixmap(picture);
        m_left->setGeometry(100, 115, 16, 19);
        connect(m_left, SIGNAL(clicked()), this, SLOT(procLeft(void)));
    }
    if (!m_right) {
        QString resource = ((QString(getenv("OPIEDIR")) += QString("/")) += QString("pics/np1000/ebook/"));
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + "arrow_right.png"));
        m_right = new QPushButton(this);
        m_right->setAutoDefault(FALSE);
        m_right->setFocusPolicy(NoFocus);
        m_right->setPixmap(picture);
        m_right->setGeometry(232, 115, 16, 19);
        connect(m_right, SIGNAL(clicked()), this, SLOT(procRight(void)));
    }
    clearWFlags(WStyle_Minimize);
    return 0;
}


CSettingWnd_Font::CSettingWnd_Font(QWidget *parent, T_ReadCfg &cfg) : QWidget(parent)
{
    m_fontSize = cfg.fontSize;
    m_color = cfg.color;
    m_background = cfg.background;
    m_left = 0;
    m_right = 0;
    m_small = 0;
    m_middle = 0;
    m_large = 0;
    m_group = 0;
    m_lblSize = 0;
    m_lblColor = 0;
    m_lblBackground = 0;
    m_unusedC0 = 0;
    InitConstructData();
}

CSettingWnd_Font::~CSettingWnd_Font()
{
}

void CSettingWnd_Font::procIni()
{
    switch (m_fontSize) {
    case EB_FONT_12:
        m_group->setButton(1);
        break;
    case EB_FONT_16:
        m_group->setButton(2);
        break;
    case EB_FONT_24:
        m_group->setButton(3);
        break;
    default:
        m_group->setButton(1);
        break;
    }
    QPainter p(this);
    drawColorCell(p);
    drawPreviewZoow(p);
}

void CSettingWnd_Font::procRight()
{
    if (m_background < 10)
        m_background++;
    else
        m_background = 0;
    QPainter p(this);
    drawPreviewZoow(p);
}

void CSettingWnd_Font::paintEvent(QPaintEvent *)
{
    QPixmap buffer(QSize(260, 38));
    QPainter p1(&buffer);
    QPixmap picture;
    picture.convertFromImage(QImage(QString(EB_PICTURES) + "colours.png"));
    p1.drawPixmap(0, 0, picture);
    QPainter p2(this);
    p2.drawPixmap(36, 24, buffer);
    procIni();
}

/* An example of the text on its background */
void CSettingWnd_Font::drawPreviewZoow(QPainter &p)
{
    if (m_background != 0) {
        char name[256];
        memset(name, 0, sizeof(name));
        if (m_background < 10)
            sprintf(name, "bg_0%d.png", (char)m_background);
        else
            sprintf(name, "bg_%d.png", (char)m_background);
        QPixmap preview(QSize(108, 60));
        QPainter p1(&preview);
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + name));
        p1.drawPixmap(0, 0, picture);
        QPainter p2(this);
        p2.drawPixmap(120, 95, preview);
    } else {
        p.setBrush(white);
        p.fillRect(120, 95, 108, 60, p.brush());
        p.setPen(black);
        p.drawRect(120, 95, 108, 60);
    }
    int x, y;
    switch (m_fontSize) {
    case EB_FONT_16:
        x = 141;
        y = 132;
        break;
    case EB_FONT_12:
        x = 151;
        y = 132;
        break;
    default:
        x = 128;
        y = 132;
        break;
    case EB_FONT_24:
        y = 137;
        x = 128;
        break;
    }
    QFont font = p.font();
    font.setPointSize(m_fontSize);
    p.setFont(font);
    p.setPen(QColor(m_color));
    p.drawText(x, y, QObject::tr("Text Preview"));
}

void CSettingWnd_Font::keyPressEvent(QKeyEvent *e)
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
    case Key_Escape:
        close();
        break;
    }
}

void CSettingWnd_Font::procLeft()
{
    if (m_background > 0)
        m_background--;
    else
        m_background = 10;
    QPainter p(this);
    drawPreviewZoow(p);
}

/* The color at a place in colours.png, or -1 */
static inline int GetColorIndex(int x, int y)
{
    if (x < 72)
        return -1;
    if (x >= 297)
        return -1;
    if (y < 24)
        return -1;
    if (y >= 60)
        return -1;
    int i = (x - 72) / 16;
    if (y >= 40)
        i += 14;
    return i;
}

void CSettingWnd_Font::drawColorCell(QPainter &p)
{
    p.setBrush(QColor(m_color));
    p.fillRect(38, 28, 29, 29, p.brush());
}

void CSettingWnd_Font::mousePressEvent(QMouseEvent *e)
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

/* Not called */
int CSettingWnd_Font::Activate()
{
    if (m_fontSize == EB_FONT_12) {
        m_small->setChecked(TRUE);
    } else if (m_fontSize == EB_FONT_24) {
        m_large->setChecked(TRUE);
    } else {
        m_middle->setChecked(TRUE);
    }
    showMaximized();
    procIni();
    return 0;
}
