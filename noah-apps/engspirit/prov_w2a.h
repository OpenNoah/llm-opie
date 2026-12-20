/*
 * prov_w2a.h: declarations from other units needed by unit w2a
 * (src/QScreenWindows.cpp). Same conventions as provisional.h: vendor
 * sizes via padding, exact signatures from the vendor's imports.
 */
#ifndef PROV_W2A_H
#define PROV_W2A_H

#include <qwidget.h>
#include <qdialog.h>

class QScreenWindows;
class DecorateObject;

/* the .nwf movie player (all static) */
class QPetNwfPlayer
{
public:
    static void Play(const char *file);
};

/* size 164 */
class QPetTaskList : public QWidget
{
public:
    QPetTaskList(QWidget *parent, const char *name);
private:
    char pad_[164 - sizeof(QWidget)];
};

/* size 308 */
class LibraryWnd : public QWidget
{
public:
    LibraryWnd(QWidget *parent, const char *name);
private:
    char pad_[308 - sizeof(QWidget)];
};

/* size 188 */
class NpcDialog : public QDialog
{
public:
    NpcDialog(int id, QWidget *parent, const char *name);
private:
    char pad_[188 - sizeof(QDialog)];
};

class T_room : public QWidget
{
public:
    static void go_home();
};

/* size 448 (QWidget + a second base at +0x9c) */
class Back_Variety : public QWidget
{
public:
    Back_Variety(T_room *room, DecorateObject *obj, int n, QScreenWindows *screen,
                 QWidget *parent, const char *name, WFlags f);
private:
    char pad_[448 - sizeof(QWidget)];
};

class ExeFuncPoint
{
public:
    void exe(int id);
};

ExeFuncPoint *get_exehandle();
void exe_MainShop();
void exe_EnterHornorRoom();

/* --- used by mapitems.cpp --- */
class QPetFightAnswerData;

/* size 228 (operator new in MapMonster::itemsFuction); a QWidget (show() is
 * called through vtable slot 0x9c). Only what mapitems.cpp needs. */
class random_trigger_select : public QWidget
{
public:
    random_trigger_select(QPetFightAnswerData *data, QScreenWindows *win);
    char pad_rts[228 - sizeof(QWidget)];
};

#endif
