/*
 * respack.h: ResPack, the player's resources: the item catalogues read from
 * the resource .bin files, the furniture placed in the home (homeData) and
 * the pet's worn equipment (armsData); and its item classes PetPrimp (pet
 * dress-up) and MissionRes (mission items).
 *
 * Vendor TU 0x489be0..0x49e0a0 (the first part, the trivial accessors up to
 * get_back_cosmetic_id, is in unit u03; the rest, from 0x48a8f4, in u04).
 */
#ifndef RESPACK_H
#define RESPACK_H

#include <qobject.h>
#include <qstring.h>
#include <qpixmap.h>
#include <list>

#include "resbase.h"

class ConsumeObject;
class DecorateObject;
class EquipmentObject;
struct RessFileHeader;
struct EQUIPMENT_TYPE;
struct DECORATE_TYPE;
struct CONSUME_TYPE;
struct MISSION_TYPE;
struct PRIMP_TYPE;

/* One placed piece of furniture in /Settings/pe/homeData (16 bytes). */
struct _DECORATE_TYPE_
{
    int id;
    int x;
    int y;
    int room;
};

/* size 0x130 (304): pet dress-up item, four views. */
class PetPrimp : public ResBase
{
public:
    PetPrimp();
    ~PetPrimp();
    int getPosition();
    void setPosition(int p);
    /* Not referenced by the vendor (so not in its .dynsym); names are ours. */
    void setObverseWidth();
    int getObverseWidth();
    void setObverseHeight();
    int getObverseHeight();
    void setRearWidth();
    int getRearWidth();
    void setRearHeight();
    int getRearHeight();
    void setLeftWidth();
    int getLeftWidth();
    void setLeftHeight();
    int getLeftHeight();
    void setRightWidth();
    int getRightWidth();
    void setRightHeight();
    int getRightHeight();
    void setObverse_ID(int id);
    int getObverse_ID();
    void setRear_ID(int id);
    int getRear_ID();
    void setLeft_ID(int id);
    int getLeft_ID();
    void setRight_ID(int id);
    int getRight_ID();
    QPixmap getRightPixmap();
    QPixmap getLeftPixmap();
    QPixmap getRearPixmap();
    QPixmap getObversePixmap();
    void loadRightPixmap(QString file);
    void loadLeftPixmap(QString file);
    void loadRearPixmap(QString file);
    void loadObversePixmap(QString file);

private:
    int position;                   /* +0xbc 1 or 2 */
    int obverse_width;              /* +0xc0 */
    int obverse_height;             /* +0xc4 */
    int rear_width;                 /* +0xc8 */
    int rear_height;                /* +0xcc */
    int left_width;                 /* +0xd0 */
    int left_height;                /* +0xd4 */
    int right_width;                /* +0xd8 */
    int right_height;               /* +0xdc */
    int obverse_id;                 /* +0xe0 */
    int rear_id;                    /* +0xe4 */
    int left_id;                    /* +0xe8 */
    int right_id;                   /* +0xec */
    QPixmap obverse_pix;            /* +0xf0 */
    QPixmap rear_pix;               /* +0x100 */
    QPixmap left_pix;               /* +0x110 */
    QPixmap right_pix;              /* +0x120 */
};

/* size 0xc0 (192): mission item. */
class MissionRes : public ResBase
{
public:
    MissionRes();
    ~MissionRes();
    void setTriggerID(int id);
    int getTriggerID();
private:
    int trigger_id;                 /* +0xbc */
};

/* size 0xa4 (164) */
class ResPack : public QObject
{
public:
    ResPack();
    ~ResPack();

    std::list<ConsumeObject *> *getConsumeList();
    std::list<DecorateObject *> *getDecorateList();
    std::list<DecorateObject *> *get_DecorateList();
    std::list<EquipmentObject *> *getEquipmentList();
    std::list<PetPrimp *> *getPrimpList();
    std::list<MissionRes *> *getMissList();
    /* 0x48a760: empty, never referenced; class and name unknown */
    void unknown_48a760();

    void set_weapon_id(int id);
    void set_protect_tool_id(int id);
    void set_magic_tool_id(int id);
    void set_head_cosmetic_id(int id);
    void set_back_cosmetic_id(int id);
    int get_weapon_id();
    int get_protect_tool_id();
    int get_magic_tool_id();
    int get_head_cosmetic_id();
    int get_back_cosmetic_id();

    PetPrimp *get_primp_object(int id);
    EquipmentObject *get_equipment_object(int id);
    int set_back_cosmetic_pixm(QPixmap p);
    int set_head_cosmetic_pixm(QPixmap p);
    int set_magic_tool_pixm(QPixmap p);
    int set_protect_tool_pixm(QPixmap p);
    int set_weapon_pixm(QPixmap p);
    /* Not referenced by the vendor; names are ours. */
    QPixmap getDecoratePixmap(int pic_id);
    QPixmap getDecoratePixmap2(int pic_id);
    QPixmap get_back_cosmetic_pix();
    QPixmap get_head_cosmetic_pix();
    QPixmap get_magic_tool_pix();
    QPixmap get_protect_tool_pix();
    QPixmap get_weapon_pix();
    void loadShopImages();          /* not referenced by the vendor */
    QString getResName(int id);
    QPixmap getResPixmap(int id);
    int set_back_cosmetic_pix(int id);
    int set_head_cosmetic_pix(int id);
    int set_magic_tool_pix(int id);
    int set_protect_tool_pix(int id);
    int set_weapon_pix(int id);
    QPixmap getFurniturePixmap(int id);
    int get_add_decorate(DecorateObject *obj);
    int listEquipment(EQUIPMENT_TYPE *item, RessFileHeader hdr);
    int InitEquipment();
    int listDecorate(DECORATE_TYPE *item, RessFileHeader hdr);
    int InitDecorate();
    int listConsume(CONSUME_TYPE *item, RessFileHeader hdr);
    int InitConsume();
    int get_delete_decorate(DecorateObject *obj);
    void InitHome();
    int close_arms();
    int open_arms();
    int close_home();
    int home_listDecorate(_DECORATE_TYPE_ *rec);
    int open_home();
    int listOther(MISSION_TYPE *item, RessFileHeader hdr);
    int InitOther();
    int listPrimp(PRIMP_TYPE *item, RessFileHeader hdr);
    int InitPrimp();

private:
    /* +0x24..+0x37: written to / read from armsData as one block */
    int weapon_id;                  /* +0x24 */
    int protect_tool_id;            /* +0x28 */
    int magic_tool_id;              /* +0x2c */
    int head_cosmetic_id;           /* +0x30 */
    int back_cosmetic_id;           /* +0x34 */
    int home_count;                 /* +0x38 furniture pieces in the home */
    QPixmap weapon_pix;             /* +0x3c */
    QPixmap protect_tool_pix;       /* +0x4c */
    QPixmap magic_tool_pix;         /* +0x5c */
    QPixmap head_cosmetic_pix;      /* +0x6c */
    QPixmap back_cosmetic_pix;      /* +0x7c */
    std::list<ConsumeObject *> *consume_list;       /* +0x8c catalogue */
    std::list<DecorateObject *> *decorate_list;     /* +0x90 catalogue */
    std::list<DecorateObject *> *home_list;         /* +0x94 placed furniture */
    std::list<EquipmentObject *> *equipment_list;   /* +0x98 catalogue */
    std::list<PetPrimp *> *primp_list;              /* +0x9c catalogue */
    std::list<MissionRes *> *miss_list;             /* +0xa0 catalogue */
};

extern ResPack *res_pack;           /* newcreate.cpp */

#endif
