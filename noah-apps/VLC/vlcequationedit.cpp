/* vlcequationedit.cpp: vlcEquationEdit. See vlcequationedit.h. */

#include "vlcequationedit.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "vlcdata.h"
#include "vlcequationamendmain.h"
#include "vlcequationsearch.h"
#include "vlcguifun.h"
#include "vlctable.h"
#include "vldeps.h"
#include <qheader.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qvaluelist.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

static const char* s_btnIcons[] = { "edit", "add", "delete" };
static const char* s_btnTips[] = {
    "\xd0\xde\xb8\xc4",   /* 修改 */
    "\xcc\xed\xbc\xd3",   /* 添加 */
    "\xc9\xbe\xb3\xfd",   /* 删除 */
};

FANGCHENGSHI tmp_fcs;                /* not used */
static QValueList<int> s_found;      /* the equations the last search found; empty: list all */

void vlcEquationEdit::setButtonEnable()
{
    if (m_table->numRows() == 0) {
        m_buttons[0]->setEnabled(false);
        m_buttons[2]->setEnabled(false);
    } else {
        m_buttons[0]->setEnabled(true);
        m_buttons[2]->setEnabled(true);
    }
}

vlcEquationEdit::~vlcEquationEdit()
{
}

void vlcEquationEdit::setTableData(int kind)
{
    QString s;
    m_kind = kind;
    m_table->setNumRows(all_fcs_count);
    int row = 0;
    if (s_found.count() != 0) {
        for (int i = 0; i < s_found.count(); i++) {
            int no = s_found[i];
            bool show = false;
            switch (m_kind) {
            case 0:
                show = true;
                break;
            case 1:
                if (all_fcs[no]->fanying_type == tr("\xc0\xeb\xd7\xd3"))   /* 离子 */
                    show = true;
                break;
            case 2:
                if (all_fcs[no]->balance_type == tr("\xbf\xc9\xc4\xe6"))   /* 可逆 */
                    show = true;
                break;
            }
            if (show) {
                s = zuHeFangChengShi(all_fcs[no]);
                m_table->setText(row, 0, " " + s);
                m_table->setText(row, 1, QString::number(no));
                row++;
            }
        }
    } else {
        for (int i = 0; i < all_fcs_count; i++) {
            bool show = false;
            switch (m_kind) {
            case 0:
                show = true;
                break;
            case 1:
                if (all_fcs[i]->fanying_type == tr("\xc0\xeb\xd7\xd3"))   /* 离子 */
                    show = true;
                break;
            case 2:
                if (all_fcs[i]->balance_type == tr("\xbf\xc9\xc4\xe6"))   /* 可逆 */
                    show = true;
                break;
            }
            if (show) {
                s = zuHeFangChengShi(all_fcs[i]);
                m_table->setText(row, 0, " " + s);
                m_table->setText(row, 1, QString::number(i));
                row++;
            }
        }
    }
    m_table->setNumRows(row);
    m_table->setFocus();
    m_table->setCurrentCell(0, 0);
    setButtonEnable();
}

void vlcEquationEdit::add()
{
    vlcEquationAmendMain dlg(tr("\xcc\xed\xbc\xd3"), -1, this);   /* 添加 */
    if (dlg.exec() == 1) {
        s_found.clear();
        setTableData(m_kind);
    }
}

void vlcEquationEdit::procRadioClecked(int kind)
{
    s_found.clear();
    setTableData(kind);
}

void vlcEquationEdit::searchName()
{
    vlcEquationSearch dlg(this, "");
    if (dlg.exec() == 1) {
        s_found = dlg.getAnswer();
        setTableData(m_kind);
    }
}

void vlcEquationEdit::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 3; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(customBar(),
                                         vlcLoadPixmap(normal),
                                         vlcLoadPixmap(clicked),
                                         vlcLoadPixmap(gray),
                                         tr(s_btnTips[i]));
    }
    connect(m_buttons[0], SIGNAL(clicked()), this, SLOT(amend()));
    connect(m_buttons[1], SIGNAL(clicked()), this, SLOT(add()));
    connect(m_buttons[2], SIGNAL(clicked()), this, SLOT(deleted()));
}

