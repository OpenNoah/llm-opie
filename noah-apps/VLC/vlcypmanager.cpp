/* vlcypmanager.cpp: VLCYpManager. See vlcypmanager.h. */

#include "vlcypmanager.h"
#include "vlcpub.h"
#include "vlcdata.h"
#include <qdir.h>
#include "vldeps.h"
#include <qcstring.h>
#include <qobject.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <string.h>

extern QString DATA_PATH;

/* Nine empty functions that nobody calls stand here in the vendor's binary. A constructor and a destructor give
 * four of them (each is emitted twice); what the other five were cannot be seen, their names are ours. */
VLCYpManager::VLCYpManager()
{
}

VLCYpManager::~VLCYpManager()
{
}

void VLCYpManager::emptyHook1()
{
}

void VLCYpManager::emptyHook2()
{
}

void VLCYpManager::emptyHook3()
{
}

void VLCYpManager::emptyHook4()
{
}

void VLCYpManager::emptyHook5()
{
}

/* Finds a reagent by its symbol. */
int VLCYpManager::search(const QString& symbol)
{
    for (int i = 0; i < all_yp_count; i++)
        if (all_yp[i]->symbol == symbol)
            return i;
    return -1;
}

void VLCYpManager::clearFcsList()
{
    for (int i = 0; i < all_yp_count; i++)
        all_yp[i]->fcs_list = "";
}

/* Quicksort by symbol, regardless of case. */
void VLCYpManager::q_sort(int left, int right)
{
    int i = left;
    int j = right;
    YAOPIN* pivot = all_yp[left];
    char buf[256];
    char key[256];
    strcpy(key, QTextCodec::codecForName("GBK")->fromUnicode(pivot->symbol));
    while (i < j) {
        while (1) {
            strcpy(buf, QTextCodec::codecForName("GBK")->fromUnicode(all_yp[j]->symbol));
            if (strcasecmp(buf, key) >= 0 && i < j)
                j--;
            else
                break;
        }
        if (j != i) {
            all_yp[i] = all_yp[j];
            i++;
        }
        while (1) {
            strcpy(buf, QTextCodec::codecForName("GBK")->fromUnicode(all_yp[i]->symbol));
            if (strcasecmp(buf, key) <= 0 && i < j)
                i++;
            else
                break;
        }
        if (i != j) {
            all_yp[j] = all_yp[i];
            j--;
        }
    }
    all_yp[i] = pivot;
    if (left < i)
        q_sort(left, i - 1);
    if (i < right)
        q_sort(i + 1, right);
}

void VLCYpManager::sort()
{
    if (all_yp_count >= 2)
        q_sort(0, all_yp_count - 1);
}

/* The rank of an equation in a container, the lowest runs first: 0 one way, 2 one way between ions, 1 both ways,
 * 3 the dissociation of water. */
int VLCYpManager::getFcsPRI(const FANGCHENGSHI& fcs)
{
    if (fcs.i_type == 1)
        return fcs.w232 == 2 ? 2 : 0;
    if (fcs.source_count == 1 && fcs.target_count == 2 && fcs.a_source[0] == QObject::tr("H2O(\xd2\xba\xcc\xe5)"))   /* H2O(液体) */
        return 3;
    return 1;
}

/* Puts equation fcs into container rq, by rank, when its condition can hold at all. */
void VLCYpManager::addFcsToRq(int fcs, int rq)
{
    int i, j;
    if (myrq[rq]->fcs_count >= 50)
        return;
    if (!fcsTiaoJianIsValid(all_fcs[fcs], -1))
        return;
    int count = myrq[rq]->fcs_count;
    int pri = getFcsPRI(*all_fcs[fcs]);
    int no = count;
    for (i = 0; i < count; i++) {
        if (pri < getFcsPRI(myrq[rq]->fcs[i])) {
            no = i;
            break;
        }
    }
    for (j = count; j > no; j--)
                myrq[rq]->fcs[j] = myrq[rq]->fcs[j - 1];
    myrq[rq]->fcs[no] = *all_fcs[fcs];
    myrq[rq]->fcs_count++;
    add_yp_by_all_fcs(rq, fcs);
}

