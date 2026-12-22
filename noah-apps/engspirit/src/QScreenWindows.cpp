/*
 * QScreenWindows.cpp: the walking-map window (vendor TU 0x463cf0..
 * 0x46fa0c). The vendor's file was src/QScreenWindows.cpp (its debug
 * printf prints __FILE__ and __LINE__, so the file lives in src/ and the
 * two DEBUG_HERE() lines in mapItemOperation must stay on lines 826/828).
 *
 * The pet walks cell by cell (m_cellW x m_cellH) along the path found by
 * TravelMazeEx (maze.cpp) towards the cell the user tapped; the view (320 x
 * 240) scrolls over the map picture to keep the pet centred. Tapping a map
 * item walks there and then runs its action (mapItemOperation).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <qtimer.h>
#include <qpainter.h>
#include <qcstring.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */

#include "../QScreenWindows.h"
#include "../maze.h"
#include "../inifile.h"
#include "../qpetsoundplayer.h"
#include "../qmydatabase.h"
#include "../mybutton.h"
#include "../mypopmenu.h"
#include "../petrole.h"
#include "../sysset.h"
#include "../hospital.h"
#include "../startwin.h"
#include "../qpetnwfplayer.h"
#include "../qpettasklist.h"
#include "../librarywnd.h"
#include "../npcdialog.h"
#include "../room.h"
#include "../backpack.h"
#include "../exefuncpoint.h"
#include "../shop.h"
#include "../wqwindows.h"

#define DEBUG_HERE() printf(">>>>^@^<<<<[%s:%d]\n", __FILE__, __LINE__)

/* .bss: s_ROW 0x727bf0, s_COL 0x727bf4, then the iostream __ioinit 0x727bf8 */
int QScreenWindows::s_ROW;
int QScreenWindows::s_COL;

void QScreenWindows::LoadVisiableItemsMap()
{
    for (std::vector<MapItems *>::iterator it = m_screenData->m_items.begin();
         it != m_screenData->m_items.end(); ++it)
        (*it)->setOccupyPosWhetherWalk();
}

void QScreenWindows::setThisMouseRlsFuction(unsigned int flags, MAP_ITEMS &type, int &id, QPoint pt)
{
    std::vector<MapItems *>::iterator it;
    int col = 0;
    int row = 0;

    for (it = m_screenData->m_items.begin(); it != m_screenData->m_items.end(); ++it) {
        if ((type == (*it)->m_type && id == (*it)->m_id) == true) {
            if (type == MAP_MONSTER) {
                m_itemID = (*it)->m_id;
                col = pt.x() / m_cellW;
                row = pt.y() / m_cellH;
                rowAndColConvertScreenCoordinate(m_destPos, row, col);
            } else if (type == MAP_CARRYDOOR) {
                m_itemID = ((MapCarryDoor *)*it)->m_destScreen;
                m_destRow = ((MapCarryDoor *)*it)->m_doorRow;
                m_destCol = ((MapCarryDoor *)*it)->m_doorCol;
                rowAndColConvertScreenCoordinate(m_destPos, m_destCol, m_destRow);
                setGoingToScreenCoordinate(((MapCarryDoor *)*it)->m_destCol,
                                           ((MapCarryDoor *)*it)->m_destRow);
            } else if (type == MAP_FUCTIONPOINTS) {
                m_itemID = ((MapFuctionPoints *)*it)->m_func;
                m_destRow = ((MapFuctionPoints *)*it)->m_destRow;
                m_destCol = ((MapFuctionPoints *)*it)->m_destCol;
                rowAndColConvertScreenCoordinate(m_destPos, m_destCol, m_destRow);
            } else if (type == MAP_RANDOMPOS) {
                m_destRow = (*it)->m_col;
                m_destCol = (*it)->m_row;
                rowAndColConvertScreenCoordinate(m_destPos, m_destCol, m_destRow);
            } else if (type == MAP_WALKGIVEPOINTS) {
                m_itemID = (*it)->m_res;
                m_destRow = ((MapWALKGIVEPOINTS *)*it)->m_destRow;
                m_destCol = ((MapWALKGIVEPOINTS *)*it)->m_destCol;
                rowAndColConvertScreenCoordinate(m_destPos, m_destCol, m_destRow);
                int x = (*it)->m_col * (*it)->m_cellW + ((MapWALKGIVEPOINTS *)*it)->m_width / 2;
                int y = (*it)->m_row * (*it)->m_cellH + ((MapWALKGIVEPOINTS *)*it)->m_height / 2;
                m_orient = JudgeOrientation(x - m_destPos.x(), y - m_destPos.y());
            } else if (type == MAP_TRIGGEREVENT) {
                col = pt.x() / m_cellW;
                row = pt.y() / m_cellH;
                rowAndColConvertScreenCoordinate(m_destPos, row, col);
            }
        }
    }
    qWarning("m_nNextMapID=%d\n", m_itemID);
}

