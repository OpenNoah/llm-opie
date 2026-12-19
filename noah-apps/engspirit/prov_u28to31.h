/*
 * prov_u28to31.h: provisional declarations, for unit u28to31 (room.cpp,
 * npcdialog.cpp, balancewnd.cpp), of classes and functions that belong
 * to other units. Sizes are the vendor's; data members are padding except the
 * ones used here, which sit at the vendor's offsets. Signatures follow the
 * vendor's imports (es-dyn.txt).
 *
 * Not compatible with provisional.h (own myMessageBox/myButton): not
 * included together with it.
 */
#ifndef PROV_U28TO31_H
#define PROV_U28TO31_H

#include <qobject.h>
#include <qwidget.h>
#include <qpoint.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstring.h>
#include <qdatetime.h>

#include <qwidget.h>
#include <qpainter.h>
#include <list>

/* ResBase/DecorateObject data members are public (T_room and compFunction
 * read them directly). */
#include "decorateobj.h"

class QPainter;
class T_room;
class DecorateObject;

/* T_smart_role (the pet), T_pet_status: the real petrole.h */
#include "petrole.h"



/* size 232 (moc: myTextView : QWidget; signals text_end(), scroll_end()) */
class myTextView : public QWidget
{
public:
    myTextView(QWidget *parent, QPixmap back, bool b, QString text, int x, int y, int w,
               int h, bool b2, QFont font, QColor color);
private:
    char pad_[232 - sizeof(QWidget)];
};

class QScreenWindows;

/* the back pack: backpack.h exists but needs nmqwidget.h (not there yet);
 * only what the room calls */
class Back_DepositArea : public QWidget
{
public:
    void depo_ress_add(int n);
    void ress_add_decorat(Back_DepositArea *area, DecorateObject *obj);
    void ress_use_error(int ok, int keep, DecorateObject *floor);
};

void exe_ResBackpack(T_room *room, DecorateObject *deco, int res_class, QScreenWindows *screen);

class ResPack;
extern ResPack *res_pack;       /* newcreate.cpp */

/* the word-review data file (NsrFile TU) */
class NsrFile
{
public:
    bool haveReviewWord();
    void generateReviewReport();
};

NsrFile *get_nsrhandle();

/* size 164 (QPetTaskList TU) */
class QPetTaskList : public QWidget
{
public:
    QPetTaskList(QWidget *parent, const char *name);
private:
    char pad_[164 - sizeof(QWidget)];
};

/* the .nwf movie player (all static; QPetNwfPlayer TU) */
class QPetNwfPlayer
{
public:
    static void Play(const char *file);
};

#endif
