/* vlpzhongwu.cpp -- vlpZhongWu, the choice of the thing a pulley lifts. */

#include "vlpzhongwu.h"
#include "vlptools.h"

/* The things in the picture (names ours). */
static QRect s_rectWoodBox(8, 33, 22, 17);
static QRect s_rectIronBox(54, 33, 22, 17);
static QRect s_rectWaterBarrel(92, 20, 27, 30);

PULLEY_HEAVY_TYPE vlpZhongWu::getChoice()
{
    return m_choice;
}

void vlpZhongWu::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    QPoint pnt = e->pos();
    if (s_rectWoodBox.contains(pnt))
        m_choice = PHT_WOOD_BOX;
    else if (s_rectIronBox.contains(pnt))
        m_choice = PHT_IRON_BOX;
    else if (s_rectWaterBarrel.contains(pnt))
        m_choice = PHT_WATER_BARREL;
    else
        return;
    accept();
}

vlpZhongWu::~vlpZhongWu()
{
}

vlpZhongWu::vlpZhongWu(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    setCaption(tr("\xd1\xa1\xd4\xf1\xd6\xd8\xce\xef"  /* 选择重物 */));
    QPixmap pix = vlpLoadPixmap("res/f_hl_g");
    if (pix.isNull()) {
        setFixedSize(256, 214);
    } else {
        setBackgroundPixmap(pix);
        setFixedSize(pix.size());
    }
}