void setGoingToScreenCoordinate(int row, int col)
{
    QScreenWindows::s_ROW = row;
    QScreenWindows::s_COL = col;
}

void QScreenWindows::initScreen(unsigned int screen)
{
    QString num;
    QString file;

    num.sprintf("%d", screen);
    file = "/mnt/Data/pe/ini/" + num + ".ini";
    m_screenData = new ScreenData(file.ascii(), this);
    QPetSoundPlayer::RepeatPlaySound(m_screenData->m_unit.sound.ascii(), -1, true);
    m_pressPos = QPoint(0, 0);
    m_104 = QPoint(0, 0);
    m_screenLeft = 0;
    m_screenTop = 0;
    m_newStep = false;
    m_stop = false;
    m_126 = false;
    m_xSteps = 0;
    m_ySteps = 0;
    m_lastOrient = PET_ORIENT_DOWN;
    m_orient = PET_ORIENT_DOWN;
    m_cellW = m_screenData->getScreenMapUnit().cellWidth;
    m_cellH = m_screenData->getScreenMapUnit().cellHeight;
    m_walkable = NULL;
    m_destRow = -1;
    m_destCol = -1;
    m_itemType = MAP_NONE;
    LoadScreenMap();
}

void getGoingToScreenCoordinate(int &row, int &col)
{
    row = QScreenWindows::s_ROW;
    col = QScreenWindows::s_COL;
}

void QScreenWindows::markNoWalkingRegion(int col, int row, int w, int h)
{
    int cols = (m_cellW / 2 + w) / m_cellW;
    int rows = (m_cellH / 2 + h) / m_cellH;
    int i;
    int j;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            *(*(m_walkable + row + i) + j + col) = 0;
}

void QScreenWindows::movePet()
{
    bool xDone = false;
    bool yDone = false;

    if (m_newStep) {
        m_xSteps = abs(m_stepPos.x() - m_petPos.x()) / 5;
        m_ySteps = abs(m_stepPos.y() - m_petPos.y()) / 5;
        m_newStep = false;
    }
    if (m_xSteps > 0) {
        if (m_stepPos.x() > m_petPos.x())
            m_petPos.setX(m_petPos.x() + 5);
        else
            m_petPos.setX(m_petPos.x() - 5);
        m_xSteps--;
    } else {
        xDone = true;
    }
    if (xDone && m_ySteps > 0) {
        if (m_stepPos.y() > m_petPos.y())
            m_petPos.setY(m_petPos.y() + 5);
        else
            m_petPos.setY(m_petPos.y() - 5);
        m_ySteps--;
    } else {
        yDone = true;
    }
    petCenterPtGetSCreenLeftTopPt(m_petPos);
    m_orient = JudgeOrientation(m_petPos.x() - m_petLastPos.x(),
                                m_petPos.y() - m_petLastPos.y());
    m_lastOrient = m_orient;
    m_frame++;
    m_frame = m_frame % 4;
    LoadPetPic(m_orient, m_frame);
    m_petLastPos = m_petPos;
    if (xDone && yDone) {
        int flags = 0;
        int id = -1;
        MAP_ITEMS type = MAP_NONE;
        flags = judgePtLocateMapItem(m_petPos.x(), m_petPos.y(), type, id);
        if (flags == 0x40 || flags == 0x400 || flags == 0x1) {
            if (flags == 0x1)
                m_itemID = id;
            exeMapItemsFuction(type, id);
        }
        giveNextPosition();
    }
    if (m_stop) {
        if (m_walkTimer->isActive())
            m_walkTimer->stop();
        m_stop = false;
        LoadPetPic(m_lastOrient, 0);
        if (m_itemType == MAP_WALKGIVEPOINTS)
            LoadPetPic(m_orient, 0);
        if (m_itemID >= 0) {
            mapItemOperation();
            return;
        }
    }
    PaintUI();
}

