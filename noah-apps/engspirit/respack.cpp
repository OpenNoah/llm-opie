/*
 * respack.cpp: ResPack (the player's resources), PetPrimp, MissionRes
 * (vendor TU 0x489be0..0x49e0a0). The trivial accessors come first
 * (0x489be0..0x48a784: PetPrimp size/ID accessors, MissionRes, ResPack's list
 * getters and *_id accessors), then the TU's <iostream> static initialiser,
 * then the rest from ResPack::get_primp_object (0x48a8f4). Functions without
 * a .dynsym entry (never referenced) have guessed names.
 *
 * Data files:
 *   /mnt/Data/pe/icons/ress/{consume,decorate,equip,primp,misson}.bin
 *       item catalogues and their pictures (RessFileHeader).
 *   /mnt/Data/pe/ini/Homes.ini      the initial furniture of a new game.
 *   /Settings/pe/homeData           float version 1.1, int count, then one
 *                                   _DECORATE_TYPE_ per placed piece.
 *   /Settings/pe/armsData           float version 1.0, then the five worn
 *                                   item IDs (weapon .. back cosmetic).
 *
 * Item IDs carry their kind in bits 16..23 (see getResName):
 *   0x00..0x06, 0x0f decoration   0x07 pet dress-up   0x08..0x0a equipment
 *   0x0b..0x0d consumable         0x0e mission item
 *
 * Vendor quirks kept (see the comments at each):
 * - getResName / getResPixmap / getFurniturePixmap: for an ID outside the
 *   known kinds the kind variable stays uninitialised; getResPixmap then also
 *   calls unloadRessBinFile() on a header that was never loaded.
 * - listDecorate / listConsume / listOther / listPrimp load the item picture
 *   with getEquipmentItemFromBinFile() (the same lookup for every kind, so it
 *   works).
 * - get_delete_decorate dereferences the iterator after erase() to delete
 *   the object (use after free of the list node).
 * - home_listDecorate leaks the new DecorateObject when the ID is not in the
 *   catalogue and then falls off the end without a return value; it copies
 *   the description from getName() (so the description becomes the name).
 * - InitHome never deletes its IniFile, ignores loadRessBinFile's result and
 *   gives every piece the name "name" and the description "depict" (the
 *   strings read from Homes.ini are unused).
 * - open_arms / open_home do not fclose() the file when its version is too
 *   old.
 * - close_home writes a record with the previous record's room (or an
 *   uninitialised one) when a piece's room is not 0..2.
 *
 * Not referenced anywhere in the vendor binary (so absent from its .dynsym;
 * the names are ours): ResPack::getDecoratePixmap{,2}, loadShopImages, and
 * PetPrimp's get/load*Pixmap. They are kept because they occupy the TU.
 */
#include <iostream>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdio.h>
#include <unistd.h>

#include "respack.h"
#include "resbase.h"
#include "ressbinfile.h"
#include "consumeobj.h"
#include "decorateobj.h"
#include "equipobj.h"
#include "inifile.h"


using namespace std;

#define DECORATE_BIN "/mnt/Data/pe/icons/ress/decorate.bin"
#define CONSUME_BIN "/mnt/Data/pe/icons/ress/consume.bin"
#define EQUIP_BIN "/mnt/Data/pe/icons/ress/equip.bin"
#define PRIMP_BIN "/mnt/Data/pe/icons/ress/primp.bin"
#define MISSON_BIN "/mnt/Data/pe/icons/ress/misson.bin"
#define ARMS_DATA "/Settings/pe/armsData"
#define HOME_DATA "/Settings/pe/homeData"
#define ARMS_VERSION 1.0
#define HOME_VERSION 1.1

int PetPrimp::getPosition()
{
    return position;
}

void PetPrimp::setObverseWidth()
{
    obverse_width = obverse_pix.size().width();
}

int PetPrimp::getObverseWidth()
{
    return obverse_width;
}

void PetPrimp::setObverseHeight()
{
    obverse_height = obverse_pix.size().height();
}

int PetPrimp::getObverseHeight()
{
    return obverse_height;
}

void PetPrimp::setRearWidth()
{
    rear_width = rear_pix.size().width();
}

int PetPrimp::getRearWidth()
{
    return rear_width;
}

void PetPrimp::setRearHeight()
{
    rear_height = rear_pix.size().height();
}

int PetPrimp::getRearHeight()
{
    return rear_height;
}

void PetPrimp::setLeftWidth()
{
    left_width = left_pix.size().width();
}

int PetPrimp::getLeftWidth()
{
    return left_width;
}

void PetPrimp::setLeftHeight()
{
    left_height = left_pix.size().height();
}

int PetPrimp::getLeftHeight()
{
    return left_height;
}

void PetPrimp::setRightWidth()
{
    right_width = right_pix.size().width();
}

int PetPrimp::getRightWidth()
{
    return right_width;
}

void PetPrimp::setRightHeight()
{
    right_height = right_pix.size().height();
}

int PetPrimp::getRightHeight()
{
    return right_height;
}

void PetPrimp::setObverse_ID(int id)
{
    obverse_id = id;
}

int PetPrimp::getObverse_ID()
{
    return obverse_id;
}

void PetPrimp::setRear_ID(int id)
{
    rear_id = id;
}

int PetPrimp::getRear_ID()
{
    return rear_id;
}

void PetPrimp::setLeft_ID(int id)
{
    left_id = id;
}

int PetPrimp::getLeft_ID()
{
    return left_id;
}

void PetPrimp::setRight_ID(int id)
{
    right_id = id;
}

int PetPrimp::getRight_ID()
{
    return right_id;
}

void MissionRes::setTriggerID(int id)
{
    trigger_id = id;
}

int MissionRes::getTriggerID()
{
    return trigger_id;
}

std::list<ConsumeObject *> *ResPack::getConsumeList()
{
    return consume_list;
}

