/* vlcmeteedit.cpp: vlcMeteEdit. See vlcmeteedit.h. */

#include "vlcmeteedit.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "vlcdata.h"
#include "vlcmeteamend.h"
#include "vlcsearchonname.h"
#include "vlctable.h"
#include "vlcypmanager.h"
#include "vldeps.h"
#include <qheader.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

static const char* s_btnIcons[] = { "edit", "add", "delete" };
static const char* s_btnTips[] = {
    "\xd0\xde\xb8\xc4",   /* 修改 */
    "\xcc\xed\xbc\xd3",   /* 添加 */
    "\xc9\xbe\xb3\xfd",   /* 删除 */
};

void vlcMeteEdit::setButtonEnable()
{
    if (m_table->numRows() == 0) {
        m_buttons[0]->setEnabled(false);
        m_buttons[2]->setEnabled(false);
    } else {
        m_buttons[0]->setEnabled(true);
        m_buttons[2]->setEnabled(true);
    }
}

vlcMeteEdit::~vlcMeteEdit()
{
}

/* The first reagent whose formula begins with str (or str with it), without regard to case, or -1. */
int vlcMeteEdit::find_yp_symbol(QString str)
{
    QString s;
    char str1[200];
    char str2[200];
    for (int i = 0; i < 200; i++)
        str1[i] = 0;
    int len1 = str.length();
    str = str.upper();
    strcpy(str1, QTextCodec::codecForName("GBK")->fromUnicode(str));
    for (int i = 0; i < all_yp_count; i++) {
        int len2 = all_yp[i]->symbol.length();
        s = all_yp[i]->symbol.upper();
        strcpy(str2, QTextCodec::codecForName("GBK")->fromUnicode(s));
        bool same = true;
        for (int j = 0; j < len1 && j < len2; j++) {
            if (str1[j] != str2[j]) {
                same = false;
                break;
            }
        }
        if (same)
            return i;
    }
    return -1;
}

void vlcMeteEdit::deleted()
{
    if (m_table->numRows() == 0)
        return;
    QString s;
    int row = m_table->currentRow();
    s = m_table->text(row, 0);
    if (!m_table->deleteRow(row))
        return;
    if (VLCYpManager::del(s))
        setButtonEnable();
    else
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xc4\xdc\xc9\xbe\xb3\xfd\xd5\xe2\xd6\xd6\xd2\xa9\xc6\xb7!"), QString::null, QString::null, QString::null);   /* 不能删除这种药品! */
}

void vlcMeteEdit::setTableData(int state)
{
    m_state = state;
    m_table->setNumRows(all_yp_count);
    NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xbf\xe2\xca\xfd\xbe\xdd\xb5\xbc\xc8\xeb\xd6\xd0!"), QString::null, QString::null, QString::null);   /* 药品库数据导入中! */
    int row = 0;
    for (int i = 0; i < all_yp_count; i++) {
        bool show = false;
        switch (state) {
        case 0:
            show = true;
            break;
        case 1:
            if (vlc_yp_biao_shi(all_yp[i]->symbol) == tr("(\xd2\xba\xcc\xe5)"))   /* (液体) */
                show = true;
            break;
        case 2:
            if (vlc_yp_biao_shi(all_yp[i]->symbol) == tr("(\xc8\xdc\xbd\xe2)"))   /* (溶解) */
                show = true;
            break;
        case 3:
            if (vlc_yp_biao_shi(all_yp[i]->symbol) == tr("(\xb9\xcc\xcc\xe5)"))   /* (固体) */
                show = true;
            break;
        case 4:
            if (vlc_yp_biao_shi(all_yp[i]->symbol) == tr("(\xc6\xf8\xcc\xe5)"))   /* (气体) */
                show = true;
            break;
        case 5:
            if (vlc_yp_biao_shi(all_yp[i]->symbol) == tr("(\xc0\xeb\xd7\xd3)"))   /* (离子) */
                show = true;
            break;
        }
        if (show) {
            m_table->setText(row, 0, all_yp[i]->symbol);
            m_table->setText(row, 1, QString::number(all_yp[i]->fenziliang));
            m_table->setText(row, 2, QString::number(all_yp[i]->huahejia));
            m_table->setText(row, 3, QString::number(all_yp[i]->rongjiedu));
            m_table->setText(row, 4, QString::number(all_yp[i]->color));
            row++;
        }
    }
    m_table->setNumRows(row);
}

