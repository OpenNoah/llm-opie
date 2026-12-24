#include "vlcolordialog.h"

#include <qlabel.h>
#include <qpushbutton.h>
#include <qaccel.h>
#include <qevent.h>
#include <qnamespace.h>
#include <qpainter.h>
#include <qbrush.h>

/* The GBK strings (the vlmainwnd.cpp convention — hex escapes + comments). The caption = 颜色设置
 * ("colour settings"); the OK label = 确定; the Cancel label = 取消. */
#define GBK_CAPTION "\xd1\xd5\xc9\xab\xc9\xe8\xd6\xc3" /* 颜色设置 */
#define GBK_OK      "\xc8\xb7\xb6\xa8"
#define GBK_CANCEL  "\xc8\xa1\xcf\xfb"

int p_ColorArray[30][3] = {
    {255,255,255}, {200,200,200}, {150,150,150}, {100,100,100}, {50,50,50}, {0,0,0},
    {255,0,0}, {255,128,0}, {255,255,0}, {128,255,0}, {0,255,0}, {0,255,128},
    {128,0,0}, {128,64,0}, {128,128,0}, {64,128,0}, {0,128,0}, {0,128,64},
    {0,255,255}, {0,128,255}, {0,0,255}, {128,0,255}, {255,0,255}, {255,0,128},
    {0,128,128}, {0,64,128}, {0,0,128}, {64,0,128}, {128,0,128}, {128,0,64},
};

vlColorDialog::vlColorDialog(QColor color, QWidget *parent, char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{

    setFixedSize(180, 160);
    setCaption(tr(GBK_CAPTION));

    SetCustomButtons(0);

    if (sizeof(void *) == 4)
        *(uint *)((char *)this + 60) &= ~(WStyle_Minimize | WStyle_ContextHelp);
    else
        clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    /* THE 30-COLOUR GRID — the vendor's nested loops: the row counter s4
     * = 0,6,12,18,24 (y = s2 = 10+20·row), the column counter s1 = s4+col
     * (the palette idx), x = s0 = 10+25·col (10..135, exit at 160 → 6
     * cols); addColor(this, &palette[12·idx], x, y) — the 12 B = 3 ints. */
    for (int row = 0; row < 5; row++)
        for (int col = 0; col < 6; col++)
            addColor(p_ColorArray[row * 6 + col], 10 + 25 * col, 10 + 20 * row);

    m_preview = new QLabel(QString(""), this, 0, 0);

    m_preview->setGeometry(20, 120, 40, 30);
    m_preview->setBackgroundColor(color);

    m_okButton = new QPushButton(tr(GBK_OK), this, 0);
    m_okButton->setGeometry(80, 125, 40, 24);
    connect(m_okButton, SIGNAL(released ()), this, SLOT(clickOk()));

    m_cancelButton = new QPushButton(tr(GBK_CANCEL), this, 0);
    m_cancelButton->setGeometry(125, 125, 40, 24);
    connect(m_cancelButton, SIGNAL(released ()), this, SLOT(close()));
    /* The accelerator — new QAccel(this) (parented → auto-deleted; NO
     * member) → insertItem(Key_Enter = 0x1005 = 4101, -1) (qnamespace.h:
     * 247) → connectItem(the returned id, this, "clickOk()") — the Enter
     * key confirms. */
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter, -1), this, SLOT(clickOk()));
}

/* Nobody calls it. */
vlColorDialog::vlColorDialog(QWidget *parent, char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    vlColorDialog(Qt::white, parent, name);
}

vlColorDialog::~vlColorDialog()
{

}

QColor vlColorDialog::getColor()
{

    return m_preview->backgroundColor();
}

void vlColorDialog::showChoiceColor(const QColor &color)
{

    m_preview->setBackgroundColor(color);
}

void vlColorDialog::clickOk()
{

    emit selected(m_preview->backgroundColor());
    accept();
}

void vlColorDialog::mouseReleaseEvent(QMouseEvent* e)
{

    QWidget::mouseReleaseEvent(e);
}

void vlColorDialog::addColor(const int *rgb, int x, int y)
{

    QColor c(rgb[0], rgb[1], rgb[2]);
    ColorPanelButton *b = new ColorPanelButton(c, x, y, this, 0, false);
    connect(b, SIGNAL(selected (const QColor &)), this, SLOT(showChoiceColor(const QColor &)));
}

ColorPanelButton::ColorPanelButton(const QColor &color, int x, int y,
                                   QWidget *parent, const char *name,
                                   bool active)
    : QFrame(parent, name, WFlags(active), TRUE)
{

    m_color = color;
    setGeometry(x, y, 20, 20);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{

}

void ColorPanelButton::setActive(bool b)
{

    m_active = b;
    if (m_active)
        setFrameStyle(50);
    else
        setFrameStyle(0);
}

void ColorPanelButton::paintEvent(QPaintEvent* e)
{

    QFrame::paintEvent(e);
    QPainter p;
    p.begin(this);
    p.fillRect(2, 2, 18, 18, QBrush(m_color, Qt::SolidPattern));   /* temporary */
    p.setPen(Qt::black);
    p.drawRect(2, 2, 18, 18);
    p.end();
}

void ColorPanelButton::enterEvent(QEvent *)
{

    if (m_active)
        return;
    setFrameStyle(50);
}

void ColorPanelButton::leaveEvent(QEvent *)
{

    if (m_active)
        return;
    setFrameStyle(0);
}

void ColorPanelButton::mousePressEvent(QMouseEvent* e)
{

    QWidget::mousePressEvent(e);
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent *)
{

    emit selected(m_color);
}
