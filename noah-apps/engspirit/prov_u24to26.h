/*
 * prov_u24to26.h: declarations, for unit u24to26 (petstatus.cpp,
 * newcreate.cpp, randtrigger.cpp), of classes, functions and globals that
 * belong to other units. Vendor sizes and signatures; data members are
 * padding. Merge with the real headers when they are committed.
 */
#ifndef PROV_U24TO26_H
#define PROV_U24TO26_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstringlist.h>
#include <list>

class ResPack;
class DecorateObject;
class QScreenWindows;

/* size 1224 (room.h) */
class T_room : public QWidget
{
public:
    T_room(int a, int kind, int wall_h, int floor_h, int e, int f);
private:
    char pad_[1224 - sizeof(QWidget)];
};

/* size 176 (moc: myMessageBox : QWidget; signal button_0_clicked()) */
class myMessageBox : public QWidget
{
public:
    myMessageBox(int x, int y, int w, int h, const char *back, int tx, int ty,
                 QFont font, QColor color, QStringList &text,
                 int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                 int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                 int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                 bool modal);
    myMessageBox(int x, int y, int w, int h, const char *back,
                 int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                 int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                 int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                 bool modal);
private:
    char pad_[176 - sizeof(QWidget)];
};

/* size 156 (room.h). get_bar_pixmap must be static: the vendor's
 * game_property_list::paintEvent calls it without an object. */
class T_pet_status_tip : public QWidget
{
public:
    static QPixmap get_bar_pixmap(int value, int max);
private:
    char pad_[156 - sizeof(QWidget)];
};

/* size 192 */
class next_page_tip : public QWidget
{
public:
    next_page_tip(QWidget *parent, int x, int y, const char *normal, const char *press);
private:
    char pad_[192 - sizeof(QWidget)];
};

class NsrFile
{
public:
    void save();
    void reset();
};

NsrFile *get_nsrhandle();
void exe_ResBackpack(T_room *room, DecorateObject *obj, int type, QScreenWindows *screen);

extern T_room *parlor;

/* defined in newcreate.cpp */
extern ResPack *res_pack;
extern std::list<unsigned int> question_list;   /* file offsets in question.txt */

#endif