void QScreenWindows::mousePressEvent(QMouseEvent *e)
{
    m_pressPos = e->pos();
    if (m_popMenu->isVisible())
        m_popMenu->hide();
}

/*
 * Line padding: the vendor build has DEBUG_HERE() in mapItemOperation
 * on lines 826 and 828 (__LINE__ is part of the compiled code).
 */

















































































































































































































































































































































































































































































































































































void QScreenWindows::mapItemOperation()
{
    if (m_itemType == MAP_CARRYDOOR) {
        LoadAnotherScreen(m_itemID);
        return;
    }
    if (m_itemType == MAP_FUCTIONPOINTS) {
        switch (m_itemID) {
        case 1:
            GoHome();
            return;
        case 2:
            exe_MainShop();
            break;
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9: {
            ExeFuncPoint *exe = get_exehandle();
            exe->exe(m_itemID);
            break;
        }
        case 6:
            exe_EnterHornorRoom();
            break;
        case 10: {
            T_hospital *hospital = new T_hospital();
            hospital->show();
            break;
        }
        case 11: {
            /* Vendor quirk: the library window is created but not shown
             * here (and the pointer is dropped). */
            DEBUG_HERE();
            LibraryWnd *lib = new LibraryWnd(0, 0);
            DEBUG_HERE();
            break;
        }
        }
        LoadPetPic(m_orient, 0);
    }
    if (m_itemType == MAP_WALKGIVEPOINTS) {
        NpcDialog *dlg = new NpcDialog(m_itemID, 0, 0);
        dlg->show();
    }
    m_itemID = -1;
}

void QScreenWindows::petCenterPtGetSCreenLeftTopPt(QPoint pt)
{
    QPoint p = pt - QPoint(NOAH_MAP_W(this) / 2, NOAH_MAP_H(this) / 2);

    if (p.x() < 0)
        m_screenLeft = 0;
    else
        m_screenLeft = p.x();
    if (p.y() < 0)
        m_screenTop = 0;
    else
        m_screenTop = p.y();
    if (m_screenLeft + NOAH_MAP_W(this) > m_mapPix.width())
        m_screenLeft = m_screenLeft + (m_mapPix.width() - m_screenLeft) - NOAH_MAP_W(this);
    if (m_screenTop + NOAH_MAP_H(this) > m_mapPix.height())
        m_screenTop = m_screenTop + (m_mapPix.height() - m_screenTop) - NOAH_MAP_H(this);
}

#ifdef NOAH_HOST_RESIZE
/* Shows another part of the map, around the pet; the menu stays in the
 * bottom right corner. */
void QScreenWindows::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    if (size() == m_shownSize)      /* the first show */
        return;
    m_shownSize = size();
    petCenterPtGetSCreenLeftTopPt(m_petPos);
    if (m_menuBtn != NULL) {
        m_menuBtn->move(250 + width() - 320, 205 + height() - 240);
        m_popMenu->move(70 + width() - 320, 210 + height() - 240);
    }
}
#endif

void QScreenWindows::coordinateConvertRowAndCol(QPoint pt, int &row, int &col)
{
    col = pt.x() / m_cellW;
    row = pt.y() / m_cellH;
}

void QScreenWindows::delElement()
{
    for (int i = 0; i < m_rows; i++)
        delete[] m_walkable[i];
    delete[] m_walkable;
    m_walkable = NULL;
    delete m_screenData;
    m_screenData = NULL;
}