/* Reagent no has a new symbol, it was old. Note: the names in the containers stay, as in the vendor program: it
 * compares instead of assigning. */
void VLCYpManager::modified(int no, const QString& old)
{
    if (no < 0 || no >= all_yp_count)
        return;
    QString symbol = all_yp[no]->symbol;
    if (symbol == old)
        return;
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp_name[j] == old)
                myrq[i]->yp_name[j] == symbol;
        }
    }
}

/* Reagent no is new: the containers that have its name find it. */
void VLCYpManager::added(int no)
{
    if (no < 0 || no >= all_yp_count)
        return;
    YAOPIN* yp = all_yp[no];
    QString symbol = yp->symbol;
    for (int i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp_name[j] == symbol)
                myrq[i]->yp[j] = yp;
        }
    }
}

/* Writes into every reagent the numbers of the equations it takes part in: as a reactant, and as
 * a product when the equation runs both ways. */
void VLCYpManager::relateFcs()
{
    clearFcsList();
    for (int i = 0; i < all_fcs_count; i++) {
        for (int j = 0; j < all_fcs[i]->source_count; j++) {
            int no = search(all_fcs[i]->a_source[j]);
            if (no >= 0)
                all_yp[no]->fcs_list.append("[").append(QString::number(i)).append("]");
        }
        if (all_fcs[i]->i_type == 2) {
            for (int j = 0; j < all_fcs[i]->target_count; j++) {
                int no = search(all_fcs[i]->a_target[j]);
                if (no >= 0)
                    all_yp[no]->fcs_list.append("[").append(QString::number(i)).append("]");
            }
        }
    }
}

/* Nobody calls it; name ours. A test of search over the sorted reagents. */
void VLCYpManager::testSearch()
{
    for (int i = 0; i < all_yp_count; i++) {
        if (search(all_yp[i]->symbol) != i) {
            printf("Error: not search %d!!!!!!!!\n", i);
            return;
        }
    }
    if (search("[Cu(NH3)4](OH)2(\xc8\xdc") >= 0)   /* the vendor's name is cut: (溶 */
        printf("Error: search %s!!!!!!!!\n", "asldjfasfd");
    else
        printf("test search OK!!!\n");
}

/* 扩展 for one to one, 离子 when a reagent has a charge, else 普通. */
void VLCYpManager::resetFcsFanyingType(FANGCHENGSHI& fcs)
{
    if (fcs.source_count == 1 && fcs.target_count == 1) {
        fcs.fanying_type = QObject::tr("\xc0\xa9\xd5\xb9");   /* 扩展 */
        fcs.w232 = 3;
        return;
    }
    for (int i = 0; i < fcs.source_count; i++) {
        if (fcs.a_source[i].contains('+') || fcs.a_source[i].contains('-')) {
            fcs.fanying_type = QObject::tr("\xc0\xeb\xd7\xd3");   /* 离子 */
            fcs.w232 = 2;
            return;
        }
    }
    for (int i = 0; i < fcs.target_count; i++) {
        if (fcs.a_target[i].contains('+') || fcs.a_target[i].contains('-')) {
            fcs.fanying_type = QObject::tr("\xc0\xeb\xd7\xd3");   /* 离子 */
            fcs.w232 = 2;
            return;
        }
    }
    fcs.fanying_type = QObject::tr("\xc6\xd5\xcd\xa8");   /* 普通 */
    fcs.w232 = 1;
}

