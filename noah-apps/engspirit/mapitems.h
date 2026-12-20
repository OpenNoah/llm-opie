/*
 * mapitems.h: the items of a walking-map screen (MapItems and its
 * subclasses), ItemCoordinate and ScreenData (vendor TU 0x46faf0..0x483b6c,
 * mapitems.cpp). Used by QScreenWindows.
 *
 * Field names are guesses unless a method name or an .ini key gives them
 * away (the key is noted); offsets and sizes are the vendor's.
 */
#ifndef MAPITEMS_H
#define MAPITEMS_H

#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <qpoint.h>
#include <qrect.h>
#include <vector>

class IniFile;
class QScreenWindows;

/* item kind (the "ItemType" key of a screen's "Item%d" section);
 * enumerator names are guesses */
enum MAP_ITEMS
{
    MAP_NONE = 0,
    MAP_MONSTER = 1,                /* MapMonster */
    MAP_FUCTIONPOINTS = 2,          /* MapFuctionPoints */
    MAP_CARRYDOOR = 3,              /* MapCarryDoor */
    MAP_RANDOMPOS = 4,              /* MapRANDOMPOS */
    MAP_WALKGIVEPOINTS = 5,         /* MapWALKGIVEPOINTS */
    MAP_TRIGGEREVENT = 6,           /* MapTRIGGEREVENT */
    MAP_DECORATION = 7              /* MapDECORATION */
};

/* size 44 */
class MapItems
{
public:
    MapItems(MAP_ITEMS type);
    virtual ~MapItems();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual void setOccupyPosWhetherWalk();
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual void itemsFuction();
    virtual bool ACellInItem(int row, int col);
    virtual void DrawToScreen(int left, int top, QPixmap *pix);

    int getDivideExactlyValue(int a, int b);
    void setQScreenWindows(QScreenWindows *win);
    bool IsInScreen(int left, int top, int w, int h);
    static void TimerTicked();
    static unsigned int GetTicked();
    void setMapItemInfo(unsigned int res, int id, int col, int row, int w, int h,
                        int enable, int visible, QScreenWindows *win);
    void unusedSetter(int v);       /* name guessed; unexported, empty */

    static int s_ActionTimeout;     /* .bss 0x727c00 animation tick */

    MAP_ITEMS m_type;               /* +0x04 */
    int m_id;                       /* +0x08 "MapItemID" */
    unsigned int m_res;             /* +0x0c "ItemID" */
    int m_col;                      /* +0x10 "PosX" */
    int m_row;                      /* +0x14 "PosY" */
    int m_cellW;                    /* +0x18 [Maps] gridWidth */
    int m_cellH;                    /* +0x1c [Maps] gridHeight */
    int m_enable;                   /* +0x20 "Enable" */
    int m_visible;                  /* +0x24 "Visible" */
    QScreenWindows *m_screen;       /* +0x28 */
};

/* size 68 */
class MapMonster : public MapItems
{
public:
    MapMonster(MAP_ITEMS type);
    virtual ~MapMonster();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual void itemsFuction();
    virtual bool ACellInItem(int row, int col);
    virtual void DrawToScreen(int left, int top, QPixmap *pix);
    void setRandomMonsterInfo(unsigned int res, int id, int col, int row, int w, int h,
                              QScreenWindows *win, int level);
    void getMonsterDataFromIni();

    int m_2c;                       /* +0x2c "RandomPos" */
    int m_level;                    /* +0x30 "RandomLevel" */
    int m_34;                       /* +0x34 "SelecAAR" */
    int m_width;                    /* +0x38 picture width (pixels, grid-rounded) */
    int m_height;                   /* +0x3c */
    QStringList m_list;             /* +0x40 animation pictures "Carton%d" */
};

/* size 68 */
class MapFuctionPoints : public MapItems
{
public:
    MapFuctionPoints(MAP_ITEMS type);
    virtual ~MapFuctionPoints();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual bool ACellInItem(int row, int col);

    int m_func;                     /* +0x2c "functionID" */
    int m_destRow;                  /* +0x30 "WalkToX" */
    int m_destCol;                  /* +0x34 "WalkToY" */
    int m_width;                    /* +0x38 "AreaW" (cells) */
    int m_height;                   /* +0x3c "AreaH" */
    QString m_40;                   /* +0x40 "Area%d" lines: '1' = active cell */
};

/* size 88 */
class MapCarryDoor : public MapItems
{
public:
    MapCarryDoor(MAP_ITEMS type);
    virtual ~MapCarryDoor();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual bool ACellInItem(int row, int col);

    int m_destScreen;               /* +0x2c "MapID" */
    int m_destRow;                  /* +0x30 "DestinationX" */
    int m_destCol;                  /* +0x34 "DestinationY" */
    int m_doorRow;                  /* +0x38 "WalkToX" */
    int m_doorCol;                  /* +0x3c "WalkToY" */
    int m_width;                    /* +0x40 "AreaW" (cells) */
    int m_height;                   /* +0x44 "AreaH" */
    QString m_48;                   /* +0x48 "Area%d" lines */
    int m_4c;                       /* +0x4c never used */
    int m_50;                       /* +0x50 never used */
    QStringList m_list;             /* +0x54 never used */
};

