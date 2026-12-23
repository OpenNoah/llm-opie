/* vlcaddleechdom.cpp: vlcAddLeechdom. See vlcaddleechdom.h. */

#include "vlcaddleechdom.h"
#include "nk2messagebox.h"
#include "vlcaddleechdomitem.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include <qlabel.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qvbox.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int vlcAddLeechdom::getAddYp(QString* name, double* mol, double* zhiliang, double* tiji,
                             QString* name2, double* mol2, double* zhiliang2, double* tiji2)
{
    *name = m_name;
    *mol = m_mol;
    *zhiliang = m_zhiliang;
    *tiji = m_tiji;
    *name2 = m_name2;
    *mol2 = m_mol2;
    *zhiliang2 = m_zhiliang2;
    *tiji2 = m_tiji2;
    return 1;
}

/* A page gets its contents when it is first shown. */
void vlcAddLeechdom::createData(QWidget* page)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (m_page[i] == page)
            break;
    }
    if (i == 6)
        return;
    if (!m_created[i]) {
        m_item[i]->createValue(i);
        m_created[i] = true;
    }
}

void vlcAddLeechdom::addLeechdom()
{
    m_added = true;
    m_name = "";
    m_mol = 0;
    m_zhiliang = 0;
    m_tiji = 0;
    m_name2 = "";
    m_mol2 = 0;
    m_zhiliang2 = 0;
    m_tiji2 = 0;
    m_added = m_item[m_tab->currentPageIndex()]->saveData();
    if (!m_added)
        return;
    m_item[m_tab->currentPageIndex()]->getAddYp(&m_name, &m_mol, &m_zhiliang, &m_tiji,
                                                &m_name2, &m_mol2, &m_zhiliang2, &m_tiji2);
    if (m_more)
        NK2MessageBox::message("", tr("\xcc\xed\xbc\xd3\xd2\xa9\xc6\xb7\xb3\xc9\xb9\xa6"), "", this, 0);   /* 添加药品成功 */
    else
        accept();
}

vlcAddLeechdom::~vlcAddLeechdom()
{
}

vlcAddLeechdom::vlcAddLeechdom(bool more, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_more = more;
    setCaption(tr("\xcc\xed\xbc\xd3\xd2\xa9\xc6\xb7"));   /* 添加药品 */
    setFixedSize(320, 240);
    m_tab = new QTabWidget(this);
    m_tab->setFixedSize(320, 194);
    QLabel* l = new QLabel(tr("\xc8\xdd\xc6\xf7\xc8\xdd\xbb\xfd"), this);   /* 容器容积 */
    l->setGeometry(10, m_tab->y() + m_tab->height(), 60, 20);
    QLabel* l2 = new QLabel(tr(QString::number(myrq[adjust_no]->d40) + "\xba\xc1\xc9\xfd"), this);   /* 毫升 */
    l2->setGeometry(l->x() + l->width(), l->y(), m_tab->width() / 2 - (l->x() + l->width()), 20);
    m_ok = new QPushButton(this);
    if (!m_more)
        m_ok->setText(tr("\xc8\xb7\xb6\xa8"));   /* 确定 */
    else
        m_ok->setText(tr("\xcc\xed\xbc\xd3"));   /* 添加 */
    m_ok->setGeometry(m_tab->width() / 2, l->y(), 40, 20);
    m_cancel = new QPushButton(this);
    if (!m_more)
        m_cancel->setText(tr("\xc8\xa1\xcf\xfb"));   /* 取消 */
    else
        m_cancel->setText(tr("\xb9\xd8\xb1\xd5"));   /* 关闭 */
    m_cancel->setGeometry(m_tab->width() / 4 * 3, l->y(), 40, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(addLeechdom()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    for (int i = 0; i < 6; i++) {
        m_created[i] = false;
        m_page[i] = new QVBox(m_tab);
        m_item[i] = new vlcAddLeechdomItem(i, m_page[i]);
    }
    m_tab->addTab(m_page[0], tr("\xb9\xcc\xcc\xe5"));   /* 固体 */
    m_tab->addTab(m_page[1], tr("\xd2\xba\xcc\xe5"));   /* 液体 */
    m_tab->addTab(m_page[2], tr("\xc6\xf8\xcc\xe5"));   /* 气体 */
    m_tab->addTab(m_page[3], tr("\xc8\xdc\xd6\xca"));   /* 溶质 */
    m_tab->addTab(m_page[4], tr("\xc8\xdc\xd2\xba"));   /* 溶液 */
    m_tab->addTab(m_page[5], tr("\xc0\xeb\xd7\xd3"));   /* 离子 */
    connect(m_tab, SIGNAL(currentChanged (QWidget *)), this, SLOT(createData(QWidget *)));
    createData(m_page[0]);
}
