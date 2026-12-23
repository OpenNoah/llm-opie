/* vlcequationsearch.cpp: vlcEquationSearch. See vlcequationsearch.h. */

#include "vlcequationsearch.h"
#include "vlcdata.h"
#include "vlcedittable.h"
#include <qheader.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vlcEquationSearch::~vlcEquationSearch()
{
}

/* 1 when every product typed in is in equation no, else -1. An empty coefficient matches any. */
int vlcEquationSearch::m_find_scw(int no)
{
    int i;
    int found = 0;
    QString s;
    for (i = 0; i < m_scw->numRows(); i++) {
        int n = m_scw->text(i, 0).toInt();
        s = m_scw->text(i, 1);
        if (s.isEmpty())
            break;
        for (int j = 0; j < all_fcs[no]->target_count; j++) {
            if ((n == 0 || n == all_fcs[no]->i_target[j]) && all_fcs[no]->a_target[j].find(s, 0, false) >= 0) {
                found++;
                break;
            }
        }
    }
    if (i == 0)
        return -1;
    if (i == found)
        return 1;
    return -1;
}

/* The same for the reactants. */
int vlcEquationSearch::m_find_fyw(int no)
{
    int i;
    int found = 0;
    QString s;
    for (i = 0; i < m_fyw->numRows(); i++) {
        int n = m_fyw->text(i, 0).toInt();
        s = m_fyw->text(i, 1);
        if (s.isEmpty())
            break;
        for (int j = 0; j < all_fcs[no]->source_count; j++) {
            if ((n == 0 || n == all_fcs[no]->i_source[j]) && all_fcs[no]->a_source[j].find(s, 0, false) >= 0) {
                found++;
                break;
            }
        }
    }
    if (i == 0)
        return -1;
    if (i == found)
        return 1;
    return -1;
}

void vlcEquationSearch::addLeechdom()
{
    m_ok->setFocus();
    int i;
    int way = m_group.id(m_group.selected());
    m_answer.clear();
    switch (way) {
    case 0:
        for (i = 0; i < all_fcs_count; i++) {
            if (m_find_fyw(i) == 1)
                m_answer.append(i);
        }
        break;
    case 1:
        for (i = 0; i < all_fcs_count; i++) {
            if (m_find_scw(i) == 1)
                m_answer.append(i);
        }
        break;
    case 2:
        for (i = 0; i < all_fcs_count; i++) {
            if (m_find_scw(i) == 1 && m_find_fyw(i) == 1)
                m_answer.append(i);
        }
        break;
    }
    accept();
}

vlcEquationSearch::vlcEquationSearch(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setCaption(tr("\xb2\xe9\xd1\xaf\xb7\xbd\xb3\xcc\xca\xbd"));   /* 查询方程式 */
    setFixedSize(320, 240);
    m_answer.clear();
    int w = width() / 2 - 5;
    int h = height() - 120;
    m_fyw = new vlcEditTable(10, 2, this);
    m_fyw->setGeometry(5, 3, w, h);
    m_fyw->setLeftMargin(0);
    m_fyw->horizontalHeader()->setLabel(0, tr("\xb7\xb4\xd3\xa6\xcf\xb5\xca\xfd"));   /* 反应系数 */
    m_fyw->horizontalHeader()->setLabel(1, tr("\xb7\xb4\xd3\xa6\xce\xef"));   /* 反应物 */
    m_fyw->setColumnWidth(0, w * 30 / 100);
    m_fyw->setColumnWidth(1, w * 60 / 100);
    connect(m_fyw, SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_fyw, SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
    m_scw = new vlcEditTable(10, 2, this);
    m_scw->setGeometry(m_fyw->x() + m_fyw->width() + 4, 3, w, h);
    m_scw->setLeftMargin(0);
    m_scw->horizontalHeader()->setLabel(0, tr("\xb7\xb4\xd3\xa6\xcf\xb5\xca\xfd"));   /* 反应系数 */
    m_scw->horizontalHeader()->setLabel(1, tr("\xc9\xfa\xb3\xc9\xce\xef"));   /* 生成物 */
    m_scw->setColumnWidth(0, w * 30 / 100);
    m_scw->setColumnWidth(1, w * 60 / 100);
    connect(m_scw, SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_scw, SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
    m_fyw->verticalHeader()->hide();
    m_scw->verticalHeader()->hide();
    int x = 5;
    int y = m_scw->height() + 13;
    m_radio[0] = new QRadioButton(tr("\xb8\xf9\xbe\xdd\xb7\xb4\xd3\xa6\xce\xef\xb2\xe9\xd1\xaf"), this);   /* 根据反应物查询 */
    m_radio[0]->setGeometry(x, y, 140, 20);
    x += m_radio[0]->width() + 10;
    m_radio[1] = new QRadioButton(tr("\xb8\xf9\xbe\xdd\xc9\xfa\xb3\xc9\xce\xef\xb2\xe9\xd1\xaf"), this);   /* 根据生成物查询 */
    m_radio[1]->setGeometry(x, y, 160, 20);
    x = 5;
    y += 22;
    m_radio[2] = new QRadioButton(tr("\xb8\xf9\xbe\xdd\xb7\xb4\xd3\xa6\xce\xef\xba\xcd\xc9\xfa\xb3\xc9\xce\xef\xb2\xe9\xd1\xaf"), this);   /* 根据反应物和生成物查询 */
    m_radio[2]->setGeometry(x, y, 160, 20);
    for (int i = 0; i < 3; i++)
        m_group.insert(m_radio[i]);
    m_group.setButton(0);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 2, m_radio[2]->y() + m_radio[2]->height(), 40, 22);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(addLeechdom()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 4 * 3, m_ok->y(), 40, 22);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
}
