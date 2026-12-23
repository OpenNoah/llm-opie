/* vlcsearchequation.cpp: vlcSearchEquation. See vlcsearchequation.h. */

#include "vlcsearchequation.h"
#include <qcheckbox.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vlcSearchEquation::getSearchSet(bool* lizi, bool* kuozhan, int* way)
{
    *lizi = m_lizi;
    *kuozhan = m_kuozhan;
    *way = m_way;
}

vlcSearchEquation::~vlcSearchEquation()
{
}

void vlcSearchEquation::saveData()
{
    m_lizi = m_liziCheck->isChecked();
    m_kuozhan = m_kuozhanCheck->isChecked();
    m_way = m_group.id(m_group.selected());
    accept();
}

vlcSearchEquation::vlcSearchEquation(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    int y = 10;
    setGeometry(54, 40, 212, 160);
    setCaption(tr("\xcb\xd1\xcb\xf7\xb7\xbd\xb3\xcc\xca\xbd"));   /* 搜索方程式 */
    m_liziCheck = new QCheckBox(tr("\xbf\xbc\xc2\xc7\xc0\xeb\xd7\xd3\xb7\xb4\xd3\xa6"), this);   /* 考虑离子反应 */
    m_liziCheck->setGeometry(15, y, 212, 21);
    y += m_liziCheck->height() + 5;
    m_kuozhanCheck = new QCheckBox(tr("\xbf\xbc\xc2\xc7\xc0\xa9\xd5\xb9\xb7\xbd\xb3\xcc\xca\xbd"), this);   /* 考虑扩展方程式 */
    m_kuozhanCheck->setGeometry(15, y, 212, 21);
    y += m_kuozhanCheck->height() + 5;
    m_source = new QRadioButton(tr("\xb8\xf9\xbe\xdd\xb7\xb4\xd3\xa6\xce\xef\xcb\xd1\xcb\xf7"), this);   /* 根据反应物搜索 */
    m_source->setGeometry(15, y, 212, 21);
    y += m_source->height() + 5;
    m_both = new QRadioButton(tr("\xb8\xf9\xbe\xdd\xb7\xb4\xd3\xa6\xce\xef\xba\xcd\xc9\xfa\xb3\xc9\xce\xef\xcb\xd1\xcb\xf7"), this);   /* 根据反应物和生成物搜索 */
    m_both->setGeometry(15, y, 212, 21);
    y += m_both->height() + 5;
    m_ok = new QPushButton(tr("\xcb\xd1\xcb\xf7"), this);   /* 搜索 */
    m_ok->setGeometry(width() / 3, y, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 3 * 2, y, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(close ()));
    m_group.insert(m_source);
    m_group.insert(m_both);
    m_group.setButton(0);
}
