/* vlpchoicehualun.cpp -- vlpChoiceHuaLun, the choice of the pulleys. */

#include "vlpchoicehualun.h"
#include "vlptools.h"

/* The pulleys in the two pictures (names ours). */
static QRect s_rectDing1(2, 2, 41, 37);
static QRect s_rectDing2(50, 2, 39, 55);
static QRect s_rectDong1(13, 13, 21, 34);
static QRect s_rectDong2(61, 4, 19, 54);

int vlpChoiceHuaLun::getChoice()
{
    return m_iChoice;
}

void vlpChoiceHuaLun::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    QPoint pnt = e->pos();
    m_iChoice = -1;
    if (m_type == HT_DING) {
        if (s_rectDing1.contains(pnt))
            m_iChoice = 1;
        else if (s_rectDing2.contains(pnt))
            m_iChoice = 2;
    } else if (m_type == HT_DONG) {
        if (s_rectDong1.contains(pnt))
            m_iChoice = 1;
        else if (s_rectDong2.contains(pnt))
            m_iChoice = 2;
    }
    if (m_iChoice >= 0)
        accept();
}

vlpChoiceHuaLun::~vlpChoiceHuaLun()
{
}

vlpChoiceHuaLun::vlpChoiceHuaLun(HUALUN_TYPE type, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_type = type;
    m_iChoice = 0;
    QPixmap pix;
    if (m_type == HT_DING) {
        setCaption(tr("\xd1\xa1\xd4\xf1\xb6\xa8\xbb\xac\xc2\xd6"  /* 选择定滑轮 */));
        pix = vlpLoadPixmap("res/f_hl_din");
    } else if (m_type == HT_DONG) {
        setCaption(tr("\xd1\xa1\xd4\xf1\xb6\xaf\xbb\xac\xc2\xd6"  /* 选择动滑轮 */));
        pix = vlpLoadPixmap("res/f_hl_don");
    } else {
        setCaption(tr("\xbb\xac\xc2\xd6\xc0\xe0\xd0\xcd\xb2\xbb\xd5\xfd\xc8\xb7"  /* 滑轮类型不正确 */));
    }
    if (pix.isNull()) {
        setFixedSize(212, 214);
    } else {
        setBackgroundPixmap(pix);
        setFixedSize(pix.size());
    }
}