vlcEquationEdit::vlcEquationEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    s_found.clear();
    setCaption(tr("\xb7\xbd\xb3\xcc\xca\xbd\xb1\xe0\xbc\xad\xc6\xf7"));   /* 方程式编辑器 */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_radio[0] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xcb\xf9\xd3\xd0\xb7\xbd\xb3\xcc\xca\xbd"), this);   /* 显示所有方程式 */
    m_radio[0]->setGeometry(5, 5, 136, 20);
    int x = m_radio[0]->width() + 15;
    m_radio[1] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xcb\xf9\xd3\xd0\xc0\xeb\xd7\xd3\xb7\xb4\xd3\xa6\xb7\xbd\xb3\xcc\xca\xbd"), this);   /* 显示所有离子反应方程式 */
    m_radio[1]->setGeometry(x, 5, 156, 20);
    m_radio[2] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xcb\xf9\xd3\xd0\xbf\xc9\xc4\xe6\xb7\xb4\xd3\xa6\xb7\xbd\xb3\xcc\xca\xbd"), this);   /* 显示所有可逆反应方程式 */
    m_radio[2]->setGeometry(5, 27, 156, 20);
    m_table = new vlcTable(1, 2, AlignLeft | AlignVCenter, this);
    m_table->setGeometry(5, 49, 310, 116);
    m_table->setColumnWidth(0, 480);
    m_table->setColumnWidth(1, 0);
    m_table->horizontalHeader()->setLabel(0, tr("\xc3\xfb\xb3\xc6"));   /* 名称 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    connect(m_table, SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_table, SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
    for (int i = 0; i < 3; i++)
        m_group.insert(m_radio[i]);
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(procRadioClecked(int)));
    m_group.setButton(0);
    setTableData(0);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(m_table->width() / 2, m_table->y() + m_table->height() + 5, 40, 22);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(addLeechdom()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(m_table->width() / 4 * 3, m_ok->y(), 40, 22);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    m_search = new QPushButton(tr("\xb2\xe9\xd1\xaf"), this);   /* 查询 */
    m_search->setGeometry(m_table->x(), m_table->y() + m_table->height(), 60, 22);
    connect(m_search, SIGNAL(clicked ()), this, SLOT(searchName ()));
    m_sort = new QPushButton(tr("\xb0\xb4\xd7\xd6\xc4\xb8\xc5\xc5\xd0\xf2"), this);   /* 按字母排序 */
    m_sort->setGeometry(m_search->x() + m_search->width(), m_table->y() + m_table->height(), 70, 22);
    connect(m_sort, SIGNAL(clicked ()), this, SLOT(sorteInAZ ()));
}

void vlcEquationEdit::addLeechdom()
{
    NK2MessageBox::warning(0, "", tr("\xc7\xeb\xc9\xd2\xba\xf2\xa3\xac\xca\xfd\xbe\xdd\xb1\xa3\xb4\xe6\xd6\xd0!"), QString::null, QString::null, QString::null);   /* 请梢候，数据保存中! */
    save_fcs_file("");
    accept();
}

void vlcEquationEdit::keyPressEvent(QKeyEvent* e)
{
    switch (e->key()) {
    case Key_Enter:
        addLeechdom();
        break;
    case Key_Escape:
        reject();
        break;
    default:
        NK2Dialog::keyPressEvent(e);
    }
}

void vlcEquationEdit::deleted()
{
    int i;
    if (m_table->numRows() == 0)
        return;
    int row = m_table->currentRow();
    int no = m_table->text(row, 1).toInt();
    if (!m_table->deleteRow(i))      /* i is not set yet (the vendor's bug); setTableData below fills the table again */
        return;
    if (all_fcs[no]) {
        delete all_fcs[no];
        all_fcs[no] = 0;
    }
    for (i = no; i < all_fcs_count; i++)
        all_fcs[i] = all_fcs[i + 1];
    all_fcs_count--;
    setButtonEnable();
    s_found.clear();
    setTableData(m_kind);
    if (m_table->numRows() == 0)
        return;
    if (row == m_table->numRows())
        row = m_table->numRows() - 1;
    m_table->currentChangedFun(row, 0);
}

void vlcEquationEdit::sorteInAZ()
{
    int count = s_found.count();
    if (count != 0) {
        for (int i = 0; i < count; i++) {
            int no = s_found[i];
            for (int j = i; j < count; j++) {
                int no2 = s_found[j];
                if (all_fcs[no]->a_source[0].compare(all_fcs[no2]->a_source[0]) > 0) {
                    s_found[i] = no2;
                    s_found[j] = no;      /* no stays the old s_found[i], as in the vendor's program */
                }
            }
        }
    } else {
        FANGCHENGSHI* tmp = new FANGCHENGSHI;
        for (int i = 0; i < all_fcs_count; i++) {
            for (int j = i; j < all_fcs_count; j++) {
                if (all_fcs[i]->a_source[0].compare(all_fcs[j]->a_source[0]) > 0) {
                    *tmp = *all_fcs[i];
                    *all_fcs[i] = *all_fcs[j];
                    *all_fcs[j] = *tmp;
                }
            }
        }
        delete tmp;
    }
    setTableData(m_kind);
}

void vlcEquationEdit::amend()
{
    int row = m_table->currentRow();
    int no = m_table->text(row, 1).toInt();
    vlcEquationAmendMain dlg(tr("\xd0\xde\xb8\xc4"), no, this);   /* 修改 */
    if (dlg.exec() == 1) {
        QString s = zuHeFangChengShi(all_fcs[no]);
        m_table->setText(row, 0, " " + s);
    }
}