QScreenWindows::QScreenWindows(QWidget *parent, const char *name, unsigned int screen)
    : QWidget(parent, name, 0)
{
    srand(time(0));
    setGeometry(0, 0, 320, 240);
    setBackgroundMode(NoBackground);
#ifdef NOAH_HOST_RESIZE
    m_menuBtn = NULL;
    m_shownSize = size();
#endif
    m_walkTimer = new QTimer(this, "pet moveTimer");
    connect(m_walkTimer, SIGNAL(timeout()), this, SLOT(movePet()));
    m_refreshTimer = new QTimer(this, "show Items pic Timer");
    connect(m_refreshTimer, SIGNAL(timeout()), this, SLOT(RefreshItemsTimers()));
    m_refreshTimer->start(300);
    LoadMap(screen);
    InitPopMenu();
}

void QScreenWindows::rowAndColConvertScreenCoordinate(QPoint &pt, int row, int col)
{
    pt = QPoint(m_cellW * col, m_cellH * row);
}

void QScreenWindows::LoadAnotherScreen(unsigned int screen)
{
    delElement();
    if (m_walkTimer->isActive())
        m_walkTimer->stop();
    if (m_refreshTimer->isActive())
        m_refreshTimer->stop();
    LoadMap(screen);
}

bool QScreenWindows::LoadScreenMap()
{
    if (m_cellW == 0 || m_cellH == 0)
        return false;
    int rows;
    int cols;
    int i;
    int j;
    m_rows = rows = m_screenData->getScreenMapUnit().mapHeight
                    / m_screenData->getScreenMapUnit().cellHeight;
    m_cols = cols = m_screenData->getScreenMapUnit().mapWidth
                    / m_screenData->getScreenMapUnit().cellWidth;
    m_walkable = new int *[rows];
    for (i = 0; i < rows; i++)
        m_walkable[i] = new int[cols];
    QChar c;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            c = m_screenData->getScreenMapUnit().map.at(i * cols + j);
            m_walkable[i][j] = ((char)c - '.') % 2;
        }
    }
    return true;
}

bool QScreenWindows::FindTrailPath()
{
    int destCol = m_destPos.x() / m_cellW;
    int destRow = m_destPos.y() / m_cellH;
    int col = m_petPos.x() / m_cellW;
    int row = m_petPos.y() / m_cellH;

    init_Maze(m_walkable, m_rows, m_cols);
    valibTrailPtList.clear();
    if (!TravelMazeEx(row, col, destRow, destCol))
        return false;
    if (valibTrailPtList.empty())
        return false;
    if (valibTrailPtList[0].x == row || valibTrailPtList[0].y == col) {
        valibTrailPtList.erase(valibTrailPtList.begin());
        return true;
    }
    return false;
}

void QScreenWindows::paintEvent(QPaintEvent *e)
{
    PaintUI();
}

void QScreenWindows::mouseReleaseEvent(QMouseEvent *e)
{
    if (IsFirstIn()) {
        PlayFirstInNwf();
        return;
    }
    m_itemID = -1;
    QPoint pt = e->pos();
    if ((abs(pt.x() - m_pressPos.x()) > m_cellW
         || abs(pt.y() - m_pressPos.y()) > m_cellH) == true)
        return;
    pt += QPoint(m_screenLeft, m_screenTop);
    unsigned int flags = 0;
    int id = -1;
    flags = judgePtLocateMapItem(pt.x(), pt.y(), m_itemType, id);
    if (flags != 0) {
        setThisMouseRlsFuction(flags, m_itemType, id, pt);
    } else {
        int col = pt.x() / m_cellW;
        pt.setX(m_cellW * col);
        int row = pt.y() / m_cellH;
        pt.setY(m_cellH * row);
        if (m_walkable[row][col] == 0)
            return;
        m_destPos = pt;
        m_petPos.setX((m_petPos.x() + m_cellW / 2) / m_cellW * m_cellW);
        m_petPos.setY((m_petPos.y() + m_cellH / 2) / m_cellH * m_cellH);
    }
    LoadPetPic(JudgeOrientation(m_destPos.x() - m_petPos.x(), m_destPos.y() - m_petPos.y()), 0);
    if (m_destPos != m_petPos) {
        if (FindTrailPath()) {
            rowAndColConvertScreenCoordinate(m_stepPos, valibTrailPtList[0].x,
                                             valibTrailPtList[0].y);
            m_newStep = true;
            valibTrailPtList.erase(valibTrailPtList.begin());
        }
        if (!m_walkTimer->isActive())
            m_walkTimer->start(50);
    } else {
        if (m_itemID >= 0)
            mapItemOperation();
    }
}

