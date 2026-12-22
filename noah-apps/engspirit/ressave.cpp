/*
 * ressave.cpp: ResSave, the backpack contents and their save file
 * (vendor TU 0x4ef370..0x4f6310).
 *
 * The TU starts inside unit u10's address range: ress_unused (0x4ef370) and
 * the get*Save accessors (0x4ef398..0x4ef488) are listed in u10's work pack
 * but belong to this TU.
 *
 * /Settings/pe/resData: float version (1.0), int record count, then one
 * _RES_SAVE_TYPE_ (id, verdict, num) per item kind owned. When it is missing
 * or older than 1.0, the pet kind's initial backpack is read from
 * /mnt/Data/pe/ini/loadRess/{chicken,pig,orangutan}/resData.
 *
 * Item IDs carry their kind in bits 16..23 (see ResPack::getResName).
 *
 * Vendor quirks kept (see the comments at each):
 * - ress_load: when resData is too old it jumps (goto) into the code that
 *   loads the initial backpack without closing resData; it then adds the
 *   initial items to whatever it had (nothing, since nothing was read).
 *   res_sum is set from the file's count, not from the items found.
 * - ress_lessen erases the list node but does not delete the item (the item
 *   objects belong to res_pack's catalogues).
 */
#include <iostream>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdio.h>
#include <unistd.h>

#include "ressave.h"
#include "respack.h"
#include "consumeobj.h"
#include "decorateobj.h"
#include "equipobj.h"
#include "petrole.h"
#include "randtrigger.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

using namespace std;

#define RES_VERSION 1.0

int PET_ID;

ResSave::ResSave()
{
    consume_save = new std::list<ConsumeObject *>;
    decorate_save = new std::list<DecorateObject *>;
    equipment_save = new std::list<EquipmentObject *>;
    primp_save = new std::list<PetPrimp *>;
    miss_save = new std::list<MissionRes *>;
    res_class = 4;
    res_sum = 0;
    consume_sum = 0;
    decorate_sum = 0;
    equipment_sum = 0;
    primp_sum = 0;
    miss_sum = 0;
    ress_load();
}

ResSave::~ResSave()
{
    ress_Save();
    delete consume_save;
    delete decorate_save;
    delete equipment_save;
    delete primp_save;
    delete miss_save;
}

