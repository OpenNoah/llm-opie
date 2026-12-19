/*
 * ressave.h: ResSave, the contents of the player's backpack (the items owned,
 * by kind) and their save file /Settings/pe/resData.
 *
 * Vendor TU 0x4ef370..0x4f6310 (ressave.cpp). The TU starts inside unit u10's
 * address range (the empty function at 0x4ef370 and the five get*Save
 * accessors).
 */
#ifndef RESSAVE_H
#define RESSAVE_H

#include <qobject.h>
#include <list>

class ConsumeObject;
class DecorateObject;
class EquipmentObject;
class PetPrimp;
class MissionRes;

/* One item record of /Settings/pe/resData (12 bytes). */
struct _RES_SAVE_TYPE_
{
    int id;
    int verdict;
    int num;
};

/* size 0x68 (104); no Q_OBJECT */
class ResSave : public QObject
{
public:
    ResSave();
    ~ResSave();

    void ress_unused(int n);        /* 0x4ef370, empty, never called; name is ours */
    std::list<ConsumeObject *> *getConsumeSave();
    std::list<DecorateObject *> *getDecorateSave();
    std::list<EquipmentObject *> *getEquipmentSave();
    std::list<PetPrimp *> *getPrimpSave();
    std::list<MissionRes *> *getMissSave();

    int ress_lessen(int id);
    int ress_add(int id, int num, int from_shop);
    int resPack_load(int id, int verdict, int num);
    int ress_Save();
    int ress_load();

private:
    std::list<ConsumeObject *> *consume_save;       /* +0x24 */
    std::list<DecorateObject *> *decorate_save;     /* +0x28 */
    std::list<EquipmentObject *> *equipment_save;   /* +0x2c */
    std::list<PetPrimp *> *primp_save;              /* +0x30 */
    std::list<MissionRes *> *miss_save;             /* +0x34 */
    std::list<ConsumeObject *> *consume_list;       /* +0x38 res_pack's catalogues */
    std::list<DecorateObject *> *decorate_list;     /* +0x3c */
    std::list<EquipmentObject *> *equipment_list;   /* +0x40 */
    std::list<PetPrimp *> *primp_list;              /* +0x44 */
    std::list<MissionRes *> *miss_list;             /* +0x48 */
    int res_sum;                    /* +0x4c item records in the backpack */
    int res_class;                  /* +0x50 0 consume, 1 decorate, 2 equipment,
                                       3 primp, 4 mission */
    int consume_sum;                /* +0x54 records loaded by resPack_load */
    int decorate_sum;               /* +0x58 */
    int equipment_sum;              /* +0x5c */
    int primp_sum;                  /* +0x60 */
    int miss_sum;                   /* +0x64 */
};

extern ResSave *reSave;
extern int PET_ID;

#endif