bool QScreenWindows::giveNextPosition()
{
    if (valibTrailPtList.empty()) {
        m_stop = true;
        return false;
    }
    int row = 0;
    int col = 0;
    coordinateConvertRowAndCol(m_petPos, row, col);
    int x = valibTrailPtList[0].x;
    int y = valibTrailPtList[0].y;
    if (row == x || col == y) {
        m_newStep = true;
        rowAndColConvertScreenCoordinate(m_stepPos, valibTrailPtList[0].x,
                                         valibTrailPtList[0].y);
        valibTrailPtList.erase(valibTrailPtList.begin());
        return true;
    }
    return false;
}

void QScreenWindows::exeMapItemsFuction(MAP_ITEMS type, int id)
{
    for (std::vector<MapItems *>::iterator it = m_screenData->m_items.begin();
         it != m_screenData->m_items.end(); ++it) {
        if ((*it)->m_type == type && (*it)->m_id == id) {
            (*it)->itemsFuction();
            m_itemID = -1;
            return;
        }
    }
}

PET_ORIENT QScreenWindows::JudgeOrientation(int dx, int dy)
{
    PET_ORIENT orient;

    if (abs(dx) > abs(dy)) {
        if (dx >= 0)
            orient = PET_ORIENT_RIGHT;
        else
            orient = PET_ORIENT_LEFT;
    } else if (abs(dx) < abs(dy)) {
        if (dy >= 0)
            orient = PET_ORIENT_DOWN;
        else
            orient = PET_ORIENT_UP;
    } else {
        orient = m_lastOrient;
    }
    return orient;
}

void QScreenWindows::initLoadPet()
{
    m_frame = 0;
    LoadPetPic(m_orient, 0);
    if (!m_petPix.load(QString(m_petPicPath.ascii())))
        return;
    int row;
    int col;
    getGoingToScreenCoordinate(row, col);
    rowAndColConvertScreenCoordinate(m_petPos, row, col);
    m_petLastPos = m_petPos;
    QPoint center = m_petPos - QPoint(0, m_petPix.height() / 2);
    petCenterPtGetSCreenLeftTopPt(center);
}

void QScreenWindows::keyReleaseEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Menu)
        btn_menu_click();
}

void QScreenWindows::btn_menu_click()
{
    if (m_popMenu->isVisible())
        m_popMenu->hide();
    else
        m_popMenu->show();
}

void QScreenWindows::setRandomMonsterPos(int &col, int &row)
{
    bool done = false;

    while (!done) {
        int c = rand() % m_screenData->m_unit.cols;
        int r = rand() % m_screenData->m_unit.rows;
        if (m_walkable[r][c] == 0)
            continue;
        bool used = false;
        std::vector<MapItems *>::iterator it;
        for (it = m_screenData->m_items.begin(); it != m_screenData->m_items.end(); ++it) {
            if ((*it)->ACellInItem(r, c)) {
                used = true;
                break;
            }
        }
        if (!used) {
            col = c;
            row = r;
            done = true;
        }
    }
}

void QScreenWindows::focusOutEvent(QFocusEvent *e)
{
}

void QScreenWindows::updateMapItemsData()
{
    std::vector<MapItems *>::iterator it;
    IniFile ini(QString("/Settings/np1000/pe/petrundata.ini"), false);
    unsigned int count = 0;
    unsigned int mapID = 0;
    unsigned int itemID = 0;
    unsigned int enable = 0;
    unsigned int visible = 0;
    QString section;

    ini.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        section.sprintf("%s%d", "Item", i);
        ini.ini_file_read_int((char *)section.ascii(), "MapID", mapID);
        if (m_screenData->m_unit.mapID == mapID) {
            ini.ini_file_read_int((char *)section.ascii(), "MapItemID", itemID);
            for (it = m_screenData->m_items.begin(); it != m_screenData->m_items.end(); ++it) {
                if ((*it)->m_id == itemID) {
                    ini.ini_file_read_int((char *)section.ascii(), "Enable", enable);
                    (*it)->m_enable = enable;
                    ini.ini_file_read_int((char *)section.ascii(), "Visible", visible);
                    (*it)->m_visible = visible;
                }
            }
        }
    }
}

