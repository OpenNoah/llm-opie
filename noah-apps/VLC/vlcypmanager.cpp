/* vlcypmanager.cpp: VLCYpManager. See vlcypmanager.h. */

#include "vlcypmanager.h"
#include "vlcdata.h"
#include "vldeps.h"
#include <qobject.h>
#include <stdio.h>

extern QString DATA_PATH;
int ypBiaoShiToWuTai(const QString&);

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

/* Writes into every reagent the numbers of the equations it takes part in: as a reactant, and as
 * a product when the equation runs both ways. */
void VLCYpManager::relateFcs()
{
    clearFcsList();
    for (int i = 0; i < all_fcs_count; i++) {
        for (int j = 0; j < all_fcs[i]->source_count; j++) {
            int no = search(all_fcs[i]->a_source[j]);
            if (no >= 0)
                ((all_yp[no]->fcs_list += "[") += QString::number(i)) += "]";
        }
        if (all_fcs[i]->i_type == 2) {
            for (int j = 0; j < all_fcs[i]->target_count; j++) {
                int no = search(all_fcs[i]->a_target[j]);
                if (no >= 0)
                    ((all_yp[no]->fcs_list += "[") += QString::number(i)) += "]";
            }
        }
    }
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
        if (all_yp[i]->symbol == QObject::tr("H2O(\xd2\xba\xcc\xe5)"))   /* H2O(液体) */
            gs_pYpH2O = all_yp[i];
        else if (all_yp[i]->symbol == QObject::tr("\xb6\xe8\xd0\xd4\xc6\xf8\xcc\xe5(\xc6\xf8\xcc\xe5)"))   /* 惰性气体(气体) */
            gs_pYpDxqt = all_yp[i];
        else if (all_yp[i]->symbol == QObject::tr("CuSO4(\xb9\xcc\xcc\xe5)"))   /* CuSO4(固体) */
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
