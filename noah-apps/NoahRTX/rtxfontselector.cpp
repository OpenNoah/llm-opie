#include "nk2pub.h"
#include "rtxfontselector.h"

#include <qfont.h>

#include "noahrtx.h"
#include "rtxcolorpanel.h"

static QString s_fonts[] = { "HF_ZhiHei", "HF_Song", "" };
static const int s_sizes[] = { 9, 12, 14, 15, 24, 0 };

RTXFontSelector::RTXFontSelector(QWidget *parent, const char *name)
    : QWidget(parent, name, WType_Popup)
{
    initUI();
}

RTXFontSelector::~RTXFontSelector()
{
}

void RTXFontSelector::initUI()
{
    QFont f = font();
    f.setPixelSize(12);
    setFont(f);
    m_nameLabel = new QLabel(tr("字体 :"), this);
    m_sizeLabel = new QLabel(tr("大小 :"), this);
    m_colorLabel = new QLabel(tr("颜色 :"), this);
    m_color = new RTXColorLabel(0, this);
    m_color->setClickable(FALSE);
    QImage img = rtxLoadImage("color_bg");
    m_color->setBasemapNormal(img);
    img = rtxLoadImage("color_clk_bg");
    m_color->setBasemapClick(img);
    m_names = new QComboBox(this);
    connect(m_names, SIGNAL(activated (int)), this, SLOT(procFontNameChanged(int)));
    m_sizes = new QComboBox(this);
    connect(m_sizes, SIGNAL(activated (int)), this, SLOT(procFontSizeChanged(int)));
    m_colors = new RTXColorPanel(this);
    connect(m_colors, SIGNAL(color(int)), this, SLOT(procColorChanged(int)));
    connect(m_colors, SIGNAL(color(int)), this, SIGNAL(fontColorChanged(int)));
    m_nameLabel->setGeometry(10, 5, 40, 22);
    m_names->setGeometry(50, 5, 80, 22);
    m_sizeLabel->setGeometry(135, 5, 40, 22);
    m_sizes->setGeometry(175, 5, 45, 22);
    m_colorLabel->setGeometry(10, 32, 40, 22);
    m_color->setGeometry(50, 32, 24, 24);
    m_colors->setGeometry(4, 59, 222, 70);
    for (int i = 0; s_sizes[i] != 0; i++)
        m_sizes->insertItem(QString::number(s_sizes[i]));
    for (int i = 0; s_fonts[i] != ""; i++)
        m_names->insertItem(fontNameENtoCN(s_fonts[i]));
}

void RTXFontSelector::setFontName(QString name)
{
    int index = -1;
    for (int i = 0; s_fonts[i] != ""; i++) {
        if (s_fonts[i] == name) {
            index = i;
            break;
        }
    }
    m_names->setCurrentItem(index);
}

void RTXFontSelector::setFontSize(int size)
{
    int index = -1;
    for (int i = 0; s_sizes[i] != 0; i++) {
        if (s_sizes[i] == size) {
            index = i;
            break;
        }
    }
    m_sizes->setCurrentItem(index);
}

void RTXFontSelector::setFontColor(int color)
{
    procColorChanged(color);
}

void RTXFontSelector::procColorChanged(int color)
{
    m_color->setColor(color);
}

void RTXFontSelector::procFontSizeChanged(int index)
{
    emit fontSizeChanged(m_sizes->text(index).toInt());
}

void RTXFontSelector::procFontNameChanged(int index)
{
    emit fontNameChanged(s_fonts[index]);
}

void RTXFontSelector::setBackgroundPixmap(const QPixmap &pm)
{
    QWidget::setBackgroundPixmap(pm);
    if (backgroundPixmap()) {
        m_nameLabel->setBackgroundOrigin(ParentOrigin);
        m_sizeLabel->setBackgroundOrigin(ParentOrigin);
        m_colorLabel->setBackgroundOrigin(ParentOrigin);
        m_colors->setBackgroundOrigin(ParentOrigin);
        m_nameLabel->setBackgroundPixmap(*backgroundPixmap());
        m_sizeLabel->setBackgroundPixmap(*backgroundPixmap());
        m_colorLabel->setBackgroundPixmap(*backgroundPixmap());
        m_colors->setBackgroundPixmap(*backgroundPixmap());
    }
}

// Size in points -> the size of <font>
int fontSizeToNum(QString name, int size)
{
    if (name == "Noah") {
        if (size <= 12)
            return 4;
        if (size <= 16)
            return 5;
        return 6;
    }
    if (size < 9)
        return 1;
    if (size == 9)
        return 2;
    if (size == 12)
        return 3;
    if (size == 14)
        return 4;
    if (size == 15)
        return 5;
    if (size == 24)
        return 6;
    if (size > 24)
        return 7;
    return 3;
}

QString fontNameENtoCN(QString name)
{
    if (name == "Noah")
        return GBK_QSTRING("点阵字体");
    if (name == "HF_ZhiHei")
        return GBK_QSTRING("直黑");
    if (name == "HF_Song")
        return GBK_QSTRING("宋体");
    return name;
}