void vlcMeteEdit::addSaveData(QString symbol, double fenziliang, int huahejia, double rongjiedu, QColor color)
{
    all_yp[all_yp_count] = new YAOPIN;
    all_yp[all_yp_count]->index = 1;
    all_yp[all_yp_count]->name = yp_chem_sign(symbol) + vlc_yp_biao_shi(symbol);
    all_yp[all_yp_count]->symbol = symbol;
    all_yp[all_yp_count]->fenziliang = fenziliang;
    all_yp[all_yp_count]->huahejia = huahejia;
    all_yp[all_yp_count]->rongjiedu = rongjiedu;
    all_yp[all_yp_count]->color = (color.red() * 256 + color.green()) * 256 + color.blue();
    VLCYpManager::added(all_yp_count++);
    setTableData(m_state);
    setButtonEnable();
}

void vlcMeteEdit::add()
{
    vlcMeteAmend dlg(tr("\xcc\xed\xbc\xd3"), QString::null, 0, 0, 0, QColor(0, 0, 255), this);   /* 添加 */
    if (dlg.exec() == 1)
        addSaveData(dlg.getName(), dlg.getFZL(), dlg.getHHJ(), dlg.getRJD(), dlg.getColor());
}

void vlcMeteEdit::amend()
{
    int row = m_table->currentRow();
    uint rgb = m_table->text(row, 4).toInt();
    QColor color((rgb >> 16) & 0xff, (rgb & 0xff00) >> 8, rgb & 0xff);
    vlcMeteAmend dlg(tr("\xd0\xde\xb8\xc4"), m_table->text(row, 0), m_table->text(row, 1).toDouble(),   /* 修改 */
                     m_table->text(row, 2).toInt(), m_table->text(row, 3).toDouble(), color, this);
    if (dlg.exec() == 1) {
        int no = allyp_name_to_index(m_table->text(row, 0), true);
        if (no != -1) {
            QString symbol = all_yp[no]->symbol;
            all_yp[no]->index = 1;
            all_yp[no]->name = yp_chem_sign(dlg.getName()) + vlc_yp_biao_shi(dlg.getName());
            all_yp[no]->symbol = dlg.getName();
            all_yp[no]->fenziliang = dlg.getFZL();
            all_yp[no]->huahejia = dlg.getHHJ();
            all_yp[no]->rongjiedu = dlg.getRJD();
            all_yp[no]->color = (dlg.getColor().red() * 256 + dlg.getColor().green()) * 256 + dlg.getColor().blue();
            VLCYpManager::modified(no, symbol);
            setTableData(m_state);
        } else
            addSaveData(dlg.getName(), dlg.getFZL(), dlg.getHHJ(), dlg.getRJD(), dlg.getColor());
    }
}

void vlcMeteEdit::sorteInAZ()
{
    for (int i = 0; i < all_yp_count - 1; i++) {
        int min = i;
        for (int j = i + 1; j < all_yp_count; j++) {
            if (all_yp[min]->symbol.compare(all_yp[j]->symbol) > 0)
                min = j;
        }
        if (min != i) {
            YAOPIN* tmp = all_yp[i];
            all_yp[i] = all_yp[min];
            all_yp[min] = tmp;
        }
    }
    setTableData(m_state);
}

void vlcMeteEdit::initTitleWidgets()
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

void vlcMeteEdit::addLeechdom()
{
    NK2MessageBox::warning(0, "", tr("\xd2\xa9\xc6\xb7\xca\xfd\xbe\xdd\xb4\xa6\xc0\xed\xd6\xd0\xa3\xac\xc7\xeb\xc9\xd4\xba\xf2!"), QString::null, QString::null, QString::null);   /* 药品数据处理中，请稍候! */
    for (int i = 0; i < all_yp_count; i++) {
        all_yp[i]->wutai = ypBiaoShiToWuTai(all_yp[i]->symbol);
        if (all_yp[i]->wutai == 1 || all_yp[i]->wutai == 2) {
            if (all_yp[i]->midu < 0.001)
                all_yp[i]->midu = 1.0;
        } else if (all_yp[i]->wutai == 3) {
            if (all_yp[i]->midu < 0.00001)
                all_yp[i]->midu = 0.0013;
        } else if (all_yp[i]->wutai == 4 || all_yp[i]->wutai == 5)
            all_yp[i]->midu = 0;
        all_yp[i]->rongdian = 100;
        all_yp[i]->feidian = 1000;
    }
    save_yp_file("");
    accept();
}