int ResSave::ress_load()
{
    FILE *fp;
    FILE *fp_chicken;
    FILE *fp_orangutan;
    FILE *fp_pig;
    int i_chicken;
    int i_pig;
    int i_orangutan;
    int i_else;
    int sum = 0;
    float ver = 0;
    _RES_SAVE_TYPE_ rec;

    if ((fp = fopen(NOAH_PATH_C( "/Settings/pe/resData" ), "rb")) == NULL) {
        cout << endl << " **INIT** resData open error !!! " << endl;
load_default:
        if (pet->id == 1) {
            PET_ID = pet->id;
            cout << endl << " **INIT** 鸡 " << endl;
            if ((fp_chicken = fopen(NOAH_PATH_C( "/mnt/Data/pe/ini/loadRess/chicken/resData" ), "rb")) == NULL) {
                printf("\n **INIT** chickenfile:%s read error!\n", "/mnt/Data/pe/ini/loadRess/chicken/resData");
                return -1;
            }
            fread(&ver, 4, 1, fp_chicken);
            if (ver < RES_VERSION) {
                cout << endl << " **INIT** resData为旧资源版本 : V" << ver << endl;
                cout << endl << " **INIT** resData最新资源版本 : V" << RES_VERSION << endl;
                return -1;
            }
            fread(&sum, 4, 1, fp_chicken);
            res_sum = sum;
            for (i_chicken = 0; i_chicken < sum; i_chicken++) {
                fread(&rec, 12, 1, fp_chicken);
                resPack_load(rec.id, rec.verdict, rec.num);
            }
            fclose(fp_chicken);
        } else if (pet->id == 2) {
            PET_ID = pet->id;
            cout << endl << " **INIT** 猪 " << endl;
            if ((fp_pig = fopen(NOAH_PATH_C( "/mnt/Data/pe/ini/loadRess/pig/resData" ), "rb")) == NULL) {
                printf("\n **INIT** pigfile:%s read error!\n", "/mnt/Data/pe/ini/loadRess/pig/resData");
                return -1;
            }
            fread(&ver, 4, 1, fp_pig);
            if (ver < RES_VERSION) {
                cout << endl << " **INIT** resData为旧资源版本 : V" << ver << endl;
                cout << endl << " **INIT** resData最新资源版本 : V" << RES_VERSION << endl;
                return -1;
            }
            fread(&sum, 4, 1, fp_pig);
            res_sum = sum;
            for (i_pig = 0; i_pig < sum; i_pig++) {
                fread(&rec, 12, 1, fp_pig);
                resPack_load(rec.id, rec.verdict, rec.num);
            }
            fclose(fp_pig);
        } else if (pet->id == 3) {
            PET_ID = pet->id;
            cout << endl << " **INIT** 猴子 " << endl;
            if ((fp_orangutan = fopen(NOAH_PATH_C( "/mnt/Data/pe/ini/loadRess/orangutan/resData" ), "rb")) == NULL) {
                printf("\n **INIT** orangutanfile:%s read error!\n", "/mnt/Data/pe/ini/loadRess/orangutan/resData");
                return -1;
            }
            fread(&ver, 4, 1, fp_orangutan);
            if (ver < RES_VERSION) {
                cout << endl << " **INIT** resData为旧资源版本 : V" << ver << endl;
                cout << endl << " **INIT** resData最新资源版本 : V" << RES_VERSION << endl;
                return -1;
            }
            fread(&sum, 4, 1, fp_orangutan);
            res_sum = sum;
            for (i_orangutan = 0; i_orangutan < sum; i_orangutan++) {
                fread(&rec, 12, 1, fp_orangutan);
                resPack_load(rec.id, rec.verdict, rec.num);
            }
            fclose(fp_orangutan);
        }
    } else {
        cout << endl << " **INIT** resData open ok !!!" << endl;
        PET_ID = pet->id;
        fread(&ver, 4, 1, fp);
        if (ver < RES_VERSION) {
            cout << endl << " **INIT** resData为旧资源版本 : V" << ver << endl;
            cout << endl << " **INIT** resData最新资源版本 : V" << RES_VERSION << endl;
            /* Vendor quirk: fp is never closed on this path. */
            goto load_default;
        }
        fread(&sum, 4, 1, fp);
        res_sum = sum;
        for (i_else = 0; i_else < sum; i_else++) {
            fread(&rec, 12, 1, fp);
            resPack_load(rec.id, rec.verdict, rec.num);
        }
        fclose(fp);
    }
    cout << endl << " **INIT** 背包物品总和: " << res_sum << " == " << endl;
    cout << " **INIT** 消耗: " << consume_sum << endl;
    cout << " **INIT** 装饰: " << decorate_sum << endl;
    cout << " **INIT** 装备: " << equipment_sum << endl;
    cout << " **INIT** 装扮: " << primp_sum << endl;
    cout << " **INIT** 其他: " << miss_sum << endl;
    return 0;
}

void ResSave::ress_unused(int n)
{
}

std::list<ConsumeObject *> *ResSave::getConsumeSave()
{
    return consume_save;
}

std::list<DecorateObject *> *ResSave::getDecorateSave()
{
    return decorate_save;
}

std::list<EquipmentObject *> *ResSave::getEquipmentSave()
{
    return equipment_save;
}

std::list<PetPrimp *> *ResSave::getPrimpSave()
{
    return primp_save;
}

std::list<MissionRes *> *ResSave::getMissSave()
{
    return miss_save;
}