std::list<DecorateObject *> *ResPack::getDecorateList()
{
    return decorate_list;
}

std::list<DecorateObject *> *ResPack::get_DecorateList()
{
    return home_list;
}

std::list<EquipmentObject *> *ResPack::getEquipmentList()
{
    return equipment_list;
}

std::list<PetPrimp *> *ResPack::getPrimpList()
{
    return primp_list;
}

int ResPack::get_add_decorate(DecorateObject *obj)
{
    home_list->push_back(obj);
    return 0;
}

std::list<MissionRes *> *ResPack::getMissList()
{
    return miss_list;
}

void ResPack::set_weapon_id(int id)
{
    weapon_id = id;
}

void ResPack::set_protect_tool_id(int id)
{
    protect_tool_id = id;
}

void ResPack::set_magic_tool_id(int id)
{
    magic_tool_id = id;
}

void ResPack::set_head_cosmetic_id(int id)
{
    head_cosmetic_id = id;
}

void ResPack::set_back_cosmetic_id(int id)
{
    back_cosmetic_id = id;
}

int ResPack::get_weapon_id()
{
    return weapon_id;
}

int ResPack::get_protect_tool_id()
{
    return protect_tool_id;
}

int ResPack::get_magic_tool_id()
{
    return magic_tool_id;
}

int ResPack::get_head_cosmetic_id()
{
    return head_cosmetic_id;
}

int ResPack::get_back_cosmetic_id()
{
    return back_cosmetic_id;
}

/* 0x48a760: an empty member function (it stores only "this"); never
 * referenced, so its class and name are unknown. */
void ResPack::unknown_48a760()
{
}

EquipmentObject *ResPack::get_equipment_object(int id)
{
    std::list<EquipmentObject *>::iterator it;

    for (it = equipment_list->begin(); it != equipment_list->end(); it++) {
        if ((*it)->getID() == id)
            return *it;
    }
    return NULL;
}

int ResPack::set_weapon_pixm(QPixmap p)
{
    weapon_pix = p;
    return 0;
}

