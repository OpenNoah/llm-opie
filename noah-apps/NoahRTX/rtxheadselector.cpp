#include "nk2pub.h"
#include "rtxheadselector.h"

#include <qlabel.h>

#include "noahrtx.h"
#include "rtxfacepanel.h"
#include "rtxiconview.h"

RTXHeadSelector::RTXHeadSelector(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 0, TRUE)
{
    initUI();
}

RTXHeadSelector::~RTXHeadSelector()
{
}

void RTXHeadSelector::initUI()
{
    setCaption(tr("更改头像"));
    QWidget *panel = new QWidget(this);
    panel->setBackgroundPixmap(rtxLoadPixmap("headselector_bg"));
    panel->setGeometry(3, 3, 313, 207);
    QLabel *label = new QLabel(tr("请选择头像:"), panel);
    PARENT_BACKGROUND(label, panel)
    label->setGeometry(10, 6, 80, 18);
    m_current = -1;
    m_face = new RTXFaceLabel(panel);
    QImage normal = rtxLoadImage("facepanel_big");
    m_face->setBasemapNormal(normal);
    QImage click = rtxLoadImage("facepanel_big_clk");
    m_face->setBasemapClick(click);
    m_face->setFocusPolicy(NoFocus);
    m_view = new RTXIconView(panel);
    PARENT_BACKGROUND(m_view, panel)
    m_view->setIconWidth(25);
    m_view->setIconHeight(25);
    m_ok = new QPushButton(tr("确定"), panel);
    m_cancel = new QPushButton(tr("取消"), panel);
    m_face->setGeometry(12, 70, 60, 60);
    m_view->setGeometry(82, 33, 218, 140);
    m_ok->setGeometry(85, 170, 50, 23);
    m_cancel->setGeometry(175, 170, 50, 23);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(accept()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_view, SIGNAL(clicked(int)), this, SLOT(procSelected(int)));
    loadHead();
}

// CustomHead/0.png, 1.png ... until one is missing
void RTXHeadSelector::loadHead()
{
    int i = 0;
    QImage img = rtxFaceImage(i);
    while (!img.isNull()) {
        m_view->addItem(img);
        i++;
        img = rtxFaceImage(i);
    }
}

int RTXHeadSelector::currentItem()
{
    return m_current;
}

void RTXHeadSelector::setCurrentItem(int head)
{
    if (m_current == head || head == -1)
        return;
    m_current = head;
    QImage img = rtxFaceImage(head);
    m_face->setFace(img);
    m_view->item(head)->setFocus();
}

void RTXHeadSelector::procSelected(int head)
{
    setCurrentItem(head);
}

int RTXHeadSelector::select(int head, QWidget *parent)
{
    RTXHeadSelector wnd(parent);
    wnd.setCurrentItem(head);
    if (wnd.exec(TRUE) == QDialog::Accepted)
        return wnd.currentItem();
    return -1;
}
