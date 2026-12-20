/*
 * qpetcontentratiobtn.cpp: QPetContentRatioBtn (vendor TU 0x61f010..0x61fd08).
 *
 * The source order is chosen so that GCC 4.1's cgraph output order (callers
 * of a shared callee come out in reverse) matches the vendor's addresses.
 */
#include "qpetcontentratiobtn.h"
#include "mybutton.h"

int QPetContentRatioBtn::GetCurPos()
{
    return cur_pos;
}

int QPetContentRatioBtn::GetPageLen()
{
    return page_len;
}

QPetContentRatioBtn::QPetContentRatioBtn(QWidget *parent, const char *name)
    : QWidget(parent, name, 0)
{
    cur_pos = 0;
    length = 0;
    page_len = 1;
    QWidget::setGeometry(230, 35, 20, 53);
    up_btn = new myButton(this, 0, 0, 0, 20, 20,
                          "/mnt/Data/pe/icons/public/ClickUp.png",
                          "/mnt/Data/pe/icons/public/ClickUp_Down.png", 0, 64,
                          "/mnt/Data/pe/icons/public/ClickUp_Disable.png", true);
    connect(up_btn, SIGNAL(clicked()), this, SLOT(UpArrowClicked()));
    down_btn = new myButton(this, 0, 0, 33, 20, 20,
                            "/mnt/Data/pe/icons/public/ClickDown.png",
                            "/mnt/Data/pe/icons/public/ClickDown_Down.png", 0, 64,
                            "/mnt/Data/pe/icons/public/ClickDown_Disable.png", true);
    connect(down_btn, SIGNAL(clicked()), this, SLOT(DownArrowClicked()));
    QWidget::show();
}
QPetContentRatioBtn::~QPetContentRatioBtn()
{
}

/* Vendor quirk: Changed() is emitted even when the position did not move
 * (likewise in UpArrowClicked() at position 0). */
void QPetContentRatioBtn::DownArrowClicked()
{
    if (cur_pos + page_len < length)
        cur_pos += page_len;
    emit Changed(cur_pos);
    UpdateUI();
}

void QPetContentRatioBtn::UpArrowClicked()
{
    if (cur_pos > 0)
        cur_pos -= page_len;
    if (cur_pos < 0)
        cur_pos = 0;
    emit Changed(cur_pos);
    UpdateUI();
}

void QPetContentRatioBtn::SetCurPos(int pos)
{
    cur_pos = pos;
    UpdateUI();
}

void QPetContentRatioBtn::SetLength(int len)
{
    length = len;
    UpdateUI();
}

void QPetContentRatioBtn::SetPageLen(int len)
{
    if (len > 0) {
        page_len = len;
        UpdateUI();
    }
}

void QPetContentRatioBtn::paintEvent(QPaintEvent *e)
{
    UpdateUI();
}

void QPetContentRatioBtn::UpdateUI()
{
    up_btn->set_enable(cur_pos > 0);
    down_btn->set_enable(cur_pos + page_len < length);
}

