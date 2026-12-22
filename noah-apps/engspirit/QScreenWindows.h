/*
 * QScreenWindows.h: the walking-map window (the pet walks over a scrolling
 * map screen with monsters, doors, function points ...). Vendor TU
 * src/QScreenWindows.cpp, 0x463cf0..0x46fa0c; moc 0x68bde0..0x68c8b0.
 *
 * Field names are guesses unless a method name gives them away; offsets and
 * the size (328) are the vendor's.
 */
#ifndef QSCREENWINDOWS_H
#define QSCREENWINDOWS_H

#include <iostream>
#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpoint.h>

#include "mapitems.h"

class QTimer;
class myPopMenu;
class myButton;

/* the pet's facing (the row of T_smart_role's walking pictures); names
 * guessed from QScreenWindows::JudgeOrientation */
enum PET_ORIENT
{
    PET_ORIENT_DOWN = 0,
    PET_ORIENT_UP = 1,
    PET_ORIENT_LEFT = 2,
    PET_ORIENT_RIGHT = 3
};

/* the screen cell the next screen puts the pet on (QScreenWindows::s_ROW,
 * s_COL) */
void setGoingToScreenCoordinate(int row, int col);
void getGoingToScreenCoordinate(int &row, int &col);
/* path = "<picture dir><name>.png" */
void getPngPictureWholePath(QString &path, const char *name);

/* The part of the map that the window w shows. */
#ifdef NOAH_HOST_RESIZE     /* at least the screen, up to the whole map */
#define NOAH_MAP_W(w) (w)->width()
#define NOAH_MAP_H(w) (w)->height()
#else
#define NOAH_MAP_W(w) 320
#define NOAH_MAP_H(w) 240
#endif

/* size 328 */
class QScreenWindows : public QWidget
{
    Q_OBJECT
public:
    QScreenWindows(QWidget *parent, const char *name, unsigned int screen);
    ~QScreenWindows();

    void markNoWalkingRegion(int col, int row, int w, int h);
    void petCenterPtGetSCreenLeftTopPt(QPoint pt);
    void coordinateConvertRowAndCol(QPoint pt, int &row, int &col);
    void rowAndColConvertScreenCoordinate(QPoint &pt, int row, int col);
    PET_ORIENT JudgeOrientation(int dx, int dy);
    int judgePtLocateMapItem(int x, int y, MAP_ITEMS &type, int &id);
    void exeMapItemsFuction(MAP_ITEMS type, int id);
    void LoadVisiableItemsMap();
    bool giveNextPosition();
    void PlayFirstInNwf();
    bool IsFirstIn();
    void PaintUI();
    void updateShowCanSeePic();
    void InitPopMenu();
    void LoadPetPic(PET_ORIENT orient, int frame);
    void initLoadPet();
    void restoreCurrentStatus(QPoint pos, QPoint dest, int item);
    void setThisMouseRlsFuction(unsigned int flags, MAP_ITEMS &type, int &id, QPoint pt);
    void stopWalking();
    void saveCurrentStatus(QPoint &pos, QPoint &dest, int &item);
    void creatRandomMonster(int col, int row, unsigned int res, int level);
    void setRandomMonsterPos(int &col, int &row);
    void loadRandomMonster();
    void updateMapItemsData();
    bool FindTrailPath();
    bool LoadScreenMap();
    void delElement();
    void initScreen(unsigned int screen);
    void LoadMap(int screen);
    void LoadAnotherScreen(unsigned int screen);
    void mapItemOperation();

    static int s_COL;               /* .bss 0x727bf4 */
    static int s_ROW;               /* .bss 0x727bf0 */

protected:
    void mousePressEvent(QMouseEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void focusInEvent(QFocusEvent *e);
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif
    bool event(QEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

public slots:
    void movePet();
    void RefreshItemsTimers();
    void FightAnswerSlot(int id, bool win, int item);
    void btn_menu_click();
    void OnPopMenu(void *data);
    void GoHome();

public:
    QPixmap m_mapPix;               /* +0x9c the whole map picture */
    ScreenData *m_screenData;       /* +0xac */
    int m_screenID;                 /* +0xb0 */
    int m_itemID;                   /* +0xb4 item to act on when the walk ends */
    int **m_walkable;               /* +0xb8 [row][col], 1 = walkable */
    QTimer *m_walkTimer;            /* +0xbc */
    QTimer *m_refreshTimer;         /* +0xc0 */
    int m_frame;                    /* +0xc4 walking animation frame 0..3 */
    QPixmap m_petPix;               /* +0xc8 */
    QString m_petPicPath;           /* +0xd8 */
    QPoint m_petPos;                /* +0xdc */
    QPoint m_petLastPos;            /* +0xe4 */
    QPoint m_destPos;               /* +0xec */
    QPoint m_stepPos;               /* +0xf4 next path cell */
    QPoint m_pressPos;              /* +0xfc */
    QPoint m_104;                   /* +0x104 */
    int m_screenLeft;               /* +0x10c */
    int m_screenTop;                /* +0x110 */
    int m_cellW;                    /* +0x114 */
    int m_cellH;                    /* +0x118 */
    int m_rows;                     /* +0x11c */
    int m_cols;                     /* +0x120 */
    bool m_newStep;                 /* +0x124 */
    bool m_stop;                    /* +0x125 */
    bool m_126;                     /* +0x126 */
    int m_xSteps;                   /* +0x128 */
    int m_ySteps;                   /* +0x12c */
    PET_ORIENT m_lastOrient;        /* +0x130 */
    PET_ORIENT m_orient;            /* +0x134 */
    int m_destRow;                  /* +0x138 */
    int m_destCol;                  /* +0x13c */
    MAP_ITEMS m_itemType;           /* +0x140 */
    myPopMenu *m_popMenu;           /* +0x144 */
#ifdef NOAH_HOST_RESIZE
    myButton *m_menuBtn;
    QSize m_shownSize;              /* resizeEvent: the size laid out for */
#endif
};

#endif