void PetPrimp::loadObversePixmap(QString file)
{
    if (obverse_pix.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

int ResPack::set_protect_tool_pixm(QPixmap p)
{
    protect_tool_pix = p;
    return 0;
}

PetPrimp::PetPrimp()
{
    position = 1;
    obverse_width = 0;
    obverse_height = 0;
    rear_width = 0;
    rear_height = 0;
    left_width = 0;
    left_height = 0;
    right_width = 0;
    right_height = 0;
    obverse_id = 0;
    rear_id = 0;
    left_id = 0;
    right_id = 0;
}

int ResPack::set_magic_tool_pixm(QPixmap p)
{
    magic_tool_pix = p;
    return 0;
}

int ResPack::set_head_cosmetic_pixm(QPixmap p)
{
    head_cosmetic_pix = p;
    return 0;
}

QPixmap ResPack::getDecoratePixmap2(int pic_id)
{
    QPixmap pix;
    RessFileHeader hdr;

    loadRessBinFile(DECORATE_BIN, &hdr);
    pix = getDecorateItemFromBinFile(&hdr, pic_id);
    unloadRessBinFile(&hdr);
    return pix;
}

QPixmap PetPrimp::getObversePixmap()
{
    return obverse_pix;
}

QPixmap PetPrimp::getRearPixmap()
{
    return rear_pix;
}

QPixmap PetPrimp::getLeftPixmap()
{
    return left_pix;
}

/* Not referenced by the vendor. */
QPixmap PetPrimp::getRightPixmap()
{
    return right_pix;
}

QPixmap ResPack::get_weapon_pix()
{
    return weapon_pix;
}

QPixmap ResPack::get_protect_tool_pix()
{
    return protect_tool_pix;
}

QPixmap ResPack::get_magic_tool_pix()
{
    return magic_tool_pix;
}

void PetPrimp::loadRearPixmap(QString file)
{
    if (rear_pix.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

QPixmap ResPack::get_head_cosmetic_pix()
{
    return head_cosmetic_pix;
}

int ResPack::set_weapon_pix(int id)
{
    weapon_pix = getResPixmap(id);
    return 0;
}

int ResPack::set_protect_tool_pix(int id)
{
    protect_tool_pix = getResPixmap(id);
    return 0;
}

int ResPack::set_magic_tool_pix(int id)
{
    magic_tool_pix = getResPixmap(id);
    return 0;
}

int ResPack::set_head_cosmetic_pix(int id)
{
    head_cosmetic_pix = getResPixmap(id);
    return 0;
}

int ResPack::set_back_cosmetic_pix(int id)
{
    back_cosmetic_pix = getResPixmap(id);
    return 0;
}

void PetPrimp::setPosition(int p)
{
    switch (p) {
    case 1:
        position = 1;
        break;
    case 2:
        position = 2;
        break;
    default:
        cout << "位置范围 1~2 :" << p << " error" << endl;
    }
}

int ResPack::open_home()
{
    FILE *fp;
    int i;
    int count = 0;
    float version = 0;

    if ((fp = fopen(NOAH_PATH_C( HOME_DATA ), "rb")) == NULL) {
        cout << endl << " **INIT** homeData open error" << endl;
        InitHome();
        return -1;
    }
    cout << endl << " **INIT** homeData open ok !!!" << endl;
    fread(&version, 4, 1, fp);
    if (version < HOME_VERSION) {
        cout << endl << " **INIT** homeData为旧资源版本 : V" << version << endl;
        cout << endl << " **INIT** homeData最新资源版本 : V" << HOME_VERSION << endl;
        InitHome();
        return -1;  /* Vendor quirk: fp is not closed */
    }
    fread(&count, 4, 1, fp);
    home_count = count;
    _DECORATE_TYPE_ *rec = new _DECORATE_TYPE_;
    for (i = 0; i < count; i++) {
        fread(rec, 16, 1, fp);
        home_listDecorate(rec);
    }
    delete rec;
    cout << endl << " **INIT** 初始化家具: " << home_count << endl;
    fclose(fp);
    return 0;
}

PetPrimp::~PetPrimp()
{
}

void PetPrimp::loadLeftPixmap(QString file)
{
    if (left_pix.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

/* Not referenced by the vendor: load a view's picture from the images
 * directory. */
void PetPrimp::loadRightPixmap(QString file)
{
    if (right_pix.load("/mnt/Data/pe/icons/ress/images/" + file)) {
    } else {
        cout << " 图片装载失败 " << endl;
    }
}

MissionRes::MissionRes()
{
    trigger_id = 0;
}

ResPack::ResPack()
    : QObject(0, 0)
{
    int equip_count = 0;
    int dress_count = 0;

    consume_list = new std::list<ConsumeObject *>;
    decorate_list = new std::list<DecorateObject *>;
    home_list = new std::list<DecorateObject *>;
    equipment_list = new std::list<EquipmentObject *>;
    primp_list = new std::list<PetPrimp *>;
    miss_list = new std::list<MissionRes *>;
    home_count = 0;

    if (InitConsume() >= 0)
        cout << "ConsumeList OK !" << endl;
    else
        cout << "ConsumeList error !" << endl;
    if (InitDecorate() >= 0)
        cout << "DecorateList OK !" << endl;
    else
        cout << "DecorateList error !" << endl;
    if (InitEquipment() >= 0)
        cout << "EquipmenList OK !" << endl;
    else
        cout << "EquipmenList error !" << endl;
    if (InitPrimp() >= 0)
        cout << "PrimpList OK !" << endl;
    else
        cout << "PrimpList error !" << endl;
    if (InitOther() >= 0)
        cout << "MissList OK !" << endl;
    else
        cout << "MissList error !" << endl;

    open_home();
    /* (an empty then-branch, as the vendor's code tests the condition) */
    if (open_arms() >= 0) {
    } else {
        weapon_id = 0;
        protect_tool_id = 0;
        magic_tool_id = 0;
        head_cosmetic_id = 0;
        back_cosmetic_id = 0;
    }
    if (get_weapon_id()) {
        set_weapon_pix(get_weapon_id());
        equip_count++;
    }
    if (get_protect_tool_id()) {
        set_protect_tool_pix(get_protect_tool_id());
        equip_count++;
    }
    if (get_magic_tool_id()) {
        set_magic_tool_pix(get_magic_tool_id());
        equip_count++;
    }
    if (get_head_cosmetic_id()) {
        set_head_cosmetic_pix(get_head_cosmetic_id());
        dress_count++;
    }
    if (get_back_cosmetic_id()) {
        set_back_cosmetic_pix(get_back_cosmetic_id());
        dress_count++;
    }
    cout << endl << " **INIT** 宠物身上装备总数: " << equip_count + dress_count << " == " << endl;
    cout << " **INIT** 装备: " << equip_count << endl;
    cout << " **INIT** 装扮: " << dress_count << endl;
}

int ResPack::InitPrimp()
{
    int i = 0;
    RessFileHeader hdr;
    PRIMP_TYPE item;

    if (loadRessBinFile(PRIMP_BIN, &hdr)) {
        cout << "primp.bin open ok !" << endl;
    } else {
        cout << "primp.bin open error !" << endl;
        return -1;
    }
    for (i = 0; i < hdr.item_count; i++) {
        getPrimpItemFromBinFile(&hdr, i, &item);
        listPrimp(&item, hdr);
    }
    unloadRessBinFile(&hdr);
    return 0;
}

int ResPack::InitOther()
{
    int i = 0;
    RessFileHeader hdr;
    MISSION_TYPE item;

    if (loadRessBinFile(MISSON_BIN, &hdr)) {
        cout << "misson.bin open ok !" << endl;
    } else {
        cout << "misson.bin open error !" << endl;
        return -1;
    }
    for (i = 0; i < hdr.item_count; i++) {
        getOtherItemFromBinFile(&hdr, i, &item);
        listOther(&item, hdr);
    }
    unloadRessBinFile(&hdr);
    return 0;
}

MissionRes::~MissionRes()
{
}

ResPack::~ResPack()
{
    std::list<DecorateObject *>::iterator hi;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;

    close_home();
    close_arms();
    for (hi = home_list->begin(); hi != home_list->end(); hi++)
        delete *hi;
    for (ci = consume_list->begin(); ci != consume_list->end(); ci++)
        delete *ci;
    for (di = decorate_list->begin(); di != decorate_list->end(); di++)
        delete *di;
    for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++)
        delete *ei;
    for (pi = primp_list->begin(); pi != primp_list->end(); pi++)
        delete *pi;
    for (mi = miss_list->begin(); mi != miss_list->end(); mi++)
        delete *mi;
    delete home_list;
    delete consume_list;
    delete decorate_list;
    delete equipment_list;
    delete primp_list;
    delete miss_list;
}

/* One homeData record: a copy of the catalogue item at the saved place. */
int ResPack::home_listDecorate(_DECORATE_TYPE_ *rec)
{
    std::list<DecorateObject *>::iterator it;
    DecorateObject *obj = new DecorateObject;
    RessFileHeader hdr;

    for (it = decorate_list->begin(); it != decorate_list->end(); it++) {
        if (rec->id == (*it)->getID()) {
            obj->setClass((*it)->getClass());
            obj->setID((*it)->getID());
            obj->setInShop((*it)->getInShop());
            obj->setCanTrade((*it)->getCanTrade());
            obj->setVerdict(1);
            obj->setNum((*it)->getNum());
            obj->setMoney((*it)->getMoney());
            obj->setGrade((*it)->getGrade());
            obj->setMax((*it)->getMax());
            obj->setImage_ID((*it)->getImage_ID());
            if ((*it)->getImage().isNull() != true) {
                obj->setImage((*it)->getImage());
                obj->setWidth();
                obj->setHeight();
            } else {
                cout << "getImage is null ! " << (*it)->getImage_ID() << endl;
                /* (the vendor's code branches past on failure, like a goto) */
                if (!loadRessBinFile(DECORATE_BIN, &hdr))
                    goto image_done;
                obj->setImage(getEquipmentItemFromBinFile(&hdr, (*it)->getImage_ID()));
                obj->setWidth();
                obj->setHeight();
                unloadRessBinFile(&hdr);
            }
        image_done:
            obj->setrName((*it)->getName().ascii());
            obj->setName();
            /* Vendor quirk: the description is copied from the name */
            obj->setrDepict((*it)->getName().ascii());
            obj->setDepict();
            obj->setCoordinate(rec->x, rec->y);
            obj->setPosition((*it)->position);
            obj->setCallback((*it)->callback);
            obj->setMoved((*it)->moved);
            obj->setPenetration((*it)->penetration);
            obj->setCleanness((*it)->cleanness);
            obj->setBloodPerSec((*it)->blood_per_sec);
            obj->setMoodPerSec((*it)->mood_per_sec);
            obj->setFunction((*it)->function);
            obj->setFunctionaddmood((*it)->function_add_mood);
            obj->setFunctionadddear((*it)->function_add_dear);
            obj->setPicture_ID((*it)->picture_id);
            if ((*it)->picture.isNull() != true) {
                obj->setPicture((*it)->picture);
                obj->set_put_Length();
                obj->set_put_Width();
            } else {
                cout << "resPicture is null ! " << (*it)->picture_id << endl;
                if (!loadRessBinFile(DECORATE_BIN, &hdr))
                    goto picture_done;
                obj->setPicture(getEquipmentItemFromBinFile(&hdr, (*it)->picture_id));
                obj->set_put_Length();
                obj->set_put_Width();
                unloadRessBinFile(&hdr);
            }
        picture_done:
            obj->setRoom(rec->room);
            home_list->push_back(obj);
            return 0;
        }
    }
    /* Vendor quirk: obj leaks when the ID is not in the catalogue, and the
     * function ends without a return value. */
#if __GNUC__ > 4 || defined(__clang__)
    return 0;       /* newer g++ emits no return at all here; the caller ignores it */
#endif
}

int ResPack::close_home()
{
    FILE *fp;
    int count = 0;
    float version = HOME_VERSION;
    std::list<DecorateObject *>::iterator it;
    _DECORATE_TYPE_ rec;
#ifndef __mips__
    rec.room = 0;
#endif

    if (home_list == NULL)
        return -1;
    if ((fp = fopen(NOAH_PATH_C( HOME_DATA ), "wb")) == NULL) {
        cout << endl << " **SAVE** homeData write error ! " << endl;
        return -1;
    }
    cout << endl << " **SAVE** homeData write ok ! " << endl;
    fwrite(&version, 4, 1, fp);
    count = home_list->size();
    fwrite(&count, 4, 1, fp);
    for (it = home_list->begin(); it != home_list->end(); it++) {
        rec.id = (*it)->getID();
        rec.x = (*it)->get_x_Coordinate();
        rec.y = (*it)->get_y_Coordinate();
        switch ((*it)->getRoom()) {
        case 0:
            rec.room = 0;
            break;
        case 1:
            rec.room = 1;
            break;
        case 2:
            rec.room = 2;
            break;
        default:
            /* Vendor quirk: rec.room keeps its previous value */
            cout << endl << " **SAVE** 房间范围 0~2 : error" << endl;
        }
        fwrite(&rec, 16, 1, fp);
    }
    cout << endl << " **SAVE** 存储 : " << count << endl;
    fclose(fp);
    sync();
    return 0;
}

int ResPack::open_arms()
{
    FILE *fp;
    float version = 0;

    if ((fp = fopen(NOAH_PATH_C( ARMS_DATA ), "rb")) == NULL) {
        cout << endl << " **INIT** armsData open error" << endl;
        return -1;
    }
    cout << endl << " **INIT** armsData open ok !!!" << endl;
    fread(&version, 4, 1, fp);
    if (version < ARMS_VERSION) {
        cout << endl << " **INIT** armsData为旧资源版本 : V" << version << endl;
        cout << endl << " **INIT** armsData最新资源版本 : V" << ARMS_VERSION << endl;
        weapon_id = 0;
        protect_tool_id = 0;
        magic_tool_id = 0;
        head_cosmetic_id = 0;
        back_cosmetic_id = 0;
        return -1;  /* Vendor quirk: fp is not closed */
    }
    fread(&weapon_id, 20, 1, fp);
    fclose(fp);
    return 0;
}

int ResPack::close_arms()
{
    FILE *fp;
    float version = ARMS_VERSION;

    if ((fp = fopen(NOAH_PATH_C( ARMS_DATA ), "wb")) == NULL) {
        cout << endl << " **SAVE** armsData write error ! " << endl;
        return -1;
    }
    cout << endl << " **SAVE** armsData write ok ! " << endl;
    fwrite(&version, 4, 1, fp);
    fwrite(&weapon_id, 20, 1, fp);
    fclose(fp);
    sync();
    return 0;
}

/* A new game: the furniture listed in Homes.ini. */
void ResPack::InitHome()
{
    unsigned int count = 0;
    unsigned int i = 0;
    QString section("");
    QString str("");
    unsigned int value = 0;
    unsigned int value2 = 0;
    bool create;    /* set but unused */
    IniFile *ini;
    DecorateObject *obj;
    RessFileHeader hdr;

    /* (declaration order fixes the vendor's stack slots: the scalars whose
     * address is never taken are laid out in reverse order) */
    create = true;
    ini = new IniFile(QString("/mnt/Data/pe/ini/Homes.ini"), true);
    ini->ini_file_read_int("system", "count", count);
    cout << endl << " **INIT** Items.ini count=" << count << endl;
    /* Vendor quirk: the result is not checked */
    loadRessBinFile(DECORATE_BIN, &hdr);
    for (; i < count; i++) {
        section.sprintf("%s%d", "Item", i);
        obj = new DecorateObject;
        ini->ini_file_read_int((char *)section.ascii(), "ID", value);
        obj->setID(value);
        ini->ini_file_read_string((char *)section.ascii(), "Name", str);
        /* Vendor quirk: a literal instead of the name just read */
        obj->setrName("name");
        ini->ini_file_read_int((char *)section.ascii(), "InShop", value);
        obj->setInShop(value);
        ini->ini_file_read_int((char *)section.ascii(), "CanTrade", value);
        obj->setCanTrade(value);
        ini->ini_file_read_int((char *)section.ascii(), "price", value);
        obj->setMoney(value);
        ini->ini_file_read_int((char *)section.ascii(), "icon", value);
        if (value != 0)
            obj->setImage_ID(value);
        ini->ini_file_read_int((char *)section.ascii(), "levellmt", value);
        obj->setGrade(value);
        ini->ini_file_read_string((char *)section.ascii(), "bewrite", str);
        obj->setrDepict("depict");
        ini->ini_file_read_int((char *)section.ascii(), "room", value);
        obj->setRoom(value);
        obj->setVerdict(1);
        ini->ini_file_read_int((char *)section.ascii(), "room_x", value);
        ini->ini_file_read_int((char *)section.ascii(), "room_y", value2);
        obj->setCoordinate(value, value2);
        ini->ini_file_read_int((char *)section.ascii(), "position", value);
        obj->setPosition(value);
        ini->ini_file_read_int((char *)section.ascii(), "callback", value);
        obj->setCallback(value);
        ini->ini_file_read_int((char *)section.ascii(), "moved", value);
        obj->setMoved(value);
        ini->ini_file_read_int((char *)section.ascii(), "cleanness", value);
        obj->setCleanness(value);
        ini->ini_file_read_int((char *)section.ascii(), "bloodPerSec", value);
        obj->setBloodPerSec(value);
        ini->ini_file_read_int((char *)section.ascii(), "moodperSec", value);
        obj->setMoodPerSec(value);
        ini->ini_file_read_int((char *)section.ascii(), "function", value);
        obj->setFunction(value);
        ini->ini_file_read_int((char *)section.ascii(), "functionaddmood", value);
        obj->setFunctionaddmood(value);
        ini->ini_file_read_int((char *)section.ascii(), "functionadddear", value);
        obj->setFunctionadddear(value);
        ini->ini_file_read_int((char *)section.ascii(), "picture", value);
        if (value != 0) {
            obj->setPicture_ID(value);
            obj->setPicture(getDecorateItemFromBinFile(&hdr, value));
            obj->set_put_Length();
            obj->set_put_Width();
        }
        home_list->push_back(obj);
    }
    unloadRessBinFile(&hdr);
    home_count = i;
    cout << endl << " **INIT** 初始化家具: " << home_count << endl;
    /* Vendor quirk: ini is never deleted */
}

int ResPack::get_delete_decorate(DecorateObject *obj)
{
    int n = 0;      /* unused (the vendor's code initialises a local here) */
    std::list<DecorateObject *>::iterator it;

    for (it = home_list->begin(); it != home_list->end(); it++) {
        if (obj->getID() == (*it)->getID()
            && obj->get_x_Coordinate() == (*it)->get_x_Coordinate()
            && obj->getRoom() == (*it)->getRoom()) {
            cout << "删除物品的ID: " << (*it)->getID() << endl;
            cout << "删除物品的x坐标: " << (*it)->get_x_Coordinate() << endl;
            cout << "删除物品所在房间: " << (*it)->getRoom() << endl;
#ifdef __mips__
            home_list->erase(it);
            /* Vendor quirk: it is no longer valid after erase() */
            delete *it;
#else
            delete *it;
            home_list->erase(it);
#endif
            break;
        }
    }
    return 0;
}

int ResPack::InitConsume()
{
    int i = 0;
    RessFileHeader hdr;
    CONSUME_TYPE item;

    if (loadRessBinFile(CONSUME_BIN, &hdr)) {
        cout << "consume.bin open ok !" << endl;
    } else {
        cout << "consume.bin open error !" << endl;
        return -1;
    }
    for (i = 0; i < hdr.item_count; i++) {
        getConsumeItemFromBinFile(&hdr, i, &item);
        listConsume(&item, hdr);
    }
    unloadRessBinFile(&hdr);
    return 0;
}

int ResPack::listConsume(CONSUME_TYPE *item, RessFileHeader hdr)
{
    ConsumeObject *obj = new ConsumeObject;

    obj->setClass(item->res_class);
    obj->setID(item->id);
    obj->setInShop(item->in_shop);
    obj->setCanTrade(item->can_trade);
    obj->setMoney(item->money);
    obj->setGrade(item->grade);
    obj->setMax(item->max);
    obj->setImage_ID(item->image_id);
    obj->setrName(item->name);
    obj->setName();
    obj->setrDepict(item->depict);
    obj->setDepict();
    obj->setAddwhat(item->addwhat);
    obj->setEfficacy(item->efficacy);
    obj->setMoods(item->moods);
    if (item->in_shop == 1)
        obj->setImage(getEquipmentItemFromBinFile(&hdr, item->image_id));
    consume_list->push_back(obj);
    return 0;
}

int ResPack::InitDecorate()
{
    int i = 0;
    RessFileHeader hdr;
    DECORATE_TYPE item;

    if (loadRessBinFile(DECORATE_BIN, &hdr)) {
        cout << "decorate.bin open ok !" << endl;
    } else {
        cout << "decorate.bin open error !" << endl;
        return -1;
    }
    for (i = 0; i < hdr.item_count; i++) {
        getDecorateItemFromBinFile(&hdr, i, &item);
        listDecorate(&item, hdr);
    }
    unloadRessBinFile(&hdr);
    return 0;
}

int ResPack::listDecorate(DECORATE_TYPE *item, RessFileHeader hdr)
{
    DecorateObject *obj = new DecorateObject;

    obj->setClass(item->res_class);
    obj->setID(item->id);
    obj->setInShop(item->in_shop);
    obj->setCanTrade(item->can_trade);
    obj->setMoney(item->money);
    obj->setGrade(item->grade);
    obj->setMax(item->max);
    obj->setImage_ID(item->image_id);
    obj->setrName(item->name);
    obj->setName();
    obj->setrDepict(item->depict);
    obj->setDepict();
    obj->setPosition(item->position);
    obj->setCallback(item->callback);
    obj->setMoved(item->moved);
    obj->setPenetration(item->penetration);
    obj->setCleanness(item->cleanness);
    obj->setBloodPerSec(item->blood_per_sec);
    obj->setMoodPerSec(item->mood_per_sec);
    obj->setFunction(item->function);
    obj->setFunctionaddmood(item->functionaddmood);
    obj->setFunctionadddear(item->functionadddear);
    obj->setPicture_ID(item->picture_id);
    if (item->in_shop == 1) {
        /* Vendor quirk: the equipment lookup on the decorate file */
        obj->setImage(getEquipmentItemFromBinFile(&hdr, item->image_id));
        obj->setPicture(getEquipmentItemFromBinFile(&hdr, item->picture_id));
        obj->set_put_Length();
        obj->set_put_Width();
    }
    decorate_list->push_back(obj);
    return 0;
}

int ResPack::InitEquipment()
{
    int i = 0;
    RessFileHeader hdr;
    EQUIPMENT_TYPE item;

    if (loadRessBinFile(EQUIP_BIN, &hdr)) {
        cout << "equip.bin open ok !" << endl;
    } else {
        cout << "equip.bin open error !" << endl;
        return -1;
    }
    for (i = 0; i < hdr.item_count; i++) {
        getEquipmentItemFromBinFile(&hdr, i, &item);
        listEquipment(&item, hdr);
    }
    unloadRessBinFile(&hdr);
    return 0;
}

int ResPack::listEquipment(EQUIPMENT_TYPE *item, RessFileHeader hdr)
{
    EquipmentObject *obj = new EquipmentObject;

    obj->setClass(item->res_class);
    obj->setID(item->id);
    obj->setInShop(item->in_shop);
    obj->setCanTrade(item->can_trade);
    obj->setMoney(item->money);
    obj->setGrade(item->grade);
    obj->setMax(item->max);
    obj->setImage_ID(item->image_id);
    obj->setrName(item->name);
    obj->setName();
    obj->setrDepict(item->depict);
    obj->setDepict();
    obj->setCharm(item->charm);
    obj->setStrong(item->strong);
    obj->setBrains(item->brains);
    obj->setBloodMax(item->blood_max);
    obj->setDear(item->dear);
    obj->setMoodPerSec(item->mood_per_sec);
    obj->setBloodPerSec(item->blood_per_sec);
    if (item->in_shop == 1)
        obj->setImage(getEquipmentItemFromBinFile(&hdr, item->image_id));
    equipment_list->push_back(obj);
    return 0;
}

int ResPack::listPrimp(PRIMP_TYPE *item, RessFileHeader hdr)
{
    PetPrimp *obj = new PetPrimp;

    obj->setClass(item->res_class);
    obj->setID(item->id);
    obj->setInShop(item->in_shop);
    obj->setCanTrade(item->can_trade);
    obj->setMoney(item->money);
    obj->setGrade(item->grade);
    obj->setMax(item->max);
    obj->setImage_ID(item->image_id);
    obj->setrName(item->name);
    obj->setName();
    obj->setrDepict(item->depict);
    obj->setDepict();
    obj->setPosition(item->position);
    obj->setObverse_ID(item->obverse_id);
    obj->setRear_ID(item->rear_id);
    obj->setLeft_ID(item->left_id);
    obj->setRight_ID(item->right_id);
    if (item->in_shop == 1)
        obj->setImage(getEquipmentItemFromBinFile(&hdr, item->image_id));
    primp_list->push_back(obj);
    return 0;
}

int ResPack::listOther(MISSION_TYPE *item, RessFileHeader hdr)
{
    MissionRes *obj = new MissionRes;

    obj->setClass(item->res_class);
    obj->setID(item->id);
    obj->setInShop(item->in_shop);
    obj->setCanTrade(item->can_trade);
    obj->setMoney(item->money);
    obj->setGrade(item->grade);
    obj->setMax(item->max);
    obj->setImage_ID(item->image_id);
    obj->setrName(item->name);
    obj->setName();
    obj->setrDepict(item->depict);
    obj->setDepict();
    obj->setTriggerID(item->trigger_id);
    if (item->in_shop == 1)
        obj->setImage(getEquipmentItemFromBinFile(&hdr, item->image_id));
    miss_list->push_back(obj);
    return 0;
}

/* The placed picture of a decoration (its Picture_ID). */
QPixmap ResPack::getFurniturePixmap(int id)
{
#ifdef __mips__
    int kind;   /* Vendor quirk: stays uninitialised for an unknown kind */
#else
    int kind = -1;
#endif
    int type = 0;
    std::list<DecorateObject *>::iterator di;
    RessFileHeader hdr;
#ifndef __mips__
    hdr.fd = -1;
    hdr.pic_table = NULL;
#endif

    type = id & 0xff0000;
    switch (type) {
    case 0x000000:
        kind = 1;
        break;
    case 0x010000:
        kind = 1;
        break;
    case 0x020000:
        kind = 1;
        break;
    case 0x030000:
        kind = 1;
        break;
    case 0x040000:
        kind = 1;
        break;
    case 0x050000:
        kind = 1;
        break;
    case 0x060000:
        kind = 1;
        break;
    case 0x070000:
        kind = 3;
        break;
    case 0x080000:
        kind = 2;
        break;
    case 0x090000:
        kind = 2;
        break;
    case 0x0a0000:
        kind = 2;
        break;
    case 0x0b0000:
        kind = 0;
        break;
    case 0x0c0000:
        kind = 0;
        break;
    case 0x0d0000:
        kind = 0;
        break;
    case 0x0e0000:
        kind = 4;
        break;
    case 0x0f0000:
        kind = 1;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
    }

    QPixmap pix;
    if (kind == 1) {
        cout << "=============FurniturePixmap InitDecorate() 装饰=============" << endl;
        loadRessBinFile(DECORATE_BIN, &hdr);
        for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
            if ((*di)->getID() == id) {
                cout << "Picture_ID: " << (*di)->getPicture_ID() << endl;
                pix = getDecorateItemFromBinFile(&hdr, (*di)->getPicture_ID());
                (*di)->setPicture(pix);
                break;
            }
        }
        unloadRessBinFile(&hdr);
    }
    return pix;
}

/* The item's picture, loaded from its .bin file and stored in the item. */
QPixmap ResPack::getResPixmap(int id)
{
#ifdef __mips__
    int kind;   /* Vendor quirk: stays uninitialised for an unknown kind */
#else
    int kind = -1;
#endif
    int type = 0;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;
    RessFileHeader hdr;
#ifndef __mips__
    hdr.fd = -1;
    hdr.pic_table = NULL;
#endif

    type = id & 0xff0000;
    switch (type) {
    case 0x000000:
        kind = 1;
        break;
    case 0x010000:
        kind = 1;
        break;
    case 0x020000:
        kind = 1;
        break;
    case 0x030000:
        kind = 1;
        break;
    case 0x040000:
        kind = 1;
        break;
    case 0x050000:
        kind = 1;
        break;
    case 0x060000:
        kind = 1;
        break;
    case 0x070000:
        kind = 3;
        break;
    case 0x080000:
        kind = 2;
        break;
    case 0x090000:
        kind = 2;
        break;
    case 0x0a0000:
        kind = 2;
        break;
    case 0x0b0000:
        kind = 0;
        break;
    case 0x0c0000:
        kind = 0;
        break;
    case 0x0d0000:
        kind = 0;
        break;
    case 0x0e0000:
        kind = 4;
        break;
    case 0x0f0000:
        kind = 1;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
    }

    QPixmap pix;
    if (kind == 0) {
        cout << "=============ResPixmap InitConsume() 消耗=============" << endl;
        loadRessBinFile(CONSUME_BIN, &hdr);
        for (ci = consume_list->begin(); ci != consume_list->end(); ci++) {
            if ((*ci)->getID() == id) {
                pix = getConsumeItemFromBinFile(&hdr, (*ci)->getImage_ID());
                (*ci)->setImage(pix);
                break;
            }
        }
    } else if (kind == 1) {
        cout << "=============ResPixmap InitDecorate() 装饰=============" << endl;
        loadRessBinFile(DECORATE_BIN, &hdr);
        for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
            if ((*di)->getID() == id) {
                cout << "Image_ID: " << (*di)->getImage_ID() << endl;
                pix = getDecorateItemFromBinFile(&hdr, (*di)->getImage_ID());
                (*di)->setImage(pix);
                break;
            }
        }
    } else if (kind == 2) {
        cout << "=============ResPixmap InitEquipment() 装备=============" << endl;
        loadRessBinFile(EQUIP_BIN, &hdr);
        for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++) {
            if ((*ei)->getID() == id) {
                cout << "Image_ID: " << (*ei)->getImage_ID() << endl;
                pix = getEquipmentItemFromBinFile(&hdr, (*ei)->getImage_ID());
                if (pix.isNull())
                    cout << "Load img error" << endl;
                else
                    (*ei)->setImage(pix);
                break;
            }
        }
    } else if (kind == 3) {
        cout << "=============ResPixmap InitPrimp() 宠物装扮=============" << endl;
        loadRessBinFile(PRIMP_BIN, &hdr);
        for (pi = primp_list->begin(); pi != primp_list->end(); pi++) {
            if ((*pi)->getID() == id) {
                pix = getPrimpItemFromBinFile(&hdr, (*pi)->getImage_ID());
                (*pi)->setImage(pix);
                break;
            }
        }
    } else if (kind == 4) {
        cout << "=============ResPixmap InitOther() 其它(任务)=============" << endl;
        loadRessBinFile(MISSON_BIN, &hdr);
        for (mi = miss_list->begin(); mi != miss_list->end(); mi++) {
            if ((*mi)->getID() == id) {
                pix = getOtherItemFromBinFile(&hdr, (*mi)->getImage_ID());
                (*mi)->setImage(pix);
                break;
            }
        }
    }
    /* Vendor quirk: also reached when no file was loaded */
    unloadRessBinFile(&hdr);
    return pix;
}

/* The item's name; looked up in the catalogue chosen by the kind byte of
 * the ID. */
QString ResPack::getResName(int id)
{
#ifdef __mips__
    int kind;   /* Vendor quirk: stays uninitialised for an unknown kind */
#else
    int kind = -1;
#endif
    int type = 0;
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;

    type = id & 0xff0000;
    switch (type) {
    case 0x000000:
        kind = 1;
        break;
    case 0x010000:
        kind = 1;
        break;
    case 0x020000:
        kind = 1;
        break;
    case 0x030000:
        kind = 1;
        break;
    case 0x040000:
        kind = 1;
        break;
    case 0x050000:
        kind = 1;
        break;
    case 0x060000:
        kind = 1;
        break;
    case 0x070000:
        kind = 3;
        break;
    case 0x080000:
        kind = 2;
        break;
    case 0x090000:
        kind = 2;
        break;
    case 0x0a0000:
        kind = 2;
        break;
    case 0x0b0000:
        kind = 0;
        break;
    case 0x0c0000:
        kind = 0;
        break;
    case 0x0d0000:
        kind = 0;
        break;
    case 0x0e0000:
        kind = 4;
        break;
    case 0x0f0000:
        kind = 1;
        break;
    default:
        cout << "ID范围 0x00000000 ~ 0x000F0000 :" << endl;
    }

    QString name = NULL;
    if (kind == 0) {
        cout << "=============ResPixmap InitConsume() 消耗=============" << endl;
        for (ci = consume_list->begin(); ci != consume_list->end(); ci++) {
            if ((*ci)->getID() == id) {
                name = (*ci)->getName();
                return name;
            }
        }
    } else if (kind == 1) {
        cout << "=============ResPixmap InitDecorate() 装饰=============" << endl;
        for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
            if ((*di)->getID() == id) {
                name = (*di)->getName();
                return name;
            }
        }
    } else if (kind == 2) {
        cout << "=============ResPixmap InitEquipment() 装备=============" << endl;
        for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++) {
            if ((*ei)->getID() == id) {
                name = (*ei)->getName();
                return name;
            }
        }
    } else if (kind == 3) {
        cout << "=============ResPixmap InitPrimp() 宠物装扮=============" << endl;
        for (pi = primp_list->begin(); pi != primp_list->end(); pi++) {
            if ((*pi)->getID() == id) {
                name = (*pi)->getName();
                return name;
            }
        }
    } else if (kind == 4) {
        cout << "=============ResPixmap InitOther() 其它(任务)=============" << endl;
        for (mi = miss_list->begin(); mi != miss_list->end(); mi++) {
            if ((*mi)->getID() == id) {
                name = (*mi)->getName();
                return name;
            }
        }
    }
    return name;
}