QScreenWindows::~QScreenWindows()
{
    delElement();
    delete m_walkTimer;
    delete m_refreshTimer;
    QPetSoundPlayer::StopPlay();
}

void getPngPictureWholePath(QString &path, const char *name)
{
    path.sprintf("%s/%s.png", "/mnt/Data/pe/icons/", name);
}

void QScreenWindows::saveCurrentStatus(QPoint &pos, QPoint &dest, int &item)
{
    pos = m_petPos;
    dest = m_destPos;
    item = m_itemID;
    stopWalking();
}

void QScreenWindows::loadRandomMonster()
{
    int count = m_screenData->m_unit.monsterCount;
    int count2 = m_screenData->m_unit.monsterCount2;
    int minLevel = m_screenData->m_unit.monsterMinLevel;
    int maxLevel = m_screenData->m_unit.monsterMaxLevel;
    int kinds = m_screenData->m_unit.monsterKinds;
    const QStringList &list = m_screenData->m_unit.monsterList;

    if (kinds <= 0 || maxLevel < 0 || minLevel < 0 || maxLevel < minLevel)
        return;
    srand(time(0));
    for (; count > 0; count--) {
        int idx = rand() % kinds;
        QString res = list[idx];
        int col = 0;
        int row = 0;
        setRandomMonsterPos(col, row);
        int level = rand() % (maxLevel - minLevel + 1) + minLevel;
        if (level < pet->grade)
            level = pet->grade;
        creatRandomMonster(col, row, res.toUInt(), level);
    }
    for (; count2 > 0; count2--) {
        int idx = rand() % kinds;
        QString res = list[idx];
        int col = 0;
        int row = 0;
        setRandomMonsterPos(col, row);
        int level = pet->grade;
        creatRandomMonster(col, row, res.toUInt(), level);
    }
}

void QScreenWindows::creatRandomMonster(int col, int row, unsigned int res, int level)
{
    int id = m_screenData->m_items.size() + 100;
    MapMonster *monster = new MapMonster(MAP_MONSTER);
    monster->setRandomMonsterInfo(res, id, col, row, m_cellW, m_cellW, this, level);
    monster->getMonsterDataFromIni();
    m_screenData->m_items.push_back(monster);
}

bool QScreenWindows::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

void QScreenWindows::RefreshItemsTimers()
{
    MapItems::TimerTicked();
    PaintUI();
}

void QScreenWindows::FightAnswerSlot(int id, bool win, int item)
{
    std::vector<MapItems *>::iterator it;

    if (win) {
        for (it = m_screenData->m_items.begin(); it != m_screenData->m_items.end(); ++it) {
            if (*it != NULL && (*it)->m_id == item) {
                delete *it;
                m_screenData->m_items.erase(it);
                return;
            }
        }
    } else if (pet->energy < 2) {
        GoHome();
    }
}

void QScreenWindows::stopWalking()
{
    m_stop = true;
    if (m_walkTimer->isActive())
        m_walkTimer->stop();
    LoadPetPic(m_lastOrient, 0);
    PaintUI();
}

void QScreenWindows::restoreCurrentStatus(QPoint pos, QPoint dest, int item)
{
    m_petPos = pos;
    m_destPos = dest;
    m_itemID = item;
    qWarning("QScreenWindows::restoreCurrentStatus: m_nNextMapID=%d\n", m_itemID);
    if (!m_walkTimer->isActive())
        m_walkTimer->start(50);
    m_stop = false;
}

void QScreenWindows::LoadPetPic(PET_ORIENT orient, int frame)
{
    frame = frame % 4;
    m_petPicPath = "/mnt/Data/pe/icons/walk_animation/";
    /* Vendor quirk: uses m_orient, not the orient argument. */
    m_petPicPath += QString(pet->walk_pic[m_orient][frame]);
}

