/*
 * mapitems.cpp: the items of a walking-map screen (vendor TU
 * 0x46faf0..0x483bc0: MapItems and its subclasses, ItemCoordinate,
 * ScreenData, their template instances, and the <iostream> static init).
 * Function order follows the vendor's addresses.
 */
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qmessagebox.h>

#include "mapitems.h"
#include "QScreenWindows.h"
#include "inifile.h"
#include "qpetfightanswerdata.h"
#include "randtrigger.h"

int MapItems::s_ActionTimeout;

MapItems::MapItems(MAP_ITEMS type)
{
    m_type = type;
    m_id = m_res = m_enable = m_visible = m_col = m_row = 0;
    m_screen = NULL;
    m_cellW = 20;
    m_cellH = 20;
}

bool MapItems::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    return false;
}

void MapItems::setMapItems(IniFile *ini, QString section)
{
    ini->ini_file_read_int((char *)section.ascii(), "MapItemID", m_id);
    ini->ini_file_read_int((char *)section.ascii(), "ItemID", m_res);
    ini->ini_file_read_int((char *)section.ascii(), "Enable", m_enable);
    ini->ini_file_read_int((char *)section.ascii(), "Visible", m_visible);
    ini->ini_file_read_int((char *)section.ascii(), "PosX", m_col);
    ini->ini_file_read_int((char *)section.ascii(), "PosY", m_row);
    ini->ini_file_read_int("Maps", "gridHeight", m_cellH);
    ini->ini_file_read_int("Maps", "gridWidth", m_cellW);
}

void MapMonster::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    ini->ini_file_read_int((char *)section.ascii(), "RandomPos", m_2c);
    ini->ini_file_read_int((char *)section.ascii(), "RandomLevel", m_level);
    ini->ini_file_read_int((char *)section.ascii(), "SelecAAR", m_34);
    getMonsterDataFromIni();
}

void MapItems::setOccupyPosWhetherWalk()
{
}

bool MapMonster::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    type = MAP_NONE;
    id = -1;
    if (m_enable == 0)
        return false;
    QPoint pt(x / m_cellW, y / m_cellH);
    QRect rect;
    if (m_visible != 0)
        rect.setRect(m_col, m_row, (m_width + m_cellW - 1) / m_cellW,
                     (m_height + m_cellH - 1) / m_cellH);
    else
        rect.setRect(m_col, m_row, 1, 1);
    if (rect.contains(pt)) {
        type = m_type;
        id = m_id;
        return true;
    }
    return false;
}

void MapItems::itemsFuction()
{
}

void MapFuctionPoints::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    unsigned int v;
    ini->ini_file_read_int((char *)section.ascii(), "functionID", v);
    m_func = v;
    ini->ini_file_read_int((char *)section.ascii(), "WalkToX", v);
    m_destRow = v;
    ini->ini_file_read_int((char *)section.ascii(), "WalkToY", v);
    m_destCol = v;
    ini->ini_file_read_int((char *)section.ascii(), "AreaW", v);
    m_width = v;
    ini->ini_file_read_int((char *)section.ascii(), "AreaH", v);
    m_height = v;
    QString line;
    QString key;
    if (m_width > 0 && m_height > 0) {
        for (int i = 0; i < m_height; i++) {
            key.sprintf("%s%d", "Area", i);
            ini->ini_file_read_string((char *)section.ascii(), (char *)key.ascii(), line);
            m_40 += line;
        }
    }
}

ScreenData::ScreenMapUnit ScreenData::getScreenMapUnit()
{
    return m_unit;
}

void MapRANDOMPOS::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    ini->ini_file_read_int((char *)section.ascii(), "RandomPos", m_2c);
}

void MapMonster::DrawToScreen(int left, int top, QPixmap *pix)
{
    if (m_visible == 0)
        return;
    if (!IsInScreen(left, top, m_width, m_height))
        return;
    QPoint pt(m_col * m_cellW - left, m_row * m_cellH - top);
    QString name;
    QString path;
    QPainter p(pix);
    int idx = s_ActionTimeout % (m_list.count() + 1);
    if (idx >= m_list.count())
        idx = 1;
    name = m_list[idx];
    getPngPictureWholePath(path, name.ascii());
    QPixmap pm(path);
    p.drawPixmap(pt, pm);
}

MapMonster::~MapMonster()
{
}

bool MapItems::ACellInItem(int row, int col)
{
    return false;
}

MapMonster::MapMonster(MAP_ITEMS type)
    : MapItems(type)
{
    m_2c = m_level = 0;
    m_34 = 7;
    m_height = m_width = -1;
}

int MapItems::getDivideExactlyValue(int a, int b)
{
    int result = 0;
    int q = 0;

    q = a / b;
    if (q * b < a)
        q++;
    result = q * b;
    return result;
}

MapItems::~MapItems()
{
}

MapFuctionPoints::~MapFuctionPoints()
{
}