int ResSave::ress_Save()
{
    int sum = 0;
    int n = 0;
    float ver = RES_VERSION;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;
    _RES_SAVE_TYPE_ rec;

    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( "/Settings/pe/resData" ), "wb")) == NULL) {
        cout << endl << " **SAVE** resData write error ! " << endl;
        return -1;
    }
    cout << endl << " **SAVE** resData write ok ! " << endl;
    fwrite(&ver, 4, 1, fp);
    sum = res_sum;
    fwrite(&sum, 4, 1, fp);
    for (ci = consume_save->begin(); ci != consume_save->end(); ci++) {
        rec.id = (*ci)->getID();
        rec.verdict = (*ci)->getVerdict();
        rec.num = (*ci)->getNum();
        fwrite(&rec, 12, 1, fp);
        n++;
    }
    for (di = decorate_save->begin(); di != decorate_save->end(); di++) {
        rec.id = (*di)->getID();
        rec.verdict = (*di)->getVerdict();
        rec.num = (*di)->getNum();
        fwrite(&rec, 12, 1, fp);
        n++;
    }
    for (ei = equipment_save->begin(); ei != equipment_save->end(); ei++) {
        rec.id = (*ei)->getID();
        rec.verdict = (*ei)->getVerdict();
        rec.num = (*ei)->getNum();
        fwrite(&rec, 12, 1, fp);
        n++;
    }
    for (pi = primp_save->begin(); pi != primp_save->end(); pi++) {
        rec.id = (*pi)->getID();
        rec.verdict = (*pi)->getVerdict();
        rec.num = (*pi)->getNum();
        fwrite(&rec, 12, 1, fp);
        n++;
    }
    for (mi = miss_save->begin(); mi != miss_save->end(); mi++) {
        rec.id = (*mi)->getID();
        rec.verdict = (*mi)->getVerdict();
        rec.num = (*mi)->getNum();
        fwrite(&rec, 12, 1, fp);
        n++;
    }
    cout << endl << " **SAVE** 背包: " << n << endl;
    fclose(fp);
    sync();
    return 0;
}

int ResSave::resPack_load(int id, int verdict, int num)
{
    int type = 0;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;
    type = id & 0xff0000;

    switch (type) {
    case 0x000000:
        res_class = 1;
        break;
    case 0x010000:
        res_class = 1;
        break;
    case 0x020000:
        res_class = 1;
        break;
    case 0x030000:
        res_class = 1;
        break;
    case 0x040000:
        res_class = 1;
        break;
    case 0x050000:
        res_class = 1;
        break;
    case 0x060000:
        res_class = 1;
        break;
    case 0x070000:
        res_class = 3;
        break;
    case 0x080000:
        res_class = 2;
        break;
    case 0x090000:
        res_class = 2;
        break;
    case 0x0A0000:
        res_class = 2;
        break;
    case 0x0B0000:
        res_class = 0;
        break;
    case 0x0C0000:
        res_class = 0;
        break;
    case 0x0D0000:
        res_class = 0;
        break;
    case 0x0E0000:
        res_class = 4;
        break;
    case 0x0F0000:
        res_class = 1;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
        return -1;
    }

    if (res_class == 0) {
        consume_list = res_pack->getConsumeList();
        for (ci = consume_list->begin(); ci != consume_list->end(); ci++) {
            if ((*ci)->getID() == id) {
                (*ci)->setVerdict(verdict);
                (*ci)->setNum(num);
                consume_save->push_back(*ci);
                consume_sum++;
                break;
            }
        }
    }
    else if (res_class == 1) {
        decorate_list = res_pack->getDecorateList();
        for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
            if ((*di)->getID() == id) {
                (*di)->setVerdict(verdict);
                (*di)->setNum(num);
                decorate_save->push_back(*di);
                decorate_sum++;
                break;
            }
        }
    }
    else if (res_class == 2) {
        equipment_list = res_pack->getEquipmentList();
        for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++) {
            if ((*ei)->getID() == id) {
                (*ei)->setVerdict(verdict);
                (*ei)->setNum(num);
                equipment_save->push_back(*ei);
                equipment_sum++;
                break;
            }
        }
    }
    else if (res_class == 3) {
        primp_list = res_pack->getPrimpList();
        for (pi = primp_list->begin(); pi != primp_list->end(); pi++) {
            if ((*pi)->getID() == id) {
                (*pi)->setVerdict(verdict);
                (*pi)->setNum(num);
                primp_save->push_back(*pi);
                primp_sum++;
                break;
            }
        }
    }
    else if (res_class == 4) {
        miss_list = res_pack->getMissList();
        for (mi = miss_list->begin(); mi != miss_list->end(); mi++) {
            if ((*mi)->getID() == id) {
                (*mi)->setVerdict(verdict);
                (*mi)->setNum(num);
                miss_save->push_back(*mi);
                miss_sum++;
                break;
            }
        }
    }
    return 0;
}

