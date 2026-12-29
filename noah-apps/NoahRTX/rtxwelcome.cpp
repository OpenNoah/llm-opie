#include "nk2pub.h"
#include "rtxwelcome.h"

#include <qfont.h>

#include "nk2skinbutton.h"
#include "noahrtx.h"

RTXWelcome::RTXWelcome(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    QFont f = font();
    f.setPixelSize(16);
    setFont(f);
    m_title = new QLabel(tr("欢迎使用诺亚即时通"), this);
    f.setPixelSize(24);
    m_title->setFont(f);
    m_title->setGeometry(10, 15, 270, 40);
    m_home = new QLabel(tr("诺亚教育网站 :"), this);
    m_home->setGeometry(22, 75, 270, 18);
    // vendor: disabled, a click does not open the page
    QPixmap pm;
    NK2SkinButton *home = new NK2SkinButton(this, pm, pm, pm, tr("http://www.noahedu.com"));
    home->setEnabled(FALSE);
    home->setGrayTextColor(Qt::blue);
    home->setGeometry(22, 97, 270, 18);
    home->setTextColor(Qt::blue);
    home->setTextUnderLine(TRUE);
    connect(home, SIGNAL(clicked()), this, SLOT(procOpenHome()));
}

void RTXWelcome::setBackgroundPixmap(const QPixmap &pm)
{
    QWidget::setBackgroundPixmap(pm);
    if (backgroundPixmap()) {
        m_title->setBackgroundOrigin(ParentOrigin);
        m_home->setBackgroundOrigin(ParentOrigin);
        m_title->setBackgroundPixmap(*backgroundPixmap());
        m_home->setBackgroundPixmap(*backgroundPixmap());
    }
}

void RTXWelcome::procOpenHome()
{
    execIE("http://www.noahedu.com");
}
