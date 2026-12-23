/* vlcaddleechdomitem.cpp: vlcAddLeechdomItem. See vlcaddleechdomitem.h. */

#include "vlcaddleechdomitem.h"
#include "nk2messagebox.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include "vlctable.h"
#include "vlmnumlineedit.h"
#include <qheader.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qpe/global.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vlcAddLeechdomItem::setSearchBut(const QString& s)
{
    if (s.isNull() || s.isEmpty()) {
        m_search->hide();
        return;
    }
    m_search->show();
}

int vlcAddLeechdomItem::getAddYp(QString* name, double* mol, double* zhiliang, double* tiji,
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

bool vlcAddLeechdomItem::getDoubleValue(VLMNumLineEdit* edit, double* v)
{
    bool ok = false;
    *v = edit->text().toDouble(&ok);
    if (!ok) {
        NK2MessageBox::warning(0, "", tr("\xc4\xfa\xca\xe4\xc8\xeb\xb5\xc4\xb2\xbb\xca\xc7\xd2\xbb\xb8\xf6\xd3\xd0\xd0\xa7\xb5\xc4\xca\xb5\xca\xfd,\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb\xa1\xa3"),   /* 您输入的不是一个有效的实数,请重新输入。 */
                               QString::null, QString::null, QString::null);
        edit->setFocus();
    }
    return ok;
}

/* Puts m_name with its amount into the container; 0 if that is full. */
int vlcAddLeechdomItem::addOneAdd()
{
    int no = ypname_to_index_in_myrq(adjust_no, m_name);
    if (no != -1) {
        myrq[adjust_no]->d2256[no] += m_mol;
        myrq[adjust_no]->d656[no] += m_zhiliang;
        myrq[adjust_no]->d1456[no] += m_tiji;
        jisuan_zhiliang_tiji_in_myrq();
        return 1;
    }
    if (myrq[adjust_no]->yp_count < 100) {
        int k = allyp_name_to_index(m_name, true);
        if (k >= 0)
            myrq[adjust_no]->yp[myrq[adjust_no]->yp_count] = all_yp[k];
        myrq[adjust_no]->yp_name[myrq[adjust_no]->yp_count] = m_name;
        myrq[adjust_no]->d2256[myrq[adjust_no]->yp_count] = m_mol;
        myrq[adjust_no]->d656[myrq[adjust_no]->yp_count] = m_zhiliang;
        myrq[adjust_no]->d1456[myrq[adjust_no]->yp_count] = m_tiji;
        myrq[adjust_no]->yp_count++;
        jisuan_zhiliang_tiji_in_myrq();
        return 1;
    }
    NK2MessageBox::warning(0, "", tr("\xc8\xdd\xc6\xf7\xd6\xd0\xb5\xc4\xd2\xa9\xc6\xb7\xd2\xd1\xc2\xfa\xa1\xa3"), QString::null, QString::null, QString::null);   /* 容器中的药品已满。 */
    return 0;
}

vlcAddLeechdomItem::~vlcAddLeechdomItem()
{
}

void vlcAddLeechdomItem::celChange(int row, int)
{
    m_nameEdit->setText(m_table->text(row, 0));
}

void vlcAddLeechdomItem::choicePg(int no)
{
    switch (no) {
    case 0:
        m_molEdit->show();
        m_molUnit->show();
        m_zhiliangEdit->hide();
        m_zhiliangUnit->hide();
        m_tijiEdit->hide();
        m_tijiUnit->hide();
        break;
    case 1:
        if (m_kind == 4) {
            m_nongduLabel->setText(tr("\xc8\xdc\xd6\xca\xb5\xc4\xd6\xca\xc1\xbf\xb7\xd6\xca\xfd"));   /* 溶质的质量分数 */
            m_molUnit->setText(tr("%"));
            m_molEdit->setText("10");
        } else {
            m_molEdit->hide();
            m_molUnit->hide();
        }
        m_zhiliangEdit->show();
        m_zhiliangUnit->show();
        m_tijiEdit->hide();
        m_tijiUnit->hide();
        break;
    case 2:
        if (m_kind == 4) {
            m_nongduLabel->setText(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf\xc5\xa8\xb6\xc8"));   /* 物质的量浓度 */
            m_molUnit->setText(tr("mol/L"));
            m_molEdit->setText("0.1");
        } else {
            m_molEdit->hide();
            m_molUnit->hide();
        }
        m_zhiliangEdit->hide();
        m_zhiliangUnit->hide();
        m_tijiEdit->show();
        m_tijiUnit->show();
        break;
    }
}

/* Goes to the first name that begins with the text, regardless of case. */
void vlcAddLeechdomItem::searchLeechdom()
{
    QString s = m_nameEdit->text();
    if (s.isNull() || s.isEmpty()) {
        NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5."), QString::null, QString::null, QString::null);   /* 药品名称不能为空. */
        return;
    }
    int n = m_table->numRows();
    int len = s.length();
    s = s.upper();
    int i;
    for (i = 0; i < n; i++) {
        if (m_table->text(i, 0).left(len).upper() == s)
            break;
    }
    if (i == n) {
        NK2MessageBox::warning(0, "", tr("\xd5\xd2\xb2\xbb\xb5\xbd\xc4\xe3\xca\xe4\xc8\xeb\xb5\xc4\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6."), QString::null, QString::null, QString::null);   /* 找不到你输入的药品名称. */
        return;
    }
    Global::hideInputMethod();
    m_table->setFocus();
    m_table->setCurrentCell(i, 0);
}

vlcAddLeechdomItem::vlcAddLeechdomItem(int kind, QWidget* parent, const char* name)
    : QWidget(parent, name), m_kind(kind)
{
    m_nameLabel = new QLabel(tr("\xc3\xfb\xb3\xc6"), this);   /* 名称 */
    m_nameLabel->setGeometry(2, 1, 40, 20);
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setGeometry(m_nameLabel->x() + m_nameLabel->width(), m_nameLabel->y(), 100, 20);
    m_nameEdit->setDefInputMethods(31, 1);
    m_nameEdit->setMaxLength(32);
    connect(m_nameEdit, SIGNAL(textChanged ( const QString & )), this, SLOT(setSearchBut( const QString &)));
    m_search = new QPushButton(tr("\xb2\xe9\xd5\xd2"), this);   /* 查找 */
    m_search->setGeometry(m_nameEdit->x() + m_nameEdit->width(), m_nameEdit->y(), 40, 20);
    connect(m_search, SIGNAL(clicked ()), this, SLOT(searchLeechdom()));
    m_tijiRadio = new QRadioButton(tr("\xcc\xe5\xbb\xfd"), this);   /* 体积 */
    m_tijiRadio->setGeometry(m_search->x() + m_search->width() + 15, m_search->y(), 50, 20);
    m_tijiEdit = new VLMNumLineEdit(0, this);
    m_tijiEdit->setGeometry(m_tijiRadio->x() + m_tijiRadio->width(), m_search->y(), 50, 20);
    m_tijiUnit = new QLabel(tr("ml"), this);
    m_tijiUnit->setGeometry(m_tijiEdit->x() + m_tijiEdit->width() + 2, m_tijiEdit->y(), 10, 20);
    m_nongduLabel = new QLabel(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf\xc5\xa8\xb6\xc8"), this);   /* 物质的量浓度 */
    m_nongduLabel->setGeometry(m_nameLabel->x(), m_nameLabel->y() + m_nameLabel->height() + 1, 100, 20);
    m_molRadio = new QRadioButton(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf"), this);   /* 物质的量 */
    m_molRadio->setGeometry(m_nameLabel->x(), m_nameLabel->y() + m_nameLabel->height() + 1, 100, 20);
    m_molEdit = new VLMNumLineEdit(0, this);
    m_molEdit->setGeometry(m_molRadio->x() + m_molRadio->width(), m_molRadio->y(), 50, 20);
    m_molUnit = new QLabel(tr("mol"), this);
    m_molUnit->setGeometry(m_molEdit->x() + m_molEdit->width() + 2, m_molEdit->y(), 30, 20);
    m_zhiliangRadio = new QRadioButton(tr("\xd6\xca\xc1\xbf"), this);   /* 质量 */
    m_zhiliangRadio->setGeometry(m_tijiRadio->x(), m_molRadio->y(), 50, 20);
    m_zhiliangEdit = new VLMNumLineEdit(0, this);
    m_zhiliangEdit->setGeometry(m_zhiliangRadio->x() + m_zhiliangRadio->width(), m_zhiliangRadio->y(), 50, 20);
    m_zhiliangUnit = new QLabel(tr("g"), this);
    m_zhiliangUnit->setGeometry(m_zhiliangEdit->x() + m_zhiliangEdit->width() + 2, m_zhiliangEdit->y(), 10, 20);
    m_table = new vlcTable(1, 2, this);
    m_table->setGeometry(0, m_nongduLabel->y() + m_nongduLabel->height() + 1, 320, 120);
    int w = 300 - m_table->verticalHeader()->width();
    m_table->setColumnWidth(0, w * 60 / 100);
    m_table->setColumnWidth(1, w * 40 / 100);
    m_table->horizontalHeader()->setLabel(0, tr("\xc3\xfb\xb3\xc6"));   /* 名称 */
    if (m_kind == 4)
        m_table->horizontalHeader()->setLabel(1, tr("\xc8\xdc\xd6\xca\xcf\xe0\xb6\xd4\xb7\xd6\xd7\xd3\xd6\xca\xc1\xbf"));   /* 溶质相对分子质量 */
    else
        m_table->horizontalHeader()->setLabel(1, tr("\xcf\xe0\xb6\xd4\xb7\xd6\xd7\xd3\xd6\xca\xc1\xbf"));   /* 相对分子质量 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    connect(m_table, SIGNAL(currentChanged (int,int)), this, SLOT(celChange(int,int)));
    m_group.insert(m_molRadio);
    m_group.insert(m_zhiliangRadio);
    m_group.insert(m_tijiRadio);
    connect(&m_group, SIGNAL(clicked (int)), this, SLOT(choicePg(int)));
    if (m_kind == 4) {
        m_group.setButton(2);
        choicePg(2);
    } else {
        m_group.setButton(0);
        choicePg(0);
    }
    if (m_kind != 1 && m_kind != 4) {
        m_tijiRadio->hide();
        m_tijiEdit->hide();
        m_tijiUnit->hide();
    }
    if (m_kind == 4) {
        m_molRadio->hide();
        m_zhiliangRadio->show();
        m_zhiliangEdit->show();
        m_zhiliangUnit->show();
        m_molEdit->setText(QString::number(0.1));
        m_nongduLabel->setText(tr("\xce\xef\xd6\xca\xb5\xc4\xc1\xbf\xc5\xa8\xb6\xc8"));   /* 物质的量浓度 */
        m_molUnit->setText(tr("mol/L"));
    }
}

/* Solutes and solutions list the indicators too; a solution is named after its solute. */
void vlcAddLeechdomItem::createValue(int kind)
{
    QString mark = QString::null;
    QString mark2 = QString::null;
    int i;
    m_count = 0;
    switch (kind) {
    case 0:
        mark = tr("(\xb9\xcc\xcc\xe5)");   /* (固体) */
        break;
    case 1:
        mark = tr("(\xd2\xba\xcc\xe5)");   /* (液体) */
        break;
    case 2:
        mark = tr("(\xc6\xf8\xcc\xe5)");   /* (气体) */
        break;
    case 3:
    case 4:
        mark = tr("(\xc8\xdc\xbd\xe2)");   /* (溶解) */
        mark2 = tr("(\xd6\xb8\xca\xbe\xbc\xc1)");   /* (指示剂) */
        break;
    case 5:
        mark = tr("(\xc0\xeb\xd7\xd3)");   /* (离子) */
        break;
    }
    m_table->setNumRows(all_yp_count);
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
        for (i = 0; i < all_yp_count; i++) {
            if (mark == vlc_yp_biao_shi(all_yp[i]->symbol) || mark2 == vlc_yp_biao_shi(all_yp[i]->symbol)) {
                m_table->setText(m_count, 0, all_yp[i]->symbol);
                m_table->setText(m_count, 1, QString::number(all_yp[i]->fenziliang));
                m_count++;
            }
        }
        break;
    case 4:
        for (i = 0; i < all_yp_count; i++) {
            if (mark == vlc_yp_biao_shi(all_yp[i]->symbol) || mark2 == vlc_yp_biao_shi(all_yp[i]->symbol)) {
                m_table->setText(m_count, 0, yp_chem_sign(all_yp[i]->symbol) + tr("(\xc8\xdc\xd2\xba)"));   /* (溶液) */
                m_table->setText(m_count, 1, QString::number(all_yp[i]->fenziliang));
                m_count++;
            }
        }
        break;
    }
    m_table->setNumRows(m_count);
    celChange(0, 0);
}

/* A solution goes in as its water and its solute. In g the concentration is the solute's share in per cent of the
 * whole mass, in ml it is mol/L; the volume then is all water. */
bool vlcAddLeechdomItem::saveData()
{
    double nongdu;
    int way = m_group.id(m_group.selected());
    m_name = "";
    m_mol = 0;
    m_zhiliang = 0;
    m_tiji = 0;
    nongdu = 0;
    m_name2 = "";
    m_tiji2 = 0;
    m_mol2 = 0;
    m_zhiliang2 = 0;
    m_name = m_nameEdit->text();
    if (m_name.isNull() || m_name.isEmpty()) {
        NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5."), QString::null, QString::null, QString::null);   /* 药品名称不能为空. */
        m_nameEdit->setFocus();
        return false;
    }
    bool bad = false;
    if (m_kind == 4) {
        m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xc8\xdc\xbd\xe2)");   /* (溶解) */
        if (allyp_name_to_index(m_name, false) == -1) {
            m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xd6\xb8\xca\xbe\xbc\xc1)");   /* (指示剂) */
            if (allyp_name_to_index(m_name, false) == -1)
                bad = true;
        }
    } else if (allyp_name_to_index(m_name, false) == -1)
        bad = true;
    if (bad) {
        NK2MessageBox::warning(0, "", tr("\xd4\xda\xd2\xa9\xc6\xb7\xbf\xe2\xd6\xd0\xc3\xbb\xd3\xd0\xd5\xe2\xd6\xd6\xd2\xa9\xc6\xb7\xa3\xac\xc7\xeb\xbc\xec\xb2\xe9\xc4\xfa\xb5\xc4\xca\xe4\xc8\xeb\xca\xc7\xb7\xf1\xd5\xfd\xc8\xb7\xa1\xa3"),   /* 在药品库中没有这种药品，请检查您的输入是否正确。 */
                               QString::null, QString::null, QString::null);
        m_nameEdit->setFocus();
        return false;
    }
    switch (way) {
    case 0:
        if (!getDoubleValue(m_molEdit, &m_mol))
            return false;
        break;
    case 1:
        if (!getDoubleValue(m_zhiliangEdit, &m_zhiliang))
            return false;
        break;
    case 2:
        if (!getDoubleValue(m_tijiEdit, &m_tiji))
            return false;
        break;
    }
    switch (way) {
    case 0: {
        if (m_mol < 0) {
            NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xb5\xc4\xc1\xbf\xb1\xd8\xd0\xeb\xce\xaa\xb2\xbb\xd0\xa1\xd3\xda""0\xb5\xc4\xca\xb5\xca\xfd."),   /* 药品的量必须为不小于0的实数. */
                                   QString::null, QString::null, QString::null);
            m_molEdit->setFocus();
            return false;
        }
        int no = allyp_name_to_index(m_name, true);
        if (no >= 0) {
            m_zhiliang = m_mol * all_yp[no]->fenziliang;
            if (m_kind == 0 || m_kind == 1)
                m_tiji = m_zhiliang / all_yp[no]->midu;
            if (m_kind == 2)
                m_tiji = m_mol * 22400;
        }
        break;
    }
    case 1: {
        if (m_zhiliang < 0) {
            NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xb5\xc4\xd6\xca\xc1\xbf\xb1\xd8\xd0\xeb\xce\xaa\xb2\xbb\xd0\xa1\xd3\xda""0\xb5\xc4\xca\xb5\xca\xfd."),   /* 药品的质量必须为不小于0的实数. */
                                   QString::null, QString::null, QString::null);
            m_zhiliangEdit->setFocus();
            return false;
        }
        int no = allyp_name_to_index(m_name, true);
        if (no >= 0) {
            m_mol = m_zhiliang / all_yp[no]->fenziliang;
            if (m_kind == 0 || m_kind == 1)
                m_tiji = m_zhiliang / all_yp[no]->midu;
            if (m_kind == 2)
                m_tiji = m_mol * 22400;
        }
        break;
    }
    case 2: {
        if (m_tiji < 0) {
            NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xb5\xc4\xcc\xe5\xbb\xfd\xb1\xd8\xd0\xeb\xce\xaa\xb2\xbb\xd0\xa1\xd3\xda""0\xb5\xc4\xca\xb5\xca\xfd."),   /* 药品的体积必须为不小于0的实数. */
                                   QString::null, QString::null, QString::null);
            m_tijiEdit->setFocus();
            return false;
        }
        int no = allyp_name_to_index(m_name, true);
        if (no >= 0) {
            m_zhiliang = m_tiji * all_yp[no]->midu;
            m_mol = m_zhiliang / all_yp[no]->fenziliang;
        }
        break;
    }
    }
    if (m_kind == 4) {
        if (!getDoubleValue(m_molEdit, &nongdu))
            return false;
        if (m_group.id(m_group.selected()) == 2) {
            m_mol = m_tiji * gs_pYpH2O->midu / gs_pYpH2O->fenziliang;
            m_zhiliang = m_mol * gs_pYpH2O->fenziliang;
            m_name = tr("H2O(\xd2\xba\xcc\xe5)");   /* H2O(液体) */
            addOneAdd();
            m_name2 = m_name;
            m_mol2 = m_mol;
            m_zhiliang2 = m_zhiliang;
            m_tiji2 = m_tiji;
            m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xc8\xdc\xbd\xe2)");   /* (溶解) */
            int no = allyp_name_to_index(m_name, false);
            if (no == -1) {
                m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xd6\xb8\xca\xbe\xbc\xc1)");   /* (指示剂) */
                no = allyp_name_to_index(m_name, true);
            }
            m_mol = m_tiji / 1000 * nongdu;
            if (no >= 0)
                m_zhiliang = m_mol * all_yp[no]->fenziliang;
            m_tiji = 0;
        } else {
            m_zhiliang = m_zhiliang - m_zhiliang * nongdu / 100;
            m_tiji = m_zhiliang / gs_pYpH2O->midu;
            m_mol = m_zhiliang / gs_pYpH2O->fenziliang;
            m_name = tr("H2O(\xd2\xba\xcc\xe5)");   /* H2O(液体) */
            addOneAdd();
            m_name2 = m_name;
            m_mol2 = m_mol;
            m_zhiliang2 = m_zhiliang;
            m_tiji2 = m_tiji;
            m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xc8\xdc\xbd\xe2)");   /* (溶解) */
            int no = allyp_name_to_index(m_name, false);
            if (no == -1) {
                m_name = yp_chem_sign(m_nameEdit->text()) + tr("(\xd6\xb8\xca\xbe\xbc\xc1)");   /* (指示剂) */
                no = allyp_name_to_index(m_name, true);
            }
            m_zhiliang = nongdu * (m_zhiliang / (1 - nongdu / 100)) / 100;
            if (no >= 0)
                m_mol = m_zhiliang / all_yp[no]->fenziliang;
            m_tiji = 0;
        }
    }
    if (!addOneAdd())
        return false;
    m_molEdit->setText("0");
    m_zhiliangEdit->setText("0");
    m_tijiEdit->setText("0");
    return true;
}