int ResSave::ress_add(int id, int num, int from_shop)
{
    int found = 0;
    int type = id & 0xff0000;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;

    switch (type) {
    case 0x000000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x010000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x020000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x030000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x040000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x050000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x060000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    case 0x070000:
        res_class = 3;
        if (from_shop)
            shop_ress_class = 23;
        break;
    case 0x080000:
        res_class = 2;
        if (from_shop)
            shop_ress_class = 30;
        break;
    case 0x090000:
        res_class = 2;
        if (from_shop)
            shop_ress_class = 30;
        break;
    case 0x0A0000:
        res_class = 2;
        if (from_shop)
            shop_ress_class = 30;
        break;
    case 0x0B0000:
        res_class = 0;
        if (from_shop)
            shop_ress_class = 10;
        break;
    case 0x0C0000:
        res_class = 0;
        if (from_shop)
            shop_ress_class = 10;
        break;
    case 0x0D0000:
        res_class = 0;
        if (from_shop)
            shop_ress_class = 10;
        break;
    case 0x0E0000:
        res_class = 4;
        if (from_shop)
            shop_ress_class = 40;
        break;
    case 0x0F0000:
        res_class = 1;
        if (from_shop)
            shop_ress_class = 20;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
        return 0;
    }

    if (res_class == 0) {
        for (ci = consume_save->begin(); ci != consume_save->end(); ci++) {
            if ((*ci)->getID() == id) {
                found = 1;
                (*ci)->setNum((*ci)->getNum() + num);
                break;
            }
        }
    }
    else if (res_class == 1) {
        for (di = decorate_save->begin(); di != decorate_save->end(); di++) {
            if ((*di)->getID() == id) {
                found = 1;
                (*di)->setNum((*di)->getNum() + num);
                break;
            }
        }
    }
    else if (res_class == 2) {
        for (ei = equipment_save->begin(); ei != equipment_save->end(); ei++) {
            if ((*ei)->getID() == id) {
                found = 1;
                (*ei)->setNum((*ei)->getNum() + num);
                break;
            }
        }
    }
    else if (res_class == 3) {
        for (pi = primp_save->begin(); pi != primp_save->end(); pi++) {
            if ((*pi)->getID() == id) {
                found = 1;
                (*pi)->setNum((*pi)->getNum() + num);
                break;
            }
        }
    }
    else if (res_class == 4) {
        for (mi = miss_save->begin(); mi != miss_save->end(); mi++) {
            if ((*mi)->getID() == id) {
                found = 1;
                (*mi)->setNum((*mi)->getNum() + num);
                break;
            }
        }
    }
    if (found != 1) {
        if (res_class == 0) {
            consume_list = res_pack->getConsumeList();
            for (ci = consume_list->begin(); ci != consume_list->end(); ci++) {
                if ((*ci)->getID() == id) {
                    (*ci)->setNum(num);
                    consume_save->push_back(*ci);
                    res_sum++;
                    break;
                }
            }
        }
        else if (res_class == 1) {
            decorate_list = res_pack->getDecorateList();
            for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
                if ((*di)->getID() == id) {
                    (*di)->setNum(num);
                    decorate_save->push_back(*di);
                    res_sum++;
                    break;
                }
            }
        }
        else if (res_class == 2) {
            equipment_list = res_pack->getEquipmentList();
            for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++) {
                if ((*ei)->getID() == id) {
                    (*ei)->setNum(num);
                    equipment_save->push_back(*ei);
                    res_sum++;
                    break;
                }
            }
        }
        else if (res_class == 3) {
            primp_list = res_pack->getPrimpList();
            for (pi = primp_list->begin(); pi != primp_list->end(); pi++) {
                if ((*pi)->getID() == id) {
                    (*pi)->setNum(num);
                    primp_save->push_back(*pi);
                    res_sum++;
                    break;
                }
            }
        }
        else if (res_class == 4) {
            miss_list = res_pack->getMissList();
            for (mi = miss_list->begin(); mi != miss_list->end(); mi++) {
                if ((*mi)->getID() == id) {
                    (*mi)->setNum(num);
                    miss_save->push_back(*mi);
                    res_sum++;
                    break;
                }
            }
        }
    }
    cout << "res_sum = " << res_sum << endl;
    return 1;
}

