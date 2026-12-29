// Dialog: one of the fixed colours, from a small grid.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qbrush.h>
#include <qdialog.h>
#include <qframe.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpushbutton.h>

#include "dmsglobals.h"
#include "nk2colordialog.h"
#include "windowdecorationinterface.h"

// red, green, blue
int p_ColorArray[30][3] = {
    { 255, 255, 255 }, { 200, 200, 200 }, { 150, 150, 150 }, { 100, 100, 100 }, { 50, 50, 50 },
    { 0, 0, 0 }, { 255, 0, 0 }, { 255, 128, 0 }, { 255, 255, 0 }, { 128, 255, 0 },
    { 0, 255, 0 }, { 0, 255, 128 }, { 128, 0, 0 }, { 128, 64, 0 }, { 128, 128, 0 },
    { 64, 128, 0 }, { 0, 128, 0 }, { 0, 128, 64 }, { 0, 255, 255 }, { 0, 128, 255 },
    { 0, 0, 255 }, { 128, 0, 255 }, { 255, 0, 255 }, { 255, 0, 128 }, { 0, 128, 128 },
    { 0, 64, 128 }, { 0, 0, 128 }, { 64, 0, 128 }, { 128, 0, 128 }, { 128, 0, 64 }
};

NK2ColorDialog::NK2ColorDialog(const QColor &color, QWidget *parent, const char *name)
    : QDialog(parent, name, true)
{
    setBackgroundColor(Qt::white);
    setCaption(tr("设置颜色"));
    setFont(QFont("times", 16, 50));
    setFixedSize(200, 140);
    m_168 = color;
    m_176 = new QWidget(this);
    m_176->setBackgroundColor(Qt::white);
    m_180 = new QGridLayout(m_176, 5, 6, 3, 2);
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 6; j++)
            addColor(p_ColorArray[i * 6 + j], i, j);
    }
    m_184 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_184->setFixedSize(46, 21);
    m_184->setFont(QFont("times", 14, 50));
    m_188 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_188->setFixedSize(46, 21);
    m_188->setFont(QFont("times", 14, 50));
    m_192 = new QLabel(this);
    m_192->setFixedSize(40, 19);
    m_192->setBackgroundColor(color);
    connect(m_184, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_188, SIGNAL(clicked()), this, SLOT(reject()));
    QHBoxLayout *layout = new QHBoxLayout();
    layout->addStretch();
    layout->addWidget(m_176);
    layout->addStretch();
    QHBoxLayout *layout2 = new QHBoxLayout();
    layout2->addStretch();
    layout2->addWidget(m_192);
    layout2->addStretch();
    layout2->addWidget(m_184);
    layout2->addStretch();
    layout2->addWidget(m_188);
    layout2->addStretch();
    QVBoxLayout *layout3 = new QVBoxLayout(this);
    layout3->addLayout(layout);
    layout3->addLayout(layout2);
    layout3->addStretch();
}

void NK2ColorDialog::addColor(const int *n, int n2, int n3)
{
    QColor color(n[0], n[1], n[2]);
    ColorPanelButton *colorPanelButton = new ColorPanelButton(color, n2 * 6 + n3, m_176);
    connect(colorPanelButton, SIGNAL(selected(const QColor&, int)), this, SLOT(buttonSelected(const QColor&, int)));
    m_180->addWidget(colorPanelButton, n2, n3);
}

ColorPanelButton::ColorPanelButton(const QColor &color, int n, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    m_188 = color;
    m_200 = n;
    setFixedSize(24, 24);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{
}

void ColorPanelButton::paintEvent(QPaintEvent *e)
{
    QFrame::paintEvent(e);
    QPainter painter;
    painter.begin((QPaintDevice *)this);
    painter.fillRect(2, 2, 20, 20, QBrush(m_188));
    painter.setPen(Qt::black);
    painter.drawRect(2, 2, 20, 20);
    painter.end();
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent *e)
{
    selected(m_188, m_200);
}

void ColorPanelButton::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
}

NK2ColorDialog::~NK2ColorDialog()
{
}

void NK2ColorDialog::buttonSelected(const QColor &color, int n)
{
    m_168 = color;
    colorSelected(m_168, n);
    m_192->setBackgroundColor(color);
}

QString NK2ColorDialog::GetButtonImageSrc(WindowDecorationInterface::Button button, int n) const
{
    return QString("");
}

void ColorPanelButton::setActive(bool ok)
{
    m_196 = ok;
    if (m_196)
        setFrameStyle(Panel | Sunken);
    else
        setFrameStyle(NoFrame);
}

void ColorPanelButton::enterEvent(QEvent *e)
{
    if (!m_196)
        setFrameStyle(Panel | Sunken);
}

void ColorPanelButton::leaveEvent(QEvent *e)
{
    if (!m_196)
        setFrameStyle(NoFrame);
}

void NK2ColorDialog::ButtonClicked(WindowDecorationInterface::Button button)
{
}

void NK2ColorDialog::enterBtnClicked()
{
    accept();
}