/* The two types as numbers. */
void VLCYpManager::resetFcsTypeI(FANGCHENGSHI& fcs)
{
    if (fcs.balance_type == QObject::tr("\xb5\xa5\xcf\xf2"))   /* 单向 */
        fcs.i_type = 1;
    else
        fcs.i_type = 2;
    if (fcs.fanying_type == QObject::tr("\xc0\xeb\xd7\xd3"))   /* 离子 */
        fcs.w232 = 2;
    else if (fcs.fanying_type == QObject::tr("\xc0\xa9\xd5\xb9"))   /* 扩展 */
        fcs.w232 = 3;
    else
        fcs.w232 = 1;
}

/* Sorts the equations of container rq by rank. */
void VLCYpManager::resortFcsIndex_(int rq)
{
    int count = myrq[rq]->fcs_count;
    FANGCHENGSHI tmp;
    for (int i = 0; i < count - 1; i++) {
        int min = i;
        int pri = getFcsPRI(myrq[rq]->fcs[i]);
        for (int j = i + 1; j < count; j++) {
            if (getFcsPRI(myrq[rq]->fcs[j]) < pri)
                min = j;
        }
        if (min != i) {
            tmp = myrq[rq]->fcs[i];
            myrq[rq]->fcs[i] = myrq[rq]->fcs[min];
            myrq[rq]->fcs[min] = tmp;
        }
    }
}

/* rq < 0: in all containers. */
void VLCYpManager::resortFcsIndex(int rq)
{
    if (rq < 0) {
        for (int i = 0; i < myrq_count; i++)
            resortFcsIndex_(i);
    } else if (rq < myrq_count) {
        resortFcsIndex_(rq);
    }
}

/* Adds the equations that can run with what is in container rq, when new reagents came in. Between ions only
 * with w16264[0]. */
void VLCYpManager::procAutoFcs_(int rq)
{
    if (myrq[rq]->w248 >= myrq[rq]->yp_count)
        return;
    QString str = "";
    QStringList list;
    for (int i = 0; i < myrq[rq]->yp_count; i++) {
        int no = search(myrq[rq]->yp_name[i]);
        if (no < 0)
            continue;
        str = all_yp[no]->fcs_list;
        if (str.length() == 0)
            continue;
        str.remove(0, 1);
        str.remove(str.length() - 1, 1);
        list = QStringList::split("][", str);
        for (int j = 0; j < list.count(); j++) {
            int fcs = list[j].toInt();
            bool found = false;
            for (int k = 0; k < myrq[rq]->fcs_count; k++) {
                if (comp_fcs(&myrq[rq]->fcs[k], all_fcs[fcs], 2) == 1) {
                    found = true;
                    break;
                }
            }
            if (found)
                continue;
            if (myrq[rq]->w16264[0] == 0 && all_fcs[fcs]->w232 == 2)
                continue;
            if (find_fyw_rq_fcs(rq, fcs) == 1 || (all_fcs[fcs]->i_type == 2 && find_scw_rq_fcs(rq, fcs) == 1))
                addFcsToRq(fcs, rq);
        }
    }
    myrq[rq]->w248 = myrq[rq]->yp_count;
}

/* rq < 0: in all containers that look for their equations themselves. */
void VLCYpManager::procAutoFcs(int rq)
{
    if (rq < 0) {
        for (int i = 0; i < myrq_count; i++) {
            if (myrq[i]->w156[2] == 1)
                procAutoFcs_(i);
        }
    } else if (rq < myrq_count) {
        if (myrq[rq]->w156[2] == 1)
            procAutoFcs_(rq);
    }
}

/* Deletes reagent no. Not water, the inert gas and CuSO4. */
bool VLCYpManager::del(int no)
{
    if (no < 0 || no >= all_yp_count)
        return false;
    YAOPIN* yp = all_yp[no];
    if (yp == gs_pYpH2O || yp == gs_pYpDxqt || yp == gs_pYpCuSO4)
        return false;
    int i;
    for (i = 0; i < myrq_count; i++) {
        for (int j = 0; j < myrq[i]->yp_count; j++) {
            if (myrq[i]->yp[j] == yp)
                myrq[i]->yp[j] = 0;
        }
    }
    if (yp) {
        delete yp;
        all_yp[no] = 0;
    }
    for (i = no; i < all_yp_count; i++)
        all_yp[i] = all_yp[i + 1];
    all_yp_count--;
    return true;
}