void MapItems::setQScreenWindows(QScreenWindows *win)
{
    m_screen = win;
}

MapCarryDoor::~MapCarryDoor()
{
}

MapWALKGIVEPOINTS::MapWALKGIVEPOINTS(MAP_ITEMS type)
    : MapItems(type)
{
    m_destRow = m_destCol = 0;
    m_height = m_width = -1;
}

void MapWALKGIVEPOINTS::DrawToScreen(int left, int top, QPixmap *pix)
{
    if (m_visible == 0)
        return;
    if (!IsInScreen(left, top, m_width, m_height))
        return;
    QPoint pt(m_col * m_cellW - left, m_row * m_cellH - top);
    QString name;
    QString path;
    QPainter p(pix);
    name = m_list[s_ActionTimeout % m_list.count()];
    getPngPictureWholePath(path, name.ascii());
    QPixmap pm(path);
    p.drawPixmap(pt, pm);
}

bool MapItems::IsInScreen(int left, int top, int w, int h)
{
    if (m_col * m_cellW + w < left)
        return false;
    if (m_col * m_cellW > left + NOAH_MAP_W(m_screen))
        return false;
    if (m_row * m_cellH + h < top)
        return false;
    if (m_row * m_cellH > top + NOAH_MAP_H(m_screen))
        return false;
    return true;
}

void MapItems::TimerTicked()
{
    s_ActionTimeout++;
}

unsigned int MapItems::GetTicked()
{
    return s_ActionTimeout;
}

void MapRANDOMPOS::itemsFuction()
{
    if (m_enable != 0) {
        QString file("/mnt/Data/pe/ini/events.ini");
        QString sect;
        QString words;
        IniFile ini(file.lower(), false);
        unsigned int count = 0;
        unsigned int id = 0;
        ini.ini_file_read_int("system", "count", count);
        for (int i = 0; i < count; i++) {
            sect.sprintf("%s%d", "event", i);
            ini.ini_file_read_int((char *)sect.ascii(), "ID", id);
            if (m_res == id) {
                ini.ini_file_read_string((char *)sect.ascii(), "words", words);
                m_screen->saveCurrentStatus(m_pt30, m_pt38, m_40);
                int ret = 0;
                QString msg = QTextCodec::codecForName("GBK")->toUnicode(words);
                ret = QMessageBox::information(m_screen, QString("first go out"), msg, 0);
                if (ret == 1) {
                    setMapRandomPosPara();
                    m_screen->restoreCurrentStatus(m_pt30, m_pt38, m_40);
                }
                break;
            }
        }
    }
}

void MapTRIGGEREVENT::DrawToScreen(int left, int top, QPixmap *pix)
{
    if (m_visible != 0) {
        QPoint pt(m_col * m_cellW - left, m_row * m_cellH - top);
        QPainter p(pix);
        p.drawPixmap(pt, m_pix);
    }
}

ScreenData::ScreenMapUnit::~ScreenMapUnit()
{
}