void QScreenWindows::OnPopMenu(void *data)
{
    int cmd = (int)data;

    m_popMenu->hide();
    switch (cmd) {
    case 3:
        /* Vendor quirk: the task list is created but never shown here
         * (its constructor shows itself, if anything). */
        new QPetTaskList(0, 0);
        break;
    case 1: {
        T_pet_status *status = new T_pet_status(this);
        status->show();
        break;
    }
    case 2: {
        Back_Variety *variety = new Back_Variety(0, 0, 10, this, 0, 0, 17);
        variety->showMaximized();
        break;
    }
    case 6:
        if (m_screenID == 1)
            help_show("[宠物学堂]");
        else
            help_show("[外出郊游]");
        break;
    case 7: {
        pet_save(pet);
        system_set *set = new system_set(0, 0, 17);
        set->show();
        break;
    }
    }
}

int QScreenWindows::judgePtLocateMapItem(int x, int y, MAP_ITEMS &type, int &id)
{
    std::vector<MapItems *>::iterator it;

    for (it = m_screenData->m_items.begin(); it != m_screenData->m_items.end(); ++it) {
        if (!(*it)->pointLocateInRect(x, y, type, id))
            continue;
        if ((*it)->m_type == MAP_MONSTER)
            return 0x1;
        if ((*it)->m_type == MAP_FUCTIONPOINTS)
            return 0x4;
        if ((*it)->m_type == MAP_CARRYDOOR)
            return 0x10;
        if ((*it)->m_type == MAP_RANDOMPOS)
            return 0x40;
        if ((*it)->m_type == MAP_WALKGIVEPOINTS) {
            if ((*it)->m_visible == 0)
                return 0x80;
            return 0x100;
        }
        if ((*it)->m_type == MAP_TRIGGEREVENT) {
            if ((*it)->m_visible == 0)
                return 0x200;
            return 0x400;
        }
        break;
    }
    return 0;
}

void QScreenWindows::InitPopMenu()
{
    myButton *btn = new myButton(this, 0, 250, 205, 65, 30,
                                 "/mnt/Data/pe/icons/btn_origin_home_menu.png",
                                 "/mnt/Data/pe/icons//btn_press_home_menu.png",
                                 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_menu_click()));
#ifdef NOAH_HOST_RESIZE
    m_menuBtn = btn;
#endif
    m_popMenu = new myPopMenu(this);
    connect(m_popMenu, SIGNAL(clicked(void *)), this, SLOT(OnPopMenu(void *)));
    m_popMenu->setGeometry(70, 210, 180, 18);
    m_popMenu->insertItem(0, 0, 36, 18,
                          "/mnt/Data/pe/icons/menu_base_status_origin.png",
                          "/mnt/Data/pe/icons/menu_base_status_press.png",
                          "/mnt/Data/pe/icons/menu_base_status_disable.png",
                          true, (void *)1);
    m_popMenu->insertItem(36, 0, 36, 18,
                          "/mnt/Data/pe/icons/menu_base_article_origin.png",
                          "/mnt/Data/pe/icons/menu_base_article_press.png",
                          "/mnt/Data/pe/icons/menu_base_article_disable.png",
                          true, (void *)2);
    m_popMenu->insertItem(72, 0, 36, 18,
                          "/mnt/Data/pe/icons/menu_base_task_origin.png",
                          "/mnt/Data/pe/icons/menu_base_task_press.png",
                          "/mnt/Data/pe/icons/menu_base_task_disable.png",
                          true, (void *)3);
    m_popMenu->insertItem(108, 0, 36, 18,
                          "/mnt/Data/pe/icons/menu_base_help_origin.png",
                          "/mnt/Data/pe/icons/menu_base_help_press.png",
                          "/mnt/Data/pe/icons/menu_base_help_disable.png",
                          true, (void *)6);
    m_popMenu->insertItem(144, 0, 36, 18,
                          "/mnt/Data/pe/icons/menu_base_system_origin.png",
                          "/mnt/Data/pe/icons/menu_base_system_press.png",
                          "/mnt/Data/pe/icons/menu_base_system_disable.png",
                          true, (void *)7);
    m_popMenu->hide();
#ifdef NOAH_HOST_RESIZE
    btn->move(250 + width() - 320, 205 + height() - 240);
    m_popMenu->move(70 + width() - 320, 210 + height() - 240);