bool VLCYpManager::del(const QString& symbol)
{
    return del(search(symbol));
}

/* Reads the reagents from path, or from DATA_PATH's vlcyp.con. Water, the inert gas and CuSO4 are
 * added when the file has none. */
void VLCYpManager::readData(const QString& path)
{
    int i;
    gs_pYpH2O = 0;
    gs_pYpDxqt = 0;
    gs_pYpCuSO4 = 0;
    for (i = 0; i < all_yp_count; i++) {
        if (all_yp[i])
            delete all_yp[i];
        all_yp[i] = 0;
    }
    all_yp_count = 0;
    QString str = path;
    if (str.isEmpty())
        str = DATA_PATH + "vlcyp.con";
    NK2Config cfg(str);
    char buf[10] = "";
    cfg.setGroup("count");
    all_yp_count = cfg.readNumEntry("count", 0);
    if (all_yp_count <= 0) {
        qWarning("yp config file is null!!!!");
        return;
    }
    for (i = 0; i < all_yp_count; i++) {
        sprintf(buf, "yp%03d", i);
        cfg.setGroup(buf);
        all_yp[i] = new YAOPIN;
        all_yp[i]->name = cfg.readEntry("name", "");
        all_yp[i]->symbol = cfg.readEntry("symbol", "");
        str = cfg.readEntry("fenziliang", "0");
        all_yp[i]->fenziliang = str.toDouble();
        if (all_yp[i]->fenziliang <= 1e-10)
            all_yp[i]->fenziliang = 1.0;
        str = cfg.readEntry("huahejia", "0");
        all_yp[i]->huahejia = str.toDouble();
        all_yp[i]->wutai = ypBiaoShiToWuTai(all_yp[i]->symbol);
        all_yp[i]->color = cfg.readNumEntry("color", 0);
        str = cfg.readEntry("midu", "0");
        all_yp[i]->midu = str.toDouble();
        if (all_yp[i]->midu <= 1e-10)
            all_yp[i]->midu = 1.0;
        str = cfg.readEntry("rongdian", "0");
        all_yp[i]->rongdian = str.toDouble();
        str = cfg.readEntry("feidian", "1000");
        all_yp[i]->feidian = str.toDouble();
        str = cfg.readEntry("d_rongjiedu", "0");
        all_yp[i]->rongjiedu = str.toDouble();
        all_yp[i]->fcs_list = "";
        if (QObject::tr("H2O(\xd2\xba\xcc\xe5)") == all_yp[i]->symbol)   /* H2O(液体) */
            gs_pYpH2O = all_yp[i];
        else if (QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)") == all_yp[i]->symbol)   /* 惰性气体(气体) */
            gs_pYpDxqt = all_yp[i];
        else if (QObject::tr("CuSO4(\xb9\xcc\xcc\xe5)") == all_yp[i]->symbol)   /* CuSO4(固体) */
            gs_pYpCuSO4 = all_yp[i];
    }
    if (gs_pYpH2O == 0) {
        all_yp[all_yp_count] = new YAOPIN;
        gs_pYpH2O = all_yp[all_yp_count];
        all_yp[all_yp_count]->name = QObject::tr("H2O(\xd2\xba\xcc\xe5)");   /* H2O(液体) */
        all_yp[all_yp_count]->symbol = QObject::tr("H2O(\xd2\xba\xcc\xe5)");   /* H2O(液体) */
        all_yp[all_yp_count]->fenziliang = 18.016;
        all_yp[all_yp_count]->huahejia = 0;
        all_yp[all_yp_count]->wutai = 2;
        all_yp[all_yp_count]->color = 0xdaebfd;
        all_yp[all_yp_count]->midu = 1.0;
        all_yp[all_yp_count]->rongdian = 100.0;
        all_yp[all_yp_count]->feidian = 1000.0;
        all_yp[all_yp_count]->rongjiedu = 1.0;
        all_yp_count++;
    }
    if (gs_pYpDxqt == 0) {
        all_yp[all_yp_count] = new YAOPIN;
        gs_pYpDxqt = all_yp[all_yp_count];
        all_yp[all_yp_count]->name = QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5");   /* 惰性气体 */
        all_yp[all_yp_count]->symbol = QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)");   /* 惰性气体(气体) */
        all_yp[all_yp_count]->fenziliang = 29.0;
        all_yp[all_yp_count]->huahejia = 0;
        all_yp[all_yp_count]->wutai = 3;
        all_yp[all_yp_count]->color = 0xffffff;
        all_yp[all_yp_count]->midu = 0.00129;
        all_yp[all_yp_count]->rongdian = 100.0;
        all_yp[all_yp_count]->feidian = 1000.0;
        all_yp[all_yp_count]->rongjiedu = 0;
        all_yp_count++;
    }
    if (gs_pYpCuSO4 == 0) {
        all_yp[all_yp_count] = new YAOPIN;
        gs_pYpCuSO4 = all_yp[all_yp_count];
        all_yp[all_yp_count]->name = QObject::tr("CuSO4(\xb9\xcc\xcc\xe5)");   /* CuSO4(固体) */
        all_yp[all_yp_count]->symbol = QObject::tr("CuSO4(\xb9\xcc\xcc\xe5)");   /* CuSO4(固体) */
        all_yp[all_yp_count]->fenziliang = 160.0;
        all_yp[all_yp_count]->huahejia = 0;
        all_yp[all_yp_count]->wutai = 1;
        all_yp[all_yp_count]->color = 0xeeeeee;
        all_yp[all_yp_count]->midu = 2.0;
        all_yp[all_yp_count]->rongdian = 100.0;
        all_yp[all_yp_count]->feidian = 1000.0;
        all_yp[all_yp_count]->rongjiedu = 30.0;
        all_yp_count++;
    }
}

