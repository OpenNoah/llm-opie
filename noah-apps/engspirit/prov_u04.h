/*
 * prov_u04.h: declarations from other units used by respack.cpp /
 * resbase.cpp (unit u04). Sizes and member offsets follow the vendor code;
 * names are provisional where the vendor's are unknown.
 */
#ifndef PROV_U04_H
#define PROV_U04_H

#include <qstring.h>
#include <qpixmap.h>
#include "resbase.h"

/* ---- resource .bin files (vendor 0x4f6310..0x4f7740, unit u11) ---- */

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
    void *pic_table;                /* +0x24 malloc'd, 12 bytes per picture */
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

/* ---- the ResBase TU's other classes (vendor 0x49f6xx.., units u05/u06) ---- */

/* size 0xd0 (208) */
class ConsumeObject : public ResBase
{
public:
    ConsumeObject();
    ~ConsumeObject();
    void setAddwhat(int a);
    int getAddwhat();
    void setEfficacy(int e);
    int getEfficacy();
    void setMoods(int m);
    int getMoods();
private:
    int unknown_bc;                 /* +0xbc */
    int unknown_c0;                 /* +0xc0 */
    int addwhat;                    /* +0xc4 */
    int efficacy;                   /* +0xc8 */
    int moods;                      /* +0xcc */
};

/* size 0x10c (268). ResPack::home_listDecorate reads the members directly,
 * so they are public. */
class DecorateObject : public ResBase
{
public:
    DecorateObject();
    ~DecorateObject();
    void setCoordinate(int x, int y);
    int get_x_Coordinate();
    int get_y_Coordinate();
    void setPosition(int p);
    int getPosition();
    void setCallback(int c);
    int getCallback() const;
    void setMoved(int m);
    int getMoved() const;
    void set_put_Length();
    int get_putLength() const;
    void set_put_Width();
    int get_putWidth() const;
    void setPenetration(int p);
    int getPenetration() const;
    void setCleanness(int c);
    int getCleanness() const;
    void setBloodPerSec(int b);
    int getBloodPerSec() const;
    void setMoodPerSec(int m);
    int getMoodPerSec() const;
    void setFunction(int f);
    int getFunction() const;
    void setFunctionaddmood(int f);
    int getFunctionaddmood() const;
    void setFunctionadddear(int f);
    int getFunctionadddear() const;
    void setPicture_ID(int id);
    int getPicture_ID() const;
    int getRoom();
    QPixmap getPicture() const;
    void setPicture(QPixmap p);
    void setRoom(int r);

    int x_coordinate;               /* +0xbc */
    int y_coordinate;               /* +0xc0 */
    int position;                   /* +0xc4 */
    int callback;                   /* +0xc8 */
    int moved;                      /* +0xcc */
    int put_length;                 /* +0xd0 */
    int put_width;                  /* +0xd4 */
    int penetration;                /* +0xd8 */
    int cleanness;                  /* +0xdc */
    int bloodPerSec;                /* +0xe0 */
    int moodPerSec;                 /* +0xe4 */
    int function;                   /* +0xe8 */
    int functionaddmood;            /* +0xec */
    int functionadddear;            /* +0xf0 */
    int picture_ID;                 /* +0xf4 */
    int room;                       /* +0xf8 */
    QPixmap picture;                /* +0xfc */
};

/* size 0xfc (252) */
class EquipmentObject : public ResBase
{
public:
    EquipmentObject();
    ~EquipmentObject();
    void setCharm(int v);
    int getCharm();
    void setStrong(int v);
    int getStrong();
    void setBrains(int v);
    int getBrains();
    void setBloodMax(int v);
    int getBloodMax();
    void setDear(int v);
    int getDear();
    void setMoodPerSec(int v);
    int getMoodPerSec();
    void setBloodPerSec(int v);
    int getBloodPerSec();
private:
    int unknown_bc;                 /* +0xbc */
    int unknown_c0;                 /* +0xc0 */
    int unknown_c4;                 /* +0xc4 */
    int unknown_c8;                 /* +0xc8 */
    int charm;                      /* +0xcc */
    int strong;                     /* +0xd0 */
    int brains;                     /* +0xd4 */
    int blood_max;                  /* +0xd8 */
    int dear;                       /* +0xdc */
    int mood_per_sec;               /* +0xe0 */
    int blood_per_sec;              /* +0xe4 */
    int unknown_e8;                 /* +0xe8 */
    QPixmap image2;                 /* +0xec */
};

/* ---- IniFile (vendor 0x486f40.., unit u03), size 40 ---- */
class IniFile
{
public:
    IniFile(QString file, bool create);
    ~IniFile();
    int ini_file_read_int(char *section, char *key, int &value);
    int ini_file_read_int(char *section, char *key, unsigned int &value);
    int ini_file_read_string(char *section, char *key, QString &value);
private:
    char pad_[40];
};

#endif