void MapMonster::itemsFuction()
{
    m_screen->stopWalking();
    QPetFightAnswerData data;
    IniFile ini(QString("/mnt/Data/pe/ini/monsters.ini"), false);
    unsigned int count;
    ini.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        QString sect;
        sect.sprintf("monster%d", i);
        int id;
        ini.ini_file_read_int((char *)sect.ascii(), "ID", id);
        if (m_res != id)
            continue;
        data.v00 = m_level;
        data.v04 = m_res;
        ini.ini_file_read_string((char *)sect.ascii(), "Name", data.s08);
        int a = 0;
        int b = 0;
        QString str;
        ini.ini_file_read_string((char *)sect.ascii(), "charm", str);
        sscanf(str.ascii(), "L*%d+%d", &a, &b);
        data.v0c = m_level * a + b;
        ini.ini_file_read_string((char *)sect.ascii(), "strong", str);
        sscanf(str.ascii(), "L*%d+%d", &a, &b);
        data.v10 = m_level * a + b;
        a = b = 0;
        ini.ini_file_read_string((char *)sect.ascii(), "brains", str);
        sscanf(str.ascii(), "L*%d+%d", &a, &b);
        data.v14 = m_level * a + b;
        a = b = 0;
        ini.ini_file_read_string((char *)sect.ascii(), "experience", str);
        sscanf(str.ascii(), "L*%d+%d", &a, &b);
        data.v18 = m_level * a + b;
        a = b = 0;
        ini.ini_file_read_string((char *)sect.ascii(), "thew", str);
        sscanf(str.ascii(), "L*%d+%d", &a, &b);
        data.v1c = m_level * a + b;
        ini.ini_file_read_string((char *)sect.ascii(), "Icon", data.s20);
        ini.ini_file_read_string((char *)sect.ascii(), "headPng", data.s24);
        int warEvent;
        int answerEvent;
        int fallEvent;
        ini.ini_file_read_int((char *)sect.ascii(), "AfterwarEvent", warEvent);
        ini.ini_file_read_int((char *)sect.ascii(), "AfteranswerEvent", answerEvent);
        ini.ini_file_read_int((char *)sect.ascii(), "fallWarEvent", fallEvent);
        ini.ini_file_read_string((char *)sect.ascii(), "words", data.s48);
        unsigned int waitCnt;
        ini.ini_file_read_int((char *)sect.ascii(), "WaitCnt", waitCnt);
        int j;
        for (j = 0; j < waitCnt; j++) {
            QString key;
            QString value;
            key.sprintf("%s%d", "Wait", j);
            ini.ini_file_read_string((char *)sect.ascii(), (char *)key.ascii(), value);
            data.l4c.append(value);
        }
        unsigned int actionCnt;
        ini.ini_file_read_int((char *)sect.ascii(), "ActionCnt", actionCnt);
        for (j = 0; j < actionCnt; j++) {
            QString key;
            QString value;
            key.sprintf("%s%d", "Action", j);
            ini.ini_file_read_string((char *)sect.ascii(), (char *)key.ascii(), value);
            data.l50.append(value);
        }
        IniFile events(QString("/mnt/Data/pe/ini/events.ini"), false);
        int evCount;
        events.ini_file_read_int("system", "count", evCount);
        for (j = 0; j < evCount; j++) {
            QString esect;
            esect.sprintf("event%d", j);
            events.ini_file_read_int((char *)esect.ascii(), "ID", id);
            if (id == warEvent) {
                events.ini_file_read_int((char *)esect.ascii(), "minMoney", data.v28);
                data.v28 = data.v28 + rand() % data.v28;
                int lostCnt = 0;
                events.ini_file_read_int((char *)esect.ascii(), "LostCnt", lostCnt);
                int sum = 0;
                int r = rand() % 1000;
                for (int k = 0; k < lostCnt; k++) {
                    QString idKey;
                    idKey.sprintf("LostID%d", k);
                    int lostID = 0;
                    /* Vendor quirk: reads the key "LostID" (and "LostRD"
                     * below), not the numbered key just formatted */
                    events.ini_file_read_int((char *)esect.ascii(), "LostID", lostID);
                    QString rdKey;
                    rdKey.sprintf("LostRD%d", k);
                    int lostRD = 0;
                    events.ini_file_read_int((char *)esect.ascii(), "LostRD", lostRD);
                    if (!(r < sum || lostRD + sum < r)) {
                        data.v2c = lostID;
                        break;
                    }
                    sum += lostRD;
                }
            }
            if (id == answerEvent) {
                events.ini_file_read_int((char *)esect.ascii(), "Rewards", data.v30);
                events.ini_file_read_int((char *)esect.ascii(), "count", data.v34);
                events.ini_file_read_string((char *)esect.ascii(), "words", data.s38);
            }
            if (id == fallEvent) {
                events.ini_file_read_int((char *)esect.ascii(), "Rewards", data.v3c);
                events.ini_file_read_int((char *)esect.ascii(), "count", data.v40);
                events.ini_file_read_string((char *)esect.ascii(), "words", data.s44);
            }
        }
        data.v54 = m_34;
        data.v58 = m_id;
        random_trigger_select *w = new random_trigger_select(&data, m_screen);
        w->show();
        return;
    }
}

void MapItems::DrawToScreen(int left, int top, QPixmap *pix)
{
}

bool MapMonster::ACellInItem(int row, int col)
{
    if (m_enable == 0)
        return false;
    QRect rect(m_col, m_row, m_width / m_cellW, m_height / m_cellH);
    if (rect.contains(row, col))
        return true;
    return false;
}

bool MapFuctionPoints::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    type = MAP_NONE;
    id = -1;
    if (m_enable == 0)
        return false;
    QPoint pt(x / m_cellW, y / m_cellH);
    QRect rect(m_col, m_row, m_width, m_height);
    if (!rect.contains(pt))
        return false;
    int idx = (pt.y() - m_row) * m_width + (pt.x() - m_col);
    if ('1' == m_40[idx]) {
        type = m_type;
        id = m_id;
        return true;
    }
    return false;
}

bool MapCarryDoor::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    type = MAP_NONE;
    id = -1;
    if (m_enable == 0)
        return false;
    QPoint pt(x / m_cellW, y / m_cellH);
    QRect rect(m_col, m_row, m_width, m_height);
    if (!rect.contains(pt))
        return false;
    int idx = (pt.y() - m_row) * m_width + (pt.x() - m_col);
    if ('1' == m_48[idx]) {
        type = m_type;
        id = m_id;
        return true;
    }
    return false;
}

MapRANDOMPOS::~MapRANDOMPOS()
{
}

bool MapFuctionPoints::ACellInItem(int row, int col)
{
    if (m_enable == 0)
        return false;
    QRect rect(m_col, m_row, m_width, m_height);
    if (rect.contains(row, col))
        return true;
    return false;
}