void vlcMeteEdit::searchName()
{
    QString s;
    vlcSearchOnName dlg(this);
    if (dlg.exec() == 1) {
        s = dlg.getName();
        int no = find_yp_symbol(s);
        if (no != -1) {
            m_group.setButton(0);
            setTableData(0);
            m_table->searchOneCell(0, all_yp[no]->symbol);
        } else
            NK2MessageBox::warning(0, "", tr("\xb1\xa7\xc7\xb8\xa3\xac\xb2\xbb\xc4\xdc\xcb\xd1\xcb\xf7\xb5\xbd\xc4\xfa\xd6\xb8\xb6\xa8\xb5\xc4\xc3\xfb\xb3\xc6\xbc\xc7\xc2\xbc!"), QString::null, QString::null, QString::null);   /* 抱歉，不能搜索到您指定的名称记录! */
    }
}

vlcMeteEdit::vlcMeteEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setCaption(tr("\xd2\xa9\xc6\xb7\xb1\xe0\xbc\xad\xc6\xf7"));   /* 药品编辑器 */
    setFixedSize(320, 240);
    m_radio[0] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xcb\xf9\xd3\xd0\xd2\xa9\xc6\xb7"), this);   /* 显示所有药品 */
    m_radio[0]->setGeometry(5, 5, 95, 20);
    m_radio[1] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xd2\xba\xcc\xe5"), this);   /* 显示液体 */
    m_radio[1]->setGeometry(110, 5, 95, 20);
    m_radio[2] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xc8\xdc\xd6\xca"), this);   /* 显示溶质 */
    m_radio[2]->setGeometry(215, 5, 95, 20);
    m_radio[3] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xb9\xcc\xcc\xe5"), this);   /* 显示固体 */
    m_radio[3]->setGeometry(5, 27, 95, 20);
    m_radio[4] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xc6\xf8\xcc\xe5"), this);   /* 显示气体 */
    m_radio[4]->setGeometry(110, 27, 95, 20);
    m_radio[5] = new QRadioButton(tr("\xcf\xd4\xca\xbe\xc0\xeb\xd7\xd3"), this);   /* 显示离子 */
    m_radio[5]->setGeometry(215, 27, 95, 20);
    for (int i = 0; i < 6; i++)
        m_group.insert(m_radio[i]);
    m_table = new vlcTable(all_yp_count, 5, AlignHCenter | AlignVCenter, 4, this);
    m_table->setGeometry(5, 49, 310, 116);
    m_table->setColumnWidth(0, 140);
    m_table->setColumnWidth(1, 80);
    m_table->setColumnWidth(2, 40);
    m_table->setColumnWidth(3, 80);
    m_table->setColumnWidth(4, 70);
    m_table->horizontalHeader()->setLabel(0, tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6"));   /* 药品名称 */
    m_table->horizontalHeader()->setLabel(1, tr("\xcf\xe0\xb6\xd4\xb7\xd6\xd7\xd3\xd6\xca\xc1\xbf"));   /* 相对分子质量 */
    m_table->horizontalHeader()->setLabel(2, tr("\xbb\xaf\xba\xcf\xbc\xdb"));   /* 化合价 */
    m_table->horizontalHeader()->setLabel(3, tr("20\xa1\xe6\xca\xb1\xc8\xdc\xbd\xe2\xb6\xc8"));   /* 20℃时溶解度 */
    m_table->horizontalHeader()->setLabel(4, tr("\xd1\xd5\xc9\xab"));   /* 颜色 */
    m_table->setSelectionMode(QTable::NoSelection);
    m_table->setTabelHeadBeginText(tr("\xd0\xf2\xba\xc5"));   /* 序号 */
    connect(m_table, SIGNAL(pressEscKey()), this, SLOT(reject()));
    connect(m_table, SIGNAL(pressEnterKey()), this, SLOT(addLeechdom()));
    connect(&m_group, SIGNAL(clicked(int)), this, SLOT(setTableData(int)));
    m_group.setButton(0);
    setTableData(0);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(m_table->width() / 2, m_table->y() + m_table->height(), 40, 22);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(addLeechdom()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(m_table->width() / 4 * 3, m_table->y() + m_table->height(), 40, 22);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    m_search = new QPushButton(tr("\xc3\xfb\xb3\xc6\xb2\xe9\xd1\xaf"), this);   /* 名称查询 */
    m_search->setGeometry(m_table->x(), m_table->y() + m_table->height(), 60, 22);
    connect(m_search, SIGNAL(clicked ()), this, SLOT(searchName ()));
    m_sort = new QPushButton(tr("\xb0\xb4\xd7\xd6\xc4\xb8\xc5\xc5\xd0\xf2"), this);   /* 按字母排序 */
    m_sort->setGeometry(m_search->x() + m_search->width(), m_table->y() + m_table->height(), 70, 22);
    connect(m_sort, SIGNAL(clicked ()), this, SLOT(sorteInAZ ()));
    initTitleWidgets();
}