/* size 68 */
class MapRANDOMPOS : public MapItems
{
public:
    MapRANDOMPOS(MAP_ITEMS type);
    virtual ~MapRANDOMPOS();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual void itemsFuction();
    virtual bool ACellInItem(int row, int col);
    void setMapRandomPosPara();

    int m_2c;                       /* +0x2c "RandomPos" */
    QPoint m_pt30;                  /* +0x30 saved pet position */
    QPoint m_pt38;                  /* +0x38 saved destination */
    int m_40;                       /* +0x40 saved item */
};

/* size 64 */
class MapWALKGIVEPOINTS : public MapItems
{
public:
    MapWALKGIVEPOINTS(MAP_ITEMS type);
    virtual ~MapWALKGIVEPOINTS();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual void setOccupyPosWhetherWalk();
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual bool ACellInItem(int row, int col);
    virtual void DrawToScreen(int left, int top, QPixmap *pix);

    int m_destRow;                  /* +0x2c "WalkToX" */
    int m_destCol;                  /* +0x30 "WalkToY" */
    int m_width;                    /* +0x34 picture width (pixels) */
    int m_height;                   /* +0x38 */
    QStringList m_list;             /* +0x3c animation pictures */
};

/* size 100 */
class MapTRIGGEREVENT : public MapItems
{
public:
    MapTRIGGEREVENT(MAP_ITEMS type);
    virtual ~MapTRIGGEREVENT();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual void setOccupyPosWhetherWalk();
    virtual bool pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id);
    virtual void itemsFuction();
    virtual bool ACellInItem(int row, int col);
    virtual void DrawToScreen(int left, int top, QPixmap *pix);
    void setMapTriggerEventPara();

    unsigned int m_2c;              /* +0x2c "EventID" */
    int m_30;                       /* +0x30 "WalkToX" */
    int m_34;                       /* +0x34 "WalkToY" */
    int m_width;                    /* +0x38 picture width (pixels) */
    int m_height;                   /* +0x3c */
    QPixmap m_pix;                  /* +0x40 */
    QPoint m_pt50;                  /* +0x50 saved pet position */
    QPoint m_pt58;                  /* +0x58 saved destination */
    int m_60;                       /* +0x60 saved item */
};

/* size 56 */
class MapDECORATION : public MapItems
{
public:
    MapDECORATION(MAP_ITEMS type);
    virtual ~MapDECORATION();
    virtual void setMapItems(IniFile *ini, QString section);
    virtual void DrawToScreen(int left, int top, QPixmap *pix);

    int m_2c;                       /* +0x2c picture width (pixels) */
    int m_30;                       /* +0x30 picture height */
    QStringList m_list;             /* +0x34 animation pictures */
};

/* size 44 (implicit copy constructor, operator= and destructor) */
class ItemCoordinate
{
public:
    ItemCoordinate(MAP_ITEMS type, int id, QRect rect, int a, int b);

    MAP_ITEMS m_type;               /* +0x00 */
    int m_id;                       /* +0x04 */
    int m_a;                        /* +0x08 the item's m_enable */
    int m_b;                        /* +0x0c the item's m_visible */
    QRect m_rect;                   /* +0x10 */
    std::vector<QRect> m_rects;     /* +0x20 */
};

/* size 108 */
class ScreenData
{
public:
    /* size 76 (implicit copy constructor) */
    struct ScreenMapUnit
    {
        ScreenMapUnit();
        ~ScreenMapUnit();

        int mapID;                  /* +0x00 "MapID" */
        QString name;               /* +0x04 "MapName" */
        QString sound;              /* +0x08 "music" */
        unsigned int unk0c;         /* +0x0c "BackGroundID" */
        int mapWidth;               /* +0x10 "picWidth" */
        int mapHeight;              /* +0x14 "picHeight" */
        int cellWidth;              /* +0x18 "gridWidth" */
        int cellHeight;             /* +0x1c "gridHeight" */
        int cols;                   /* +0x20 "Width" */
        int rows;                   /* +0x24 "Height" */
        int monsterMinLevel;        /* +0x28 "LimitedL" */
        int monsterMaxLevel;        /* +0x2c "LimitedH" */
        int monsterCount;           /* +0x30 "RandomForMap" */
        int monsterCount2;          /* +0x34 "RandomForLevel" */
        int unk38;                  /* +0x38 "RandomEvent" */
        QString map;                /* +0x3c walkable-cell string ("lineSet%d") */
        int monsterKinds;           /* +0x40 "monsterCnt" */
        QStringList monsterList;    /* +0x44 "monsterID%d" */
        int itemCount;              /* +0x48 "ItemCnt" */
    };

    ScreenData(const char *file, QScreenWindows *win);
    ~ScreenData();
    ScreenMapUnit getScreenMapUnit();
    bool setScreenMapUnit();
    void setScreenMapItems(QString section, int type);
    IniFile *getIniFile();          /* name guessed; unexported */
    void calcItemCoordinates();     /* name guessed; unexported */

    ScreenMapUnit m_unit;           /* +0x00 */
    IniFile *m_ini;                 /* +0x4c */
    std::vector<MapItems *> m_items;            /* +0x50 */
    std::vector<ItemCoordinate> m_coords;       /* +0x5c */
    QScreenWindows *m_screen;       /* +0x68 */
};

#endif