MapCarryDoor::MapCarryDoor(MAP_ITEMS type)
    : MapItems(type)
{
    m_destScreen = m_destRow = m_destCol = 0;
    m_doorRow = -1;
    m_doorCol = -1;
    m_width = -1;
    m_height = -1;
    m_48 = "";
}

bool MapCarryDoor::ACellInItem(int row, int col)
{
    if (m_enable == 0)
        return false;
    if (m_doorRow == row && m_doorCol == col)
        return true;
    QRect rect(m_col, m_row, m_width, m_height);
    if (rect.contains(row, col))
        return true;
    return false;
}

void MapWALKGIVEPOINTS::setOccupyPosWhetherWalk()
{
    if (m_visible == 1)
        m_screen->markNoWalkingRegion(m_col, m_row, m_width, m_height);
}

MapRANDOMPOS::MapRANDOMPOS(MAP_ITEMS type)
    : MapItems(type)
{
    m_2c = 0;
    m_pt30 = QPoint(0, 0);
    m_pt38 = QPoint(0, 0);
}

void MapRANDOMPOS::setMapRandomPosPara()
{
    IniFile ini(QString("/mnt/Data/pe/ini/petrundata.ini"), true);
    unsigned int count = 0;
    unsigned int mapID = 0;
    unsigned int itemID = 0;
    QString sect("");
    bool notFound = true;
    ini.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        sect.sprintf("%s%d", "Item", i);
        ini.ini_file_read_int((char *)sect.ascii(), "MapID", mapID);
        if (m_screen->m_screenData->m_unit.mapID == mapID) {
            ini.ini_file_read_int((char *)sect.ascii(), "MapItemID", itemID);
            if (m_id == itemID) {
                m_enable = 0;
                m_visible = 0;
                notFound = false;
                ini.ini_file_write_int((char *)sect.ascii(), "Enable", m_enable);
                ini.ini_file_write_int((char *)sect.ascii(), "Visible", m_visible);
                ini.ini_file_write_file((char *)ini.getIniFileName().ascii());
            }
        }
    }
    if (notFound) {
        m_enable = 0;
        m_visible = 0;
        count++;
        sect.sprintf("%s%d", "Item", count - 1);
        ini.ini_file_write_int("system", "count", count);
        ini.ini_file_write_int((char *)sect.ascii(), "MapID", m_screen->m_screenData->m_unit.mapID);
        ini.ini_file_write_int((char *)sect.ascii(), "MapItemID", m_id);
        ini.ini_file_write_int((char *)sect.ascii(), "Enable", m_enable);
        ini.ini_file_write_int((char *)sect.ascii(), "Visible", m_visible);
        ini.ini_file_write_file((char *)ini.getIniFileName().ascii());
    }
}

bool MapRANDOMPOS::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    type = MAP_NONE;
    id = -1;
    if (m_enable == 0)
        return false;
    QRect rect(m_col * m_cellW, m_row * m_cellH, m_cellW + 1, m_cellH + 1);
    if (rect.contains(x, y) == true && m_enable != 0) {
        type = m_type;
        id = m_id;
        return true;
    }
    return false;
}

MapWALKGIVEPOINTS::~MapWALKGIVEPOINTS()
{
}

bool MapRANDOMPOS::ACellInItem(int row, int col)
{
    /* Vendor quirk: row is compared with m_row and col with m_col here,
     * the other way round from the other items */
    if (m_row == row && m_col == col)
        return true;
    return false;
}

ScreenData::~ScreenData()
{
    delete m_ini;
    for (std::vector<MapItems *>::iterator it = m_items.begin(); it != m_items.end(); ++it) {
        if (*it != NULL)
            delete *it;
    }
}

MapTRIGGEREVENT::MapTRIGGEREVENT(MAP_ITEMS type)
    : MapItems(type)
{
    m_2c = m_30 = m_34 = 0;
    m_height = m_width = -1;
    m_pt50 = QPoint(0, 0);
    m_pt58 = QPoint(0, 0);
}

void MapTRIGGEREVENT::setMapTriggerEventPara()
{
    IniFile ini(QString("/mnt/Data/pe/ini/petrundata.ini"), true);
    unsigned int count = 0;
    unsigned int mapID = 0;
    unsigned int itemID = 0;
    QString sect("");
    bool notFound = true;
    ini.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        sect.sprintf("%s%d", "Item", i);
        ini.ini_file_read_int((char *)sect.ascii(), "MapID", mapID);
        if (m_screen->m_screenData->m_unit.mapID == mapID) {
            ini.ini_file_read_int((char *)sect.ascii(), "MapItemID", itemID);
            if (m_id == itemID) {
                m_enable = 0;
                m_visible = 0;
                notFound = false;
                ini.ini_file_write_int((char *)sect.ascii(), "Enable", m_enable);
                ini.ini_file_write_int((char *)sect.ascii(), "Visible", m_visible);
                ini.ini_file_write_file((char *)ini.getIniFileName().ascii());
            }
        }
    }
    if (notFound) {
        m_enable = 0;
        m_visible = 0;
        count++;
        sect.sprintf("%s%d", "Item", count - 1);
        ini.ini_file_write_int("system", "count", count);
        ini.ini_file_write_int((char *)sect.ascii(), "MapID", m_screen->m_screenData->m_unit.mapID);
        ini.ini_file_write_int((char *)sect.ascii(), "MapItemID", m_id);
        ini.ini_file_write_int((char *)sect.ascii(), "Enable", m_enable);
        ini.ini_file_write_int((char *)sect.ascii(), "Visible", m_visible);
        ini.ini_file_write_file((char *)ini.getIniFileName().ascii());
    }
}