/* Not referenced by the vendor: loads the picture of every item that is
 * sold in the shop and has none yet. */
void ResPack::loadShopImages()
{
    std::list<ConsumeObject *>::iterator ci;
    std::list<DecorateObject *>::iterator di;
    std::list<EquipmentObject *>::iterator ei;
    std::list<PetPrimp *>::iterator pi;
    std::list<MissionRes *>::iterator mi;
    RessFileHeader consume_hdr;
    RessFileHeader decorate_hdr;
    RessFileHeader equip_hdr;
    RessFileHeader primp_hdr;
    RessFileHeader other_hdr;

    loadRessBinFile(CONSUME_BIN, &consume_hdr);
    loadRessBinFile(DECORATE_BIN, &decorate_hdr);
    loadRessBinFile(EQUIP_BIN, &equip_hdr);
    loadRessBinFile(PRIMP_BIN, &primp_hdr);
    loadRessBinFile(MISSON_BIN, &other_hdr);

    cout << "=============ResPixmap InitConsume() 消耗=============" << endl;
    QPixmap pix;
    for (ci = consume_list->begin(); ci != consume_list->end(); ci++) {
        if ((*ci)->getInShop() == 1) {
            if ((*ci)->getImage().isNull()) {
                pix = getConsumeItemFromBinFile(&consume_hdr, (*ci)->getImage_ID());
                (*ci)->setImage(pix);
            }
        }
    }
    cout << "=============ResPixmap InitDecorate() 装饰=============" << endl;
    for (di = decorate_list->begin(); di != decorate_list->end(); di++) {
        if ((*di)->getInShop() == 1) {
            if ((*di)->getImage().isNull()) {
                pix = getDecorateItemFromBinFile(&decorate_hdr, (*di)->getImage_ID());
                (*di)->setImage(pix);
            }
        }
    }
    cout << "=============ResPixmap InitEquipment() 装备=============" << endl;
    for (ei = equipment_list->begin(); ei != equipment_list->end(); ei++) {
        if ((*ei)->getInShop() == 1) {
            if ((*ei)->getImage().isNull()) {
                pix = getEquipmentItemFromBinFile(&equip_hdr, (*ei)->getImage_ID());
                (*ei)->setImage(pix);
            }
        }
    }
    cout << "=============ResPixmap InitPrimp() 宠物装扮=============" << endl;
    for (pi = primp_list->begin(); pi != primp_list->end(); pi++) {
        if ((*pi)->getInShop() == 1) {
            if ((*pi)->getImage().isNull()) {
                pix = getPrimpItemFromBinFile(&primp_hdr, (*pi)->getImage_ID());
                (*pi)->setImage(pix);
            }
        }
    }
    cout << "=============ResPixmap InitOther() 其它(任务)=============" << endl;
    for (mi = miss_list->begin(); mi != miss_list->end(); mi++) {
        if ((*mi)->getInShop() == 1) {
            if ((*mi)->getImage().isNull()) {
                pix = getOtherItemFromBinFile(&other_hdr, (*mi)->getImage_ID());
                (*mi)->setImage(pix);
            }
        }
    }
    unloadRessBinFile(&consume_hdr);
    unloadRessBinFile(&decorate_hdr);
    unloadRessBinFile(&equip_hdr);
    unloadRessBinFile(&primp_hdr);
    unloadRessBinFile(&other_hdr);
}

QPixmap ResPack::get_back_cosmetic_pix()
{
    return back_cosmetic_pix;
}

/* Not referenced by the vendor (two identical copies). */
QPixmap ResPack::getDecoratePixmap(int pic_id)
{
    QPixmap pix;
    RessFileHeader hdr;

    loadRessBinFile(DECORATE_BIN, &hdr);
    pix = getDecorateItemFromBinFile(&hdr, pic_id);
    unloadRessBinFile(&hdr);
    return pix;
}

int ResPack::set_back_cosmetic_pixm(QPixmap p)
{
    back_cosmetic_pix = p;
    return 0;
}

PetPrimp *ResPack::get_primp_object(int id)
{
    std::list<PetPrimp *>::iterator it;

    for (it = primp_list->begin(); it != primp_list->end(); it++) {
        if ((*it)->getID() == id)
            return *it;
    }
    return NULL;
}
