/*
 * ressbinfile.h: the resource .bin files (/mnt/Data/pe/icons/ress/*.bin):
 * header, item records and picture table, and their readers
 * (ressbinfile.cpp, vendor TU 0x4f6310..0x4f7860).
 *
 * The structs are the ones prov_u04.h has (same layout); this header is
 * their owner.
 */
#ifndef RESSBINFILE_H
#define RESSBINFILE_H

#include <qpixmap.h>

/* One picture of the picture table (12 bytes). */
struct _RESS_PIC_ENTRY_
{
    int id;
    int offset;                     /* file offset of the image data */
    int size;
};

/* Header of /mnt/Data/pe/icons/ress/<kind>.bin (40 bytes; read with one
 * read() by loadRessBinFile, which then fills in fd and pic_table). */
struct RessFileHeader
{
    int magic;                      /* +0x00 */
    int version;                    /* +0x04 */
    int fd;                         /* +0x08 open() result */
    int item_count;                 /* +0x0c */
    int pic_count;                  /* +0x10 */
    int reserved1;                  /* +0x14 */
    int pic_table_offset;           /* +0x18 */
    int item_offset;                /* +0x1c */
    int reserved2;                  /* +0x20 */
    _RESS_PIC_ENTRY_ *pic_table;    /* +0x24 malloc'd (0x1800 bytes) */
};

/* The item records: a common part laid out like ResBase's members from
 * +0x24, then the kind's own fields. */
#define RESS_ITEM_COMMON \
    int res_class; \
    int id; \
    int in_shop; \
    int can_trade; \
    int verdict; \
    int num; \
    int width; \
    int height; \
    int money; \
    int grade; \
    int max; \
    int image_id; \
    char name[16]; \
    char depict[64]

/* 156 bytes */
struct EQUIPMENT_TYPE
{
    RESS_ITEM_COMMON;
    int charm;
    int strong;
    int brains;
    int blood_max;
    int dear;
    int mood_per_sec;
    int blood_per_sec;
};

/* 180 bytes */
struct DECORATE_TYPE
{
    RESS_ITEM_COMMON;
    int position;
    int callback;
    int moved;
    int penetration;
    int cleanness;
    int blood_per_sec;
    int mood_per_sec;
    int function;
    int unknown_a0;                 /* not read by ResPack */
    int functionaddmood;
    int functionadddear;
    int picture_id;
    int unknown_b0;
};

/* 140 bytes */
struct CONSUME_TYPE
{
    RESS_ITEM_COMMON;
    int addwhat;
    int efficacy;
    int moods;
};

/* 132 bytes */
struct MISSION_TYPE
{
    RESS_ITEM_COMMON;
    int trigger_id;
};

/* 148 bytes */
struct PRIMP_TYPE
{
    RESS_ITEM_COMMON;
    int position;
    int obverse_id;
    int rear_id;
    int left_id;
    int right_id;
};

bool loadRessBinFile(const char *file, RessFileHeader *hdr);
void unloadRessBinFile(RessFileHeader *hdr);
int getOtherItemFromBinFile(RessFileHeader *hdr, int index, MISSION_TYPE *item);
int getPrimpItemFromBinFile(RessFileHeader *hdr, int index, PRIMP_TYPE *item);
int getEquipmentItemFromBinFile(RessFileHeader *hdr, int index, EQUIPMENT_TYPE *item);
int getDecorateItemFromBinFile(RessFileHeader *hdr, int index, DECORATE_TYPE *item);
int getConsumeItemFromBinFile(RessFileHeader *hdr, int index, CONSUME_TYPE *item);
QPixmap getOtherItemFromBinFile(RessFileHeader *hdr, int pic_id);
QPixmap getPrimpItemFromBinFile(RessFileHeader *hdr, int pic_id);
QPixmap getEquipmentItemFromBinFile(RessFileHeader *hdr, int pic_id);
QPixmap getConsumeItemFromBinFile(RessFileHeader *hdr, int pic_id);
QPixmap getDecorateItemFromBinFile(RessFileHeader *hdr, int pic_id);

#endif