void MapTRIGGEREVENT::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    ini->ini_file_read_int((char *)section.ascii(), "WalkToX", m_30);
    ini->ini_file_read_int((char *)section.ascii(), "WalkToY", m_34);
    ini->ini_file_read_int((char *)section.ascii(), "EventID", m_2c);
    IniFile items(QString("/mnt/Data/pe/ini/Items.ini"), false);
    unsigned int count;
    items.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        QString icon;
        QString sect;
        sect.sprintf("%s%d", "Item", i);
        unsigned int id;
        items.ini_file_read_int((char *)sect.ascii(), "ID", id);
        if (m_res == id) {
            items.ini_file_read_string((char *)sect.ascii(), "icon", icon);
            QString path;
            getPngPictureWholePath(path, icon.ascii());
            m_pix.load(path);
            m_width = getDivideExactlyValue(m_pix.width(), m_cellW);
            m_height = getDivideExactlyValue(m_pix.height(), m_cellH);
            break;
        }
    }
}

void MapTRIGGEREVENT::itemsFuction()
{
    if (m_enable != 0) {
        QString file("/mnt/Data/pe/ini/events.ini");
        QString sect;
        QString name;
        IniFile ini(file.lower(), false);
        unsigned int count = 0;
        unsigned int id = 0;
        ini.ini_file_read_int("system", "count", count);
        for (int i = 0; i < count; i++) {
            sect.sprintf("%s%d", "event", i);
            ini.ini_file_read_int((char *)sect.ascii(), "ID", id);
            if (m_2c == id) {
                ini.ini_file_read_string((char *)sect.ascii(), "Name", name);
                m_screen->saveCurrentStatus(m_pt50, m_pt58, m_60);
                int ret = 0;
                QString msg = QTextCodec::codecForName("GBK")->toUnicode(name);
                ret = QMessageBox::information(m_screen, QString("first go out"), msg, 0);
                if (ret == 1) {
                    setMapTriggerEventPara();
                    m_screen->updateShowCanSeePic();
                    m_screen->restoreCurrentStatus(m_pt50, m_pt58, m_60);
                }
                break;
            }
        }
    }
}

void MapWALKGIVEPOINTS::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    unsigned int v;
    ini->ini_file_read_int((char *)section.ascii(), "WalkToX", v);
    m_destRow = v;
    ini->ini_file_read_int((char *)section.ascii(), "WalkToY", v);
    m_destCol = v;
    QString sect;
    QString key;
    QString value;
    IniFile npc(QString("/mnt/Data/pe/ini/npcs.ini"), false);
    npc.ini_file_read_int("system", "count", v);
    for (int i = 0; i < v; i++) {
        sect.sprintf("%s%d", "npc", i);
        unsigned int id;
        npc.ini_file_read_int((char *)sect.ascii(), "ID", id);
        if (m_res == id) {
            unsigned int cnt;
            npc.ini_file_read_int((char *)sect.ascii(), "CartonCnt", cnt);
            for (int j = 0; j < cnt; j++) {
                key.sprintf("%s%d", "Carton", j);
                npc.ini_file_read_string((char *)sect.ascii(), (char *)key.ascii(), value);
                m_list.append(value);
                if (j == 0) {
                    QString path;
                    getPngPictureWholePath(path, value.ascii());
                    QPixmap pm(path);
                    m_width = getDivideExactlyValue(pm.width(), m_cellW);
                    m_height = getDivideExactlyValue(pm.height(), m_cellH);
                }
            }
            break;
        }
    }
}

bool MapWALKGIVEPOINTS::ACellInItem(int row, int col)
{
    if (m_enable == 0)
        return false;
    if (m_destRow == row && m_destCol == col)
        return true;
    QRect rect(m_col, m_row, (m_width + m_cellW / 2) / m_cellW,
               (m_height + m_cellH / 2) / m_cellH);
    if (rect.contains(row, col))
        return true;
    return false;
}

ItemCoordinate::ItemCoordinate(MAP_ITEMS type, int id, QRect rect, int a, int b)
    : m_type(type), m_id(id), m_a(a), m_b(b), m_rect(rect)
{
}

