/*
 * prov_u03.h: declarations from other units needed by unit u03
 * (travelmaze.cpp, petprimp.cpp). Same conventions as provisional.h.
 */
#ifndef PROV_U03_H
#define PROV_U03_H

#include <qobject.h>
#include <qpixmap.h>
#include <list>
#include <vector>

/* ---- the maze TU (starts in u02 at GetFrontElem 0x483bc0) ---- */

/* A maze position (8 bytes). */
struct MazePos0
{
    int x;
    int y;
};

/* One maze cell (16 bytes); the maze is maze0[60][80], indexed [x][y]. */
struct maze0
{
    int pass;                       /* +0x0 1 = walkable */
    int prev_x;                     /* +0x4 where the search came from */
    int prev_y;                     /* +0x8 */
    bool visited;                   /* +0xc */
};

/* A queue node (12 bytes, malloc'ed); the struct's name is unknown. */
struct QueueNode
{
    MazePos0 pos;                   /* +0x0 */
    QueueNode *next;                /* +0x8 */
};

/* The breadth-first search queue (8 bytes, malloc'ed). */
struct queue
{
    QueueNode *front;               /* +0x0 */
    QueueNode *rear;                /* +0x4 */
};

MazePos0 GetFrontElem(queue *q);
bool QueueEmpty(queue *q);

/* The path found by the last TravelMaze, start first, in 0-based
 * coordinates (vendor .bss 0x727c10, defined in the maze TU). */
extern std::vector<MazePos0> valibTrailPtList;

/* ---- the ResPack TU (u04) ---- */

class ConsumeObject;
class DecorateObject;
class EquipmentObject;
class PetPrimp;
class MissionRes;

/* size 304: a ResBase (QObject, size 188) with four facing pixmaps */
class PetPrimp : public QObject
{
public:
    int getPosition();
    void setObverse_Width();        /* unreferenced: names guessed */
    int getObverse_Width();
    void setObverse_Height();
    int getObverse_Height();
    void setRear_Width();
    int getRear_Width();
    void setRear_Height();
    int getRear_Height();
    void setLeft_Width();
    int getLeft_Width();
    void setLeft_Height();
    int getLeft_Height();
    void setRight_Width();
    int getRight_Width();
    void setRight_Height();
    int getRight_Height();
    void setObverse_ID(int id);
    int getObverse_ID();            /* unreferenced */
    void setRear_ID(int id);
    int getRear_ID();               /* unreferenced */
    void setLeft_ID(int id);
    int getLeft_ID();               /* unreferenced */
    void setRight_ID(int id);
    int getRight_ID();              /* unreferenced */
protected:
    char resbase_pad_[188 - sizeof(QObject)];
    int position;                   /* +0xbc */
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
    QPixmap obverse;                /* +0xf0 */
    QPixmap rear;                   /* +0x100 */
    QPixmap left;                   /* +0x110 */
    QPixmap right;                  /* +0x120 */
};

/* size 192: a ResBase (QObject, size 188) with a trigger id */
class MissionRes : public QObject
{
public:
    void setTriggerID(int id);
    int getTriggerID();             /* unreferenced */
protected:
    char resbase_pad_[188 - sizeof(QObject)];
    int trigger_id;                 /* +0xbc */
};

/* size 164 */
class ResPack : public QObject
{
public:
    std::list<ConsumeObject *> *getConsumeList();
    std::list<DecorateObject *> *getDecorateList();
    std::list<DecorateObject *> *get_DecorateList();
    std::list<EquipmentObject *> *getEquipmentList();
    std::list<PetPrimp *> *getPrimpList();
    std::list<MissionRes *> *getMissList();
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
    void unknown_48a760();          /* unreferenced, empty; name and class unknown */
protected:
    int weapon_id;                  /* +0x24 */
    int protect_tool_id;            /* +0x28 */
    int magic_tool_id;              /* +0x2c */
    int head_cosmetic_id;           /* +0x30 */
    int back_cosmetic_id;           /* +0x34 */
    char pad_38_[0x8c - 0x38];
    std::list<ConsumeObject *> *consume_list;       /* +0x8c */
    std::list<DecorateObject *> *decorate_list;     /* +0x90 */
    std::list<DecorateObject *> *decorate_list2;    /* +0x94 */
    std::list<EquipmentObject *> *equipment_list;   /* +0x98 */
    std::list<PetPrimp *> *primp_list;              /* +0x9c */
    std::list<MissionRes *> *miss_list;             /* +0xa0 */
};

#endif