/* The counterpart of readData. */
void VLCYpManager::writeData(const QString& path)
{
    QString str = path;
    if (str.isEmpty())
        str = DATA_PATH + "vlcyp.con";
    NK2Config cfg(str);
    cfg.setGroup("count");
    cfg.writeEntry("count", all_yp_count);
    char buf[10] = "";
    for (int i = 0; i < all_yp_count; i++) {
        sprintf(buf, "yp%03d", i);
        cfg.setGroup(buf);
        cfg.writeEntry("name", all_yp[i]->name);
        cfg.writeEntry("symbol", all_yp[i]->symbol);
        str.setNum(all_yp[i]->fenziliang);
        cfg.writeEntry("fenziliang", str);
        str.setNum(all_yp[i]->huahejia);
        cfg.writeEntry("huahejia", str);
        cfg.writeEntry("color", all_yp[i]->color);
        str.setNum(all_yp[i]->midu);
        cfg.writeEntry("midu", str);
        str.setNum(all_yp[i]->rongdian);
        cfg.writeEntry("rongdian", str);
        str.setNum(all_yp[i]->feidian);
        cfg.writeEntry("feidian", str);
        str.setNum(all_yp[i]->rongjiedu);
        cfg.writeEntry("d_rongjiedu", str);
    }
    cfg.write(QString::null);
}

/* Nobody calls it; name ours. Sorts the reagents and writes the file anew. */
void VLCYpManager::rewriteData()
{
    sort();
    remove((DATA_PATH + "vlcyp.con").latin1());
    writeData(DATA_PATH + "vlcyp.con");
    printf("write ok!!!!!!!!!!!!!\n");
}