ScreenData::ScreenData(const char *file, QScreenWindows *win)
{
    m_screen = win;
    m_ini = new IniFile(file, false);
    if (setScreenMapUnit()) {
        if (m_unit.itemCount != 0) {
            QString sect;
            for (int i = 0; i < m_unit.itemCount; i++) {
                sect.sprintf("%s%d", "Item", i);
                unsigned int type;
                m_ini->ini_file_read_int((char *)sect.ascii(), "ItemType", type);
                setScreenMapItems(sect, type);
            }
        }
    }
}

void MapCarryDoor::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    ini->ini_file_read_int((char *)section.ascii(), "MapID", m_destScreen);
    ini->ini_file_read_int((char *)section.ascii(), "DestinationX", m_destRow);
    ini->ini_file_read_int((char *)section.ascii(), "DestinationY", m_destCol);
    ini->ini_file_read_int((char *)section.ascii(), "WalkToX", m_doorRow);
    ini->ini_file_read_int((char *)section.ascii(), "WalkToY", m_doorCol);
    ini->ini_file_read_int((char *)section.ascii(), "AreaW", m_width);
    ini->ini_file_read_int((char *)section.ascii(), "AreaH", m_height);
    if (m_width > 0 && m_height > 0) {
        QString key;
        QString line;
        for (int i = 0; i < m_height; i++) {
            key.sprintf("%s%d", "Area", i);
            ini->ini_file_read_string((char *)section.ascii(), (char *)key.ascii(), line);
            m_48 += line;
        }
    }
}

ScreenData::ScreenMapUnit::ScreenMapUnit()
{
    mapID = 0;
    name = "";
    unk0c = 0;
    mapWidth = 0;
    mapHeight = 0;
    cellWidth = 0;
    cellHeight = 0;
    cols = 0;
    rows = 0;
    monsterMinLevel = 0;
    monsterMaxLevel = 0;
    monsterCount = 0;
    monsterCount2 = 0;
    unk38 = 0;
    map = "";
    monsterKinds = 0;
    itemCount = 0;
}

bool MapWALKGIVEPOINTS::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    QRect rect;
    int left;
    int top;
    bool ret = false;
    left = m_col * m_cellW;
    top = m_row * m_cellH;
    rect.setRect(left, top, m_width + 1, m_height + 1);
    if (rect.contains(x, y) == true && m_enable != 0) {
        type = m_type;
        id = m_id;
        ret = true;
    } else {
        type = MAP_NONE;
        id = -1;
        ret = false;
    }
    return ret;
}

bool MapTRIGGEREVENT::pointLocateInRect(int x, int y, MAP_ITEMS &type, int &id)
{
    QRect rect;
    int left;
    int top;
    bool ret = false;
    left = m_col * m_cellW;
    top = m_row * m_cellH;
    rect.setRect(left, top, m_width + 1, m_height + 1);
    if (rect.contains(x, y) == true && m_enable != 0) {
        type = m_type;
        id = m_id;
        ret = true;
    } else {
        type = MAP_NONE;
        id = -1;
        ret = false;
    }
    return ret;
}

void MapTRIGGEREVENT::setOccupyPosWhetherWalk()
{
}

MapFuctionPoints::MapFuctionPoints(MAP_ITEMS type)
    : MapItems(type)
{
    m_func = 0;
    m_destRow = -1;
    m_destCol = -1;
    m_width = -1;
    m_height = -1;
}

bool MapTRIGGEREVENT::ACellInItem(int row, int col)
{
    if (m_enable == 0)
        return false;
    if (m_30 == row && m_34 == col)
        return true;
    QRect rect(m_col, m_row, (m_width + m_cellW / 2) / m_cellW,
               (m_height + m_cellH / 2) / m_cellH);
    if (rect.contains(row, col))
        return true;
    return false;
}

void MapMonster::setRandomMonsterInfo(unsigned int res, int id, int col, int row, int w, int h,
                                      QScreenWindows *win, int level)
{
    setMapItemInfo(res, id, col, row, w, h, 1, 0, win);
    m_level = level;
    m_width = w;
    m_height = h;
}

