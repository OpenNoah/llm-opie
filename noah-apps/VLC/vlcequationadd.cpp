/* vlcequationadd.cpp: vlcEquationAdd. See vlcequationadd.h. */

#include "vlcequationadd.h"
#include "vlcdata.h"
#include "vlcguifun.h"
#include "vlctable.h"
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

int vlcEquationAdd::getAnswer()
{
    return m_answer;
}

QString vlcEquationAdd::getAdd()
{
    return m_text;
}

vlcEquationAdd::~vlcEquationAdd()
{
}

void vlcEquationAdd::createFangChengShi()
{
    QString s;
    m_table->setNumRows(all_fcs_count);
    for (int i = 0; i < all_fcs_count; i++) {
        s = zuHeFangChengShi(all_fcs[i]);
        m_table->setText(i, 0, " " + s);
    }
}

void vlcEquationAdd::clickAdded()
{
    int row = m_table->currentRow();
    m_answer = -1;
    for (int i = 0; i < tmp_myrq.fcs_count; i++) {
        if (comp_fcs(&tmp_myrq.fcs[i], all_fcs[row], 1) == 1) {
            m_answer = i;
            break;
        }
    }
    if (m_answer == -1) {
        m_text = m_table->text(row, 0);
        tmp_myrq.fcs[tmp_myrq.fcs_count] = *all_fcs[row];
        m_answer = tmp_myrq.fcs_count++;
    }
    accept();
}

vlcEquationAdd::vlcEquationAdd(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setFixedSize(320, 240);
    setCaption(tr("\xcc\xed\xbc\xd3\xb7\xbd\xb3\xcc\xca\xbd"));   /* 添加方程式 */
    m_text = QString::null;
    m_table = new vlcTable(32, 1, AlignLeft | AlignVCenter, this);
    m_table->setGeometry(0, 0, 320, 184);
    m_table->setColumnWidth(0, 480);
    m_table->horizontalHeader()->setLabel(0, tr("\xb7\xbd\xb3\xcc\xca\xbd"));   /* 方程式 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    connect(m_table, SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_table, SIGNAL(pressEnterKey()), this, SLOT(clickAdded()));
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(106, m_table->y() + m_table->height() + 3, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clickAdded()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(212, m_ok->y(), 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    createFangChengShi();
}
