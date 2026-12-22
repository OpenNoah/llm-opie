// TVOptionPreview (see tvoptionpreview.h): vendor object 10.

#include "tvoptionpreview.h"
#include "tvframelabel.h"
#include "tvskinbutton.h"
#include "tvpublic.h"
#include <qlayout.h>
#include <stdio.h>

void TVOptionPreview::setFontColor(long color)
{
    m_fontColor = color;
    QPalette pal(m_label->palette());
    pal.setColor(QColorGroup::Foreground, QColor((QRgb)m_fontColor));
    m_label->setPalette(pal);
}

void TVOptionPreview::setFontSize(int size)
{
    m_fontSize = size;
    QFont f(m_label->font());
    f.setPixelSize(m_fontSize);
    m_label->setFont(f);
}

void TVOptionPreview::setBackgroundPicture(int n)
{
    char name[8];
    m_background = n;
    sprintf(name, "bg_%02d", n);
    QPixmap pm = tvLoadPixmap(QString(name));
    m_label->setBackgroundPixmap(pm);
    m_left->setEnabled(m_background != 0);
    m_right->setEnabled(m_background != 10);
}

void TVOptionPreview::procRightBtnClicked()
{
    if (m_background < 10)
        m_background++;
    setBackgroundPicture(m_background);
}

void TVOptionPreview::procLeftBtnClicked()
{
    if (m_background > 0)
        m_background--;
    setBackgroundPicture(m_background);
}

void TVOptionPreview::initUI()
{
    m_label = new TVFrameLabel(tr("Text Preview"), this, 0, 0);
    m_label->setAlignment(AlignCenter);
    QPixmap normal = tvLoadPixmap(QString("ARROW_LEFT_NOR"));
    QPixmap pressed = tvLoadPixmap(QString("ARROW_LEFT_CLK"));
    QPixmap disabled = tvLoadPixmap(QString("ARROW_LEFT_GRY"));
    m_left = new TVSkinButton(this, normal, pressed, disabled, QString(""), FALSE, 0);
    m_left->setFixedSize(16, 19);
    connect(m_left, SIGNAL(clicked()), this, SLOT(procLeftBtnClicked()));
    normal = tvLoadPixmap(QString("ARROW_RIGHT_NOR"));
    pressed = tvLoadPixmap(QString("ARROW_RIGHT_CLK"));
    disabled = tvLoadPixmap(QString("ARROW_RIGHT_GRY"));
    m_right = new TVSkinButton(this, normal, pressed, disabled, QString(""), FALSE, 0);
    m_right->setFixedSize(16, 19);
    connect(m_right, SIGNAL(clicked()), this, SLOT(procRightBtnClicked()));
    QHBoxLayout *layout = new QHBoxLayout(this, 0, -1, 0);
    layout->addWidget(m_left, 0, 0);
    layout->addWidget(m_label, 0, 0);
    layout->addWidget(m_right, 0, 0);
    layout->setSpacing(2);
    layout->setMargin(2);
}

TVOptionPreview::TVOptionPreview(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_fontColor(0), m_fontSize(16), m_background(0)
{
    initUI();
}