int ResSave::ress_lessen(int id)
{
    int type = id & 0xff0000;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;

    switch (type) {
    case 0x000000:
        res_class = 1;
        break;
    case 0x010000:
        res_class = 1;
        break;
    case 0x020000:
        res_class = 1;
        break;
    case 0x030000:
        res_class = 1;
        break;
    case 0x040000:
        res_class = 1;
        break;
    case 0x050000:
        res_class = 1;
        break;
    case 0x060000:
        res_class = 1;
        break;
    case 0x070000:
        res_class = 3;
        break;
    case 0x080000:
        res_class = 2;
        break;
    case 0x090000:
        res_class = 2;
        break;
    case 0x0A0000:
        res_class = 2;
        break;
    case 0x0B0000:
        res_class = 0;
        break;
    case 0x0C0000:
        res_class = 0;
        break;
    case 0x0D0000:
        res_class = 0;
        break;
    case 0x0E0000:
        res_class = 4;
        break;
    case 0x0F0000:
        res_class = 1;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
        return 0;
    }

    if (res_class == 0) {
        for (ci = consume_save->begin(); ci != consume_save->end(); ci++) {
            if ((*ci)->getID() == id) {
                if ((*ci)->getNum() < 2) {
                    consume_save->erase(ci);
                    res_sum--;
                } else {
                    (*ci)->setNum((*ci)->getNum() - 1);
                }
                break;
            }
        }
    }
    else if (res_class == 1) {
        for (di = decorate_save->begin(); di != decorate_save->end(); di++) {
            if ((*di)->getID() == id) {
                if ((*di)->getNum() < 2) {
                    decorate_save->erase(di);
                    res_sum--;
                } else {
                    (*di)->setNum((*di)->getNum() - 1);
                }
                break;
            }
        }
    }
    else if (res_class == 2) {
        for (ei = equipment_save->begin(); ei != equipment_save->end(); ei++) {
            if ((*ei)->getID() == id) {
                if ((*ei)->getNum() < 2) {
                    equipment_save->erase(ei);
                    res_sum--;
                } else {
                    (*ei)->setNum((*ei)->getNum() - 1);
                }
                break;
            }
        }
    }
    else if (res_class == 3) {
        for (pi = primp_save->begin(); pi != primp_save->end(); pi++) {
            if ((*pi)->getID() == id) {
                if ((*pi)->getNum() < 2) {
                    primp_save->erase(pi);
                    res_sum--;
                } else {
                    (*pi)->setNum((*pi)->getNum() - 1);
                }
                break;
            }
        }
    }
    else if (res_class == 4) {
        for (mi = miss_save->begin(); mi != miss_save->end(); mi++) {
            if ((*mi)->getID() == id) {
                if ((*mi)->getNum() < 2) {
                    miss_save->erase(mi);
                    res_sum--;
                } else {
                    (*mi)->setNum((*mi)->getNum() - 1);
                }
                break;
            }
        }
    }
    cout << "res_sum = " << res_sum << endl;
    return 1;
}