/* unexported (never called): the screen rectangles of the items */
void ScreenData::calcItemCoordinates()
{
    std::vector<MapItems *>::iterator it = m_items.begin();
    QRect rect;
    int x;
    int y;
    int cw = m_unit.cellWidth;
    int ch = m_unit.cellHeight;
    for (; it != m_items.end(); ++it) {
        x = (*it)->m_col * cw;
        y = (*it)->m_row * ch;
        if ((*it)->m_type == MAP_MONSTER) {
            if ((*it)->m_enable == 1 && (*it)->m_visible == 0)
                rect.setRect(x, y, cw, ch);
            else
                rect.setRect(x, y, ((MapMonster *)*it)->m_width, ((MapMonster *)*it)->m_height);
            ItemCoordinate ic(MAP_MONSTER, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            if (!ic.m_rects.empty())
                ic.m_rects.clear();
            m_coords.push_back(ic);
        }
        if ((*it)->m_type == MAP_FUCTIONPOINTS) {
            rect.setRect(x, y, ((MapFuctionPoints *)*it)->m_width * cw,
                         ((MapFuctionPoints *)*it)->m_height * ch);
            ItemCoordinate ic(MAP_FUCTIONPOINTS, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            QChar c;
            int row = 0;
            int col = 0;
            int px;
            int py;
            for (int i = 0; i < ((MapFuctionPoints *)*it)->m_40.length(); i++) {
                c = ((MapFuctionPoints *)*it)->m_40.at(i);
                if ((char)c == '0') {
                    row = i / ((MapFuctionPoints *)*it)->m_width;
                    col = i % ((MapFuctionPoints *)*it)->m_width;
                    /* Vendor quirk: cell height and width are swapped */
                    px = ch * row + x;
                    py = cw * col + y;
                    ic.m_rects.push_back(QRect(px, py, cw, ch));
                }
            }
            m_coords.push_back(ic);
        }
        if ((*it)->m_type == MAP_CARRYDOOR) {
            rect.setRect(x, y, ((MapCarryDoor *)*it)->m_width * cw,
                         ((MapCarryDoor *)*it)->m_height * ch);
            ItemCoordinate ic(MAP_CARRYDOOR, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            QChar c;
            int row = 0;
            int col = 0;
            int px;
            int py;
            for (int i = 0; i < ((MapCarryDoor *)*it)->m_48.length(); i++) {
                c = ((MapCarryDoor *)*it)->m_48.at(i);
                if ((char)c == '0') {
                    row = i / ((MapCarryDoor *)*it)->m_width;
                    col = i % ((MapCarryDoor *)*it)->m_width;
                    px = ch * row + x;
                    py = cw * col + y;
                    ic.m_rects.push_back(QRect(px, py, cw, ch));
                }
            }
            m_coords.push_back(ic);
        }
        if ((*it)->m_type == MAP_RANDOMPOS) {
            rect.setRect(x, y, cw, ch);
            ItemCoordinate ic(MAP_RANDOMPOS, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            if (!ic.m_rects.empty())
                ic.m_rects.clear();
            m_coords.push_back(ic);
        }
        if ((*it)->m_type == MAP_WALKGIVEPOINTS) {
            rect.setRect(x, y, ((MapWALKGIVEPOINTS *)*it)->m_width,
                         ((MapWALKGIVEPOINTS *)*it)->m_height);
            ItemCoordinate ic(MAP_WALKGIVEPOINTS, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            if (!ic.m_rects.empty())
                ic.m_rects.clear();
            m_coords.push_back(ic);
        }
        if ((*it)->m_type == MAP_TRIGGEREVENT) {
            rect.setRect(x, y, ((MapTRIGGEREVENT *)*it)->m_width,
                         ((MapTRIGGEREVENT *)*it)->m_height);
            ItemCoordinate ic(MAP_TRIGGEREVENT, (*it)->m_id, rect, (*it)->m_enable, (*it)->m_visible);
            if (!ic.m_rects.empty())
                ic.m_rects.clear();
            m_coords.push_back(ic);
        }
    }
}

/* unexported (never called) */
void MapItems::unusedSetter(int v)
{
}

/* unexported (never called) */
IniFile *ScreenData::getIniFile()
{
    return m_ini;
}

void MapMonster::getMonsterDataFromIni()
{
    IniFile ini(QString("/mnt/Data/pe/ini/monsters.ini"), false);
    unsigned int count;
    ini.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        QString section;
        section.sprintf("%s%d", "monster", i);
        int id;
        ini.ini_file_read_int((char *)section.ascii(), "ID", id);
        if (m_res != id)
            continue;
        unsigned int cnt;
        ini.ini_file_read_int((char *)section.ascii(), "CartonCnt", cnt);
        for (int j = 0; j < cnt; j++) {
            QString key;
            QString value;
            key.sprintf("%s%d", "Carton", j);
            ini.ini_file_read_string((char *)section.ascii(), (char *)key.ascii(), value);
            m_list.append(value);
            if (j == 0) {
                QString path;
                getPngPictureWholePath(path, value.ascii());
                QPixmap pm(path);
                m_width = getDivideExactlyValue(pm.width(), m_cellW);
                m_height = getDivideExactlyValue(pm.height(), m_cellH);
            }
        }
        break;
    }
}

void ScreenData::setScreenMapItems(QString section, int type)
{
    MapItems *item = NULL;
    if (type == 1)
        item = new MapMonster(MAP_MONSTER);
    else if (type == 2)
        item = new MapFuctionPoints(MAP_FUCTIONPOINTS);
    else if (type == 3)
        item = new MapCarryDoor(MAP_CARRYDOOR);
    else if (type == 4)
        item = new MapRANDOMPOS(MAP_RANDOMPOS);
    else if (type == 5)
        item = new MapWALKGIVEPOINTS(MAP_WALKGIVEPOINTS);
    else if (type == 6)
        item = new MapTRIGGEREVENT(MAP_TRIGGEREVENT);
    else if (type == 7)
        item = new MapDECORATION(MAP_DECORATION);
    else
        item = NULL;
    if (item != NULL) {
        item->setMapItems(m_ini, section);
        item->setQScreenWindows(m_screen);
        m_items.push_back(item);
    }
}

MapTRIGGEREVENT::~MapTRIGGEREVENT()
{
}

MapDECORATION::MapDECORATION(MAP_ITEMS type)
    : MapItems(type)
{
}

void MapItems::setMapItemInfo(unsigned int res, int id, int col, int row, int w, int h,
                              int enable, int visible, QScreenWindows *win)
{
    m_res = res;
    m_id = id;
    m_col = col;
    m_row = row;
    m_cellW = w;
    m_cellH = h;
    m_enable = enable;
    m_visible = visible;
    m_screen = win;
}

bool ScreenData::setScreenMapUnit()
{
    if (m_ini == NULL)
        return false;
    m_ini->ini_file_read_int("Maps", "MapID", m_unit.mapID);
    m_ini->ini_file_read_string("Maps", "MapName", m_unit.name);
    m_ini->ini_file_read_string("Maps", "music", m_unit.sound);
    m_ini->ini_file_read_int("Maps", "BackGroundID", m_unit.unk0c);
    m_ini->ini_file_read_int("Maps", "picWidth", m_unit.mapWidth);
    m_ini->ini_file_read_int("Maps", "picHeight", m_unit.mapHeight);
    m_ini->ini_file_read_int("Maps", "gridWidth", m_unit.cellWidth);
    m_ini->ini_file_read_int("Maps", "gridHeight", m_unit.cellHeight);
    m_ini->ini_file_read_int("Maps", "Width", m_unit.cols);
    m_ini->ini_file_read_int("Maps", "Height", m_unit.rows);
    m_ini->ini_file_read_int("Maps", "LimitedL", m_unit.monsterMinLevel);
    m_ini->ini_file_read_int("Maps", "LimitedH", m_unit.monsterMaxLevel);
    m_ini->ini_file_read_int("Maps", "RandomForMap", m_unit.monsterCount);
    m_ini->ini_file_read_int("Maps", "RandomForLevel", m_unit.monsterCount2);
    m_ini->ini_file_read_int("Maps", "RandomEvent", m_unit.unk38);
    m_ini->ini_file_read_int("Maps", "monsterCnt", m_unit.monsterKinds);
    QString key;
    int i;
    for (i = 0; i < m_unit.monsterKinds; i++) {
        QString value;
        key.sprintf("%s%d", "monsterID", i);
        m_ini->ini_file_read_string("Maps", (char *)key.ascii(), value);
        m_unit.monsterList.append(value);
    }
    m_ini->ini_file_read_int("Maps", "ItemCnt", m_unit.itemCount);
    for (i = 0; i < m_unit.mapHeight / m_unit.cellHeight; i++) {
        QString line;
        key.sprintf("%s%d", "lineSet", i);
        m_ini->ini_file_read_string("Maps", (char *)key.ascii(), line);
        m_unit.map += line;
    }
    return true;
}

MapDECORATION::~MapDECORATION()
{
}

void MapDECORATION::setMapItems(IniFile *ini, QString section)
{
    MapItems::setMapItems(ini, section);
    unsigned int count;
    QString sect;
    QString key;
    QString value;
    IniFile npc(QString("/mnt/Data/pe/ini/npcs.ini"), false);
    npc.ini_file_read_int("system", "count", count);
    for (int i = 0; i < count; i++) {
        sect.sprintf("%s%d", "npc", i);
        unsigned int id;
        npc.ini_file_read_int((char *)sect.ascii(), "ID", id);
        if (m_res == id) {
            unsigned int cnt;
            npc.ini_file_read_int((char *)sect.ascii(), "CartonCnt", cnt);
            for (int j = 0; j < cnt; j++) {
                key.sprintf("%s%d", "Carton", j);
                npc.ini_file_read_string((char *)sect.ascii(), (char *)key.ascii(), value);
                m_list.append(value);
                if (j == 0) {
                    QString path;
                    getPngPictureWholePath(path, value.ascii());
                    QPixmap pm(path);
                    m_2c = getDivideExactlyValue(pm.width(), m_cellW);
                    m_30 = getDivideExactlyValue(pm.height(), m_cellH);
                }
            }
            break;
        }
    }
}

void MapDECORATION::DrawToScreen(int left, int top, QPixmap *pix)
{
    if (m_visible == 0)
        return;
    if (!IsInScreen(left, top, m_2c, m_30))
        return;
    QPoint pt(m_col * m_cellW - left, m_row * m_cellH - top);
    QString name;
    QString path;
    QPainter p(pix);
    name = m_list[s_ActionTimeout % m_list.count()];
    getPngPictureWholePath(path, name.ascii());
    QPixmap pm(path);
    p.drawPixmap(pt, pm);
}