#endif
}

void QScreenWindows::PaintUI()
{
    QPixmap buf;

    buf.resize(NOAH_MAP_W(this), NOAH_MAP_H(this));
    bitBlt(&buf, 0, 0, &m_mapPix, m_screenLeft, m_screenTop,
           NOAH_MAP_W(this), NOAH_MAP_H(this));
    for (std::vector<MapItems *>::iterator it = m_screenData->m_items.begin();
         it != m_screenData->m_items.end(); ++it)
        (*it)->DrawToScreen(m_screenLeft, m_screenTop, &buf);
    if (IsFirstIn() == true && (MapItems::GetTicked() & 1) == 1) {
        QPixmap hint(QString("/mnt/Data/pe/icons/public/MailHint.png"));
        bitBlt(&buf, 0, NOAH_MAP_H(this) - hint.height(), &hint, 0, 0, hint.width(), hint.height());
    }
    if (m_petPix.load(QString(m_petPicPath.ascii()))) {
        QPainter p(&buf);
        QPoint pt = m_petPos - QPoint(m_screenLeft, m_screenTop)
                    + QPoint(m_cellW / 2 - m_petPix.width() / 2,
                             m_cellH - m_petPix.height());
        p.drawPixmap(pt, m_petPix);
    }
    bitBlt(this, 0, 0, &buf, 0, 0, buf.width(), buf.height());
}

void QScreenWindows::LoadMap(int screen)
{
    m_screenID = screen;
    initScreen(screen);
    QString path;
    QString num;
    num.sprintf("%d", screen);
    getPngPictureWholePath(path, num.ascii());
    if (!m_mapPix.load(path))
        return;
    NOAH_VIEW_ACTUAL(this, m_mapPix.size())
    updateMapItemsData();
    LoadVisiableItemsMap();
    initLoadPet();
    loadRandomMonster();
    if (!m_refreshTimer->isActive())
        m_refreshTimer->start(300);
    init_Maze(m_walkable, m_rows, m_cols);
}

void QScreenWindows::focusInEvent(QFocusEvent *e)
{
    if (m_screenData != NULL && QPetSoundPlayer::IsIdle() == true)
        QPetSoundPlayer::RepeatPlaySound(m_screenData->m_unit.sound.ascii(), -1, true);
}

void QScreenWindows::updateShowCanSeePic()
{
    PaintUI();
}

bool QScreenWindows::IsFirstIn()
{
    if (m_screenID == 2) {
        if (QMyDatabase::QueueValue("task0_hint1") == NULL)
            return true;
    } else if (m_screenID == 4) {
        if (QMyDatabase::QueueValue("task0_hint2") == NULL)
            return true;
    }
    return false;
}

void QScreenWindows::PlayFirstInNwf()
{
    QString s;

    if (m_screenID == 2) {
        QPetNwfPlayer::Play("新手村.nwf");
        QMyDatabase::SetKeyValue("task0", "新手帮助");
        QMyDatabase::SetKeyValue("task0_hint1", "新手村帮助");
        QMyDatabase::SetKeyValue("task0_hint1_nwf", "新手村.nwf");
    } else {
        QPetNwfPlayer::Play("战斗地图帮助.nwf");
        QMyDatabase::SetKeyValue("task0", "新手帮助");
        QMyDatabase::SetKeyValue("task0_hint2", "战斗地图帮助");
        QMyDatabase::SetKeyValue("task0_hint2_nwf", "战斗地图帮助.nwf");
    }
}

void QScreenWindows::GoHome()
{
    delete this;
    T_room::go_home();
}

/* .data 0x722400, 16 words (i << 16), referenced by no code or data. Its TU
 * is unknown (any TU between crtbegin and the hospital gives this address);
 * kept here, at the end of the file so that the
 * __LINE__ values above stay unchanged. The name is a guess. */
int unused_table_722400[16] = {
    0x00000, 0x10000, 0x20000, 0x30000, 0x40000, 0x50000, 0x60000, 0x70000,
    0x80000, 0x90000, 0xa0000, 0xb0000, 0xc0000, 0xd0000, 0xe0000, 0xf0000
};
